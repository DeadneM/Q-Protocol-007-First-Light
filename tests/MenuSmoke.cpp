// Exercise the actual ImGui presentation on CPU. No window, game, GPU or network.
#include "../src/OverlayA19.cpp"
#include "imgui_internal.h"
#include <filesystem>
#include <fstream>
#include <iterator>
#include <cmath>
namespace qp { void Log(const char*, ...) {} }

int main() {
    if(qp::updates::Beta() || !qp::updates::CheckAtStart()) return 7;
    namespace fs=std::filesystem;
    fs::path dir=fs::temp_directory_path()/(L"QProtocol-MenuSmoke-"+std::to_wstring(GetCurrentProcessId()));
    fs::create_directories(dir);
    const fs::path ini=dir/L"QProtocol.ini";
    if(!qp::updates::EnsureDefaultIni(ini.wstring())) return 1;
    { std::ofstream out(ini,std::ios::app|std::ios::binary); out << "\n; personal settings retained\n"; }
    auto read=[&](){std::ifstream f(ini,std::ios::binary);return std::string(std::istreambuf_iterator<char>(f),{});};
    const auto personal=read();
    if(!qp::updates::EnsureDefaultIni(ini.wstring()) || read()!=personal) return 2;
    for(const ImVec2 display : {ImVec2(640,480),ImVec2(900,720),ImVec2(1280,900)}) {
        ImGui::CreateContext();
        auto& io=ImGui::GetIO();io.IniFilename=nullptr;io.LogFilename=nullptr;
        io.DisplaySize=display;io.DeltaTime=1.0f/60;
        unsigned char* pixels=nullptr;int w=0,h=0;io.Fonts->GetTexDataAsRGBA32(&pixels,&w,&h);
        qp::g_iniPath=ini.wstring();qp::g_uiLoaded=false;qp::ApplyStyle();
        for(int frame=0;frame<3;++frame) {
            ImGui::NewFrame();qp::DrawOverlayWindow();ImGui::Render();
            auto* window=ImGui::FindWindowByName("Q Protocol");
            if(!window || window->Size.x>display.x || window->Size.y>display.y) return 3;
            auto* data=ImGui::GetDrawData();
            if(!data || !data->Valid || (frame==2 && data->TotalVtxCount==0)) return 4;
            for(int n=0;n<data->CmdListsCount;++n) for(const auto& v:data->CmdLists[n]->VtxBuffer)
                if(!std::isfinite(v.pos.x)||!std::isfinite(v.pos.y)) return 5;
        }
        // Also construct the real Updates tab without starting its worker.
        ImGui::NewFrame();ImGui::Begin("Updates test");qp::DrawUpdatesTab();ImGui::End();ImGui::Render();
        ImGui::NewFrame();ImGui::Begin("Experimental test");qp::DrawExperimentalTab();ImGui::End();ImGui::Render();
        // Exercise the real unified controls table at every tested viewport.
        ImGui::NewFrame();
        ImGui::SetNextWindowSize(ImVec2(display.x-20,display.y-20));
        ImGui::Begin("Controls test");qp::DrawHotkeysTab();
        const auto* controls=ImGui::GetCurrentContext()->Tables.GetByKey(ImGui::GetID("hotkeys"));
        if(!controls || controls->ColumnsCount!=3 || controls->CurrentRow!=13)return 21;
        ImGui::End();ImGui::Render();
        ImGui::NewFrame();ImGui::Begin("Runtime discovery test");qp::DrawRuntimeDiscoveryTab();ImGui::End();ImGui::Render();
        ImGui::DestroyContext();
    }
    if(read()!=personal) return 6;
    qp::LoadWeaponCatalog();qp::LoadRuntimeCatalog();
    for(const auto& candidate:qp::kExperimentalWeaponCandidates){
        if(qp::IsCataloguedRid(candidate.rid) || !qp::FindRuntimeEntryByRid(candidate.rid))return 12;
    }
    qp::g_playerReady.store(true);qp::g_spawnRequest.store(0);
    const auto candidate=qp::kExperimentalWeaponCandidates[0].rid;
    if(qp::QueueDiscoveryTest(candidate,"CPU candidate",{}) || qp::g_spawnRequest.load()!=0)return 13;
    if(!qp::QueueDiscoveryTest(candidate,"CPU candidate",{candidate}))return 14;
    std::uint64_t request=0;
    if(!qp::OverlayConsumeSpawnRequest(request) || request!=candidate)return 15;
    qp::g_discoveryRefreshRequested.store(true);
    if(!qp::OverlayConsumeDiscoveryRefreshRequest() || qp::OverlayConsumeDiscoveryRefreshRequest())return 16;
    if(read()!=personal)return 17;
    qp::experimental::Load(ini.wstring());
    if(qp::experimental::enabled) return 8;
    if(!qp::experimental::automatic) return 18; // New INI uses automatic detection.
    {std::lock_guard<std::mutex> lock(qp::experimental::settingsMutex);
     qp::experimental::enabled=true;
     qp::experimental::automatic=false;qp::experimental::controller=2;
     qp::experimental::bindings[qp::experimental::Loadout]={0x1000,0x100,true};
     if(!qp::experimental::Save()) return 9;}
    qp::experimental::Load(ini.wstring());
    const auto binding=qp::experimental::bindings[qp::experimental::Loadout];
    if(!qp::experimental::enabled || binding.button!=0x1000 || binding.modifier!=0x100 || !binding.chord) return 10;
    if(qp::experimental::automatic || qp::experimental::controller!=2)return 19;
    // Legacy manual slot remains authoritative when AutoDetect does not exist.
    WritePrivateProfileStringW(L"ExperimentalController",L"AutoDetect",nullptr,ini.c_str());
    qp::experimental::Load(ini.wstring());
    if(qp::experimental::automatic || qp::experimental::controller!=2)return 20;
    if(read().find("personal settings retained")==std::string::npos) return 11;
    fs::remove_all(dir);
    printf("Menu/bootstrap smoke PASS: 3 viewport sizes, real Updates/Experimental tabs, default INI creation, byte-preserving reuse, experimental discovery/shared request routing and controller settings roundtrip. No game or network.\n");
    return 0;
}
