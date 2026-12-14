"""Stable promotion is metadata-only over the maintainer-accepted beta.7."""
from pathlib import Path
import subprocess
BASE='56aca25579c43c9168253334620f12355463a329'
files=subprocess.check_output(['git','ls-tree','-r','--name-only',BASE,'--','src','config','updater','tests'],encoding='utf-8').splitlines()
for file in files:
    previous=subprocess.check_output(['git','show',f'{BASE}:{file}'])
    current=Path(file).read_bytes().replace(b'\r\n',b'\n')
    expected=previous.replace(b'\r\n',b'\n')
    if file=='src/Updates.h':expected=expected.replace(b'Build = 51',b'Build = 52').replace(b'v0.9.9-beta.7',b'v0.9.9')
    assert current==expected,file+' changed beyond accepted beta.7/version identity'
current_files=subprocess.check_output(['git','ls-files','--','src','config','updater','tests'],encoding='utf-8').splitlines()
assert set(current_files)==set(files),'Unexpected production/test file set'
print('v0.9.9 stable delta PASS: all production, configuration, updater and test bytes match accepted beta.7; only version/build metadata changed.')
