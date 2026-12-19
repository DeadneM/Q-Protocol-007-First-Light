#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include <d3d12.h>
#include <dxgi1_4.h>

#include "Overlay.h"
#include "Updates.h"

#include "MinHook.h"
#include "imgui.h"
#include "ExperimentalControls.h"
#include "WorldLab.h"
#include "runtime/OverlayFence.h"
#include "ExperimentalWeaponCandidates.h"
#include "backends/imgui_impl_dx12.h"
#include "backends/imgui_impl_win32.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(
    HWND hWnd,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam);

extern "C" HRESULT ImGui_ImplDX12_QP_GetLastHRESULT();
extern "C" const char* ImGui_ImplDX12_QP_GetLastStage();
extern "C" void ImGui_ImplDX12_QP_ClearLastError();
extern "C" bool ImGui_ImplDX12_QP_SelectFrame(UINT index);

namespace qp {

void Log(const char* fmt, ...);

namespace {

using PresentFn = HRESULT(__stdcall*)(
    IDXGISwapChain*,
    UINT,
    UINT);

using ResizeBuffersFn = HRESULT(__stdcall*)(
    IDXGISwapChain*,
    UINT,
    UINT,
    UINT,
    DXGI_FORMAT,
    UINT);

using ExecuteCommandListsFn = void(__stdcall*)(
    ID3D12CommandQueue*,
    UINT,
    ID3D12CommandList* const*);

// A26: For D3D12 the factory's pDevice is the actual presentation queue.
// Capture this association when the swapchain is created, not during Present.
using CreateSwapChainFn = HRESULT(__stdcall*)(
    IDXGIFactory*, IUnknown*, DXGI_SWAP_CHAIN_DESC*, IDXGISwapChain**);
using CreateSwapChainForHwndFn = HRESULT(__stdcall*)(
    IDXGIFactory2*, IUnknown*, HWND, const DXGI_SWAP_CHAIN_DESC1*,
    const DXGI_SWAP_CHAIN_FULLSCREEN_DESC*, IDXGIOutput*, IDXGISwapChain1**);

struct FrameContext {
    ID3D12CommandAllocator* allocator = nullptr;
    ID3D12Resource* renderTarget = nullptr;
    D3D12_CPU_DESCRIPTOR_HANDLE rtv{};
    UINT64 fenceValue = 0;
};

struct WeaponEntry {
    std::string alias;
    std::string displayName;
    std::string role;
    std::string status;
    std::uint64_t rid = 0;
};

struct RuntimeEntry {
    std::string alias;
    std::string displayName;
    std::string category;
    std::uint64_t rid = 0;
};

struct ProfileUi {
    std::string qPistol;
    std::string oneHanded;
    std::string twoHanded;
    std::array<int, 6> ammo{10, 30, 30, 8, 5, 8};
};

enum class OverlayStage : int {
    Bootstrap = 0,
    RuntimeHooksReady,
    QueueCaptured,
    ImGuiReady,
    InitFailed,
    RenderFailed,
    ResizeFailed,
    FenceTimeout,
    DeviceLost,
    Disabled
};

std::wstring g_iniPath;

std::atomic<bool> g_requestedVisible{false};
std::atomic<bool> g_overlayReady{false};
std::atomic<bool> g_reloadRequested{false};
std::atomic<std::uint64_t> g_spawnRequest{0};

std::atomic<bool> g_playerReady{false};
std::atomic<int> g_stage{static_cast<int>(OverlayStage::Bootstrap)};

std::atomic<ID3D12CommandQueue*> g_commandQueue{nullptr};

std::recursive_mutex g_renderMutex;
// Swapchain identity is a weak key, never dereferenced after QI releases it.
// Queue is AddRef-owned until replacement/shutdown. The mapping is bounded.
struct VerifiedSwapQueue {
    IUnknown* swapIdentity = nullptr;
    ID3D12CommandQueue* queue = nullptr;
    const char* origin = nullptr;
};
std::vector<VerifiedSwapQueue> g_verifiedSwapQueues;
std::atomic<bool> g_missingVerifiedQueueLogged{false};
std::atomic<unsigned int> g_observedDirectExecutions{0};
std::mutex g_cursorMutex;
RECT g_savedCursorClip{};
bool g_cursorClipLease = false;
bool g_cursorClipWasRestricted = false;

std::atomic<bool> g_sessionRendererDisabled{false};
std::atomic<bool> g_firstOpenRequested{false};
std::atomic<bool> g_firstOpenSubmitted{false};
std::atomic<unsigned int> g_a22MouseClickCount{0};
std::atomic<LONG> g_lastOverlayHr{S_OK};
std::atomic<DWORD> g_lastOverlaySeh{0};

void* g_presentHookTarget = nullptr;
void* g_resizeHookTarget = nullptr;
void* g_executeHookTarget = nullptr;
void* g_factoryCreateSwapHookTarget = nullptr;
void* g_factoryCreateHwndHookTarget = nullptr;

std::atomic<int> g_overlayToggleVk{VK_INSERT};
std::atomic<bool> g_overlayToggleWasDown{false};
std::atomic<bool> g_captureOverlayToggleKey{false};
std::string g_overlayToggleKeyName = "Insert";

bool g_minHookInitialized = false;

PresentFn g_originalPresent = nullptr;
ResizeBuffersFn g_originalResizeBuffers = nullptr;
ExecuteCommandListsFn g_originalExecuteCommandLists = nullptr;
CreateSwapChainFn g_originalFactoryCreateSwap = nullptr;
CreateSwapChainForHwndFn g_originalFactoryCreateHwnd = nullptr;

ID3D12Device* g_device = nullptr;
IDXGISwapChain3* g_swapChain3 = nullptr;
ID3D12DescriptorHeap* g_rtvHeap = nullptr;
ID3D12DescriptorHeap* g_srvHeap = nullptr;
ID3D12GraphicsCommandList* g_commandList = nullptr;
ID3D12Fence* g_fence = nullptr;
HANDLE g_fenceEvent = nullptr;
UINT64 g_nextFenceValue = 0;
UINT64 g_overlayNextFenceReportAt = 0; // Protected by g_renderMutex.
UINT64 g_overlayDeferredFrames = 0;
UINT g_rtvDescriptorSize = 0;
DXGI_FORMAT g_backBufferFormat = DXGI_FORMAT_UNKNOWN;
std::vector<FrameContext> g_frames;

HWND g_gameWindow = nullptr;
WNDPROC g_originalWndProc = nullptr;

bool g_imguiContextCreated = false;
bool g_imguiWin32Initialized = false;
bool g_imguiDx12Initialized = false;

bool g_uiLoaded = false;
bool g_autoEnabledUi = false;
bool g_showExperimentalLoadout = false;
ProfileUi g_manualUi{};
ProfileUi g_autoUi{};
std::array<std::string, 8> g_weaponSlots{
    "LightPistolNonLethal",
    "Taser",
    "HeavyPistol50Cal",
    "MachinePistolHighRecoil",
    "SMGNonLethal",
    "AssaultRifleNonLethal",
    "ShotgunSemiAuto",
    "ARMilitary"
};
std::vector<WeaponEntry> g_weapons;
std::vector<RuntimeEntry> g_runtimeCatalog;
int g_selectedWeapon = -1;
char g_weaponSearch[96]{};
std::string g_spawnMessage;

std::mutex g_runtimeRidMutex;
std::atomic<bool> g_discoveryRefreshRequested{false};
bool g_showExperimentalResourceIds = true;
std::vector<std::uint64_t> g_currentRuntimeRids;
std::vector<std::uint64_t> g_sessionRuntimeRids;
std::uint64_t g_selectedDiscoveryRid = 0;

const wchar_t* kAmmoKeysW[6] = {
    L"QPistol",
    L"SMG",
    L"AssaultRifle",
    L"Shotgun",
    L"Sniper",
    L"HeavyPistol"
};

const char* kAmmoLabels[6] = {
    "Q-Pistol",
    "SMG / Machine Pistol",
    "Assault Rifle",
    "Shotgun",
    "Sniper / Marksman",
    "Heavy Pistol"
};

std::wstring ReadIniW(
    const wchar_t* section,
    const wchar_t* key,
    const wchar_t* fallback = L"") {

    wchar_t buffer[512]{};

    GetPrivateProfileStringW(
        section,
        key,
        fallback,
        buffer,
        static_cast<DWORD>(std::size(buffer)),
        g_iniPath.c_str());

    return buffer;
}

void WriteIniW(
    const wchar_t* section,
    const wchar_t* key,
    const std::wstring& value) {

    WritePrivateProfileStringW(
        section,
        key,
        value.c_str(),
        g_iniPath.c_str());
}

std::string WideToUtf8(
    const std::wstring& value) {

    if (value.empty()) {
        return {};
    }

    const int count =
        WideCharToMultiByte(
            CP_UTF8,
            0,
            value.c_str(),
            static_cast<int>(value.size()),
            nullptr,
            0,
            nullptr,
            nullptr);

    if (count <= 0) {
        return {};
    }

    std::string out(
        static_cast<std::size_t>(count),
        '\0');

    WideCharToMultiByte(
        CP_UTF8,
        0,
        value.c_str(),
        static_cast<int>(value.size()),
        out.data(),
        count,
        nullptr,
        nullptr);

    return out;
}

std::wstring Utf8ToWide(
    const std::string& value) {

    if (value.empty()) {
        return {};
    }

    const int count =
        MultiByteToWideChar(
            CP_UTF8,
            0,
            value.c_str(),
            static_cast<int>(value.size()),
            nullptr,
            0);

    if (count <= 0) {
        return {};
    }

    std::wstring out(
        static_cast<std::size_t>(count),
        L'\0');

    MultiByteToWideChar(
        CP_UTF8,
        0,
        value.c_str(),
        static_cast<int>(value.size()),
        out.data(),
        count);

    return out;
}


std::string NormalizeKeyToken(
    std::string value) {

    std::string out;
    out.reserve(value.size());

    for (char c : value) {
        if (c == ' ' ||
            c == '_' ||
            c == '-') {
            continue;
        }

        out.push_back(
            static_cast<char>(
                std::toupper(
                    static_cast<unsigned char>(c))));
    }

    return out;
}

struct OverlayKeyName {
    int vk;
    const char* name;
    const char* token;
};

const OverlayKeyName kOverlayKeyNames[] = {
    {VK_INSERT, "Insert", "INSERT"},
    {VK_DELETE, "Delete", "DELETE"},
    {VK_HOME, "Home", "HOME"},
    {VK_END, "End", "END"},
    {VK_PRIOR, "PageUp", "PAGEUP"},
    {VK_NEXT, "PageDown", "PAGEDOWN"},
    {VK_TAB, "Tab", "TAB"},
    {VK_SPACE, "Space", "SPACE"},
    {VK_BACK, "Backspace", "BACKSPACE"},
    {VK_RETURN, "Enter", "ENTER"},
    {VK_PAUSE, "Pause", "PAUSE"},
    {VK_SCROLL, "ScrollLock", "SCROLLLOCK"},
    {VK_CAPITAL, "CapsLock", "CAPSLOCK"},
    {VK_LEFT, "Left", "LEFT"},
    {VK_RIGHT, "Right", "RIGHT"},
    {VK_UP, "Up", "UP"},
    {VK_DOWN, "Down", "DOWN"},
    {VK_NUMPAD0, "Numpad0", "NUMPAD0"},
    {VK_NUMPAD1, "Numpad1", "NUMPAD1"},
    {VK_NUMPAD2, "Numpad2", "NUMPAD2"},
    {VK_NUMPAD3, "Numpad3", "NUMPAD3"},
    {VK_NUMPAD4, "Numpad4", "NUMPAD4"},
    {VK_NUMPAD5, "Numpad5", "NUMPAD5"},
    {VK_NUMPAD6, "Numpad6", "NUMPAD6"},
    {VK_NUMPAD7, "Numpad7", "NUMPAD7"},
    {VK_NUMPAD8, "Numpad8", "NUMPAD8"},
    {VK_NUMPAD9, "Numpad9", "NUMPAD9"},
    {VK_MULTIPLY, "NumpadMultiply", "NUMPADMULTIPLY"},
    {VK_ADD, "NumpadAdd", "NUMPADADD"},
    {VK_SUBTRACT, "NumpadSubtract", "NUMPADSUBTRACT"},
    {VK_DECIMAL, "NumpadDecimal", "NUMPADDECIMAL"},
    {VK_DIVIDE, "NumpadDivide", "NUMPADDIVIDE"}
};

std::string OverlayKeyNameFromVk(
    int vk) {

    for (const auto& entry :
         kOverlayKeyNames) {

        if (entry.vk == vk) {
            return entry.name;
        }
    }

    if (vk >= 'A' && vk <= 'Z') {
        return std::string(
            1,
            static_cast<char>(vk));
    }

    if (vk >= '0' && vk <= '9') {
        return std::string(
            1,
            static_cast<char>(vk));
    }

    if (vk >= VK_F1 && vk <= VK_F24) {
        return "F" +
               std::to_string(
                   vk - VK_F1 + 1);
    }

    char buffer[16]{};
    sprintf_s(
        buffer,
        "VK_%02X",
        vk & 0xFF);

    return buffer;
}

int ParseOverlayToggleKey(
    const std::wstring& value) {

    const std::string token =
        NormalizeKeyToken(
            WideToUtf8(value));

    if (token.empty()) {
        return VK_INSERT;
    }

    for (const auto& entry :
         kOverlayKeyNames) {

        if (token == entry.token) {
            return entry.vk;
        }
    }

    if (token == "PGUP") {
        return VK_PRIOR;
    }

    if (token == "PGDN") {
        return VK_NEXT;
    }

    if (token == "ESC" ||
        token == "ESCAPE") {
        return VK_ESCAPE;
    }

    if (token.size() == 1) {
        const unsigned char c =
            static_cast<unsigned char>(
                token[0]);

        if ((c >= 'A' && c <= 'Z') ||
            (c >= '0' && c <= '9')) {
            return static_cast<int>(c);
        }
    }

    if (token[0] == 'F' &&
        token.size() <= 3) {

        const int n =
            std::atoi(
                token.c_str() + 1);

        if (n >= 1 && n <= 24) {
            return VK_F1 + n - 1;
        }
    }

    if (token.rfind("VK", 0) == 0 &&
        token.size() >= 3) {

        const char* p =
            token.c_str() + 2;

        char* end = nullptr;

        const unsigned long parsed =
            std::strtoul(
                p,
                &end,
                16);

        if (end &&
            end != p &&
            *end == '\0' &&
            parsed > 0 &&
            parsed <= 0xFF) {
            return static_cast<int>(
                parsed);
        }
    }

    return VK_INSERT;
}

void LoadOverlayToggleKeyFromIni() {

    const std::wstring configured =
        ReadIniW(
            L"Overlay",
            L"ToggleKey",
            L"Insert");

    const int vk =
        ParseOverlayToggleKey(
            configured);

    g_overlayToggleVk.store(
        vk,
        std::memory_order_release);

    g_overlayToggleKeyName =
        OverlayKeyNameFromVk(vk);

    const bool currentlyDown =
        (GetAsyncKeyState(vk) &
         0x8000) != 0;

    g_overlayToggleWasDown.store(
        currentlyDown,
        std::memory_order_release);
}

bool IsCapturableOverlayKey(
    int vk) {

    switch (vk) {
    case VK_LBUTTON:
    case VK_RBUTTON:
    case VK_MBUTTON:
    case VK_XBUTTON1:
    case VK_XBUTTON2:
    case VK_SHIFT:
    case VK_CONTROL:
    case VK_MENU:
    case VK_LSHIFT:
    case VK_RSHIFT:
    case VK_LCONTROL:
    case VK_RCONTROL:
    case VK_LMENU:
    case VK_RMENU:
    case VK_LWIN:
    case VK_RWIN:
        return false;
    default:
        return vk >= 1 &&
               vk <= 0xFF;
    }
}

void CaptureOverlayToggleKey() {

    if (!g_captureOverlayToggleKey.load(
            std::memory_order_acquire)) {
        return;
    }

    if ((GetAsyncKeyState(
             VK_ESCAPE) &
         0x8000) != 0) {

        g_captureOverlayToggleKey.store(
            false,
            std::memory_order_release);

        g_spawnMessage =
            "Overlay key capture cancelled";

        return;
    }

    for (int vk = 1;
         vk <= 0xFF;
         ++vk) {

        if (!IsCapturableOverlayKey(vk) ||
            vk == VK_ESCAPE) {
            continue;
        }

        if ((GetAsyncKeyState(vk) &
             0x8000) == 0) {
            continue;
        }

        g_overlayToggleVk.store(
            vk,
            std::memory_order_release);

        g_overlayToggleKeyName =
            OverlayKeyNameFromVk(vk);

        g_overlayToggleWasDown.store(
            true,
            std::memory_order_release);

        g_captureOverlayToggleKey.store(
            false,
            std::memory_order_release);

        g_spawnMessage =
            "Overlay key: " +
            g_overlayToggleKeyName;

        return;
    }
}

std::uint64_t ParseDisplayRid(
    const std::wstring& value) {

    if (value.empty()) {
        return 0;
    }

    wchar_t* end = nullptr;

    const unsigned long long parsed =
        wcstoull(
            value.c_str(),
            &end,
            16);

    if (!end ||
        end == value.c_str() ||
        *end != L'\0') {
        return 0;
    }

    return static_cast<std::uint64_t>(
        parsed);
}

std::string HumanizeAlias(
    const std::string& alias) {

    std::string out;
    out.reserve(alias.size() + 12);

    for (std::size_t i = 0;
         i < alias.size();
         ++i) {

        const char c = alias[i];

        if (i > 0) {
            const char p = alias[i - 1];

            const bool cUpper =
                c >= 'A' && c <= 'Z';

            const bool pLower =
                p >= 'a' && p <= 'z';

            const bool cDigit =
                c >= '0' && c <= '9';

            const bool pDigit =
                p >= '0' && p <= '9';

            const bool nextLower =
                i + 1 < alias.size() &&
                alias[i + 1] >= 'a' &&
                alias[i + 1] <= 'z';

            if ((cUpper && (pLower || nextLower)) ||
                (cDigit && !pDigit) ||
                (!cDigit && pDigit)) {
                out.push_back(' ');
            }
        }

        out.push_back(c);
    }

    std::size_t pos = 0;
    while ((pos = out.find("QPistol", pos)) != std::string::npos) {
        out.replace(pos, 7, "Q-Pistol");
        pos += 8;
    }

    return out;
}

bool IsKnownStatus(
    const std::string& value) {

    return value == "Validated" ||
           value == "Not Working" ||
           value == "Experimental";
}

void LoadWeaponCatalog() {
    g_weapons.clear();

    std::vector<wchar_t> buffer(65536);

    GetPrivateProfileSectionW(
        L"WeaponCatalog",
        buffer.data(),
        static_cast<DWORD>(buffer.size()),
        g_iniPath.c_str());

    const wchar_t* p = buffer.data();

    while (*p) {
        const std::wstring line = p;
        const std::size_t eq =
            line.find(L'=');

        if (eq != std::wstring::npos &&
            eq > 0) {

            const std::wstring aliasW =
                line.substr(0, eq);

            const std::wstring ridW =
                line.substr(eq + 1);

            WeaponEntry entry{};
            entry.alias = WideToUtf8(aliasW);
            entry.displayName =
                HumanizeAlias(entry.alias);
            entry.rid =
                ParseDisplayRid(ridW);

            entry.role = WideToUtf8(
                ReadIniW(
                    L"WeaponRole",
                    aliasW.c_str(),
                    L"Unknown"));

            entry.status = WideToUtf8(
                ReadIniW(
                    L"WeaponValidation",
                    aliasW.c_str(),
                    L"Experimental"));

            if (!IsKnownStatus(
                    entry.status)) {
                entry.status =
                    "Experimental";
            }

            g_weapons.push_back(
                std::move(entry));
        }

        p += line.size() + 1;
    }

    std::sort(
        g_weapons.begin(),
        g_weapons.end(),
        [](const WeaponEntry& a,
           const WeaponEntry& b) {

            if (a.role != b.role) {
                return a.role < b.role;
            }

            return a.displayName <
                   b.displayName;
        });

    if (g_selectedWeapon >=
        static_cast<int>(
            g_weapons.size())) {
        g_selectedWeapon = -1;
    }
}


void LoadRuntimeCatalog() {
    g_runtimeCatalog.clear();

    std::vector<wchar_t> buffer(32768);

    GetPrivateProfileSectionW(
        L"RuntimeCatalog",
        buffer.data(),
        static_cast<DWORD>(buffer.size()),
        g_iniPath.c_str());

    const wchar_t* p = buffer.data();

    while (*p) {
        const std::wstring line = p;
        const std::size_t eq =
            line.find(L'=');

        if (eq != std::wstring::npos &&
            eq > 0) {

            const std::wstring aliasW =
                line.substr(0, eq);

            const std::wstring ridW =
                line.substr(eq + 1);

            RuntimeEntry entry{};
            entry.alias = WideToUtf8(aliasW);
            entry.displayName =
                HumanizeAlias(entry.alias);
            entry.rid =
                ParseDisplayRid(ridW);

            entry.category = WideToUtf8(
                ReadIniW(
                    L"RuntimeCategory",
                    aliasW.c_str(),
                    L"Runtime Item"));

            if (entry.rid) {
                g_runtimeCatalog.push_back(
                    std::move(entry));
            }
        }

        p += line.size() + 1;
    }

    for (const auto& candidate : kExperimentalWeaponCandidates) {
        const bool present = std::any_of(g_runtimeCatalog.begin(), g_runtimeCatalog.end(), [&](const RuntimeEntry& item) {
            return item.rid == candidate.rid || _stricmp(item.alias.c_str(), candidate.alias) == 0;
        });
        if (!present) g_runtimeCatalog.push_back({candidate.alias, candidate.label, "Weapon / TEST", candidate.rid});
    }

    std::sort(
        g_runtimeCatalog.begin(),
        g_runtimeCatalog.end(),
        [](const RuntimeEntry& a,
           const RuntimeEntry& b) {

            if (a.category != b.category) {
                return a.category < b.category;
            }

            return a.displayName <
                   b.displayName;
        });
}

void LoadProfile(
    const wchar_t* loadoutSection,
    const wchar_t* ammoSection,
    ProfileUi& profile) {

    const bool automatic =
        _wcsicmp(
            loadoutSection,
            L"AutoLoadout") == 0;

    profile.qPistol = WideToUtf8(
        ReadIniW(
            loadoutSection,
            L"QPistol",
            L"QPistolSilenced"));

    profile.oneHanded = WideToUtf8(
        ReadIniW(
            loadoutSection,
            L"OneHanded",
            automatic
                ? L"None"
                : L"MachinePistolHighRecoil"));

    profile.twoHanded = WideToUtf8(
        ReadIniW(
            loadoutSection,
            L"TwoHanded",
            automatic
                ? L"None"
                : L"ShotgunSemiAuto"));

    const int defaults[6] = {
        10, 30, 30, 8, 5, 8
    };

    for (int i = 0; i < 6; ++i) {
        profile.ammo[
            static_cast<std::size_t>(i)] =
            std::clamp(
                static_cast<int>(
                    GetPrivateProfileIntW(
                        ammoSection,
                        kAmmoKeysW[i],
                        defaults[i],
                        g_iniPath.c_str())),
                0,
                100000);
    }
}

void LoadUiFromIni() {
    LoadWeaponCatalog();
    LoadRuntimeCatalog();
    LoadOverlayToggleKeyFromIni();

    g_autoEnabledUi =
        GetPrivateProfileIntW(
            L"Auto",
            L"Enabled",
            0,
            g_iniPath.c_str()) != 0;

    LoadProfile(
        L"ManualLoadout",
        L"ManualAmmo",
        g_manualUi);

    LoadProfile(
        L"AutoLoadout",
        L"AutoAmmo",
        g_autoUi);

    for (int i = 0; i < 8; ++i) {
        wchar_t section[32]{};
        swprintf_s(section, L"Hotkey_F%d", i + 5);

        const std::wstring fallback =
            Utf8ToWide(g_weaponSlots[static_cast<std::size_t>(i)]);

        g_weaponSlots[static_cast<std::size_t>(i)] =
            WideToUtf8(
                ReadIniW(
                    section,
                    L"Weapon",
                    fallback.c_str()));
    }

    g_uiLoaded = true;
}

void SaveProfile(
    const wchar_t* loadoutSection,
    const wchar_t* ammoSection,
    const ProfileUi& profile) {

    WriteIniW(
        loadoutSection,
        L"QPistol",
        Utf8ToWide(
            profile.qPistol));

    WriteIniW(
        loadoutSection,
        L"OneHanded",
        Utf8ToWide(
            profile.oneHanded));

    WriteIniW(
        loadoutSection,
        L"TwoHanded",
        Utf8ToWide(
            profile.twoHanded));

    for (int i = 0; i < 6; ++i) {
        WriteIniW(
            ammoSection,
            kAmmoKeysW[i],
            std::to_wstring(
                std::clamp(
                    profile.ammo[
                        static_cast<std::size_t>(i)],
                    0,
                    100000)));
    }
}

void SaveWeaponStatuses() {
    for (const auto& weapon :
         g_weapons) {

        WriteIniW(
            L"WeaponValidation",
            Utf8ToWide(
                weapon.alias).c_str(),
            Utf8ToWide(
                weapon.status));
    }
}

void SaveUiToIni() {
    WriteIniW(
        L"Overlay",
        L"ToggleKey",
        Utf8ToWide(
            g_overlayToggleKeyName));

    WriteIniW(
        L"Auto",
        L"Enabled",
        g_autoEnabledUi
            ? L"1"
            : L"0");

    SaveProfile(
        L"ManualLoadout",
        L"ManualAmmo",
        g_manualUi);

    SaveProfile(
        L"AutoLoadout",
        L"AutoAmmo",
        g_autoUi);

    for (int i = 0; i < 8; ++i) {
        wchar_t section[32]{};
        swprintf_s(section, L"Hotkey_F%d", i + 5);

        WriteIniW(
            section,
            L"Weapon",
            Utf8ToWide(
                g_weaponSlots[
                    static_cast<std::size_t>(i)]));
    }

    SaveWeaponStatuses();

    WritePrivateProfileStringW(
        nullptr,
        nullptr,
        nullptr,
        g_iniPath.c_str());

    g_reloadRequested.store(
        true,
        std::memory_order_release);

    g_spawnMessage = "Saved";
}

void ResetProfileDefaults() {
    g_autoEnabledUi = false;

    g_manualUi.qPistol =
        "QPistolSilenced";

    g_manualUi.oneHanded =
        "MachinePistolHighRecoil";

    g_manualUi.twoHanded =
        "ShotgunSemiAuto";

    g_manualUi.ammo = {
        10, 30, 30, 8, 5, 8
    };

    g_autoUi.qPistol =
        "QPistolSilenced";

    g_autoUi.oneHanded =
        "None";

    g_autoUi.twoHanded =
        "None";

    g_autoUi.ammo = {
        10, 30, 30, 8, 5, 8
    };

    g_weaponSlots = {
        "LightPistolNonLethal",
        "Taser",
        "HeavyPistol50Cal",
        "MachinePistolHighRecoil",
        "SMGNonLethal",
        "AssaultRifleNonLethal",
        "ShotgunSemiAuto",
        "ARMilitary"
    };

    SaveUiToIni();
}

const WeaponEntry* FindWeapon(
    const std::string& alias) {

    for (const auto& weapon :
         g_weapons) {

        if (weapon.alias == alias) {
            return &weapon;
        }
    }

    return nullptr;
}

bool RoleMatches(
    const WeaponEntry& weapon,
    const char* role) {

    if (role &&
        std::strcmp(role, "All") == 0) {
        return true;
    }

    return weapon.role == role ||
           weapon.role == "Any";
}

bool LoadoutWeaponVisible(
    const WeaponEntry& weapon) {

    if (weapon.status ==
        "Validated") {
        return true;
    }

    if (weapon.status ==
        "Experimental") {
        return g_showExperimentalLoadout;
    }

    return false;
}

bool WeaponCombo(
    const char* label,
    std::string& selectedAlias,
    const char* role,
    bool allowOff = false) {

    const WeaponEntry* current =
        FindWeapon(selectedAlias);

    const bool isOff =
        selectedAlias == "None" ||
        selectedAlias == "Off";

    const char* preview =
        isOff
            ? "Off"
            : current
                ? current->displayName.c_str()
                : selectedAlias.c_str();

    bool changed = false;

    if (ImGui::BeginCombo(
            label,
            preview)) {

        if (allowOff) {
            const bool selected = isOff;

            if (ImGui::Selectable(
                    "Off##qpistol_off",
                    selected)) {

                selectedAlias = "None";
                changed = true;
            }

            if (selected) {
                ImGui::SetItemDefaultFocus();
            }

            ImGui::Separator();
        }

        for (const auto& weapon :
             g_weapons) {

            if (!RoleMatches(
                    weapon,
                    role) ||
                !LoadoutWeaponVisible(
                    weapon)) {
                continue;
            }

            const bool selected =
                weapon.alias ==
                selectedAlias;

            std::string itemLabel =
                weapon.displayName +
                "##" +
                label +
                weapon.alias;

            if (ImGui::Selectable(
                    itemLabel.c_str(),
                    selected)) {

                selectedAlias =
                    weapon.alias;

                changed = true;
            }

            if (selected) {
                ImGui::SetItemDefaultFocus();
            }
        }

        ImGui::EndCombo();
    }

    return changed;
}
void DrawAmmoGrid(
    ProfileUi& profile,
    const char* suffix) {

    if (!ImGui::BeginTable(
            suffix,
            2,
            ImGuiTableFlags_SizingStretchProp |
            ImGuiTableFlags_RowBg)) {
        return;
    }

    ImGui::TableSetupColumn(
        "Ammo type",
        ImGuiTableColumnFlags_WidthStretch);

    ImGui::TableSetupColumn(
        "Amount",
        ImGuiTableColumnFlags_WidthFixed,
        112.0f);

    for (int i = 0;
         i < 6;
         ++i) {

        ImGui::TableNextRow();

        ImGui::TableNextColumn();
        ImGui::AlignTextToFramePadding();
        ImGui::TextUnformatted(
            kAmmoLabels[i]);

        ImGui::TableNextColumn();
        ImGui::SetNextItemWidth(
            100.0f);

        std::string id =
            "##ammo_" +
            std::to_string(i) +
            suffix;

        // No tiny +/- steppers: a clean numeric field is easier to read
        // and cannot be clipped in narrow profile columns.
        ImGui::InputInt(
            id.c_str(),
            &profile.ammo[
                static_cast<std::size_t>(i)],
            0,
            0);

        profile.ammo[
            static_cast<std::size_t>(i)] =
            std::clamp(
                profile.ammo[
                    static_cast<std::size_t>(i)],
                0,
                100000);
    }

    ImGui::EndTable();
}

void DrawProfilePanel(
    const char* title,
    ProfileUi& profile,
    bool automatic) {

    ImGui::PushID(title);

    ImGui::TextUnformatted(title);
    ImGui::Separator();
    ImGui::Spacing();

    if (automatic) {
        ImGui::Checkbox(
            "Enable automatic loadout",
            &g_autoEnabledUi);

        ImGui::Spacing();
    } else {
        ImGui::TextDisabled(
            "F2 ammo   |   F3 loadout");

        ImGui::Spacing();
    }

    WeaponCombo(
        "Q-Pistol",
        profile.qPistol,
        "QPistol",
        true);

    WeaponCombo(
        "One-handed",
        profile.oneHanded,
        "OneHanded",
        true);

    WeaponCombo(
        "Two-handed",
        profile.twoHanded,
        "TwoHanded",
        true);

    ImGui::Spacing();
    ImGui::TextUnformatted(
        "Reserve ammo");
    ImGui::Separator();

    DrawAmmoGrid(
        profile,
        automatic
            ? "auto"
            : "manual");

    ImGui::PopID();
}

void DrawLoadoutTab() {
    ImGui::TextWrapped("Choose your three weapon roles and reserve ammunition. Save to apply your changes.");
    ImGui::Spacing();
    const bool wide = ImGui::GetContentRegionAvail().x >= 850.0f;
    if (ImGui::BeginTable("loadout_profiles", wide ? 2 : 1,
            ImGuiTableFlags_SizingStretchSame | ImGuiTableFlags_BordersInnerV)) {
        ImGui::TableNextColumn();
        ImGui::BeginChild("manual_profile", ImVec2(0, 500), ImGuiChildFlags_Borders);
        DrawProfilePanel("MANUAL", g_manualUi, false);
        ImGui::EndChild();
        ImGui::TableNextColumn();
        ImGui::BeginChild("automatic_profile", ImVec2(0, 500), ImGuiChildFlags_Borders);
        DrawProfilePanel("AUTOMATIC", g_autoUi, true);
        ImGui::EndChild();
        ImGui::EndTable();
    }
    ImGui::Spacing();
    ImGui::Checkbox("Show Experimental weapons in loadout lists", &g_showExperimentalLoadout);
    ImGui::TextDisabled("Not Working weapons stay hidden.");
}

std::string Lower(
    std::string value) {

    for (char& c : value) {
        c = static_cast<char>(
            std::tolower(
                static_cast<unsigned char>(c)));
    }

    return value;
}

bool SearchMatches(
    const WeaponEntry& weapon) {

    if (!g_weaponSearch[0]) {
        return true;
    }

    const std::string q =
        Lower(g_weaponSearch);

    return
        Lower(weapon.displayName).find(q) !=
            std::string::npos ||
        Lower(weapon.alias).find(q) !=
            std::string::npos ||
        Lower(weapon.role).find(q) !=
            std::string::npos ||
        Lower(weapon.status).find(q) !=
            std::string::npos;
}

void DrawStatusText(
    const std::string& status) {

    if (status ==
        "Validated") {

        ImGui::TextColored(
            ImVec4(
                0.25f,
                0.86f,
                0.48f,
                1.0f),
            "Validated");

        return;
    }

    if (status ==
        "Not Working") {

        ImGui::TextColored(
            ImVec4(
                0.96f,
                0.30f,
                0.30f,
                1.0f),
            "Not Working");

        return;
    }

    ImGui::TextColored(
        ImVec4(
            0.96f,
            0.67f,
            0.24f,
            1.0f),
        "Experimental");
}

bool QueueOverlaySpawn(
    std::uint64_t displayRid,
    const std::string& label);

void DrawCatalogWeaponsTab() {
    ImGui::SetNextItemWidth(
        280.0f);

    ImGui::InputTextWithHint(
        "##weapon_search",
        "Search weapons...",
        g_weaponSearch,
        sizeof(g_weaponSearch));

    ImGui::SameLine();

    ImGui::TextDisabled(
        "Select a weapon, then Spawn Weapon");

    ImGui::Spacing();

    const float detailHeight =
        120.0f;

    if (ImGui::BeginTable(
            "weapon_catalog",
            4,
            ImGuiTableFlags_RowBg |
            ImGuiTableFlags_Borders |
            ImGuiTableFlags_ScrollY |
            ImGuiTableFlags_Resizable,
            ImVec2(
                0.0f,
                320.0f))) {

        ImGui::TableSetupColumn(
            "Weapon",
            ImGuiTableColumnFlags_WidthStretch,
            1.6f);

        ImGui::TableSetupColumn(
            "Role",
            ImGuiTableColumnFlags_WidthFixed,
            120.0f);

        ImGui::TableSetupColumn(
            "Status",
            ImGuiTableColumnFlags_WidthFixed,
            115.0f);

        ImGui::TableSetupColumn(
            "RID",
            ImGuiTableColumnFlags_WidthFixed,
            170.0f);

        ImGui::TableHeadersRow();

        for (int i = 0;
             i < static_cast<int>(
                 g_weapons.size());
             ++i) {

            const WeaponEntry& weapon =
                g_weapons[
                    static_cast<std::size_t>(i)];

            if (!SearchMatches(weapon)) {
                continue;
            }

            ImGui::TableNextRow();

            ImGui::TableNextColumn();

            const bool selected =
                i == g_selectedWeapon;

            std::string selectable =
                weapon.displayName +
                "##weapon_" +
                std::to_string(i);

            if (ImGui::Selectable(
                    selectable.c_str(),
                    selected,
                    ImGuiSelectableFlags_SpanAllColumns)) {

                g_selectedWeapon = i;
                g_spawnMessage.clear();
            }

            ImGui::TableNextColumn();

            ImGui::TextUnformatted(
                weapon.role.c_str());

            ImGui::TableNextColumn();

            DrawStatusText(
                weapon.status);

            ImGui::TableNextColumn();

            ImGui::Text(
                "%016llX",
                static_cast<unsigned long long>(
                    weapon.rid));
        }

        ImGui::EndTable();
    }

    ImGui::Spacing();

    ImGui::BeginChild(
        "weapon_detail",
        ImVec2(
            0.0f,
            detailHeight),
        ImGuiChildFlags_Borders);

    if (g_selectedWeapon >= 0 &&
        g_selectedWeapon <
        static_cast<int>(
            g_weapons.size())) {

        WeaponEntry& weapon =
            g_weapons[
                static_cast<std::size_t>(
                    g_selectedWeapon)];

        ImGui::Text(
            "%s",
            weapon.displayName.c_str());

        ImGui::SameLine();

        ImGui::TextDisabled(
            "(%s)",
            weapon.alias.c_str());

        ImGui::Spacing();

        ImGui::TextUnformatted(
            "Status");

        ImGui::SameLine();

        ImGui::SetNextItemWidth(
            155.0f);

        if (ImGui::BeginCombo(
                "##weapon_status",
                weapon.status.c_str())) {

            const char* statuses[] = {
                "Validated",
                "Not Working",
                "Experimental"
            };

            for (const char* status :
                 statuses) {

                const bool selected =
                    weapon.status ==
                    status;

                if (ImGui::Selectable(
                        status,
                        selected)) {

                    weapon.status =
                        status;
                }

                if (selected) {
                    ImGui::SetItemDefaultFocus();
                }
            }

            ImGui::EndCombo();
        }

        ImGui::SameLine();

        if (ImGui::Button(
                "Spawn Weapon",
                ImVec2(
                    155.0f,
                    32.0f))) {

            QueueOverlaySpawn(
                weapon.rid,
                weapon.displayName);
        }

        if (!g_spawnMessage.empty()) {
            ImGui::SameLine();

            ImGui::TextDisabled(
                "%s",
                g_spawnMessage.c_str());
        }

    } else {

        ImGui::TextDisabled(
            "Select a weapon from the list.");
    }

    ImGui::EndChild();
}


bool IsCataloguedRid(std::uint64_t rid) {
    for (const auto& weapon : g_weapons) {
        if (weapon.rid == rid) {
            return true;
        }
    }
    return false;
}

const RuntimeEntry* FindRuntimeEntryByRid(
    std::uint64_t rid) {

    for (const auto& entry :
         g_runtimeCatalog) {

        if (entry.rid == rid) {
            return &entry;
        }
    }

    return nullptr;
}

bool IsCurrentRuntimeRid(
    std::uint64_t rid,
    const std::vector<std::uint64_t>& current) {

    return std::find(
               current.begin(),
               current.end(),
               rid) != current.end();
}

bool QueueOverlaySpawn(
    std::uint64_t displayRid,
    const std::string& label) {

    if (!g_playerReady.load(
            std::memory_order_acquire)) {

        g_spawnMessage =
            "Player not ready";
        return false;
    }

    if (!displayRid) {
        g_spawnMessage =
            "Invalid RID";
        return false;
    }

    std::uint64_t expected = 0;

    if (g_spawnRequest
            .compare_exchange_strong(
                expected,
                displayRid,
                std::memory_order_acq_rel)) {

        g_spawnMessage =
            "Queued: " + label;
        return true;
    }

    g_spawnMessage =
        "Spawn request already pending";
    return false;
}

bool QueueDiscoveryTest(std::uint64_t rid, const std::string& label,
    const std::vector<std::uint64_t>& current) {
    if (IsExperimentalWeaponCandidate(rid) && !IsCurrentRuntimeRid(rid, current)) {
        g_spawnMessage = "No active source here. Refresh discovery or try another level.";
        return false;
    }
    return QueueOverlaySpawn(rid, label);
}

void DrawRuntimeDiscoveryTab() {
    std::vector<std::uint64_t> current;
    std::vector<std::uint64_t> session;

    {
        std::lock_guard<std::mutex> lock(
            g_runtimeRidMutex);

        current =
            g_currentRuntimeRids;

        session =
            g_sessionRuntimeRids;
    }

    std::vector<std::uint64_t> runtimeItems;

    for (const std::uint64_t rid :
         session) {

        if (!IsCataloguedRid(rid)) {
            runtimeItems.push_back(rid);
        }
    }

    ImGui::Checkbox("Show experimental resource IDs", &g_showExperimentalResourceIds);
    ImGui::SameLine();
    if (ImGui::Button("Refresh current-level discovery"))
        g_discoveryRefreshRequested.store(true, std::memory_order_release);
    if (g_showExperimentalResourceIds) {
        for (const auto& candidate : kExperimentalWeaponCandidates) {
            if (!IsCataloguedRid(candidate.rid)) runtimeItems.push_back(candidate.rid);
        }
    }

    std::sort(
        runtimeItems.begin(),
        runtimeItems.end());

    runtimeItems.erase(
        std::unique(
            runtimeItems.begin(),
            runtimeItems.end()),
        runtimeItems.end());

    std::size_t knownSession = 0;
    std::size_t unknownSession = 0;
    std::size_t unknownCurrent = 0;

    for (const std::uint64_t rid :
         runtimeItems) {

        if (std::find(session.begin(), session.end(), rid) == session.end()) continue;
        if (FindRuntimeEntryByRid(rid)) {
            ++knownSession;
        } else {
            ++unknownSession;
        }
    }

    for (const std::uint64_t rid :
         current) {

        if (!IsCataloguedRid(rid) &&
            !FindRuntimeEntryByRid(rid)) {
            ++unknownCurrent;
        }
    }

    ImGui::Text(
        "Current level graphs: %zu",
        current.size());

    ImGui::SameLine();
    ImGui::TextDisabled("|");

    ImGui::SameLine();
    ImGui::Text(
        "Known runtime items: %zu",
        knownSession);

    ImGui::SameLine();
    ImGui::TextDisabled("|");

    ImGui::SameLine();
    ImGui::Text(
        "Unknown current/session: %zu / %zu",
        unknownCurrent,
        unknownSession);

    ImGui::Spacing();

    ImGui::TextWrapped(
        "Live discovery and experimental resource IDs use the existing item-source path. "
        "Resource-only candidates need an active source in this level before testing. "
        "They are not added to your automatic loadout; unknown live IDs stay visible.");

    ImGui::Spacing();

    if (ImGui::BeginTable(
            "runtime_discovery",
            5,
            ImGuiTableFlags_RowBg |
            ImGuiTableFlags_Borders |
            ImGuiTableFlags_ScrollY |
            ImGuiTableFlags_Resizable,
            ImVec2(0.0f, 350.0f))) {

        ImGui::TableSetupColumn(
            "Item",
            ImGuiTableColumnFlags_WidthStretch,
            1.5f);

        ImGui::TableSetupColumn(
            "Type",
            ImGuiTableColumnFlags_WidthFixed,
            105.0f);

        ImGui::TableSetupColumn(
            "Current level",
            ImGuiTableColumnFlags_WidthFixed,
            105.0f);

        ImGui::TableSetupColumn(
            "State",
            ImGuiTableColumnFlags_WidthFixed,
            105.0f);

        ImGui::TableSetupColumn(
            "RID",
            ImGuiTableColumnFlags_WidthFixed,
            170.0f);

        ImGui::TableHeadersRow();

        for (const std::uint64_t rid :
             runtimeItems) {

            const RuntimeEntry* entry =
                FindRuntimeEntryByRid(rid);

            char ridText[32]{};
            sprintf_s(
                ridText,
                "%016llX",
                static_cast<unsigned long long>(rid));

            const std::string displayName =
                entry
                    ? entry->displayName
                    : std::string("Unknown runtime item");

            const std::string category =
                entry
                    ? entry->category
                    : std::string("Unknown");

            ImGui::TableNextRow();
            ImGui::TableNextColumn();

            const bool selected =
                g_selectedDiscoveryRid == rid;

            std::string selectable =
                displayName +
                "##runtime_" +
                ridText;

            if (ImGui::Selectable(
                    selectable.c_str(),
                    selected,
                    ImGuiSelectableFlags_SpanAllColumns)) {

                g_selectedDiscoveryRid = rid;
                g_spawnMessage.clear();
            }

            ImGui::TableNextColumn();
            ImGui::TextUnformatted(
                category.c_str());

            ImGui::TableNextColumn();

            if (IsCurrentRuntimeRid(
                    rid,
                    current)) {

                ImGui::TextColored(
                    ImVec4(
                        0.25f,
                        0.86f,
                        0.48f,
                        1.0f),
                    "Present");

            } else {

                ImGui::TextDisabled(
                    IsExperimentalWeaponCandidate(rid) ? "Not loaded here" : "Seen earlier");
            }

            ImGui::TableNextColumn();

            if (entry) {
                ImGui::TextColored(
                    ImVec4(
                        0.25f,
                        0.70f,
                        1.0f,
                        1.0f),
                    IsExperimentalWeaponCandidate(rid) ? "Experimental" : "Identified");
            } else {
                ImGui::TextColored(
                    ImVec4(
                        0.96f,
                        0.67f,
                        0.24f,
                        1.0f),
                    "Uncatalogued");
            }

            ImGui::TableNextColumn();
            ImGui::Text(
                "%016llX",
                static_cast<unsigned long long>(rid));
        }

        ImGui::EndTable();
    }

    ImGui::Spacing();

    ImGui::BeginChild(
        "runtime_discovery_detail",
        ImVec2(0.0f, 105.0f),
        ImGuiChildFlags_Borders);

    if (g_selectedDiscoveryRid) {
        const RuntimeEntry* selectedEntry =
            FindRuntimeEntryByRid(
                g_selectedDiscoveryRid);

        if (selectedEntry) {
            ImGui::TextUnformatted(
                selectedEntry->displayName.c_str());

            ImGui::SameLine();

            ImGui::TextDisabled(
                "(%s)",
                selectedEntry->category.c_str());
        } else {
            ImGui::TextUnformatted(
                "Unknown runtime item");
        }

        ImGui::Text(
            "Runtime RID: %016llX",
            static_cast<unsigned long long>(
                g_selectedDiscoveryRid));

        ImGui::SameLine();

        if (ImGui::Button(
                "Spawn Weapon",
                ImVec2(
                    155.0f,
                    32.0f))) {

            std::string label;

            if (selectedEntry) {
                label =
                    selectedEntry->displayName;
            } else {
                char textRid[64]{};
                sprintf_s(
                    textRid,
                    "Runtime RID %016llX",
                    static_cast<unsigned long long>(
                        g_selectedDiscoveryRid));
                label = textRid;
            }

            QueueDiscoveryTest(
                g_selectedDiscoveryRid,
                label, current);
        }

        if (!g_spawnMessage.empty()) {
            ImGui::SameLine();

            ImGui::TextDisabled(
                "%s",
                g_spawnMessage.c_str());
        }

    } else {

        ImGui::TextDisabled(
            "Select a runtime item.");
    }

    ImGui::EndChild();
}

void DrawDebugTab() {
    if (ImGui::BeginTabBar(
            "weapon_subtabs")) {

        if (ImGui::BeginTabItem(
                "Catalog")) {

            DrawCatalogWeaponsTab();
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem(
                "Runtime Discovery")) {

            DrawRuntimeDiscoveryTab();
            ImGui::EndTabItem();
        }

        ImGui::EndTabBar();
    }
}

void DrawWeaponsTab() {
    ImGui::TextUnformatted(
        "Weapon slots");

    ImGui::SameLine();

    ImGui::TextDisabled(
        "F5-F12");

    ImGui::Spacing();

    ImGui::TextWrapped(
        "Choose the weapon assigned to each Q Protocol weapon slot. "
        "These use the same validated catalogue as Manual/Automatic loadouts. "
        "Save applies the new F5-F12 configuration immediately.");

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    if (ImGui::BeginTable(
            "weapon_slots",
            2,
            ImGuiTableFlags_SizingStretchProp |
            ImGuiTableFlags_RowBg |
            ImGuiTableFlags_BordersInnerH)) {

        ImGui::TableSetupColumn(
            "Slot",
            ImGuiTableColumnFlags_WidthFixed,
            140.0f);

        ImGui::TableSetupColumn(
            "Weapon",
            ImGuiTableColumnFlags_WidthStretch);

        for (int i = 0; i < 8; ++i) {
            ImGui::TableNextRow();

            ImGui::TableNextColumn();
            ImGui::AlignTextToFramePadding();

            ImGui::Text(
                "Weapon %d  (F%d)",
                i + 1,
                i + 5);

            ImGui::TableNextColumn();
            ImGui::SetNextItemWidth(-1.0f);

            std::string comboId =
                "##weapon_slot_" +
                std::to_string(i);

            WeaponCombo(
                comboId.c_str(),
                g_weaponSlots[
                    static_cast<std::size_t>(i)],
                "All",
                true);
        }

        ImGui::EndTable();
    }

    ImGui::Spacing();

    ImGui::Checkbox(
        "Show Experimental weapons in slot lists",
        &g_showExperimentalLoadout);

    ImGui::SameLine();

    ImGui::TextDisabled(
        "Not Working weapons stay hidden");
}

const char* ControllerButtonLabel(std::uint32_t mask) {
    for(int n=0;n<17;++n)if(experimental::buttonMasks[n]==mask)return experimental::buttonNames[n];
    return "Unknown button";
}

void DrawControllerBinding(unsigned action) {
    using namespace experimental;
    std::lock_guard<std::mutex> lock(settingsMutex);
    ImGui::PushID(static_cast<int>(action));
    const auto& binding=bindings[action];
    std::string label=binding.button?ControllerButtonLabel(binding.button):"Assign";
    if(binding.chord)label=std::string(ControllerButtonLabel(binding.modifier))+" + "+label;
    if(captureAction==static_cast<int>(action))label="Press a button...";
    label+="##controller_binding";
    const float width=(std::max)(60.f,ImGui::GetContentRegionAvail().x-32.f);
    if(ImGui::Button(label.c_str(),ImVec2(width,0))){
        captureAction=static_cast<int>(action);capture={};
        captureDeadline=GetTickCount64()+15000;pending.store(0);result.store(0);
        g_captureOverlayToggleKey.store(false,std::memory_order_release);
    }
    if(binding.button){
        ImGui::SameLine();
        if(ImGui::SmallButton("X")){
            captureAction=-1;bindings[action]={};++revision;result.store(Save()?4:5);
        }
        if(ImGui::IsItemHovered())ImGui::SetTooltip("Remove this controller binding");
    }
    for(unsigned other=0;other<ActionCount;++other)if(other!=action && binding.button &&
        binding.button==bindings[other].button && binding.chord==bindings[other].chord &&
        (!binding.chord || binding.modifier==bindings[other].modifier)){
        ImGui::TextWrapped("Conflict with %s",names[other]);break;
    }
    ImGui::PopID();
}

void DrawControllerStatus() {
    using namespace experimental;
    std::lock_guard<std::mutex> lock(settingsMutex);
    ImGui::TextUnformatted(connected.load()?"Controller connected":"Controller not detected (XInput)");
    ImGui::TextWrapped("Click a controller binding, then press and release a button. For a combination, hold one button and press another. Assigned bindings are enabled and saved automatically.");
    if(captureAction>=0){
        ImGui::Text("Assigning: %s",names[captureAction]);
        ImGui::SameLine();
        if(ImGui::SmallButton("Cancel")){captureAction=-1;result.store(7);}
    }
    const int message=result.load();
    if(message==4 || message==6)ImGui::TextDisabled("Controller settings saved.");
    if(message==5)ImGui::TextWrapped("Could not save controller settings.");
    if(message==7)ImGui::TextDisabled("Assignment cancelled; previous binding kept.");
}

void DrawAdvancedControllerSettings() {
    using namespace experimental;
    if(!ImGui::TreeNode("Advanced controller settings"))return;
    std::lock_guard<std::mutex> lock(settingsMutex);
    bool changed=ImGui::Checkbox("Enable controller bindings",&enabled);
    changed=ImGui::Checkbox("Detect controller automatically",&automatic)||changed;
    if(!automatic)changed=ImGui::SliderInt("Controller index",&controller,0,3)||changed;
    if(detected.load()>=0)ImGui::Text("Connected controller slot: %d",detected.load());
    ImGui::TextWrapped("Mapped buttons can also activate their normal game actions. Gameplay bindings run with this menu closed.");
    for(unsigned i=0;i<ActionCount;++i){
        ImGui::PushID(static_cast<int>(i));
        if(ImGui::TreeNode(names[i])){
            changed=ImGui::Checkbox("Combination",&bindings[i].chord)||changed;
            auto choose=[&](const char* label,std::uint32_t& value){
                int selected=0;
                for(int n=0;n<17;++n)if(buttonMasks[n]==value)selected=n;
                if(ImGui::Combo(label,&selected,buttonNames,17)){value=buttonMasks[selected];return true;}
                return false;
            };
            changed=choose("Action button",bindings[i].button)||changed;
            if(bindings[i].chord)changed=choose("Hold modifier",bindings[i].modifier)||changed;
            if(bindings[i].chord && bindings[i].button==bindings[i].modifier)
                ImGui::TextWrapped("Choose different action and modifier buttons.");
            ImGui::TreePop();
        }
        ImGui::PopID();
    }
    if(changed)++revision;
    if(ImGui::Button("Save controller settings"))result.store(Save()?4:5);
    ImGui::TreePop();
}

void DrawExperimentalTab() {
    using namespace experimental;
    ImGui::TextWrapped("NATIVE WEAPON LAB - TEST ONLY. One request per click. No automatic retry. Close this menu to observe the result; published is not proof of a recoverable weapon.");
    {
        std::lock_guard<std::mutex> lock(worldlab::mutex);
        ImGui::Checkbox("Arm native experiments (this session)",&worldlab::armed);
        const char* groundMethods[]={"G1: native completion + world event","G2: owned ordinary completion + world event"};
        const char* dropMethods[]={"D1: world transfer event","D2: HumanDrop request (may require unequip)"};
        ImGui::Combo("Ground method",&worldlab::groundMethod,groundMethods,2);
        ImGui::Combo("Drop method",&worldlab::dropMethod,dropMethods,2);
        ImGui::SliderFloat("Forward distance",&worldlab::distance,0.5f,3.f,"%.2f m");
        ImGui::SliderFloat("Height above Bond origin",&worldlab::lift,0.1f,0.8f,"%.2f m");
        ImGui::TextWrapped("No floor raycast. Do not test near walls, stairs or ledges. D2 is a separate native request; its player behavior is not established.");
        ImGui::Text("Ground RID: %016llX (0 = configured AUTO Q-Pistol)",static_cast<unsigned long long>(worldlab::displayRid));
        if(ImGui::Button("Use selected Discovery weapon"))worldlab::displayRid=g_selectedDiscoveryRid;
        ImGui::SameLine();if(ImGui::Button("Use configured Q-Pistol"))worldlab::displayRid=0;
        ImGui::TextWrapped("%s",worldlab::status.c_str());
    }
    if(ImGui::Button("Spawn one weapon on ground"))worldlab::Queue(false,GetTickCount64());
    ImGui::SameLine();if(ImGui::Button("Drop equipped weapon once"))worldlab::Queue(true,GetTickCount64());
    ImGui::SeparatorText("Experimental shortcuts");
    if(ImGui::BeginTable("experimental_bindings",2,ImGuiTableFlags_RowBg|ImGuiTableFlags_SizingStretchProp)){
        ImGui::TableSetupColumn("Action");ImGui::TableSetupColumn("Controller");ImGui::TableHeadersRow();
        for(unsigned action : {experimental::Ground,experimental::Drop}){
            ImGui::TableNextRow();ImGui::TableNextColumn();ImGui::TextWrapped("%s",experimental::names[action]);
            ImGui::TableNextColumn();DrawControllerBinding(action);
        }
        ImGui::EndTable();
    }
}

void DrawHotkeysTab() {
    DrawControllerStatus();
    ImGui::Spacing();
    const unsigned actions[]={experimental::Menu,experimental::License,experimental::Ammo,experimental::Loadout,
        experimental::Swap,experimental::Weapon1,experimental::Weapon2,experimental::Weapon3,experimental::Weapon4,
        experimental::Weapon5,experimental::Weapon6,experimental::Weapon7,experimental::Weapon8};
    if(ImGui::BeginTable("hotkeys",3,ImGuiTableFlags_RowBg|ImGuiTableFlags_BordersInnerH|ImGuiTableFlags_SizingStretchProp)){
        ImGui::TableSetupColumn("Action",ImGuiTableColumnFlags_WidthStretch,1.f);
        ImGui::TableSetupColumn("Keyboard",ImGuiTableColumnFlags_WidthFixed,100.f);
        ImGui::TableSetupColumn("Controller",ImGuiTableColumnFlags_WidthStretch,1.8f);
        ImGui::TableHeadersRow();
        for(unsigned row=0;row<13;++row){
            const unsigned action=actions[row];
            ImGui::TableNextRow();ImGui::TableNextColumn();ImGui::TextWrapped("%s",experimental::names[action]);
            ImGui::TableNextColumn();
            if(row==0){
                const bool capturing=g_captureOverlayToggleKey.load(std::memory_order_acquire);
                const std::string label=(capturing?std::string("Press key..."):g_overlayToggleKeyName)+"##overlay_toggle";
                if(ImGui::Button(label.c_str(),ImVec2(-1,0))){
                    const bool next=!capturing;
                    g_captureOverlayToggleKey.store(next,std::memory_order_release);
                    if(next){
                        std::lock_guard<std::mutex> lock(experimental::settingsMutex);
                        experimental::captureAction=-1;
                        g_spawnMessage="Press a key for Overlay Toggle";
                    }
                }
                if(capturing)CaptureOverlayToggleKey();
                if(ImGui::IsItemHovered())ImGui::SetTooltip("Click to change the menu key. Esc cancels.");
            }else ImGui::Text("F%u",row);
            ImGui::TableNextColumn();DrawControllerBinding(action);
        }
        ImGui::EndTable();
    }
    ImGui::Spacing();
    DrawAdvancedControllerSettings();
}

void DrawUpdatesTab() {
    const auto update = updates::Snapshot();
    bool startup = updates::CheckAtStart(), beta = updates::Beta();
    ImGui::SeparatorText("Mod updates");
    ImGui::TextWrapped("Check GitHub for a compatible build. Updates are installed only after you close the game.");
    ImGui::Spacing();
    ImGui::BeginDisabled(update.busy || update.queued);
    if (ImGui::Checkbox("Check updates at start", &startup)) {
        updates::SetOptions(startup,beta);
        if (startup) updates::Check();
    }
    ImGui::TextDisabled("One background check when the mod starts. No automatic installation.");
    if (ImGui::Checkbox("Beta builds", &beta)) {
        updates::SetOptions(startup,beta);
        updates::Check();
    }
    ImGui::TextDisabled("OFF: stable releases  |  ON: stable and experimental builds");
    ImGui::EndDisabled();
    ImGui::Spacing();
    ImGui::SeparatorText("Version and status");
    ImGui::Text("Installed: %s", updates::Version);
    ImGui::TextDisabled("Internal build: %d", updates::Build);
    ImGui::Text("Channel: %s", beta ? "Beta" : "Stable");
    if (!update.version.empty()) ImGui::Text("Available: %s", update.version.c_str());
    ImGui::TextWrapped("%s", update.message.c_str());
    ImGui::Spacing();
    ImGui::BeginDisabled(update.busy || update.queued);
    if (ImGui::Button("Check now", ImVec2(190, 36))) updates::Check();
    ImGui::EndDisabled();
    ImGui::BeginDisabled(update.busy || update.queued || !update.available);
    if (ImGui::Button("Update on exit", ImVec2(190,36))) ImGui::OpenPopup("Confirm Q Protocol update");
    ImGui::EndDisabled();
    if (update.queued && ImGui::Button("Cancel scheduled update", ImVec2(240,36))) updates::Cancel();
    ImGui::Spacing();
    ImGui::TextWrapped("Your personal INI is kept. Previous binaries are backed up before replacement. Changing channels never installs a build or downgrades the mod.");
    ImGui::TextDisabled("Update preferences are saved immediately.");
    if (ImGui::BeginPopupModal("Confirm Q Protocol update", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::Text("Install %s after closing the game?", update.version.c_str());
        ImGui::TextUnformatted("Your INI will be kept and previous binaries backed up.");
        if (ImGui::Button("Confirm update", ImVec2(160,34))) {
            updates::InstallOnExit(); ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (ImGui::Button("Cancel", ImVec2(110,34))) ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }
}

void DrawFooter() {
    ImGui::Separator();

    if (ImGui::Button(
            "Save",
            ImVec2(
                105.0f,
                34.0f))) {

        SaveUiToIni();
    }

    ImGui::SameLine();

    if (ImGui::Button(
            "Reload",
            ImVec2(
                105.0f,
                34.0f))) {

        LoadUiFromIni();

        g_reloadRequested.store(
            true,
            std::memory_order_release);

        g_spawnMessage =
            "Reloaded";
    }

    ImGui::SameLine();

    if (ImGui::Button(
            "Defaults",
            ImVec2(
                105.0f,
                34.0f))) {

        ResetProfileDefaults();

        g_spawnMessage =
            "Profile defaults restored";
    }

    ImGui::SameLine();

    ImGui::TextDisabled(
        "%s closes Q Protocol",
        g_overlayToggleKeyName.c_str());
}

void ApplyStyle() {
    ImGuiStyle& style =
        ImGui::GetStyle();

    style.WindowPadding =
        ImVec2(18.0f, 16.0f);

    style.FramePadding =
        ImVec2(10.0f, 7.0f);

    style.ItemSpacing =
        ImVec2(10.0f, 9.0f);

    style.ItemInnerSpacing =
        ImVec2(7.0f, 6.0f);

    style.WindowRounding = 7.0f;
    style.ChildRounding = 5.0f;
    style.FrameRounding = 4.0f;
    style.PopupRounding = 4.0f;
    style.ScrollbarRounding = 8.0f;
    style.GrabRounding = 4.0f;
    style.TabRounding = 4.0f;

    style.WindowBorderSize = 1.0f;
    style.ChildBorderSize = 1.0f;

    ImVec4* c =
        style.Colors;

    c[ImGuiCol_Text] =
        ImVec4(
            0.92f,
            0.94f,
            0.97f,
            1.00f);

    c[ImGuiCol_TextDisabled] =
        ImVec4(
            0.65f,
            0.71f,
            0.79f,
            1.00f);

    c[ImGuiCol_WindowBg] =
        ImVec4(
            0.035f,
            0.043f,
            0.058f,
            0.97f);

    c[ImGuiCol_ChildBg] =
        ImVec4(
            0.055f,
            0.067f,
            0.090f,
            0.96f);

    c[ImGuiCol_PopupBg] =
        ImVec4(
            0.050f,
            0.060f,
            0.080f,
            0.99f);

    c[ImGuiCol_Border] =
        ImVec4(
            0.16f,
            0.26f,
            0.39f,
            0.95f);

    c[ImGuiCol_FrameBg] =
        ImVec4(
            0.075f,
            0.095f,
            0.130f,
            1.00f);

    c[ImGuiCol_FrameBgHovered] =
        ImVec4(
            0.11f,
            0.17f,
            0.25f,
            1.00f);

    c[ImGuiCol_FrameBgActive] =
        ImVec4(
            0.13f,
            0.20f,
            0.30f,
            1.00f);

    c[ImGuiCol_CheckMark] =
        ImVec4(
            0.22f,
            0.62f,
            1.00f,
            1.00f);

    c[ImGuiCol_Button] =
        ImVec4(
            0.08f,
            0.30f,
            0.56f,
            1.00f);

    c[ImGuiCol_ButtonHovered] =
        ImVec4(
            0.10f,
            0.42f,
            0.76f,
            1.00f);

    c[ImGuiCol_ButtonActive] =
        ImVec4(
            0.08f,
            0.34f,
            0.64f,
            1.00f);

    c[ImGuiCol_Header] =
        ImVec4(
            0.08f,
            0.30f,
            0.56f,
            0.70f);

    c[ImGuiCol_HeaderHovered] =
        ImVec4(
            0.10f,
            0.42f,
            0.76f,
            0.88f);

    c[ImGuiCol_HeaderActive] =
        ImVec4(
            0.08f,
            0.34f,
            0.64f,
            1.00f);

    c[ImGuiCol_Tab] =
        ImVec4(
            0.055f,
            0.070f,
            0.100f,
            1.00f);

    c[ImGuiCol_TabHovered] =
        ImVec4(
            0.10f,
            0.42f,
            0.76f,
            1.00f);

    c[ImGuiCol_TabSelected] =
        ImVec4(
            0.08f,
            0.30f,
            0.56f,
            1.00f);
}

RECT GetVirtualScreenRect() {
    RECT rc{};
    rc.left =
        GetSystemMetrics(
            SM_XVIRTUALSCREEN);

    rc.top =
        GetSystemMetrics(
            SM_YVIRTUALSCREEN);

    rc.right =
        rc.left +
        GetSystemMetrics(
            SM_CXVIRTUALSCREEN);

    rc.bottom =
        rc.top +
        GetSystemMetrics(
            SM_CYVIRTUALSCREEN);

    return rc;
}

void AcquireOverlayCursorClip() {
    std::lock_guard<std::mutex> lock(
        g_cursorMutex);

    if (g_cursorClipLease) {
        return;
    }

    RECT current{};
    const BOOL gotClip =
        GetClipCursor(
            &current);

    if (gotClip) {
        g_savedCursorClip =
            current;

        const RECT virtualScreen =
            GetVirtualScreenRect();

        g_cursorClipWasRestricted =
            !EqualRect(
                &current,
                &virtualScreen);
    } else {
        g_cursorClipWasRestricted =
            false;
    }

    if (ClipCursor(nullptr)) {
        g_cursorClipLease = true;

        Log(
            "[OVERLAY] A21 cursor clip released while the floating window is open.");
    } else {
        Log(
            "[OVERLAY] A21 ClipCursor release failed: Win32=%lu",
            static_cast<unsigned long>(
                GetLastError()));
    }
}

void ReleaseOverlayCursorClip() {
    std::lock_guard<std::mutex> lock(
        g_cursorMutex);

    if (!g_cursorClipLease) {
        return;
    }

    BOOL ok = FALSE;

    if (g_cursorClipWasRestricted) {
        ok =
            ClipCursor(
                &g_savedCursorClip);
    } else {
        ok =
            ClipCursor(nullptr);
    }

    if (!ok) {
        Log(
            "[OVERLAY] A21 cursor clip restore failed: Win32=%lu",
            static_cast<unsigned long>(
                GetLastError()));
    }

    g_cursorClipLease = false;
    g_cursorClipWasRestricted = false;
    g_savedCursorClip = {};
}

void DrawOverlayWindow() {
    if (!g_uiLoaded) {
        LoadUiFromIni();
    }

    ImGuiIO& io =
        ImGui::GetIO();

    ImGuiViewport* viewport =
        ImGui::GetMainViewport();

    const ImVec2 workPos =
        viewport
            ? viewport->WorkPos
            : ImVec2(0.0f, 0.0f);

    const ImVec2 workSize =
        viewport
            ? viewport->WorkSize
            : io.DisplaySize;

    const float maxWidth =
        (std::max)(
            320.0f,
            workSize.x - 32.0f);

    const float maxHeight =
        (std::max)(
            260.0f,
            workSize.y - 32.0f);

    const float minWidth =
        (std::min)(
            640.0f,
            maxWidth);

    const float minHeight =
        (std::min)(
            460.0f,
            maxHeight);

    // A25: show the entire Loadout profile and the bottom actions
    // on first open, rather than opening a 650 px high scrolling panel.
    // Keep the floating size bounded by the actual display work area.
    const ImVec2 defaultSize(
        (std::min)(
            1000.0f,
            maxWidth),
        (std::min)(
            850.0f,
            maxHeight));

    const ImVec2 defaultPos(
        workPos.x +
            workSize.x * 0.5f,
        workPos.y +
            workSize.y * 0.5f);

    // A21 compatibility UI:
    // use a conventional floating ImGui window. Position and size are only
    // seeded once, then the user can move/resize the panel normally.
    ImGui::SetNextWindowPos(
        defaultPos,
        ImGuiCond_FirstUseEver,
        ImVec2(0.5f, 0.5f));

    ImGui::SetNextWindowSize(
        defaultSize,
        ImGuiCond_FirstUseEver);

    ImGui::SetNextWindowSizeConstraints(
        ImVec2(
            minWidth,
            minHeight),
        ImVec2(
            maxWidth,
            maxHeight));

    bool keepOpen = true;

    const ImGuiWindowFlags flags =
        ImGuiWindowFlags_NoCollapse |
        ImGuiWindowFlags_NoSavedSettings;

    if (!ImGui::Begin(
            "Q Protocol",
            &keepOpen,
            flags)) {

        ImGui::End();

        if (!keepOpen) {
            g_requestedVisible.store(
                false,
                std::memory_order_release);

            ReleaseOverlayCursorClip();
        }

        return;
    }

    ImGui::TextColored(
        ImVec4(
            0.30f,
            0.70f,
            1.0f,
            1.0f),
        "Q PROTOCOL");

    ImGui::SameLine();

    ImGui::TextDisabled(
        "007 FIRST LIGHT");

    ImGui::SameLine();
    ImGui::TextDisabled("|  %s", updates::Version);
    ImGui::Spacing();
    if (g_playerReady.load(
            std::memory_order_acquire)) {

        ImGui::TextColored(
            ImVec4(
                0.25f,
                0.86f,
                0.48f,
                1.0f),
            "PLAYER READY");

    } else {

        ImGui::TextColored(
            ImVec4(
                0.96f,
                0.48f,
                0.25f,
                1.0f),
            "PLAYER NOT READY");
    }

    ImGui::Separator();

    const auto update = updates::Snapshot();
    if (update.available) {
        ImGui::TextColored(ImVec4(1.0f,0.81f,0.35f,1.0f), "Update available: %s", update.version.c_str());
        ImGui::TextWrapped("Open Updates to review and install it after closing the game.");
    } else if (update.queued) {
        ImGui::TextColored(ImVec4(1.0f,0.81f,0.35f,1.0f), "Update scheduled for game exit");
    }

    // A25: the footer is deliberately outside the scrollable content.
    // It must remain visible after a resize or on lower-height screens.
    // A negative child height reserves the action row at the bottom.
    constexpr float kFooterReserve = 78.0f;
    const bool contentVisible = ImGui::BeginChild(
        "##main_tabs_scroll",
        ImVec2(0.0f, -kFooterReserve),
        ImGuiChildFlags_None);

    if (contentVisible &&
        ImGui::BeginTabBar(
            "main_tabs")) {

        if (ImGui::BeginTabItem(
                "Loadout")) {

            DrawLoadoutTab();
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem(
                "Weapons")) {

            DrawWeaponsTab();
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Controls###Hotkeys")) {
            ImGui::TextWrapped("Keep your familiar F1-F12 actions and choose the menu toggle key.");
            ImGui::Spacing();
            DrawHotkeysTab();
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Experimental")) {
            DrawExperimentalTab();
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Updates")) {
            DrawUpdatesTab();
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Advanced###Debug")) {
            ImGui::TextWrapped("Weapon catalogue and runtime discovery tools for controlled testing.");
            ImGui::Spacing();
            DrawDebugTab();
            ImGui::EndTabItem();
        }

        ImGui::EndTabBar();
    }

    ImGui::EndChild();

    // Save / Reload / Defaults cannot disappear below the scroll region.
    DrawFooter();

    ImGui::End();

    if (!keepOpen) {
        g_requestedVisible.store(
            false,
            std::memory_order_release);

        ReleaseOverlayCursorClip();

        Log(
            "[OVERLAY] A21 floating window closed from title bar.");
    }
}

bool IsMouseInputMessage(
    UINT msg) {

    switch (msg) {
    case WM_MOUSEMOVE:
    case WM_MOUSELEAVE:
    case WM_NCMOUSEMOVE:
    case WM_NCMOUSELEAVE:
    case WM_LBUTTONDOWN:
    case WM_LBUTTONUP:
    case WM_LBUTTONDBLCLK:
    case WM_RBUTTONDOWN:
    case WM_RBUTTONUP:
    case WM_RBUTTONDBLCLK:
    case WM_MBUTTONDOWN:
    case WM_MBUTTONUP:
    case WM_MBUTTONDBLCLK:
    case WM_XBUTTONDOWN:
    case WM_XBUTTONUP:
    case WM_XBUTTONDBLCLK:
    case WM_MOUSEWHEEL:
    case WM_MOUSEHWHEEL:
        return true;
    default:
        return false;
    }
}

bool IsKeyboardInputMessage(
    UINT msg) {

    switch (msg) {
    case WM_KEYDOWN:
    case WM_KEYUP:
    case WM_SYSKEYDOWN:
    case WM_SYSKEYUP:
    case WM_CHAR:
    case WM_SYSCHAR:
        return true;
    default:
        return false;
    }
}

void SetStage(
    OverlayStage stage) {

    g_stage.store(
        static_cast<int>(stage),
        std::memory_order_release);
}

void LogOverlayHr(
    const char* stage,
    HRESULT hr) {

    g_lastOverlayHr.store(
        static_cast<LONG>(hr),
        std::memory_order_release);

    Log(
        "[OVERLAY] %s failed: HRESULT=0x%08lX",
        stage ? stage : "Unknown",
        static_cast<unsigned long>(hr));
}

void LogDeviceRemovedReason(
    const char* context) {

    if (!g_device) {
        return;
    }

    const HRESULT reason =
        g_device->GetDeviceRemovedReason();

    if (FAILED(reason)) {
        Log(
            "[OVERLAY] %s device removed/reset reason=0x%08lX",
            context ? context : "DX12",
            static_cast<unsigned long>(reason));
    }
}

void DisableOverlayRendering(
    OverlayStage stage,
    const char* reason,
    HRESULT hr) {

    ReleaseOverlayCursorClip();

    g_requestedVisible.store(
        false,
        std::memory_order_release);

    g_overlayReady.store(
        false,
        std::memory_order_release);

    g_sessionRendererDisabled.store(
        true,
        std::memory_order_release);

    SetStage(stage);

    if (FAILED(hr)) {
        LogOverlayHr(
            reason,
            hr);
    } else {
        Log(
            "[OVERLAY] %s; renderer disabled for this session, gameplay remains active.",
            reason ? reason : "Renderer failure");
    }

    LogDeviceRemovedReason(
        reason);
}

bool SameComObject(
    IUnknown* a,
    IUnknown* b) {

    if (!a || !b) {
        return false;
    }

    IUnknown* ia = nullptr;
    IUnknown* ib = nullptr;

    const HRESULT hra =
        a->QueryInterface(
            IID_PPV_ARGS(&ia));

    const HRESULT hrb =
        b->QueryInterface(
            IID_PPV_ARGS(&ib));

    const bool same =
        SUCCEEDED(hra) &&
        SUCCEEDED(hrb) &&
        ia &&
        ib &&
        ia == ib;

    if (ia) {
        ia->Release();
    }

    if (ib) {
        ib->Release();
    }

    return same;
}

bool SameDevice(
    ID3D12CommandQueue* queue,
    ID3D12Device* swapDevice) {

    if (!queue ||
        !swapDevice) {

        return false;
    }

    ID3D12Device* queueDevice =
        nullptr;

    const HRESULT hr =
        queue->GetDevice(
            IID_PPV_ARGS(
                &queueDevice));

    if (FAILED(hr) ||
        !queueDevice) {

        return false;
    }

    const bool same =
        SameComObject(
            queueDevice,
            swapDevice);

    queueDevice->Release();

    return same;
}

// A26: retain the real swapchain->DIRECT queue relationship from DXGI.
// A DIRECT queue on the same ID3D12Device is NOT proof of ordering compatibility.
void RegisterVerifiedSwapQueue(
    IDXGISwapChain* swapChain,
    IUnknown* factoryDevice,
    const char* origin) {

    if (!swapChain || !factoryDevice) return;

    ID3D12CommandQueue* queue = nullptr;
    if (FAILED(factoryDevice->QueryInterface(IID_PPV_ARGS(&queue))) ||
        !queue) return;

    if (queue->GetDesc().Type != D3D12_COMMAND_LIST_TYPE_DIRECT) {
        queue->Release();
        return;
    }

    IUnknown* identity = nullptr;
    if (FAILED(swapChain->QueryInterface(IID_PPV_ARGS(&identity))) ||
        !identity) {
        queue->Release();
        return;
    }

    // Identity pointer is compared only. No ref to the swapchain is held,
    // which would otherwise prevent normal DXGI swapchain destruction.
    identity->Release();

    {
        std::lock_guard<std::recursive_mutex> lock(g_renderMutex);
        for (auto& entry : g_verifiedSwapQueues) {
            if (entry.swapIdentity == identity) {
                entry.queue->Release();
                entry.queue = queue;
                entry.origin = origin;
                g_missingVerifiedQueueLogged.store(false, std::memory_order_release);
                Log("[OVERLAY] A26 verified swapchain queue updated: chain=%p queue=%p via=%s",
                    swapChain, queue, origin);
                return;
            }
        }

        constexpr std::size_t kMaxSwapchainBindings = 16;
        if (g_verifiedSwapQueues.size() >= kMaxSwapchainBindings) {
            g_verifiedSwapQueues.front().queue->Release();
            g_verifiedSwapQueues.erase(g_verifiedSwapQueues.begin());
        }

        g_verifiedSwapQueues.push_back({identity, queue, origin});
        g_missingVerifiedQueueLogged.store(false, std::memory_order_release);
    }

    Log("[OVERLAY] A26 verified swapchain creation: chain=%p queue=%p via=%s",
        swapChain, queue, origin);
}

bool BindVerifiedSwapChainQueue(
    IDXGISwapChain* swapChain,
    ID3D12Device* device) {

    if (!swapChain || !device) return false;

    IUnknown* identity = nullptr;
    if (FAILED(swapChain->QueryInterface(IID_PPV_ARGS(&identity))) ||
        !identity) return false;
    identity->Release();

    std::lock_guard<std::recursive_mutex> lock(g_renderMutex);
    for (const auto& entry : g_verifiedSwapQueues) {
        if (entry.swapIdentity != identity ||
            !entry.queue || !SameDevice(entry.queue, device)) continue;

        ID3D12CommandQueue* current =
            g_commandQueue.load(std::memory_order_acquire);
        if (current != entry.queue) {
            entry.queue->AddRef();
            ID3D12CommandQueue* old =
                g_commandQueue.exchange(entry.queue, std::memory_order_acq_rel);
            if (old) old->Release();
        }
        Log("[OVERLAY] A26 authoritative PRESENT queue bound: chain=%p queue=%p origin=%s",
            swapChain, entry.queue, entry.origin);
        SetStage(OverlayStage::QueueCaptured);
        return true;
    }

    if (!g_missingVerifiedQueueLogged.exchange(true, std::memory_order_acq_rel)) {
        Log("[OVERLAY] A26 renderer skipped: swapchain=%p has no verified creation queue. "
            "Never substitute a last-seen DIRECT queue from the same device.", swapChain);
    }
    return false;
}

bool IsGameSwapChain(
    IDXGISwapChain* swapChain,
    DXGI_SWAP_CHAIN_DESC& desc,
    ID3D12Device** outDevice) {

    if (!swapChain ||
        !outDevice) {

        return false;
    }

    *outDevice = nullptr;

    const HRESULT descHr =
        swapChain->GetDesc(
            &desc);

    if (FAILED(descHr) ||
        !desc.OutputWindow) {

        return false;
    }

    DWORD pid = 0;

    GetWindowThreadProcessId(
        desc.OutputWindow,
        &pid);

    if (pid !=
        GetCurrentProcessId()) {

        return false;
    }

    if (!IsWindow(
            desc.OutputWindow) ||
        !IsWindowVisible(
            desc.OutputWindow) ||
        GetAncestor(
            desc.OutputWindow,
            GA_ROOT) !=
            desc.OutputWindow) {

        return false;
    }

    RECT rc{};

    if (!GetClientRect(
            desc.OutputWindow,
            &rc)) {

        return false;
    }

    if (rc.right - rc.left < 640 ||
        rc.bottom - rc.top < 360 ||
        desc.BufferCount == 0) {

        return false;
    }

    ID3D12Device* device =
        nullptr;

    const HRESULT deviceHr =
        swapChain->GetDevice(
            IID_PPV_ARGS(
                &device));

    if (FAILED(deviceHr) ||
        !device) {

        return false;
    }

    if (!BindVerifiedSwapChainQueue(
            swapChain,
            device)) {

        device->Release();
        return false;
    }

    *outDevice = device;
    return true;
}

bool IsTrackedSwapChain(
    IDXGISwapChain* swapChain) {

    return
        swapChain &&
        g_swapChain3 &&
        SameComObject(
            swapChain,
            g_swapChain3);
}

bool WaitForFenceValue(
    UINT64 value,
    DWORD timeoutMs,
    const char* stage) {

    if (!value ||
        !g_fence ||
        !g_fenceEvent) {

        return true;
    }

    g_lastOverlayHr.store(S_OK, std::memory_order_release);
    const UINT64 completed = g_fence->GetCompletedValue();

    if (completed == UINT64_MAX) {
        const HRESULT removal = g_device
            ? g_device->GetDeviceRemovedReason()
            : DXGI_ERROR_DEVICE_REMOVED;
        Log("[OVERLAY] A26 %s DEVICE_LOST: expected=%llu completed=UINT64_MAX reason=0x%08lX queue=%p swapchain=%p",
            stage ? stage : "Fence", static_cast<unsigned long long>(value),
            static_cast<unsigned long>(removal),
            g_commandQueue.load(std::memory_order_acquire), g_swapChain3);
        g_lastOverlayHr.store(removal, std::memory_order_release);
        SetStage(OverlayStage::DeviceLost);
        return false;
    }

    if (completed >=
        value) {

        return true;
    }

    const HRESULT eventHr =
        g_fence
            ->SetEventOnCompletion(
                value,
                g_fenceEvent);

    if (FAILED(eventHr)) {
        LogOverlayHr(
            stage ? stage : "SetEventOnCompletion",
            eventHr);
        return false;
    }

    const DWORD waitResult =
        WaitForSingleObject(
            g_fenceEvent,
            timeoutMs);

    if (waitResult == WAIT_OBJECT_0) {
        // A signaled event does not mean success if the device was removed.
        const UINT64 afterWait = g_fence->GetCompletedValue();
        if (afterWait == UINT64_MAX) {
            const HRESULT removal = g_device
                ? g_device->GetDeviceRemovedReason()
                : DXGI_ERROR_DEVICE_REMOVED;
            Log("[OVERLAY] A26 %s DEVICE_LOST after fence event: expected=%llu reason=0x%08lX",
                stage ? stage : "Fence", static_cast<unsigned long long>(value),
                static_cast<unsigned long>(removal));
            g_lastOverlayHr.store(removal, std::memory_order_release);
            SetStage(OverlayStage::DeviceLost);
            return false;
        }
        return afterWait >= value;
    }

    const UINT64 afterWait = g_fence->GetCompletedValue();
    if (afterWait == UINT64_MAX) {
        const HRESULT removal = g_device
            ? g_device->GetDeviceRemovedReason()
            : DXGI_ERROR_DEVICE_REMOVED;
        Log("[OVERLAY] A26 %s DEVICE_LOST during fence wait: expected=%llu reason=0x%08lX",
            stage ? stage : "Fence", static_cast<unsigned long long>(value),
            static_cast<unsigned long>(removal));
        g_lastOverlayHr.store(removal, std::memory_order_release);
        SetStage(OverlayStage::DeviceLost);
        return false;
    }
    Log("[OVERLAY] A26 %s FENCE_WAIT: expected=%llu completed=%llu result=%lu queue=%p",
        stage ? stage : "Fence", static_cast<unsigned long long>(value),
        static_cast<unsigned long long>(afterWait),
        static_cast<unsigned long>(waitResult),
        g_commandQueue.load(std::memory_order_acquire));

    const HRESULT waitHr =
        waitResult == WAIT_TIMEOUT
            ? HRESULT_FROM_WIN32(
                  ERROR_TIMEOUT)
            : HRESULT_FROM_WIN32(
                  GetLastError());

    LogOverlayHr(
        stage ? stage : "FenceWait",
        waitHr);

    return false;
}

bool SynchronizeOverlayGpu(
    DWORD timeoutMs,
    const char* stage) {

    ID3D12CommandQueue* queue =
        g_commandQueue.load(
            std::memory_order_acquire);

    if (!queue ||
        !g_fence) {

        return true;
    }

    const UINT64 value =
        ++g_nextFenceValue;

    const HRESULT signalHr =
        queue->Signal(
            g_fence,
            value);

    if (FAILED(signalHr)) {
        LogOverlayHr(
            stage ? stage : "QueueSignal",
            signalHr);
        return false;
    }

    return WaitForFenceValue(
        value,
        timeoutMs,
        stage);
}

void ReleaseDx12Resources() {
    g_overlayNextFenceReportAt = 0;
    g_overlayDeferredFrames = 0;
    for (auto& frame :
         g_frames) {

        if (frame.renderTarget) {
            frame.renderTarget->Release();
            frame.renderTarget = nullptr;
        }

        if (frame.allocator) {
            frame.allocator->Release();
            frame.allocator = nullptr;
        }

        frame.fenceValue = 0;
    }

    g_frames.clear();

    if (g_commandList) {
        g_commandList->Release();
        g_commandList = nullptr;
    }

    if (g_fence) {
        g_fence->Release();
        g_fence = nullptr;
    }

    if (g_fenceEvent) {
        CloseHandle(
            g_fenceEvent);
        g_fenceEvent = nullptr;
    }

    if (g_rtvHeap) {
        g_rtvHeap->Release();
        g_rtvHeap = nullptr;
    }

    if (g_srvHeap) {
        g_srvHeap->Release();
        g_srvHeap = nullptr;
    }

    if (g_swapChain3) {
        g_swapChain3->Release();
        g_swapChain3 = nullptr;
    }

    if (g_device) {
        g_device->Release();
        g_device = nullptr;
    }

    g_nextFenceValue = 0;
    g_rtvDescriptorSize = 0;
    g_backBufferFormat =
        DXGI_FORMAT_UNKNOWN;
}

bool ShutdownDx12BackendLocked(
    const char* reason,
    DWORD timeoutMs) {

    g_overlayReady.store(
        false,
        std::memory_order_release);

    if (!g_imguiDx12Initialized &&
        !g_device &&
        !g_swapChain3 &&
        g_frames.empty()) {

        return true;
    }

    const bool synchronized =
        SynchronizeOverlayGpu(
            timeoutMs,
            reason);

    const bool deviceRemoved =
        g_device &&
        FAILED(
            g_device
                ->GetDeviceRemovedReason());

    if (!synchronized &&
        !deviceRemoved) {

        SetStage(
            OverlayStage::FenceTimeout);

        g_sessionRendererDisabled.store(
            true,
            std::memory_order_release);

        Log(
            "[OVERLAY] %s GPU synchronization did not complete. Resources are intentionally retained to avoid releasing objects still in flight.",
            reason ? reason : "Shutdown");

        return false;
    }

    if (g_imguiDx12Initialized) {
        ImGui_ImplDX12_Shutdown();
        g_imguiDx12Initialized =
            false;
    }

    ReleaseDx12Resources();

    return true;
}

LRESULT CALLBACK OverlayWndProc(
    HWND hwnd,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam);

void RestoreWndProcLocked() {
    if (!g_gameWindow ||
        !g_originalWndProc) {

        g_originalWndProc = nullptr;
        return;
    }

    const WNDPROC current =
        reinterpret_cast<WNDPROC>(
            GetWindowLongPtrW(
                g_gameWindow,
                GWLP_WNDPROC));

    if (current ==
        &OverlayWndProc) {

        SetLastError(0);

        const LONG_PTR restored =
            SetWindowLongPtrW(
                g_gameWindow,
                GWLP_WNDPROC,
                reinterpret_cast<LONG_PTR>(
                    g_originalWndProc));

        const DWORD error =
            GetLastError();

        if (restored == 0 &&
            error != ERROR_SUCCESS) {

            Log(
                "[OVERLAY] RestoreWndProc failed: Win32=%lu",
                static_cast<unsigned long>(
                    error));
        }
    } else {
        Log(
            "[OVERLAY] WndProc changed by another component after Q Protocol. Leaving the current chain intact.");
    }

    g_originalWndProc = nullptr;
}

void ShutdownPlatformBackendLocked() {
    if (g_imguiWin32Initialized) {
        ImGui_ImplWin32_Shutdown();
        g_imguiWin32Initialized =
            false;
    }

    RestoreWndProcLocked();

    g_gameWindow = nullptr;

    if (g_imguiContextCreated) {
        ImGui::DestroyContext();
        g_imguiContextCreated =
            false;
    }
}

bool ShutdownImGuiLocked(
    const char* reason,
    DWORD timeoutMs) {

    const bool rendererSafe =
        ShutdownDx12BackendLocked(
            reason,
            timeoutMs);

    if (rendererSafe) {
        ShutdownPlatformBackendLocked();
    } else {
        // Keep backend/context allocations alive if the GPU may still reference
        // them, but stop intercepting window input.
        RestoreWndProcLocked();
    }

    return rendererSafe;
}

bool GuardedCreateDeviceObjects() {
    bool ok = false;

    __try {
        ok =
            ImGui_ImplDX12_CreateDeviceObjects();
    }
    __except (
        EXCEPTION_EXECUTE_HANDLER) {

        g_lastOverlaySeh.store(
            GetExceptionCode(),
            std::memory_order_release);

        return false;
    }

    return ok;
}

bool GuardedBuildUiFrame() {
    bool ok = false;

    __try {
        ImGui_ImplDX12_QP_ClearLastError();
        ImGui_ImplDX12_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        DrawOverlayWindow();

        ImGui::Render();

        ok = true;
    }
    __except (
        EXCEPTION_EXECUTE_HANDLER) {

        g_lastOverlaySeh.store(
            GetExceptionCode(),
            std::memory_order_release);

        return false;
    }

    return ok;
}

bool GuardedRenderDrawData(
    ImDrawData* drawData,
    ID3D12GraphicsCommandList* commandList, UINT frameIndex) {

    bool ok = false;

    __try {
        if (!ImGui_ImplDX12_QP_SelectFrame(frameIndex)) return false;
        ImGui_ImplDX12_RenderDrawData(
            drawData,
            commandList);

        ok = true;
    }
    __except (
        EXCEPTION_EXECUTE_HANDLER) {

        g_lastOverlaySeh.store(
            GetExceptionCode(),
            std::memory_order_release);

        return false;
    }

    return ok;
}

LRESULT CALLBACK OverlayWndProc(
    HWND hwnd,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam) {

    const bool visible =
        g_overlayReady.load(
            std::memory_order_acquire) &&
        g_requestedVisible.load(
            std::memory_order_acquire);

    const bool capturingKey =
        g_captureOverlayToggleKey.load(
            std::memory_order_acquire);

    // A22: a visible menu owns the game's raw mouse/keyboard input.
    // WM_INPUT must go to DefWindowProc for required raw-input cleanup,
    // but not to the game's original procedure: otherwise raw mouse
    // buttons can continue activating gameplay under the menu.
    if (visible &&
        msg == WM_INPUT) {

        return DefWindowProcW(
            hwnd, msg, wParam, lParam);
    }

    if (visible ||
        capturingKey) {

        // A21 used try_to_lock and silently lost clicks whenever DX12
        // held g_renderMutex. Never skip a Win32 mouse-down/up event.
        // The mutex is recursive for a WndProc reached within Present.
        std::lock_guard<std::recursive_mutex> lock(
            g_renderMutex);

        if (g_imguiWin32Initialized) {
            const LRESULT handled =
                ImGui_ImplWin32_WndProcHandler(
                    hwnd,
                    msg,
                    wParam,
                    lParam);

            if (visible) {
                ImGuiIO& io =
                    ImGui::GetIO();

                // A22: mouse capture is modal while the menu is open.
                // WantCaptureMouse is updated per ImGui frame and may be
                // stale at the exact instant a mouse-down occurs.
                // Do not send UI clicks through to the game.
                const bool captureMouse =
                    IsMouseInputMessage(msg);

                const bool captureKeyboard =
                    IsKeyboardInputMessage(msg) &&
                    (io.WantCaptureKeyboard ||
                     io.WantTextInput);

                if (msg == WM_LBUTTONDOWN) {
                    const unsigned int count =
                        g_a22MouseClickCount.fetch_add(
                            1, std::memory_order_relaxed) + 1;
                    if (count <= 3) {
                        Log(
                            "[OVERLAY] A22 ImGui mouse-down received #%u",
                            count);
                    }
                }

                // Respect the platform backend's cursor handling.
                if (msg == WM_SETCURSOR &&
                    handled != 0) {
                    return handled;
                }

                if (captureMouse ||
                    captureKeyboard) {
                    return 1;
                }
            }
        }
    }

    WNDPROC original =
        g_originalWndProc;

    if (original) {
        return CallWindowProcW(
            original,
            hwnd,
            msg,
            wParam,
            lParam);
    }

    return DefWindowProcW(
        hwnd,
        msg,
        wParam,
        lParam);
}

bool EnsurePlatformBackendLocked(
    HWND window) {

    if (!window) {
        LogOverlayHr(
            "Init.Window",
            E_INVALIDARG);
        return false;
    }

    if (!g_imguiContextCreated) {
        IMGUI_CHECKVERSION();

        ImGuiContext* context =
            ImGui::CreateContext();

        if (!context) {
            LogOverlayHr(
                "Init.ImGuiCreateContext",
                E_OUTOFMEMORY);
            return false;
        }

        g_imguiContextCreated =
            true;

        ImGuiIO& io =
            ImGui::GetIO();

        io.IniFilename = nullptr;
        io.LogFilename = nullptr;
        io.MouseDrawCursor = true;
        io.ConfigFlags |=
            ImGuiConfigFlags_NavEnableKeyboard;

        ApplyStyle();
    }

    if (g_imguiWin32Initialized &&
        g_gameWindow != window) {

        ImGui_ImplWin32_Shutdown();
        g_imguiWin32Initialized =
            false;

        RestoreWndProcLocked();
        g_gameWindow = nullptr;
    }

    if (!g_imguiWin32Initialized) {
        if (!ImGui_ImplWin32_Init(
                window)) {

            LogOverlayHr(
                "Init.ImGuiWin32",
                E_FAIL);
            return false;
        }

        g_imguiWin32Initialized =
            true;
        g_gameWindow = window;

        SetLastError(0);

        const LONG_PTR previous =
            SetWindowLongPtrW(
                g_gameWindow,
                GWLP_WNDPROC,
                reinterpret_cast<LONG_PTR>(
                    &OverlayWndProc));

        const DWORD error =
            GetLastError();

        if (previous == 0 &&
            error != ERROR_SUCCESS) {

            Log(
                "[OVERLAY] Init.SetWindowLongPtrW failed: Win32=%lu",
                static_cast<unsigned long>(
                    error));

            ImGui_ImplWin32_Shutdown();
            g_imguiWin32Initialized =
                false;
            g_gameWindow = nullptr;

            return false;
        }

        g_originalWndProc =
            reinterpret_cast<WNDPROC>(
                previous);
    }

    return true;
}

bool InitializeImGuiForSwapChainLocked(
    IDXGISwapChain* swapChain) {

    if (g_sessionRendererDisabled.load(
            std::memory_order_acquire)) {

        return false;
    }

    DXGI_SWAP_CHAIN_DESC desc{};
    ID3D12Device* device =
        nullptr;

    if (!IsGameSwapChain(
            swapChain,
            desc,
            &device)) {

        return false;
    }

    Log(
        "[OVERLAY] Init candidate: hwnd=0x%p buffers=%u format=%u size=%ux%u",
        desc.OutputWindow,
        desc.BufferCount,
        static_cast<unsigned int>(
            desc.BufferDesc.Format),
        desc.BufferDesc.Width,
        desc.BufferDesc.Height);

    g_device = device;

    HRESULT hr =
        swapChain->QueryInterface(
            IID_PPV_ARGS(
                &g_swapChain3));

    if (FAILED(hr) ||
        !g_swapChain3) {

        LogOverlayHr(
            "Init.QuerySwapChain3",
            FAILED(hr) ? hr : E_FAIL);

        ReleaseDx12Resources();
        return false;
    }

    g_backBufferFormat =
        desc.BufferDesc.Format;

    D3D12_DESCRIPTOR_HEAP_DESC rtvDesc{};
    rtvDesc.Type =
        D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
    rtvDesc.NumDescriptors =
        desc.BufferCount;

    hr =
        g_device
            ->CreateDescriptorHeap(
                &rtvDesc,
                IID_PPV_ARGS(
                    &g_rtvHeap));

    if (FAILED(hr) ||
        !g_rtvHeap) {

        LogOverlayHr(
            "Init.CreateRTVHeap",
            FAILED(hr) ? hr : E_FAIL);

        ReleaseDx12Resources();
        return false;
    }

    D3D12_DESCRIPTOR_HEAP_DESC srvDesc{};
    srvDesc.Type =
        D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV;
    srvDesc.NumDescriptors = 1;
    srvDesc.Flags =
        D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE;

    hr =
        g_device
            ->CreateDescriptorHeap(
                &srvDesc,
                IID_PPV_ARGS(
                    &g_srvHeap));

    if (FAILED(hr) ||
        !g_srvHeap) {

        LogOverlayHr(
            "Init.CreateSRVHeap",
            FAILED(hr) ? hr : E_FAIL);

        ReleaseDx12Resources();
        return false;
    }

    g_rtvDescriptorSize =
        g_device
            ->GetDescriptorHandleIncrementSize(
                D3D12_DESCRIPTOR_HEAP_TYPE_RTV);

    if (!g_rtvDescriptorSize) {
        LogOverlayHr(
            "Init.RTVDescriptorSize",
            E_FAIL);

        ReleaseDx12Resources();
        return false;
    }

    g_frames.clear();
    g_frames.resize(
        desc.BufferCount);

    D3D12_CPU_DESCRIPTOR_HANDLE rtv =
        g_rtvHeap
            ->GetCPUDescriptorHandleForHeapStart();

    for (UINT i = 0;
         i < desc.BufferCount;
         ++i) {

        FrameContext& frame =
            g_frames[i];

        hr =
            g_device
                ->CreateCommandAllocator(
                    D3D12_COMMAND_LIST_TYPE_DIRECT,
                    IID_PPV_ARGS(
                        &frame.allocator));

        if (FAILED(hr) ||
            !frame.allocator) {

            LogOverlayHr(
                "Init.CreateCommandAllocator",
                FAILED(hr) ? hr : E_FAIL);

            ReleaseDx12Resources();
            return false;
        }

        hr =
            swapChain->GetBuffer(
                i,
                IID_PPV_ARGS(
                    &frame.renderTarget));

        if (FAILED(hr) ||
            !frame.renderTarget) {

            LogOverlayHr(
                "Init.GetBackBuffer",
                FAILED(hr) ? hr : E_FAIL);

            ReleaseDx12Resources();
            return false;
        }

        frame.rtv = rtv;

        g_device
            ->CreateRenderTargetView(
                frame.renderTarget,
                nullptr,
                frame.rtv);

        rtv.ptr +=
            g_rtvDescriptorSize;
    }

    hr =
        g_device
            ->CreateCommandList(
                0,
                D3D12_COMMAND_LIST_TYPE_DIRECT,
                g_frames[0].allocator,
                nullptr,
                IID_PPV_ARGS(
                    &g_commandList));

    if (FAILED(hr) ||
        !g_commandList) {

        LogOverlayHr(
            "Init.CreateCommandList",
            FAILED(hr) ? hr : E_FAIL);

        ReleaseDx12Resources();
        return false;
    }

    hr =
        g_commandList->Close();

    if (FAILED(hr)) {
        LogOverlayHr(
            "Init.CommandListClose",
            hr);

        ReleaseDx12Resources();
        return false;
    }

    hr =
        g_device->CreateFence(
            0,
            D3D12_FENCE_FLAG_NONE,
            IID_PPV_ARGS(
                &g_fence));

    if (FAILED(hr) ||
        !g_fence) {

        LogOverlayHr(
            "Init.CreateFence",
            FAILED(hr) ? hr : E_FAIL);

        ReleaseDx12Resources();
        return false;
    }

    g_fenceEvent =
        CreateEventW(
            nullptr,
            FALSE,
            FALSE,
            nullptr);

    if (!g_fenceEvent) {
        LogOverlayHr(
            "Init.CreateFenceEvent",
            HRESULT_FROM_WIN32(
                GetLastError()));

        ReleaseDx12Resources();
        return false;
    }

    if (!EnsurePlatformBackendLocked(
            desc.OutputWindow)) {

        ReleaseDx12Resources();
        return false;
    }

    if (!ImGui_ImplDX12_Init(
            g_device,
            static_cast<int>(
                desc.BufferCount),
            g_backBufferFormat,
            g_srvHeap,
            g_srvHeap
                ->GetCPUDescriptorHandleForHeapStart(),
            g_srvHeap
                ->GetGPUDescriptorHandleForHeapStart())) {

        LogOverlayHr(
            "Init.ImGuiDX12",
            E_FAIL);

        ReleaseDx12Resources();
        return false;
    }

    g_imguiDx12Initialized =
        true;

    g_lastOverlaySeh.store(
        0,
        std::memory_order_release);

    if (!GuardedCreateDeviceObjects()) {
        const DWORD seh =
            g_lastOverlaySeh.load(
                std::memory_order_acquire);

        const HRESULT backendHr =
            ImGui_ImplDX12_QP_GetLastHRESULT();

        const char* backendStage =
            ImGui_ImplDX12_QP_GetLastStage();

        if (seh) {
            Log(
                "[OVERLAY] Init.CreateDeviceObjects raised SEH=0x%08lX",
                static_cast<unsigned long>(
                    seh));
        } else {
            Log(
                "[OVERLAY] Init.CreateDeviceObjects failed at %s HRESULT=0x%08lX",
                backendStage ? backendStage : "Unknown",
                static_cast<unsigned long>(
                    backendHr));
        }

        ImGui_ImplDX12_Shutdown();
        g_imguiDx12Initialized =
            false;

        ReleaseDx12Resources();

        DisableOverlayRendering(
            OverlayStage::InitFailed,
            "Init.CreateDeviceObjects",
            FAILED(backendHr)
                ? backendHr
                : E_FAIL);

        return false;
    }

    g_overlayReady.store(
        true,
        std::memory_order_release);

    SetStage(
        OverlayStage::ImGuiReady);

    g_uiLoaded = false;

    Log(
        "[OVERLAY] Init complete: shaders/PSO/font ready before first visible frame.");

    return true;
}

void RenderOverlayFrameLocked(
    IDXGISwapChain* swapChain) {

    if (g_sessionRendererDisabled.load(
            std::memory_order_acquire)) {

        return;
    }

    // GPU objects and the font upload are only needed for a visible menu.
    // In particular, loading-screen resizes must not initialize them.
    if (!g_requestedVisible.load(std::memory_order_acquire)) {
        return;
    }

    if (!g_imguiDx12Initialized) {
        if (!InitializeImGuiForSwapChainLocked(
                swapChain)) {

            return;
        }
    }

    if (!IsTrackedSwapChain(
            swapChain)) {

        return;
    }

    if (!g_overlayReady.load(
            std::memory_order_acquire) ||
        !g_requestedVisible.load(
            std::memory_order_acquire) ||
        !g_swapChain3 ||
        g_frames.empty() ||
        !g_commandList ||
        !g_fence) {

        return;
    }

    if (!g_firstOpenSubmitted.load(
            std::memory_order_acquire)) {

        Log(
            "[OVERLAY] FirstOpen render begin.");
    }

    const UINT index =
        g_swapChain3
            ->GetCurrentBackBufferIndex();

    if (index >=
        g_frames.size()) {

        DisableOverlayRendering(
            OverlayStage::RenderFailed,
            "FirstOpen.BackBufferIndex",
            E_INVALIDARG);

        return;
    }

    FrameContext& frame =
        g_frames[index];

    const UINT64 completed = g_fence->GetCompletedValue();
    const auto fenceState = runtime::PollOverlayFence(frame.fenceValue, completed);
    if (fenceState == runtime::OverlayFenceState::DeviceLost) {
        const HRESULT removal = g_device ? g_device->GetDeviceRemovedReason() : DXGI_ERROR_DEVICE_REMOVED;
        DisableOverlayRendering(OverlayStage::DeviceLost, "Render.FrameFence.DEVICE_LOST",
            FAILED(removal) ? removal : DXGI_ERROR_DEVICE_REMOVED);
        return;
    }
    if (fenceState == runtime::OverlayFenceState::Pending) {
        ++g_overlayDeferredFrames;
        const auto now = GetTickCount64();
        if (now >= g_overlayNextFenceReportAt) {
            Log("[OVERLAY] Frame slot %u still busy: required=%llu completed=%llu deferred=%llu.",
                index, frame.fenceValue, completed, g_overlayDeferredFrames);
            g_overlayNextFenceReportAt = now + 5000;
        }
        return; // Do not touch this slot's allocator or backend upload buffers.
    }

    frame.fenceValue = 0;

    HRESULT hr =
        frame.allocator
            ->Reset();

    if (FAILED(hr)) {
        DisableOverlayRendering(
            OverlayStage::RenderFailed,
            "Render.CommandAllocatorReset",
            hr);

        return;
    }

    hr =
        g_commandList
            ->Reset(
                frame.allocator,
                nullptr);

    if (FAILED(hr)) {
        DisableOverlayRendering(
            OverlayStage::RenderFailed,
            "Render.CommandListReset",
            hr);

        return;
    }

    g_lastOverlaySeh.store(
        0,
        std::memory_order_release);

    if (!GuardedBuildUiFrame()) {
        const DWORD seh =
            g_lastOverlaySeh.load(
                std::memory_order_acquire);

        Log(
            "[OVERLAY] FirstOpen/NewFrame SEH=0x%08lX; gameplay remains active.",
            static_cast<unsigned long>(
                seh));

        DisableOverlayRendering(
            OverlayStage::RenderFailed,
            "Render.NewFrame",
            E_FAIL);

        return;
    }

    const HRESULT newFrameBackendHr =
        ImGui_ImplDX12_QP_GetLastHRESULT();

    if (FAILED(
            newFrameBackendHr)) {

        Log(
            "[OVERLAY] NewFrame backend failure at %s HRESULT=0x%08lX",
            ImGui_ImplDX12_QP_GetLastStage(),
            static_cast<unsigned long>(
                newFrameBackendHr));

        DisableOverlayRendering(
            OverlayStage::RenderFailed,
            "Render.NewFrameBackend",
            newFrameBackendHr);

        return;
    }

    D3D12_RESOURCE_BARRIER barrier{};
    barrier.Type =
        D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    barrier.Transition.pResource =
        frame.renderTarget;
    barrier.Transition.Subresource =
        D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
    barrier.Transition.StateBefore =
        D3D12_RESOURCE_STATE_PRESENT;
    barrier.Transition.StateAfter =
        D3D12_RESOURCE_STATE_RENDER_TARGET;

    g_commandList
        ->ResourceBarrier(
            1,
            &barrier);

    g_commandList
        ->OMSetRenderTargets(
            1,
            &frame.rtv,
            FALSE,
            nullptr);

    ID3D12DescriptorHeap* heaps[] = {
        g_srvHeap
    };

    g_commandList
        ->SetDescriptorHeaps(
            1,
            heaps);

    ImGui_ImplDX12_QP_ClearLastError();

    if (!GuardedRenderDrawData(
            ImGui::GetDrawData(),
            g_commandList, index)) {

        const DWORD seh =
            g_lastOverlaySeh.load(
                std::memory_order_acquire);

        Log(
            "[OVERLAY] RenderDrawData SEH=0x%08lX; command list will not be submitted.",
            static_cast<unsigned long>(
                seh));

        g_commandList->Close();

        DisableOverlayRendering(
            OverlayStage::RenderFailed,
            "Render.RenderDrawData",
            E_FAIL);

        return;
    }

    const HRESULT renderBackendHr =
        ImGui_ImplDX12_QP_GetLastHRESULT();

    if (FAILED(
            renderBackendHr)) {

        Log(
            "[OVERLAY] RenderDrawData backend failure at %s HRESULT=0x%08lX",
            ImGui_ImplDX12_QP_GetLastStage(),
            static_cast<unsigned long>(
                renderBackendHr));

        g_commandList->Close();

        DisableOverlayRendering(
            OverlayStage::RenderFailed,
            "Render.RenderDrawDataBackend",
            renderBackendHr);

        return;
    }

    std::swap(
        barrier.Transition.StateBefore,
        barrier.Transition.StateAfter);

    g_commandList
        ->ResourceBarrier(
            1,
            &barrier);

    hr =
        g_commandList->Close();

    if (FAILED(hr)) {
        DisableOverlayRendering(
            OverlayStage::RenderFailed,
            "Render.CommandListClose",
            hr);

        return;
    }

    ID3D12CommandList* lists[] = {
        g_commandList
    };

    ID3D12CommandQueue* queue =
        g_commandQueue.load(
            std::memory_order_acquire);

    if (!queue) {
        DisableOverlayRendering(
            OverlayStage::RenderFailed,
            "Render.CommandQueueMissing",
            E_POINTER);

        return;
    }

    queue->ExecuteCommandLists(
        1,
        lists);

    const UINT64 fenceValue =
        ++g_nextFenceValue;

    hr =
        queue->Signal(
            g_fence,
            fenceValue);

    if (FAILED(hr)) {
        // The list may already be executing. Do not reuse its allocator/resources.
        DisableOverlayRendering(
            OverlayStage::RenderFailed,
            "Render.QueueSignal",
            hr);

        return;
    }

    frame.fenceValue =
        fenceValue;

    if (!g_firstOpenSubmitted.exchange(
            true,
            std::memory_order_acq_rel)) {

        Log(
            "[OVERLAY] FirstOpen frame submitted successfully.");
    }
}

HRESULT __stdcall HookPresent(
    IDXGISwapChain* swapChain,
    UINT syncInterval,
    UINT flags) {

    if (!g_originalPresent) {
        return E_FAIL;
    }

    {
        std::lock_guard<std::recursive_mutex> lock(
            g_renderMutex);

        RenderOverlayFrameLocked(
            swapChain);
    }

    return g_originalPresent(
        swapChain,
        syncInterval,
        flags);
}

HRESULT __stdcall HookResizeBuffers(
    IDXGISwapChain* swapChain,
    UINT bufferCount,
    UINT width,
    UINT height,
    DXGI_FORMAT newFormat,
    UINT swapChainFlags) {

    if (!g_originalResizeBuffers) {
        return E_FAIL;
    }

    bool tracked = false;
    bool safelyReleased = true;

    {
        std::lock_guard<std::recursive_mutex> lock(
            g_renderMutex);

        tracked =
            IsTrackedSwapChain(
                swapChain);

        if (tracked) {
            Log(
                "[OVERLAY] Resize begin: buffers=%u size=%ux%u format=%u flags=0x%X",
                bufferCount,
                width,
                height,
                static_cast<unsigned int>(
                    newFormat),
                swapChainFlags);

            g_requestedVisible.store(
                false,
                std::memory_order_release);

            safelyReleased =
                ShutdownDx12BackendLocked(
                    "Resize.GPUDrain",
                    3000);

            if (!safelyReleased) {
                DisableOverlayRendering(
                    OverlayStage::FenceTimeout,
                    "Resize.GPUDrain",
                    HRESULT_FROM_WIN32(
                        ERROR_TIMEOUT));
            }
        }
    }

    const HRESULT hr =
        g_originalResizeBuffers(
            swapChain,
            bufferCount,
            width,
            height,
            newFormat,
            swapChainFlags);

    if (tracked) {
        std::lock_guard<std::recursive_mutex> lock(
            g_renderMutex);

        if (FAILED(hr)) {
            SetStage(
                OverlayStage::ResizeFailed);

            LogOverlayHr(
                "Resize.ResizeBuffers",
                hr);
        } else if (safelyReleased &&
                   !g_sessionRendererDisabled.load(
                       std::memory_order_acquire)) {

            SetStage(
                OverlayStage::QueueCaptured);

            Log(
                "[OVERLAY] Resize complete; renderer will rebuild on the next Present.");
        }
    }

    return hr;
}

// Execution observations are diagnostic only: not evidence of the presenting queue.
void __stdcall HookExecuteCommandLists(
    ID3D12CommandQueue* queue,
    UINT numCommandLists,
    ID3D12CommandList* const* lists) {

    if (queue && queue->GetDesc().Type == D3D12_COMMAND_LIST_TYPE_DIRECT) {
        g_observedDirectExecutions.fetch_add(1, std::memory_order_relaxed);
    }

    if (g_originalExecuteCommandLists) {
        g_originalExecuteCommandLists(queue, numCommandLists, lists);
    }
}

HRESULT __stdcall HookFactoryCreateSwapChain(
    IDXGIFactory* factory, IUnknown* device,
    DXGI_SWAP_CHAIN_DESC* desc, IDXGISwapChain** outChain) {

    if (!g_originalFactoryCreateSwap) return E_FAIL;
    const HRESULT hr = g_originalFactoryCreateSwap(factory, device, desc, outChain);
    if (SUCCEEDED(hr) && outChain && *outChain)
        RegisterVerifiedSwapQueue(*outChain, device, "IDXGIFactory::CreateSwapChain");
    return hr;
}

HRESULT __stdcall HookFactoryCreateSwapChainForHwnd(
    IDXGIFactory2* factory, IUnknown* device, HWND window,
    const DXGI_SWAP_CHAIN_DESC1* desc,
    const DXGI_SWAP_CHAIN_FULLSCREEN_DESC* fullscreen,
    IDXGIOutput* restrictOutput, IDXGISwapChain1** outChain) {

    if (!g_originalFactoryCreateHwnd) return E_FAIL;
    const HRESULT hr = g_originalFactoryCreateHwnd(
        factory, device, window, desc, fullscreen, restrictOutput, outChain);
    if (SUCCEEDED(hr) && outChain && *outChain)
        RegisterVerifiedSwapQueue(*outChain, device, "IDXGIFactory2::CreateSwapChainForHwnd");
    return hr;
}

void LogKnownOverlayModules() {
    struct KnownModule {
        const wchar_t* module;
        const char* label;
    };

    const KnownModule known[] = {
        {L"GameOverlayRenderer64.dll", "Steam Overlay"},
        {L"DiscordHook64.dll", "Discord Overlay"},
        {L"RTSSHooks64.dll", "RivaTuner / MSI Afterburner"},
        {L"obs-hook64.dll", "OBS Game Capture"},
        {L"NvCamera64.dll", "NVIDIA Overlay"},
        {L"nvspcap64.dll", "NVIDIA Share / capture"},
        {L"amdxc64.dll", "AMD graphics runtime"}
    };

    bool any = false;

    for (const auto& entry : known) {
        if (GetModuleHandleW(
                entry.module)) {

            Log(
                "[OVERLAY] Compatibility module detected: %s (%ls). Hook chaining is supported on a best-effort basis.",
                entry.label,
                entry.module);

            any = true;
        }
    }

    if (!any) {
        Log(
            "[OVERLAY] Compatibility module scan: no common third-party overlay hook module detected.");
    }
}

bool InstallRuntimeHooks() {
    IDXGIFactory4* factory = nullptr;
    ID3D12Device* device = nullptr;
    ID3D12CommandQueue* queue = nullptr;
    IDXGISwapChain* swapChain = nullptr;

    bool presentCreated = false;
    bool resizeCreated = false;
    bool executeCreated = false;
    bool factoryClassicCreated = false;
    bool factoryHwndCreated = false;
    bool ok = false;

    HWND dummyWindow =
        CreateWindowExW(
            0,
            L"STATIC",
            L"QProtocolDX12Probe",
            WS_OVERLAPPED,
            0,
            0,
            32,
            32,
            nullptr,
            nullptr,
            GetModuleHandleW(nullptr),
            nullptr);

    if (!dummyWindow) {
        Log(
            "[OVERLAY] HookBootstrap.CreateWindow failed: Win32=%lu",
            static_cast<unsigned long>(
                GetLastError()));

        return false;
    }

    do {
        HRESULT hr =
            CreateDXGIFactory1(
                IID_PPV_ARGS(
                    &factory));

        if (FAILED(hr) ||
            !factory) {

            LogOverlayHr(
                "HookBootstrap.CreateDXGIFactory1",
                FAILED(hr) ? hr : E_FAIL);

            break;
        }

        hr =
            D3D12CreateDevice(
                nullptr,
                D3D_FEATURE_LEVEL_11_0,
                IID_PPV_ARGS(
                    &device));

        if (FAILED(hr) ||
            !device) {

            LogOverlayHr(
                "HookBootstrap.D3D12CreateDevice",
                FAILED(hr) ? hr : E_FAIL);

            break;
        }

        D3D12_COMMAND_QUEUE_DESC queueDesc{};
        queueDesc.Type =
            D3D12_COMMAND_LIST_TYPE_DIRECT;

        hr =
            device
                ->CreateCommandQueue(
                    &queueDesc,
                    IID_PPV_ARGS(
                        &queue));

        if (FAILED(hr) ||
            !queue) {

            LogOverlayHr(
                "HookBootstrap.CreateCommandQueue",
                FAILED(hr) ? hr : E_FAIL);

            break;
        }

        DXGI_SWAP_CHAIN_DESC desc{};
        desc.BufferDesc.Width = 32;
        desc.BufferDesc.Height = 32;
        desc.BufferDesc.Format =
            DXGI_FORMAT_R8G8B8A8_UNORM;
        desc.SampleDesc.Count = 1;
        desc.BufferUsage =
            DXGI_USAGE_RENDER_TARGET_OUTPUT;
        desc.BufferCount = 2;
        desc.OutputWindow =
            dummyWindow;
        desc.Windowed = TRUE;
        desc.SwapEffect =
            DXGI_SWAP_EFFECT_FLIP_DISCARD;

        hr =
            factory
                ->CreateSwapChain(
                    queue,
                    &desc,
                    &swapChain);

        if (FAILED(hr) ||
            !swapChain) {

            LogOverlayHr(
                "HookBootstrap.CreateSwapChain",
                FAILED(hr) ? hr : E_FAIL);

            break;
        }

        void** swapVtable =
            *reinterpret_cast<void***>(
                swapChain);

        void** queueVtable =
            *reinterpret_cast<void***>(
                queue);

        void** factoryVtable =
            *reinterpret_cast<void***>(factory);
        g_factoryCreateSwapHookTarget = factoryVtable[10];
        g_factoryCreateHwndHookTarget = factoryVtable[15];

        g_presentHookTarget =
            swapVtable[8];

        g_resizeHookTarget =
            swapVtable[13];

        g_executeHookTarget =
            queueVtable[10];

        const MH_STATUS presentCreate =
            MH_CreateHook(
                g_presentHookTarget,
                reinterpret_cast<void*>(
                    &HookPresent),
                reinterpret_cast<void**>(
                    &g_originalPresent));

        presentCreated =
            presentCreate == MH_OK;

        if (!presentCreated) {
            Log(
                "[OVERLAY] MinHook Present create failed: %s (%d). Another overlay may already own this path.",
                MH_StatusToString(
                    presentCreate),
                static_cast<int>(
                    presentCreate));

            break;
        }

        const MH_STATUS resizeCreate =
            MH_CreateHook(
                g_resizeHookTarget,
                reinterpret_cast<void*>(
                    &HookResizeBuffers),
                reinterpret_cast<void**>(
                    &g_originalResizeBuffers));

        resizeCreated =
            resizeCreate == MH_OK;

        if (!resizeCreated) {
            Log(
                "[OVERLAY] MinHook ResizeBuffers create failed: %s (%d).",
                MH_StatusToString(
                    resizeCreate),
                static_cast<int>(
                    resizeCreate));

            break;
        }

        const MH_STATUS executeCreate =
            MH_CreateHook(
                g_executeHookTarget,
                reinterpret_cast<void*>(
                    &HookExecuteCommandLists),
                reinterpret_cast<void**>(
                    &g_originalExecuteCommandLists));

        executeCreated =
            executeCreate == MH_OK;

        if (!executeCreated) {
            Log(
                "[OVERLAY] MinHook ExecuteCommandLists create failed: %s (%d).",
                MH_StatusToString(
                    executeCreate),
                static_cast<int>(
                    executeCreate));

            break;
        }

        // Both legacy DXGI and DXGI 1.2 HWND creation paths must be
        // captured before drawing. Never fall back to a same-device guess.
        const MH_STATUS factoryClassicStatus = MH_CreateHook(
            g_factoryCreateSwapHookTarget,
            reinterpret_cast<void*>(&HookFactoryCreateSwapChain),
            reinterpret_cast<void**>(&g_originalFactoryCreateSwap));
        factoryClassicCreated = factoryClassicStatus == MH_OK;
        if (!factoryClassicCreated) {
            Log("[OVERLAY] A26 factory CreateSwapChain hook failed: %s",
                MH_StatusToString(factoryClassicStatus));
            break;
        }

        const MH_STATUS factoryHwndStatus = MH_CreateHook(
            g_factoryCreateHwndHookTarget,
            reinterpret_cast<void*>(&HookFactoryCreateSwapChainForHwnd),
            reinterpret_cast<void**>(&g_originalFactoryCreateHwnd));
        factoryHwndCreated = factoryHwndStatus == MH_OK;
        if (!factoryHwndCreated) {
            Log("[OVERLAY] A26 factory CreateSwapChainForHwnd hook failed: %s",
                MH_StatusToString(factoryHwndStatus));
            break;
        }

        const MH_STATUS q1 =
            MH_QueueEnableHook(
                g_presentHookTarget);

        const MH_STATUS q2 =
            MH_QueueEnableHook(
                g_resizeHookTarget);

        const MH_STATUS q3 =
            MH_QueueEnableHook(
                g_executeHookTarget);

        const MH_STATUS q4 =
            MH_QueueEnableHook(g_factoryCreateSwapHookTarget);
        const MH_STATUS q5 =
            MH_QueueEnableHook(g_factoryCreateHwndHookTarget);

        if (q1 != MH_OK ||
            q2 != MH_OK ||
            q3 != MH_OK ||
            q4 != MH_OK ||
            q5 != MH_OK) {

            Log(
                "[OVERLAY] A26 MinHook queue-enable failed: Present=%s Resize=%s Execute=%s Factory=%s Hwnd=%s",
                MH_StatusToString(q1), MH_StatusToString(q2),
                MH_StatusToString(q3), MH_StatusToString(q4),
                MH_StatusToString(q5));

            break;
        }

        const MH_STATUS apply =
            MH_ApplyQueued();

        if (apply != MH_OK) {
            Log(
                "[OVERLAY] MinHook apply failed: %s (%d).",
                MH_StatusToString(
                    apply),
                static_cast<int>(
                    apply));

            break;
        }

        ok = true;

    } while (false);

    if (!ok) {
        if (presentCreated &&
            g_presentHookTarget) {

            MH_DisableHook(
                g_presentHookTarget);

            MH_RemoveHook(
                g_presentHookTarget);
        }

        if (resizeCreated &&
            g_resizeHookTarget) {

            MH_DisableHook(
                g_resizeHookTarget);

            MH_RemoveHook(
                g_resizeHookTarget);
        }

        if (executeCreated &&
            g_executeHookTarget) {

            MH_DisableHook(
                g_executeHookTarget);

            MH_RemoveHook(
                g_executeHookTarget);
        }

        if (factoryClassicCreated && g_factoryCreateSwapHookTarget) {
            MH_DisableHook(g_factoryCreateSwapHookTarget);
            MH_RemoveHook(g_factoryCreateSwapHookTarget);
        }
        if (factoryHwndCreated && g_factoryCreateHwndHookTarget) {
            MH_DisableHook(g_factoryCreateHwndHookTarget);
            MH_RemoveHook(g_factoryCreateHwndHookTarget);
        }

        g_factoryCreateSwapHookTarget = nullptr;
        g_factoryCreateHwndHookTarget = nullptr;
        g_originalFactoryCreateSwap = nullptr;
        g_originalFactoryCreateHwnd = nullptr;

        g_presentHookTarget = nullptr;
        g_resizeHookTarget = nullptr;
        g_executeHookTarget = nullptr;

        g_originalPresent = nullptr;
        g_originalResizeBuffers = nullptr;
        g_originalExecuteCommandLists = nullptr;
    }

    if (swapChain) {
        swapChain->Release();
    }

    if (queue) {
        queue->Release();
    }

    if (device) {
        device->Release();
    }

    if (factory) {
        factory->Release();
    }

    DestroyWindow(
        dummyWindow);

    if (!ok) {
        return false;
    }

    SetStage(
        OverlayStage::RuntimeHooksReady);

    Log(
        "[OVERLAY] A26 hooks ready: Present=%p ResizeBuffers=%p ExecuteCommandLists=%p Factory=%p Hwnd=%p",
        g_presentHookTarget, g_resizeHookTarget, g_executeHookTarget,
        g_factoryCreateSwapHookTarget, g_factoryCreateHwndHookTarget);

    return true;
}

} // namespace

bool OverlayInitialize(
    const std::wstring& iniPath) {

    g_iniPath = iniPath;
    experimental::Load(iniPath);

    g_requestedVisible.store(
        false,
        std::memory_order_release);

    g_overlayReady.store(
        false,
        std::memory_order_release);

    g_sessionRendererDisabled.store(
        false,
        std::memory_order_release);

    g_firstOpenRequested.store(
        false,
        std::memory_order_release);

    g_firstOpenSubmitted.store(
        false,
        std::memory_order_release);

    g_missingVerifiedQueueLogged.store(false, std::memory_order_release);
    g_observedDirectExecutions.store(0, std::memory_order_release);

    g_lastOverlayHr.store(
        S_OK,
        std::memory_order_release);

    g_lastOverlaySeh.store(
        0,
        std::memory_order_release);

    SetStage(
        OverlayStage::Bootstrap);

    LoadOverlayToggleKeyFromIni();

    Log(
        "[OVERLAY] A26 authoritative DXGI queue capture: A25 UI, A24 gameplay, First Debug DX12 renderer protected.");

    LogKnownOverlayModules();

    const MH_STATUS init =
        MH_Initialize();

    if (init != MH_OK &&
        init !=
            MH_ERROR_ALREADY_INITIALIZED) {

        Log(
            "[OVERLAY] MinHook initialize failed: %s (%d). Gameplay remains active.",
            MH_StatusToString(init),
            static_cast<int>(init));

        SetStage(
            OverlayStage::InitFailed);

        g_sessionRendererDisabled.store(
            true,
            std::memory_order_release);

        return false;
    }

    g_minHookInitialized =
        true;

    if (!InstallRuntimeHooks()) {

        MH_Uninitialize();

        g_minHookInitialized =
            false;

        SetStage(
            OverlayStage::InitFailed);

        g_sessionRendererDisabled.store(
            true,
            std::memory_order_release);

        Log(
            "[OVERLAY] Hook bootstrap failed; overlay disabled, gameplay core remains active.");

        return false;
    }

    return true;
}

bool OverlayPump(bool playerReady) {
    experimental::Poll(playerReady,g_requestedVisible.load(std::memory_order_acquire));
    if(experimental::Take(experimental::Ground))worldlab::Queue(false,GetTickCount64());
    if(experimental::Take(experimental::Drop))worldlab::Queue(true,GetTickCount64());
    const bool controllerToggle=experimental::Take(experimental::Menu);


    g_playerReady.store(
        playerReady,
        std::memory_order_release);

    const int toggleVk =
        g_overlayToggleVk.load(
            std::memory_order_acquire);

    const bool toggleDown =
        (GetAsyncKeyState(
             toggleVk) &
         0x8000) != 0;

    const bool toggleWasDown =
        g_overlayToggleWasDown.exchange(
            toggleDown,
            std::memory_order_acq_rel);

    bool toggled = false;

    if (!g_captureOverlayToggleKey.load(
            std::memory_order_acquire) &&
        (controllerToggle || (toggleDown && !toggleWasDown))) {

        const bool next =
            !g_requestedVisible.load(
                std::memory_order_acquire);

        toggled = true;
        Log("[OVERLAY] Toggle requested: next=%d rendererDisabled=%d key=%d", next ? 1 : 0, g_sessionRendererDisabled.load(std::memory_order_acquire) ? 1 : 0, toggleVk);

        if (next &&
            g_sessionRendererDisabled.load(
                std::memory_order_acquire)) {

            g_requestedVisible.store(
                false,
                std::memory_order_release);

            if (!g_firstOpenRequested.exchange(
                    true,
                    std::memory_order_acq_rel)) {

                Log(
                    "[OVERLAY] FirstOpen requested after a renderer failure. Overlay remains disabled fail-open; gameplay/hotkeys remain active.");
            }

            return toggled;
        }

        g_requestedVisible.store(
            next,
            std::memory_order_release);

        if (next) {
            AcquireOverlayCursorClip();
            g_uiLoaded = false;

            if (!g_firstOpenRequested.exchange(
                    true,
                    std::memory_order_acq_rel)) {

                Log(
                    "[OVERLAY] A21 FirstOpen requested: floating window, selective ImGui input capture.");
            }
        } else {
            ReleaseOverlayCursorClip();

            Log(
                "[OVERLAY] A21 floating window closed with overlay toggle.");
        }
    }

    return toggled;
}

bool OverlayConsumeReloadRequest() {
    return g_reloadRequested.exchange(
        false,
        std::memory_order_acq_rel);
}

bool OverlayConsumeSpawnRequest(
    std::uint64_t& displayRid) {

    displayRid =
        g_spawnRequest.exchange(
            0,
            std::memory_order_acq_rel);

    return displayRid != 0;
}

void OverlayPublishRuntimeWeaponRids(
    const std::uint64_t* displayRids,
    std::size_t count) {

    std::lock_guard<std::mutex> lock(
        g_runtimeRidMutex);

    g_currentRuntimeRids.clear();

    if (displayRids && count) {
        g_currentRuntimeRids.assign(
            displayRids,
            displayRids + count);

        std::sort(
            g_currentRuntimeRids.begin(),
            g_currentRuntimeRids.end());

        g_currentRuntimeRids.erase(
            std::unique(
                g_currentRuntimeRids.begin(),
                g_currentRuntimeRids.end()),
            g_currentRuntimeRids.end());

        for (const std::uint64_t rid :
             g_currentRuntimeRids) {

            if (std::find(
                    g_sessionRuntimeRids.begin(),
                    g_sessionRuntimeRids.end(),
                    rid) ==
                g_sessionRuntimeRids.end()) {

                g_sessionRuntimeRids.push_back(
                    rid);
            }
        }

        std::sort(
            g_sessionRuntimeRids.begin(),
            g_sessionRuntimeRids.end());
    }
}

bool OverlayConsumeDiscoveryRefreshRequest() {
    return g_discoveryRefreshRequested.exchange(false, std::memory_order_acq_rel);
}

bool OverlayIsVisible() {
    return
        g_overlayReady.load(
            std::memory_order_acquire) &&
        g_requestedVisible.load(
            std::memory_order_acquire);
}

const char* OverlayStatus() {
    switch (
        static_cast<OverlayStage>(
            g_stage.load(
                std::memory_order_acquire))) {

    case OverlayStage::Bootstrap:
        return "Q Protocol A21 compatibility DX12 bootstrap";

    case OverlayStage::RuntimeHooksReady:
        return "Q Protocol A21 hooks ready; waiting for DIRECT queue";

    case OverlayStage::QueueCaptured:
        return "Q Protocol A26 verified DXGI presenting queue captured";

    case OverlayStage::ImGuiReady:
        return "Q Protocol A21 floating DX12 ImGui ready";

    case OverlayStage::InitFailed:
        return "Q Protocol overlay initialization failed safely; gameplay core remains active";

    case OverlayStage::RenderFailed:
        return "Q Protocol overlay render failed safely; gameplay core remains active";

    case OverlayStage::ResizeFailed:
        return "Q Protocol overlay resize failed safely; gameplay core remains active";

    case OverlayStage::FenceTimeout:
        return "Q Protocol overlay GPU synchronization timeout; gameplay core remains active";

    case OverlayStage::DeviceLost:
        return "Q Protocol overlay D3D12 DEVICE_LOST; rendering disabled for this session";

    case OverlayStage::Disabled:
        return "Q Protocol overlay disabled for this session; gameplay core remains active";

    default:
        return "Q Protocol overlay unknown state";
    }
}

void OverlayShutdown() {
    ReleaseOverlayCursorClip();

    g_requestedVisible.store(
        false,
        std::memory_order_release);

    g_overlayReady.store(
        false,
        std::memory_order_release);

    g_sessionRendererDisabled.store(
        true,
        std::memory_order_release);

    if (g_minHookInitialized) {
        if (g_presentHookTarget) {
            MH_DisableHook(
                g_presentHookTarget);
        }

        if (g_resizeHookTarget) {
            MH_DisableHook(
                g_resizeHookTarget);
        }

        if (g_executeHookTarget) {
            MH_DisableHook(
                g_executeHookTarget);
        }
        if (g_factoryCreateSwapHookTarget)
            MH_DisableHook(g_factoryCreateSwapHookTarget);
        if (g_factoryCreateHwndHookTarget)
            MH_DisableHook(g_factoryCreateHwndHookTarget);
    }

    {
        std::lock_guard<std::recursive_mutex> lock(
            g_renderMutex);

        const bool safe =
            ShutdownImGuiLocked(
                "Shutdown.GPUDrain",
                3000);

        if (!safe) {
            Log(
                "[OVERLAY] Shutdown kept DX12 allocations alive because GPU completion was not proven. Process teardown will reclaim them.");
        }

        for (auto& entry : g_verifiedSwapQueues) {
            if (entry.queue) entry.queue->Release();
        }
        g_verifiedSwapQueues.clear();
    }

    ID3D12CommandQueue* queue =
        g_commandQueue.exchange(
            nullptr,
            std::memory_order_acq_rel);

    if (queue) {
        queue->Release();
    }

    if (g_minHookInitialized) {
        if (g_presentHookTarget) {
            MH_RemoveHook(
                g_presentHookTarget);
        }

        if (g_resizeHookTarget) {
            MH_RemoveHook(
                g_resizeHookTarget);
        }

        if (g_executeHookTarget) {
            MH_RemoveHook(
                g_executeHookTarget);
        }
        if (g_factoryCreateSwapHookTarget)
            MH_RemoveHook(g_factoryCreateSwapHookTarget);
        if (g_factoryCreateHwndHookTarget)
            MH_RemoveHook(g_factoryCreateHwndHookTarget);

        MH_Uninitialize();

        g_minHookInitialized =
            false;
    }

    g_presentHookTarget = nullptr;
    g_resizeHookTarget = nullptr;
    g_executeHookTarget = nullptr;
    g_factoryCreateSwapHookTarget = nullptr;
    g_factoryCreateHwndHookTarget = nullptr;

    g_originalPresent = nullptr;
    g_originalResizeBuffers = nullptr;
    g_originalExecuteCommandLists = nullptr;
    g_originalFactoryCreateSwap = nullptr;
    g_originalFactoryCreateHwnd = nullptr;

    SetStage(
        OverlayStage::Disabled);
}

} // namespace qp

namespace qp {
unsigned OverlayConsumeControllerRequests(){
    constexpr unsigned mask=((1u<<experimental::ActionCount)-1u)&~((1u<<experimental::Ground)|(1u<<experimental::Drop)|(1u<<experimental::Menu));
    return experimental::pending.fetch_and(~mask)&mask;
}
}
