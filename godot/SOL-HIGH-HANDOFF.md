# Sol HIGH engineering handoff
BOF3 Decomp – Godot | 2026-12-24 | Local working tree

## Protocol 19 closeout

Milestone 4 is closed locally. Use the normal project or the accepted Windows build at
`godot/build/ko-defeat-final/windows-x64/BOF3.exe`. Run protocol 19 on the server
and both clients. The native ABI remains 10, the bridge API remains 9, and
Milestone 4 cards retain their existing format. The staged, exported and normal
game DLLs share SHA-256
`13B05EF0E4EE52C5012C48BDD8411BCCEEEC276A67766979861F4E224777CDD6`.
The executable SHA-256 is
`A73A81548852E92AA8F553B145222C5100B87F24071732C0ED236904A8DCE64A`.

The defeat investigation found two causes. The shared command applied Examine's
command type while leaving its native evasion and reprisal flag local to the
player who used the menu. Both peers now apply the flag from the resolved
choice. Native hit reactions could also finish on different frames and shift
the next gameplay roll. Shared action choices, critical rolls and damage now
seed the native RNG by round and event occurrence. Both peers still run the
native effects and check the combat fingerprint at each boundary.

The final build passed a host-first knockout with a legal guest-only round
(`pair-defeat-d6ab8948`, final combat frame 643), a guest-first knockout
with the join order reversed (`pair-defeat-dc9cfe55`, final combat frame
3148), and a first-round party wipe (`pair-defeat-0fc03bc3`, final combat
frame 333). Both clients exited zero and received the final paired save
ACK in all three cases. Both MCRs held McNeil and 1 HP, the original AP
(11 and 7), and the original EXP, zenny and inventories.
The delayed Garr/Teepo victory (`pair-mixed-victory-7bf438f1`) passed with a
peak replay backlog of 21 frames and zero black scanouts in 1,862 samples.
The protocol fixture passed both round and final save retries with the
original committed revision. The package passed extension smoke and local
disc boot. The normal project also passed smoke and the native lifecycle
test. The normal CMake output path has been restored.

Reconnecting the defeated accounts from a clean server start recovered
1 HP and the separate AP values and reached a second shared encounter
(`pair-escape-685f172a`). Both fighters fell again when the native escape
attempt failed. A separate mixed-party run completed native escape and
returned both fighters to their field poses (`pair-mixed-battle-9aee6feb`).
Heal AP, guest inventory ownership, and both planned disconnect paths also
passed on the candidate. Abrupt mid-action exits remain in the acceptance
matrix.

The solo-death check (`pair-solo-defeat-2b5eb47f`) confirmed the starter's
final save ACK and recovery in McNeil while the observing player kept their
own field position. The mixed Ryu/Teepo defeat (`pair-defeat-a0268b46`) passed
at frame 175 with both final ACKs. The cards retained AP 11 and 13, EXP 0 and
7, and each fighter's original inventory and zenny. The longer Garr/Teepo
defeat run (`pair-defeat-90591ac1`) timed out with Garr alive at 1 HP and is
deferred.

The full 428-image retail matching gate was unavailable in this Windows
setup. The native build and portability seam check passed.

