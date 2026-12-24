# BOF3 Native Godot Port | ONLINE multiplayer

## First playable session

**Milestone 1 succeeds when two players choose ONLINE after pressing Start, appear together in AREA000.EMI and see each other walk, turn and stop.** The first player can explore alone while waiting for the second.

### What the player sees

| Step | Required behavior |
| --- | --- |
| Press Start | Show **ONLINE** as the last choice in the native main menu. Keep the existing default selection and save-dependent Load behavior. |
| Select ONLINE | Use the usual Up, Down, Confirm and Start controls. Confirm once to join. Show brief connection or loading feedback only while needed. |
| Enter McNeil | Go directly to `AREA000.EMI` as the default player. Skip naming, character selection, save selection, story intro, lobby and room selection. |
| Walk together | Each player controls one local character and camera. The other player appears in the same world coordinates when in view. Players can pass through each other. |
| Leave | Use the host's existing Escape or window-close behavior. Release the slot and remove the departing player. The remaining player keeps control. |

### Design decisions for the prototype

Use the shared-room model of Phantasy Star Online. A separate headless Godot process hosts one room on **127.0.0.1:7000** over ENet. Start it once before testing. Run two game processes on that PC because the [host](README.md) permits one native session per process. Neither player hosts the other.

The proposed default is **young Ryu** alone, using the native field sprite and default stats on both clients. The two-player limit, loopback address, avatar and timing values are prototype defaults. Keep them together in configuration. No account or save is required.

### Scope boundary

The server owns membership. Each client simulates its own movement, terrain collision and camera. Share only presence and visible motion. Keep both players in McNeil. Defer combat, chat, trading, parties, synchronized NPCs or quests, persistence, other areas and public hosting.

## Native menu and safe spawning

**Make single-client entry reliable before adding remote players.** A successful archive load alone cannot establish that the player is visible, standing on valid ground or free to move.

### Add a real third menu action

After `Title_Leave`, the [Start menu](../src/overlays/menu/start/08/menu_camp.c) handles input in `Menu_CampChoicePick` and dispatches in `Menu_CampChoiceEnd`. Replace the hosted build's binary toggle with an ordered list of enabled actions. With a save, show New Game, Load, ONLINE. Without one, show New Game, ONLINE. Wrap navigation and consume the confirming press once.

[Menu_DrawTitleChoices](../src/overlays/menu/start/08/menu_name_entry_screen.c) has two sprite rows. Draw ONLINE with the native font, matching spacing, highlight and fade. Never index a third sprite. Keep the original two actions and the disc picker intact.

### Enter the field without a save

1. On server acceptance, create disposable play state. Reuse [Party_InitDefaults](../src/overlays/menu/start/08/menu_start.c), set the sole field leader to `CHAR_ID_RYU_YOUNG` and load its sprite. Skip the opening scenario. Disable card writes and discard this state on exit.
2. Set the temporary entry to `AREA_ID_MCNEIL` (0), the assigned slot's X/Y and an eight-way facing. Follow [Game_NewGame](../src/engine/state/mode/game_update.c) through [Game_RequestAreaChange and Game_EnterArea](../src/engine/state/mode/game_area_change.c). Preserve map setup, collision and camera updates. Gate story triggers, exits, encounters and save menus while online.
3. Clear `AREA_ENTRY_MAP_LOADING` (0x80). With this bit set, [Game_SpawnParty](../src/engine/state/battle/game_battle_start.c) can place only the scroll target. The [scripted McNeil shot](../src/overlays/scenario/scena01/00/mcneil.c) at (21, 19) is a survey reference, **not a verified spawn**.

### Calibrate two spawn slots

Use a debug readout of leader XYZ, cell type and facing to walk-test and record two nearby, distinct points. Store each slot's X/Y in native 16.16 units and facing 0–7 in one versioned area profile. Give each slot separate alternates to prevent overlap.

Validate after map data loads and **before** party placement. Check bounds including the height sample footprint before any terrain read. Require open ground, a walkable neighbor and no exit, hazard or trigger. Derive Z with `Area_HeightRead`. Recheck for NPC overlap after setup.

After setup, check actual leader XYZ, visibility, camera framing and movement control in field mode. If invalid, try a bounded list of prechecked alternates for that slot, resetting leader and camera together. Log requested and actual poses. If none work, leave with a spawn error. Send **READY** only after validation. Both slots must be visible from either starting camera.

## Client and server contract

**All network traffic goes through the local server.** The client owns input, simulation and drawing. The server needs no game data, native runtime, map loader or save files.

