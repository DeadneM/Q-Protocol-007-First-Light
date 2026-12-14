"""Scope of the 1.4 source-link repair; no native delivery or player redesign."""
from pathlib import Path
import subprocess,re
BASE='38d6d57274ad08f83fbc8dad520b85a9e83b4f55'
def old(p):return subprocess.check_output(['git','show',f'{BASE}:{p}'],encoding='utf-8')
for p in ['src/GameplayHook.asm','src/AutoSpawnHook.asm','src/NativePlayerGuards.inl','src/WorldLabGuards.inl','src/WorldLabRuntime.inl','src/runtime/NativePlayer.h','src/runtime/NativeInventory.h','src/runtime/OwnedAutoSpawn.h','src/runtime/PlayableSession.h','src/runtime/GameplayMailbox.h','src/runtime/EquippedWeapon.h','src/OverlayA19.cpp','src/ExperimentalControls.h','src/WorldLab.h','src/Updates.cpp','config/QProtocol.ini','updater/UpdateEngine.cs','src/dxgi_proxy/ProxyDxgi.cpp','src/first_debug/imgui_impl_dx12_first_debug.cpp']:
    assert Path(p).read_text(encoding='utf-8')==old(p),p
before=old('src/QProtocol.cpp');after=Path('src/QProtocol.cpp').read_text(encoding='utf-8')
after=after.replace('#include "runtime/NativeSourceBindings.h"\n','')
a=before.index('    for (const std::uintptr_t spawner : spawners) {');b=before.index('    for (auto it = g_graphs.begin();',a)
c=after.index('    NativeMemoryReader sourceReader;');d=after.index('    for (auto it = g_graphs.begin();',c)
assert after[:c]+before[a:b]+after[d:]==before,'Changes outside source graph linking'
assert 'runtime::ReadSourceComponents' in after[c:d] and 'sourceMask' in after[c:d]
delivery=Path('src/NativeDeliveryGuards.inl').read_text(encoding='utf-8')
for index in [14,15]:
    pattern=r'    const BYTE expected'+str(index)+r'\[\] = \{[^}]+\};\n    BYTE actual'+str(index)+r'\[sizeof\(expected'+str(index)+r'\)\]\{\};\n    if \([^\n]+\n'
    delivery,count=re.subn(pattern,'',delivery);assert count==1
assert delivery==old('src/NativeDeliveryGuards.inl'),'Original native checks changed'
assert 'Build = 47' in Path('src/Updates.h').read_text() and 'v0.9.9-beta.4' in Path('src/Updates.h').read_text()
print('Source-link repair scope PASS: only 24-byte cached-source discovery, two exact source-loop guards and version identity; native player/grant/AUTO/pickup/ASM/GPU/menu/updater/defaults retained. Gameplay pending.')
