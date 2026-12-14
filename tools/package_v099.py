"""Stable two-binary ZIP and exact-EXE updater manifest; no personal config."""
import hashlib,json,os,runpy,struct,sys,zipfile
from pathlib import Path
sys.argv=['tools/package_a35.py','52','Q-Protocol_v0.9.9']
runpy.run_path('tools/package_a35.py',run_name='__main__')
p=Path('dist/A52-package-checks.json');r=json.loads(p.read_text(encoding='utf-8'))
assert r['build']==52 and r['package']=='Q-Protocol_v0.9.9.zip'
with zipfile.ZipFile(Path('dist')/r['package']) as a:
    assert a.namelist()==['dxgi.dll','QProtocol.asi'] and a.testzip() is None
    assert b'v0.9.9' in a.read('QProtocol.asi')
    assert b'v0.9.9-beta.7' not in a.read('QProtocol.asi')
r.update(status='stable promotion of user-accepted beta.7; metadata-only rebuild',source=os.environ['GITHUB_SHA'],accepted_base='56aca25579c43c9168253334620f12355463a329')
p.write_text(json.dumps(r,indent=2)+'\n',encoding='utf-8')
tag='v0.9.9'
m={'schema':1,'build':52,'tag':tag,'exe_sha256':'1adc050b41b46e4c8ec7d31d1e48876b03d171853d1b52a77d14bede61a23f25','package':r['package'],'url':f'https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/download/{tag}/{r["package"]}','size':r['size'],'sha256':r['sha256'],'files':r['files']}
Path('dist/QProtocol-update.json').write_text(json.dumps(m,indent=2)+'\n',encoding='utf-8')
print('Stable package/manifest PASS: build52, two AMD64 binaries, exact EXE compatibility, no INI/README replacement.')
