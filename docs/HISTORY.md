## 2026-12-16 — v0.9.10 stable published from main

Maintainer accepts1.4.1 beta.1 and explicitly authorizes main/release. Stable v0.9.10/build54 changes version/build metadata only over accepted sourcebbff27580cc18495a2c7f7a33bb59f1510cceb52; all other production/config/updater/test bytes verified unchanged. PR11 merged as e8931651e4327275b79abd1459382a9c8a09c787 after branch CI49840767109 and PR CI49840833473 passed. Full main build/publication49841536071 passed. Tagv0.9.10 points exactly to that main build; release is Latest and non-prerelease.

Public ZIP651697 bytes, SHA32b9026c84079e62e4ad14128fb59bce760677d0eb3bc5959668902f91111cf2, contains only dxgi.dll and QProtocol.asi at root. Downloaded ZIP/manifest independently checked: CRC, AMD64, exact names/sizes/hashes and stable version string. Real updater detects build54 with beta OFF, both channels agree, download/extraction passes, current build not reoffered and older EXEs excluded. Target game1.4.1.0 / Steam27382578 / EXE11825f3ef0821c8d527968caf129c7527c3e6f18c13aabd487df387678860e9e. Prior tags/releases retained.

Publication does not install or launch the game. Existing INI/defaults/bindings are preserved; stable is a metadata-equivalent rebuild of the user-accepted beta rather than a new agent gameplay trial. Experimental IDs, gold-SMG identity and G1/G2/D1/D2 keep their prior status. Remaining cumulative TODO stays deferred.

Release: https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/tag/v0.9.10
ZIP: https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/download/v0.9.10/Q-Protocol_v0.9.10.zip
Evidence: evidence/dec2026/v0.9.10-release-verification.json.

## 2026-12-16 — v0.9.10 stable promotion authorized

Maintainer reports the1.4.1 beta appears OK, then explicitly requests main promotion and release build. Accepted baseline is v0.9.10-beta.1/build53 sourcebbff27580cc18495a2c7f7a33bb59f1510cceb52. Stable v0.9.10/build54 changes version/build metadata only; every production/config/updater/test file is compared to the accepted candidate by tools/verify_v0910_release_scope.py. No native remap, gameplay, menu/input, personal/default INI or compatibility behavior changes.

Main release pipeline is updated to the same full1.4.1 checks and exact-EXE manifest11825f3ef0821c8d527968caf129c7527c3e6f18c13aabd487df387678860e9e / Steam27382578. Branch/PR builds cannot publish; only the successful main build creates immutable stable v0.9.10/Latest. ZIP remains dxgi.dll and QProtocol.asi at root. Existing tags and old-EXE releases remain available. No game installation or launch is included in this publication.

Status: acceptance/authorization recorded; stable CI, main merge and public/updater verification pending. Resource-only IDs and lab methods retain experimental status. All remaining TODO is deferred.

## 2026-12-16 — v0.9.10-beta.1 published and installed for game1.4.1

CONSTRUIT / CONTROLE / EXPERIMENTAL, new-game runtime acceptance pending. Frozen sourcebbff27580cc18495a2c7f7a33bb59f1510cceb52, full CI49827185460 and publication49828110918 succeeded. All existing x64/native read/AUTO/menu/controller/updater/package checks passed. Exact new EXE48 guard ranges/eight pointer links pass; six RTTI offsets/types retain identity and all guard instruction semantics match except relocations. Existing18 experimental TEMP resources still present with matching path hashes and no deletion recorded.

Public prerelease tag and ZIP/manifest verified; real updater discovers/extracts it only for new1.4.1 EXE11825f3ef0821c8d527968caf129c7527c3e6f18c13aabd487df387678860e9e. Current build not reoffered; older accepted1.4, first1.4 and November EXEs excluded. Stable channel excludes beta; Latest remains v0.9.9. Two-file root ZIP651709 bytes, SHA48f08dae94dcdbe10ded3a541f1d5d11dd5b5615b338276388a7bc6a792a0e57.

Installed build53 with game closed; independently verified binaries, personal INI and new EXE. Personal INI byte-identical. Existing accepted beta.7 ZIP supplies rollback for the replaced pair; no extra mod/config backups created. Only the new EXE was preserved for this game-update operation, and the previous EXE was already retained. No game launch/memory write/native trigger by agent. Old binaries retain their incompatibility gate for this new game; no executable downgrade was attempted.

Test first playable arrival without F3/F4 and observe AUTO, then F3/F4/silenced Q-Pistol and F1. Check sustained menu plus close/reopen and story/Tac Sim as separate actual results. Keep accepted behavior unchanged while verifying only the remap. Experimental IDs/lab remain experimental; no new feature work and no main promotion before acceptance.

Download: https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/download/v0.9.10-beta.1/Q-Protocol_v0.9.10-beta.1.zip
Evidence: evidence/dec2026/v0.9.10-beta.1-verification.json.

## 2026-12-16 — game1.4.1 / Steam27382578 remap candidate

Update completed, StateFlags4. Saved/verified only the new EXE for this operation: 1.4.1.0, size66101640, SHA11825f3ef0821c8d527968caf129c7527c3e6f18c13aabd487df387678860e9e, timestamp0x6B1FCF6F, image0x06E8A000. Previous accepted 1.4 EXE1adc050b41b46e4c8ec7d31d1e48876b03d171853d1b52a77d14bede61a23f25 remains privately retained. No game launch, memory writes or game-file changes.

Base: stable v0.9.9/build52 (main3301550, accepted beta.7 behavior). Isolate adaptation in experiment/v0.9.10-game141-remap, candidate v0.9.10-beta.1/build53; stable main/release remain unchanged. Preserve per-frame menu and all accepted player/manual/AUTO/delivery/session/ASM/input/INI behavior. No feature additions or guessed weapon IDs.

Offline matching compares complete/native instruction windows with only RIP and relative call/branch relocations masked. All 48 protected ranges retain instruction/argument/field semantics. Six RTTI type identities and complete-object offsets match, including cached item interface offsetA8. Reflected ZKntPlayerLoadoutEntity name/flags and references to its registry disambiguate relocated data; no global blanket delta. Full gameplay function3793 bytes/884 instructions matches. All referenced native locations are covered without conflicts; 73 native/PE constants reviewed. Exact new-PE verification passes48 byte guards, eight pointer links and LTK force sites. See evidence/dec2026/native-map-1.4.1.27382578.json.

Status IMPLEMENTED / OFFLINE-CHECKED / EXPERIMENTAL, full CI pending, not accepted in game. Goal: restore compatible startup and the same AUTO/manual/F1/menu behavior on the new EXE. Test after build: first arrival AUTO before F3, three actual weapon receipts including silenced Q-Pistol; F3/F4/F1, sustained menu plus close/reopen, then story/Tac Sim and lifecycle checks as separate runtime evidence. Keep experimental resource/lab status unchanged. Package remains two root binaries; personal INI must be preserved. Initial compatible install may require direct pair replacement because old core rejects the new EXE before menu/updater initialization.

## 2026-12-14 — v0.9.9 stable published from main

VALIDATED baseline: maintainer accepts beta.7 and explicitly authorizes main/release. Stable v0.9.9/build52 is a metadata-only rebuild; no production/config/updater/test changes beyond Version/Build, verified against accepted source56aca25579c43c9168253334620f12355463a329. PR10 merged as b0fe62eaf9e7c69d02df53554249d47abdb7fb1a after release-branch CI49285040636 and PR CI49285122480 succeeded. Full main build/publication49285467913 succeeded; tagv0.9.9 points exactly to that main build and is Latest, non-prerelease.

Public ZIP651700 bytes, SHA-256 631063ff4c2848431746e41d301d65f801672d4eb093669c20c84486beca5ef6, contains only dxgi.dll and QProtocol.asi at root. Downloaded public ZIP/manifest independently verified: CRC, AMD64, exact names/sizes/hashes and stable version string. Actual updater with beta OFF discovers stable build52, both channels agree, public download/extraction passes, current build is not reoffered and older EXEs are excluded. Target stays Steam27297822 / EXE1adc050b41b46e4c8ec7d31d1e48876b03d171853d1b52a77d14bede61a23f25. Existing stable/beta tags retained.

