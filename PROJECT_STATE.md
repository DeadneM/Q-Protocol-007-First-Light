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

## 2026-12-11 — Steam 27297822 hotfix / beta.4 build 48

Maintainer finished the next Steam update. Installed EXE copied and verified: 1.4.0.0, SHA 1adc050b41b46e4c8ec7d31d1e48876b03d171853d1b52a77d14bede61a23f25, Steam 27297822. Only EXE preservation requested for the game-update operation; no mod/config backup retained for that operation, no game writes. The successful but uninstalled/unpublished source-binding candidate build 47 is retained in Git/CI; build 48 keeps the beta.4 version and source repair, retargeting exact native locations to the new EXE. Private PE checks (48 byte checks, eight links) and strict relocation-only source audit pass. Full build in CI; no new gameplay validation or installation. See docs/V099_BETA4_SOURCE_BINDINGS.md and evidence/dec2026/native-map-1.4.27297822.json.

## 2026-12-11 — beta.4 repairs 1.4 source links

Maintainer confirms beta.3 F1 and menu only. Actual log confirms playable player and 41 RID entries/42 spawners but ZERO linked graphs, causing shared weapon requests to fail before native creation. The 1.4 source vector is 24-byte cached bindings, not beta.3's retained 16-byte raw references. Repaired only source linking with generation/type/coherent-read checks; native grant/session/AUTO/ASM/render/input/defaults preserved. Full build in CI; game result pending. See docs/V099_BETA4_SOURCE_BINDINGS.md. Raw log retained privately, sanitized evidence in evidence/dec2026/beta4-source-bindings.json.

## 2026-12-11 — beta.3 installed after incompatible beta.2 diagnosis

The maintainer reports that the mod is no longer loaded. Live local DXGI log confirms QProtocol.asi loaded successfully; the mod log identifies beta.2/build 45 and its explicit 1.4 executable rejection. The compatible beta.3 had been published but not installed. With the game closed, installed the verified beta.3/build 46 pair into the current Retail directory on P:, preserving a verified backup of beta.2 and byte-identical personal INI. Independent post-install hashes match the frozen release; the installed game EXE matches supported 1.4 SHA f1fea9ff7bb4f5b8e374e688b24a66cab4655e4acdc3c86bca4205e4b0c2106b. Private installation receipt retained under backups. No game launch or gameplay acceptance: next launch must verify the new build log, startup/readiness and established F3/F4/AUTO/F1 behavior before lab trials.

## 2026-12-11 — 1.4 remap beta.3 published for testing

Game 1.4.0.0/Steam 27254960 executable saved and matched to the installed EXE: f1fea9ff7bb4f5b8e374e688b24a66cab4655e4acdc3c86bca4205e4b0c2106b. Port isolated in experiment/v0.9.9-dec2026-remap. Native event layouts, dynamic source RID and virtual slots, LTK instruction/register ABI and gameplay epilogue adapted; original compatibility checks refreshed, not bypassed. Private PE audit: 46 byte-range checks and eight pointer links pass. Full CI 48746786889 and publication 48747408972 succeeded, frozen source 38d6d57. Public ZIP/tag/manifest and real updater compatibility/download/extraction checks passed, including old-EXE exclusion. Game acceptance pending; no installation. See [December contract](docs/DEC2026_GAME_UPDATE_REMAP.md). Stable accepted v0.9.8 and experimental beta.2 artifacts retained.

## 2026-12-04 — native weapon lab beta.2 published for testing

The maintainer requests concrete alternative spawn/drop trials. G1/G2 create an owned candidate and publish world placement; D1 requests world transfer of the equipped instance; D2 submits an isolated HumanDrop request with an explicit missing-unequip caveat. Equipped lookup now uses character+200 for inventory+E0 and separately checks runtime-player membership. Native calls are gated, one-shot and isolated from accepted grants/AUTO. See [method contract](docs/V099_NATIVE_WEAPON_LAB.md). Build 47422919066 and prerelease publication 47423324184 succeeded, source c6f4fc7. Public two-binary ZIP, tag, actual updater discovery/download/extraction/channel behavior checked against the saved supported EXE. No gameplay validation or installation. See evidence/v0.9.9-beta.2-verification.json.

## 2026-12-03 — v0.9.9-beta.1 integration candidate

Controller semantic routing and optional persistent simple/chord bindings implemented from accepted v0.9.8. Ground/drop controls are explicit diagnostic requests only: native handlers remain unavailable. This is partial implementation, not ground/drop gameplay. No stable promotion or local installation. See [integration contract](docs/V099_INTEGRATION_TEST.md). Full CI 47134756112 succeeded; frozen source 5e6e107, publication 47135234621. Public ZIP and actual updater discovery/download/hash/channel checks passed against the saved supported EXE. Current game installation is not verified. See evidence/v0.9.9-beta.1-verification.json.

# Q Protocol — Project State

## 2026-11-06 — v0.9.8 stable published on main

The maintainer reports "c'est parfait" and explicitly requests publication on main, a stable build, then recording three future feature requests. Beta.4 source `2fd0668` is now the accepted runtime checkpoint. Its final privately preserved log contains four AUTO packages, 12 inventory receipts, zero unconfirmed receipts and a positive death observation followed by a new session with all three AUTO receipts. This evidence does not name every scene/mode or independently verify ammunition quantities.

