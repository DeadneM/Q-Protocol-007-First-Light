<p align="center">
  <img src="assets/ChatGPT%20Image%2018%20sept.%202026,%2018_57_16.png" alt="Q Protocol banner" width="100%">
</p>

<p align="center">
  <img src="docs/images/banner.webp" alt="Q Protocol - 007 First Light" width="100%">
</p>

# Q Protocol — 007 First Light

**v0.9.10 stable**: maintainer-accepted1.4.1 beta.1 for Steam27382578. See [release notes](packaging/RELEASE_NOTES_V0.9.10.md). Version metadata only changes from the tested candidate; gameplay, menu, bindings and INI are preserved. Experimental discovery/lab status and remaining TODO are retained.

Q Protocol is an unofficial PC gameplay patch for **007 First Light** built around a small set of game-native actions and a configurable in-game overlay.

**Previous stable baseline: v0.9.8**, promoted from the maintainer-validated
[beta.4](docs/V098_BETA4_AUTO_ARRIVAL.md) for Steam build 26430236. It preserves
instant manual delivery, repairs first-arrival AUTO and retains the startup/menu
correction. See [stable release notes](packaging/RELEASE_NOTES_V0.9.8.md) and
[`PROJECT_STATE.md`](PROJECT_STATE.md) for publication status.

> [!IMPORTANT]
> **Read [`PROJECT_STATE.md`](PROJECT_STATE.md) first.** It is the authoritative current state.

## Current state

