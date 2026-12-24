# Milestone 5 development checkpoint (2026-12-24 14:14 EST)

Status: **partial implementation / editor preview only**. The governing spec is
`AREA-EMI-EDITOR.md` (ONLINE MULTIPLAYER only). Do not mark the milestone complete.
No GitHub push, production server migration, or normal Godot project DLL replacement.

## Baseline and additions

- Worktree: `feat/godot-platform-connections`, base HEAD
  `9983285735024b96163570a532ccdec715b1a7a9`. Existing local Milestones 2–4 work
  remains uncommitted. At start of M5, current ONLINE protocol was **19**, native
  exchange ABI 10, bridge API 9. Do not regress to older protocol 18.
- Standalone source project: `godot/area-editor/project.godot`.
- `area_catalog.json` derives 200 retail archive paths, lengths and SHA-1 values from
  `config/disc.toml`. `area_load_addresses.json` derives stable AreaLoad addresses
  from the 200 `HOOK_AREA_LOAD_REF` entries in
  `src/engine/actor/task/actor_owner_run.c`. Neither contains game art or code payloads.
- `area_codec.gd` verifies original US executable SHA-1 and each AREA archive SHA-1;
  parses the container, TOC and raw map bundle; exposes signed heights, byte code
  and tile descriptor index. Version-1 JSON `AREA###.EMI` documents contain only
  source hash, target/base ID, ordered authored corner deltas, and optional
  authored solidity on original rendered open cells. No raw payload is serialized.
  Same-size in-memory composition preserves all original non-map bytes.
- `native_tiles.gd` reads original type-3 32x32-word sector uploads and original
  palette rows; decodes cell tile UVs, rotations, 4/8-bit palette indices and
  brightness according to native source. Swatches and top/iso views are **diagnostic
  terrain only**, not a faithful native scene: no animated palettes, stacked
  quads, walls/props/actor sprites or authoritative occlusion/camera yet.
- `area_program.gd` reads retail `AreaLoad` and 12-byte exit records, 10-byte
  conditional choices, scans setup records with native lengths and branch
  boundaries, exposes source-addressed actor placement candidates (types 0–11).
  Conditions are structural annotations only. Scene flag rows, F9/FA scenario
  context, if-chain first-match execution and state-specific actor behavior must
  be evaluated through the actual native path before claiming flag parity.
- `main.gd`/ `map_grid.gd`: independently launches; media chooser, 200-area list,
  top/iso diagnostic art/height view + zoom/pan, signed corner edits, bounded
  height brush, undo/redo, copy/paste/restore authored values, authored open
  floor solid toggle, read-only exit and candidate spawn markers, native source
  asset browser (cross-AREA browse; no cross-AREA placement yet), atomic Save As,
  deterministic open/save, original media write protection and dirty prompts.
- `area_manifest.gd`: validates ordered package directories, rejects unsafe names,
  invalid or missing original media/document, computes exact effective-map
  manifest SHA-256 and deterministic conflicts (first package wins), and checks
  matching identities. **Not wired into server/client** yet.
- Native audit only: `src/engine/emi/loader/emi.c` calls
  `HOOK_ONLINE_AREA_COPY_RECEIPT()` after actual type-zero `EMI_SectorCopy`.
  Hook macro in `include/hooks/online.h` is a no-op outside hosted native build.
  `Online_AreaCopyReceipt` in `godot/runtime/online_game.c` emits FNV-1a size and
  dimensions at map completion only with `BOF3_M5_AREA_AUDIT=1`; no bytes exported,
  no patch application. The staged DLL was built from current tree; normal DLLs
  were not replaced. Retail byte matching gate not executed (no matching change
  intended; verify before merging).

## Evidence

Actual local extracted media: select the directory containing SLUS_004.22 and BIN.
Source read-only; editor test documents and account/saves written only under
`godot/build/dot-m5-*` isolated directories.

- **All 200** original AREA archives verified against source catalog; 200 raw
  type-zero map payloads at `0x80104000`: 194 slot 12, 2 slot 8, 1 slot 13,
  3 slot 15 (zero-based). All 1,263,531 cell entries parsed, map widths 10..222,
  heights 30..250, largest bundle 84,584 bytes. 200/200 unchanged bundle and
  full in-memory archive roundtrips byte identical; authored edit roundtrip and
  exactly one changed signed corner byte; authored solid changes exactly one
  original open code byte, restored to original. Three qualification sources:
  AREA000 McNeil, AREA009 Cedar Woods before Nue, AREA023 Mt Glaus.
- `test_codec.gd` all 200 passed; deterministic resave, malformed/mismatched refs,
  duplicate and out-of-range height rejection, media path refusal, original hash
  unchanged; reparse composed in-memory archive; verify non-map prefix/suffix.
- `test_program.gd`: 200/200 local AreaLoad/exit inspection, 14 conditional links,
  200/200 bounded setup structure terminators, 5,287 setup records (includes
  nonactor controls and non-positionable records). Not a live actor validation.
- `test_art.gd`: nonzero source descriptor swatches McNeil 476/476; Cedar 303/303;
  Mt Glaus 395/395. No unresolved swatches in these samples; no claim of scene
  fidelity. Actual GUI captures in `godot/build/dot-m5-editor-preview/`
  (`cedar-preview.png`, `cedar-iso-preview.png`), inspected visually.
- `test_editor.gd`: actual scene open, authored cell edit, brush undo/redo,
  save/reopen, solidity toggle & restore, source asset browse across areas PASS.
- `test_manifest.gd`: two conflicting packages; order and digest reproducible;
  reversal changes effective map/digest; wrong, missing and unsafe package
  rejected, no-mod manifest pass.