No local installation/game launch performed by this publication. Personal INI/defaults/bindings are unchanged; beta default OFF remains. Resource-only weapon candidates and G1/G2/D1/D2 retain experimental status. Gold-SMG identification and all cumulative follow-up remain deferred per maintainer request; no additional work or blanket experimental-item acceptance inferred.

Release: https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/tag/v0.9.9
ZIP: https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/download/v0.9.9/Q-Protocol_v0.9.9.zip
Evidence: evidence/dec2026/v0.9.9-release-verification.json.

## 2026-12-14 — v0.9.9 stable promotion authorized

Maintainer reports beta.7 all good and explicitly requests main promotion plus release build; remaining work deferred. Accept the tested gameplay/menu baseline, while resource-only IDs, gold-SMG identity and G1/G2/D1/D2 lab details keep their experimental/TODO status. No blanket validation of each experimental weapon is inferred.

Release v0.9.9/build52 changes only version identity over accepted beta.7 source56aca25579c43c9168253334620f12355463a329. tools/verify_v099_release_scope.py compares every production/config/updater/test file to that accepted source and permits only the two metadata substitutions. No native remap, gameplay, UI, input, default INI or compatibility changes. Personal installation is not touched for publication.

Replace main's obsolete v0.9.8 workflow with the complete accepted beta.7 pipeline, then build stable ZIP/manifest. PR/release-branch runs cannot publish; only a fully successful main run can create immutable v0.9.9 and set Latest. ZIP root contains dxgi.dll and QProtocol.asi only. Exact Steam27297822/EXE1adc050b41b46e4c8ec7d31d1e48876b03d171853d1b52a77d14bede61a23f25 compatibility retained. Stable updater build52 supersedes beta.7/build51 with beta option OFF by default unchanged.

Status: user acceptance/authorization recorded; stable compilation, main merge and public release verification pending. Existing stable/beta tags and cumulative TODO are retained.

## 2026-12-13 — beta.7 built, checked, published and installed

CONSTRUIT / CONTROLE / EXPERIMENTAL, physical-GPU menu smoothness and experimental item results pending. Frozen source 56aca25579c43c9168253334620f12355463a329, full CI 49113398676 and publication 49113734791 succeeded. Per-slot CPU checks23, actual backend selection checks17, real software D3D12 queue and existing full gameplay/source/player/AUTO/ASM/controller/updater/menu/export/dependency checks passed. Private exact-EXE guards checked. Public tag/ZIP/manifest and real updater discovery/download/extraction verified; old EXEs and stable channel excluded, current build not reoffered. Stable Latest remains v0.9.8.

Two-file root ZIP651712 bytes, SHA-256 70c028d27e75f2e8ec8680d30075cd566219dcc29ac0ad5bb54fe45a4b058bb4. Installed beta.7/build51 with game closed; independent binary, personal INI and EXE hashes passed. INI byte-identical; rollback uses existing beta.6 ZIP, no new mod/config backup. No game launch by agent. Frame-generation setting unknown; no game settings changed.

Menu retains the validated ImGui interface while removing global frame serialization and per-frame log flooding, with allocator/upload slot ownership paired. Weapons / Runtime Discovery now shows 18 resource-backed Experimental IDs outside the established weapon/loadout catalog. Explicit Refresh current-level discovery uses the existing read-only index; tests without active source reject before native queuing, unknown live sources keep the existing manual test route. Resource identity is not delivery, not proof of introduction by the latest patch and not a proven golden-SMG label. Existing AUTO/F3/F4/native primitives/profiles/INI remain preserved.

Test sustained visible menu, scrolling/clicks, repeated close/reopen and a pause/load transition. Then refresh discovery and report selected RID, source availability and actual item received for experiments. Only accept smoothness/weapon identity after this real trial; do not promote stable yet.

Download: https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/download/v0.9.9-beta.7/Q-Protocol_v0.9.9-beta.7.zip

## 2026-12-13 — beta.7 per-frame menu and experimental discovery

User confirms beta.6 gameplay appears functional but menu lags/flickers and asks to reuse a simple working interface. The live journal repeatedly alternates GPU-busy/deferred and caught-up/resumed at consecutive fence values: the global last-submission gate serializes overlay frames and emits synchronous log writes nearly every image. Preserve the accepted ImGui layout, floating window/input and A26 queue binding; correct frame ownership rather than replacing gameplay or adding another UI framework.

Beta.7/build51 gates only the current backbuffer allocator fence and explicitly selects that same backbuffer's upload-buffer slot in the existing First Debug ImGui backend. This protects both resources across skipped frames/close/reopen while allowing another free slot to render. Device loss and unsafe same-slot reuse remain rejected. Pending-frame diagnostics are limited to one summary per five seconds; no per-frame busy/resume pair. CPU pipeline sequence, native D3D12 software-queue and actual backend selection tests complement the existing menu/layout/input checks. Physical GPU/menu continuity still needs the maintainer's trial.

Requested weapon experiments reuse Weapons / Runtime Discovery. Eighteen firearm TEMP identities outside the current weapon catalog were verified against their path hashes and installed RPKG indexes, with no deletion recorded. They are added as Experimental in that panel only, not AUTO/loadout defaults or personal INI. Their live-source availability is explicit; absent sources reject immediately without queuing native work. Unknown live IDs remain visible/testable through the existing route. An explicit read-only refresh rebuilds the existing graph index once on request. No native resource loader, guessed ID or automatic experiment was introduced.

The requested new-EXE scan was actually run against the exact supported executable and preserved November executable, including display/native-rotated byte forms and text forms. All 18 candidate IDs and 31 known-catalog controls have zero literal hits in the new EXE. Candidate identity is established from resources, not invented from unrelated EXE constants; absence from the existing catalog is not proof of introduction by this patch. Gold-SMG visual correspondence is unproven, but the maintainer explicitly authorizes testing unknown experimental IDs and does not need to equip it first. See evidence/dec2026/beta7-executable-rid-scan.json and beta7-experimental-candidates.json.

Status: IMPLEMENTED / EXPERIMENTAL, full CI pending; no installation or gameplay acceptance. Weapon/source/player/AUTO/ASM/compatibility/defaults remain protected by tools/verify_dec2026_beta7_scope.py. Next: finish CI/package checks, publish/install candidate with INI preserved, then test sustained menu/close/reopen and report RID plus actual result for experiments.

## 2026-12-13 — beta.6 menu correction published and installed

CONSTRUIT / CONTROLE / EXPERIMENTAL, in-game reopening acceptance pending. Frozen final source cc4e907a7f6d1b3f3d2172675ffae8d407b30b11, full CI 49095628457 and publication 49095902619 succeeded. Eleven fence CPU checks and native software D3D12 queue test pass, as do the existing full weapon/source/player/AUTO/ASM/controller/updater/menu-bootstrap/export/dependency checks. Public tag, ZIP, compatible manifest and actual updater download/extraction verified; old EXEs and stable channel exclude beta.6, current build not reoffered. Stable Latest remains v0.9.8.

Two-file root ZIP 649934 bytes, SHA-256 dfc91d6fae939e8c59db147814dfe953d07c8467e353601f061d1dadb4d4bb13. Installed beta.6/build50 with game closed; independently verified binaries, personal INI and EXE. INI byte-identical; rollback uses existing beta.5 ZIP, no additional mod/config backup. No game launch by agent. Delivery, source links, AUTO and catalogs preserved from beta.5. Resource-only additive catalog prototype was NOT shipped. Golden-SMG identity remains an explicit pending task because no distinct ID/appearance correspondence is proven; maintainer cannot equip it for a live comparison.