Logs and captures are under `godot/build/ko-defeat-final/`. The
[Milestone 4 closeout](ONLINE-ACCOUNTS-AND-SAVES.md#closeout-and-follow-up-coverage)
lists remaining coverage. The older protocol 18 paths below document the
original failure and its reproduction.

## Protocol 18 baseline

Resume the **current local** checkout, not the published branch or the separate BOF3 Native Port / DEV297 project.

- Checkout: `<existing BOF3 Decomp - Godot checkout>/bof3-decomp`
- Git base: `9983285735024b96163570a532ccdec715b1a7a9`, branch `feat/godot-platform-connections`. The actual Milestone 2–4 implementation is in the unmerged working tree; preserve it.
- Current candidate: protocol **18**, native ABI **10**, bridge API **9**. Normal `godot/project/bin` and `godot/build/dot-m4-stage/windows-x64/bin` match. Game DLL SHA-256 `672F68C4EF99E6543914DA3D8753A1E959A89B03300D125B53DB56F1A8B14A9D`.
- Playtest candidate: `godot/build/dot-m4-stage/windows-x64/BOF3.exe`; previous accepted M3 rollback: `godot/build/dot-m3-menu-polish/windows-x64/BOF3.exe` (protocol 17; do not point it at M4 server accounts).
- Specifications: [Milestone 2](ONLINE-BATTLE-JOIN.md), [Milestone 3](ONLINE-CHARACTER-SELECT.md), [Milestone 4](ONLINE-ACCOUNTS-AND-SAVES.md). [HANDOFF.md](HANDOFF.md) retains chronological evidence.
- M3 is accepted. M4 is implemented and broadly playtested, **not fully accepted**. The primary outstanding architecture issue is shared defeat when the host is knocked out first. No Sol HIGH calls were made during M4 or the UI/music follow-ups.

## Shared KO/defeat investigation and acceptance matrix

### Confirmed failure

`godot/build/dot-m4-stage/pair-defeat-9d4a227d/` contains the failed native paired test. Both players were Ryu, host HP4/AP11, guest HP6/AP7 (isolated seeded account fixture). They entered a natural Cedar Woods encounter with two enemies and joined normally. First round committed; guest's second native command boundary reached frame 511 and aligned with the host marker, but the state hash differed:

```
M4_SAVE_CAPTURE shared=1 guest=1 kind=1 round=1 seq=694
M4_SAVE_ACK seq=694 waiting=694
ONLINE replay boundary aligned round=2 frame=511
ONLINE replay boundary state mismatch round=2 frame=511 expected=4d6bef actual=89bf7a
ERROR: Guest did not receive defeat and recover its own field pose
```

These are observed logs, not a proven causal diagnosis. A later change corrected rejection/release handling, not the divergent combat state. An older v7 predecessor also stalled in round 4 command mode with the host at HP0/status24576 and guest HP15 (see M2 spec and `godot/build/dot-m2-audit-20261223-204625/v7-defeat-examine/examine-defeat/battle-A.log`). The v18 failure is the current target; do not assume the older stall has the same cause.

### Reproduce in isolation

From the checkout, use the existing paired test harness and fresh copy of its seeded fixture:

```powershell
$env:BOF3_DISC_ROOT = '<user-owned extracted disc directory>'
$env:BOF3_ONLINE_PORT = '27296' # choose an unused local test port
$env:BOF3_M4_SAVE_TRACE = '1'
$env:BOF3_M3_EFFECT_TRACE = '1'
$fixture = (Resolve-Path 'godot/build/dot-m4-stage/defeat-fixture/accounts').Path
& godot/build/dot-m4-stage/run-pair.ps1 -Case defeat -HostCharacter 0 -GuestCharacter 0 -ResumeRoot $fixture
```

The harness copies the fixture to a fresh run, creates isolated offline cards, uses the stage project, and launches an isolated server and two native Godot clients. Ensure stage bins/scripts match the source under test. Never use the failed run's already-mutated accounts as the initial fixture. Native Examine is deliberately non-damaging so enemies can cause a real defeat; encounter selection may vary, so repeat until the specific host-first KO occurs. Do not reuse port7000 or touch the live server. Verify both test client exit codes and logs, not merely the script's exit code.

### Source investigation checklist

- `godot/runtime/online_game.c`: `BeginPrivateRound`, `ApplyRoundChoice`, `ResolvePrivateRound`, `PrivateRoundDispatch`, `Online_BattlePadBegin/End`, `DrainRoundBoundary`, `BattleBoundaryFingerprint`, `PublishBattleSave`, `MergeCombatSave`, `Online_BattleRestoreSave`, `Online_BattleReturn`.
- `godot/project/online_session.gd`: private-command gating, `can_choose_battle_command`, replay delivery/terminal close, failed-replica recovery and save ACK barriers.
- `godot/project/online_server.gd`: `_open_command_round`, `_accept_round_choice`, `_resolve_command_round`, paired commit, departure and close.
- Native sources: `src/overlays/battle/battle/03/battle_result.c`, `src/overlays/battle/batl_end/00/battle_victory.c`, `src/engine/state/mode/game_camera_look.c`, native battle command/turn/KO functions they call.
- Instrument both peers at the same authoritative frame/revision before and after KO, each eligible slot, command collection, RNG/target selection, party and enemy HP/AP/status, native phase and terminal result flags. The 24-bit fingerprint includes round, outcome result/EXP/zenny, both members' character ID/HP/AP/status, and active enemy slot/HP/AP/status. Log those components to identify the **first diverging value**, not just the final hash.
- Trace role order, dead-starter command handling, sentinel for ineligible slots, authoritative boundary classification, and exactly when KO modifies stored records versus live battlers. Distinguish simulation divergence from presentation or local command menu timing. Inspect why the guest boundary aligned but state did not.
- Keep native simulation and deterministic checks intact. Do not skip hashes, force victory/defeat, grant fictitious dead-player actions, overwrite guest state with host cards, suppress effects, or clear a mismatch and call it a pass.

### Acceptance for the correction

1. Natural two-person defeat: host-first KO, guest alive for an additional legal round, then last eligible fighter dies. Repeat guest-first KO, reversed role ordering and both-fall cases. Include same-character and mixed-character accounts. Solo defeat too.
2. Both peers reach actual native defeat result and independently return to safe McNeil (HP1, remaining AP/items, no EXP/zenny/drops). No black scanouts, stale battle state, persistent high speed, stranded guest or stuck music.
3. Verify matching paired save revision and final ACK before releasing field control. Read both server MCR records, confirm costs retained and no fabricated rewards. Reconnect after a clean server restart into McNeil, verify same values and next encounter; prove duplicate final ACK/request cannot double-charge or reward.
4. Replay normal victory, escape, guest Heal/AP and own item, late joining, private menus, guest timeout Defend and both disconnect directions on the updated build. Stress delayed replay (normal 1x; no black scans). Retain native results and field music transition fixes.
5. Capture exact logs, screenshots, native snapshots, hashes, test exits and updated spec acceptance. Export Windows x64 and smoke/native boot; update normal project when no client locks the DLL. No publication unless owner asks.

## Follow-up coverage after closeout

The earlier independent guest record/inventory blocker is substantially superseded by M4: per-account native save merging, slot-to-record mapping including identical characters, separate consumables, AP/HP and native EXP/level growth have passing tests. Do **not** reimplement this architecture from v7. Use protocol 19 for the remaining cases.

| Area | Remaining evidence |
|---|---|
| Account setup / shortcuts | Cancel setup then finish on return; native controller select/forget/expired-token fallback across relaunch, held input and error paths; exhaustive physical keyboard/controller and menu audio owner playtest. |
| Profile isolation | Native gear/equipment/settings changes across clean login, solo results and independent inventories; verify each player's actual values in the next battle and after restart. |
| Persistent results | Actual natural item drop host-only (server rejection of guest loot passed, but a real drop wasn't observed); solo rewards and gear matrix. EXP follows native eligibility and growth for each account; all battle zenny/drops exclusively host, exactly once. |
| Interrupted turn | Abrupt disconnect of each role mid-action and after committed round; final result ACK loss/retry. Confirm latest valid checkpoint, no unfinished action, no double spend. |
| Offline | Full native New Game and camp saving on isolated card copies; offline Load Game from copied M4 generated card already passed. Keep offline cards untouched by ONLINE. |
| Older M2 edges | Obstacle/other-floor and reproducible distant target tests, animation-time Yes/join, second consecutive failed-spawn fallback and original hardware inputs. Check only still-open paths; use current spec and evidence, not old prototype assumptions. |

**Separate scope decision — transformed starter / dragon-form checkpoint.** Native admission still deliberately rejects `g_Battle.dragon_form` in `Online_BattleDispatch`. M3 selector excludes alternate forms and did not expand this scope. If the owner requests transformed-host joining, HIGH should trace native dragon stats, effects, sprite/archives, legal commands and checkpoint layout before extending synchronization. Do not remove the rejection or claim full dragon compatibility. Scripted bosses/story progression are outside this online prototype's established scope. The current defeat blocker does not require expanding it.

## Evidence already passing — preserve, do not repeat preparation

Paths below are relative to `godot/build/dot-m4-stage/`:

- `pair-mixed-victory-520422d4`, `-996b08dd`: mixed Garr/Teepo native victory, both roles, individual EXP and host-only zenny.
- `pair-mixed-victory-7e2e4fe4`: identical Garr/Garr both native level 13→14, independent EXP 3587→3592 and max HP104.
- `pair-guest-heal-7edf8ba3`: guest AP11→7, restart/next encounter. `pair-guest-item-dac24f20`: guest Herb1→0, host stacks remain2, paired round ACK.
- `pair-mixed-battle-f5073848`: escape, own field pose, no EXP, host damage retained; both final ACKs.
- `pair-guest-disconnect-04b092e1`, `pair-host-disconnect-18e4c4b3`: native role departures and recovery.
- `field-item-fixture`: field Herb HP10→22 and count2→1 persisted across forced crash/restart; native save reader and store/journal corruption/retry fixtures passed. `offline-load-543c0c5a`: copied native card loaded offline without network.
- `popup-account-e8338f80`, `popup-login-final-e795252a`: native account creation/return, retained exact position. `bgm-after-4b3bc1f3`: Cedar Woods cue10 on previously silent account, owner confirmed audible correction.
- `auth-cancel-after-db157f5d`: keyboard and controller Cancel to title, credential S remains printable; owner confirmed fix. `title-style-eaf1162d`, `title-style-nonblank-7a14d92b`: native title lettering and both title layouts; full submenu navigation, copied card hashes unchanged. Latest Windows export and normal Godot smoke passed.
- Earlier M3 accepted protocol17; old v10/v11 pacing and frame-hold fixes must survive regression. No global 8x battle catch-up; hold prior complete render when awaiting frames.

## Build / working rules

Use the installed Godot 4.8 console (`../godot48/Godot_v4.8-stable_win64_console.exe`), VS 2026 MSVC x64 CMake/Ninja checkout (`../classic/build/godot`). Rebuild `bof3_runtime` and `bof3_game_hosted`. Stage changes in `godot/build/dot-m4-stage/project` using `BOF3_GODOT_RUNTIME_BIN` CMake cache override if source DLLs are locked; restore normal output path afterward. Copy updated source GDScripts and DLLs into test/export staging, then export Windows x64 through the existing `export-project`. Verify DLL SHA-256 and smoke output `PHASE2_GDEXTENSION_OK`. Use tests in current `godot/project/test_online*.gd` and isolated port/account/card locations. Do not inspect or expose actual passwords, token material or server private keys; logs should report only validation status. Keep user saves and original disc read-only. Do not alter the user's running processes or push/merge without direction.

Record new follow-up results against the exact build and fixture so they remain distinct from the Milestone 4 closeout evidence.
