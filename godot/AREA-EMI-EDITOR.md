# Breath of Fire III – Godot | Milestone 5: AREA EMI Editor

**Status** — Final Milestone 5 specification. Implementation starts with the source audit in phase 5.1.

## 1. Objective

Deliver a standalone Windows x64 graphical application for creating, opening, editing, validating, saving, and playtesting Breath of Fire III `AREA###.EMI` maps in the native Godot port. A designer must be able to complete the authoring workflow graphically and enter the finished map in the game.

A designer may start from an existing original AREA archive or a blank map. Custom maps are exclusively for ONLINE MULTIPLAYER; offline New Game and Load Game always use the original retail areas. In an online session the server-selected replacement takes priority, while the user's original disc files remain untouched. A shared map contains only the designer's authored data and references to the media which the player already owns; no original game assets are bundled.

Preserve the existing portable native C runtime and game mechanics. Use the native renderer and field logic for authoritative preview and playtest. The editor launches independently of the game.

## 2. User workflow

| Action | Required behavior |
| --- | --- |
| Set game media | Select the same user-owned extracted disc or supported image as the Godot game. Start with the verified US `SLUS-00422` revision. Open media read-only, index AREA archives, and keep paths local to the workstation. |
| Open original | Browse available AREA IDs, preview them, select one and open an editable working document. Original media remains read-only. |
| New area | Start from an empty grid or an explicitly referenced base/template. Select audited dimensions and a supported replacement slot. Populate native geometry, entry points, and art references. |
| Edit | Modify cells, heights, surfaces, objects, NPCs, traversal, triggers, and supported area properties with visual tools. Preview the actual native rendering and inspect source provenance. |
| Save / Save As | Save a reference-only area document into a separate mod/project directory. Save editable state, not a screenshot or flattened map. Reopen it without losing any authored information. |
| Validate | Report missing/dangling references, geometry and memory budgets, broken paths, invalid actor/script references, and unsafe spawn/exit points. Identify the affected cell or object and how to correct it. |
| Playtest | Launch a private local ONLINE test server and the existing Godot native clients with the selected mod set, area, spawn point, and optional preview flag state. Use isolated test accounts and server saves; editable preview remains an independent non-gameplay tool. |
| Enable / disable | The ONLINE server's enabled valid override takes priority over an original area for all connected clients; disabling it restores the original on a clean session. Offline play ignores overrides. No reinstall or disc-file replacement is required. |

For example, open Cedar Woods (`AREA009.EMI`), author a path, and reposition a referenced prop. Save the override in a mod directory, deploy it to the ONLINE server and compatible clients, and enter together through a native field transition. The altered layout uses art loaded from each player's local media.

## 3. File format and non-destructive loading

### Original archives

- Read supported retail `AREA###.EMI` archives according to their entry tables, payload layout, map data, scene and actor records, scripts, palettes, geometry, collision, and associated resources. Index the supported disc using the native media provider and archive catalog.
- Preserve unknown records by reference to the original media. An untouched import must retain native behavior. If an edit would require remapping an opaque record whose dependencies cannot be established, explain the limitation and reject the edit.
- Opening, saving, previewing, and playtesting never overwrite, rename, patch, or write to the original disc, extracted disc directory, or original game save files.

### Reference-only custom AREA files

Use a versioned native-port AREA override container, named `AREA###.EMI` inside a separate mod directory. Its distinct signature identifies it as an override for the Godot native port. Phase 5.1 specifies the header, schema, and loader boundary after tracing native AREA entry. Raw retail PSX export is outside Milestone 5.

Store only:

- target area ID, schema version, required disc variant and source fingerprints;
- optional base AREA reference, with an ordered list of edits or authored map data;
- designer-authored cell/height/geometry, collision, placements, entry/exit and behavior records;
- stable references to native geometry templates, tile/texture/palette sets, object and character sprites, animations, script/scene records, music cues, etc.;
- designer-authored overrides, conditions and variables; dependency list and checksums.

**Do not include** original image pixels, textures, CLUT/palette contents, models, sprites, animation frames, sound or music bytes, original script/overlay code, full native maps, or unmodified archive payloads. Use references or operation deltas, even when importing from an existing area; avoid a flattened or cloned native archive. New authored geometry, rules, coordinates and metadata are permitted. Native asset cache may be transient and local, never included in the shareable map or app package.

This conceptual reference illustrates the required provenance. Phase 5.1 defines its serialized form.

```json
{
  "source_area": 9,
  "source_archive_sha256": "<verified source hash>",
  "resource_kind": "tile",
  "source_record": "<stable native tile identifier>",
  "palette_ref": "<native palette identifier>"
}
```