Test: open menu, leave it rendered, close/reopen repeatedly, then check after pause/loading; verify AUTO/F3/F4 remain intact. Inspect defer/resume trace and actual rendering before marking VALIDATED. BurstPistol already exists (Experimental list filter); AssaultRiflePirate is the existing AK47 candidate. No guessed duplicate added.

Download: https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/download/v0.9.9-beta.6/Q-Protocol_v0.9.9-beta.6.zip

## 2026-12-13 — beta.6 release scope narrowed after weapon clarification

Maintainer cannot equip the golden SMG for a targeted identity read. Its weapon-vs-appearance identity remains unproven from current offline paths/indexes. Keep it as an explicit pending task, do not invent its RID. Requested AK47 and burst-pistol candidates already exist as AssaultRiflePirate and BurstPistol; AK visual identity remains to cross-check, while BurstPistol exact resource path is firearm_instance_burstpistol_3round_a. Do not mark new hardware/gameplay tests accepted without feedback.

The five generic resource-only candidates do not replace this request. Their index/path evidence remains in evidence/dec2026/additional-firearms.json, but remove their automatic catalog merge from the release candidate: no new loaded source graphs or delivery are established for them. The unshipped additive UI tests/code are retired; preserve the accepted 31-firearm catalog, personal INI and gameplay implementation. Beta.6 build50 contains only the menu GPU-fence correction and its CPU/native-WARP tests. Its predecessor CI 49095375118 passed, including the additive prototype; final narrowed source is rebuilt before publication. No candidate beta.6 was installed/published yet.

A previous documentation write used Windows default encoding and truncated the current-state file; its entire preceding content has been recovered from Git and normalized to UTF-8. Historical content remains cumulative. This affects no shipped binaries.

## 2026-12-13 — catalog candidates and golden SMG target

The maintainer identifies the requested addition as a golden submachine gun, with AK47 and burst pistol likely already listed. Prioritize that identity; do not present generic resource candidates as its replacement. Five extra named firearm TEMP resources were audited locally (M4, MP5, WaltherPPK, GreenwaySniperRifle, ServicePistolSilenced); identity/presence is not a loaded graph or delivery. New entries remain Experimental and are merged without overwriting personal aliases/RIDs/roles/statuses or writing on load. Only explicit Save persists missing catalog records. Menu tests cover old-INI preservation, filters and overrides. First beta.6 CI hit a Windows max macro collision; fixed using macro-safe numeric_limits syntax. Failed CI was not published/installed.

## 2026-12-13 — beta.5 weapons accepted in this test; beta.6 menu fence correction

User reports only the menu remains broken and requests new weapons in the lists. Actual beta.5 log now has 40 linked graphs and three confirmed AUTO inventory receipts, including silenced Q-Pistol; preserve this delivery implementation. This is session/profile evidence, not acceptance of every mission, ammo quantity or experimental lab method. Initial graph scan took 2297 ms; later scan 47 ms.

Menu failure is demonstrated independently: verified presenting DIRECT queue, successful initialization and initial submitted frames; Render.FrameFence waits 1500 ms for fence9 while completed8, then permanently disables the renderer. Later toggle requests arrive but are refused because rendererDisabled=1. No device-loss sentinel is recorded. Beta.6/build50 polls instead of waiting inside Present: pending GPU work skips the menu frame and returns to original Present, preserving progress and allowing a later frame to recover. Device removal, signal/reset failures and resize/shutdown safety remain guarded. The poll requires completion of all previous overlay submissions, protecting both command allocator and the independent ImGui upload-buffer ring when visibility/backbuffer selection skips frames. Native backend, queue selection, gameplay/source/AUTO/input/updater/default INI remain unchanged.

Goal: open/close/reopen menu after sustained rendering without permanent timeout disable, while AUTO/manual behavior remains intact. CPU state sequence and real software D3D12 DIRECT-queue tests cover pending dependency, no resource reset while pending, later completion/reuse and device-loss classification. CI/WARP do not validate the user's physical GPU or in-game reopening.

Separate catalog task: current snapshot contains 40 RIDs, one uncatalogued. The current public TEMP table leaves its name empty; local resource references point to G2 glasses/outfit/gadget definitions, not a firearm identity. Do not invent a weapon label or inject it into weapon roles. Asked maintainer for new in-game weapon names; additions remain pending that identity evidence. Existing 31 firearms/10 runtime entries, personal bindings/profiles and defaults preserved.

Status: beta.5 is the runtime reference for this correction; stable v0.9.8 remains separate. beta.6 IMPLEMENTED / EXPERIMENTAL, full CI pending. No new installation or game launch yet. See evidence/dec2026/beta5-menu-runtime.json.

## 2026-12-12 — beta.5 built, checked, published and installed

CONSTRUIT / CONTROLE / EXPERIMENTAL, not validated in game. Full CI 49001052944 and publication 49001345648 succeeded, frozen source a9d09856740412fcf9e0344e3180e3c4d1e2306d. The revised 19 source-interface CPU checks and remaining complete pipeline passed. Exact supported-EXE guards and RTTI checked privately. Public tag/ZIP/manifest and actual beta updater discovery/download/extraction verified; current build not reoffered, stable channel and preceding EXEs exclude this candidate. Stable Latest remains v0.9.8.

Two-file root ZIP: 649851 bytes, SHA-256 95970f2844948b64cf1a70941fa74179465873aab07d174147a151b59960a9e3. Installed build49 while game closed; independent binary, personal INI and EXE hashes passed. INI byte-identical; rollback uses existing beta.4 ZIP, no new mod/config backup. No game launch by agent. Menu-reopen failure remains unproven: toggle-request and scan-duration logging added, renderer/input behavior retained.

Next controlled test: enter a playable mission without F3/F4 and observe AUTO, then F3 once if absent; check actual three weapons including silenced Q-Pistol. Open, close, reopen the menu with its configured key. Preserve the journal and compare linked graphs, native receipts, scan timing and toggle traces; validate story and Tac Sim separately. See evidence/dec2026/v0.9.9-beta.5-verification.json.

Download: https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/download/v0.9.9-beta.5/Q-Protocol_v0.9.9-beta.5.zip

## 2026-12-12 — beta.4 weapon failure confirmed; beta.5 interface correction

User rejects beta.4: very slow, menu no longer reappeared, weapons absent. Actual beta.4/build48 log accepts the EXE, reports PLAYER PLAYABLE, starts AUTO, but still finds zero linked graphs. A bounded read-only live snapshot found 42 source bindings, all with valid generations; 41 cache pointers identify the secondary ZDynamicGameplaySpawnerItemEntryEntity interface (vtable 0x02F9A350), not its primary vtable 0x02F9A180. The remaining entry is humanoid and must remain excluded. Exact-EXE RTTI confirms the same weapon type/hierarchy with complete-object offset 0xA8 for the cached interface, zero for the primary object. Beta.4 incorrectly compared these two distinct vtables; its test fixture reproduced the mistaken identity.

Beta.5/build49 normalizes only the supported weapon interface to its complete object, requiring both exact vtables plus generation and coherent rereads. No raw-reference fallback, changed RID, forced readiness, native call redesign or bypass. Tests now model separate primary/interface pointers and reject humanoid, wrong/absent cache, primary-as-interface, stale generation and mutation. Native grant/AUTO/player/render/input/updater/INI behavior preserved. Added scan-duration and overlay-toggle-request logging only: menu failure remains unresolved, not claimed fixed. No game restart by the agent. See evidence/dec2026/beta5-source-interface.json and tools/verify_dec2026_source_interface.py.

Goal: restore graph linking and actual AUTO/F3/F4 receipt on Steam27297822; criterion is physical weapon receipt, not discovery alone. Build status: implementation ready for CI, EXPERIMENTAL, not validated. Accepted behavior base remains v0.9.8 on old game; beta.4 retained as rejected experimental evidence. Two-file root ZIP, no personal INI overwrite. Next: full CI/package checks, then controlled story/Tac Sim and menu reopen trials.

