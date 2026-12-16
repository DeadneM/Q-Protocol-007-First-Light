"""Limit controller capture candidate to input/UI; retain accepted native behavior."""
from pathlib import Path
import subprocess

BASE = '13786071470b1b762757e077fe9cd052e5a6c43a'
allowed = {'src/Updates.h', 'src/ExperimentalControls.h',
           'src/runtime/ControllerBindings.h', 'src/OverlayA19.cpp',
           'tests/ControllerBindingsTests.cpp', 'tests/MenuSmoke.cpp'}
paths = subprocess.check_output(['git', 'ls-tree', '-r', '--name-only', BASE,
                                 'src', 'config', 'updater', 'tests'], text=True).splitlines()
def old(path):
    return subprocess.check_output(['git', 'show', f'{BASE}:{path}']).decode('utf-8').replace('\r\n', '\n')
def current(path):
    return Path(path).read_text(encoding='utf-8')
for path in paths:
    if path not in allowed:
        assert current(path) == old(path), path
assert current('src/Updates.h') == old('src/Updates.h').replace('Build = 54', 'Build = 55').replace('"v0.9.10"', '"v0.9.11-beta.1"')
# Keep the accepted action-dispatch edge state machine byte-equivalent.
assert current('src/runtime/ControllerBindings.h').split('struct ControllerEdges', 1)[1] == old('src/runtime/ControllerBindings.h').split('struct ControllerEdges', 1)[1]
# Overlay changes belong exclusively to the experimental controls panel.
def outside_panel(text):
    start = text.index('void DrawExperimentalTab()')
    end = text.index('void DrawHotkeysTab()', start)
    return text[:start] + text[end:]
assert outside_panel(current('src/OverlayA19.cpp')) == outside_panel(old('src/OverlayA19.cpp'))
print('Controller capture scope PASS: native/gameplay/AUTO/keyboard/menu renderer/updater/default INI preserved; only experimental input controls and tests changed.')
