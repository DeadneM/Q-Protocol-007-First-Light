"""Audit the 27297822 relocation from the built, unvalidated source-link candidate."""
from pathlib import Path
import subprocess,re,json
BASE='003124aafac9728d247a51e3c3db8a4d9ada3055'
report=json.loads(Path('evidence/dec2026/native-map-1.4.27297822.json').read_text(encoding='utf-8'))
mapping={int(a,16):int(b,16) for a,b in report['mapping'].items()}
def old(p):return subprocess.check_output(['git','show',f'{BASE}:{p}'],encoding='utf-8')
def moved(s):
    return re.sub(r'0x[0-9A-Fa-f]+',lambda x:f'0x{mapping[int(x[0],16)]:08X}' if int(x[0],16)>=0x100000 and int(x[0],16) in mapping and int(x[0],16) not in [0x1000000,0x2000000] else x[0],s)
def strip_trace(s):
    for line in ['    const auto scanStartedAt = GetTickCount64();','    Log("[GRAPH] Scan completed in %llu ms, linked=%zu.", GetTickCount64()-scanStartedAt, g_graphs.size());','        Log("[OVERLAY] Toggle requested: next=%d rendererDisabled=%d key=%d", next ? 1 : 0, g_sessionRendererDisabled.load(std::memory_order_acquire) ? 1 : 0, toggleVk);']:
        s=s.replace(line+'\n','')
    return s

def normalized(s):
    s=strip_trace(s)
    s=re.sub(r'const(?:expr)? BYTE (?:expected\d+|k\w+Preimage)\[\d*\]\s*=\s*\{[^}]+\};','REVIEWED_BYTES',s)
    return ''.join(re.sub(r'//[^\n]*','',s).split())
protected=['src/GameplayHook.asm','src/AutoSpawnHook.asm','src/runtime/OwnedAutoSpawn.h','src/runtime/PlayableSession.h','src/runtime/GameplayMailbox.h','src/runtime/ControllerBindings.h','src/runtime/WeaponSwap.h','src/runtime/WorldPlacement.h','src/OverlayA19.cpp','src/Overlay.h','src/ExperimentalControls.h','src/WorldLab.h','src/Updates.cpp','config/QProtocol.ini','updater/UpdateEngine.cs','src/dxgi_proxy/ProxyDxgi.cpp','src/first_debug/imgui_impl_dx12_first_debug.cpp']
for p in protected:assert strip_trace(Path(p).read_text(encoding='utf-8'))==old(p),p
for p in ['src/QProtocol.cpp','src/NativeDeliveryGuards.inl','src/NativePlayerGuards.inl','src/WorldLabGuards.inl','src/WorldLabRuntime.inl','src/runtime/NativePlayer.h','src/runtime/NativeInventory.h','src/runtime/EquippedWeapon.h']:
    assert normalized(Path(p).read_text(encoding='utf-8'))==normalized(moved(old(p))),p+' unexpected functional change'
assert 'Build = 49' in Path('src/Updates.h').read_text() and 'v0.9.9-beta.5' in Path('src/Updates.h').read_text()
assert report['structureChanges']==[]
print('27297822 delta PASS: reviewed relocation/preimages only, source-binding repair and native ABI/session/AUTO/GPU/menu/controller/updater/defaults retained. Source receipt not game-validated.')
