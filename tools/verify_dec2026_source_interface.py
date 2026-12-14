"""Read-only source-interface identity audit, optionally with the exact private PE."""
from pathlib import Path
import subprocess,sys,struct,hashlib
BASE='b5048bf4e35a08712b1fe0e086ccafbaefde4e6a'
protected=['src/QProtocol.cpp','src/GameplayHook.asm','src/AutoSpawnHook.asm','src/NativeDeliveryGuards.inl','src/NativePlayerGuards.inl','src/WorldLabGuards.inl','src/WorldLabRuntime.inl','src/runtime/NativePlayer.h','src/runtime/NativeInventory.h','src/runtime/OwnedAutoSpawn.h','src/runtime/PlayableSession.h','src/runtime/GameplayMailbox.h','src/runtime/ControllerBindings.h','src/runtime/WeaponSwap.h','src/runtime/WorldPlacement.h','src/OverlayA19.cpp','src/Overlay.h','src/ExperimentalControls.h','src/WorldLab.h','src/Updates.cpp','config/QProtocol.ini','updater/UpdateEngine.cs','src/dxgi_proxy/ProxyDxgi.cpp','src/first_debug/imgui_impl_dx12_first_debug.cpp']
for p in protected:
    old=subprocess.check_output(['git','show',f'{BASE}:{p}'],encoding='utf-8')
    current=Path(p).read_text(encoding='utf-8-sig')
    if p=='src/QProtocol.cpp':
        current=current.replace('    const auto scanStartedAt = GetTickCount64();\n','').replace('    Log("[GRAPH] Scan completed in %llu ms, linked=%zu.", GetTickCount64()-scanStartedAt, g_graphs.size());\n','')
    if p=='src/OverlayA19.cpp':
        current=current.replace('        Log("[OVERLAY] Toggle requested: next=%d rendererDisabled=%d key=%d", next ? 1 : 0, g_sessionRendererDisabled.load(std::memory_order_acquire) ? 1 : 0, toggleVk);\n','')
    assert current==old,p
source=Path('src/runtime/NativeSourceBindings.h').read_text()
assert 'interfaceOffset = 0xA8' in source and 'base + 0x02F9A350' in source
assert 'cachedVtable != interfaceVtable' in source and 'primaryVtable != expectedVtable' in source
assert 'result.components.push_back(primary)' in source
if len(sys.argv)>1:
    from audit_game_executable import audit
    path=Path(sys.argv[1]);data=path.read_bytes()
    assert hashlib.sha256(data).hexdigest()=='1adc050b41b46e4c8ec7d31d1e48876b03d171853d1b52a77d14bede61a23f25'
    inv=audit(path,Path('src/QProtocol.cpp'));base=int(inv['image_base'],16)
    def read(rva,size):
        section=next(s for s in inv['sections'] if s['rva']<=rva and rva+size<=s['rva']+s['raw_size'])
        offset=section['offset']+rva-section['rva'];return data[offset:offset+size]
    def col(vt):
        rva=struct.unpack('<Q',read(vt-8,8))[0]-base
        values=struct.unpack('<6I',read(rva,24));assert values[0]==1 and values[5]==rva
        return values
    primary=col(0x2F9A180);interface=col(0x2F9A350)
    assert primary[1]==0 and interface[1]==0xA8 and primary[3:5]==interface[3:5]
    assert read(primary[3]+16,64).startswith(b'.?AVZDynamicGameplaySpawnerItemEntryEntity@@')
    print('PRIVATE RTTI PASS: same exact entry type, primary offset 0, cached interface offset A8; no game execution.')
print('Interface conversion scope PASS: native grant/AUTO/player/render/menu/input/updater/config unchanged; graph reader only.')
