# v0.9.10-beta.1 — game 1.4.1 / Steam27382578 compatibility TEST

Port of the maintainer-accepted v0.9.9 behavior to exact EXE SHA11825f3ef0821c8d527968caf129c7527c3e6f18c13aabd487df387678860e9e. The old EXE and new EXE are retained privately for comparison. No blanket offset shift or disabled compatibility gate.

## Change and preservation

Refresh reviewed native code/data/type locations, PE timestamp/image bound and exact preimages. Instruction comparison retains argument registers, field offsets, stack replay and native event conventions in the checked paths. Six exact RTTI types/complete-object offsets agree; the source-interface normalization remainsA8 and the 24-byte binding format stays protected. Exact new-EXE checks cover48 byte ranges, eight pointer links and LTK force instructions. Whole gameplay function correspondence is checked, not just its epilogue.

All accepted player/session, shared manual/AUTO grant/pickup, x64 hook replay, per-frame menu/backend, input/controller, experimental discovery, updater and default/personal INI behavior are preserved. No new gameplay experiments. Current experimental resource IDs and G1/G2/D1/D2 keep their existing status. Stable v0.9.9 remains available for its supported older EXE.

## Criterion and test

This candidate must start on1.4.1, detect the same playable player and physically deliver the configured AUTO/manual weapons, including silenced Q-Pistol; maintain F4/F1 and sustained usable menu. First test arrival without F3, then F3/F4 and menu reopen. Story and Tac Sim/lifecycle need their own runtime evidence. Offline/CI/package checks alone are not gameplay acceptance.

ZIP root contains only dxgi.dll and QProtocol.asi. Preserve QProtocol.ini. Old builds reject this new EXE before menu/updater startup, so a direct compatible binary-pair install may be needed. No game launch by the agent. Full test/publication/installation results are recorded separately.

Full CI49827185460, publication49828110918 and public updater/package checks passed. Installed with personal INI unchanged and independent file hashes verified. No game launch by agent; actual1.4.1 gameplay/menu validation pending. Stable main/releasev0.9.9 retained.