**Q Protocol v0.9.10 is the current stable public release**, promoted from the accepted game1.4.1 beta.1 on16 December2026 via [PR11](https://github.com/DeadneM/Q-Protocol-007-First-Light/pull/11).

[Download v0.9.10](https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/download/v0.9.10/Q-Protocol_v0.9.10.zip) | [Release notes](packaging/RELEASE_NOTES_V0.9.10.md) | [Successful main release build](https://github.com/DeadneM/Q-Protocol-007-First-Light/actions/runs/49841536071)

- Game1.4.1.0 / Steam27382578, exact EXE compatibility retained.
- Accepted native player/manual/AUTO delivery, silenced Q-Pistol and per-backbuffer menu rendering preserved.
- Source/config/updater/test equivalence to beta.1 verified, except version/build metadata.
- Stable updater offers build54 with beta OFF; existing settings and personal INI/bindings remain authoritative.
- ZIP root contains only dxgi.dll and QProtocol.asi. Discovery candidates/lab methods retain experimental status; remaining work stays in the cumulative TODO.

Public ZIP/manifest and real updater checks passed. This publication does not install or launch the game; live-game acceptance belongs to the beta.

### Previous stable snapshot — v0.9.9

**Q Protocol v0.9.9 was the previous stable public release**, promoted from the maintainer-accepted beta.7 on 14 December 2026 via [PR10](https://github.com/DeadneM/Q-Protocol-007-First-Light/pull/10).

[Download v0.9.9](https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/download/v0.9.9/Q-Protocol_v0.9.9.zip) | [Release notes](packaging/RELEASE_NOTES_V0.9.9.md) | [Successful main release build](https://github.com/DeadneM/Q-Protocol-007-First-Light/actions/runs/49285467913)

- Game1.4.0.0 / Steam27297822, exact EXE compatibility retained.
- Accepted native weapon/AUTO delivery and per-backbuffer menu rendering preserved.
- Runtime Discovery and its 18 resource-backed candidates remain experimental, with current-level availability. No blanket weapon/lab validation or golden-SMG label is inferred.
- Stable updater offers build52 with beta OFF; existing settings and personal INI/bindings remain authoritative.
- ZIP root contains only dxgi.dll and QProtocol.asi. Remaining work stays in the cumulative TODO.

The stable rebuild changes only version/build metadata over the accepted beta.7; full production/config/updater/test equivalence and CI/package/updater checks passed. This publication does not install or launch the game.

### Previous stable snapshot — v0.9.8

**Q Protocol v0.9.8** was the previous stable public release, promoted from the
maintainer-accepted beta.4 on 6 November 2026 through
[PR #9](https://github.com/DeadneM/Q-Protocol-007-First-Light/pull/9).

[Download v0.9.8](https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/download/v0.9.8/Q-Protocol_v0.9.8.zip)
| [Release notes](packaging/RELEASE_NOTES_V0.9.8.md)
| [Successful Windows release build](https://github.com/DeadneM/Q-Protocol-007-First-Light/actions/runs/42218876965)

- Compatible native core for Steam build 26430236 (game 1.3.2.0), with PE/native-map
  compatibility checks retained. v0.9.7 remains available for the previous EXE.
- Instant manual weapon delivery, receipt-based F4 alternation and repaired first
  AUTO arrival. The final accepted beta.4 log confirms all 12 AUTO weapon receipts
  across four sessions, including one after a positive death observation.
- Startup/menu GPU initialization is deferred until the menu is requested.
- In-menu updater: startup check ON, beta builds OFF by default, manual Check now,
  confirmed Update on exit and cancellation. Existing explicit settings are kept.
- Only newer compatible releases are offered. Download hashes and binary layout
  are checked, loaded binaries are replaced after exit and backups are retained.
- Clearer responsive menu with accessible Save / Reload / Defaults.
- A26 authoritative DX12 queue capture, A27 bounded x64 graph scanner and A24
  request guards; existing native gameplay, F1-F12 and AUTO preserved.

**ZIP: only `dxgi.dll` and `QProtocol.asi` at root.** README, configuration source
and release history remain on GitHub. The ASI embeds default settings and the
updater helper. A missing INI is created; an existing personal INI is preserved.

Install with the game closed after backing up the two mod binaries and INI.
Extract beside `Retail/007FirstLight.exe`. Beta.4 users can instead choose
**Updates > Check now > Update on exit**, then close normally after staging.
The actual post-exit installation cycle still awaits runtime confirmation;
transaction fixtures and published discovery/download checks passed separately.
The other configuration's GPU DEVICE_LOST incident remains open.

Previous v0.9.7, v0.9.6 and beta/test releases are retained for history and compatible
rollback. See [A28 notebook](docs/A28_NOV2026_NATIVE_REMAP.md),
[A29 notebook](docs/A29_UPDATER_AND_MENU.md) and [history](docs/HISTORY.md).

## Native DXGI and package history

Starting with **A25 cumulative ZIPs**, future Q Protocol builds include our custom game-local `dxgi.dll` proxy **by default**. A25-A28 packages contained four root files. The user-approved A29 policy above supersedes that layout for future packages. The DXGI proxy loads the ASI and forwards Windows DXGI calls to System32. Back up any existing `dxgi.dll` (including ReShade/Special K) before installing.

This policy is recorded in [DXGI_PACKAGING_POLICY.md](docs/DXGI_PACKAGING_POLICY.md). **v0.9.6** is the first numbered public release to use this four-file layout. The earlier v0.9.5 archive is preserved for rollback.

## Default controls

| Key | Default action |
|---|---|
| F1 | License To Kill ON/OFF |
| F2 | Ammo + |
| F3 | Manual weapon loadout |
| F4 | Q-Pistol swap |
| F5-F12 | Configurable weapon slots |

## Overlay

Default overlay key: **Insert**, remappable from the **Hotkeys** tab and stored in
`[Overlay] ToggleKey`.

Current hotkey behavior is deliberately simple:

- F1 = License To Kill
- F2 = Manual ammo
- F3 = Manual loadout
- F4 = Q-Pistol swap
- F5-F12 = weapon slots whose weapon aliases are read from the INI

The `Action=` entries in the INI currently document those fixed semantics.
**Generic F1-F12 Key -> Action reassignment is not implemented yet.**

The overlay currently provides:

- Manual and Automatic loadout/ammo editors
- Weapons tab with configurable Weapon 1-8 slots for F5-F12
- F1 now toggles the actual native License To Kill state at press time
- Debug tab with weapon catalogue status editing, Spawn Weapon testing and runtime discovery
- Experimental weapon visibility toggle
- overlay-key capture/remapping
- Save / Reload / Reset Defaults
- player-ready state

Settings persist in [`config/QProtocol.ini`](config/QProtocol.ini).

See [`docs/OVERLAY_PLAN.md`](docs/OVERLAY_PLAN.md).

## Minimal core

```text
ResolvePlayer()
ToggleLicenseToKill()
AddAmmo(player, profile)
ApplyWeaponLoadout(player, profile)
SwapQPistol(player)
GiveWeapon(player, weapon)
```

Manual and AUTO share these exact primitives.

### Manual and AUTO profiles

Both profiles are editable independently in the overlay and INI.

**Manual**
- choose one Q-Pistol variant;
- choose one one-handed firearm;
- choose one two-handed firearm;
- choose the ammo quantities used by F2.

**AUTO**
- choose the same three typed weapon roles independently;
- choose the automatic ammo quantities.

F5-F12 remain standalone weapon hotkeys. They are not extra loadout slots.

```text
player available
    -> ApplyWeaponLoadout(player, AutoLoadout)
    -> AddAmmo(player, AutoAmmo)
    -> AutoDone = true
```

If the player disappears or changes, `AutoDone` resets.

AUTO is a trigger/profile selection layer, not a second gameplay implementation.

## Repository

- [`PROJECT_STATE.md`](PROJECT_STATE.md) — authoritative project state.
- [`docs/STATUS.md`](docs/STATUS.md) — concise technical status.
- [`packaging/RELEASE_NOTES_A25.md`](packaging/RELEASE_NOTES_A25.md) — v0.9.6 cumulative release notes.
- [`packaging/RELEASE_NOTES_A24.md`](packaging/RELEASE_NOTES_A24.md) — v0.9.5 release notes.
- [`docs/OVERLAY_PLAN.md`](docs/OVERLAY_PLAN.md) — overlay and input architecture.
- [`config/QProtocol.ini`](config/QProtocol.ini) — target configuration.
- [`docs/HISTORY.md`](docs/HISTORY.md) — historical notebook.
- [`docs/archive/`](docs/archive/) — retired gadget-era research.

## Development rules

- Keep the core small.
- Manual and AUTO share gameplay primitives.
- No gadget code.
- No duplicate manual/AUTO state machines.
- Map native functions by full semantic evidence, not guessed RVA deltas.
- Do not build another numbered compatibility release until the required primitives are understood.

## Experimental builds

[v0.9.8-beta.4 first AUTO completion test](docs/V098_BETA4_AUTO_ARRIVAL.md)
— [Download checked TEST ZIP](https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/download/v0.9.8-beta.4/Q-Protocol_v0.9.8-beta.4.zip).
Validated by the maintainer and promoted to stable v0.9.8. This beta link remains
available for the technical record; use the current stable download above.

[v0.9.8-beta.3 instant pickup and confirmed F4 test](docs/V098_BETA3_INSTANT_PICKUP.md)

6 November checkpoint: manual instant pickup accepted in the reported trials;
13 F4 and six F3 inventory receipts confirmed. First AUTO arrival failed and
required F3; a subsequent AUTO confirmed all three weapons. See the notebook
for the remaining lifecycle and ammunition checks.

[v0.9.8-beta.2 startup correction and acceptance sequence](docs/V098_BETA2_STARTUP.md)

[v0.9.8-beta.1 rejected candidate and startup crash record](docs/V098_BETA_DELIVERY.md)

[A38 rejected test and investigation record](docs/A38_NOV5_REMAP.md)

[A37 test and gameplay checklist](docs/A37_WEAPON_CADENCE.md)

## Disclaimer

Q Protocol is an unofficial community modification and is not affiliated with or endorsed by the game publisher, developer, or rights holders.

## v0.9.11-beta.1 — controller capture candidate (2026-12-16)

Base: v0.9.10/build54, accepted main1378607. Goal: assign controller actions as directly as keyboard shortcuts. In Experimental, click Assign, release all buttons, press/release one for a simple binding, or hold one and press a second for a chord. Capture lasts15s, can be cancelled, suppresses all mod controller actions while active, waits for neutral input and saves/enables bindings after success. Clear removes only that action. Advanced selection remains available. New settings auto-detect a connected XInput slot; existing explicitly selected legacy slots are preserved, with an opt-in automatic checkbox. No generated INI shipped or personal file changed.

Candidate55 is EXPERIMENTAL / implemented, full Windows CI and physical 8BitDo test pending. Scope guard compares all native/gameplay/AUTO/renderer/updater/defaults to accepted v0.9.10; only experimental controls/UI, version and tests may differ. The accepted action-edge machine is unchanged. No claim of native HID/DirectInput support: the current reader still requires an XInput device visible inside the game. External XInput absence does not establish in-game Steam Input behavior. Existing experimental ground/drop/weapon IDs remain experimental.

Success test: Assign ammo using a real button, observe the displayed assignment and save; close menu and trigger once per press. Repeat with a held modifier plus button, then menu toggle, restart persistence and unplug/reconnect with held input (no automatic action). Check F1-F12, AUTO and menu rendering remain intact. No installation/launch or stable promotion is part of preparation. Rollback: existing v0.9.10 binaries; old INI keys/values retained unless explicitly reassigned.
## 2026-12-16 — v0.9.11-beta.1 built and published

CONSTRUIT / CONTROLE / EXPERIMENTAL, physical8BitDo validation pending. Frozen source955f0ae8f857ba419c5b9af3253876800a66f12f, complete Windows CI49903255126 (31 successful steps), publication49903742891 successful. Capture/edge tests, actual menu/bootstrap settings roundtrip (including automatic new slots and legacy explicit slot preservation), all accepted native/AUTO/gameplay/source/render/updater checks passed. Scope guard retains all accepted gameplay/ASM/native defaults and the original action-edge state machine. Publication-source production diff is empty.

Public tag targets frozen source exactly; prerelease/non-draft. Downloaded ZIP655787 bytes, SHA82259b5c870604a0264650da18ae711fac38b20054749c42604f6db11eef2847; only dxgi.dll138240 bytes and QProtocol.asi1164288 bytes at root, both AMD64 and exact manifest hashes. Exact EXE11825f3ef0821c8d527968caf129c7527c3e6f18c13aabd487df387678860e9e retained. Latest stable remains v0.9.10. No install, game launch, personal INI write or physical controller success claimed.

Test Assign then press/release a button, and hold-first/press-second for a chord; verify actual action with menu closed, restart persistence and reconnect safety. Existing keyboard/AUTO/menu checks remain separate. If in-game XInput indicator stays disconnected, investigate device transport before claiming this UI change fixes recognition. Ground/drop and experimental IDs remain unchanged. Evidence: evidence/dec2026/v0.9.11-beta.1-package-verification.json.

Direct ZIP: https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/download/v0.9.11-beta.1/Q-Protocol_v0.9.11-beta.1.zip
## v0.9.11-beta.2 — unified Controls presentation candidate

User has not tested controller beta.1 yet and requests readable keyboard/controller bindings side by side. Functional accepted base remains v0.9.10; this UI candidate keeps beta.1 input capture/polling unchanged. Controls now uses one Action / Keyboard / Controller table: menu toggle, F1-F4 actions and Weapon1-8/F5-F12. Click current controller binding or Assign to capture, X to clear. Connection status and capture/cancel feedback are visible above the table; slot/enable/manual assignment options remain under Advanced controller settings. Ground/drop and their controller binding rows stay in Experimental. Keyboard menu-key capture remains available and cancels competing controller capture; no new keyboard remapping semantics claimed.

Goal: see both bindings beside each action without searching another tab. Success: readable table at640x480/900x720/1280x900, assign/clear/cancel with unchanged key actions and controller save behavior. Actual physical8BitDo test remains pending. Build56 is EXPERIMENTAL, not installed. Native delivery/AUTO/renderer/updater/default INI and ground/drop logic are unchanged; source scope guard protects them. CPU menu smoke exercises the actual three-column table at all viewports. No stable promotion or personal settings write.
## v0.9.11-beta.2 — built, checked and published

CONSTRUIT / CONTROLE / EXPERIMENTAL, in-game readability and physical controller trial pending. Frozen sourced2dffa87d97e2ac9b6a5be6cfcb518ebda1383a8, full Windows CI50484052434 passed31 steps, publication50484253812 succeeded. Actual Controls table tested at640x480/900x720/1280x900 with three columns and all13 action rows, alongside existing menu/bootstrap and input/native/AUTO/render/updater checks. Presentation-only scope compared to beta.1 protects input polling/capture and ground/drop logic. No controller runtime acceptance inferred.

Downloaded public ZIP657019 bytes, SHA78dd9bf6f45b8cd47c132f0eb4892f8ae40d26de780eb5bbd8dc725a5748f5e1; exact root dxgi.dll/QProtocol.asi sizes/hashes and AMD64 headers verified against manifest. No INI/README or wrapper folder shipped. No installation/game launch; installed beta.1 remains unchanged. Stable v0.9.10 remains Latest. Evidence: evidence/dec2026/v0.9.11-beta.2-package-verification.json. Test Controls side-by-side readability, assign/clear/cancel, keyboard menu capture and actual controller actions with menu closed.

ZIP: https://github.com/DeadneM/Q-Protocol-007-First-Light/releases/download/v0.9.11-beta.2/Q-Protocol_v0.9.11-beta.2.zip