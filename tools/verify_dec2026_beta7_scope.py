"""Scope beta.7: preserve successful weapon delivery; per-slot rendering and experimental discovery only."""
from pathlib import Path
import subprocess,json,re
BASE='cc4e907a7f6d1b3f3d2172675ffae8d407b30b11'
def old(p):return subprocess.check_output(['git','show',f'{BASE}:{p}'],encoding='utf-8')
protected=['src/GameplayHook.asm','src/AutoSpawnHook.asm','src/NativeDeliveryGuards.inl','src/NativePlayerGuards.inl','src/WorldLabGuards.inl','src/WorldLabRuntime.inl','src/runtime/NativeSourceBindings.h','src/runtime/NativePlayer.h','src/runtime/NativeInventory.h','src/runtime/OwnedAutoSpawn.h','src/runtime/PlayableSession.h','src/runtime/GameplayMailbox.h','src/runtime/ControllerBindings.h','src/runtime/WeaponSwap.h','src/runtime/WorldPlacement.h','src/ExperimentalControls.h','src/WorldLab.h','src/Updates.cpp','config/QProtocol.ini','updater/UpdateEngine.cs','src/dxgi_proxy/ProxyDxgi.cpp']
for p in protected:assert Path(p).read_text(encoding='utf-8-sig')==old(p),p
core=Path('src/QProtocol.cpp').read_text();a=core.index('        if (OverlayConsumeDiscoveryRefreshRequest())');b=core.index('        std::uint64_t overlayDisplayRid = 0;',a)
assert 'BuildGraphIndex();' in core[a:b] and 'if (ready)' in core[a:b] and 'QueueWeapon' not in core[a:b]
assert core[:a]+core[b:]==old('src/QProtocol.cpp'),'Native delivery/core changed'
h=Path('src/Overlay.h').read_text().replace('bool OverlayConsumeDiscoveryRefreshRequest();\n','');assert h==old('src/Overlay.h')
backend=Path('src/first_debug/imgui_impl_dx12_first_debug.cpp').read_text();a=backend.index('// Host selects the same slot');b=backend.index('// Buffers used during the rendering of a frame',a)
assert 'bd->frameIndex = index - 1;' in backend[a:b] and 'index >= bd->numFramesInFlight' in backend[a:b]
assert backend[:a]+backend[b:]==old('src/first_debug/imgui_impl_dx12_first_debug.cpp'),'Unexpected backend change'
src=Path('src/OverlayA19.cpp').read_text();before=old('src/OverlayA19.cpp')
render=src[src.index('void RenderOverlayFrameLocked('):src.index('HRESULT __stdcall HookPresent(')]
assert 'PollOverlayFence(frame.fenceValue, completed)' in render and 'WaitForSingleObject' not in render and 'WaitForFenceValue' not in render
assert 'g_overlayNextFenceReportAt = now + 5000' in render
assert 'g_commandList, index)' in render and 'ImGui_ImplDX12_QP_SelectFrame(frameIndex)' in src
assert 'PollOverlayFence(frame.fenceValue, g_nextFenceValue' not in render
# Restore only explicitly reviewed blocks before comparing all remaining UI/render/input code.
a=src.index('    const UINT64 completed = g_fence->GetCompletedValue();',src.index('void RenderOverlayFrameLocked('));b=src.index('    frame.fenceValue = 0;',a)
c=before.index('    const UINT64 completed = g_fence->GetCompletedValue();',before.index('void RenderOverlayFrameLocked('));d=before.index('    frame.fenceValue = 0;',c)
src=src[:a]+before[c:d]+src[b:]
for start,end in [('void DrawRuntimeDiscoveryTab()','void DrawDebugTab()')]:
 a=src.index(start);b=src.index(end,a);c=before.index(start);d=before.index(end,c);src=src[:a]+before[c:d]+src[b:]
a=src.index('bool QueueDiscoveryTest(');b=src.index('void DrawRuntimeDiscoveryTab()',a);src=src[:a]+src[b:]
a=src.index('bool OverlayConsumeDiscoveryRefreshRequest()');b=src.index('bool OverlayIsVisible()',a);src=src[:a]+src[b:]
a=src.index('    for (const auto& candidate : kExperimentalWeaponCandidates)',src.index('void LoadRuntimeCatalog()'));b=src.index('    std::sort(',a);src=src[:a]+src[b:]
for line in ['#include "ExperimentalWeaponCandidates.h"','extern "C" bool ImGui_ImplDX12_QP_SelectFrame(UINT index);','std::atomic<bool> g_discoveryRefreshRequested{false};','bool g_showExperimentalResourceIds = true;','        if (!ImGui_ImplDX12_QP_SelectFrame(frameIndex)) return false;']:
 src=src.replace(line+'\n','')
src=src.replace('ID3D12GraphicsCommandList* commandList, UINT frameIndex)', 'ID3D12GraphicsCommandList* commandList)').replace('g_commandList, index))','g_commandList))')
src=src.replace('UINT64 g_overlayNextFenceReportAt = 0; // Protected by g_renderMutex.\nUINT64 g_overlayDeferredFrames = 0;','bool g_overlayFenceDeferred = false; // Protected by g_renderMutex.').replace('    g_overlayNextFenceReportAt = 0;\n    g_overlayDeferredFrames = 0;','    g_overlayFenceDeferred = false;')
assert src==before,'Unreviewed change outside render-slot/discovery code'
records=json.loads(Path('evidence/dec2026/beta7-experimental-candidates.json').read_text())['entries'];header=Path('src/ExperimentalWeaponCandidates.h').read_text()
assert len(records)==18 and len(re.findall(r'0x[0-9A-F]{16}',header))==18
for row in records:assert row['rid'] in header and row['presentAsTEMP'] and row['pathHashMatches'] and not row['patchDeletions']
assert 'Build = 51' in Path('src/Updates.h').read_text() and 'v0.9.9-beta.7' in Path('src/Updates.h').read_text()
print('Beta.7 scope PASS: per-slot allocator/upload pairing and experimental discovery only; weapon delivery/AUTO/ASM/guards/profiles/defaults/input/queue binding preserved.')
