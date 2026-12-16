# v0.9.11-beta.1 — direct controller binding capture TEST

Base: user-accepted v0.9.10/build54, game1.4.1.0 / Steam27382578. Goal: assign controller actions directly, like keyboard shortcuts. This candidate is experimental, not physically controller-validated.

## Use

Open Experimental and click **Assign** beside the desired controller action. Release all buttons first. Press and release one button for a simple binding, or hold one and press another for a combination. The successful assignment automatically enables controller bindings and saves settings. **Clear** unassigns that action; **Cancel assignment** keeps the previous value. Capture expires after15 seconds and does not trigger mod actions while listening. Advanced manual choices remain available.

New configurations detect a connected XInput slot automatically. Existing explicit slot settings are kept; **Detect controller automatically** enables automatic selection. Device changes reset input edges, and capture requires neutral input again after disconnect. Existing duplicate-binding rejection remains visible. Assign distinct buttons/combinations to avoid conflicts.

This changes input assignment, not device protocol support. The reader still requires XInput visibility inside the game; native DirectInput/HID support is not claimed. A powered8BitDo working in game was not visible to an external XInput probe; the in-game connection indicator is still needed. Steam Input can differ between processes.

## Preserved

Native hooks and executable checks, player readiness, AUTO/manual delivery, silenced Q-Pistol, keyboard shortcuts, renderer, updater/defaults, existing profiles and bindings remain at the accepted base except explicit user reassignment. Ground/drop and resource candidates keep their experimental status.

ZIP contains only dxgi.dll and QProtocol.asi at root. Keep the existing QProtocol.ini. No game installation or launch is performed by publication. Stable v0.9.10 remains available for rollback and remains Latest.

## Test

Assign ammo, close the menu and verify one action per press. Repeat with a combination, test menu toggle, restart persistence and disconnect/reconnect while holding a button (no automatic action). Check AUTO, F1-F12 and menu rendering separately. CPU/CI checks do not replace this physical controller test.