Promotion completed through [PR #9](https://github.com/DeadneM/Q-Protocol-007-First-Light/pull/9), merge/source/tag `6e795d12a2ca4183dca5a69d49cebd2a9bc0954f`. The complete accepted beta.4 `src`/`config`/`updater` tree is preserved except public version `v0.9.8` and internal build 43. PR CI `42218458338` and main build/release CI `42218876965` both succeeded. Public release is verified non-prerelease and GitHub Latest. [ZIP](https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/download/v0.9.8/Q-Protocol_v0.9.8.zip), 605184 bytes, SHA-256 `4131518134a3f2512fd1f760cf66973b0004b03903c931721c768700bc4359e9`.

Main artifact, public ZIP, CRC, two AMD64 root binaries and manifest hashes agree. The actual unchanged updater finds v0.9.8 from beta.4 through both stable and beta channels, downloads/verifies the package and does not reoffer build 43. [Verification record](evidence/v0.9.8-verification.json). Current local installation remains the accepted beta.4; no local installation or game launch during promotion. Prior stable/beta tags and assets are retained.

After publication, the maintainer's three future requests were added to the [cumulative TODO](docs/PLAYABLE_PLAYER_TODO.md): weapons on the ground in front of Bond, a weapon-drop key and controller keybinds. They are not implemented in this release. Next gameplay work starts in an experimental branch from this stable checkpoint.

## 2026-11-06 — beta.4 first AUTO completion candidate

User authorizes continuing the first-arrival AUTO repair. Branch `beta/v0.9.8-auto-arrival` starts at the accepted beta.3 manual checkpoint `a06db56`. Read-only first-lobby capture confirms all three AUTO outputs become generation-invalid without entering Bond's inventory; user confirms AUTO absent, then F3 supplies all three. Native source index 0 takes a world-throw completion branch, while later silenced spawns and the manual sources take ordinary placement. [Candidate contract, evidence and limits](docs/V098_BETA4_AUTO_ARRIVAL.md).

Beta.4/build 42 scopes native placement routing to an explicitly tracked, freshly revalidated AUTO output still in its own logical batch. It also retains that observed job/output for the unchanged instant-pickup worker. No source-policy mutation, arbitrary delay or blind spawn replay. Beta.3 manual pickup/F4, GPU startup/menu and other protected paths preserved. Status BUILT / CHECKED / INSTALLED / EXPERIMENTAL: frozen source `2fd0668`, full CI `42215454049` and publication `42215919671` successful. Artifact and public two-binary ZIP verified locally; actual updater discovery/download/hash/channel/current-build checks pass. Installed at the maintainer's explicit request, game closed, verified beta.3 backup and current personal INI preserved. Independent post-install hash checks pass. No game launch by the agent, no gameplay acceptance or main promotion.

## 2026-11-06 — beta.3 instant manual delivery accepted; first AUTO arrival still fails

The maintainer reports that the new method gives the weapon instantly, is much better, and was also tested in story. Keep beta.3's native instant-pickup path as the accepted manual-delivery checkpoint for these trials. This does not accept every weapon or the full session/AUTO lifecycle. After a targeted question, the maintainer explicitly confirms having needed F3 at the first arrival: initial AUTO is still a functional failure.

The privately preserved beta.3 log contains two player sessions: 13 F4 requests with alternating configured Q-Pistol variants and 13 corresponding inventory receipts; two F3 packages with all six receipts; first AUTO with three unconfirmed receipts, including two pre-call `item changed/unavailable` results; second AUTO with all three receipts. All 22 confirmed receipts follow published pickups. The log does not label story versus Tac Sim or measure input-to-receipt latency, so do not assign a mode to a session or present a measured latency. Ammo native processing finished twice; actual ammunition counts remain unverified. [Sanitized observation summary](evidence/nov2026/beta3-gameplay-20261106.json).

Installed ASI/DXGI still match the verified beta.3 artifact, and the personal INI hash is unchanged from installation. No binary, config, game launch, new build or stable promotion in this review. Next objective: determine why the first AUTO's created items become unavailable before pickup, then correct that path while retaining the accepted instant manual delivery, F4 acknowledgement and startup/menu changes. The current log cannot distinguish premature scene initialization from item/result lifetime problems. Do not add blind package replay or change weapon IDs without evidence.

## 2026-11-05 — beta.2 startup reported working, beta.3 delivery candidate

Maintainer explicitly reports startup no longer crashes on beta.2. Preserve that startup/menu change exactly. Current beta.2 log shows one F3 package with all three inventory receipts, then intermittent silenced F4 receipt despite pickup publication; normal variants confirm consistently. Initial AUTO also has pre-call failures. Several final hotkeys are suppressed by the unchanged 12/30s guard.

[beta.3 candidate](docs/V098_BETA3_INSTANT_PICKUP.md), internal build 41, uses native mode 2 proven by `m_skipPickupAnimations` +28 metadata and executable branch, binds F4 alternation to actual receipt, and retries only positively pre-mutation pickup failures. Existing GPU/startup code is byte-for-byte source-preserved from beta.2. Global gameplay acceptance still pending.

Beta.3 source `2f0ef70` built and checked successfully in run `42121467744`. ZIP and both x64 binaries verified locally. Installed game/updater closed, beta.2 pair backed up, installed hashes verified and personal INI unchanged. No game launch or acceptance. Release `v0.9.8-beta.3` verified, publication `42122074660` successful. Actual updater discovery/download/hash/channel checks passed. Main remains `62f7521`.

## 2026-11-05 — beta.2 startup correction candidate

Maintainer confirms the game works without the mod; the proposed temporary isolation was already performed by the maintainer, so the prepared script was not run. [v0.9.8-beta.2](docs/V098_BETA2_STARTUP.md), internal build 40, moves the visibility check before renderer initialization. This avoids hidden-menu startup/font GPU submissions and loading-screen reinitializations. Exact GPU reason/command remains unknown; acceptance must cover startup and the first explicit menu opening before the F3 delivery test.

Runtime code differs from frozen beta.1 only by the visibility guard and version/log identity. Delivery, native compatibility, bindings, config and updater logic are retained. No rollback or new game launch by the agent.

Beta.2 frozen source `c12ee2d` compiled and checked in run `42070394975`. ZIP and both x64 binaries verified locally. Installed game/updater closed, previous beta.1 pair backed up, installed hashes match the artifact, personal INI unchanged. No game launch or gameplay acceptance. Next test is startup with menu closed, then one explicit menu opening, before F3.

Release `v0.9.8-beta.2` and compatible manifest verified, publication `42071005261` successful. Actual updater public download/hash/channel/current-build checks passed. Stable main remains `62f7521`; beta.1 remains withdrawn. Prepared isolation script was never executed because the maintainer had already confirmed startup without the mod.

## 2026-11-05 — v0.9.8-beta.1 crash, withdraw candidate

Maintainer reports a startup/loading crash before controlling Bond. Latest mod log ends after DX12 overlay resize/reinitialization, before PLAYER PLAYABLE and before any owned-item pickup dispatch. Two Windows reports and private dumps show breakpoint exception 0x80000003 at EXE+0x00D00D97. Static code at that site is the game's GPUCrashReport fatal path, with ZRenderDevice::OnFrameEnd in the nearby return chain. This identifies the GPU failure path; exact GPU reason and the mod's causal role still require investigation.

Mark this candidate REJECTED and withdraw its beta release to draft. Keep executable, binaries, INI, logs, dumps and rollback pair available privately. No automatic rollback or game relaunch. Do not infer a pickup crash from a startup log with no delivery dispatch. Main remains v0.9.7.

Withdrawal verified by workflow `42068793011`, release ID `435444689` now draft/REJECTED and actual updater probe `Next=none`. Both dumps were saved privately and analyzed offline. Heap GPU message text is absent from these minidumps; exact removed-device reason remains unknown. A single startup comparison with both mod binaries temporarily disabled has been proposed, pending maintainer authorization. Personal INI and binary hashes verified. The prepared isolation script has not been executed.

## 2026-11-05 — v0.9.8-beta.1 delivery repair in progress

Branch `beta/v0.9.8-delivery`, internal build 39, public beta identity kept separate. [Evidence and contract](docs/V098_BETA_DELIVERY.md). Read-only controlled lobby/F3 comparison confirms Taser/shotgun arrive while the live created silenced Q-Pistol is absent from Bond's inventory. Native loading-job handle changes from -1, then the logical result vector clears. Fix request correlation and add one freshly revalidated native pickup for an owned item absent from the current player. Parallel receipt observation keeps weapon cadence independent and orders AUTO ammo after the observations. Actual new pickup delivery remains unvalidated.

Candidate `96cd470` compiled successfully in run `42064315865`; native reader/job regression tests, lifecycle/mailbox, updater, menu/bootstrap and DXGI checks passed. Public release `v0.9.8-beta.1` verified, publication run `42064879185`. Actual updater discovery/download/hash/channel checks passed. Installed explicitly after the maintainer closed the game, previous A38 pair backed up, installed hashes verified and personal INI unchanged. No gameplay acceptance yet. Raw snapshots remain private. Accepted stable v0.9.7/main remains the behavior reference; local-character/session logic carried forward from A38 is still experimental, with same-identity reload unresolved.

## 2026-11-05 — A38 REJECTED after gameplay test

Maintainer reports that A38 still does not work and flags the confusing replacement of public v0.9.7 by experimental A-numbers. A38 is REJECTED. The actual log passes native-map/EXE validation, reaches PLAYER PLAYABLE, processes all AUTO and F3 roles to spawner idle and publishes AUTO ammo. Those observations do not establish actual inventory receipt. The A36 delivery timeouts are absent in this capture, but the requested functionality remains unvalidated and rejected.

Withdraw A38 from beta discovery by preserving the release as a draft. Keep installed files and personal INI intact while the game is running. Private log/config snapshot retained outside Git. Main remains the accepted v0.9.7 line. Public version and internal updater Build must be represented separately in the next candidate; the A38 frozen tag remains historical.

Withdrawal verified. Workflow `42045125419` succeeded, release ID `435142368` is draft and named REJECTED. The unchanged updater engine on the new EXE no longer offers A38 (`Next=none`). No game files modified in this rejection turn.

Method correction: A38 carried A35/A37 experimental player/session/queue logic without an independently accepted gameplay checkpoint. A new executable map alone cannot validate that logic. Return to the accepted v0.9.7 function behavior as comparison baseline and establish how the selected native spawner delivers to the current Bond before another gameplay build. Do not force READY, equate idle with receipt, or replay mutations to compensate for unknown results.

## 2026-11-05 — A38 remap for Steam build 26430236

The game update is installed. New EXE SHA-256 `f92c0e8600aa3b692a437f2c0795068f509db1a73a4794b619e6d60bd5d35c43`, timestamp `0x6AEAFDDA`, image `0x06D32000`. Old/new executables and the pre-update mod/INI/logs are privately preserved. A38 source `5bc3ac2` was built successfully by CI `42022238890` and installed with game/updater closed, previous binary pair backed up and personal INI unchanged. Both installed hashes match the verified artifact. No game launch or gameplay acceptance. A37 was never independently installed.

Branch `experiment/a38-nov5-remap` adapts A37's experimental behavior to this EXE. [Map, checks and test plan](docs/A38_NOV5_REMAP.md). All existing native checks refreshed and verified on disk, weapon identities rechecked in current packages. Gameplay acceptance remains pending, including silenced Q-Pistol delivery and same-identity reload without an observed death.

Beta release `a38-nov5-remap-test` verified, publication run `42022783986` successful. The actual updater engine discovers/downloads/verifies it against the new EXE, excludes it on stable and avoids reoffering build 38. Main remains `62f7521`. Next step is the maintainer's lobby/F3/AUTO test on the installed A38, then current log inspection.

## 2026-11-05 — A37 Weapon Cadence TEST

Isolated branch `experiment/a37-weapon-cadence`. Behavior reference v0.9.7 (`8722000`); source branch starts before the A36 delivery experiment at `66c91ec`, with A35's experimental player/session handling and the catalog audit. Restore the accepted-spawn-to-idle queue progression and 500 ms inter-weapon cooldown. Native effects with uncertain outcomes are retired without automatic replay. [Test contract and remaining limits](docs/A37_WEAPON_CADENCE.md).

The installed A36 remains rejected. No installation or rollback as part of preparing this test build.

## 2026-11-03 - A34 playable-player core rebuild

User REJECTS A33 detection and requests one shared playable-player gate for AUTO
and manual actions. Start again from accepted v0.9.7/main; A32/A33 fallback code
is not retained. Current branch: experiment/a34-playable-player-core.

Read-only story/Tac Sim captures establish the native local-character binding,
typed humanoid component, generation and owner association. New gameplay-thread
observer uses that contract, native sequence/not-alive lists and fresh snapshots.
Loadout is optional and cannot decide READY. Session/epoch/request-tagged mailboxes
replace raw-pointer/flag dispatch, and AUTO waits for the ammo result.

See [technical notebook and test plan](docs/PLAYABLE_PLAYER_CORE.md). Scope tests
preserve native primitives, RIDs, spawn limits/timing, F1, UI/DX12, updater and INI.
Status EXPERIMENTAL: compile/fixtures/package checks are not gameplay acceptance.
Actual AUTO and manual receipt in both modes must be verified before promotion.

Delivery verified: source/tag `13a843ae576d082dfaae2d5bb1909b6442dc7da2`,
CI `41728031516` SUCCESS; native read-contract 14 checks, lifecycle/mailbox 38,
updater 19, menu/bootstrap and DXGI/dependencies passed. Prerelease
`a34-playable-player-core-test` includes its in-mod updater manifest. Real unchanged
updater engine: A33 discovers A34 with beta ON, stable excludes it, A34 does not
reoffer itself. ZIP 590569 bytes, SHA-256
`2a8d9fae0e376f05e52f22e51ffaf3699b16eebdd1b7bc33b2e903d2516bd8ec`.
Only dxgi.dll/QProtocol.asi at root. Installed ASI remains A33; no installation or
game launch performed. Main and latest stable v0.9.7 verified unchanged.
Status BUILT / CHECKED / EXPERIMENTAL; user gameplay acceptance pending.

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
pending. No A29 install or game launch. See [A29 notebook](docs/A29_UPDATER_AND_MENU.md).


## 2026-11-01 ? A28 TEST built and package checked (runtime pending)

Local Steam build 26252352 was found and analyzed read-only (EXE SHA-256
`6e63df4d2891ea085a71ef9a6f4d24b9db52144879945e8cc1a2e8106fabd3f1`).
Individual native RVAs are remapped; PE refusal is retained and native code/type
checks are added before hooks. A25/A26/A27, assembly, gameplay and INI are frozen.
**CONSTRUIT + CONTR?L? + EXP?RIMENTAL; NOT gameplay VALIDATED; no launch/install performed.**
Old EXE unavailable; existing logs are from October 14. GPU DEVICE_LOST remains
OPEN. See [A28 notebook](docs/A28_NOV2026_NATIVE_REMAP.md) and the static manifest.
Source commit `580e57cb1e240df04e1a3f8cdc0fb0b46067fcc2`; [Windows CI 41357519256](https://github.com/DeadneM/Q-Protocol-007-First-Light/actions/runs/41357519256) SUCCESS, including native DXGI smoke, export parity, preservation audits, shader/ASI builds, imports and exact four-file ZIP.
[Download A28 TEST](https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/download/a28-nov2026-remap-test/Q-Protocol_v0.9.6_A28_Nov2026_Remap_TEST.zip): 527319 bytes, SHA-256 `93eed2c59d71e7349512aa717fd16b39802bcf6db87f2431c286385be604334e`. Downloaded and independently checked: CRC, four root files, AMD64 binaries, A28 identity, README and identical baseline INI. Full hashes: `evidence/nov2026/a28-package-verification.json`.
Next: one explicitly approved maintainer runtime test and both fresh logs; no stable promotion.


## 2026-11-01 — A26/A27 merged to main; new game patch compatibility OPEN

- **Source integration complete:** [PR #7](https://github.com/DeadneM/Q-Protocol-007-First-Light/pull/7) squash commit `06245ba6623f590d165c05d227c078f2072831e5` integrated the already-tested A26 DXGI queue verification and A27 x64 weapon graph scanning into the `main` development baseline. The previous public release `v0.9.6` and its tag/ZIP remain immutable.
- The generic main Windows CI now audits the integrated A26/A27 code (and frozen A25 UI, F1–F12, catalog/INI) and packages the custom DXGI loader; the versioned historical v0.9.6 publish workflow is archived and no longer runs on new `main` changes.
- Prior maintainer A27 runtime test: 41 graphs, 42 item RID entries, 43 spawners, complete three-role F3 loadout, F2 ammo, F1 LTK, Spawn Weapon and ImGui. **GPU `DEVICE_LOST` (`0x887A002B`) reported on another system remains unresolved; A26's correct queue binding is not a universal GPU crash fix.**
- **New November 2026 007 First Light update reported by user:** updated executable **not yet provided**. Current gameplay core in `src/QProtocol.cpp` still requires October PE `TimeDateStamp=0x6AC4D653`, `SizeOfImage=0x06D31000`, plus static native code/data RVA mappings. Reuse of those RVA mappings against the new EXE is **not validated and must not be forced**. Source integrated to `main` is NOT proof of compatibility with the updated game.
- **Next required artifact:** user-supplied new `007FirstLight.exe` from `Retail` (preferably also `QProtocol.log` captured on the new game version). Read new PE header, SHA-256, section table; diff against known October executable where available; audit player resolver, gameplay hook preimage, LTK native state, native spawn/graph vtables, ammo paths and runtime readiness one by one; build a TEST with new tag and four-file root ZIP before any numbered release.
- Do not disable executable validation or blindly transplant October game RVAs. Avoid reintroducing rejected gameplay experiments. Preserve rollbacks.

## A27 — x64 weapon graph discovery fix TEST (2026-10-14)

- **Do not promote without affected-user validation.** A27 is a test prerelease based on A26 DXGI queue capture, not an update to public stable `v0.9.6`. GPU device loss `0x887A002B` remains **OPEN**.
- Source diagnostic: in `src/QProtocol.cpp::BuildGraphIndex()`, A23 required `anchor < 0x80000000` for player-relative scans. The affected user's `player loadout anchor=0x0000000080B60E50` failed this arbitrary 2 GiB gate, so the ±32 MiB local scan was never attempted. The fixed 0x2C000000..0x30000000 region then returned `0 linked graph(s), 0 item RID entry(s), 0 spawner(s)`.
- **A27 change is confined to `BuildGraphIndex()`:** obtain x64 user-mode maximum from `GetNativeSystemInfo`, validate player anchor against user bounds and `VirtualQuery` committed readable memory, scan ±32 MiB in 64 KiB chunks with guarded arithmetic, preserve original fixed-range scan, avoid overlap; log `A27 graph scan:` pointer, local/fixed ranges, region counts, read counts/failures, bytes.
- A27 CI simulates the exact affected anchor `0x80B60E50` and verifies new local scan band `0x7EB60000..0x82B70000`. All gameplay code outside `BuildGraphIndex()` is **byte-for-byte identical** to stable v0.9.6. A26 renderer and A25 UI are unchanged; 31-weapon catalog and INI unchanged.
- Test branch: `dev/a27-graph-64bit-scan`. Technical documentation: `docs/A27_X64_GRAPH_SCAN.md`. GitHub Actions [A27 run #2](https://github.com/DeadneM/Q-Protocol-007-First-Light/actions/runs/38608370934): **SUCCESS**, incl. 20 DXGI proxy exports, native forwarding smoke, x64 graph scanner simulation, gameplay isolation audit, shader/ASI compile, dependency and four-file ZIP checks.
- [A27 GitHub prerelease](https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/tag/a27-x64-graph-scan-test): direct ZIP `Q-Protocol_v0.9.6_A27_X64GraphScan_TEST.zip` **525197 bytes**, SHA-256 `ccbd43eaad41642c5ffe996175939e6652eb9594aa212ff24b9b42fcafa519f7`. `QProtocol.asi` 875008 bytes SHA-256 `d4c4f98c99e5f8710559919d15342cb117805c6c5cc1bbd1307ab3ad58bd98ab`; native `dxgi.dll` 138240 bytes SHA-256 `13b4997998ed3b228385905e3796d5a09a36c0197b4e1efa06a1d52f0fa5dd84`. Unchanged `QProtocol.ini` 6717 bytes SHA-256 `8f644b75ff5059efd1acae410c85e9963e847872f0d410ec28d73194a2d27022`.
- ZIP root remains exactly `dxgi.dll`, `QProtocol.asi`, `QProtocol.ini`, `README.txt`, no parent folder. Test with the user whose A26 log showed zero linked graphs; obtain `QProtocol.log` after F3, review A27 coverage diagnostics and A23 graph counts. A27 does **not** attempt or claim to solve D3D12 GPU `DEVICE_LOST`.
- EXE validation still checks only `TimeDateStamp=0x6AC4D653` and `SizeOfImage=0x06D31000`, NOT full SHA-256. Never accuse the reporter of lying based on identical PE header values. SHA-256 of both `007FirstLight.exe` files is needed to verify binary identity.

## A26 — First Debug verified DXGI swapchain queue TEST (2026-10-11)

- New public incident documented in `docs/FIRST_DEBUG_A25_GPU_DEVICE_LOSS.md`: immediately after `FirstOpen frame submitted successfully`, the next `Render.FrameFence` reads `UINT64_MAX`, the DX12 device was lost with `GetDeviceRemovedReason()=0x887A002B` (`DXGI_ERROR_ACCESS_DENIED`). Synthetic `0x800705B4` timeout had masked the main error. Cause of GPU removal **not proven**.
- **A26 test candidate**, branch `dev/a26-authoritative-swapchain-queue`, separate from production stable `v0.9.6`. Detailed note: `docs/A26_AUTHORITATIVE_QUEUE.md` on branch. A26 modifies only `src/OverlayA19.cpp` in runtime: installs `IDXGIFactory::CreateSwapChain` and `IDXGIFactory2::CreateSwapChainForHwnd` hooks to capture the COM swapchain identity and the exact creating DIRECT queue. Present now uses only that verified queue; no last-seen TLS / same-device queue guess. Missing mapping **skips overlay GPU drawing**.
- Improves fence failure reporting by distinguishing `DeviceLost` from genuine timeout and preserving driver reason HRESULT, fence expected/completed values, queue/swapchain references.
- A26 ZIP is exactly `dxgi.dll`, `QProtocol.asi`, `QProtocol.ini`, `README.txt` at root. Full F1–F12/AUTO gameplay and public INI unchanged; A25 UI unchanged; DXGI proxy built from standard source.
- GitHub Actions [A26 run #2](https://github.com/DeadneM/Q-Protocol-007-First-Light/actions/runs/38124115620): **SUCCESS**. 31 weapon catalog, frozen source audit, A25 UI identical to v0.9.6, verified binding/DEVICE_LOST guard, DXGI 20-export ABI / CreateDXGIFactory1 smoke, PE dependency audit, root ZIP all pass.
- [A26 prerelease](https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/tag/a26-verified-queue-test): `Q-Protocol_v0.9.6_A26_VerifiedQueue_TEST.zip`, 524768 bytes, SHA-256 `9026bb71e1316abfa2d00425acc61178cae45067331f6f91ff971e78323814fa`. QProtocol.asi: 874496 bytes, SHA-256 `5121cbb1fb9f4a125f7e8303e69ab46ee238d0088b7cce0c590d107e7304e6ce`. dxgi.dll: 138240 bytes, SHA-256 `b514b72aaaeed4ae9724551cdfdc0d5142d545d2655f4cceb33ce2d25f270a20`. INI unchanged SHA-256 `8f644b75ff5059efd1acae410c85e9963e847872f0d410ec28d73194a2d27022`.
- Important: production v0.9.6 and older archived test builds must NOT be altered before real runtime validation. Capturing the factory method may miss swapchains created before hook installation or by unsupported factory APIs; the intended behavior then is fail-open with no overlay, not a speculative queue fallback.

## First Debug — first-open device loss report on A21 renderer / A25 baseline (2026-10-11)

- New user trace: shader/PSO/font init OK; first visible overlay frame submitted; next frame fence returns `UINT64_MAX` (device removed); `GetDeviceRemovedReason()=0x887A002B` = `DXGI_ERROR_ACCESS_DENIED`; diagnostic timeout `0x800705B4` is secondary.
- Latest release audited: **v0.9.6 / A25**; it retains A21 DX12 renderer. `A21` status text alone is not an installed-version identifier.
- Primary audit target: observed DIRECT queue is matched only by device COM identity, **not** by documented DXGI swapchain creation queue. Capture and reference the true creation queue for each swapchain before overlay submission; use safe no-render fallback if it cannot be established.
- Root cause NOT proven. Correct device-loss vs timeout logging; developer-side DRED/debug-layer/PIX investigation, GPU resource/transition auditing. Do not require affected users to perform manual tests.
- Preserve current public v0.9.6, A25 UI, A24 gameplay guards, A23 graph recovery, A22 input, F1–F12/Manual/AUTO, INI and native DXGI four-file ZIP until a fix is validated.
- Detailed notebook: **[FIRST_DEBUG_A25_GPU_DEVICE_LOSS.md](docs/FIRST_DEBUG_A25_GPU_DEVICE_LOSS.md)**. First Debug status: **OPEN**.


## v0.9.6 — A25 accessible overlay + native DXGI public release (2026-10-10)

- Maintainer said **“super, git push et build release”** following A25 and the approved default DXGI packaging. Promoting the A25 UI change to a new numbered public release; do not overwrite existing v0.9.5.
- v0.9.6 new default window: 1000×850 ImGui units, bounded to viewport; Save/Reload/Defaults pinned outside the independently scrolling main tab child, making footer available even at small sizes.
- A25 modifies **only** `DrawOverlayWindow()` in `src/OverlayA19.cpp`; validated A24 gameplay source, A23 graph discovery, native F1/F2/F3/AUTO logic, mouse capture and public INI remain unchanged, checked by CI against tag v0.9.5.
- The default x64 custom DXGI proxy is compiled from source and packaged with current-version `QProtocol.asi`, `QProtocol.ini`, `README.txt` directly at ZIP root. The Windows DXGI exports/ordinals and CreateDXGIFactory1 forwarding are tested in CI.
- Release branch `release/v0.9.6-a25`. Dedicated workflow `.github/workflows/release-v0.9.6.yml`; stable tag `v0.9.6`, ZIP `Q-Protocol_v0.9.6.zip`. Release only when workflow succeeds on `main` following reviewed PR.
- Public v0.9.5, earlier A25 test and custom DXGI test archives stay preserved. Backup existing local dxgi.dll if using ReShade/Special K; user's runtime compatibility remains subject to field testing.
- **Production GitHub Actions #3 / `38075575897`: SUCCESS**. Final source merge SHA `fe3761f53b8cae6f3b540b8dfcf2c9984d204bda`; [PR #6](https://github.com/DeadneM/Q-Protocol-007-First-Light/pull/6) merged, new public [v0.9.6](https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/tag/v0.9.6) published as non-prerelease.
- Final ZIP: `Q-Protocol_v0.9.6.zip`, **523245 bytes**, SHA-256 `a87bb1436a66df98e8418c0f926a8fddff5425c9b54c86bad99de1c8fbabe4a9`.
- Final ASI: 870400 bytes SHA-256 `7b4811e723d56ee6949a440dfcba1589140fea1af50f3fd3031a16018ac7b47a`; final native DXGI proxy: 138240 bytes SHA-256 `802a45424cb1fafa850f26048ee2969cfca19516258084ceffcdb512a23d4cfc`; unchanged INI: SHA-256 `8f644b75ff5059efd1acae410c85e9963e847872f0d410ec28d73194a2d27022`.
- Dedicated stable build and independent generic CI #148 both PASS. The release ZIP passed exact four-file root audit; DXGI native API smoke test and 20-export ordinal/name parity PASS. Existing v0.9.5 release preserved.
- Release notes: `packaging/RELEASE_NOTES_A25.md`. F1 close-combat research paused.

## Default DXGI packaging for ALL future builds (2026-10-10)

- User authorized: **“met notre dxgi avec toutes les prochaines builds”**. From A25 onward, package our native x64 DXGI proxy **with every new build**.
- **Mandatory exact ZIP root:** `dxgi.dll`, `QProtocol.asi`, `QProtocol.ini`, `README.txt`.
- Source-controlled native proxy: `src/dxgi_proxy/ProxyDxgi.cpp`, `src/dxgi_proxy/DxgiSmoke.cpp`, `tools/generate_dxgi_proxy.py`.
- GitHub build pipeline compiles native proxy, verifies all system DXGI export names/ordinals and runs a real `CreateDXGIFactory1` forwarding smoke test. Missing proxy or nested ZIP path fails CI.
- Main future-build pipeline uses `packaging/README_NEXT_DXGI.txt`; all future feature version workflows must retain the four-file contract.
- Existing stable `v0.9.5` artifact remains untouched. The generic CI pipeline no longer overwrites published `v0.9.5` automatically; later stable releases require new version tags.
- A25 `dev/a25-overlay-fit-default` was updated with the custom loader; DXGI-bundled A25 test ZIP rebuilt successfully on CI (#8 / run `38073989977`), 523134 bytes. This is still a user-test candidate.
- Back up existing local DXGI wrappers/ReShade/Special K before installing; `QProtocolDXGI.log` diagnoses startup.
- Complete contract and rollback: `docs/DXGI_PACKAGING_POLICY.md`.

## A25 — Accessible default overlay window (2026-10-10)

- User supplied a 4K screenshot showing that the initial Q Protocol floating window hid the lower Save / Reload / Defaults actions behind a non-obvious vertical scrollbar.
- Root cause in `DrawOverlayWindow()`: original default 900×650 ImGui units plus two 485-unit-tall Loadout panels, header, tabs and footer; initial height inadequate.
- **A25 UI-only** branch `dev/a25-overlay-fit-default`. Default window now **1000×850** ImGui units, bounded to viewport work area; initial positioning still centered and `ImGuiCond_FirstUseEver`, user can freely move/resize.
- Active tabs render in an independent child scroll region with **78 units reserved for a non-scrolling bottom Save / Reload / Defaults footer**. At smaller heights the center can scroll but the actions remain visible.
- All gameplay source, IDs, `QProtocol.ini`, A23 adaptive graph scanner, A24 request guard, DX12 renderer backend and mouse input are byte-for-byte preserved from stable v0.9.5 (validated by the A25 CI source isolation test).
- GitHub Actions [A25 run #4](https://github.com/DeadneM/Q-Protocol-007-First-Light/actions/runs/38072249224): **SUCCESS**; config audit, UI source isolation and viewport simulation, ImGui mouse input audit, MSVC build, PE dependency audit and flat ZIP.
- **Test prerelease:** [a25-overlay-fit-test](https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/tag/a25-overlay-fit-test), ZIP `Q-Protocol_v0.9.5_A25_OverlayFit_TEST.zip` (450450 bytes) SHA-256 `28b1c9d6b554054859a21edcb966de4b742e3a2c2a02560d33707a4d83602ccd`.
- A25 `QProtocol.asi`: 870400 bytes SHA-256 `f96ccf66606936d2d4043ae0373d0f245ad0ab86be69e7ee809b1fc6c16e6a53`; unchanged `QProtocol.ini`: SHA-256 `8f644b75ff5059efd1acae410c85e9963e847872f0d410ec28d73194a2d27022`.
- The ZIP has `QProtocol.asi`, `QProtocol.ini`, `README.txt` directly at root and no `dxgi.dll`. Existing loader remains a separate choice.
- Status: **CI built / awaiting in-game layout acceptance**; stable public v0.9.5 and custom DXGI test remain unchanged. Detailed note on branch: `docs/A25_OVERLAY_FIT.md`.

## Custom DXGI native proxy — independent TEST (2026-10-10)

- User requested **“dxgi maison”** after public v0.9.5, to load QProtocol without requiring a separate third-party ASI loader.
- Test branch: `dev/dxgi-native-loader-test`; public `v0.9.5` and its `main` gameplay code remain untouched.
- Custom x64 game-local `dxgi.dll` dynamically delegates calls to the authentic Windows System32 `dxgi.dll` and loads adjacent `QProtocol.asi` **outside its own DllMain** on first DXGI API use.
- Build-time export generator parses real Windows runner DXGI PE exports via `dumpbin /exports` and produces ordinal/name `.DEF` and ABI-preserving MASM dispatch thunks. Native x64 startup preserves GP/XMM arguments, forwards stack arguments; no copied Windows DXGI binary.
- `QProtocol.asi` (SHA-256 `9e8c58f6b0e1d36592f8ada8606e0e304a816bc86358274f57a371718eb74cee`) and `QProtocol.ini` (SHA-256 `8f644b75ff5059efd1acae410c85e9963e847872f0d410ec28d73194a2d27022`) are **byte-for-byte identical to stable v0.9.5**.
- CI [run #1 / `38067340772`](https://github.com/DeadneM/Q-Protocol-007-First-Light/actions/runs/38067340772) **SUCCESS**: 20 exported names/ordinals exactly match host System32 DXGI; dependency audit, actual `CreateDXGIFactory1` native smoke test, stable ASI/INI hash audit and flat ZIP audit PASS.
- Test pre-release: [dxgi-native-test](https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/tag/dxgi-native-test). ZIP `Q-Protocol_v0.9.5_CustomDXGI_TEST.zip` (523189 bytes) SHA-256 `c152cc63aa0cd9392dc01a7ce79c06ad054a4619396a576a28bace67bb2632b7`; `dxgi.dll` (138240 bytes) SHA-256 `97f81e267910fb54ce79f7d9d579e8f060632feef4f1f91b0508e17756bcf068`.
- ZIP root: `dxgi.dll`, `QProtocol.asi`, `QProtocol.ini`, `README.txt`.
- Local runtime diagnostic: `QProtocolDXGI.log` overwritten each run; original mod writes `QProtocol.log`.
- **Safety:** Back up existing game-local dxgi.dll, do not overwrite another DXGI proxy/ReShade/Special K, do not touch Windows System32. Build is *not* validated in 007 First Light yet. Older OS ordinal-only export compatibility and first-export loading timing are unverified. Existing public stable v0.9.5 is unchanged.
- Reference: `docs/CUSTOM_DXGI.md` on the test branch. F1 experimental melee research remains paused.

## v0.9.5 — A24 public release (2026-10-10)

- **Promotion authorized by user:** A24 in-game feedback: “tout a l'air bon”; explicitly requested GitHub push and stable release.
- Release tag: `v0.9.5`; ZIP: `Q-Protocol_v0.9.5.zip` (flat root `QProtocol.asi`, `QProtocol.ini`, `README.txt`).
- Contents: A21 movable DX12 overlay + First Debug hardening, A22 reliable mouse input, A23 adaptive graph index, A24 duplicate/burst-safe F4–F12 and Debug Spawn queue.
- Evidence: A23 user log successfully recovered **41 weapon graphs / 42 native ItemEntry RIDs / 43 spawners**, completed two AUTO packages and two F3 manual packages, and many native spawns. The later A23 crash remains unexplained without an exception stack; A24 was positively tested by maintainer but has no comprehensive multi-user certification yet.
- Gameplay validation scope: no intentional change to F1/F2/F3/AUTO native actions, weapon IDs, public INI values or underlying spawn routine; A23 discovery range and A24 standalone queue guards intentionally changed.
- Build source is promoted from `dev/a24-weapon-queue-safety` through `release/v0.9.5-a24`, retaining full old issue notebook and stable v0.9.4 history.
- Status: **public v0.9.5**, based on maintainer test; keep First Debug field feedback open and F1 melee experiments A20K–A20N paused.
- **Production CI #144 / `38066482394`: SUCCESS**; merge commit `fddf569223a1f564a8925b04c4b4d3b3ea32f5f8`; stable release [v0.9.5](https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/tag/v0.9.5) publicly available (not prerelease).
- Final production release ZIP: `Q-Protocol_v0.9.5.zip` (452380 bytes), SHA-256 `7394c3688c70a7bf25ee8be9606b52b635b0b958c1c5d4f90e23cc2e37b9035f`.
- Final production `QProtocol.asi`: 870400 bytes, SHA-256 `9e8c58f6b0e1d36592f8ada8606e0e304a816bc86358274f57a371718eb74cee`.
- Public INI: 6717 bytes, SHA-256 unchanged `8f644b75ff5059efd1acae410c85e9963e847872f0d410ec28d73194a2d27022`. Release package ZIP layout verified flat by CI.
- Release notes: `packaging/RELEASE_NOTES_A24.md`.

## A24 — Weapon Queue Safety TEST (2026-10-10)

- A23 runtime result: **graph discovery repaired**, with 41 linked graphs / 42 ItemEntry RID entries / 43 spawners across two READY cycles, two AUTO packages, two complete F3 packages, and 41 successful native weapon spawn observations.
- User reports **crash** after repeated weapon requests. A23 log ends following a successful Q-Pistol spawn; there is no exception code, stack or device-lost report in the log. Exact crash cause is **unconfirmed**.
- The log has 33 manual weapon enqueues, many repetitive F5–F8 presses, and A20J queue accepts up to 16 pending requests without deduplication.
- A24 test branch: `dev/a24-weapon-queue-safety`, based on A23. Change scope: only `QueueWeapon` safeguards, worker-thread history, and reset of that history on player lifecycle changes.
- Safety guard: deduplicate active/pending RIDs, limit pending queue to **4**, limit accepted F4–F12/Debug Spawn requests to **12 per rolling 30 seconds**. `[A24]` logs explain suppressions.
- Retains A23 dynamic 41-graph scanner and A22 mouse improvements. F1/F2/F3/AUTO/native weapon routines, IDs and public `QProtocol.ini` unchanged.
- CI #140 / `38007699828`: **SUCCESS**, isolated gameplay audit, config audit, overlay audit, MSVC build, PE imports, flat ZIP audit all PASS.
- Test release: [a24-test](https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/tag/a24-test), file `Q-Protocol_FreshCore_A24_WeaponQueueSafety_TEST.zip` (452184 bytes).
- ZIP SHA-256: `8bcd8ebfec3081690e5f83dd64f602276296bb9ad4f368e152505d7cb87bee80`. ASI SHA-256: `73d0b4a46c5f9e5744fc4fb230062cd1c61e07c623a134c9c905b9b200d98157`. Unmodified INI SHA-256: `8f644b75ff5059efd1acae410c85e9963e847872f0d410ec28d73194a2d27022`.
- **Status: TEST ONLY.** No proof yet A24 stops the crash. Keep public stable `v0.9.4`, previous A21–A23 test builds and F1 experimental pause untouched.
- Detailed evidence: [docs/A24_CRASH_AUDIT.md](docs/A24_CRASH_AUDIT.md).

## A23 — Dynamic Weapon Graph Recovery TEST (2026-10-09)

- User reports A22 overlay improved but weapons/gameplay stopped functioning. Their `QProtocol(3).log` shows **0 linked ItemEntry/Spawner weapon graphs, 1 spawner candidate** on repeated attempts across player READY cycles. AUTO, F3, F4, F5-F12 and Debug Spawn all fail at graph discovery.
- Comparison: a prior working `QProtocol(2).log` found **41 graphs / 43 spawners** with an ItemEntry near `0x2CE59DC8`. The failing session reports player loadout at `0x2BDA8038`. A20J graph indexing searches the fixed address range `0x2C000000`–`0x30000000`, which may miss shifted objects.
- **Hypothesis, not yet runtime-proven:** the A22 renderer changes memory layout enough to move weapon graph objects below the fixed range; the A23 source patch makes discovery adaptive relative to the live player loadout (±32 MiB) and keeps the old range. It avoids duplicate overlap scanning.
- Branch: `dev/a23-dynamic-weapon-graph`. A21 floating overlay, A22 mouse changes and First Debug renderer protections retained.
- Gameplay source isolation audit: only `BuildGraphIndex()` and its worker-thread live player anchor change relative to stable A20J. All other gameplay core code and all public `QProtocol.ini` configuration unchanged.
- CI **#137 / `37989415687` PASS**: compile, graph-offset synthetic test, isolated source audit, config catalogue audit, PE dependency test, flat ZIP release.
- Test release: [a23-test](https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/tag/a23-test), file `Q-Protocol_FreshCore_A23_DynamicWeaponGraph_TEST.zip` (451137 bytes).
- ZIP SHA-256: `daf91b4fca1bbdc07de15fbd67f7f06fa0d87757c4a75303e8a794d9b0f79e3d`
- ASI SHA-256: `a58454d6f6a365c47e4c191152536c97a37d3e6735583a6d6d5ba4a3706a511f` (869888 bytes).
- INI SHA-256 unchanged: `8f644b75ff5059efd1acae410c85e9963e847872f0d410ec28d73194a2d27022`.
- **TEST ONLY**: verify nonzero linked graph count and actual weapon spawns in game, plus mouse/Insert behavior. Do not publish as stable until validated. Public `v0.9.4` untouched. F1/close-combat experiments A20K-A20N remain paused.
- Detailed audit: [docs/A23_DYNAMIC_GRAPH.md](docs/A23_DYNAMIC_GRAPH.md).

## A22 — Reliable Mouse Input TEST (2026-10-09)

- Active source branch: `dev/a22-mouse-input`, directly based on A21.
- A21 was reported as visually better, but mouse clicks were unreliable.
- Confirmed code risks: `std::try_to_lock` dropped Win32 input events during render lock contention; `io.WantCaptureMouse` could be stale and route clicks back into gameplay.
- A22 uses synchronized event delivery, captures mouse events while ImGui is visible, and prevents gameplay `WM_INPUT` processing during menu use while calling `DefWindowProcW` for cleanup. Normal routing is restored on close.
- Preserves A21 floating window/drag-resize and First Debug DX12 renderer hardening.
- Gameplay, native weapon graphs, F1-F12, AUTO, ASI core and QProtocol.ini from validated v0.9.4 remain protected by CI and unchanged.
- CI #133 / run `37984376129`: **PASS**. ZIP: `Q-Protocol_FreshCore_A22_MouseInputReliability_TEST.zip` (450186 bytes), SHA-256 `41ac99b5186c507f1566e730d57489edf7ce60195705d415b42071e38e8966c7`.
- Test pre-release: [a22-test](https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/tag/a22-test).
- **TEST only:** improved clicks must be validated in game; First Debug public Insert crash remains open until confirmed fixed. Stable v0.9.4 and earlier A21 test not modified.
- Detailed notebook: [docs/A22_MOUSE_INPUT.md](docs/A22_MOUSE_INPUT.md).
- F1 / close-combat experiments A20K-A20N remain paused.

## A21 — Floating Overlay Compatibility TEST

- F1 / close-combat research is **paused**. Do not continue A20K-A20N until explicitly resumed.
- Active development focus: **overlay compatibility**.
- Branch: `dev/a21-overlay-compat`.
- Base: stable `v0.9.4 / A20J` gameplay + First Debug DX12/ImGui hardening.
- A20K-A20N experimental gameplay changes are **not** included.
- Status: **built / CI-audited / runtime validation pending**.
- GitHub Actions: run #131 / `37979873788` — **PASS**.
- Test pre-release: `a21-test`.
- Build commit: `f5ce9377fe891f12f57648f68ddccea2aa5b1bd5`.
- Asset: `Q-Protocol_FreshCore_A21_OverlayCompatibility_TEST.zip`.
- ZIP SHA-256: `266df5e4abb3d6ed00480fdc6b3898b2f155bd4c70a354259bdc68d1531d7ae8`.
- QProtocol.asi SHA-256: `c98e11df2b7f5a7a15a6a3839343b364844e7d9d99f03b76b04ded29afa45a66`.
- `QProtocol.ini` SHA-256 remains the stable A20J value:
  `8f644b75ff5059efd1acae410c85e9963e847872f0d410ec28d73194a2d27022`.
- A21 removes the forced fixed-center UI model:
  - no `NoTitleBar`
  - no `NoResize`
  - no `NoMove`
  - no per-frame `ImGuiCond_Always`
- New UI is a conventional single floating ImGui window:
  - movable
  - resizable
  - title bar + close button
  - default position/size only on first use
  - viewport-aware constraints
  - no ImGui multi-viewport / extra native windows
- Input handling is now selective:
  - mouse swallowed only for `io.WantCaptureMouse`
  - keyboard swallowed only for `io.WantCaptureKeyboard` / `WantTextInput`
  - uncaptured input continues to the original game/overlay WndProc chain
  - hidden overlay does not process ordinary game input through ImGui
- Cursor clipping is leased and restored:
  - active game clip released on overlay open
  - previous clip restored on close, fail-open or shutdown
- First Debug renderer protections remain: precompiled shaders, checked DX12 resources,
  tracked swapchain, scoped ResizeBuffers, fences, fail-open behavior, diagnostics,
  static runtime and chain-aware WndProc restore.
- PE dependencies remain only Windows/DX12 system DLLs; no separate ImGui,
  MinHook, D3DCompiler or VC++ runtime install is required.
- Public `v0.9.4` remains untouched.
- Detailed record: `docs/A21_OVERLAY_COMPAT.md`.
- **Do not call A21 fixed until runtime validation is sufficient.**

## First Debug — public Insert overlay crash (OPEN, 2026-10-09)

- Multiple users reportedly encounter a game crash when pressing **Insert** to show the Q Protocol overlay; first supplied log identifies **v0.9.3 / A20I**.
- The log reaches EXE validation, gameplay and LTK hook installation, DX12 ImGuiReady and PLAYER READY; it does **not** capture an exception or prove the cause.
- Source audit identifies plausible DX12 renderer lifecycle weaknesses: first-visible-frame shader/pipeline creation not checked before rendering; swapchain selection and ResizeBuffers scope; fence/resource-release concurrency.
- ImGui v1.91.5 and MinHook v1.3.4 are compiled into the ASI. There is no established missing-dependency diagnosis; do **not** ask end users to install arbitrary DLLs or perform complex compatibility tests.
- **Owner-side responsibility:** investigate, fix and validate internally; fail-open so gameplay keeps running if the overlay fails, and preserve validated A20J gameplay/INI behavior.
- Detailed permanent issue record and acceptance criteria: **[docs/FIRST_DEBUG.md](docs/FIRST_DEBUG.md)**.
- **First Debug is an open compatibility investigation, not a released/validated fix.**

## Q Protocol v0.9.4 — Fresh Core A20J Clean Core

- Build: `Q-Protocol_v0.9.4.zip`
- Release tag: `v0.9.4`
- Status: **validated public release**
- Canonical post-update base: **Fresh Core A20J**.
- Preserves the validated A20I gameplay behavior, weapon RIDs, timings, retry policy and AUTO sequencing.
- Removes obsolete donor/pair-clone restoration code, dead LTK parser state and unused overlay telemetry.
- Q Protocol's own `WriteProcessMemory` import is removed; required `ReadProcessMemory` and `VirtualProtect` remain.
- Overlay remains Loadout / Weapons / Debug / Hotkeys.
- In-game validation passed for F1, F2, F3, F4, multiple F5-F12 slots, AUTO, player READY-cycle transitions and repeated Debug Spawn Weapon calls.
- Release ZIP contains `QProtocol.asi`, `QProtocol.ini` and `README.txt` directly at its root.
- Detailed cleanup audit: [`docs/A20J_CLEAN_CORE_AUDIT.md`](docs/A20J_CLEAN_CORE_AUDIT.md).

## A20N Live Input Transition Trace

- Runtime test log received 2026-10-09: the A20N hook installed successfully at `EXE+0x016D0830`, the overlay/gameplay core remained operational across two READY cycles, F1 cycles, F3 Manual Loadout and F4 Q-Pistol.
- **No `A20N INPUT TRANSITION` event was emitted anywhere in the complete 156-line test log.**
- Conclusion: during this tested session, the hooked `EXE+0x016D0830` function was not observed executing. A20N therefore does **not** validate that function as the active close-combat blocker path.
- A20N remains diagnostic/inconclusive and must not be promoted into the First Debug compatibility branch or the stable gameplay base.
- **Paused:** F1 / close-combat research is parked while A21 focuses on overlay compatibility.
- Branch: `dev/a20n-live-input-transition-trace`
- Base: A20K three-state ROE, deliberately excluding A20L and the A20M broad scanner.
- Status: **built / runtime trace pending**.
- GitHub Actions: **run #126 / 37958421056 — PASS**.
- Test pre-release: `a20n-test`.
- Target commit: `82269a245c99edccdd61a25a866bc8cfb0ba9a67`.
- Asset: `Q-Protocol_FreshCore_A20N_LiveInputTransitionTrace_TEST.zip`.
- ZIP SHA-256: `432aec1cc1f483af434406f748cdaf4452eb7e9285432e90f23fd241fe0fafdf`.
- QProtocol.asi SHA-256: `4b9a0c9481a7bd06e729d025353a8684063caed71acb2a246e4303b4a6a61319`.
- Live trace hook:
  - function entry `EXE+0x016D0830`
  - resume `EXE+0x016D0840`
  - exact replaced preimage: `48 89 5C 24 20 57 48 83 EC 30 0F B6 FA 48 8B D9`
  - `RCX = ZCLBlockPlayerInputAction*`
  - `DL = requested state` (0 UNBLOCK, nonzero BLOCK)
- Hook is read-only: it records the transition, replays the original 16-byte prologue, then resumes the original function.
- Captured per transition:
  - caller address / caller RVA when inside the EXE
  - action object pointer
  - requested BLOCK/UNBLOCK
  - pre-transition bytes `+0x60/+0x61/+0x62`
  - first qword of Input/Target/Runtime refs
- Trace uses a fixed event buffer and drains logs from the worker thread; logging is not performed in the hooked gameplay path.
- PE audit PASS; `WriteProcessMemory` remains absent.
- Public v0.9.4 / A20J remains untouched.
- Next test: normal mission with punching available, then TacSim, with full F1 cycle in both. Compare `A20N INPUT TRANSITION` caller RVAs.

## A20M Runtime result

- A20M produced 11 close-combat probes across two distinct PLAYER READY cycles.
- The player identity/loadout changed between the two cycles, and native ROE changed from 3 to 1.
- Despite that transition, every scanned close-combat candidate remained byte-for-byte stable across probes:
  - both ZGameplayInputOverrideManager candidates
  - all ZInputConfigHumanoid snapshots
  - all 32 ZCLBlockPlayerInputAction state snapshots
  - all BlockAction Input/Target/Runtime refs
  - both Block/Unblock close-combat marker addresses
- All 32 BlockPlayerInputAction candidates stayed at state60=0, state61=0, state62=1 and Runtime ref = 0.
- The Block and Unblock close-combat marker objects co-existed at fixed addresses in every probe.
- Conclusion: A20M's vtable scanner is finding persistent definitions/prototypes, not the authoritative live blocker state.
- Next direction: stop broad memory scanning and trace the actual runtime transition calls.
- Static audit identified ZCLBlockPlayerInputAction state-transition function at EXE+0x016D0830. It receives the action object in RCX and requested block state in DL.
- A20N will hook that function read-only and journal live block/unblock calls, caller address and state bytes. No active input override yet.

## A20M Close Combat Input Probe

- Branch: `dev/a20m-close-combat-input-override`
- Base: **A20K three-state ROE**, deliberately excluding the rejected A20L humanoid-bit policy.
- Status: **built / diagnostic test pending**.
- GitHub Actions run: **#125 / 37948615675 — PASS**.
- Test pre-release: `a20m-test`.
- Build: `Q-Protocol_FreshCore_A20M_CloseCombatInputProbe_TEST.zip`
- SHA-256: `0f87ccdd08c54869448b2ba959aa758717b5186808a9ab590e3222a228b27447`
- Close-combat input diagnostics are read-only in this build.
- Runtime discovery targets:
  - `ZGameplayInputOverrideManager` vtable RVA `0x02ED0F08`
  - `ZInputConfigHumanoid` vtable RVA `0x02ED3FB0`
  - `ZCLBlockPlayerInputAction` vtable RVA `0x02ECFF78`
  - `ZCLBlockHumanoidPlayerCloseCombatInput` vtable RVA `0x02E8D108`
  - `ZCLUnblockHumanoidPlayerCloseCombatInput` vtable RVA `0x02E8D050`
- For `ZInputConfigHumanoid`, logs TEntityRef fields for QuickMeleeAttack, ChargedMeleeAttack, CloseCombatSidestep, Grab, Parry and Shoot.
- For `ZCLBlockPlayerInputAction`, logs state bytes `+0x60/+0x61/+0x62` and Input/Target/Runtime entity refs.
- Probe runs after PLAYER READY and 300 ms after each successful F1 transition.
- Primary comparison requested: a normal mission where punching works vs TacSim where punching is blocked.
- Goal: identify the authoritative close-combat blocker before an active A20N control build.
- Public v0.9.4 / A20J remains untouched.

## A20L Native Melee Policy result

- Base: A20K three-state Rules of Engagement test.
- Result: **REJECTED as the authoritative License To Punch gate**.
- The native local humanoid `DisableMeleeAttack` property was resolved correctly and could be read/written/verified.
- Runtime test captured `DisableMeleeAttack=OFF` while punching was still unavailable.
- Therefore `DisableMeleeAttack` is only a secondary/local restriction and does not define the game's actual close-combat permission.
- TacSim is an important control case: punching is unavailable there even when the humanoid property is not sufficient to explain the restriction.
- New primary target: the game's player-input/gameplay-override layer.
- Strong executable leads:
  - `ZCLBlockHumanoidPlayerCloseCombatInput`
  - `ZCLUnblockHumanoidPlayerCloseCombatInput`
  - `ZCLBlockPlayerInputAction`
  - `ZGameplayInputOverrideManager`
  - `ZInputConfigHumanoid` actions including `m_QuickMeleeAttack`, `m_ChargedMeleeAttack`, `m_Grab`, and `m_CloseCombatSidestep`
- Next candidate: **A20M**, targeting the actual close-combat input permission instead of `DisableMeleeAttack`.

## Q Protocol v0.9.3 — Fresh Core A20I Native LTK State Toggle

- Build: `Q-Protocol_v0.9.3.zip`
- Release tag: `v0.9.3`
- Status: **validated public release**
- Keeps the validated A20F direct native ItemEntry/Spawner weapon architecture.
- Adds the **Weapons** overlay tab for configuring Weapon 1-8 / F5-F12.
- Renames the previous weapon catalogue / Spawn Weapon / Runtime Discovery area to **Debug**.
- F1 now observes the game's native License To Kill boolean at runtime and forces the opposite state at press time.
- LTK native instructions and the observation hook are restored on DLL shutdown.
- Manual loadout, AUTO, ammo, Q-Pistol swap, F5-F12 and the 31-weapon catalogue remain unchanged.
- Public defaults remain AUTO disabled with OneHanded/TwoHanded set to None.
- Debug Spawn Weapon is retained as a diagnostic tool; normal-story activation can still be context-sensitive.

## A20J Clean Core test candidate

- Base: **validated v0.9.3 / Fresh Core A20I**.
- Branch: `dev/a20j-clean-core`.
- Build: `Q-Protocol_FreshCore_A20J_CleanCore_TEST.zip`.
- GitHub Actions run: **#113 / 37835613207 — PASS**.
- Status: **VALIDATED in game**.
- Two independent cleanup audits agreed on the same dead-code set.
- Removed obsolete donor/pair-clone restoration state, `SafeWrite()`, dead LTK state parsing and write-only flags.
- Simplified overlay telemetry and internal Weapons/Debug naming without changing public tabs.
- Catalogue Spawn Weapon now reuses the shared `QueueOverlaySpawn()` helper.
- CI catalogue/config audit remains unchanged and passes.
- PE import audit passes: Q Protocol's own `WriteProcessMemory` import is gone; expected `ReadProcessMemory` and `VirtualProtect` remain.
- No `QProtocol.ini`, weapon RID, timing, retry, AUTO sequence or gameplay primitive was intentionally changed.
- Runtime Discovery, Debug tools, WeaponPreviousRid and current native hooks remain.
- Main gameplay-hook uninstallation remains out of scope because it would alter lifecycle behavior.
- Detailed checklist: [`docs/A20J_CLEAN_CORE_AUDIT.md`](docs/A20J_CLEAN_CORE_AUDIT.md).
- Validation result: F1, F2, F3, F4, tested F5-F12 slots, AUTO, player READY-cycle reset and Debug Spawn Weapon all worked in game.
- Promotion result: released publicly as **v0.9.4**.

## Q Protocol v0.9.2 — Fresh Core A20F Direct Native Weapon Graphs

- Build: `Q-Protocol_v0.9.2.zip`
- Release tag: `v0.9.2`
- Status: **validated public release**
- Updated for the October 7, 2026 game executable.
- Corrected `ZKntPlayerLoadoutEntity` vtable mapping restores player-ready detection.
- Weapon spawning now uses each weapon's own native `ItemEntry/Spawner` graph.
- Removed the obsolete donor pair-clone path from active weapon spawning.
- Validated in-game: F1, F2, F3, F4, F5-F12 and AUTO.
- AUTO remains transactional: Q-Pistol -> OneHanded -> TwoHanded -> Ammo.
- Public defaults remain AUTO disabled with OneHanded/TwoHanded set to None.
- Current 31-weapon catalogue and RIDs remain unchanged from A15/A17/A19.

## A19Q Q-Pistol native bootstrap test

- Public/canonical base remains **v0.9.1 / Fresh Core A19 Audit Hardening**.
- Recovered U84 confirms the older October core kept Q-Pistol on a dedicated
  native ItemEntry/Spawner path while extra firearms used pair-clone GiveWeapon.
- Fresh Core A19 unified Q-Pistol into the donor pair-clone.
- A19Q restores only the dedicated native Q-Pistol path.
- AUTO lifecycle/readiness, F3 semantics, extra-weapon GiveWeapon, AddAmmo,
  RIDs, overlay and 500 ms queue delay remain exactly A19.
- Test ZIP intentionally omits QProtocol.ini.

## Q Protocol v0.9.1 — Fresh Core A19 Audit Hardening release

- Build: `Q-Protocol_v0.9.1.zip`
- Release tag: `v0.9.1`
- Status: **public release**
- Gameplay foundation: **validated Fresh Core A5**.
- Full source/config/workflow/documentation audit completed.
- Fixed:
  - overlay-toggle press leaking into F1-F12 when the menu closes;
  - stale F-key edge states while the overlay is open;
  - ToggleKey latch reset that could double-toggle while the opening key is held;
  - core AUTO fallback 1 -> 0 to match shipped defaults;
  - partial MinHook bootstrap cleanup;
  - stale hardcoded-Insert logs;
  - misleading docs claiming generic F1-F12 Action remapping is already implemented.
- CI expanded to strict RID format, runtime category, ammo/default and previous-RID checks.
- Verified current catalogue: 31 weapons (25 Validated, 6 Experimental), 10 runtime-only items, no RID overlap.
- A5 GiveWeapon/AddAmmo/native gameplay hook logic and all weapon RIDs remain unchanged.
- ASI SHA-256: `3f869c7cc654814d0b4fcfbd7bda9e1770ee4ac23734d5f2857b945aac094236`
- INI SHA-256: `8f644b75ff5059efd1acae410c85e9963e847872f0d410ec28d73194a2d27022`
- ZIP SHA-256: `cc71e3ce99ccd789a7dd330b975db896febd3f3f71a4dcd7fa035bc31e2e60b4`
- GitHub Actions run: `37233791691` (PASS, no compiler warnings/errors).
- Artifact ID: `11314633070`.
- Source build commit: `85e52d8f32cbecdef8f3e82b30ae0e041a975d25`.

## Fresh Core A18 remappable overlay key candidate

- Build: `Q-Protocol_FreshCore_A18_RemappableOverlayKey_TEST.zip`
- Status: **test candidate, not canonical/public release yet**
- Gameplay foundation: **validated Fresh Core A5**.
- Replaces hardcoded `VK_INSERT` overlay toggle with the existing `[Overlay] ToggleKey` setting.
- Hotkeys tab now supports interactive key capture and persistence.
- Invalid/missing ToggleKey safely falls back to Insert.
- Escape cancels capture; modifier-only and mouse buttons are not accepted.
- A17 Off/None loadout behavior, Auto Off/Off defaults, validation statuses and catalogue audit are preserved.
- No gameplay primitive changed.
- ASI SHA-256: `47fbccccc0295b883e4ad9d86301775455c7f423220409f4f38d805ca9cd2fff`
- ZIP SHA-256: `1b816f3f47e8da43db69a3bf6e073652b5feb573318a5693a00812a548410801`
- GitHub Actions run: `37231849616` (PASS).
- Source build commit: `bf912711128337649e1988f296cefd36f60e6825`.

## Fresh Core A17 optional loadout slots candidate

- Build: `Q-Protocol_FreshCore_A17_OptionalLoadoutSlots_TEST.zip`
- Status: **test candidate, not canonical/public release yet**
- Gameplay foundation: **validated Fresh Core A5**.
- OneHanded and TwoHanded selectors now accept `None (Off)` in both Manual and Auto.
- New public Auto defaults:
  - QPistol = QPistolSilenced
  - OneHanded = None
  - TwoHanded = None
  - Auto.Enabled = 0
- Reset Defaults now matches those public defaults.
- User-supplied INI status promotions merged: AssaultRiflePirate, SocomPistol, LightPistolLargeMag, ShotgunCompact, ShotgunCompactOneHanded, AssaultRifleNonLethal, SMGNonLethal, ServicePistol are now Validated.
- Experimental weapons remain hidden from loadout selectors by default.
- No RID mapping or gameplay primitive changed.
- ASI SHA-256: `34baaa9998b3d79c56cdc7651a2d86b270d9f65b55acd170b2cd821db9618f8e`
- ZIP SHA-256: `0bea70aba80661beca4fefeb6dcb02d1770adeae06b6b39513cb241a1b342f69`
- GitHub Actions run: `37202542327` (PASS).
- Built from main commit: `413c785f3992ef07131acde906ab4b63a4182194`.

## Q Protocol v0.9.0 — Fresh Core A16 release

- Build: `Q-Protocol_v0.9.0.zip`
- Release tag: `v0.9.0`
- Status: **public release**
- Gameplay foundation: **validated Fresh Core A5**.
- A16 is intentionally minimal:
  - Experimental weapons are hidden from Manual/Auto lists by default;
  - the user can opt in with the existing overlay checkbox;
  - no WeaponCatalog mapping changed from A15;
  - no gameplay primitive, hook, ammo path or 500 ms stabilization changed.
- A15 catalogue CI audit remains mandatory before compilation.
- ASI SHA-256: `98717095f40b4e34985afdb3e218420697d5fc2b3f7ec4a700ec094d41280d75`
- ZIP SHA-256: `425f78baa079948dff7b039132c5cbecedbf0e2306baf3d0566126b258270785`
- GitHub Actions run: `37191187144` (PASS).
- Release ID: `402934502`; asset `Q-Protocol_v0.9.0.zip`.
- Release source commit/tag target: `f172fe246172994dab42d68afd147abc94c8faee`.

## Fresh Core A15 audited weapon catalogue candidate

- Build: `Q-Protocol_FreshCore_A15_AuditedWeaponCatalog_TEST.zip`
- Status: **test candidate, not canonical**
- Full A13/A14 audit completed.
- **Correction:** restore the existing alias `ShotgunCompact=01833561121578C4` instead of A14's unnecessary rename to `ShotgunCompactTwoHanded`.
- Keep the genuinely new aliases:
  - `ShotgunCompactOneHanded=018DCB210A8B048B` — OneHanded
  - `AssassinRifle=0142DF24DDF6819F` — TwoHanded
- No duplicate RID exists in WeaponCatalog.
- Gameplay source audit: A13 -> A14 changed only version strings; A5 primitives/hook/timing are untouched.
- Adds a permanent CI catalogue-consistency check for duplicate RIDs, missing roles/statuses, invalid references, Runtime overlap and stale-RID reuse.
- Experimental weapons remain visible in Manual/Auto by default for testing.
- ASI SHA-256: `ada0fce570ec50cf74a3ecc3177a643ca7d37dc698ea0b18d147461631496fb2`
- ZIP SHA-256: `84e7ab3e6a84fdf9ddac39b74e60dd164fe866ea8f3eb83647e96f0316eceedf`
- GitHub Actions run: `37190013537` (PASS).
- Source build commit: `06ec8fd1857f582f5da038621431479c356cc4b4`.

## Fresh Core A14 completed A11 firearm catalogue candidate

- Build: `Q-Protocol_FreshCore_A14_CompletedWeaponCatalog_TEST.zip`
- Status: **test candidate, not canonical**
- Gameplay base: **validated Fresh Core A5**; gameplay primitives unchanged.
- Completes the A11 41-graph runtime catalogue with three final in-game identifications:
  - ShotgunCompactTwoHanded `01833561121578C4` — TwoHanded
  - ShotgunCompactOneHanded `018DCB210A8B048B` — OneHanded
  - AssassinRifle `0142DF24DDF6819F` — TwoHanded
- All three start as Experimental and are visible in Manual/Auto selectors.
- Every RID from the A11 runtime sweep is now accounted for.
- ASI SHA-256: `0d661c1a1c911d2bec873f2c4f3ff175d4d078213725f6795da0cb813334e76a`
- ZIP SHA-256: `b4a2ee0deb3e4fa6f337ef39eab01fbe237a4bacff1a62b66d80476aa3abad34`
- GitHub Actions run: `37189392074` (PASS).
- Source build commit: `799b04030fdb6f1d57d1b6294a2a49f420182a35`.

## Fresh Core A13 October firearm RID remap candidate

- Build: `Q-Protocol_FreshCore_A13_WeaponRIDRemap_TEST.zip`
- Status: **test candidate, not canonical**
- Gameplay base: **validated Fresh Core A5**; gameplay primitives unchanged.
- Derived from A12/A11 runtime discovery and a Bond-Hashes audit of all 41 A11 graph RIDs.
- Updated current RIDs:
  - AgencyFocusGun `0198799A3CC4E437`
  - AssassinHandcannon `017D8BD5B237B333`
  - ShotgunStandard `01BD00B144B74AC0`
  - AssaultRiflePirate `0110285AF7A95A01`
  - SocomPistol `01D73DA578C4F423`
  - LightPistolLargeMag `010ABE3F66032326`
  - AssaultRifleNonLethal `016D12D89A0A658E`
  - SMGNonLethal `018C90273080F785`
  - BurstPistol `015E2DA84660F7D9`
  - ServicePistol `01988D661ADF3BCE`
- New current firearm: ShotgunCompact `01833561121578C4`.
- Remapped/new entries start Experimental and are visible in Manual/Auto selectors by default.
- Previous stale RIDs are retained in `[WeaponPreviousRid]`.
- Brick and Vase are classified as Throwable runtime items.
- Only `0142DF24DDF6819F` and `018DCB210A8B048B` remain unnamed from the A11 runtime set.
- ASI SHA-256: `73695e97036f2428c35e678e958f1c6689869af2daf421e1dbc2c6b834e467e6`
- ZIP SHA-256: `a91ab0c4ac7703a0d4f8b854ae7847f4508d5193c877e397a8d51773141b4949`
- GitHub Actions run: `37186162147` (PASS).
- Source build commit: `2f527c358d6b14a3ab82e5b3d3767621ca59fcd2`.

## Fresh Core A12 runtime item catalogue candidate

- Build: `Q-Protocol_FreshCore_A12_RuntimeCatalog_TEST.zip`
- Status: **test candidate, not canonical**
- Gameplay base: **validated Fresh Core A5**.
- Derived surgically from Fresh Core A11; gameplay primitives are unchanged.
- Preserves the user's supplied A11 INI state, including `Auto.Enabled=0` and the complete weapon validation table.
- Adds a separate `RuntimeCatalog` so non-firearm runtime graphs are named without entering `WeaponCatalog`.
- Identified from A11 evidence:
  - MissilePen `01400A15903C9985` — Gadget
  - Laser `01453F3961FC0BB7` — Gadget
  - BlastDevice `015314707AE716BF` — Gadget
  - ShockWave `011B83C48DAC20CA` — Gadget
  - SmokePellets `01BA24E28342EA32` — Gadget
  - Hack `019CF34A2C59C76F` — Gadget
  - Dartgun `01C315FC8C1AEF95` — Gadget
  - GrenadeFlashNPC `017D301CA6D6BF4E` — Grenade
- Runtime Discovery now shows Item / Type / Current level / Identified state / RID.
- Unknown A11 RIDs remain visible as Uncatalogued; no speculative names are added.
- Existing Spawn Weapon test path remains the A5 QueueWeapon mailbox.
- ASI SHA-256: `85b124a59d1c5f354d0ed50e053920624a7cd881b610270627980d43eb07b117`
- ZIP SHA-256: `d37dcebc3e117f727f0fe187f8ecfb8ab9c3a5c4bb43864802594e9be74467b4`
- GitHub Actions run: `37184389495` (PASS).
- Source build commit: `a54b7f216fbdd4f3cd74bf7a31fb3ad98bea5b63`.

## Fresh Core A11 runtime weapon discovery candidate

- Build: `Q-Protocol_FreshCore_A11_RuntimeWeaponDiscovery_TEST.zip`
- Status: **test candidate, not canonical**
- Gameplay base: **validated Fresh Core A5**.
- Retains A10/A9 DX12 Arsenal renderer.
- Adds Q-Pistol `Off` for both Manual and Automatic loadouts.
  - UI `Off` persists as `QPistol=None`;
  - A5 already parses `None` as RID 0, so no new gameplay implementation exists.
- Preserves the user's latest `Validated / Not Working / Experimental` classifications exactly.
- Not Working / Experimental entries are intentionally retained as rediscovery targets.
- Adds `Weapons -> Runtime Discovery`:
  - current loaded ItemEntry/Spawner graph RIDs;
  - uncatalogued RIDs;
  - current-level vs seen-earlier-this-session state;
  - Spawn Weapon through existing A5 QueueWeapon path.
- Runtime discoveries accumulate across level transitions for the current session.
- QProtocol.log writes each newly observed graph as:
  - `DISCOVERY runtime graph RID=XXXXXXXXXXXXXXXX`
- Goal: recover new October RIDs for legacy failures and detect weapons absent from the catalogue.
- ASI SHA-256: `e555bec0dbd22ef201d93bc7cb34f2bdb478bfc5e44f96ca154b4738bf61e4dd`
- ZIP SHA-256: `cfe919f41b413193674096cf2eed58dd92f7c88dffd9ecd48c6689b300dad078`
- GitHub Actions run: `37145362694` (PASS).


## Fresh Core A10 weapon revalidation + UI fix candidate

- Build: `Q-Protocol_FreshCore_A10_WeaponRevalidation_UIFix_TEST.zip`
- Status: **test candidate, not canonical**
- Gameplay base: **validated Fresh Core A5**.
- Retains the working A9 Arsenal overlay architecture.
- Weapon catalogue status is reset to October-only evidence:
  - Validated = post-update Fresh Core success;
  - Not Working = post-update Fresh Core failure;
  - Experimental = legacy/known RID requiring re-validation.
- October-Validated defaults:
  - QPistolSilenced;
  - QPistolUnsilenced;
  - HeavyPistol50Cal;
  - ARMilitary;
  - Taser;
  - MachinePistolHighRecoil;
  - ShotgunSemiAuto;
  - LightPistolNonLethal;
  - AssaultRifleNonLethal;
  - SMGNonLethal.
- Known current failures:
  - AgencyFocusGun;
  - SocomPistol;
  - BurstPistol.
- Ammo UI rebuilt as one row per class with wider numeric fields and no clipped +/- steppers.
- Overlay maximum target size increased to 980x740.
- ASI SHA-256: `85870b04921b1fa92f11aca2188f0f93ea60a0f7c06e228f10f0746435d8e830`
- ZIP SHA-256: `f7a2092aa09a4ed4c37901d0738bce6e346e0cce03e84e25ac23faece609cd69`
- GitHub Actions run: `37144221679` (PASS).


## Fresh Core A9 Arsenal overlay candidate

- Build: `Q-Protocol_FreshCore_A9_ArsenalOverlay_TEST.zip`
- Status: **test candidate, not canonical**
- Gameplay base: **validated Fresh Core A5**.
- Renderer discovery:
  - no Kiero;
  - no late-only DXGI factory dependence;
  - temporary D3D12/DXGI probe objects provide shared runtime method addresses;
  - MinHook intercepts Present, ResizeBuffers and ExecuteCommandLists globally;
  - first real DIRECT game queue is captured;
  - ImGui initializes only on a same-process/same-device game swapchain.
- Adds full Loadout / Weapons / Hotkeys UI.
- Weapons tab:
  - search;
  - role;
  - RID;
  - editable Status = Validated / Not Working / Experimental;
  - one gameplay action: Spawn Weapon.
- Spawn Weapon crosses to the A5 WorkerThread through an atomic RID mailbox and calls existing QueueWeapon().
- Known prior failures are initialized as Not Working:
  - AgencyFocusGun;
  - SocomPistol;
  - BurstPistol.
- ASI SHA-256: `9ef3bedec76cfe7dd499288092244a7e87ff26b30bbe2d0b17b9b1227401fa12`
- ZIP SHA-256: `223781380f2bc5d9498deaacda0fe631e3a35b24269e00cb88b40f04149f66e4`
- GitHub Actions run: `37140263601` (PASS).


## Fresh Core A8 direct DXGI renderer candidate

- Build: `Q-Protocol_FreshCore_A8_DirectDXGI_Renderer_TEST.zip`
- Status: **test candidate, not canonical**
- Gameplay base: **A5**, verified by `docs/A5_A7B_GAMEPLAY_AUDIT.md`.
- A8 removes Kiero from the overlay path.
- It hooks DXGI factory swapchain creation directly, captures the game's real D3D12 command queue, then hooks the real Present/ResizeBuffers path.
- First A8 UI is intentionally renderer-only: a compact in-game status panel.
- Full Loadout / Weapons / Hotkeys UI returns only after this renderer is validated.
- A5 gameplay remains fail-open if the renderer fails.
- ASI SHA-256: `70418bf41a06340c603cc003fcfef952b7c2682f45f8da5eeb511b70dca35702`
- ZIP SHA-256: `8091800624f097f20c3818269a542b9db4e3487ae2b43b8663c67649b596baec`
- GitHub Actions run: `37134257650` (PASS).


## Fresh Core A7B fail-open DX12 overlay candidate

- Build: `Q-Protocol_FreshCore_A7B_DX12_FailOpen_TEST.zip`
- Status: **test candidate, not canonical**
- Base: **validated Fresh Core A5 gameplay core**.
- Keeps the true in-game DX12 / Dear ImGui approach.
- Fixes A7's critical fail-open issue:
  - manual hotkeys are blocked only after ImGui is genuinely ready and visible;
  - renderer failure never disables F1-F12.
- Adds per-backbuffer DX12 fences before reusing command allocators.
- Waits overlay GPU work before releasing DX12 resources.
- Captures the first DIRECT command queue, then retires the high-frequency ExecuteCommandLists hook.
- Adds explicit overlay stage diagnostics to QProtocol.log.
- Full role/validation firearm catalogue from A7 is retained.
- ASI SHA-256: `0643f137f81bb4e549ee7af7dd4e71f12e41f30bb4b80eb42795292539183744`
- ZIP SHA-256: `6638a0464b2030781fe974e05897e4151d0bbdd2bd6382f63908765b4e1eb1c3`
- GitHub Actions run: `37071521536` (PASS).

## Fresh Core A7 REJECTED

- A7 is **REJECTED** after user report: "ne marche plus".
- Do not use A7 as a base.
- Primary architectural faults:
  - logical overlay visibility could suppress gameplay before renderer readiness;
  - DX12 command allocator reuse had no explicit fence synchronization.
- A5 remains the gameplay canonical base.

## Fresh Core A7 DX12 ImGui overlay + firearm catalog candidate

- Build: `Q-Protocol_FreshCore_A7_DX12_ImGui_WeaponCatalog_TEST.zip`
- Status: **REJECTED**
- Historical failed candidate only.
- Retired the visible Win32 A6/A6B configuration window.
- Uses a true in-game DX12 Dear ImGui overlay hooked through the game's swap chain.
- Insert remains the overlay toggle.
- Adds Loadout / Weapons / Hotkeys tabs.
- Full known firearm catalogue is retained and classified with:
  - `[WeaponRole]` = QPistol / OneHanded / TwoHanded;
  - `[WeaponValidation]` = Validated / Experimental.
- Loadout selectors show validated weapons by default; experimental entries are opt-in.
- A7 does **not** alter GiveWeapon/AddAmmo gameplay primitives.
- A6B log proves AUTO queues OneHanded correctly; observed failures come from source graph resolution for specific experimental RIDs.
- ASI SHA-256: `7cd5e56a03bdffecb9ce894661ff848459ffb56453810aeb8b7c0e4eaa96c096`
- ZIP SHA-256: `94f4d624f1f2e0438639bf50b607d9bfb3571492389a7472e00e3cfeee1b6b3c`
- GitHub Actions run: `37063281447` (PASS).


> **Primary source of truth.**
> Read this file first when resuming Q Protocol in a new conversation.
> If older README/history notes conflict with this file, this file wins.

## Fresh Core A6B clean overlay test candidate

- Build: `Q-Protocol_FreshCore_A6B_CleanOverlay_TEST.zip`
- Status: **test candidate, not canonical**
- Base: **validated Fresh Core A5**.
- Replaces the cluttered A6 layout with two compact panels: Manual and Automatic.
- F2 is fixed to ManualAmmo and F3 to ManualLoadout.
- Removes visible Profile selectors and debug-only runtime clutter.
- Keeps Insert, Save, Reload, Defaults, player-ready status, Manual editors and AUTO editors.
- A5 gameplay primitives are unchanged.
- ASI SHA-256: `27968278487005b5e525bea73839b9bdcdecdbdf25071e150926325998a5b70f`
- ZIP SHA-256: `49b12a69c06af46e9878a38b8dc3058fd81315e48e890364e4f77994e55e8d90`
- GitHub Actions run: `37042477876` (PASS).

## Fresh Core A6 Insert overlay test candidate

- Build: `Q-Protocol_FreshCore_A6_InsertOverlay_TEST.zip`
- Status: **test candidate, not canonical**
- Base: **validated Fresh Core A5**.
- Adds a renderer-independent native Win32 overlay toggled by Insert.
- Overlay is an INI frontend only; A5 gameplay primitives are unchanged.
- Editable in A6:
  - AUTO Enabled;
  - F2 Profile Manual/Auto;
  - F3 Profile Manual/Auto;
  - ManualLoadout + ManualAmmo;
  - AutoLoadout + AutoAmmo;
  - Save / Reload / Reset Defaults;
  - runtime READY/AUTO/queue/Q-Pistol status.
- `Profile=` is now functional for F2/F3.
- F1-F12 are suppressed while the overlay is visible.
- ASI SHA-256: `9a980b70bdaceb6b1b8c4f8874892c2ff36aded3594e44ad82e9e8dc1a134a4a`
- ZIP SHA-256: `fc12b734426e03c19cc2e3cb7a0ad8d28f31a33afe595892ad2bb0d425118dc2`
- GitHub Actions run: `37014654545` (PASS).

## Fresh Core A5 validated canonical base

- Build: `Q-Protocol_FreshCore_A5_AUTO_SharedPrimitives_TEST.zip`
- Status: **VALIDATED / current canonical base**
- User validation: **PASS on 2026-10-02**.
- Base: **validated Fresh Core A4**.
- AUTO now uses the exact same primitives as manual:
  - `QueueLoadout(AutoLoadout)` -> shared GiveWeapon queue;
  - `QueueAmmoProfile(AutoAmmo)` -> shared native AddAmmo event 0x1DE.
- No duplicate AUTO weapon engine or AUTO ammo writer exists.
- AUTO is configurable with `[Auto] Enabled`, `[AutoLoadout]` and `[AutoAmmo]`.
- AUTO fires once per READY cycle and does not re-arm on same-player loadout pointer refreshes caused by GiveWeapon.
- F1-F12 manual behavior is preserved.
- Overlay remains inactive.
- ASI SHA-256: `ca7c2700601524148bf85766860007e4b35b059debe591aea4ef3ae378329642`
- ZIP SHA-256: `7bb75fd1c351cc6e833b6da17e1e3f001e34b5df750b28d3bee3f606d06fb21b`
- GitHub Actions run: `37003612379` (PASS).

## Fresh Core A4 validated base

- Build: `Q-Protocol_FreshCore_A4_F2_NativeAddAmmo_TEST.zip`
- Status: **VALIDATED / current canonical base**
- User feedback: **positive / accepted on 2026-10-02**
- Base: **validated Fresh Core A3D**.
- Adds only F2 manual reserve-ammo refill through the audited October gameplay primitive `AddFirearmAmmunitionToPlayer`.
- Does **not** resurrect the rejected U80 low-level 24-byte `SetFirearmAmmo` path.
- Native AddAmmo mapping:
  - owner: `*(EXE+0x064576E0)`
  - lock: `owner+0x238E0`
  - staging/input vector: `owner+0x20B70`
  - input pool/context: `owner+0x20AD0`
  - 12-byte insert helper: `EXE+0x00116170`
  - publish helper: `EXE+0x012A8FC0`
  - event: `0x1DE`
- Input record: `{ uint32 playerId, uint32 amount, uint32 firearmClass }`.
- Confirmed classes only: 0 Q-Pistol, 1 SMG/MachinePistol, 2 AR, 5 Shotgun, 6 Sniper/Marksman, 7 HeavyPistol50Cal.
- F2 uses `[ManualAmmo]` and quantities are additive reserve ammo.
- F1/F3/F4/F5-F12 are preserved from A3D.
- AUTO and overlay remain inactive.
- ASI SHA-256: `84ad44faf7f024dc2430803591d17e99ec4c7ffda1a6cdbd64da4dbce0ca2ac4`
- ZIP SHA-256: `a4f0a912c315036da30070e5058fe3c6504a27a3f4f726cd4a340798ec741ecf`
- GitHub Actions run: `37002460495` (PASS).

## Fresh Core A3D validated base

- Build: `Q-Protocol_FreshCore_A3D_TypedLoadout_500msDelay_TEST.zip`
- Status: **VALIDATED / current canonical base**
- User validation: **PASS on 2026-10-02**.
- Base: validated Fresh Core A2.
- A3D adds one shared 500 ms stabilization delay after each GiveWeapon completion before the next queued weapon begins.
- Typed F3 loadout works with exactly:
  - QPistol
  - OneHanded
  - TwoHanded
- F1/F4/F5-F12 remain working.
- ASI SHA-256: `8294f03808fc061faa416cb023c5441d65fdeb4d241ae752e6c3e11fb16a42df`
- ZIP SHA-256: `7a06931d2d47593b00a0ae45d9be20c8ffe9c4006d28cfb09c772680a95c15c6`

## Fresh Core A3C rejected

- Build: `Q-Protocol_FreshCore_A3C_TypedLoadout_QueuePreserve_TEST.zip`
- Status: **REJECTED**
- Result: still only Q-Pistol retained.
- Log proved:
  - all three roles queued;
  - all three GiveWeapon cycles reached COMPLETE;
  - donor restored after each.
- Therefore the remaining issue is post-spawn loadout stabilization, not queue preservation.

## Fresh Core A3B rejected

- Build: `Q-Protocol_FreshCore_A3B_TypedManualLoadout_F3_TEST.zip`
- Status: **REJECTED**
- Result: F3 gave only the Q-Pistol.
- Cause identified in fresh-core logic: the remaining OneHanded and TwoHanded requests were cleared after the first loadout pointer refresh.
- A2 remains canonical until A3C is validated.

## Fresh Core A3 rejected

- Build: `Q-Protocol_FreshCore_A3_ManualLoadout_F3_TEST.zip`
- Status: **REJECTED BEFORE VALIDATION**
- Reason: wrong loadout model. It treated the player loadout as an arbitrary 8-weapon list.
- Correct game model is exactly three typed roles:
  - Q-Pistol: one configured Q-Pistol variant;
  - One-Handed: one one-handed firearm;
  - Two-Handed: one two-handed firearm.
- A3 must never become a base. Fresh Core A2 remains canonical until corrected A3B is validated.

## Fresh Core A2 validated base

- Build: `Q-Protocol_FreshCore_A2_GiveWeapon_F4-F12_TEST.zip`
- Status: **VALIDATED / current fresh-core canonical base**
- Inherits:
  - A1 bootstrap;
  - shared ResolvePlayer();
  - F1 License To Kill, already validated.
- Adds:
  - one shared GiveWeapon() path;
  - one small shared weapon queue;
  - F4 Q-Pistol swap using GiveWeapon();
  - F5-F12 configurable weapon slots using GiveWeapon();
  - one minimal gameplay-thread hook whose only job is the native Spawn(spawner) call.
- F2, F3, AUTO and overlay remain intentionally inactive.
- ASI SHA-256: `b6ff854776439245061d4ad2b1c03ab16b2612a313407bd7876e6a847a9c0a3d`
- ZIP SHA-256: `6f8eac37caa8fab850b4d0d36001aec6735eddbcddf126cb8395685e8b0a181e`
- Validation result: PASS.
- User confirmed:
  - game remains stable in playable mission;
  - F1 still works;
  - F4 Q-Pistol swap works;
  - F5-F12 configured weapons work.
- This validates the new shared GiveWeapon() architecture and the minimal gameplay-thread spawn hook.

## Fresh Core A1 test candidate

- Build: `Q-Protocol_FreshCore_A1_ResolvePlayer_LTK_TEST.zip`
- Status: **partially validated**
- Scope:
  - fresh ASI bootstrap;
  - clean launch log;
  - October executable validation;
  - shared `ResolvePlayer()`;
  - F1 License To Kill toggle.
- F2-F12, AUTO, weapons, ammo and overlay are intentionally inactive in A1.
- ASI SHA-256: `153e65273f6a9c7b6b1dc351897aa8a1f9c8138dc96428c06bb1a299ee56cf68`
- ZIP SHA-256: `613fec2ce3c3dda6abac604431fede32fa626cf98c425fff48ff2e3bd62c96fc`
- LTK validation: PASS (user confirmed on 2026-10-02).
- ResolvePlayer runtime validation: still to be confirmed independently from log/player-dependent actions.
- Next: add one shared GiveWeapon() implementation, then F4 swap + F5-F12 slots.

## Current status

- Historical behavioral reference: **U74** on the pre-October-2026 executable.
- Current game executable: October 2026 update.
- Current post-update canonical build: **Fresh Core A5**.
- A5 validates:
  - clean ASI bootstrap;
  - shared ResolvePlayer();
  - F1 License To Kill;
  - F2 native AddAmmo;
  - one shared GiveWeapon() path;
  - F3 typed three-role ManualLoadout;
  - 500 ms inter-weapon stabilization;
  - F4 Q-Pistol swap;
  - F5-F12 configured weapon slots;
  - AUTO using the same shared GiveWeapon/AddAmmo primitives;
  - configurable AutoLoadout + AutoAmmo;
  - one-shot AUTO behavior per READY cycle;
  - minimal gameplay-thread native spawn/ammo dispatch hook.
- Current test candidate: **Fresh Core A11**, adding Q-Pistol Off and runtime RID discovery while preserving A5 gameplay.
- U80, U81, U81B, U82, U82A, U83, U84 and U85 are rejected compatibility experiments.
- Never use U80-U85 as a new base.
- Gadget support is removed from Q Protocol and must not be reintroduced.
- Active repository surface has been cleaned; gadget-era material is archived under `docs/archive/`.

## Default controls

These defaults are now authoritative:

| Key | Default action |
|---|---|
| F1 | License To Kill ON/OFF |
| F2 | Add/refill ammo |
| F3 | Apply manual weapon loadout |
| F4 | Swap Q-Pistol mode |
| F5 | Weapon slot 1 |
| F6 | Weapon slot 2 |
| F7 | Weapon slot 3 |
| F8 | Weapon slot 4 |
| F9 | Weapon slot 5 |
| F10 | Weapon slot 6 |
| F11 | Weapon slot 7 |
| F12 | Weapon slot 8 |

## Overlay plan

Q Protocol will use an in-game overlay inspired by the clean Saboteur/Postal plan.

### Overlay key

- Default overlay toggle: **Insert**
- Overlay key is independent from F1-F12 so no gameplay slot is consumed.

### Slot model

Every F1-F12 key is represented as a generic configurable slot:

```text
Key -> Action -> contextual parameters
```

The default mapping is the table above, but the overlay may reassign any slot later without recompiling the ASI.

Supported action categories for the new core:

```text
None
LicenseToKill
Ammo
ManualLoadout
SwapQPistol
Weapon
```

Only parameters relevant to the selected action should be shown.

Examples:

- `LicenseToKill`: no extra parameter.
- `Ammo`: choose Manual/Auto ammo profile or explicit profile.
- `ManualLoadout`: choose configured loadout profile.
- `SwapQPistol`: choose the two Q-Pistol variants/modes.
- `Weapon`: choose one weapon alias/RID.

### Overlay controls

The overlay must provide:

- **Manual profile editor** -> choose ManualLoadout weapons and ManualAmmo quantities
- **AUTO profile editor** -> choose AutoLoadout weapons and AutoAmmo quantities
- **Save** -> write current settings to `QProtocol.ini`
- **Reload** -> reload `QProtocol.ini` from disk
- **Reset Defaults** -> restore the authoritative F1-F12 defaults and profile defaults
- current player-ready state
- current AUTO state
- current action assigned to each key

No second configuration system should exist outside the INI.

## Minimal gameplay core

The new ASI should expose only a small set of shared primitives:

```text
ResolvePlayer()
ToggleLicenseToKill()
AddAmmo(player, profile)
ApplyWeaponLoadout(player, profile)
SwapQPistol(player)
GiveWeapon(player, weapon)
```

### Rules

- F1 calls `ToggleLicenseToKill()`.
- F2 calls `AddAmmo(player, ManualAmmo)`.
- F3 calls `ApplyWeaponLoadout(player, ManualLoadout)`.
- F4 calls `SwapQPistol(player)`.
- F5-F12 call `GiveWeapon(player, configuredWeapon)`.
- All player-dependent actions first use the same `ResolvePlayer()`.
- No separate manual/AUTO implementation of the same gameplay primitive.
- A tiny weapon queue/busy flag is allowed only if the native spawner is asynchronous.

## Manual and AUTO profiles

Manual and AUTO are two configurable data profiles using the same gameplay code.

### Manual profile

The game loadout is exactly three typed weapon roles:

```text
QPistol   = one Q-Pistol variant
OneHanded = one one-handed firearm
TwoHanded = one two-handed firearm
```

The user chooses those three ManualLoadout values plus the reserve-ammo quantities in `ManualAmmo`.

Default behavior:

```text
F2 -> AddAmmo(player, ManualAmmo)
F3 -> ApplyWeaponLoadout(player, ManualLoadout)
```

### AUTO profile

AUTO uses the exact same three typed roles:

```text
QPistol
OneHanded
TwoHanded
```

The user chooses those three AutoLoadout values independently plus the reserve-ammo quantities in `AutoAmmo`.

AUTO remains conceptually simple:

```text
player = ResolvePlayer()

if no player:
    AutoDone = false
    return

if player changed:
    AutoDone = false

if not AutoDone:
    ApplyWeaponLoadout(player, AutoLoadout)
    AddAmmo(player, AutoAmmo)
    AutoDone = true
```

Manual and AUTO call the **same** `ApplyWeaponLoadout()`, `GiveWeapon()` and `AddAmmo()` implementations. Only weapon selections and ammo quantities differ.

AUTO does not own a separate state machine for weapons or ammo.

## Q-Pistol rule

F4 is specifically the Q-Pistol swap/toggle action.

The new implementation should prefer one simple `SwapQPistol()` path that switches between the configured Q-Pistol variants.

Do not resurrect the old special Q-Pistol package state machine.

## Features to keep

- F1 License To Kill toggle
- F2 ammo
- F3 manual weapon loadout
- F4 Q-Pistol swap
- F5-F12 configurable weapon slots
- AUTO using the same manual primitives with AUTO values
- INI persistence
- overlay with Save / Reload / Reset Defaults
- clean log
- safe player availability detection

## Features to remove / never reintroduce

- gadget code
- gadget remappers/scanners/producer hooks
- F2 gadget action
- gadget AUTO state
- duplicate manual/AUTO weapon implementations
- duplicate manual/AUTO ammo implementations
- multiple player readiness lanes
- old F4 package state machine
- old Q-Pistol recovery state machine
- historical cumulative state machines copied only for compatibility
- heavy runtime scans unless a current native primitive absolutely requires one

## Primitive audit status

The October-2026 primitive audit is now complete enough to start fresh source implementation.

See `docs/PRIMITIVE_AUDIT_OCT2026.md`.

Locked results:

- `ResolvePlayer()`: current resolver/registry/playerId path mapped.
- `ToggleLicenseToKill()`: current DL-based site mapped and gameplay-validated.
- `GiveWeapon()`: generic pair-clone + current native trigger mapped and gameplay-validated.
- `AddAmmo()`: current native `AddFirearmAmmunitionToPlayer` event path mapped.
- `ApplyWeaponLoadout()`: thin shared caller of `GiveWeapon()`.
- `SwapQPistol()`: thin shared caller of `GiveWeapon()`.

## Implementation rule

The next implementation must be a **fresh minimal core**.

Use U74 only as a behavioral/reference library to identify native primitives.

Do not continue patching U80-U85.

Before the next numbered build:

1. map `ResolvePlayer()` to the October-2026 executable;
2. map `ToggleLicenseToKill()`;
3. map the native weapon primitive needed by `GiveWeapon()`;
4. map the current ammo primitive needed by `AddAmmo()`;
5. determine the smallest safe `SwapQPistol()`;
6. implement `ApplyWeaponLoadout()` only as a thin caller of `GiveWeapon()`;
7. implement AUTO only as a caller of the same manual primitives;
8. add the overlay/config layer only after the gameplay primitives are stable.

## Documentation discipline

After every meaningful test or accepted/rejected build update this file with:

- current canonical/reference base;
- latest verdict;
- next exact step.

Detailed archaeology stays in `docs/HISTORY.md` and `docs/archive/`.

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