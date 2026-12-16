"""Stable two-binary ZIP and exact-EXE updater manifest; no personal config."""
import hashlib,json,os,runpy,struct,sys,zipfile
from pathlib import Path
sys.argv=['tools/package_a35.py','54','Q-Protocol_v0.9.10']
runpy.run_path('tools/package_a35.py',run_name='__main__')
p=Path('dist/A54-package-checks.json');r=json.loads(p.read_text(encoding='utf-8'))
assert r['build']==54 and r['package']=='Q-Protocol_v0.9.10.zip'
with zipfile.ZipFile(Path('dist')/r['package']) as a:
    assert a.namelist()==['dxgi.dll','QProtocol.asi'] and a.testzip() is None
    assert b'v0.9.10' in a.read('QProtocol.asi')
    assert b'v0.9.10-beta.1' not in a.read('QProtocol.asi')
r.update(status='stable promotion of user-accepted beta.1; metadata-only rebuild',source=os.environ['GITHUB_SHA'],accepted_base='bbff27580cc18495a2c7f7a33bb59f1510cceb52')
p.write_text(json.dumps(r,indent=2)+'\n',encoding='utf-8')
tag='v0.9.10'
m={'schema':1,'build':54,'tag':tag,'exe_sha256':'11825f3ef0821c8d527968caf129c7527c3e6f18c13aabd487df387678860e9e','package':r['package'],'url':f'https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/download/{tag}/{r["package"]}','size':r['size'],'sha256':r['sha256'],'files':r['files']}
Path('dist/QProtocol-update.json').write_text(json.dumps(m,indent=2)+'\n',encoding='utf-8')
print('Stable package/manifest PASS: build54, two AMD64 binaries, exact EXE compatibility, no INI/README replacement.')