- Native provider build: `godot/build/dot-m5-native-audit/build.log`; stage project
  contains test_m5_native_audit.gd. Private ONLINE account created and traveled
  McNeil -> Cedar Woods, client exit 0, server left cleanly:
  `godot/build/dot-m5-native-audit/audit-696aa354/client.log` and server.log.
  Original file payload FNV-1a equals real native map copy receipt:
    - AREA000 65,232 bytes, 100x80: 8674b381 / 8674b381
    - AREA009 35,156 bytes, 90x50: ad0717e5 / ad0717e5
    - AREA023 original 65,368 bytes, 80x102: 3a59246f. Third area not natively
      reached yet. ONLINE currently only permits 0 and 9; do not bypass travel to
      manufacture an acceptance pass.
  This proves initial unedited data-load parity for two areas; no altered map
  has been admitted or played.
- Windows editor preview export rebuilt in an isolated build folder, no
  proprietary game assets included; current candidate: `godot/build/dot-m5-editor-candidate/BOF3-Area-Editor-Preview.exe`, SHA-256 `4B04CC96A83AC1F0964D9E6EEC72E3681F43167B41255E4A5DB6A3C80F0CB29E`, packaged boot exit 0. Requires authorized extracted US media. CUE/BIN
  editor import remains to be connected via existing Classic media provider.

## First unresolved boundaries and concrete next work

1. **Native data materializer and map lifetime:** hook above is proven at the
   earliest map data boundary, but game entry also selects compiled/native
   `g_AreaLoads[area]`, then initializes renderer, calls
   `Area_RunSetupStream`, resident callback and area link/encounter logic.
   `Game_EnterArea` reloads only if ID changes; combat audio reload explicitly
   sets `g_EmiStreamFlags |= 0x20`, so the loader skips type<6 map and program
   entries. Audit normal entry, same-ID restoration, field return, server
   disconnect/title reset before activating typed maps. Classic's extracted
   provider rebinds slot LBAs in `CFileDisc::BindSlotLbas`, so do not assume
   source catalog physical LBA before bind.
2. **Native geometry/resource ownership:** `AREA_MAP_GRID` indexes tile words
   in `AREA_MAP_TILES`; `Area_BundleApplyObjects` and `Area_ApplyCellPatches`
   mutate the referenced tile words and per-cell geometry/codes under conditions.
   Reusing another cell's descriptor index without unique dependency relocation
   aliases later flag patches and can change multiple cells. Do not implement
   a blind tile-index paint. Need typed tile chain, cell/object record and UV
   indirection and budget accounting; cross-AREA resources require VRAM/CLUT
   remapping, not copying a palette or tile ID. Blank maps require audited slot
   behavior, replacement exits/setup/scene references and source-owned context.
   AREA009 is a candidate (two exits, null callback), but **not yet an approved
   blank slot**. AREA023 is a candidate multilevel conditional qualification map.
3. **ONLINE agreement and account saves:** current protocol 19 only allows
   McNeil/Cedar Woods. Add client/server world identity negotiation before
   authentication/admission, using the validated manifest; clients with missing
   dependencies must fail before loading. Resolve original donor data at local
   verified media, preserve unmodified ONLINE and all offline gameplay. Scope
   server-side save manifest identity/recovery, guest join and battle return.
   Do not expose a mod flag via environment that allows a single mismatched
   client to play. Keep changes staged and test both clients. Genuine native
   data lifetime / cross-area relocation and persistent world-state architecture
   merit focused SOL HIGH review if needed; no HIGH call made for M5.
4. GUI still needs true native preview, native objects/NPC edit and conditional
   flag evaluation, supported new-map construction, cross-art placement and
   fully qualified traversal/edit tools. Editor terrain visualization is not
   the game's actual camera/renderer; never use diagnostic swatches as acceptance
   evidence. Full M5 phase 5.1 parity (including multiple flags and third map),
   phases 5.2–5.5 and all spec acceptance gates remain open.

## Run tests

From repository root in PowerShell (assuming Godot 4.8 installed beside repo):
```powershell
$disc = '<user-owned extracted disc directory>'
$godot = '../godot48/Godot_v4.8-stable_win64_console.exe'
$out = (New-Item -ItemType Directory ("godot/build/m5-check-" + [Guid]::NewGuid().ToString('N'))).FullName
& $godot --headless --path godot/area-editor --script res://test_codec.gd -- $disc $out
& $godot --headless --path godot/area-editor --script res://test_program.gd -- $disc
& $godot --headless --path godot/area-editor --script res://test_art.gd -- $disc
& $godot --headless --path godot/area-editor --script res://test_editor.gd -- $disc $out
& $godot --headless --path godot/area-editor --script res://test_manifest.gd -- $disc $out
```
Store work only in the local Godot checkout. Do not advance DEV297 or alter live
ONLINE accounts/saves. Resume with the first unresolved native and ONLINE seams,
keeping source-only qualifications separate from full native gameplay evidence.

## Continuation checkpoint (2026-12-24 14:49 EST)

**Status: functional ONLINE-only terrain-edit playtest candidate. Milestone 5 is
not complete.** The earlier editor preview remains valid; this section supersedes
its "no native override" status. This work is local only on the same unmerged
checkout; do not replace the normal DLLs or publish until qualified.

### Implemented

- Protocol **20** adds a 32-byte world manifest digest to the authenticated
  request (53 words). Server validates ordered packages and local source
  fingerprints at startup; client independently resolves the same original
  media and canonical documents before authentication. Existing empty worlds use
  the all-zero retail digest. A mismatch returns an explicit error before
  account creation or loading. Package list is selected by the server operator,
  and the manually installed client list must match; no assets or map payloads
  travel over the network. The manifest remains fixed for the server lifetime.
