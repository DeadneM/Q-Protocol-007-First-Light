"""Preserve beta.5 weapon delivery while correcting the menu fence gate."""
from pathlib import Path
import subprocess,hashlib
BASE='a9d09856740412fcf9e0344e3180e3c4d1e2306d'
protected=['src/QProtocol.cpp','src/GameplayHook.asm','src/AutoSpawnHook.asm','src/NativeDeliveryGuards.inl','src/NativePlayerGuards.inl','src/WorldLabGuards.inl','src/WorldLabRuntime.inl','src/runtime/NativeSourceBindings.h','src/runtime/NativePlayer.h','src/runtime/NativeInventory.h','src/runtime/OwnedAutoSpawn.h','src/runtime/PlayableSession.h','src/runtime/GameplayMailbox.h','src/runtime/ControllerBindings.h','src/runtime/WeaponSwap.h','src/runtime/WorldPlacement.h','src/Overlay.h','src/ExperimentalControls.h','src/WorldLab.h','src/Updates.cpp','config/QProtocol.ini','updater/UpdateEngine.cs','src/dxgi_proxy/ProxyDxgi.cpp','src/first_debug/imgui_impl_dx12_first_debug.cpp']
for p in protected:
    old=subprocess.check_output(['git','show',f'{BASE}:{p}'],encoding='utf-8')
    assert Path(p).read_text(encoding='utf-8-sig')==old,p
src=Path('src/OverlayA19.cpp').read_text(encoding='utf-8')
render=src[src.index('void RenderOverlayFrameLocked('):src.index('HRESULT __stdcall HookPresent(')]
assert 'WaitForFenceValue' not in render and 'WaitForSingleObject' not in render
assert 'runtime::PollOverlayFence(frame.fenceValue, g_nextFenceValue, completed)' in render
pending=render.index('runtime::OverlayFenceState::Pending')
reset=render.index('frame.allocator')
assert pending<reset and 'return;' in render[pending:reset] and 'frame.fenceValue = 0;' not in render[pending:render.index('if (g_overlayFenceDeferred)',pending)]
assert 'OverlayFenceState::DeviceLost' in render and 'DisableOverlayRendering(OverlayStage::DeviceLost' in render
old=subprocess.check_output(['git','show',f'{BASE}:src/OverlayA19.cpp'],encoding='utf-8')
a=old.index('    if (!WaitForFenceValue(\n            frame.fenceValue,');b=old.index('    frame.fenceValue = 0;',a)
c=src.index('    const UINT64 completed = g_fence->GetCompletedValue();',src.index('void RenderOverlayFrameLocked('));d=src.index('    frame.fenceValue = 0;',c)
rest=src[:c]+old[a:b]+src[d:]
for line in ['#include "runtime/OverlayFence.h"','#include "AdditionalWeapons.h"','bool g_overlayFenceDeferred = false; // Protected by g_renderMutex.','    g_overlayFenceDeferred = false;']:
    rest=rest.replace(line+'\n','')
a=rest.index('    // Built-in additions are available');b=rest.index('    std::sort(',a);rest=rest[:a]+rest[b:]
a=rest.index('void SaveAdditionalWeaponCatalog()');b=rest.index('void SaveUiToIni()',a);rest=rest[:a]+rest[b:]
rest=rest.replace('    SaveAdditionalWeaponCatalog();\n','')
assert rest==old,'Changes outside reviewed render gate and additive catalog'
import json,re
records=json.loads(Path('evidence/dec2026/additional-firearms.json').read_text())['entries']
header=Path('src/AdditionalWeapons.h').read_text()
for row in records:
    assert row['pathHashMatches'] and row['presentAsTEMP'] and not row['patchDeletions']
    assert row['rid'] in header and row['alias'] in header
assert len(records)==5 and len(re.findall(r'0x[0-9A-F]{16}',header))==5
assert 'Build = 50' in Path('src/Updates.h').read_text() and 'v0.9.9-beta.6' in Path('src/Updates.h').read_text()
print('Menu scope PASS: nonblocking render fence and five additive experimental catalog entries; beta.5 weapon/source/player/AUTO/ASM/queue/input/backend/updater/INI preserved.')
