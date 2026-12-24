# ONLINE Multiplayer | Milestone 3 â€” Character selection and setup

**Status** - Accepted locally: protocol 17, automated native qualification passed and owner playtest confirmed all three menu polish fixes.

**ONLINE â†’ Character Select â†’ Name Character â†’ Config â†’ McNeil (`AREA000.EMI`)**

Each player chooses one playable party member, names them and configures their own game. The character shown on the naming screen is the one the player controls in McNeil and in battle. This replaces the direct spawn as young Ryu for ONLINE only.

## Player experience

| Screen | What the player sees and does | Where it leads |
| --- | --- | --- |
| Title | Choose **ONLINE** from the existing post-Start menu. | Open Character Select immediately. |
| Character Select | Browse the full party roster using the game's MENU UI. The preview follows the cursor. | Confirm the highlighted character to open Name Character. Cancel returns to the title choices with ONLINE highlighted. |
| Name Character | Use the original character grid, name cursor, portrait and animated sprite. Keep the default name or enter a new one. | **Start** on the grid or the mapped Start button accepts the name. **Quit** returns to Character Select with the previous choice highlighted. |
| Config | Use the standard New Game Config screen. Keep the native options, button mapping, defaults and navigation. | Confirm the final setup to connect. Editing an option or restoring defaults keeps the player in Config. |
| McNeil | Enter the existing spawn slot with the chosen character, confirmed name and local settings. | Give the player normal field control. Skip the story opening, save selection and lobby. |

Require a fresh press on each new screen. Holding Confirm or Start through a fade must never accept the next step.

## Character Select

Use Breath of Fire III's native MENU windows, header, font, palette, cursor, sounds and transitions. Render the selector in the game framebuffer with the same input mappings as the other menus. Keep the entire screen usable at the original game resolution.

**Proposed layout** â€” Show **Select a character** in the header. Place a vertical list of names on the left and the highlighted character's portrait, default name and animated field sprite on the right. Up and Down move the cursor. Update the portrait and sprite together. Align each sprite at the feet so Garr fits and Peco stays visible.

**Proposed roster** â€” Offer all seven standard party members from the [New Game records](../src/overlays/menu/start/08/new_game_characters.c) immediately, including Teepo. Start on Ryu. Use the following defaults without requiring story progress or a save.

| Choice | Appearance | Default name |
| --- | --- | --- |
| Ryu | Young Ryu, as in New Game | Ryu |
| Nina | Young Nina | Nina |
| Garr | Garr | Garr |
| Teepo | Teepo | Teepo |
| Rei | Rei | Rei |
| Momo | Momo | Momo |
| Peco | Peco | Peco |

This roster counts each party member once. Alternate ages, costumes and dragon forms such as Whelp are outside the proposed selector. Both players may choose the same character and name.

## Naming and identity

- **Ryu** keeps the original New Game portrait, sprite, placement and animation.
- **Every other character** replaces both Ryu images from the first visible frame of Name Character. Keep the original grid, prompts and controls in place. No Ryu image should flash during loading or a change of selection.
- Use the native five-character limit, glyphs and editing rules. An empty entry accepts the selected character's default name. Changing characters clears the previous draft.
- Renaming changes display text only. Use the selected member's own starting stats, equipment, abilities, field action and battle animations. Show the confirmed name wherever the game normally displays that party member's name.
- Keep setup local until Config is confirmed. A player can spend as long as needed naming or configuring without reserving a server slot. On connection failure, show the reason and allow retry with the confirmed setup intact. Leaving ONLINE discards the session character.

## Integration with the existing game

| Area | Implementation requirement |
| --- | --- |
| [ONLINE entry and spawn](runtime/online_game.c) | Route `Online_MenuPick` into selection. Move the connection request to Config completion. Initialize defaults before applying the chosen name and settings. Replace the fixed young Ryu archive and party join in `Online_MenuEnd`. Keep existing McNeil placement, validation and READY timing. |
| [Camp actor](../src/overlays/menu/start/08/menu_camp.c), [portrait](../src/overlays/menu/start/08/menu_name_entry_screen.c) and [name input](../src/overlays/menu/start/08/menu_name_entry.c) | Load the selected actor and portrait. Read the default name and write the confirmed name through the selected [character record](../include/game/character.h). Avoid the current fixed record zero for other characters. |
| [Config](../src/overlays/menu/start/08/menu_config.c) | Route ONLINE completion around the New Game scenario launch. Preserve all offline New Game and Load behavior. Keep each player's settings local. |
| [Session](project/online_session.gd) and [server](project/online_server.gd) | Validate and exchange the selected character ID and bounded native name with the session roster. Use session IDs to distinguish players. Load peer graphics locally and retain identity across area changes and late arrivals. |
| [Shared battles](ONLINE-BATTLE-JOIN.md) | Replace the same-character admission check and fixed Teepo guest record with validated, independent participant records. Support mixed and duplicate characters in either role. Preserve private simultaneous commands and the ten-second guest deadline after the starter locks in. Restore each player's own character on return to the field. |

