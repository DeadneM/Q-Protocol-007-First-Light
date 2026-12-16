"""Verify reviewed source guards, optionally against a private exact 1.4 executable."""
import argparse,json,re,struct
from collections import Counter
from pathlib import Path
from audit_game_executable import audit
parser=argparse.ArgumentParser(description=__doc__)
parser.add_argument('executable',nargs='?',type=Path)
args=parser.parse_args()
report=json.loads(Path('evidence/dec2026/native-map-1.4.1.27382578.json').read_text(encoding='utf-8'))
core=Path('src/QProtocol.cpp').read_text(encoding='utf-8');guards=[]
pattern=r'const BYTE expected\d+\[\]\s*=\s*\{([^}]+)\};[\s\S]*?(?:!code\("[^"]+",\s*|!SafeRead\(g_exeBase\s*\+\s*)(0x[0-9A-Fa-f]+)'
for file in ['src/QProtocol.cpp','src/NativePlayerGuards.inl','src/NativeDeliveryGuards.inl','src/WorldLabGuards.inl']:
    for raw,rva in re.findall(pattern,Path(file).read_text(encoding='utf-8')):
        guards.append((int(rva,16),bytes(int(v,16) for v in re.findall(r'0x([0-9A-Fa-f]{2})',raw))))
for name,body in re.findall(r'constexpr BYTE (k\w+Preimage)\[\d+\]\s*=\s*\{([^}]+)\}',core):
    rva=int(re.search(r'constexpr std::uintptr_t '+name.replace('Preimage','Rva')+r'\s*=\s*(0x[0-9A-Fa-f]+)',core)[1],16)
    guards.append((rva,bytes(int(v,16) for v in re.findall(r'0x([0-9A-Fa-f]{2})',body))))
expected=[(int(g['new'],16),bytes.fromhex(g['bytes'])) for g in report['guards']]
assert len(guards)==48 and Counter(guards)==Counter(expected),'Missing or unreviewed guard range'
links=[]
block=re.search(r'links\[\]\[2\] = \{([\s\S]+?)\n    \};',core)[1]
links.extend((int(a,16),int(b,16)) for a,b in re.findall(r'\{(0x[0-9A-F]+), (0x[0-9A-F]+)\}',block))
player=Path('src/NativePlayerGuards.inl').read_text(encoding='utf-8')
x=re.search(r'g_exeBase \+ (0x[0-9A-F]+), method\).*?method != g_exeBase \+ (0x[0-9A-F]+)',player)
links.append((int(x[1],16),int(x[2],16)))
delivery=Path('src/NativeDeliveryGuards.inl').read_text(encoding='utf-8')
for field in ['placement','worldThrow']:
    x=re.search(r'g_exeBase \+ (0x[0-9A-F]+), '+field+r'\).*?'+field+r' != g_exeBase \+ (0x[0-9A-F]+)',delivery)
    links.append((int(x[1],16),int(x[2],16)))
assert len(links)==8
assert 'kExpectedSizeOfImage = 0x06E8A000' in core and 'kExpectedTimeDateStamp = 0x6B1FCF6F' in core
assert 'owner + 0x11558' in core and '0xFD, reinterpret_cast<void*>(owner + 0x114B8)' in core
assert 'kAmmoLockOffset          = 0x24830' in core and 'kAmmoNotifyEventId        = 0x1E8' in core
if args.executable:
    inv=audit(args.executable,Path('src/QProtocol.cpp'))
    assert inv['sha256']==report['exeSha256'] and inv['timestamp'].lower()==report['timestamp'].lower()
    assert int(inv['size_of_image'],16)==int(report['sizeOfImage'],16)
    data=args.executable.read_bytes()
    def read(rva,size):
        section=next(s for s in inv['sections'] if s['rva']<=rva and rva+size<=s['rva']+s['raw_size'])
        offset=section['offset']+rva-section['rva'];return data[offset:offset+size]
    for rva,value in guards:assert read(rva,len(value))==value,hex(rva)
    base=int(inv['image_base'],16)
    for at,target in links:assert struct.unpack('<Q',read(at,8))[0]==base+target,hex(at)
    for name,site in [('kLtkNaturalFalse',0x019B0323),('kLtkNativeTrue',0x019B039E)]:
        raw=re.search(r'constexpr BYTE '+name+r'\[3\]\s*=\s*\{([^}]+)',core)[1]
        value=bytes(int(x,16) for x in re.findall(r'0x([0-9A-F]{2})',raw))
        assert read(site,3)==value
    assert all(x['old_site_matches'] for x in inv['preimages'].values())
    print('PRIVATE PE PASS: exact supported SHA/PE, 48 byte ranges, 8 pointer links and native 3-byte LTK force sites. Game not run.')
else:
    print('Reviewed native map source PASS: 48 exact byte ranges and 8 pointer links present. CI has no game executable; no gameplay claim.')