## 2026-12-12 — beta.4 build 48 published and installation verified

CONSTRUIT / CONTROLE / EXPERIMENTAL, not gameplay validated. Accepted behavior base remains v0.9.8. Candidate source b5048bf4e35a08712b1fe0e086ccafbaefde4e6a, branch experiment/v0.9.9-dec2026-remap. Full build 48817896600 and publication 48818659305 succeeded. Public package and actual updater download/extraction verified; stable Latest remains v0.9.8. Two-file root ZIP: 649712 bytes, SHA-256 45430f0f546917c278462c6434e50eb2e50dc593b4d544ef2d878b399636758f.

Installation receipt and independent installed hashes confirm build 48 on Steam 27297822 / EXE 1adc050b41b46e4c8ec7d31d1e48876b03d171853d1b52a77d14bede61a23f25. Personal INI remains byte-identical. Existing beta.3 ZIP supplies rollback; no additional mod/config backup was made. No game launch by the agent. Existing journal belongs to beta.3, not beta.4.

Next test: load a controllable mission without F3/F4 and observe AUTO; if absent, press F3 once and report received weapons, including silenced Q-Pistol. Then check F4 and F1/menu. Story and Tac Sim remain separate gameplay checks. Native creation/session/AUTO logic and compatibility gates preserved; lab G1/G2/D1/D2 remains experimental. See evidence/dec2026/v0.9.9-beta.4-verification.json.

## 2026-12-11 — second 1.4 executable

Steam 27297822 replaces the EXE without changing its 1.4.0.0 file-version string. Preserved EXE-only comparison, strictly matched instructions/type identities, refreshed exact compatibility guards and retained beta.4 source-binding repair. No blanket offset shift, disabled gate or premature runtime acceptance.

## 2026-12-11 — 1.4 source vector correction

Beta.3 runtime exposes a missed structure change: 24-byte source bindings with cached component, while the port retained 16-byte link traversal. Corrected scoped discovery, generation/type/reread checks and exact cache/stride preimages; no player-ready bypass or weapon-ID guesses. See V099_BETA4_SOURCE_BINDINGS.md; actual receipt pending.

## 2026-12-11 — Steam 27254960 / 1.4 native remap

New game binary requires material event/vtable/source-layout and hook ABI changes, not a timestamp-only update. Exact native checks retained and refreshed; CPU execution tests added for gameplay/LTK replay. Menu/controller/default configuration and established gameplay logic retained. See DEC2026_GAME_UPDATE_REMAP.md; gameplay validation pending.

## 2026-12-04 — native weapon lab

Found the concrete world-event reader/consumer and corrected the equipped-lookup ID domain. Added isolated G1/G2 creation and D1/D2 drop requests, exact additional preimages, separate ownership ledger and CPU tests. These are native experiments, not user-validated gameplay. See V099_NATIVE_WEAPON_LAB.md.

## 2026-12-03 — Experimental integration

Added controller semantic routing, per-action simple/chord settings and safe input-edge tests. Ground/drop request controls intentionally report unavailable native handlers; no game action is claimed. Native scope checked against accepted v0.9.8. See V099_INTEGRATION_TEST.md.

> [!NOTE]
> **Historical notebook only.** The active architecture was reset in October 2026.  
> Read `/PROJECT_STATE.md` and `/docs/STATUS.md` before using anything in this file.  
> Gadget-era findings below are preserved for research and must not be treated as current product direction.

## 2026-11-03 - A34 shared playable-player/session core

The maintainer rejects A33 and requests availability from the controllable player,
followed by shared AUTO/manual primitives. A34 starts from accepted v0.9.7, removes
the experimental loadout fallbacks, and uses measured native local-character and
owner references. Coherent session/request mailboxes replace split atomic flags;
AUTO now awaits ammo processing. Existing native grant primitives and protected
configuration/rendering/input/updater code are retained. See PLAYABLE_PLAYER_CORE.md.
Build checks do not establish actual delivery; user gameplay acceptance is pending.

## 2026-10-05 — Q Protocol v0.9.1 / Fresh Core A19 release

Fresh Core A19 Audit Hardening promoted to public release as `v0.9.1`.

The release keeps the audited A19 source unchanged and publishes the exact
three-file package `Q-Protocol_v0.9.1.zip`.

## 2026-10-04 — Fresh Core A19 full audit hardening

A full static audit was performed across the active gameplay core, A18 DX12
overlay, INI schema, CI workflow and user-facing documentation.

Corrections:
- overlay toggle presses are consumed before F1-F12 gameplay dispatch;
- F1-F12 edge state now advances even while the overlay is visible;
- ToggleKey reload latches the physical key state instead of forcing "up";
- runtime AUTO fallback now matches the shipped default (0);
- failed MinHook bootstrap is immediately uninitialized;
- stale Insert-only logging removed;
- CI config audit expanded;
- README/STATUS now state that generic F1-F12 Action reassignment remains
  unimplemented rather than presenting the old design plan as current behavior.

No gameplay primitive, weapon RID, ammo class or 500 ms weapon stabilization
was changed.

## 2026-10-04 — Fresh Core A18 remappable overlay key

The overlay invocation key is no longer hardcoded to `VK_INSERT`.

A18 reads `[Overlay] ToggleKey` at startup/reload and exposes an interactive
key-capture control in the Hotkeys tab. The chosen key is persisted by Save.

Rules:
- Insert remains the safe fallback for missing/invalid values;
- Escape cancels capture;
- mouse buttons and modifier-only keys are ignored;
- F1-F24, A-Z, 0-9, navigation/numpad keys and generic VK_XX values are supported.

No gameplay primitive, weapon catalogue entry, ammo path or loadout behavior
changed.

## 2026-10-04 — Fresh Core A17 optional One/Two-Handed slots

User-supplied `QProtocol.ini` was used as the authority for weapon validation
status updates only. Personal Auto enable/loadout choices were not promoted to
public defaults.

Promoted to Validated:
- AssaultRiflePirate
- SocomPistol
- LightPistolLargeMag
- ShotgunCompact
- ShotgunCompactOneHanded
- AssaultRifleNonLethal
- SMGNonLethal
- ServicePistol

Loadout UI now allows `Off` for QPistol, OneHanded and TwoHanded. `Off` is
stored as `None`, which the existing core already resolves as RID 0.

Public Auto defaults are now QPistolSilenced + Off + Off. Reset Defaults was
also corrected to keep Auto disabled and restore the same Off/Off profile.

No gameplay primitive or RID mapping changed.

## 2026-10-04 — Fresh Core A16 / v0.9.0 release

A16 is a release-only polish step over the audited A15 line.

Functional change:
- `g_showExperimentalLoadout` default changed from `true` to `false`.

Result:
- Experimental entries remain in WeaponCatalog and Weapons UI;
- they no longer appear in Manual/Auto loadout selectors by default;
- the existing checkbox can still expose them for testing.

No gameplay primitive, RID mapping, role, validation status, ammo path, hook or
500 ms stabilization logic changed.

The build workflow now publishes `Q-Protocol_v0.9.0.zip` as GitHub Release
`v0.9.0` after the catalogue audit and compilation pass.

## 2026-10-04 — Fresh Core A15 catalogue audit

Full A13/A14 audit result:

- no gameplay primitive changed;
- no duplicate WeaponCatalog RID was present;
- A14 did unnecessarily rename the existing `ShotgunCompact` alias;
- A15 restores `ShotgunCompact=01833561121578C4`;
- `ShotgunCompactOneHanded=018DCB210A8B048B` remains a separate OneHanded entry;
- `AssassinRifle=0142DF24DDF6819F` remains a separate TwoHanded entry.

A permanent CI validator was added so future builds fail on duplicate RIDs,
missing role/status rows, Weapon/Runtime overlap, stale-RID reuse, or broken
Manual/Auto/hotkey aliases.

## 2026-10-04 — Fresh Core A14 completed A11 firearm catalogue

