from pathlib import Path
import subprocess
BASE='5e6e10762d464820cc4fc4e75bd2a93646c3d6f7'
def old(p):return subprocess.check_output(['git','show',f'{BASE}:{p}'],encoding='utf-8')
for p in ['src/AutoSpawnHook.asm','src/GameplayHook.asm','src/NativeDeliveryGuards.inl','src/NativePlayerGuards.inl','src/Updates.cpp','config/QProtocol.ini','updater/UpdateEngine.cs','src/runtime/NativeInventory.h','src/runtime/NativePlayer.h','src/runtime/PlayableSession.h','src/runtime/GameplayMailbox.h','src/runtime/OwnedAutoSpawn.h','src/first_debug/imgui_impl_dx12_first_debug.cpp','src/dxgi_proxy/ProxyDxgi.cpp']:
 assert Path(p).read_text(encoding='utf-8')==old(p),p
core=Path('src/QProtocol.cpp').read_text(encoding='utf-8')
for addition in ['#include "WorldLab.h"\n','#include "runtime/WorldPlacement.h"\n','#include "runtime/EquippedWeapon.h"\n','void PollWorldLab();\nvoid TickWorldLab();\nbool LabOwnsCompletion(std::uintptr_t source, std::uintptr_t reference);\n','        PollWorldLab();\n','namespace qp {\n#include "WorldLabRuntime.inl"\n}\n','    qp::TickWorldLab();\n']:
 assert core.count(addition)==1,addition
 core=core.replace(addition,'')
core=core.replace('qp::LabOwnsCompletion(source, reference) || ','')
assert core==old('src/QProtocol.cpp'),'Unexpected changes to validated grant/session/native dispatch paths'
lab=Path('src/WorldLabRuntime.inl').read_text(encoding='utf-8')
assert 'g_labOwned' in lab and 'g_ownedAutoSpawns.Track' not in lab,'Lab must not collide with AUTO ticket namespace'
assert 'ValidateWorldLabMap()' in lab and 'g_labFault' in lab
assert 'SendInput' not in lab
assert 'v0.9.9-beta.2' in Path('src/Updates.h').read_text()
print('World lab scope PASS: validated native/player/AUTO/GPU/updater/default INI preserved; new calls confined to explicit lab requests and separate ownership ledger. Gameplay not validated.')