### Cross the native boundary once per frame

| Owner | Proposed responsibilities |
| --- | --- |
| Godot main thread | A new `OnlineSession` under [main.gd](project/main.gd) connects, polls ENet, tracks deadlines and interpolates remote poses. Keep networking active when the window loses focus. Clear local input as usual. |
| GDExtension | Extend [BOF3RuntimeNode](bridge/runtime_node.cpp) and the [versioned C interface](runtime/lifecycle.h). Queue selection, enter, ready, error and leave events in order. Exchange only the latest pose per peer in bounded, thread-safe buffers. Tag each attempt to discard late events. |
| Native worker | Own all game memory. Sample `g_Game.members[0]` after movement in [Area_RunFrame](../src/engine/area/map/area_frame.c). Submit a separate visual record beside `Area_QueuePartyDraw` before scene drawing. Never call Godot or wait on the network here. |

### One room, two slots, protocol v1

| Message | Direction and behavior |
| --- | --- |
| HELLO / ACCEPT | Client sends protocol, area 0 and spawn profile version. Server checks compatibility, reserves a free slot and returns a fresh session ID and slot. Reject mismatches or a full room with a reason. |
| READY / JOIN | Client sends its validated first pose. Server sends the newcomer a roster with current poses and announces the newcomer to existing players. Only ready players appear. |
| POSE | Each ready client sends at 20 Hz, even at rest. Server labels poses by connection and relays to other ready clients. Send sequenced, unreliable updates. |
| LEAVE / LEFT | On departure or timeout, free the slot and notify remaining peers by session ID. Use reliable ordered delivery for all control messages. |

A pose contains a rising sequence number, signed 16.16 world X/Y/Z, facing 0–7 and idle, walk or run. Validate sizes, ranges and message order. Ignore self, unknown IDs, duplicates and old sequences. Never transmit inputs, pointers, saves or sprite data. Keep only the latest pose per player on the server.

### Draw the other player

Create one visual proxy per remote ID using local sprite resources. Interpolate about 100 ms behind receipt time, hold the last pose on gaps and snap on first sight or relocation. Use native camera projection, depth sorting and clipping. Keep proxies outside party slots, collision, scripts, interactions and camera targeting. Remove proxies and samples together on LEFT.

## Build order and acceptance tests

**Run one server and two independent clients with separate test save directories.** Record the build, spawn profile, assigned slots, actual positions and both windows for the same test run.

### Implementation order

1. Add a hosted-only feature flag and menu action. Test direct entry with a development stub assigning each slot in turn. Verify and record the two spawn points before enabling networking.
2. Add the bridge and render a synthetic moving peer. Check depth, facing, independent animation and camera rotation. Preserve the native draw queue limits and restore actor context.
3. Replace the stub with the local server and session client. Package the new scripts, add a headless server entry point and document launch commands. Leave the retail matching path and standalone Classic behavior unchanged.

### Failure handling

Allow 5 seconds to connect and 30 seconds to reach READY after acceptance. Keep a one-second heartbeat in both directions, including during loading. Reclaim the slot after 5 seconds of silence or on explicit disconnect. On refusal, timeout, failed spawn or server loss, clear the session, show the reason and return to the post-Start menu for retry. Never silently start New Game.

### Pass criteria

| Test | Observable result |
| --- | --- |
| Menu and saves | With and without a save, ONLINE is selectable by keyboard and controller. New Game and Load still work. Existing save contents stay unchanged. |
| Spawn recovery | Force an out-of-bounds point and a blocked point. Each recovers safely. Exhaust all alternates and verify a clear error with no player advertised. |
| Late join | A moves, then stops. B joins. Within 1 second of B reaching READY, both see exactly one other player at the correct location when in view. Neither sees a duplicate of itself. |
| Motion and camera | Alternate focus. Walk, turn, run, stop, pass behind scenery and return from offscreen. Both views agree on position and facing. Stopping settles within 250 ms on loopback. |
| Disconnect and retry | Close B, rejoin and repeat three times. A stays playable with no stale copies. Kill B abruptly and verify removal within the timeout plus one heartbeat. |
| Server and isolation | Try an absent server, a third client, a version mismatch and server shutdown. Verify reasons and retry. Cross an exit and attempt an encounter. Both clients stay in area 0. |

**Release gate.** Record a passing two-client run and the verified slot coordinates. Keep the existing [host lifecycle checks](README.md) passing. Later features can reuse the session IDs and roster while adding separate messages and authority rules.
