# v0.9.9-beta.6 — menu GPU fence correction TEST

The menu rendered initially, then permanently disabled itself when Render.FrameFence waited 1500 ms with completion 8 while expecting 9. Later toggle requests arrived but the renderer-disabled latch prevented reopening. The beta.5 log separately confirms 40 linked graphs and three actual AUTO weapon receipts, including silenced Q-Pistol; preserve that weapon implementation.

## Change

Poll the overlay fence before each menu frame. If GPU work is pending, skip that overlay frame and return to the game's original Present instead of blocking it or permanently disabling the menu. Resume only once all preceding overlay submissions have completed. This protects both command allocator and ImGui upload buffers when backbuffers/visibility skip frames. Device-loss, queue-signal/reset failure and resize/shutdown resource-retention checks remain active. Queue selection, native backend and keyboard/controller input are unchanged.

## Base and preservation

Runtime reference: beta.5/build49 on Steam27297822 (EXE SHA 1adc050b41b46e4c8ec7d31d1e48876b03d171853d1b52a77d14bede61a23f25). Stable v0.9.8 remains separate. Beta.6/build50 changes only the menu gate; source discovery, native weapon grant/pickup, AUTO/session logic, F1/F2/F3/F4, bindings, profiles and default INI are preserved. Package contains dxgi.dll and QProtocol.asi at root. Personal INI is not replaced.

## Checks and limits

Eleven CPU checks plus a real D3D12 software DIRECT-queue smoke test reproduce an unfinished dependency: the menu gate returns pending without waiting/resetting resources, then recovers after queue completion. Full CI also exercises actual x64 gameplay/AUTO hooks, player/inventory/source read contracts, updater transactions, DXGI exports/dependencies and real ImGui layouts/default-INI reuse. These checks do not prove menu recovery on the user's GPU; this release remains CONSTRUIT / CONTROLE / EXPERIMENTAL until accepted in game.

Test: open the menu, leave it visible, close/reopen it several times, then repeat after a pause or loading transition. Verify that normal gameplay, AUTO and F3/F4 remain intact. Preserve QProtocol.log if reopening fails; look for GPU busy/defer and caught-up/resumed, genuine device loss or another renderer error.

## Requested weapons

BurstPistol already maps to the exact three-round burst firearm template. AssaultRiflePirate is the existing AK47 candidate; keep its established RID without guessing a second entry. The golden SMG still lacks proven identity as a distinct weapon versus appearance, and the maintainer cannot equip it for a targeted comparison. It remains a cumulative TODO; no guessed ID is shipped. Five additional generic firearm resource identities were audited and retained in evidence/dec2026/additional-firearms.json, but their unvalidated catalog prototype was excluded from this release. They do not replace the golden-SMG request.

Full CI 49095628457 and publication 49095902619 passed. Public package/updater checks and independent installed hashes passed; personal INI byte-identical. Installed for testing, not yet accepted in game.
