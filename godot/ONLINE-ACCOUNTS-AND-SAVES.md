# ONLINE Multiplayer | Milestone 4 - Accounts and server saves

**Milestone 4 is closed locally.** The accepted Windows x64 build is
[`BOF3.exe`](build/ko-defeat-final/windows-x64/BOF3.exe). Use protocol 19 on
the server and both clients. Existing Milestone 4 accounts retain the same
save format. The [engineering handoff](SOL-HIGH-HANDOFF.md#protocol-19-closeout)
records the build hashes and native test evidence.

The Garr/Teepo defeat timeout is deferred. The checks below retain their
recorded results, and unverified cases carry over as follow-up coverage.

## Closeout and follow-up coverage

Protocol 19 passed host-first and guest-first knockouts, reversed join order,
a first-round wipe, mixed Ryu/Teepo defeat, and solo defeat. Both shared players
received their final save acknowledgment before regaining field control.
Card reads confirmed recovery in McNeil at 1 HP with separate AP, intact
inventories, and no defeat rewards. Reconnect, round and final save retry,
delayed replay, victory, escape, Heal, guest item use, and both planned
disconnect directions also passed. The Windows export passed smoke and native
disc boot. The normal project passed smoke and native lifecycle checks.

| Follow-up | Remaining coverage |
| --- | --- |
| Garr/Teepo defeat | The longer run `pair-defeat-90591ac1` timed out with Garr alive at 1 HP. Replay stayed aligned across the recorded round boundaries. The Ryu/Teepo defeat reached the native result and committed both cards. |
| Physical input and account setup | Cover keyboard and controller navigation and audio, held input, cancelled setup and resumption, and Recent selection, Forget and expired-token fallback across relaunch. |
| Profile, loot and offline play | Cover native gear and settings isolation across login, solo rewards, a natural item drop awarded only to the host, and full offline New Game and camp saving on isolated cards. |
| Interruption and travel | Cover abrupt loss of either role mid-action and after a committed round. Transport-level duplicate final-save retries passed. Keep native final-ACK loss under follow-up coverage. Carry over the older obstacle, distance, animation-time join and repeated spawn-fallback cases. |
| Retail verification | The full 428-image PS1 byte-matching gate was unavailable in this Windows setup. The native build and portability seam check passed. |

Transformed-host joining is outside the accepted scope. See the [Area EMI
Editor specification](AREA-EMI-EDITOR.md) for Milestone 5.

## Sign in and resume play

**Choose ONLINE, sign in and pick up where you left off.** The server saves progress without a trip to camp. Battle gains and costs carry into the next encounter and the next login.

### Native login and account creation

| Screen | Player action and expected result |
| --- | --- |
| ONLINE | Open the native **ONLINE** menu before Character Select, even with no local save. Three parent choices, **Recent**, **Log In**, and **Create Account**, open separate native framed popups below. Recent lists up to two accounts with forget options; the login and create forms contain username, masked password, submit, and Back. Cancel on the parent returns to the title. Always let the player choose who signs in. |
| Create Account | Ask for a unique username of **at least 3 characters** and a password of **at least 6 characters**. Require no email. Check both limits on the client and server. On success, sign in immediately. |
| First login | With no character yet, run [Character Select, Name Character and Config](ONLINE-CHARACTER-SELECT.md). Start in McNeil. Save the initial character before granting control. Cancelled setup can resume from selection on the next login. |
| Returning player | Load the account's server save automatically. Skip setup and local card selection. Show the saved character at the last safe field position. Never overwrite an existing character with starting values. |
| Error or Back | Explain short entries, an unavailable username or a failed connection. For bad credentials, show “Incorrect username or password.” Allow retry. Back returns from creation to login, then to the title with ONLINE highlighted. |

### Use the game's own menus

Use the game's native MENU windows, font, cursor, sounds and on-screen keyboard for login and creation. Support controller navigation and direct physical keyboard typing, Backspace, Tab, Enter and Escape. Mask passwords in both input modes. The five-character name limit applies only to characters. Consume held inputs across transitions.

### Remember two different accounts

Remember the last **two distinct accounts** used successfully on this device and server, newest first, across restarts. Select a name for one-step login with a valid token. Otherwise, prompt for the password. Always offer manual login and **Forget**. Failed attempts leave the list unchanged.

**Example.** Sign in as Alice, Bob, then Alice again. The list reads Alice, Bob. Sign in as Chris and it becomes Chris, Alice. Forgetting Alice removes her shortcut and leaves her server save intact.

**Proposed playtest defaults.** Give each account one character. Compare trimmed usernames without regard to case. Preserve password case and spaces. Keep character names independent so two players can still use the same name.

## Save without visiting camp

**The server owns each account's memory card.** During play, the client sends completed changes to the server. The server validates them, updates its own copy and saves it even if the client vanishes without sending a final message.

### When the server saves

| Event | Required behavior |
| --- | --- |
| First spawn or travel | Save the confirmed character and validated position. During a transition keep the previous safe area until the destination is ready. If a saved cell is blocked, find a safe nearby cell or fall back to McNeil with progress intact. |
| Field play | Checkpoint completed item, equipment and other persistent changes immediately. While moving, refresh the safe position at least every **5 seconds** (proposed). Skip unchanged data. Exclude open menus and partial actions. |
| Combat | After each resolved round, save each participant's updated stats and inventory at their pre-fight field position. Commit the final outcome before releasing field control. Never resume inside a live fight. |
| Normal exit | On logout or clean quit, send pending changes, wait for the server's save confirmation, then release the session. Show a retry option if saving fails. |
| Lost connection | On disconnect, client crash or heartbeat timeout, finalize the latest complete, validated state already received. Preserve the previous commit if the next update is incomplete. Release the session and reject late writes. |
| Server restart | Resume from the last durable revision. Acknowledge a save only after it survives restart. Never report unconfirmed changes as saved. |

### Keep the existing MCR format

1. **Separate the cards.** Store a standard 128 KiB `.mcr` per account on the server under a stable account ID. Keep credentials, session IDs and revision metadata outside it. Keep offline cards separate from all ONLINE reads and writes.
2. **Reuse the native layout.** Follow [SAVE_BuildSlotImage](../src/overlays/menu/shop/00/menu_save_slots.c), the [SaveData layout](../include/menu/save_data.h) and [SAVE_RunLoadRestore](../src/overlays/menu/start/08/menu_load_game.c). Preserve directory entries, header, slot summary and checksums. Derive the summary from the selected leader even when that character occupies a nonzero record.
3. **Protect the last good save.** Validate the assembled image and revision. Write a temporary card, flush it and atomically replace the current one. Retain a verified backup. If neither copy loads, explain the failure and stop before setup can create a replacement.

**Recovery limit.** Only changes that reach the server can survive a drop. For example, if the server saved an item use but missed the next two steps, reconnect at the earlier position with the item still spent.

## Keep the result of each battle

**Example.** A spends 4 AP casting a spell and B takes 8 damage. A returns to the field with 7 of the original 11 AP. B has 8 fewer HP. Both keep their earned EXP. Verify all three changes in the next fight and after signing back in.

### What carries forward

| Outcome | Per-account result |
| --- | --- |
| Victory | Apply each participant's native EXP award, level gains, stat growth and learned abilities once. Keep final HP, AP, persistent conditions, equipment and item counts. Award earned zenny and item drops once to the battle host only. |
| Escape | Keep damage, healing, AP spent and items used through escape. Grant no victory rewards. Clear combat-only effects and restore each player's own field position. |
| Defeat | Keep incurred costs and award no victory rewards. Proposed recovery for a party wipe returns defeated players to McNeil with 1 HP and their remaining AP. Apply the same minimum HP when a lone player returns knocked out. |
| Interrupted fight | Save through the last completed round received. Discard the unfinished action. If the guest leaves, the starter can continue solo. If the starter leaves, return the guest to the field. Preserve any already committed result exactly once. |

**Reward rule (Milestone 4).** Share EXP according to the game's native individual party-member calculation, including eligibility and level growth. Award all battle zenny and item drops exclusively to the battle host (the player who started the encounter), exactly once; guests receive no zenny or item drops. Charge consumables to the player who used them. Keep separate inventories even for identical characters.

### Disable the guards that discard character progress

1. **Capture each participant first.** Map battle slots to authenticated accounts, including identical names or characters. Extract final values after native rewards and level-ups, before cleanup. Never copy the starter's entire party or inventory into the guest's save.
2. **Restore the field, retain progress.** In [Online_BattleRestoreSave](runtime/online_game.c), stop replacing shared results with the pre-fight save. Merge each player's changes into their own field record. Keep archive, camera and exact pose restoration. Remove temporary guest records and transformations.
3. **Check the other return paths.** Remove any remaining blocks on solo or shared character updates. Keep the [Game_ReturnFromBattle](../src/engine/state/mode/game_camera_look.c) story checks separate. On replica failure, use the latest verified checkpoint in `Online_BattleRestoreField`.
4. **Commit once.** Use one stable result ID per battle and account, even across retries. Validate both participants' changes before publishing a shared outcome. Retry safely after a dropped acknowledgement. Repeated results must never grant EXP or charge items twice.

## Playtest acceptance sheet

**Run one headless server and two clients with isolated offline cards.** Record the starting card hashes and each player's stats. Repeat shared combat with the roles reversed. Compare field values, the next battle and a fresh login after server restart.

### Pass conditions

| Check | Test and expected result |
| --- | --- |
| 01  Entry | Choose ONLINE with and without a local save. Test both keyboards and controller navigation. Verify masking, Back, held inputs, retry and no email prompt. |
| 02  Boundaries | Reject 2-character usernames and 5-character passwords. Accept 3 and 6 together. Reject duplicate names and bad passwords. Repeat invalid requests directly against the server. |
| 03  Shortcuts | Sign in as Alice, Bob, Alice. Fail once, restart, then sign in as Chris. Verify order and eviction. Forget one account and sign in manually. Expired shortcuts prompt for a password. |
| 04  Account isolation | Cancel setup, then finish with a non-default leader. Reconnect from a clean client. Verify name, stats, gear, settings and position. Reject a second active login to the same account. |
| 05  Field loss | Use an item in Cedar Woods and move. Test logout, client crash and timeout separately. Restart the server. Recover the last confirmed changes and a valid position without a manual save. |
| 06  Battle results | Test solo, mixed and identical characters. Spend AP, take damage, heal, use an item and earn a level. Compare actual deltas and native EXP for each account; verify that only the battle host receives zenny and drops, including when roles are reversed. Repeat for escape and defeat. |
| 07  Interrupted turn | Disconnect each role mid-turn and after a confirmed round. Verify correct survivor behavior. Drop a result acknowledgement and replay it. Check that no reward or cost is applied twice. |
| 08  Card integrity | Read a server card copy with the native reader. Check summary and payload. Interrupt a write, corrupt the latest copy, then both copies. Verify recovery or a clear error with no silent reset. |
| 09  Regression | Test offline New Game, Load Game and camp saving on copies. ONLINE alone leaves offline hashes unchanged. Recheck field presence, travel, battle joining, private commands and timeout Defend. |

### Implementation notes

**Session.** The accepted build uses [protocol 19](project/online_protocol.gd), native ABI 10 and bridge API 9. The [server](project/online_server.gd) reserves a play slot only after login and setup. Allow one active session per account. Use reliable, bounded transfers. Reject stale revisions, other accounts' writes and incompatible clients.

**Credentials.** Use authenticated encryption in transit, rate-limit attempts and store salted Argon2id password hashes. Keep expiring, revocable login tokens in the OS credential store. Fall back to username-only recall if unavailable. Exclude secrets from logs and saves. See OWASP on [password storage](https://cheatsheetseries.owasp.org/cheatsheets/Password_Storage_Cheat_Sheet.html) and [sessions](https://cheatsheetseries.owasp.org/cheatsheets/Session_Management_Cheat_Sheet.html).

## Historical protocol 18 qualification — 2026-12-24

**Local playtest candidate, protocol 18 / native ABI 10 / bridge API 9.**
Implementation is present; full acceptance is **not yet closed**. The pre-existing
shared-defeat replay divergence needs a source-level architectural correction.
No repository publication. Previous accepted M3 export remains intact.

### Implemented
- Native login/create, masked text entry, controller and physical keyboard paths,
  distinct account MRU, Windows Credential Manager token storage and forget.
- Authenticated DTLS transport, salted Argon2id password hashing, token rotation,
  rate limits, one active session per account and version rejection. Local default
  is loopback; remote deployment needs explicitly provisioned trust. No assertion
  of anti-cheat: host still performs the native battle simulation, server validates
  ownership, structure, revision, guest reward constraints and commit consistency.
- Native server MCR records with separate account metadata and verified backup,
  journaled paired commits, native summary/icon/checksum layout and durable
  Windows atomic replace. No migration/import of offline cards.
- Automatic position and persistent action checkpoints; initial admission and
  travel gated on durable save, completed field menu item/ability/equip/shop
  hooks, resume at valid field position with safe fallback. Clean exit waits
  pending acknowledgement and shows retry on save failure.
- Independently owned native battle records and inventory, including identical
  character IDs. Round and final result checkpoints use stable identities.
  Both receive native EXP; only encounter host gets zenny/drops. Guest spends
  own consumables; host and guest retain their own HP/AP/status/equipment.
- Shared replay failure now releases a committed guest instead of ignoring its
  rejection. When the guest leaves, starter returns to solo checkpoint routing.

### Acceptance evidence

All test data under `godot/build/dot-m4-stage/` is isolated. Native tests used
the user-owned disc and software render; audio output was disabled for tests.
Seeded low HP, near-level threshold and item fixtures are test-only.

| Check | Status / evidence |
| --- | --- |
| 01 Entry | Native keyboard-driven create/login and masked input, initial save and returning field verified (`native-2ee9df1a`, `export-server-test-d11fdcce`). Physical controller/keyboard feel, all Back/held-input branches and audible cue remain owner-playtest items. |
| 02 Boundaries | PASS in store and direct encrypted transport (`M4_ACCOUNT_STORE_OK`, `M4_AUTH_WIRE_OK`): length 3/6, duplicate casefold identity, incorrect password, active session exclusion, token sign-in. |
| 03 Shortcuts | PASS in MRU fixture (`M4_RECENT_OK`): order, two-person eviction, forget, credential store; expired token rejection in store. Native controller selection of every shortcut not exhaustively exercised. |
| 04 Isolation | Native non-default Garr login and fresh-server return; mixed/identical accounts independently persist. Duplicate active session rejected. Cancelled setup and full gear/settings matrix need further end-to-end coverage. |
| 05 Field loss | Native Healing Herb restored HP 10→22 and count 2→1; save confirmed while menu open then forced client crash, heartbeat expiry, restart and exact resume (`field-item-fixture`). No original cards changed. |
| 06 Results | Mixed Garr/Teepo victory +4 EXP each, host +10 zenny/guest 0; reversed Teepo/Garr victory +5 EXP each and host-only zenny; identical Garr/Garr native level 13→14, EXP 3587→3592 each, max HP 104 (`pair-mixed-victory-520422d4`, `-996b08dd`, `-7e2e4fe4`). Ryu guest Heal AP 11→7 and restart/next encounter AP7 (`pair-guest-heal-7edf8ba3`). Battle guest Herb 1→0, host stacks stay 2, both round ACK (`pair-guest-item-dac24f20`). Escape both returned to own positions, no EXP, host damage retained, both final ACK (`pair-mixed-battle-f5073848`). Random actual item drop not observed; no-guest-loot validator tested. Solo reward/gear matrix and party defeat remain open. |
| 07 Interruption | Both roles disconnected in native joined combat, survivor host solo restored and received round ACK; guest restored field and traveled to McNeil (`pair-guest-disconnect-04b092e1`, `pair-host-disconnect-18e4c4b3`). Guest AP committed then survived restart; protocol fixture replayed discarded ACK, same revision/no double spend. Additional abrupt mid-action two-role and final-result retry matrix remains. |
| 08 Cards | Native reader displayed generated account Garr Lv13 and native portrait (`native-card-reader/native-card-slot.png`). PASS store fixture for partial journal recovery, verified backup and both-corrupt refusal. |
| 09 Regression | Two-client native travel, join/reject/reopen, private commands, timeout Defend via protocol fixture, native battle render without black scans, and unchanged offline card hashes. Full offline New Game/camp save end-to-end and physical audio/controller checks remain. |

### Original defeat failure before the protocol 19 fix
`pair-defeat-9d4a227d/battle-B.log` reproduced host-first KO divergence in
shared defeat (both Ryu, fixture HP4/6). First shared round committed. Guest
replay at round 2 frame 511 reported expected fingerprint `4d6bef` vs local
`89bf7a`. Guest did not reach native defeat/own field recovery. Do not bypass
the fingerprint or fake defeat acknowledgement. Trace native KO/eligibility,
enemy-target and end-of-round phase transitions on both clients, correct the
deterministic replay at source, then verify each account's final HP1,
remaining AP/items, no EXP/loot and actual McNeil safe return on both roles.
Repeat both clients after fresh login. Rejection handling was corrected after
this reproduction but the original divergence is not claimed fixed.

### Historical protocol 18 candidate and Milestone 3 rollback
`godot/build/dot-m4-stage/windows-x64/BOF3.exe`; use this exact server and
both clients together. See the included Windows-Quickstart.txt for local
account location, authentication, backup, ports and clean exit.
Previous verified M3: `godot/build/dot-m3-menu-polish/windows-x64/BOF3.exe`.
Do not copy M4 cards into the offline save folder or use an old server against
M4 accounts. No game data distributed. Project source is updated locally;
the original project/bin debug bridge remained locked by an existing process,
so M4 binaries are staged instead of altering that process. Rebuild/copy
matching staged binaries after the old editor/runtime has closed.

**Final additional receipts:** `final-export-a776bd66` passed the exported
EXE smoke (exit 0) and authenticated native account creation through the
exported server (client exit 0, initial revision 1, moved revision 2).
`offline-load-543c0c5a` passed native Load Game through the Yes confirmation:
copied server-generated Garr MCR loaded into the actual Cedar Woods field,
network session ID 0, client exit 0. Screenshot `native-card-loaded.png`.
Both original offline card SHA-256 hashes remained identical. Windows EXE
SHA-256: `F399FA1CF500D159133E4F437B27D4A45D827A26DEB73D05F2E0CE36D1D67952`.
Normal CMake cache output paths restored for subsequent builds. No Sol HIGH
calls were made for M4. Full offline New Game/camp save, natural item drops
and native defeat remain outstanding acceptance checks.

Owner-reported login cursor issue corrected: arrow keys no longer blocked by AUTH keyboard text routing. Actual main-scene synthetic physical key events and native scanout captures in auth-nav-51c16640 confirm movement and Create Account activation; direct text input retained. Source project and Windows release updated.

Cedar Woods online login music regression fixed in Game_NewGame. Native area's cue selected rather than the cleared saved cue. Reproduced cue 255 and corrected to cue 10 on the same copied account (including previously silent save); no changes to account data format. Tested with dummy audio, audible confirmation remains owner playtest.

Owner-requested popup menu redesign implemented and tested (auth-popup-grid-bb3e24c2): three native parent choices, recent accounts popup with password fallback, independent forms, masked direct input and controller keyboard, Back returns to parent. Native create/resume and Cedar Woods resume tested, normal project and Windows candidate rebuilt.

2026-12-24: Keyboard Cancel (S/Triangle) was being treated only as printable text by auth input. Fixed menu-only S/s handling without restricting credential entry; Escape remains Back when typing, and controller Triangle/Y is unchanged. Main-scene regression auth-cancel-before-902543a5 failed phase 8, auth-cancel-after-db157f5d passed phase 5; captures show S in username, masked password, Recent -> ONLINE -> title, and controller Cancel. Normal project and Windows export smoke passed; native game DLL SHA256 CC52759008875D62B0329F5ACEA1F38FB10A91018280E8CF23057B9A0B7859E6. No protocol change or publication.

2026-12-24: ONLINE title choice now uses the native START.EMI 4-bit title texture letter regions, original title CLUT/shading and transition blend. Reuses disc sheet in memory; no new copyrighted font or asset. Selected/dimmed two-choice and three-choice screenshots reviewed and full login navigation passed (title-style-eaf1162d, title-style-nonblank-7a14d92b). Both nonblank card hashes unchanged. Normal source and Windows export smoke passed; matching game DLL 672F68C4EF99E6543914DA3D8753A1E959A89B03300D125B53DB56F1A8B14A9D. No protocol change or publication.