## Acceptance tests

| Test | Pass condition |
| --- | --- |
| All seven choices | For each member, compare the selector and naming screen with the member in McNeil and a solo encounter. Verify portrait, animated sprite, default name and starting abilities. Ryu matches the original naming screen. |
| Edit and reselect | Enter a partial name for Rei, choose Quit, select Nina and accept an empty name. Both images change and the name is Nina. Repeat with a five-character custom name and verify it in the menu and battle HUD. |
| Config and connection | Change a visible setting and a button mapping. Verify both after spawning. Pause in setup longer than the connection timeout and confirm no slot is held. Retry after a failed connection without retyping the name. |
| Two different characters | Start as Teepo and Garr with custom names. Verify both clients see the correct sprites and busy markers. Join a normal battle in each direction, resolve a turn and return to the field with correct names, models and stats. |
| Two identical characters | Choose the same member on both clients. Verify independent names, HP and commands. Repeat with identical names to confirm players remain distinct. |
| Regression checks | Test keyboard and controller navigation, held inputs, Cancel and Quit. Verify normal exits, Start search mode, F1 travel, battle joining and timeout Defend. Confirm offline New Game still uses Ryu and Load still respects save availability. |


## Local implementation and qualification — 2026-12-24

Checkpoint for the **BOF3 Decomp – Godot** checkout only; unrelated native-port
DEV297 was not touched. No commit, merge or push. Native code uses the authorized
local disc and existing decomp records, not an external game-data source.

### Implementation

- The title's ONLINE choice now enters the native seven-character selector,
  native Name Character and native Config. Selection, fade input suppression,
  name editing/defaults, Quit/reselection, and retry are local until Config
  confirmation. No ENet session is allocated during setup.
- The field actor, name, portrait, stats, equipment, abilities and action overlay
  come from the selected native starting record and source PL/PLP archives.
  Both peer identity and their bounded native name are carried by session ID;
  two players choosing the same member/name remain distinct.
- Peer field and shared-battle sprite sections are decoded from the matching
  local PL/BPL archive families, including source battle sound-bank data. The
  source party archive table lacks some mixed combinations, so a guest uses
  an independently loaded section and an available native sprite/CLUT slot
  rather than overwriting the host's source archive. Duplicate members have
  separate temporary save-record rows with source class/growth mapping.
- Both native battle instances retain the selected character's starting
  HP/AP, equipment, ability profile and true class. The starter's encounter
  and combat result remain authoritative. The prototype's pre-battle save
  restoration remains in force, not a permanent multiplayer progression
  or inventory system.
- Protocol 17 adds explicit authoritative replay start/end/result markers.
  A guest finishing presentation early consumes only the remaining
  previous-round tail before entering the next private round, preventing
  old frames shifting the next round's RNG/input stream. Native state
  fingerprints on the boundary detect inconsistent HP/AP/status/enemy
  values and result/reward values; a mismatched replica recovers through
  the existing normal field-return path rather than calling an unloaded
  overlay or claiming a fabricated result. The guest uses the host's
  message timing and input masks **only** during authoritative replay
  ticks; its local selection and field configuration are restored.
- Both native victory/escape and recovery restore the player-specific record
  and the saved exact field position; native entrance-anchor half-cell
  offsets are not re-applied to a saved pose.

### Evidence already observed