- Canonical editor reader/manifest files and catalog mirrored into the game
  project by `godot/sync-area-library.ps1`; `-Check` verified identical hashes.
  No proprietary archive bytes are in saved packages. V1 supports typed signed
  corner edits and original open-floor solid overrides, in replacement slots 0
  and 9 (the existing ONLINE area registry). Other slots remain editor-only.
- `online_world.gd` resolves a validated snapshot on both server and client.
  The client sends only local in-memory original and modified map bundles
  across the bridge-worker boundary. `bof3_prepare_world_v1` compares the
  original bytes with the actual Classic media provider (not just editor path)
  and checks same-size edits, interior coordinates and permitted code types.
  `bof3_online_install_area_v1` stages on the native worker in AUTH; no field
  map is changed until admitted ONLINE gameplay. At the actual type-zero EMI
  map completion, the loader compares the original bytes, applies the complete
  validated map buffer, and records its area and application. Spawn entry
  refuses mismatched or absent required materialization. The map survives
  native audio-only reload (no map copy) and is re-applied on a genuine area
  reload. Frontend/offline clears the mounted state; new/load game forces
  native area reload. No retail or executable overlay or VRAM content is
  written to the user's media. Authored map data is memory-only during play.
- A native geometry audit initially proved the new floor code was 16 and
  blocked but the separate original width table still gave 13. Corrected at
  the actual shared consumers: `Area_GetWidth`, `Area_CheckReach`,
  `Area_CanStepBetween`, via hosted ONLINE hooks in
  `src/engine/area/map/area_width.c`,
  `src/engine/area/collision/area_reach.c`,
  `include/hooks/online.h`, `godot/runtime/online_game.c`.
  Only authored cells still solid after native setup participate; width at a
  new solid is zero, native footprint bounds reject intersecting solid cells,
  native steps reject authored endpoints/corner crossings. The original
  nibble table is not blindly rewritten. Full height/slope and reach-table
  reconstruction for blank/relocated layouts remains unqualified. Native
  matching builds retain no-op/PORT guards; retail byte matching not executed.
- `online_accounts.gd` atomically binds current and backup card revisions
  to the world identity in the existing journal. Legacy cards are retail.
  A world change rejects the saved position without changing the character,
  rewards or card; no forced arbitrary recovery coordinate. The user can
  restore the original world to resume. No production account migration.
  Explicit BOF3_SAVE_DIR now outranks configured per-card overrides so private
  playtest never accidentally opens a user's configured original save cards.
- Standalone UI: Validate document, Private ONLINE playtest, Stop private
  playtest. `playtest.gd` saves an immutable reference-only working snapshot
  in a unique local app-data test workspace, starts the packaged private
  loopback server on its own port, and starts two client windows with isolated
  card directories, accounts and certificate. No real recent-login storage.
  It uses current working edits, not only the last saved document. A client
  auto-requests ordinary dev travel to the selected online-compatible area
  only in private playtest mode after initial durable save. Existing native
  spawn profiles are used; arbitrary entry points/flags are not yet editable.

### Evidence, exact paths and outcomes

- Final local candidate:
  `godot/build/dot-m5-integrated-v2/BOF3-Area-Editor-Preview.exe`
  SHA256 E4ED2B92FAB52AD6748BA62EE0226649E0A8256983F559BBC9D626895C7F14F1.
  Keep the adjacent `runtime/` folder intact, containing
  `BOF3-Online-Playtest.exe` plus its native DLLs.
  Native executable SHA256 EFCAF0985DC7BC6A99B0D6E6D1208DB70A3AF15E6834256ACAA95F3033B74688.
  Staged builds and exports passed. The existing production/project DLLs were
  not overwritten. Source code and catalog, not raw game assets, are exported.
- `test_codec.gd` rerun: 200/200, 1,263,531 cells, zero failures.
  `test_editor.gd`: PASS including validation and private snapshot.
  `test_m5_world_wire.gd`: mismatching retail/different digest rejected
  before creating an account; matching manifest accepted.
  `test_online_accounts.gd`: journal/retail regression and custom-world
  saved-position rejection, matching-world character image unchanged PASS.
  Evidence in `godot/build/dot-m5-world-candidate/negative-tests`.
- First real two-client modified Cedar Woods playtest
  (`godot/build/dot-m5-world-candidate/playtest-1`), both exit 0.
  Both loaded base McNeil hash 8674b381 and modified Cedar hash 083e5bae, saw
  each other, started an encounter, joined/declined/reopened, selected native
  guest menus and completed a shared turn. This is actual native gameplay,
  not swatch rendering, not a copied video feed.
- Full victory run `godot/build/dot-m5-world-candidate/victory`: host pass,
  guest failed at round 3 replay boundary (expected e81773 actual 94e316).
  Guest recovered by reloading the correct edited AREA009 (083e5bae), not
  retail. Protocol-19 unmodified baseline control in
  `godot/build/dot-m5-integrated-candidate/baseline-victory` passed both.
  Traced exact edited-world repeat in
  `godot/build/dot-m5-integrated-candidate/victory-repeat` passed **both**
  native victory/result screens and return to own field pose, result 7 EXP,
  native boundary hash 24b86b matched at round 6. Actual host/guest result
  captures inspected. The intermittent original failure remains unresolved;
  do not assume either the mod or baseline caused it. Keep trace/failure logs.
- Authored solid and height fixture from source AREA009: cell (50,30),
  expected 16 code, corner1=22, height sample 672; merged FNV 153a427b.
  `godot/build/dot-m5-integrated-candidate/solid-native-test`: creation,
  ordinary travel, native post-setup cell matched, clean quit and fresh login
  at same map and position, BGM cue 10 on resumed Cedar. Original width=13
  revealed separate reach-table issue.
  Corrected final candidate `godot/build/dot-m5-integrated-v2/geometry-retest`:
  reconnected copy of private account, map hash 153a427b, native
  code=16 blocked=1 width=0 height=672 corners_match=1 reach=0 step=0,
  exit 0 and durable server save. No special-casing that coordinate.