A reference identifies the source archive, record kind, entry or table index, and resource dependency chain under a verified source layout. Resolve it against the recipient's own compatible game media. Store relative mod paths only. Explain missing, mismatched, or unsupported references before preview or playtest.

Define deterministic serialization and edit ordering. Save editable documents and recovery files atomically in the mod workspace. Validate schema version, ranges, counts, offset arithmetic, and resource budgets before allocation or native handoff. Restrict dependency paths to the selected mod workspace and the read-only media resolver.

### Runtime priority

The mod directory is separate from the game media.

```text
<game-media>/BIN/WORLD00/AREA009.EMI      # original, read-only
<mods-root>/woods-expansion/manifest.json
<mods-root>/woods-expansion/AREA009.EMI   # reference-only override
```

- Resolve the server-enabled override by target AREA ID before starting the original native area load in ONLINE mode only. Offline mode, or an ONLINE world with no matching override, uses the ordinary media path. Phase 5.1 must identify the interception point because native loading uses registered area records and sector-backed EMI requests.
- Use the server operator's ordered mod list, with the first enabled override taking priority. Show the selected file and other mods targeting the same area. If the priority configuration is invalid, ask the operator to correct it before loading. Clients cannot independently choose a different effective map.
- Resolve asset and base references directly from the **original** media, not through the mod resolver, to prevent recursive overrides. Resolve dependencies and validate all limits before changing live engine state.
- Compose the native map bundle, scene/script descriptors and required resource streams **in memory** from authored data and the player's original references. Pass through native loading/rendering/collision and game-logic paths. No need to permanently materialize a native archive containing copied assets. Keep dependencies, remapping, ownership, and buffer lifetime correct across area/battle/archive transitions.
- If a selected override is invalid, present a useful error and refuse the modified load safely. The server operator can disable it and restart the world with retail behavior, subject to compatible saved positions. A client must never silently fall back to retail geometry when the server requires an override. Never partially apply a map.
- A blank map uses a valid replacement slot. Phase 5.1 publishes the supported slots and entry, exit, encounter, save, and callback constraints for each. The source declares `AREA_COUNT = 200` and indexes native tables directly. Independent new IDs and registry expansion are outside Milestone 5. Acceptance requires a playable map authored from blank and a modified original map.
- A blank map defines its own entry, exit, and scenario defaults within the selected slot's verified contract. Leave a slot unsupported when its resident callbacks or required story records cannot safely run with authored geometry.

## 4. Standalone graphical editor

Use a dedicated Godot desktop project under `godot/area-editor/`, sharing a native AREA reader, writer, and resolver with the game. The GUI launches independently and can host an isolated native preview session. An unsaved document can be previewed from a validated working snapshot. The viewport must distinguish the native image from editor-only overlays. Normal editing, validation, and local multiplayer playtest require no paid tools or external network services. The standalone preview may operate without connecting to the server; actual custom-map gameplay is ONLINE only.

### Workspace

- Main viewport: native isometric projection with correct native coordinate scale, depth sorting, sprite/billboard anchoring, palette/transparency and camera orbit/zoom. Additional top-down grid, layer visibility and wireframe/height/collision overlays for precise editing.
- Asset browser: searchable, browse all authorized AREA archives, discover native tiles, textures, object parts and actor art; preview source and palette variants; drag/drop an asset reference from this or another compatible area.
- Layers/outliner: terrain, objects/decorations, actors, collision/navigation, camera/transition/entry markers, triggers/conditions and encounter zones. Selection and editable property inspector.
- Tools: select, multi-select, paint/erase cells, rectangle/line/brush fill, copy/paste within and between editor documents by reference, move/rotate/flip where representable by the native format, height and corner editing, undo/redo, snap, grid coordinates and measurements.
- Save/open/recent documents, new map wizard, dirty-state prompts, keyboard shortcuts, autosave/recovery **in the mod workspace**, and actionable validation panel. Do not require command-line tools for normal workflows.

### Layout and terrain

- Create and resize native-format cell grids subject to the proven engine bounds; change per-cell corner heights, slopes, stairs, floors, walls and terrain transitions.
- Assign native material/tile definitions using source AREA, native tile/texture/CLUT references and supported orientation flags. Author geometry/placements and maintain IDs and native draw ordering.
- Preserve occlusion and floors at different heights. Display collision cells, traversable transitions, ladders, blockers and boundary constraints separately from visuals. Let the designer explicitly edit both.
- Camera/scroll limits, start position and facing, exits and destination area/cell, conditional exits and supported camera settings must be inspectable and editable. Preview the native movement and collision result.

### Props, NPCs and game logic