| Acceptance area | Evidence |
| --- | --- |
| Seven choices, field and solo encounters | Seven real native clients exited 0, each captured selector, naming screen, McNeil field and a natural Cedar Woods encounter. Names and starting levels/HP/AP: Ryu 1/20/11; Nina 5/27/33; Garr 13/99/7; Teepo 1/22/13; Rei 5/42/12; Momo 10/52/40; Peco 1/40/8. All seven solo battle captures visually inspected; correct party actor, name and proportional bars. Tests: `godot/build/dot-m3-solo-v16/choice-0..6`. |
| Setup/reselection | Rei partial A -> native Quit -> Rei retained -> Nina reselect; held Start did not skip naming, six seconds in naming did not reserve a slot; five-character custom name BBBBB, native message speed slow (2), Action remapped to Square (native PADRleft mask 128), real failed connection then same confirmed setup retried. Nina field profile and name verified; exit 0, copied cards unchanged. `dot-m3-setup-v16/run3`. |
| Mixed peer field | Teepo AAAAA and Garr BBBBB in McNeil; both rendered correct independent native sprites and reliable identities. Both real clients exited 0. `dot-m3-field-v15/mixed-teepo-garr`. |
| Mixed shared combat | Both host orders passed private round, victory, native EXP screen and own field-pose/record restoration using protocol 17. Final state-check build passed Teepo-host (slow messages) / Garr-guest (normal messages) and Garr-host / Teepo-guest (both default settings). Real paired exits 0; all isolated card hashes unchanged. Teepo/Garr slow-host native result captures match: 7 EXP, AAAAA and BBBBB on both screens. `dot-m3-battle-v17c/teepo-garr-slow-host`, `dot-m3-battle-v17d/garr-teepo-state-check`. |
| Duplicate characters | Garr/Garr same AAAAA name and different AAAAA/BBBBB names, different connection ordering; actual separate HP, commands, shared victory and restored field profile. Both clients exited 0 in each trial after exact-pose repair. `dot-m3-battle-v16c/garr-garr-pose-fixed`, `dot-m3-battle-v16c/garr-garr-different-names`. |
| Native guest deadline | Final v17 Ryu/Ryu private submenu wait timed out to actual Defend, then both received the next native command round and guest submitted a fresh choice. Both exited 0. `dot-m3-regression-v17/ryu-ryu-timeout`. |
| Offline | Separate empty memory cards showed NEW GAME + ONLINE and original Ryu native naming screen; copied nonempty cards showed LOAD GAME and native card selection. Both offline clients exited 0, no session ID, copied cards unchanged. `dot-m3-offline-v17`. |
| Windows release candidate | Godot 4.8 release export, smoke and native boot all exited 0. Candidate: `godot/build/dot-m3-export-v17/windows-x64/BOF3.exe`. Matching bridge and two native DLLs required. No disc/media/test files or save cards bundled. |

Original save hashes remained unchanged throughout these trials:
`793D2891E8D0350BD0D8D1C0FD66A7482676A8B4AA55525390DFB5D97D031E42`
and `AC0DBCB89E54BCDDF7C698FB6FE52CB0CA71977DBA2D28E521D6ED556C7A11B5`.

### Investigation and regression boundaries

The v16 mixed-character guest crash occurred when a native magic callback
was dispatched after its BMagic overlay had been evicted. The focused
effect trace then demonstrated an actual replay-index mismatch: round 3
started at frame 737 on the host but frame 721 on the guest. The latter
entered a local result early. The v17 round markers and state fingerprint
address that observed replay-boundary failure; no missing effect was stubbed
or silently replaced. A narrowly scoped Sol HIGH consultation reviewed source
for archive/record ownership and again for this native lifetime issue; no
whole-project delegation or broad high-model review.

The actual test runs used native PSX pad masks via Godot's runtime bridge,
not a physical keyboard/controller hardware session. Final original-input
and audio audition by the operator remain distinct from the automated
native tests. Previous Milestone 2 full-game/dragon-form and progression
scope is not expanded here. Source is local/unmerged.


### Final regression receipts on the exported protocol-17 source

- `dot-m3-setup-v17/run2`: actual Triangle Cancel returned to the title
  with ONLINE highlighted; Start reopened Ryu selection. Repeat Rei partial
  name -> Quit -> Nina, empty entry produced Nina, not Rei or a stale draft;
  the held button and retry path passed again. Slow message setting and Square
  Action mask were present after spawn. Exit 0, both copied cards unchanged.
- `dot-m3-search-v17/ryu-nina-search`: Start search opened and closed, the
  peer's busy marker appeared, both clients exited 0. Same-stage protocol
  fixture passed stale/duplicate/timeout, pending travel cancellation,
  private round timeout, outcome ordering and late join.
- `dot-m3-escape-v17/ryu-ryu-escape`: both actual native Escape outcomes,
  exact independent field return, exit 0, four copied card hashes unchanged.
- `dot-m3-heal-v17/ryu-ryu-heal-stress`: native Heal spent the guest's AP
  (11 -> 7) on both clients; peak queued trace 21, all 478 logged high-backlog
  native pacing records at 1x, 586 guest scanouts / 0 black (468 active trace
  scanouts / 0 black). Both exited 0; cards unchanged.
- The Windows candidate game DLL SHA-256 matches the source project:
  `35835306F0720B7AE87351F6799BF3C1F3822CB4AFF37A3A30915E94767B0E60`.
  Export, smoke and native disc boot exit 0. Original cards still match
  the hashes above.

