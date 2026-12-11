"""Delta audit: no gameplay redesign hidden in the 1.4 port."""
from pathlib import Path
import subprocess,re,json
BASE='24a1c5a'
record=json.loads(Path('evidence/dec2026/native-map-1.4.json').read_text())
m={int(a,16):int(b,16) for a,b in record['mapping'].items()}
def old(p):return subprocess.check_output(['git','show',f'{BASE}:{p}'],encoding='utf-8')
def mapped(s):return re.sub(r'0x[0-9A-Fa-f]+',lambda x:f'0x{m[int(x[0],16)]:08X}' if int(x[0],16)>=0x100000 and int(x[0],16) in m and int(x[0],16) not in [0x1000000,0x2000000] else x[0],s)
def clean(s):
    s=re.sub(r'const(?:expr)? BYTE (?:expected\d+|k\w+Preimage)\[\d*\]\s*=\s*\{[^}]+\};','REVIEWED_BYTES',s)
    return ''.join(re.sub(r'//[^\n]*','',s).split())
protected=['src/OverlayA19.cpp','src/Overlay.h','src/ExperimentalControls.h','src/WorldLab.h','src/runtime/WorldPlacement.h','src/runtime/ControllerBindings.h','src/runtime/GameplayMailbox.h','src/runtime/PlayableSession.h','src/runtime/WeaponSwap.h','src/Updates.cpp','config/QProtocol.ini','updater/UpdateEngine.cs','src/dxgi_proxy/ProxyDxgi.cpp','src/first_debug/imgui_impl_dx12_first_debug.cpp']
for p in protected:assert Path(p).read_text(encoding='utf-8')==old(p),p
files=['src/QProtocol.cpp','src/NativePlayerGuards.inl','src/NativeDeliveryGuards.inl','src/WorldLabGuards.inl','src/WorldLabRuntime.inl','src/runtime/NativePlayer.h','src/runtime/NativeInventory.h','src/runtime/OwnedAutoSpawn.h','src/runtime/EquippedWeapon.h']
for p in files:
    s=mapped(old(p))
    if p=='src/QProtocol.cpp':
        s=s.replace('0x20AD0','0x215C0').replace('0x20B70','0x21660').replace('0x238E0','0x24830').replace('0x1DE;','0x1E8;')
        s=s.replace('owner + 0x10A68','owner + 0x11558').replace('0xF3, reinterpret_cast<void*>(owner + 0x109C8)','0xFD, reinterpret_cast<void*>(owner + 0x114B8)')
        s=s.replace('candidate + 0x120','candidate + 0x128').replace('graph.itemEntry + 0x120','graph.itemEntry + 0x128')
        s=s.replace('kLtkNaturalFalse[2] = {0x32, 0xD2}','kLtkNaturalFalse[3] = {0x45, 0x32, 0xC9}').replace('kLtkForceTrue[2]     = {0xB2, 0x01}','kLtkForceTrue[3]     = {0x41, 0xB1, 0x01}').replace('kLtkNativeTrue[2]    = {0xB2, 0x01}','kLtkNativeTrue[3]    = {0x41, 0xB1, 0x01}').replace('kLtkForceFalse[2]    = {0x32, 0xD2}','kLtkForceFalse[3]    = {0x45, 0x32, 0xC9}')
        a=s.index('    BYTE patch[15] = {');b=s.index('    const std::uint64_t target =',a)
        replacement='    BYTE patch[sizeof(kLtkObserveHookPreimage)]{};\n    memset(patch, 0x90, sizeof(patch));\n    patch[0]=0xFF;patch[1]=0x25;memset(patch+2,0,4);\n\n'
        s=s[:a]+replacement+s[b:]
        s=s.replace('bool ReadCode2(std::uintptr_t address, BYTE (&out)[2])','bool ReadLtkInstruction(std::uintptr_t address, BYTE (&out)[3])').replace('BYTE oldFalse[2]{}','BYTE oldFalse[3]{}').replace('BYTE oldTrue[2]{}','BYTE oldTrue[3]{}').replace('ReadCode2(','ReadLtkInstruction(')
        for arg in ['targetTrue','targetFalse','oldFalse','oldTrue']:s=s.replace(f', {arg}, 2)',f', {arg}, 3)')
    if p=='src/runtime/OwnedAutoSpawn.h':s=s.replace('source + 0x120','source + 0x128')
    if p=='src/WorldLabRuntime.inl':s=s.replace('0x1C458','0x1CF48').replace('0x1C3B8','0x1CEA8').replace('0x19D,','0x1A7,')
    assert clean(Path(p).read_text(encoding='utf-8'))==clean(s),p+' unexpected functional change'
asm=old('src/GameplayHook.asm').replace('add rsp, 100h','add rsp, 0D0h').replace('movzx eax, dl','movzx eax, r9b').replace('mov rdi, qword ptr [r11+06F0h]\n    and r8, qword ptr [rdi+rax*8]\n    test dl, dl','mov rdi, qword ptr [rdx+r8*8]\n    and rdi, rax\n    test r9b, r9b')
def assembly(s):return ''.join(re.sub(r';[^\n]*','',s).split())
assert assembly(asm)==assembly(Path('src/GameplayHook.asm').read_text())
assert assembly(old('src/AutoSpawnHook.asm'))==assembly(Path('src/AutoSpawnHook.asm').read_text())
assert 'Build = 46' in Path('src/Updates.h').read_text() and 'v0.9.9-beta.3' in Path('src/Updates.h').read_text()
print('1.4 port delta PASS: only reviewed native addresses/fields/events and ABI replay changes; menu/controller/AUTO-session/inventory logic/GPU/updater/default INI retained. Runtime validation pending.')