- Place, move, duplicate, delete/suppress and inspect native area object and billboard references, including interactive objects and NPCs.
- Existing-area actor placement is **not** a simple static list: native setup streams, scene/step records and story flags determine which actor appears and when. Expose object/actor IDs, conditions, positions, facing, native action/script references and known properties.
- Preview multiple user-selected flag states (including no matching condition, branches and conditional exits), with a clear active/inactive indication. Do not change real save flags just to preview a map.
- Existing map modifications preserve original conditions, scripts and callbacks unless the designer explicitly changes a supported record. Use stable record identities, not positional guessing or a static snapshot of actors. An edited map that retains story content must preserve native event triggers, exits and references at all relevant flag states.
- A blank map can configure spawn, linked exits, interactable objects/NPCs, supported native script references or designer-authored declarative actions, conditions and dialogue where supported. Read and reuse original script logic by reference, not copied proprietary script code. Show unsupported native opcodes as read-only/raw-reference; implement source-proven editing of the required operations. Do not run arbitrary external code from map files.
- Area properties include supported encounter zones, encounter table references and native field music cue references. The editor need not create music, sprites, textures, new executable overlays or a full visual scripting language. Native preview/playtest pulls game-owned media directly from its local source.

## 5. Source-first engineering plan

The current source establishes the starting points for the audit.

| Area of the audit | Local references and implications |
| --- | --- |
| Archive identity | The [disc catalog](../config/disc.toml) places McNeil and Cedar Woods under `BIN/WORLD00`. Validate the disc variant, archive identity, and source fingerprint together. |
| Map data and drawing | The [map bundle and arenas](../include/area/area.h), [scene parts](../include/area/part.h), [map renderer](../src/engine/area/map/map.h), and [part drawing](../src/engine/area/map/area_draw_parts.c) define native layout and render behavior. Audit serialized map dimensions separately from the fixed working grids and memory budgets. |
| Setup and interactions | [Setup scripts](../src/engine/area/map/area_setup_script.c), [setup records](../src/engine/area/map/area_setup_record.c), and [cell hooks](../src/engine/area/map/area_run_cell_hook.c) drive conditional entities and callbacks. Audit supported edits and preserve opaque dependencies. |
| Area entry and cross-area behavior | [Area IDs and load records](../include/area/map.h), [native area entry](../src/engine/state/mode/game_area_change.c), and [area links and music selection](../src/engine/area/map/area_link_request.c) show that the archive alone does not define an area's behavior. Inventory resident exits, encounters, script tables and callbacks as well as archive entries. |
| Loading and preview | Trace the [EMI loader](../src/engine/emi/loader/emi.c) and [hosted runtime](runtime/runtime.cpp) through the Classic disc provider and native overlay registry. Keep the authored data path separate from executable overlay activation. Prove the same native lifetime and handoff behavior across field transitions and battle return. |

| Phase | Deliverable / gate |
| --- | --- |
| 5.1 Format and contract | Audit supported archives, known and opaque records, safe limits and replacement slots. Specify the reference-only schema and native loading boundary. Use a read-only prototype to compare untouched import with the original native load. |
| 5.2 Shared AREA library | Read original EMI; expose typed, editable records; resolve/revalidate references; serialize authored data; round-trip unchanged and edited documents. Establish provenance/asset budget checks. |
| 5.3 Standalone GUI | Complete the workspace and visual editing tools, including native map/flag-aware actor preview and cross-map asset references. Usable save/open/undo/redo with clear diagnostics. |
| 5.4 Native and ONLINE integration | Server-authoritative override lookup, manifest compatibility, in-memory materialization, replacement-slot handling, and native playback with collision, interactions, flag-dependent placement, encounters, and transitions. Integrate private ONLINE playtest launch and save compatibility. |
| 5.5 Qualification | Full acceptance matrix below, original media/save hash proof, no original assets in custom files, Windows standalone export, updated game build and user documentation. |

### ONLINE-only deployment and compatibility

- Custom AREA overrides are exclusive to ONLINE MULTIPLAYER. All offline gameplay, including New Game, Load Game, and field transitions, continues to use original retail areas and existing offline save semantics. Editor-only native preview is permitted, but not an offline playable mod mode.
- The ONLINE server defines the active ordered mod manifest and effective AREA replacements. The server and clients agree on the manifest/schema version, effective AREA IDs, authored override digests and required original-media fingerprints before admitting a player to a modified world. Each client resolves art and native resources locally from its own matching media. A missing or mismatched map/dependency is reported before entry; no silent fallback, divergent collision or client-selected replacement.
- Minimal deployment may use the same reference-only package installed manually on the server and clients. No original game assets are transferred. Automatic download, public mod discovery and live hot-reload are not required. The server must not run arbitrary code from custom maps.
- Use the existing ONLINE session, travel, native battle and account-save mechanisms. Prove that both clients see and traverse the same effective geometry, entry/exit behavior and relevant conditional placements, and preserve shared battle join/return behavior. Keep map identity stable for the duration of an active world; activate changed manifests at a controlled restart.
- Bind ONLINE saved map positions to the world/mod manifest identity. When a map is removed or revised, select a source-verified valid recovery position or report the incompatibility before loading instead of restoring stale coordinates. Maintain account rewards and character state; do not overwrite offline saves. Test in a private local ONLINE server with isolated fixtures, never production accounts.

