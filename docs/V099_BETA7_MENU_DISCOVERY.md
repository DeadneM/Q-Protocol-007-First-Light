# v0.9.9-beta.7 — per-frame menu and experimental ID discovery TEST

## Menu

Beta.6 stopped permanent timeout disable but its global submission fence skipped alternate menu images and logged a busy/resume pair almost every frame. Beta.7 retains the existing validated ImGui interface and binds each backbuffer's command allocator and backend upload buffers to the same frame slot. A pending slot cannot be reset; another free slot may render. No global last-submission wait is imposed. Device-loss, resize/shutdown and queue-identity checks remain active. Diagnostic logging is bounded to one pending summary per five seconds.

## Experimental weapon IDs

Open Weapons / Runtime Discovery. Eighteen additional firearm resource IDs are listed as Experimental, including generic models and mission/attachment variants. They were checked against resource paths and installed indexes; they are not user-validated delivery or necessarily new to this patch. Current-level availability is shown. Refresh current-level discovery performs one read-only index refresh. Select a current/available entry and use the existing Spawn Weapon action; entries without an active source are rejected before native queuing. Unknown live discoveries remain visible. These entries do not change AUTO, loadout profiles, shortcuts, validation statuses or the personal INI. The golden-SMG mapping still needs an observed result; no name is guessed.

The exact new EXE was scanned in comparison with the saved older EXE. These IDs, including known-catalog controls, were not found as literals; additional candidate identity comes from the resource indexes. Reports and reproducible scanner are retained in the repository.

## Base, checks and test

Preserve beta.5's successful weapon delivery and beta.6's confirmed gameplay; stable v0.9.8 remains separate. Beta.7/build51 is EXPERIMENTAL until accepted in game. Full pipeline includes native guards, actual x64 gameplay/AUTO replay, source/inventory/player fixtures, per-slot CPU/native-D3D12 software tests, actual ImGui backend slot selection, real layouts/discovery request routing, updater transactions and two-binary package checks. These are not physical-GPU or in-game receipt proof.

Test sustained visible menu, scrolling/clicks and repeated close/reopen, then repeat after pause/loading. AUTO/F3/F4 must remain intact. For each experimental test, report its RID, current-level availability and what actually appears. Package contains dxgi.dll and QProtocol.asi at root; personal INI is preserved, docs stay on GitHub.

Full CI 49113398676, publication 49113734791, public updater/package checks and independent installation hashes passed. Installed with personal INI preserved; game not launched by the agent. Physical-GPU smoothness and experimental weapon receipts remain unvalidated.
