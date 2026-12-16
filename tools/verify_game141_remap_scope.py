"""Preserve v0.9.9 behavior; permit reviewed native RVAs, exact preimages and version only."""
from pathlib import Path
import subprocess,re,json
BASE='33015502160305a4652fd93a47bf7d52f2177750'
r=json.loads(Path('evidence/dec2026/native-map-1.4.1.27382578.json').read_text(encoding='utf-8'));mapping={int(a,16):int(b,16) for a,b in r['mapping'].items()}
def old(p):return subprocess.check_output(['git','show',f'{BASE}:{p}'],encoding='utf-8')
def mapped(s):
 return re.sub(r'0x[0-9A-Fa-f]+',lambda x:f'0x{mapping[int(x[0],16)]:08X}' if int(x[0],16)>=0x100000 and int(x[0],16) in mapping and int(x[0],16) not in [0x100000,0x1000000,0x2000000] else x[0],s)
def normalized(s):
 s=re.sub(r'const(?:expr)? BYTE (?:expected\d+|k\w+Preimage)\[\d*\]\s*=\s*\{[^}]+\};','REVIEWED_BYTES',s)
 return ''.join(re.sub(r'//[^\n]*','',s).split())
protected=['src/GameplayHook.asm','src/AutoSpawnHook.asm','src/runtime/OwnedAutoSpawn.h','src/runtime/PlayableSession.h','src/runtime/GameplayMailbox.h','src/runtime/ControllerBindings.h','src/runtime/WeaponSwap.h','src/runtime/WorldPlacement.h','src/runtime/OverlayFence.h','src/OverlayA19.cpp','src/Overlay.h','src/ExperimentalControls.h','src/ExperimentalWeaponCandidates.h','src/WorldLab.h','src/Updates.cpp','config/QProtocol.ini','updater/UpdateEngine.cs','src/dxgi_proxy/ProxyDxgi.cpp','src/first_debug/imgui_impl_dx12_first_debug.cpp','tests/GameplayHooksSmoke.asm','tests/GameplayHooksSmoke.cpp','tests/AutoSpawnHookSmoke.asm','tests/AutoSpawnHookSmoke.cpp','tests/OverlayBackendFrames.cpp','tests/OverlayFenceTests.cpp','tests/OverlayFenceGpuSmoke.cpp','tests/MenuSmoke.cpp','tests/ControllerBindingsTests.cpp']
for p in protected:assert Path(p).read_text(encoding='utf-8')==old(p),p
changed=['src/QProtocol.cpp','src/NativeDeliveryGuards.inl','src/NativePlayerGuards.inl','src/WorldLabGuards.inl','src/WorldLabRuntime.inl','src/runtime/NativePlayer.h','src/runtime/NativeInventory.h','src/runtime/EquippedWeapon.h','src/runtime/NativeSourceBindings.h','tests/NativePlayerTests.cpp','tests/NativeInventoryTests.cpp','tests/OwnedAutoSpawnTests.cpp','tests/WorldLabTests.cpp','tests/NativeSourceBindingsTests.cpp']
for p in changed:
 expected=mapped(old(p)).replace('Steam build 27297822','Steam build 27382578')
 assert normalized(Path(p).read_text(encoding='utf-8'))==normalized(expected),p+' functional change outside reviewed relocation'
expected=old('src/Updates.h').replace('Build = 52','Build = 53').replace('"v0.9.9"','"v0.9.10-beta.1"');assert Path('src/Updates.h').read_text()==expected
assert not r['structureChanges'] and r['allGuardInstructionSemanticsEqualExceptRelocations'] and len(r['guards'])==48 and len(r['types'])==6
print('Game1.4.1 scope PASS: reviewed native/PE locations and exact guards only; accepted v0.9.9 player/grant/AUTO/ASM/menu/GPU/input/discovery/updater/defaults retained. Game test pending.')