## 6. Acceptance sheet

Run with actual authorized game media, multiple native areas (at minimum McNeil `AREA000.EMI`, Cedar Woods `AREA009.EMI`, plus a structurally different multilevel or conditional map selected from the source audit), and an isolated test workspace.

| Check | Required pass |
| --- | --- |
| 01 Standalone | Launch editor independently; choose media; enumerate supported AREA archives; open, inspect and edit them graphically. Missing/wrong revision is explained. |
| 02 Faithful original | Unedited imported area resolves and renders against native game results at multiple cameras/flag states; compare map/collision/actor/exit records; no omitted or fabricated native records. |
| 03 Create | Create a map from blank in an audited replacement slot. Author geometry and collision, reference native art, place an NPC or prop, and define a valid spawn and exit to another area. Save, close, and reopen the document. Enter and traverse it with two ONLINE clients via the native Godot runtime. |
| 04 Edit | Modify an existing area via reference-only deltas: movement/collision matches edited terrain; change prop/actor and exit without breaking untouched original behavior. Test conditional NPC and trigger in at least two flag states. |
| 05 Materials | Borrow compatible tiles, textures/palettes and props from multiple original areas; render with correct palette, UV, transparency, depth and animation. Validate VRAM/native limits; fail invalid references cleanly. |
| 06 Round trip | Reopened saved document retains all authored values/conditions, undo/redo and Save As work; re-export deterministic semantic data and stable references. No asset bytes silently serialized. |
| 07 Priority | In ONLINE mode with no override, retail map loads; enable and enter modified map on both clients; change server priority with two conflicting overrides; disable both at a controlled restart and restore original behavior. Missing/corrupt/mismatched dependencies are blocked with a clear error before admission; incompatible saved locations recover safely. |
| 08 Shareability | Deploy only the saved mod files to a private ONLINE server and two clean client installations with compatible original game media. Resolve and load successfully without original assets bundled, absolute paths or donor cache. Without media, refuse the original-art preview/load. Deliberately mismatch one client's package and verify admission is refused. |
| 09 Preservation | Compare SHA-256 hashes of the original image or extracted AREA files and the original offline memory cards before and after editor use. Inspect the shared package for authored records and reference metadata, and verify that it excludes native archive payloads, media, and local caches. |
| 10 Native behavior | Test paired ONLINE walking, collision, climbing where applicable, interactions, transitions, camera occlusion, encounters, shared battle join and battle-to-field return. Save and reload using isolated server accounts; disconnect/reconnect and verify compatible return positions. Validate replacement-slot entry and return links. |
| 11 Regression | Launch ordinary offline New Game and Load with ONLINE overrides configured; verify exact original areas and no modded save discovery. Verify unmodified ONLINE sessions retain existing behavior and test private ONLINE playtest isolation from ordinary accounts. |
| 12 Release | Ship a standalone Windows x64 GUI export and compatible Godot native client/server build. Include a quickstart, the versioned format specification, an example reference-only map authored during testing, deployment instructions, automated codec/resolver/compatibility tests, and reproducible two-client native playtest evidence. |

**Milestone complete** when the standalone editor can author a new playable area, edit an existing playable area, save and reopen both, resolve their references from the user's original media, and apply and disable the overrides in a two-client ONLINE session while preserving original files and unmodded offline gameplay.

## 7. Decisions due in phase 5.1

- Publish the supported archive variants, audited replacement slots and budgets, and source-verified editable record types.
- Specify the override schema, reference identities, deterministic edit rules, native loading boundary, server manifest compatibility and saved-position recovery contract. Prove unchanged-import parity before enabling edits.
- Choose the third qualification area and identify the flag-dependent setup, transitions, geometry, and encounter behaviors it exercises.

Other platform exports, independent area IDs, raw retail PSX export, offline modded gameplay, automatic ONLINE mod distribution, public mod discovery, live hot-reload, an arbitrary script compiler, a new art pipeline, and a story campaign editor are outside Milestone 5.

### Standalone authoring checkpoint (multiplayer deferred)

On December 25, 2026, Chris deferred multiplayer playability. Continue the standalone authoring scope in [AREA-EDITOR-STANDALONE.md](AREA-EDITOR-STANDALONE.md). Prior native receipts remain tied to their exact tested revisions; do not promote a new game/server package from editor-only evidence. Custom maps remain ONLINE-only.
