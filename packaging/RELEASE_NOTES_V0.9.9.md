# Q Protocol v0.9.9

Stable promotion of maintainer-accepted v0.9.9-beta.7 for 007 First Light 1.4.0.0 / Steam build27297822. Exact executable compatibility is required; checks remain active.

- Restores native player/weapon delivery compatibility after the game updates, including shared manual/AUTO delivery and silenced Q-Pistol.
- Keeps the existing menu with per-backbuffer allocator/upload buffer ownership, avoiding global frame serialization and per-frame logging.
- Retains Runtime Discovery and its 18 resource-backed experimental candidates, with current-level availability and explicit refresh. Experimental IDs and ground/drop lab methods remain experimental; presence is not delivery proof and the golden-SMG mapping is still pending.
- Preserves shortcuts, controller options, personal profiles/INI and updater settings. Beta updates remain OFF by default; existing choices are authoritative.

The ZIP contains only dxgi.dll and QProtocol.asi at root. Keep the existing QProtocol.ini. Default configuration, history, technical evidence and TODO remain in GitHub. Restarting/installation is not performed by publication.

Version/build metadata alone changes from the accepted beta.7 source; the full stable pipeline verifies byte equivalence for all other production/config/updater/test files, native contracts/x64 hooks, per-frame menu/backend behavior, DXGI ABI/dependencies and package/updater checks. User gameplay/menu acceptance belongs to beta.7; stable is an equivalent metadata rebuild, not an additional live game test.