Final in-game identifications from the A11 runtime sweep:
- ShotgunCompactTwoHanded `01833561121578C4`
- ShotgunCompactOneHanded `018DCB210A8B048B`
- AssassinRifle `0142DF24DDF6819F`

The compact shotgun variants are now separated by role, and AssassinRifle is
added as TwoHanded. All three are Experimental pending explicit gameplay
validation.

Every RID observed in the A11 41-graph sweep is now accounted for.

No A5 gameplay primitive changed.

## 2026-10-04 — Fresh Core A13 firearm RID remap

A Bond-Hashes audit was run against all 41 RIDs discovered by A11.

Ten stale firearm aliases now point at their current October TEMP RIDs, and one
new current firearm (ShotgunCompact) was added to WeaponCatalog.

Those remapped/new entries start as Experimental and are visible in Manual/Auto
selectors by default. Old RIDs remain preserved under [WeaponPreviousRid].

Brick and Vase were classified as throwables. Two A11 RIDs remain unnamed:
- 0142DF24DDF6819F
- 018DCB210A8B048B

No A5 gameplay primitive changed.

## 2026-10-04 — Fresh Core A12 runtime item catalogue

A12 continues directly from A11 without changing gameplay primitives.

A11's runtime scan proved that the ItemEntry/Spawner set includes non-firearm
items. A12 therefore separates runtime identities from WeaponCatalog.

Confirmed runtime identities added:
- MissilePen `01400A15903C9985`
- Laser `01453F3961FC0BB7`
- BlastDevice `015314707AE716BF`
- ShockWave `011B83C48DAC20CA`
- SmokePellets `01BA24E28342EA32`
- Hack `019CF34A2C59C76F`
- Dartgun `01C315FC8C1AEF95`
- GrenadeFlashNPC `017D301CA6D6BF4E`

The remaining A11 runtime RIDs stay Uncatalogued. No guessed identities are
promoted into the catalogue.


## October 2026 architecture reset

After the October 2026 game update, cumulative U80-U85 rebases were rejected.

The project direction was simplified to four shared primitives:

```text
ResolvePlayer()
ToggleLicenseToKill()
GiveWeapon(player, weapon)
AddAmmo(player, profile)
```

F1 toggles LTK, F2 is free, F3 adds ammo, F4-F12 give configured weapons, and AUTO calls the same manual primitives with AUTO values.

Gadget functionality is removed from Q Protocol because the updated game now carries gadgets across missions natively.

The remainder of this file is retained as historical development evidence.

---

# Development history and current findings

This file is a compact reconstruction of the important Q Protocol gadget/weapon lineage. Rejected branches are retained so they are not accidentally reintroduced.

## Weapon architecture

The validated weapon path uses game-native spawning. Manual F4 and AUTO share the same runtime/player readiness infrastructure, while F5–F12 use validated pair-clone firearm spawning.

Important validated Q-Pistol RIDs:

- Silenced Q-Pistol: `019973508A5E327B`
- Unsilenced Q-Pistol: `01BE2C45AA55200D`

Validated pair-clone probes include:

- LightPistolNonLethal: `016886A4B599391C`
- Taser: `01702FE09FEA3596`
- ARExotic: `01587BEED983569A`

The weapon AUTO path is important to U49 because it provides an already-proven point where the current gameplay frame is ready to deliver equipment.

## Gadget producer and record format

The native gadget route reaches the retail producer at:

- EXE + `0x1343F80`
- observed retail caller return address: `0x1416C8B0A`

Validated 24-byte record layout:

```text
+0x00 dword player/context id
+0x04 dword numeric slot
+0x08 qword 0xFFFFFFFFFFFFFFFF
+0x10 dword runtime item token 0x0A01000X
+0x14 dword state, commonly 1 or 2
```

The gadget identity used by the producer is the runtime token at `+0x10`, not the qword at `+0x08`.

## Direction mapping

Validated numeric slot directions:

```text
0 = Left
1 = Up
2 = Down
3 = Right
```

Desired quartet:

```text
Up    = Dartgun
Right = Quick Hack
Down  = SmokePellets
Left  = MissilePen
```

## U30

U30 validated the four-slot remap in game.

The U30/U31 remapper learns live tokens from vanilla retail assignments, then remaps Q Protocol's placeholder records. This works in levels where the vanilla quartet lines up with the positional learning assumptions.

## U31 / U33

U31 integrated the U30 remapper into Q Protocol.

U33 is the canonical fallback. Its ASI is functionally the U31 gadget engine with AUTO gadget disabled through the INI so the old direct-writer path does not compete with the validated manual path.

Canonical U33 ASI SHA-256:

`a0ac354d7c7f2c96ceae2fa3da6cadc0756d325d9fb796a4da2083a223f10dce`

## Cross-level limitation

The U30/U31 remapper learns by vanilla **slot position**, not by gadget identity. In a different level, vanilla Left may be ShockWave instead of MissilePen, so the same positional assumptions can produce the wrong gadget identities.

## U35–U39 diagnostics

These diagnostics isolated the identity problem.

U39 proved that desired gadgets can be resolved by stable runtime fingerprints and that MissilePen can have a valid runtime token even when it is not one of the four currently equipped vanilla gadgets.

Stable instance RIDs:

- MissilePen: `01400A15903C9985`
- SmokePellets: `01BA24E28342EA32`
- Quick Hack: `019CF34A2C59C76F`
- Dartgun: `01C315FC8C1AEF95`

U39 is a research milestone, not a gameplay base.

## Rejected U40–U43 branch

U40–U43 attempted to merge identity resolution into new producer hooks / bridges. These builds either crashed, suppressed output, or added too many moving parts. They must not be used as foundations.

## Rejected U44–U45 branch

These attempted to introduce Manual/Auto gadget profiles with an extra wrapper layer. The wrapper diverged from the validated U33 path, and the first implementation also mishandled internal RID representation. Rejected.

## Rejected U46–U48 branch

U46 called the F2 wrapper from a separate AUTO point but could run before the U30/U31 remapper had learned its live tokens.

U47 retried based on the wrong readiness signal and still mixed the legacy direct writer with the native producer.

U48 introduced another dedicated readiness/helper chain. It still did not solve AUTO and violated the simplification goal.

## U49

U49 follows the user-directed simplification:

```text
AUTO weapons succeed
        ↓
call exact existing F2 wrapper
```

The patch is applied only on the successful AUTO weapon path, inside the same gameplay frame used by the functioning manual systems.

No new gadget writer, producer hook, timer, or independent readiness detector is added.

First gameplay feedback: **appears to work**.

## Next work

1. Validate U49 across multiple levels and respawn/player replacement.
2. Confirm manual F2 remains unchanged.
3. Promote U49 only after those tests.
4. Then separate MANUAL/AUTO gadget configuration if still desired.
5. Finally address cross-level gadget identity using U39 findings, while preserving the validated U30/U31 producer path.


## 2026-09-25/26 — game-update rebase and post-update gadget work

### U54

Full post-update rebase rebuilt directly from U49. Restored the existing architecture after the game executable changed.

### U55 / U56

Rejected AUTO gadget timing experiments.

U56 proved that direct F2 at weapon completion is unsafe when the runtime player exists before the new mission gadget loadout is valid.

### U57

Validated safe AUTO gadget lifecycle. AUTO sets a pending latch; the existing F2 path is synthesized only after live gadget loadout + runtime player readiness are both valid. The second-level transition crash was fixed.

U57 remains the canonical stable lifecycle fallback.

### U58

Diagnostic event trace proving selected runtime gadget objects can be recovered from the retail caller and matched to current tokens.

### U59

Identity-based four-target token learning using selected-object fingerprints instead of native slot position.

### U60

Corrected the real target-record order with a four-byte table change:

```text
0 Left
1 Up
2 Down
3 Right
```

### U61

Diagnostic seven-gadget memory census. Proved a non-equipped MissilePen can remain resident with a valid current-session token. Added a read-only scanner section and dedicated scan buffer.

### U62–U65

