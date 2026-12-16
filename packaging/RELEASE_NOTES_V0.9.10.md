# Q Protocol v0.9.10

Stable promotion of maintainer-accepted v0.9.10-beta.1 for game1.4.1.0 / Steam27382578. Requires exact EXE SHA11825f3ef0821c8d527968caf129c7527c3e6f18c13aabd487df387678860e9e; compatibility guards remain active.

Refreshes the native code/data/type locations for this game update while retaining accepted manual/AUTO weapon delivery, silenced Q-Pistol, F1/F2/F3/F4, per-backbuffer menu rendering, shortcuts and controller options. Version/build metadata alone changes from the tested beta. All other production/config/updater/test files are checked against that exact accepted source.

The full release pipeline checks native guards/read contracts, actual x64 gameplay/AUTO replay, source bindings, per-frame menu/backend behavior, software D3D12 queue, updater transactions and two-binary package integrity. Maintainer acceptance belongs to the beta; stable is an equivalent metadata rebuild, not an additional live game test.

ZIP root: dxgi.dll and QProtocol.asi only. Keep the existing QProtocol.ini. Beta updates remain OFF by default and existing choices are authoritative. Documentation/default config/history/TODO stay in GitHub. Publication does not install or launch the game.

Runtime Discovery IDs and G1/G2/D1/D2 keep their experimental status. Gold-SMG identification and remaining work stay in the cumulative TODO. v0.9.9 is retained for its supported older EXE; the updater checks exact executable compatibility before offering either release.
