"""Stable promotion is metadata-only over the maintainer-accepted beta.1."""
from pathlib import Path
import subprocess
BASE='bbff27580cc18495a2c7f7a33bb59f1510cceb52'
files=subprocess.check_output(['git','ls-tree','-r','--name-only',BASE,'--','src','config','updater','tests'],encoding='utf-8').splitlines()
for file in files:
    previous=subprocess.check_output(['git','show',f'{BASE}:{file}'])
    current=Path(file).read_bytes().replace(b'\r\n',b'\n')
    expected=previous.replace(b'\r\n',b'\n')
    if file=='src/Updates.h':expected=expected.replace(b'Build = 53',b'Build = 54').replace(b'v0.9.10-beta.1',b'v0.9.10')
    assert current==expected,file+' changed beyond accepted beta.1/version identity'
current_files=subprocess.check_output(['git','ls-files','--','src','config','updater','tests'],encoding='utf-8').splitlines()
assert set(current_files)==set(files),'Unexpected production/test file set'
print('v0.9.10 stable delta PASS: all production, configuration, updater and test bytes match accepted beta.1; only version/build metadata changed.')