Rejected resolver/retry experiments. They introduced unnecessary post-F2 state and retry complexity.

### U66

Rejected prebuilt-list experiment. It anchored the bounded scan to the live mission loadout in the wrong allocation region and also gated manual F2 when the list stayed empty.

### U67

Current working integration/test base.

- U60 gameplay mapping retained.
- U61 scanner plumbing reused without the B-key diagnostic flow.
- scan anchor moved to the exact runtime-player-ready object;
- scan window widened to ±512 MiB;
- manual F2 remains independent of scanner readiness;
- AUTO may wait only while the one-shot list scan is running;
- scan results populate the existing U60 four-target identity-token table.

Latest gameplay feedback: all major systems work again, but the gadget wheel remains wrong. The U67 log reports target mask `0x0F`, so the remaining blocker is the name/identity catalogue rather than F2 execution or AUTO lifecycle.

U67 is accepted as the current working test/integration base, while U57 remains the stable canonical fallback until the seven gadget identities are recaptured authoritatively.


## 2026-11-01 ? A28 TEST native map prepared (runtime pending)

Local Steam build 26252352 was found and analyzed read-only (EXE SHA-256
`6e63df4d2891ea085a71ef9a6f4d24b9db52144879945e8cc1a2e8106fabd3f1`).
Individual native RVAs are remapped; PE refusal is retained and native code/type
checks are added before hooks. A25/A26/A27, assembly, gameplay and INI are frozen.
**EXPERIMENTAL; build/ZIP verification pending; no launch/install performed.**
Old EXE unavailable; existing logs are from October 14. GPU DEVICE_LOST remains
OPEN. See [A28 notebook](A28_NOV2026_NATIVE_REMAP.md) and the static manifest.
Next: Windows CI and four-file ZIP, then one approved maintainer runtime test.


### A28 build/package result ? 2026-11-01

A28 TEST source `580e57c` built successfully in Windows CI run 41357519256.
Separate prerelease `a28-nov2026-remap-test`; downloaded ZIP 527319 bytes,
SHA-256 `93eed2c59d71e7349512aa717fd16b39802bcf6db87f2431c286385be604334e`.
CRC, exact four-file root, AMD64 binaries, A28 identity, README and unchanged INI
checked independently. Static code/type map checked against a read-only local
EXE snapshot. Public v0.9.6 asset remains 523245 bytes with original SHA-256
`a87bb1436a66df98e8418c0f926a8fddff5425c9b54c86bad99de1c8fbabe4a9`.
Status CONSTRUIT / CONTR?L? / EXP?RIMENTAL, not user VALID?. No installation or
launch. Next step: explicitly approved single maintainer runtime session and
fresh QProtocol.log + QProtocolDXGI.log; GPU incident remains open.

## 2026-11-02 - A28 accepted on maintainer system; A29 updater/menu TEST

Maintainer reports "ok parfait tout a lair de marcher" after installing A28.
Fresh logs confirm READY, complete F3 loadout, F1 transitions and F2 native ammo
publication for six classes. Evidence: `evidence/a28-runtime/`. A28 is the accepted
local base; the other system's GPU incident remains open.

User explicitly changes packaging: future ZIPs contain only `dxgi.dll` and
`QProtocol.asi`; README/default INI remain on GitHub. Existing releases are kept.
A29 embeds the updater helper and default INI, seeds a missing INI without
overwriting one, adds startup check/beta/explicit Update on exit and a readable
responsive menu. Reference: Darksiders Genesis Updates UI, inspected read-only.

Branch `dev/a29-updater-menu`, separate from main and A28. Local preservation
audit and 19 updater fixture checks PASS. Windows/native menu/package checks
pending. No A29 install or game launch. See [A29 notebook](A29_UPDATER_AND_MENU.md).

### A29 build and published-package verification - 2026-11-02

