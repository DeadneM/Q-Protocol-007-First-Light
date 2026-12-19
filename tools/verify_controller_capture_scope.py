"""Limit controller capture candidate to input/UI; retain accepted native behavior."""
from pathlib import Path
import subprocess

BASE = '955f0ae8f857ba419c5b9af3253876800a66f12f'
allowed = {'src/Updates.h', 'src/OverlayA19.cpp', 'tests/MenuSmoke.cpp'}
paths = subprocess.check_output(['git', 'ls-tree', '-r', '--name-only', BASE,
                                 'src', 'config', 'updater', 'tests'], text=True).splitlines()
def old(path):
    return subprocess.check_output(['git', 'show', f'{BASE}:{path}']).decode('utf-8').replace('\r\n', '\n')
def current(path):
    return Path(path).read_text(encoding='utf-8')
for path in paths:
    if path not in allowed:
        assert current(path) == old(path), path
assert current('src/Updates.h') == old('src/Updates.h').replace('Build = 55', 'Build = 56').replace('"v0.9.11-beta.1"', '"v0.9.11-beta.2"')
# Keep the accepted action-dispatch edge state machine byte-equivalent.
assert current('src/runtime/ControllerBindings.h').split('struct ControllerEdges', 1)[1] == old('src/runtime/ControllerBindings.h').split('struct ControllerEdges', 1)[1]
# Overlay changes belong exclusively to the experimental controls panel.
def outside_panel(text):
    start = text.index('const char* ControllerButtonLabel(') if 'const char* ControllerButtonLabel(' in text else text.index('void DrawExperimentalTab()')
    end = text.index('void DrawUpdatesTab()', start)
    return text[:start] + text[end:]
assert outside_panel(current('src/OverlayA19.cpp')) == outside_panel(old('src/OverlayA19.cpp'))
def lab_body(text):
    start = text.index('void DrawExperimentalTab()')
    end = text.index('worldlab::Queue(true,GetTickCount64());', start) + len('worldlab::Queue(true,GetTickCount64());')
    return text[start:end]
assert lab_body(current('src/OverlayA19.cpp')) == lab_body(old('src/OverlayA19.cpp'))
print('Unified controls scope PASS: input capture/polling, native/gameplay/AUTO/keyboard/menu renderer/updater/default INI preserved; only controls presentation, metadata and menu tests changed.')
