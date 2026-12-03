from pathlib import Path
import subprocess
BASE='6e795d12a2ca4183dca5a69d49cebd2a9bc0954f'
def old(p):return subprocess.check_output(['git','show',f'{BASE}:{p}'],encoding='utf-8')
for p in ['src/AutoSpawnHook.asm','src/GameplayHook.asm','src/NativeDeliveryGuards.inl','src/NativePlayerGuards.inl','src/Updates.cpp','config/QProtocol.ini','updater/UpdateEngine.cs','src/runtime/NativeInventory.h','src/runtime/NativePlayer.h','src/runtime/PlayableSession.h','src/runtime/GameplayMailbox.h','src/first_debug/imgui_impl_dx12_first_debug.cpp','src/dxgi_proxy/ProxyDxgi.cpp']:
 assert Path(p).read_text(encoding='utf-8')==old(p),p
core=Path('src/QProtocol.cpp').read_text(encoding='utf-8')
base=old('src/QProtocol.cpp')
core=core.replace('        const unsigned controllerRequests=OverlayConsumeControllerRequests();\n','')
for key,action in [(1,6),(2,2),(3,3),(4,4)]:
 core=core.replace(f'keyPrevious[{key}]) || ((controllerRequests & (1u<<{action}))!=0);',f'keyPrevious[{key}]);')
core=core.replace('keyPrevious[5 + i]) || ((controllerRequests & (1u<<(7+i)))!=0);','keyPrevious[5 + i]);')
assert core==base,'Unexpected gameplay/native changes'
assert 'v0.9.9-beta.1' in Path('src/Updates.h').read_text()
assert 'native placement unavailable' in Path('src/OverlayA19.cpp').read_text()
assert 'SendInput' not in Path('src/ExperimentalControls.h').read_text()
print('Integration scope PASS: native code, GPU backend, updater and default INI preserved; ground/drop unavailable explicitly; controller uses semantic actions.')