- `dot-m3-regression-v17/garr-garr-final-identical`: final exported-build
  identical-name Garr/Garr shared victory, both native round values matched,
  own field pose and profile restored; 1,505 guest frames, zero black
  (1,424 active replay frames, zero black), both exits 0, all four copied
  cards unchanged. In combination with the stress Heal trial, 2,091
  observed guest scanouts (1,892 active replay scans) contained no black
  flashes during audited ordinary shared combat.

**Final status:** implementation and all exercised automated gates pass.
Physical keyboard/controller hardware, audible playback transitions and
longer manual playtest are still operator acceptance, not claimed by headless
pad-mask and dummy-audio tests. Keep the previous build as rollback.
All test servers and clients stopped; no GitHub commit, merge or push.


## Owner playtest follow-up — 2026-12-24, protocol 17 menu polish

The owner confirmed the visual/battle playtest was good; reported wrong cursor
sound in Character Select/Name/Config, pauses switching characters, and missing
native border styling.

- **Root cause verified from local-disc source:** `START.EMI` and all four
  cached canonical PL groups (PL012/034/015/016) contain type-6 VAB header,
  type-8 SE table and type-7 VAB body entries directed to bank 1. The original
  selector called the full PL/PLP loader during cursor movement, replacing the
  START menu bank with the field character bank. Cross-group remounts also
  yielded long presentation holds.
- The preview now points its actor at the existing decoded local-disc PL
  section and uses the original native sprite/palette/script path. No PL/PLP
  archive, audio bank or overlay is mounted on the supported-disc selector
  path, including Name Character entry and Cancel. Actual field character
  archives are still loaded at confirmed spawn. The former native loader
  remains a fallback if a cached section is unavailable.
- Selector navigation uses the native list/grid cursor cue (common SE 0),
  the existing mapped confirm/cancel cues, and the original held-input repeat
  logic. Native SE audit logged identical START-bank metadata in title,
  selection, name and config: bank 1/VAB 1; SE fingerprint ee7583ca and header
  fingerprint 840fc214. This verifies routing and bank preservation, not
  audible playback of the user's speakers.
- Both selector panes use the original textured 8-pixel `Menu_DrawWindowFrame`
  used by native Name/Config, with native palette interior and aligned list,
  cursor, portrait, centered name and sprite. Original game resolution and
  renderer preserved. Screens inspected for Ryu, Garr, Teepo, Momo and Peco.

### Measured qualification

- Before (`dot-m3-menu-polish/before/run`): cross-group Teepo and Momo
  selection latency 1480 and 1563 ms. Same-group inputs 24–64 ms.
- First cached build (`after/run`): all six selection changes 41–59 ms,
  bank fingerprints stable from title through config. Both before/after
  clients exited 0; Peco field identity and cards unchanged.
- Final textured build (`final/run`): all six changes 26–51 ms, exact
  native menu bank fingerprints preserved through Cancel/reopen, naming,
  config and spawn; Peco natural solo encounter passed with 40 HP/8 AP.
  Exit 0, copied cards unchanged.
- Held Down test (`repeat/run`): five consecutive native repeat selection
  changes in 800 ms, zero preview-loading snapshots, no further change after
  release. Exit 0, copied cards unchanged.
- Separate polished Windows export:
  `godot/build/dot-m3-menu-polish/windows-x64/BOF3.exe`.
  Export, extension smoke, real disc boot exit 0. Source/export game DLL
  SHA-256 `735B1FA966B9F5A614DB7BAB8963F584BFEBAD18CDAED9AF1D1CF705DD83A5A1`.
  Protocol remains 17. Previous export remains intact for rollback.
  Original memory card hashes unchanged; no commit/merge/push.

Audible cursor sound confirmation remains for the owner's playtest. The
regression exercises the user's existing native game data only; no original
game media or audio included in the export.

- Final mixed battle regression (`dot-m3-menu-polish/mixed/garr-teepo`):
  Garr host / Teepo guest actual initial setup, private synchronized turn,
  victory, native result and own field/record return. Both clients exited 0;
  1,235 audited guest frames, 0 black (1,148 active replay frames, 0 black).
  Copied cards unchanged. No battle protocol or replay implementation edits.

**Owner acceptance (2026-12-24 03:30 EST):** Chris confirmed all three fixes are working great (correct menu sounds, responsive selection, and native panel borders). Earlier visual and multiplayer battle playtests were also accepted. Milestone 3 closed locally; no publication.