- Final normal retail protocol20 auth wire PASS (one DTLS close warning after
  fixture disconnect; no auth failure). Offline native New Game menu/setup
  with custom-mod configuration present: phase OFFLINE, network id 0,
  PASS using empty isolated cards. Full offline saved-game gameplay parity
  and third-map runtime still not qualified.
- Earlier packaged GUI smoke exit0 and actual launcher fixture started
  private packaged server and both native clients headless
  (`M5_GUI_PRIVATE_PROCESSES true workspace=true`), then stopped all three.
  File names and current final build verified. Original sources read-only;
  all test account/card paths separate from owner originals.

### Remaining Milestone 5 acceptance work (not optional)

1. Complete real native editor preview and slot qualification beyond 0/9,
   including multilevel/conditional AREA023 and several camera/flag states.
   Native rendering currently only in private playtest windows, editor viewport
   remains diagnostic swatches. Add same media-provider CUE/BIN read support.
2. Build source-proven new/resize map path and stable native geometry/UV/cell
   chain relocation with resource and width/reach budgets. Original map grid
   indices are mutable by `Area_BundleApplyObjects` / `Area_ApplyCellPatches`.
   Do not implement blind donor tile-index aliasing or guess the width table.
   Reach and native field-solid consumers now respect authored added solids;
   generalized height-dependent reach and new layout width encoding remain
   unresolved.
3. Source-owned prop/NPC/exit editing. `Area_RunSetupStream` ->
   `Area_RunSetupRecords` -> `Area_RunSetupRecord` dispatch has 0..E types;
   `Area_RunSetupBranch` F0/F1/F4/F9/FA and chain first-match semantics. For
   compiled/native setup streams, establish source offset/record identity and
   verify actor placement with actual game-state conditions before patching.
   No raw executable overlay mutation. Cross-area art placements still need
   VRAM+CLUT dependency remapping.
4. Finish authoring tools, native scene preview, actual conditional actors,
   authored exits, entry settings and blank-map creation. Complete full spec
   acceptance for two clients in blank + modified original maps and validate
   movement (including slope collisions), encounters, all transition and
   save/recovery paths. Intermittent battle fingerprint mismatch remains a
   reasoning blocker despite passing repeat; do not promote as deterministic
   qualification until reproduced and resolved. Preserve prior normal game.
5. Practical next work for focused SOL HIGH review, if authorized/available:
   native tile chain/CLUT relocation, original reach nibble encoding and
   source-stable actor record hook, followed by intermittent replay divergence.
   No HIGH model was used in this continuation.

### User playtest quickstart

Run the candidate editor executable above, select the extracted US disc folder,
open AREA000 or AREA009, adjust an interior corner or toggle an original open
floor's solidity, then Validate and Private ONLINE playtest. Create two fresh
private accounts in the two local windows. They will enter the selected map
using the current native spawn profile. Close clients normally to retain
private progress, then Stop private playtest to stop the isolated server.
This is a development preview, not a release or replacement of the normal game.

### Final follow-up gates (14:51 EST)

- Final v2 packaged launcher retested: private server and both packaged headless
  native clients were running, generated only private workspace files, then
  all were stopped. Receipt M5_GUI_PRIVATE_PROCESSES true workspace=true.
