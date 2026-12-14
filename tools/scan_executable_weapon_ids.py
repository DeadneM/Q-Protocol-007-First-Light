"""Read-only literal comparison; candidate identity comes from verified resource paths, not guessed constants."""
import argparse,configparser,hashlib,json,struct
from pathlib import Path
p=argparse.ArgumentParser(description=__doc__)
for name in ['exe','old-exe','reference','catalog','output']:p.add_argument('--'+name,type=Path,required=True)
a=p.parse_args();raw=a.reference.read_bytes()
assert hashlib.sha1(b'blob '+str(len(raw)).encode()+b'\0'+raw).hexdigest()=='199afcc928575519e7c7cbd7f8a3fe72b67b92a6'
rows=json.loads(raw);ini=configparser.ConfigParser();ini.optionxform=str;ini.read(a.catalog,encoding='utf-8-sig');known=set(ini['WeaponCatalog'].values())
candidates=[x for x in rows if 'firearm_instance_' in x.get('path','') and x.get('path','').endswith('].entitytemplate') and x['hash'] not in known]
new=a.exe.read_bytes();old=a.old_exe.read_bytes()
assert hashlib.sha256(new).hexdigest()=='1adc050b41b46e4c8ec7d31d1e48876b03d171853d1b52a77d14bede61a23f25'
def hits(data,text):
    v=int(text,16);rot=(v>>32)|((v&0xffffffff)<<32)
    forms={'display_le':struct.pack('<Q',v),'native_rotated_le':struct.pack('<Q',rot),'display_be':struct.pack('>Q',v),'ascii':text.encode(),'utf16':text.encode('utf-16le')}
    return {name:data.count(value) for name,value in forms.items()}
out=[]
for row in candidates:
    path=row['path'];text=row['hash'];assert '01'+hashlib.md5(path.lower().encode()).hexdigest().upper()[2:16]==text
    out.append({'rid':text,'path':path,'newExeLiteralHits':hits(new,text),'oldExeLiteralHits':hits(old,text)})
report={'newExeSha256':hashlib.sha256(new).hexdigest(),'oldExeSha256':hashlib.sha256(old).hexdigest(),'referenceBlob':'199afcc928575519e7c7cbd7f8a3fe72b67b92a6','candidateCount':len(out),'knownCatalogControlIdsWithNewExeHits':sum(any(hits(new,rid).values()) for rid in known),'entries':out,'limits':'No process writes/calls. Resource IDs absent from catalog are not necessarily new to this game patch. Literal hits do not prove an active source or delivery; resource indexes are audited separately.'}
a.output.parent.mkdir(exist_ok=True,parents=True);a.output.write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
print(json.dumps({'candidateCount':len(out),'newExeCandidateLiteralHits':sum(sum(x['newExeLiteralHits'].values()) for x in out),'knownCatalogControlIdsWithNewExeHits':report['knownCatalogControlIdsWithNewExeHits'],'output':str(a.output)}))