**CONSTRUIT / CONTROLE / EXPERIMENTAL.** Windows CI
[41436950246](https://github.com/DeadneM/Q-Protocol-007-First-Light/actions/runs/41436950246)
SUCCESS on source `e04b7de7d7b529e0353ce241befe62a5be2e5504`: native DXGI export/
forwarding smoke, preservation audits, 19 updater transaction checks, embedded
helper/default-INI resource compile, ASI, actual ImGui CPU smoke at 3 viewport
sizes and dependency/two-file package checks. The earlier CI attempt stopped at
legacy CSC slash paths; correction was limited to the workflow, with no release
from the failed attempt.

[A29 TEST ZIP](https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/download/a29-updater-menu-test/Q-Protocol_v0.9.6_A29_UpdaterMenu_TEST.zip):
584139 bytes; SHA-256
`78bfaf255013c138020ffad4a4fcae93286797af023cf2ec20183e44a2448484`.
Downloaded package independently checked: CRC, two exact root binaries, AMD64,
individual hashes, A29 identity and embedded default INI identical to the baseline
(`8f644b75ff5059efd1acae410c85e9963e847872f0d410ec28d73194a2d27022`).
Updater helper is embedded; README and INI are absent from the ZIP as requested.

The actual updater engine found the compatible A29 beta, downloaded/verified its
published package, excluded it on stable and did not offer it again to build 29.
This was a read-only public-network probe with extraction into the workspace,
not a real game update. Probe source: `evidence/PublishedUpdateProbe.cs`; complete
hashes/results: `evidence/a29-verification.json`.

A28 remains installed and accepted locally. A29 was NOT installed or launched.
Next: maintainer visual/startup/channel test, then an actual staged update after
exit when a future compatible build exists. No stable promotion; GPU incident
on the other system remains open. Old main/tag/release archives remain unchanged.

## 2026-11-02 - v0.9.7 stable promotion authorized

Maintainer accepts A29 and explicitly requests beta updates OFF by default,
main integration and push/build release. Beta defaults are now false in native
state and the missing-INI-key fallback; startup checks remain ON. Existing
explicit preferences are preserved. Runtime updater/menu/native behavior is
otherwise identical to accepted A29, checked by `tools/verify_release_scope.py`.

Prepared stable v0.9.7 (updater build 30, newer than A29 build 29). The package
remains the two binaries only, plus a separate updater manifest release asset.
Release workflow is gated to main and refuses to overwrite an existing tag or
release. PR checks precede merge; main then builds/publishes its own source SHA.
Old v0.9.6/A28/A29 archives and personal installation are preserved.
Validation/publication pending. Real post-exit update cycle remains unconfirmed.

## 2026-11-02 - v0.9.7 stable released on main

Maintainer-authorized promotion completed via [PR #8](https://github.com/DeadneM/Q-Protocol-007-First-Light/pull/8),
merge/source `8722000d859eb9785a8906cae82adc72d35ae1a2`.
PR Windows CI 41479969385 and main release CI
[41480287380](https://github.com/DeadneM/Q-Protocol-007-First-Light/actions/runs/41480287380)
both SUCCESS: default-beta/preservation audits, updater transaction tests, native
DXGI smoke, embedded helper/default INI, ASI and actual CPU menu smoke all pass.

**v0.9.7 is published non-prerelease and verified as GitHub Latest.**
[Direct ZIP](https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/download/v0.9.7/Q-Protocol_v0.9.7.zip),
584136 bytes, SHA-256
`9c7d30df6addd35d676f95566a2750606a4df233729d49a6b4a2fa5e192c8b4f`.
Downloaded and checked: CRC, exactly two AMD64 root binaries, all manifest hashes,
stable build identity and embedded default INI unchanged. README remains on GitHub.

Beta defaults OFF (including missing-key fallback); startup check ON. Explicit
existing preferences are retained. A28/A29 native gameplay and menu preserved.
The real updater engine finds v0.9.7 from A29 through stable and beta channels,
downloads/verifies it, and does not reoffer it to build 30. Results and probe
source are in `evidence/v0.9.7-verification.json` and `PublishedStableProbe.cs`.

Old v0.9.6/A28/A29 tags/assets remain unchanged. A29 remains installed locally;
no game launch or stable installation was performed during publication. Next:
use A29 Updates > Check now > Update on exit for the first actual exit-cycle
test. Keep the other system's GPU incident OPEN; it is not a universal fix.
# 2026-11-04 — double audit A34

Suite : [contrôle des 31 identités d'armes](audits/20261104/WEAPON_IDENTITIES.md). Les catalogues public et installé correspondent aux 31 ressources TEMP présentes et aux chemins Bond-Hashes dont les hashes ont été recalculés. Aucun RID remplacé. F3/F4 en Tac Sim isolent un défaut de livraison, pas une preuve de joueur absent ; les résultats natifs conservés montrent un cas d'objet vivant non rattaché, avec limite de provenance explicitée. A35 compilée/contrôlée reste séparée de cette réparation.

Deux passes sur la source A34 figée, comparaison et plan de correction : [rapport](audits/20261104/README.md). Détection/session, confirmation de livraison, retries, concurrence UI et durée de vie GPU restent à corriger. AUTO confirmé : une fois à l'arrivée et après mort/rechargement, jamais pour menu/pause. Aucun nouveau binaire ni promotion stable. A35 WIP isolé, non validé.

## 2026-11-05 — A37 Weapon Cadence TEST

[A37](A37_WEAPON_CADENCE.md) rétablit la cadence de v0.9.7 sur la branche pré-A36, avec l'observateur A35 expérimental. La réception ne bloque plus la file. Un résultat incertain après appel natif ne déclenche pas de nouvelle tentative automatique. Build et ZIP contrôlés, validation en jeu à faire. A36 reste rejetée.

## 2026-11-05 — A38 remap du jeu mis à jour

[A38](A38_NOV5_REMAP.md) adapte les adresses et gardes au build Steam 26430236, après comparaison à l'ancien EXE sauvegardé. Les 18 plages de code et six liens de pointeurs sont vérifiés hors jeu. Les 31 identités d'armes restent présentes dans les index mis à jour. Comportement expérimental A37 conservé, validation en jeu à faire.

Compilation `42022238890` réussie et ZIP contrôlé localement. A38 installée jeu fermé avec sauvegarde vérifiée de la paire précédente. INI personnel identique avant/après. Aucun lancement du jeu par l'agent.

## 2026-11-05 — rejet A38

Le mainteneur rejette A38 et signale la confusion entre version publique et numéro interne de build. Le log actuel passe les gardes, détecte le joueur, traite les rôles AUTO/F3 jusqu'au repos du spawner et publie les munitions AUTO. La réception réelle reste non prouvée. A38 retirée du canal bêta par passage en brouillon, historique conservé. La logique expérimentale A35/A37 n'avait pas été validée séparément avant son remap dans A38. Reprendre la comparaison depuis le comportement v0.9.7 accepté et établir la livraison à Bond avant une nouvelle candidate.

## 2026-11-05 — v0.9.8-beta.1, livraison

Suite isolée : [v0.9.8-beta.1](V098_BETA_DELIVERY.md), build interne 39. Relevé contrôlé lobby puis F3, Taser/fusil reçus et Q-Pistol silencieux créé vivant mais non rattaché. Correction de la corrélation du chargement natif (-1 vers handle assigné puis clear) et proposition d'un pickup natif unique pour l'objet identifié. Livraison à valider en jeu avant acceptation.

## 2026-11-05 — crash beta.1 et démarrage beta.2

La tentative v0.9.8-beta.1 crashe pendant le chargement, avant PLAYER PLAYABLE/pickup. Deux dumps convergent vers GPUCrashReport lors d'une attente de frame ; jeu sans mod fonctionnel selon le mainteneur. Bêta retirée, preuves privées sauvegardées. [beta.2](V098_BETA2_STARTUP.md) diffère l'initialisation GPU du menu jusqu'à une demande d'ouverture. Test démarrage puis ouverture du menu nécessaire avant de reprendre F3.

## 2026-11-05 — v0.9.8-beta.3, ramassage instantané

Le mainteneur confirme ensuite l'absence de nouveau crash sur beta.2. F3 comporte des réceptions réelles confirmées, mais F4 reste intermittent pour le silencieux. [beta.3](V098_BETA3_INSTANT_PICKUP.md) cible le mode natif sans animation, l'alternance F4 après réception et les refus de ramassage strictement antérieurs à toute mutation. Le démarrage graphique beta.2 est conservé exactement.

Build `42121467744` et publication `42122074660` réussies. ZIP, manifeste, tag et découverte réelle via updater vérifiés. Beta.3 installée avec sauvegarde de beta.2 et INI personnel identique. Réception F3 et six alternances F4 à valider par le mainteneur.

## 2026-11-06 — validation partielle beta.3, AUTO initial encore en échec

Le mainteneur confirme une livraison instantanée nettement meilleure et rapporte un essai en histoire. Le relevé beta.3 confirme les 13 demandes F4 alternées et les six armes de deux paquets F3. Le premier AUTO comporte trois réceptions non confirmées, dont deux objets indisponibles à la revalidation ; le mainteneur confirme avoir dû utiliser F3. Le second AUTO confirme ses trois armes. Le [bilan](V098_BETA3_INSTANT_PICKUP.md#2026-11-06--gameplay-checkpoint) conserve cette distinction : ramassage manuel acquis dans les essais rapportés, AUTO initial à corriger, cycle mort/rechargement et quantités de munitions à vérifier. Le log ne permet pas d'associer un mode aux deux sessions ni de conclure à la cause exacte. Binaires beta.3 et INI personnel vérifiés inchangés ; aucune nouvelle build, installation ou promotion stable.

## 2026-11-06 — beta.4, finalisation des premiers objets AUTO

Relevé ciblé du premier lobby Tac Sim : les trois objets AUTO sont créés puis deviennent invalides sans rattachement ; le mainteneur confirme l'échec, puis la réussite F3. Les trois sources AUTO ont l'index 0 dans leur liste native de lancer au sol. [Beta.4](V098_BETA4_AUTO_ARRIVAL.md) isole une finalisation de placement pour les seules créations AUTO attribuées et revalidées, tout en conservant le pickup instantané beta.3. Cette correction et sa nouvelle dérivation native restent expérimentales jusqu'à réception réelle au premier lancement. Pas de modification des fichiers installés ni de promotion main lors de la préparation.

Source figée `2fd0668`, CI complète `42215454049` et publication `42215919671` réussies. ZIP et découverte réelle via updater contrôlés ; beta.4 installée ensuite sur demande explicite, jeu fermé, avec sauvegarde vérifiée de beta.3 et conservation de l'INI personnel actuel. Contrôle indépendant des empreintes après installation réussi. Aucun lancement du jeu par l'agent ; validation AUTO et absence de régression en jeu encore requises. Main reste `62f7521`.

## 2026-11-06 — beta.4 validée, v0.9.8 stable sur main

Le mainteneur valide beta.4 (« c'est parfait ») et demande explicitement la promotion main et une build stable. Le relevé final confirme les 12 réceptions AUTO de quatre sessions, dont une après une observation de mort, sans réception non confirmée. [PR #9](https://github.com/DeadneM/Q-Protocol-007-First-Light/pull/9) fusionnée à `6e795d1`, après CI `42218458338` réussie ; main reconstruit et publie v0.9.8 via CI `42218876965`, réussie. Code beta.4 conservé intégralement, sauf identité de version/build.

Release stable non-prerelease et GitHub Latest vérifiées. ZIP de 605184 octets, SHA-256 `4131518134a3f2512fd1f760cf66973b0004b03903c931721c768700bc4359e9`, deux binaires AMD64 à la racine, manifeste et empreintes contrôlés. Le vrai updater découvre et vérifie la stable depuis beta.4 sur les deux canaux, puis ne la repropose pas au build courant. [Preuves de publication](../evidence/v0.9.8-verification.json). Pas d'installation locale ni de lancement du jeu lors de cette promotion.

Après publication, ajout au [TODO cumulatif](PLAYABLE_PLAYER_TODO.md) des armes au sol devant Bond, d'une touche pour lâcher une arme et des keybinds manette. Aucune de ces fonctions nouvelles n'entre dans la stable actuelle.

## 2026-12-16 — controller input report reopened

Base: user-accepted v0.9.10 behavior, main receipt 1378607. Investigation isolated on experiment/v0.9.11-controller-input. Goal: make configured controller actions work through the existing semantic routes without changing keyboard, AUTO, native delivery or default settings. Success requires actual controller detection and one action per press/release, simple/chord tests and no deferred actions after menu or reconnect.

User reports an 8BitDo using a dongle, powered on and working in game. Read-only inspection of installed personal INI found no ExperimentalController/Controller action sections: current code therefore loads disabled bindings and unassigned actions. No personal settings were written. External diagnostic XInputGetState returned ERROR_DEVICE_NOT_CONNECTED (1167) for all four slots; this is an external-process observation, not proof of what Steam Input exposes inside the game. Exact controller model and in-game connected indicator remain unknown. Do not prescribe device mode changes without that evidence.

Code review: XInput-only reader, explicit index0-3, default disabled; semantic gameplay actions share keyboard routes; menu toggle is permitted without playable readiness. Existing CPU tests cover edge/chord logic and settings roundtrip, not physical hardware recognition. No code change/build/install/runtime success claimed. Next: enable and assign an existing binding explicitly in menu, inspect its in-game connection indicator, then distinguish settings, transport and action routing. Ground/drop and resource candidates keep experimental status; cumulative TODO retained.
## v0.9.11-beta.1 — controller capture candidate (2026-12-16)

Base: v0.9.10/build54, accepted main1378607. Goal: assign controller actions as directly as keyboard shortcuts. In Experimental, click Assign, release all buttons, press/release one for a simple binding, or hold one and press a second for a chord. Capture lasts15s, can be cancelled, suppresses all mod controller actions while active, waits for neutral input and saves/enables bindings after success. Clear removes only that action. Advanced selection remains available. New settings auto-detect a connected XInput slot; existing explicitly selected legacy slots are preserved, with an opt-in automatic checkbox. No generated INI shipped or personal file changed.

Candidate55 is EXPERIMENTAL / implemented, full Windows CI and physical 8BitDo test pending. Scope guard compares all native/gameplay/AUTO/renderer/updater/defaults to accepted v0.9.10; only experimental controls/UI, version and tests may differ. The accepted action-edge machine is unchanged. No claim of native HID/DirectInput support: the current reader still requires an XInput device visible inside the game. External XInput absence does not establish in-game Steam Input behavior. Existing experimental ground/drop/weapon IDs remain experimental.

Success test: Assign ammo using a real button, observe the displayed assignment and save; close menu and trigger once per press. Repeat with a held modifier plus button, then menu toggle, restart persistence and unplug/reconnect with held input (no automatic action). Check F1-F12, AUTO and menu rendering remain intact. No installation/launch or stable promotion is part of preparation. Rollback: existing v0.9.10 binaries; old INI keys/values retained unless explicitly reassigned.
## 2026-12-16 — v0.9.11-beta.1 built and published

CONSTRUIT / CONTROLE / EXPERIMENTAL, physical8BitDo validation pending. Frozen source955f0ae8f857ba419c5b9af3253876800a66f12f, complete Windows CI49903255126 (31 successful steps), publication49903742891 successful. Capture/edge tests, actual menu/bootstrap settings roundtrip (including automatic new slots and legacy explicit slot preservation), all accepted native/AUTO/gameplay/source/render/updater checks passed. Scope guard retains all accepted gameplay/ASM/native defaults and the original action-edge state machine. Publication-source production diff is empty.

Public tag targets frozen source exactly; prerelease/non-draft. Downloaded ZIP655787 bytes, SHA82259b5c870604a0264650da18ae711fac38b20054749c42604f6db11eef2847; only dxgi.dll138240 bytes and QProtocol.asi1164288 bytes at root, both AMD64 and exact manifest hashes. Exact EXE11825f3ef0821c8d527968caf129c7527c3e6f18c13aabd487df387678860e9e retained. Latest stable remains v0.9.10. No install, game launch, personal INI write or physical controller success claimed.

Test Assign then press/release a button, and hold-first/press-second for a chord; verify actual action with menu closed, restart persistence and reconnect safety. Existing keyboard/AUTO/menu checks remain separate. If in-game XInput indicator stays disconnected, investigate device transport before claiming this UI change fixes recognition. Ground/drop and experimental IDs remain unchanged. Evidence: evidence/dec2026/v0.9.11-beta.1-package-verification.json.

Direct ZIP: https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/download/v0.9.11-beta.1/Q-Protocol_v0.9.11-beta.1.zip
## 2026-12-18 — v0.9.11-beta.1 installed on explicit request

Installed build55 with game closed; exact supported EXE and public ZIP hashes checked, staged/installed two-binary hashes verified. Replaced pair was v0.9.10-beta.1/build53; preserved at ../backups/before-controller-beta1-20261218-192242. Personal QProtocol.ini unchanged (SHAe66aa6cdfc4e84c373de7ae5d33457a00845ae0bb29d20533542836618b87d1f). Receipt: ../local-evidence/v0911-beta1-install-20261218-192242.json. No game launch or physical controller validation. Next: Experimental / Assign ammo, release buttons, press/release desired button, close menu and test; then chord and connection indicator. Experimental status retained; main/stable unchanged.
## v0.9.11-beta.2 — unified Controls presentation candidate

User has not tested controller beta.1 yet and requests readable keyboard/controller bindings side by side. Functional accepted base remains v0.9.10; this UI candidate keeps beta.1 input capture/polling unchanged. Controls now uses one Action / Keyboard / Controller table: menu toggle, F1-F4 actions and Weapon1-8/F5-F12. Click current controller binding or Assign to capture, X to clear. Connection status and capture/cancel feedback are visible above the table; slot/enable/manual assignment options remain under Advanced controller settings. Ground/drop and their controller binding rows stay in Experimental. Keyboard menu-key capture remains available and cancels competing controller capture; no new keyboard remapping semantics claimed.

Goal: see both bindings beside each action without searching another tab. Success: readable table at640x480/900x720/1280x900, assign/clear/cancel with unchanged key actions and controller save behavior. Actual physical8BitDo test remains pending. Build56 is EXPERIMENTAL, not installed. Native delivery/AUTO/renderer/updater/default INI and ground/drop logic are unchanged; source scope guard protects them. CPU menu smoke exercises the actual three-column table at all viewports. No stable promotion or personal settings write.
## v0.9.11-beta.2 — built, checked and published

CONSTRUIT / CONTROLE / EXPERIMENTAL, in-game readability and physical controller trial pending. Frozen sourced2dffa87d97e2ac9b6a5be6cfcb518ebda1383a8, full Windows CI50484052434 passed31 steps, publication50484253812 succeeded. Actual Controls table tested at640x480/900x720/1280x900 with three columns and all13 action rows, alongside existing menu/bootstrap and input/native/AUTO/render/updater checks. Presentation-only scope compared to beta.1 protects input polling/capture and ground/drop logic. No controller runtime acceptance inferred.

Downloaded public ZIP657019 bytes, SHA78dd9bf6f45b8cd47c132f0eb4892f8ae40d26de780eb5bbd8dc725a5748f5e1; exact root dxgi.dll/QProtocol.asi sizes/hashes and AMD64 headers verified against manifest. No INI/README or wrapper folder shipped. No installation/game launch; installed beta.1 remains unchanged. Stable v0.9.10 remains Latest. Evidence: evidence/dec2026/v0.9.11-beta.2-package-verification.json. Test Controls side-by-side readability, assign/clear/cancel, keyboard menu capture and actual controller actions with menu closed.

ZIP: https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/download/v0.9.11-beta.2/Q-Protocol_v0.9.11-beta.2.zip