- Native offline Load Game verified with a **copy of the generated private
  account card** (not the owner's save): while woods_solid was configured,
  the native loader read AREA009 FNV ad0717e5 (original), no override applied,
  phase OFFLINE network id 0. The isolated card SHA256 was unchanged. Receipt
  godot/build/dot-m5-integrated-v2/offline-card-proof/client.log. This closes
  the focused Cedar offline load isolation check, not entire offline-game
  regression coverage.

- Final v2 paired solidity-map regression: both actual native clients loaded
  identical AREA009 153a427b and reported the same authored cell code=16,
  blocked=1, width=0, height=672, corners_match=1, reach=0, step=0.
  Both visible in McNeil, traveled to Cedar, native encounter detected,
  guest join/decline/reopen and ability/item menus passed, independent
  guest command lock and shared turn passed, both exited 0. Receipt
  M5_PAIR_SOLID_PASS, logs in godot/build/dot-m5-integrated-v2/pair-solid.
  This is a focused terrain-only qualification, not all M5 acceptance.

## 2026-12-24 15:36 EST continuation checkpoint — protocol 21, native actor moves

Local branch/HEAD unchanged (`feat/godot-platform-connections`,
`9983285735024b96163570a532ccdec715b1a7a9`). No push or normal-game
DLL replacement. Continue from this candidate rather than earlier previews.

### New authoring and media features

- `godot/area-editor/disc_media.gd` is a shared read-only MODE2/2352
  data-sector ISO9660 reader, source-grounded in Classic's
  `disc_cue.cpp` and `IDiscSource::ReadFile`. Select a matching
  extracted folder, CUE or BIN. Original executable SHA1, per-AREA
  catalog size and SHA1 remain mandatory. No extraction, image rewrite,
  media upload or original assets in authored documents. Actual owner's
  extracted corpus tested; synthetic BIN/CUE nested directory, size,
  extent and missing-file tests pass. An actual retail CUE/BIN image
  path was not found, so real-image end-to-end qualification is pending.
- Brush, rectangle and integer Bresenham line selection, top/iso
  selection overlays, bulk height changes validated/materialized once,
  one-step undo/redo and per-cell source restoration. Original solidity
  override survives region corner edits/restores. Toolbar split for
  space and property inspector scrolls. GUI automated tests passed.
- Actors inspector lists stable source setup records, exact original
  offsets, conditional labels, editable/read-only type and current
  coordinates. Type 1 (no-route actor) and type 9 (searchable object)
  positions in AREA000/009 are editable in half-cell coordinates.
  All other types and area slots are explicitly read-only. Save/reopen,
  undo/redo and restore original position supported; editor overlay
  moves the source marker. This remains a diagnostic viewport, not a
  fully rendered native preview.

### Native actor record contract and data path

- Verified **all 2180 bytes** of the compiled AREA000 setup array in
  `src/overlays/area/area000/13/mcneil.c` and **all 328 bytes** of the
  compiled AREA009 setup array in `src/overlays/area/area009/13/payload.c`
  match the corresponding original disc bytes. AREA009 includes padding.
  Original AreaLoad addresses 0x801F3FF8 and 0x801F3608, setup pointer
  at +0. Native AreaLoad->setup_stream and source record offsets agree.
- V1 terrain-only documents remain supported. V2 adds exactly
  `"actors":[{"offset":298,"x2":26,"y2":54}]`, relative to the
  original setup stream, not the generated actor slot. Original archive
  SHA256 binds identity. x2/y2 are integer half cells. Only original
  structurally decoded type 1/9 records may be edited; duplicate,
  non-record offsets, borders, non-open/non-rendered target footprint,
  wrong revision and unknown fields rejected. No script bytes, original
  art or assets serialized. Returning all actor edits to source
  downgrades document to V1. The raw archive composition prototype
  refuses actor edits because their native path is interpreted, not
  overlaid executable data.
- Shared `area_codec.gd`, `disc_media.gd`, `area_program.gd`,
  `area_load_addresses.json`, `area_manifest.gd`, `area_catalog.json`
  mirrored by `godot/sync-area-library.ps1`, hash check PASS.
- Protocol **21**, worker-local ABI `bof3_prepare_world_v2`.
  Local (not network) wire per winning map is u32 id, map byte count,
  setup byte count, actor count; original+modified map arrays, original
  validated bounded setup array, 3 u32 words per actor (offset,x2,y2).
  Native provider checks exact original map and setup against actual
  Classic disc provider, then game module `bof3_online_install_setup_v1`
  independently checks the compiled source setup bytes. No asset or
  executable bytes transmitted to peers; server/client compare the
  authored world manifest digest before admission.
- Native hooks only under BOF3_GODOT_ONLINE: `Area_RunSetupStream`
  brackets the native original interpreter, `Area_RunSetupRecord`
  supplies a bounded stack copy of an edited record to the **existing**
  `Actor_SpawnNoRoute` / `Actor_SpawnSearchSpot` handler, with only the
  four integer/fraction position bytes changed. Original stream pointer
  advances normally; branch tests, IDs, conditions, option flags,
  actor slot order, message IDs, native height sampling and script
  activation stay authoritative. The original compiled stream itself
  is never modified. Hook gated by actual installed/applied map, ONLINE
  state and exact base+offset. Nonhosted matching source retains
  original path; PSX matching build not rerun in this checkpoint.
- Tested original searchable-object searched/unsearched native flag
  behavior; conditional no-route records structurally accepted in
  codec tests, but true scenario conditional branching at multiple
  story states NOT yet runtime qualified. No arbitrary flag mutation
  facility in editor. Exits remain read-only; full NPC/prop duplicate,
  creation/removal and native preview still open.

### Native receipts, final tests, and packaged candidate

- Final local export:
  `godot/build/dot-m5-integrated-v3/BOF3-Area-Editor-Preview.exe`
  SHA256 B3F7400B5A6D3B478CD9AEC1537862599B0B8A6D0A29D69B6FA8DD13D1A9A891.
  Adjacent `runtime/BOF3-Online-Playtest.exe`
  SHA256 C94D4A983A4E9AC54CA9C9556AEE3DFA4EF066E314B4FED70F9455DF9A82E8DD,
  runtime bridge + native DLLs under runtime/bin. Original preview v2
  retained for rollback; ordinary installed game not promoted.
- `gui-check`: GUI roundtrip including brush, rectangle 16 cells,
  line 4 cells in reverse, selection overlays, per-cell restore,
  one-step undo/redo, actor inspector marker moved and restored.
  `test_actor_edit.gd` reference-only actor files, identical map bytes,
  invalid offset/duplicate/border rejection, restore to schema V1,
  conditional type1 structural operation and manifest PASS.
- Actual `pair-actors` native server and two clients, exits both 0:
  original AREA000 FNV 8674b381, AREA009 ad0717e5 (terrain unchanged),
  both received identical actor moves:
  AREA000 original offset 0, x2=52 y2=72 -> x2=54 y2=72, present=1.
  AREA009 offset 298, x2=26 y2=56 -> x2=26 y2=54, present=1.
  Other AREA009 search object offset311 remained unedited.
  Both visible, travel, actual encounter, guest join/decline/reopen,
  native ability/item menus, command lock and shared turn PASS.
  Evidence `pair-actors/battle-A.err`, `battle-B.err` and stdout.
  No full victory replay retest this turn; prior intermittent mismatch
  still deferred, separate from actor position change.
- Actual `actor-flag-retest`: copied **generated private account**
  only, set source search flag4 (original type9 record byte8; bit0 of
  byte12 indicates hide when searched), recomputed native card checksum.
  Real native login at Cedar, same authored position x2=26 y2=54,
  `M5_SETUP_MOVED area=9 offset=298 slot=1 present=0`, sibling
  retained original source position. Native clean reconnect and quit PASS.
  This proves native searched flag behavior in two states, not every
  scenario branch or editor flag-preview facility.
- `final-regressions`: all 200 original AREA fingerprints & unchanged
  archive round trips, 1,263,531 cells, zero failures; 200 program
  structural scans, 5,287 records, 14 conditional links; priority and
  manifest tests PASS; mismatched digest rejected before new account,
  same manifest accepted. Actual offline Load Game with actor mods
  configured and copied private card: original AREA009 hash ad0717e5,
  no override or move receipt, offline phase and no network, card SHA
  unchanged. Original disc archives and owner's offline card untouched.
- Packaged editor smoke and actual private packaged server plus two
  headless clients started and stopped, schema2 actor snapshot retained:
  `M5_GUI_PRIVATE_PROCESSES true workspace=true actor_schema=2` and
  `PACKAGED_V3_EDITOR_PASS`.

### Blank-map geometry audit; next source boundary

`test_width_audit.gd` compares candidate rectangle footprint encoding
derived from native `Area_GetWidth`, `Area_CheckReach` and
`Area_CanStepBetween` against original 0x80032000 nibble tables in **all
200 maps**. Confirmed high nibble even cell, low nibble odd cell;
no actual width classes 14 or 15 in 1,263,531 original cells.
Candidate: largest top-left aligned open square n<=4, value
4*(n-1)+1 plus X strip=1 and Y strip=2, cap 13, blocked=0.
Original blocked class set from `Area_CellIsBlocked`.
Uncapped baseline 1,085,655/1,263,531; capped candidate
1,165,812/1,263,531 (~92.3%). Flat rendered 5x5 subset with code 0/16
and identical corner heights: 66,588/70,042 (~95.1%); Cedar 44/44,
AREA023 316/316, McNeil no qualifying flat 5x5. Class13 81,848/81,908.
Receipts `width-audit.log` and `width-audit-cap13.log`.
This is source-consumer-grounded candidate math, **not** exact compiler:
97,719 total and 3,454 uniform-case mismatches remain. Do not replace
retail width tables or claim slope correctness. Next audit residuals by
tile chain presence, special geometry, native step height and original
object/conditional patches. For an explicitly authored flat blank world
a constrained collision topology may use native consumer semantics
after independent exhaustive rectangle/reach verification. Need
reference-only unique descriptor/UV chain materialization, source
verified replacement-slot entry/exit/encounter contracts, native map
bundle section offsets and renderer budget before blank-map gameplay.

Remaining: actual blank/new map, resizing, authored exit records,
cross-area tile/prop art references and VRAM/CLUT relocation, full native
viewport/camera/flag preview, third area native qualification, slope
collision and complete spec matrix. No SOL HIGH calls made.

Final no-mod regressions: protocol21 retail DTLS authentication
M4_AUTH_WIRE_OK (one routine close error after test disconnect),
account-store journal/restart/isolation M4_ACCOUNT_STORE_OK,
world-bound saved positions M5_WORLD_SAVE_OK. HEAD remained
9983285735024b96163570a532ccdec715b1a7a9. Normal project runtime and
game DLL timestamps remained 13:19 EST, before this candidate.
Next exit/third-slot trace: native Area_RequestLinkAtCell chooses original
GameLocale rows in reverse order, spans, mode and first matching flags
before filling entry area/position/facing. Preserve native row ordering
and conditions. Ordinary native area visits are already accepted for
0..199 by AREA_VISIT on the server; only debug TRAVEL is constrained by
Protocol.AREAS (0/9), with StartTravel using the two explicit native
spawn profiles. Do not mistake that debug restriction for the entire
retail registry. For AREA023 candidate derive a verified entry pose
from a real inbound GameLocale record and native reach/height, then
qualify loader/encounters/callbacks; do not use the Cedar default pose.
## 2026-12-24 15:50 EST visual parity checkpoint — v4 preview, protocol 21

Owner requested actual visual parity on Windows. Used exact native runtime
scanouts and the attached RTX 5080 Godot/OpenGL backend; no emulator/retail
PSX pixel-equivalence claim. No changes to normal installed game or source
media. No GitHub push. Native binary ABI unchanged from v3; changes are
shared authoring library, game GDScript local feed, standalone editor GUI.

### Matched native screenshots

`godot/build/dot-m5-integrated-v3/visual-parity/matrix.json` creates
11 private test-account copies with source-derived open native camera
anchors, original scenario0, identical character/position/facing.
Each real native client authenticated to its own private server, captured
six settled scanouts and cleanly quit. All 11 exit 0, 66 actual 320x240
images. No source-owned media or owner memory cards modified. Matched
anchors: McNeil (28,36), Cedar (15,28) and (13,26). Camera positions
are fixture-only, not runtime prerequisites.

`test_m5_visual_compare.gd` compared every one of 36 frame-pair
combinations per test:
- McNeil original vs no-op document: **36/36 exact pixel matches**.
  Relocated/search-flag-hidden object: only three pixels different from
  original at (121,89)..(123,89), mostly correctly occluded by hedge.
  Native offset0 object moved (26,36)->(27,36), present=1/0 per flag.
- Cedar original vs no-op document: **36/36 exact matches**.
  Native offset298 moved (13,28)->(13,27). Actual visible bag beside
  tree in edited screenshot, difference confined to 225 pixels with
  bounding box (134,77)..(149,96). Searched-state image returns to
  36/36 exact matches with original. Alternate camera edited difference
  300 pixels confined to (132,114)..(149,136), and searched state
  36/36 exact again. Native receipts present=1 and present=0.
- Visual inspection of both actual Cedar camera angles: clear native
  actor sprite, shadowing/depth and palette, no new clipping outside
  changed object. Not all scenario flags/actors or third area qualified.
- `pixel-compare.log`, per-case client stdout/stderr and PNGs contain
  exact receipts. These compare native retail/no-op/edited execution
  from same original media, not game reconstruction or a PSX emulator.

### Visual problem found and fixed: terrain seams

Actual isolated lift at Cedar terrain cell (17,28), source corners
[22,22,23,20] -> [30,30,31,28], from camera (15,28) exposed a dark
vertical wedge with discontinuous neighboring corners in native scanout
(`v3/visual-parity/terrain/captures/native-00.png`). This was not
considered a visual pass. Raw height change independently loaded native
FNV d08757f5 and native cell corners, so the source of the artifact was
authoring topology, not asset load corruption.

Source-owned `Area_HeightSample` confirms shared corner identity:
east 1,3 -> adjacent 0,2; south 2,3 -> adjacent 0,1; diagonal 3 -> 0.
New `Codec.edit_welded_region` groups by common grid vertex plus
original signed corner height, propagates through coincident rendered
neighbor corners, leaves original discontinuities, original empty
cells, authored solidity and unrelated edits unchanged. Contradictory
requests at a shared vertex are rejected with guidance; borders remain
immutable. Default **Weld shared corners** enabled. Raw editing remains
an explicit option for intentional discontinuities (walls/side geometry
still require correct native descriptors). One undo step; restore
restores all shared source corners. Existing raw-region regressions
run with welding off, default GUI path separately tested.

Exact fixture: 16 shared corner references in nine affected cells,
zero mismatches; source restoration and inconsistent region rejection
PASS. `test_weld_gui.gd`: default on, nine edits, restore, undo and redo
PASS. Native map FNV a3614875, all nine native post-setup corner checks
match; source open codes and reach/step receipts remain native. Actual
same-camera welded screenshot shows continuous sloped ground instead
of the dark wedge. Visual correction verified for this case; general
slope reach, edge/wall geometry and blank-map compilation are still
open (do not infer complete traversal equivalence from screenshots).

### Native View in standalone editor

Toolbar **Native View** opens side-by-side views of the actual native
private playtest client scanouts. Game `editor_preview_feed.gd` uses
only bridge.take_video_frame output; PNGs atomically refreshed locally
at up to ~3/sec for the launched target field. `playtest.gd` gives
each client its own local path inside the private workspace. It never
captures login, character setup, unready or unrelated area; feed only
when private test and admitted field, no network transmission. Editor
decodes exact frame pixels, nearest filtering, labels received/live
and holds last valid field frame when outside target. Move players or
camera through native game windows. Changes to the authored document
require restart of private playtest because the world manifest is stable.
This adds true native visual inspection, **not** a replacement of the
diagnostic authoring grid or a detached free-camera/flag editor.

GPU visual receipts:
`godot/build/dot-m5-integrated-v4/actor-visual-comparison/editor-native-view.png`
`godot/build/dot-m5-integrated-v4/terrain-visual-comparison/editor-native-view.png`
Both actual editor OpenGL rendering (NVIDIA RTX 5080, 960x440 panel)
with labeled native scanouts; real diagnostic grid capture 1280x800.
Pixel-exact TextureRect source buffers verified. Native feed unit test
actual actor frames, atomic update, auth/area/unready exclusion PASS.
Actual native terrain capture using v4 publisher produced valid live
frame PNG. Packaged editor smoke, two packaged private clients and
server launch, no login capture PASS. All 200 source archives and
existing terrain GUI regression PASS after welding.

### Local v4 exports

`godot/build/dot-m5-integrated-v4/BOF3-Area-Editor-Preview.exe`
SHA256 87B16A745CF3BF7545C9FA160F759279D28D7CD40B9BCC0EA7328184C0D0ED4D.
`runtime/BOF3-Online-Playtest.exe`
SHA256 5317CB987D73010B536A8AA538DB59C37256046EF27FB980FA52DE0DF21C9131.
Keep adjacent runtime DLLs intact. Same protocol21/native ABI from v3;
isolated candidate only. Normal DLLs untouched. Visual comparison copies
`BOF3-Actor-Visual-Parity.png`, `BOF3-Terrain-Visual-Parity.png`.

Remaining Milestone 5: true blank map/new/resizing, generalized collision
and authored wall/UV geometry, cross-area art, editable exits, native
third area and complete behavior/visual matrix. Existing conditional
story branch and interactive free-camera editor preview not yet fully
qualified. No SOL HIGH calls.

Final paired live-feed retest: two actual clients on one isolated server
both returned BOF3_ONLINE_OK A/B; native peer visibility, motion and
departure verified. Both independent publisher PNGs present and visually
inspected, actual 320x240 native McNeil current field views.
Receipt M5_PAIR_NATIVE_VIEW_PASS at
godot/build/dot-m5-integrated-v4/pair-native-view-retest.
Initial pair test driver missed the publisher call due to CRLF replacement
anchor, not a runtime failure; retest added exact driver call and passed.## 2026-12-24 16:34 EST - v5 Mount Glaus native qualification

Local checkout remains feat/godot-platform-connections, HEAD 9983285735024b96163570a532ccdec715b1a7a9 with local changes. v4 retained; new isolated v5 under godot/build/dot-m5-integrated-v5. Protocol 22. No publication, no normal runtime DLL replacement, no owner save writes, no Sol HIGH call.

### Native third-area contract and implementation

User-owned AREA023 is Mount Glaus, 80x102, native map payload 65,368 bytes, original FNV 3a59246f. Program 0x801F36D4, compiled 304-byte setup stream from area023_13.c, exact original setup SHA256 3ee8aeed1008cb87651dd50b3cdf30be24540d1c73349a08791b27d269096781. Callback 0; original setup includes conditional story records, four searchable actors, and four exits (including self-links and a scene-flag choice). Preserve all original records and conditions; only compatible terrain and type1/type9 relocation are admitted.

Source source-verified native inbound row AREA022 (Nue Cave) exit 10 at (22,77), horizontal span 2, destination AREA023 x=8.5 y=8 facing 5. Return AREA023 row0 at (8,7), horizontal span2, destination AREA022 x=22.5 y=76 facing1. Source coordinate conversion follows Area_RequestLinkAtCell. Do not use AREA190 blank-grid as playable acceptance.

Native map, setup, C++ source validation and world admission now support slots 0,9,23. Array indexing explicitly maps supported IDs; bounds and clears cover all three. Same-size in-memory source/edited map payload, typed height/solid, original setup stream checked against local disc and compiled C array; unchanged format v1/v2. Protocol22 changes compatible world capabilities; keep clients/server matching. No arbitrary expansion to 200 slots. Original entry/exit records still read-only, native route preserved.

One-click editor private Mount Glaus preview is now available. Server allows its special preview travel only when private playtest env is 1, selected target 23, and effective world actually contains AREA023. Other debug travel unchanged. Native private entry reads original unconditional Nue Cave -> Mount Glaus GameLocale; converts original coordinate/facing, selects two separate source floor positions within bounded local radius, after setup checks occupied actors, native walking/reach, not Cedar coordinate fallback. No hardcoded portal prerequisite or debug movement in actual native route test. Actual private case two clients login from McNeil, select target, source-derived native spawn x7.5/8.5 y9.5, both draw remote sprite and cleanly persist/quit. Packaged launcher spawned private server and two packaged clients, workspace v2 document, PASS.

### Native visual and movement receipts

Evidence under v5/third-fixtures and walk-fixtures:
- Both controller-driven clients entered from original AREA022 route, loaded exact same edited map FNV 4e39042f, moved type9 offset275 x2=8 y2=24->26. Nine affected corner/solid cells, exact post-setup corners, cell13,11 code16 blocked1 width0 reach0 step0. Both online visit2, peer reunion, moved independently from entry. Both returned via original row0 to area22, visit3, durable account save, matching original FNV80763965; exit0 for A and B. First attempt had 6s wait too short for native archive transition, retried with wait for field-ready and source AREA_VISIT ack, passed. No forced entry coordinates in runtime.
- Six runs, six 320x240 native captures each, two fixed camera anchors (11,10) and (5,14). Original vs untouched override 36/36 exact comparisons for each camera, total 72/72. Edited slope changes 2,720 pixels (bbox 101,120..217,161); relocated actor camera changes 345 pixels, original bag replaced at new native location and partly occluded by player. Direct visual inspection confirmed native cliff/floor/palette/actor output; no new apparent seam at tested slope. Native port retail vs modified comparison, not independent PSX emulator qualification.
- Native controller traversal at (11,11), positive X, same pad input 2.1s. Retail and no-op final x18.5, identical sampled native heights; authored map max x12.0, changes height from 186646528 to 188743680 (native fixed point), blocks before cell13. Native code/reach/step independently supports actual movement result. All three exit0. This does not generalize width compiler or every half-cell quadrant.
- Native search flag11 from exact original record offset275 (+8), original hide bit1. Private generated account searched bit set using source save offset0x6ec, recompute native checksum. Same camera (5,14), actual M5_SETUP_MOVED present=0 x2=8 y2=26, six native captures, clean quit. This establishes native conditional search behavior; not complete story-dependent NPC preview.
- Both one-click private Mount Glaus client screenshots inspected; native peer sprites separately positioned, existing cave background and palette correct. Native screenshot comparison sheet BOF3-AREA023-Visual-Parity.png.
- All 200 original source archives and 1,263,531 cells roundtrip pass, actor codec test three supported slots, undo/redo GUI and weld regression pass. Shared library sync check pass. Original source archive fingerprints verified as part of all-source test. Generated private account fixture cards only; original owner media and saves never changed. Normal runtime DLL timestamps unchanged.

### Isolated Windows v5 candidate

godot/build/dot-m5-integrated-v5/BOF3-Area-Editor-Preview.exe
SHA256 3653205BD1E6E1C105556FB8CCE92E65E15B39488AB649C8F490C9FFEA443465
runtime/BOF3-Online-Playtest.exe
SHA256 6CDBCF1A2332B4FFB58CC394E1CEF77A2845B980B8E4D1AEE885F26331461FAE
Keep runtime folder DLLs intact. Native build and bridge build succeeded; no source archives or local media included in export. Original v4 kept intact. Repro scripts test_m5_third_area_audit.gd, test_m5_third_cells.gd, test_m5_third_fixture.gd, test_m5_third_route.gd, test_m5_third_walk.gd, test_m5_third_compare.gd, test_m5_third_preview.gd. All fixtures from generated test accounts rather than owner cards; private server only. Example reference-only AREA023.EMI in third-fixtures/mods/edited (no original content).

### Remaining work

Blank/new authored room and resize/descriptor chain, general native reach compilation, cross-area material/prop resource placement, editable exits and safe destination validation, complete flag preview/free-camera editor, native story condition tests, full original media/save fingerprint acceptance, real CUE/BIN consumer test, and complete final release gates remain. Existing actor position edits, read-only original exits and live native views are not full area editor completion. Next source owner: Area_RequestLinkAtCell / GameLocale stable row, conditional list ordering and destination fixed-point/flag semantics for source-indexed exit destination editing; blank map native geometry and resource relocation remain larger work.


Final v5 regression receipts at 16:35 EST: private Mount Glaus launcher with actual exported exe PASS (server and two clients, reference-only workspace actor schema2). Two actual McNeil/Cedar actor overrides under protocol22, host/guest encounter, native join/decline/reopen, independently locked commands, shared turn, battle travel blocked and both exit0 (pair-battle-regression). Offline Load Game with AREA023 override configured and a generated isolated Mount Glaus card loaded original native map FNV 3a59246f, phase0/network0, card SHA256 unchanged and exit0. DTLS world mismatch rejected before account creation; matching world admitted and exit0 (offline-mount-regression). Normal installed game binaries remain unchanged; actual native user-owned media only read. Full blank/create and material/exit authoring remain pending.
