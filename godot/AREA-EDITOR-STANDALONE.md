# Milestone 5 — standalone authoring checkpoint

Scope revised by Chris, December 25, 2026 (23:51 EST): multiplayer playability is deferred. Custom overrides remain ONLINE-only; no offline retail changes. This checkpoint qualifies editor authoring and does not grant multiplayer admission or certify runtime compatibility for newly supported records. The current installed game/server stays unchanged until its deferred qualification is resumed.

## Editor acceptance

- Create blank custom AREA200 and edit an original AREA in an independent standalone Windows app; save deterministic reference-only authoring records and reopen them with the same original media.
- Compare source terrain and supported scene records, authoring tools, source provenance, independent conditions and opaque references. The completed P91 frozen 200-area recreation audit matched all rendered interior terrain, supported scenery signatures, and save/reopen; raw collision/width source evidence remains distinct from generated or activated custom semantics.
- Confirm the source comparison works in top-down and isometric views, and exposes raw source/draft cell codes and width classes. Keep stored boundary tiles distinct from reconstructed interior. Overlay is read-only: orange code changes, blue width-only differences; neither automatically alters the document or widens reach. A differing width class is not a pathfinding judgment.
- Source-reconstruction diagnostics: 163 of 200 width tables were equal, 37 narrower (2,857 cells, no widening). Most differences (2,677) had edited source codes in a forward five-cell neighborhood; this correlation is not proof of causality. Preserve exact source references for further work rather than silently activating unsupported scripts or synthesizing collision.
- Validate materialization and dependency identity, undo/redo, recovery and Save As, brush and stamp usability, source-aware palettes and native composites. Missing or unsupported references must remain explicit.
- Export and smoke-test the standalone application. It may open/review references that are not qualified for use in the currently installed runtime. The reference inspector and Validate action distinguish standalone authoring from playability. Never bundle game media, native archive bytes or owner saves.

## Deferred

Two-client traversal, battle, authority/synchronization, activation/admission, special world-map boat actor rendering, and live deployment/compatibility tests are deferred, not failed or passed as a blanket claim. Previously verified multiplayer receipts remain valid for their exact tested revisions only. The installed P91 game/server package and port 7000 are unchanged. P92/P93 runtime changes remain unpromoted until separate qualification resumes.

## Source actor authoring extension

The complete original setup inventory was parsed for 200/200 areas, containing 2,503 source no-route/searchable records across 156 maps. One relocation, invalid interior-record offset rejection, invalid boundary destination rejection, reference-only save/reopen, restore-to-source and original archive hash preservation were verified in every one of the 156 eligible maps. The additional 153 maps are editor-only until native runtime support is qualified. They return no executable setup payload; effective manifest selection rejects such actor edits explicitly. The original three-area actor regressions remain unchanged, including conditional records. Actual GUI move/undo/redo and conditional inspector layout passed. Unknown state/execution behavior is not inferred or simulated. Raw original story scripts remain references; no arbitrary new actor scripts are executed.

## Build and launch

Run `godot/scripts/Build-Standalone-Editor-Windows.bat` from the local checkout to export the standalone editor. Launch `godot/build/editor-current/BOF3-Area-Editor-Standalone.exe`. It is a single rolling standalone editor release with its own `editor-build-manifest.json`. The paired `godot/build/current` game/server package is unchanged and remains the qualified runtime. Actor references outside the qualified retail slots and newer editor features may require future runtime qualification before activation.

## Blank-map source actor references

Custom AREA200 drafts now support reference-only placement, movement, removal and independent visibility of original no-route actors (setup type 1) and searchable objects (type 9). Use **Actors**, select an original donor AREA and stable source record, then pick an open draft cell or half-cell coordinate. The **Actor refs** layer displays resolved original initial sprite art when supported (see Native initial actor frame previews below); otherwise it displays an `A` authoring marker, never a fabricated sprite or a live NPC. Original conditions/facing are inspected from the donor setup stream; no actor script is copied or executed. Existing source actor references can be selected in the placement list, moved, or removed, with undo/redo. The compiler rejects forged source identities, duplicate placements, blocked footprints and embedded script data; a terrain edit cannot silently block a placed reference. Effective manifest activation remains explicitly deferred.

Validated with a custom reconstruction of AREA053: two genuine donor AREA001/006 records, retained original conditions, saved/reopened, moved/removed, undo/redo, unchanged map geometry and width table, five forged/invalid records rejected, blocked floor edit rejected, and original blank/width/retail actor tests passed. Actual standalone GUI dialog and marked map captured and inspected on the RTX 5080. This is authoring validation, not a playable actor implementation.

### Source flat masks (dark house walls)

McNeil AREA000 contains 26 original opaque wall overdraw records with RGB555 0x0842, producing RGB(16,16,16) in the original `Area_CellDrawQuad` primitive path. All 26 corresponding underlying native wall descriptors decode to genuine colored texture art. The new **Flat masks** layer checkbox (also available in the original reference window) defaults on to preserve source appearance. Uncheck it to inspect the original underlying wall textures independently of walls/roofs. It hides only the source flat-mask preview; no asset, map, shader record, collision, or script is edited. The separate mask display test and actual before/after rendered viewport passed.

## Final standalone acceptance — 2026-12-26

Exact installed editor source revision `1675b873cd06b97eba364c8b615de8ec82717877`; executable SHA-256 recorded in `godot/build/editor-current/editor-build-manifest.json`. Final focused acceptance on the identical staged editor project: **10/10 passed** (preferences write/restore, terrain smart-ground GUI stroke, corner weld GUI/undo/redo, recovery/reopen, composite, source collision comparison, source actor relocation across 156 maps, blank actor-reference authoring, flat-mask visibility). Separate full frozen P91 audit: 200/200 interior terrain, supported scenery and reference-only save/reopen, 163 exact native width tables and 37 narrower tables, zero widening. P92 independent StageOnly passed, native multiplayer promotion intentionally deferred. Current paired game/server remains Protocol91 `99e47bd2627dbb13ec0de6f952233b3c5e394551`.

The standalone authoring checkpoint is complete for the agreed deferred scope. Native multiplayer playability, activation of editor-only actor records, unsupported source scenario execution, and world-mode rendering remain deferred. No claim is made that all 200 maps are playable or that original opaque scripts have been reimplemented. This is an editor for original-owner media and reference-only ONLINE custom area documents, not a raw retail archive editor. Launch `godot/build/editor-current/BOF3-Area-Editor-Standalone.exe`.

## Editor workspace menus and palette activation

- **File:** new blank, open override, recent documents, save/save as, original media, mod stack and exit.
- **Edit:** undo/redo and copy/paste region. Existing Ctrl-key shortcuts are unchanged.
- **View:** projection, art/height, camera orbit, fitting, layer visibility, original AREA reference and native view.
- **Tools:** asset/terrain palette, composite builder, actors, exits, zones/BGM, signs, relief, resize, camera, base height, terrace, wall, validation and private playtest. The canvas toolbar retains the active tool, contextual options, Reference and Fit.
- Double-click a raw floor, wall, scene/animated quad, billboard, plant, composite sheet or whole-object template to activate its correct tool. Terrain autotiles retain their existing single-click activation. Double-click never places an object at a previous selection; click the intended map position to stamp it. Explicit Place selected remains available.
- Regression: all nine native palette category paths matched the canvas tool, actual double-click input passed, File/New Blank and Tools/Resize dispatched correctly, layer state synchronized, source documents remained unchanged by palette activation. Rendered Windows menu checked at 1600x900; smart-ground GUI and flat-mask regressions passed. Standalone only, multiplayer remains deferred.

## Original architecture construction designer

Open a blank custom AREA200, paint and level the foundation and its surrounding eave area, select an anchor, then choose **Tools → Construction designer**. Pick an individual static floor, wall link or scene quad from the main palette and click each material role in the designer. Wall and roof are required; side/gable, shaded roof, eave trim, timber corner beams, door, window and chimney are optional. Adjust footprint, wall height, roof rise, eaves, rotation, door/window dimensions and collision; Preview then Place, or save the reusable reference-only object to the composite library. No donor map geometry is copied. **Tools → Apply palette wall art (south/east)** also applies a selected wall link to an authored terrain edge directly, without opening the source Reference window.

The original Oakcroft cottage in godot/examples/original-construction is the 106-face proof of work: layered pitched roof, genuine overhanging eaves, gable infill, independently scaled window/door material panels, timber beams and chimney, plus independently authored smart-terrain path, gentle relief, and landscaping. The editor rasterizes the actual compiled FT4 faces with a bounded depth buffer per construction group; source scene rendering is unchanged. The authored object has a 20-cell solid footprint, and all 106 compiled record offsets and four camera quadrants were validated. Invalid geometry, forged material identity and unsuitable ground are rejected; rotated placement, normal undo/redo, reusable object and map save/reopen and editor-only manifest refusal passed. Existing menu, smart terrain, flat-mask, native composite and full 200-area exact source native-mesh catalog regressions passed (1453 objects / 11998 native faces). Multiplayer remains deferred; this is not a claim of complete McNeil parity: additional roof/interior construction styles, mixed-object occlusion and terrain transition coverage remain. No game/server package changes.


### McNeil red-roof cottage benchmark

The Construction Designer now has separate Shape and Materials tabs, material thumbnails and context-sensitive Cottage / Raised box forms. Cottage adds lower/middle/upper roof courses, two genuine shed-roof dormer volumes, a gable-side door with optional frame/accent, a lean-to with an independently authored collision mask, and a recessed open chimney. The rectangular Raised box form makes full four-sided planters, hedges and platforms (1–8 cells per axis; height 1–16), avoiding the black backside gaps of two-sided terrain relief when the editor camera rotates. It uses independent side/top palette swatches and closed FT4 geometry. No original architecture records are cloned.

The new reference-only example in `godot/examples/mcneil-construction-study/` is an independent visual study of the southern McNeil red-roof cottage: 122 original authored house faces, 13 exact solid cells in its L-shaped footprint, and another 51 original faces for two raised flowerbeds and a hedge. The editor-only test completed all four camera views, all rotated collision cells, material thumbnails, reference/geometry rejection, undo/redo, exact save/reopen, and original AREA000/009 hashes unchanged. The building and garden contain no copied native object pieces, source-map stamps, or asset data. The native art references are resolved exclusively from user media. Native runtime qualification remains deferred; no game/server package changes. The benchmark is not a pixel-identical copy; 10 native source terrain transition patterns were unavailable and interiors and native runtime activation remain out of scope.

### Difference-driven construction refinement

**View → Visual difference** (also in the original-reference window) captures the same actual editor projection on the source and draft at matched pixels per cell, yaw, and manually aligned ground XYZ landmarks. Choose side-by-side, absolute RGB heat map (dark is equal), or a 50% overlay; specify an image-pixel focus rectangle for the portion being refined. Marker and smoke overlays are omitted in this diagnostic; vegetation and billboards are optional. Comparison never mutates either map, copies a source record, or saves source pixels. RGB deviation is a diagnostic, not a geometry accuracy percentage; background, palette, texture and reference-only editor rendering can differ.

McNeil red-roof cottage study: the source observation showed the earlier body was too narrow/shallow (4×3), gable door painted as a small stretched panel, roof strips mis-scaled, and lean-to, chimney and dormers undersized. The new 5×4 independently generated cottage uses 22 exact blocked cells including its two-cell lean-to. Full-height sloped profile bays permit independent near/far entrance and outer gable art references, a real two-course aligned roof, configurable front window bay, flat or pitched front and rear dormers with width/depth/height/inset/spacing controls, separate lean-to sides and heights, and a separately sized/positioned chimney with fixed cap band and hollow recess. 81 new authored FT4 faces (instead of 122) more closely match the visual benchmark. The sample remains a reference-only standalone draft, not copied native geometry.

Matched capture at 48 px/cell, yaw 0, original XYZ (32,33,8), previous draft (14,11,0), refined draft (15,12,0): identical original reference pixels and focus RGB deviation 14.6474% → 7.1812% (51.0% relative reduction), whole-view RGB deviation 13.1259% → 9.1412%. Focus rectangle (55,0,345,335) includes house and adjacent pixels, not an isolated geometry mask. The remaining bright areas identify lower window material treatment, path/terrain relief and texture alignment rather than invisible geometry errors. See `godot/examples/mcneil-construction-refinement/` and `test_visual_difference.gd`; all visual captures reside in local ignored test output. Legacy Oakcroft and the previous McNeil benchmark remain available; the menu, terrain and flat-mask regressions pass, and the same-map visual identity test returns exactly zero. Multiplayer and game/server activation remain deferred.

### Continuous facades and landscaping

The Construction Designer supports Full facade + dormer materials (independent first and second front dormers). For a full bay, choose a front dormer of width 64, inset 0, and spacing aligned to an unobstructed wall cell. The selected native swatch occupies the entire floor-to-dormer-cap surface, replacing overlapping wall/window/dormer panels. Optional Recessed facade backing fills transparent window pixels with an independently chosen source swatch.

Raised box / planter now supports Border shape (0=rectangle, 1=L, 2=U) and Border thickness. Rotate the resulting object normally: only occupied cells block movement, and internal openings remain clear in the draft. Sculpt Raise / Lower / Mountain around placed buildings and garden borders; exact authored foundation vertices are pinned and partially covered brush strokes feather in the requested direction. See `godot/examples/mcneil-facade-landscape/README.md` for the benchmark and repeatable comparison.

### Precision roof and isolated structure comparison

Construction Designer now includes roof-fitted chimneys, independent rear dormer roof/cheeks, adjustable dormer eaves and optional openings underneath full roof panels. A chosen cap art swatch can be subdivided across the actual chimney rim/recess, with independent opening size and offsets. Native window cutouts are an alternate source-style transparent-surface mode instead of recessed backing. Both use reference-only art.

In Visual difference, turn on Isolate structure, supply source rectangle(s) as x,y,width,height separated by semicolons, and select an authored draft object. This measures the actual transparent rendered silhouette coverage and shared-pixel RGB difference instead of conflating surrounding terrain with the building. The McNeil precision benchmark obtains 99.997% alpha silhouette overlap and 0.019% overlap RGB deviation at the matched native camera. This is not an exact all-angle/runtime parity claim. See `godot/examples/mcneil-precision/README.md`.

### Tent / fabric canopy and source ordering fallback

The Construction Designer has a third form, Tent / fabric canopy, with variable shoulder/ridge slopes, independently textured roof courses/bays, a real fabric opening with optional recessed lining, perimeter collision, roof vent and guy-lines. The form can start with basic wall and roof art and optionally override individual panels. See `godot/examples/fabric-tent-benchmark`.

The smart terrain brush now handles source materials whose native order class does not exist in the blank terrain carrier using the codec's qualified floor-only fallback. Source order flags remain attached to the verified borrowed material. The AREA053 benchmark exposed this issue on source-lit grass; all 324 selected cells now paint and reopen. Visual difference isolation can additionally include specified source scene-only cells, such as guy-lines extending beyond the roof footprint.

### Source lighting brush

In Terrain autotiles / Smart terrain, toggle Source lighting and choose center and edge brightness percentages and brush radius. The opt-in shade graph links only families with repeated original native adjacency, matching ordering, close chromaticity and continuous oriented edges. The brush applies a radial source-only light field and two-cell feather to existing related painted terrain, using real native descriptor candidates and protecting unrelated terrain, relief and collision. It does not add artificial pixels or a runtime light. AREA053's baked grass lighting revealed the need for this tool. See `godot/examples/native-light-pool/README.md` for the actual editor benchmark and measurements.

### Native stair / ramp builder

On an authored custom AREA200 choose Tools > Stair / ramp builder. Select the low-end cell, choose native floor and wall swatches and assign material roles, then set signed base, width, course count, rise, ascent, flat tread or continuous slope, landings and optional solid side borders. Select art appropriate for the chosen ascent direction; the four rotations are geometry rotations, not an automatic rotation of borrowed texture descriptors. New required retaining edges are textured in one operation and the entire flight can be undone/redone. Visual difference now supports terrain rectangles on both sides.

The independent McNeil benchmark reproduces 16,645/16,645 isolated stair pixels exactly at matched yaw 0 and 48 px/cell, using only referenced native art and independently generated corner heights (no copied native traversal code or source layout). The 20-cell flight includes 11 new retaining edges, with all four geometry directions, flat treads, bounds/rise rejection, undo/redo and save/reopen verified. Existing command bar, terrain sculpt, native lighting, McNeil house and fabric tent regression checks passed. See godot/examples/stair-flight-benchmark. Multiplayer qualification and runtime activation remain deferred.

### Source-driven cliff terraces

Choose a rock Wall links swatch and then the Cliff terrace (native walls) canvas tool. The supported native drop heights are learned from the selected source and shown in the status line, with a suggested target based on the selected cell. The radius and signed absolute height allow irregular raised tiers from any painted ground. Solid edges use actual native side and drop profiles, observed wall materials and oriented source sequences, not arbitrary stretched or invented art. Source-owned traversal and authored buildings, exit links, signs and spawn footprints are protected. Unobserved profiles are reported without mutating the draft. See godot/examples/native-cliff-terraces for the AREA023 rock-style three-tier mountain proof (160/55/13 cells; 58 retaining edges). Multiplayer remains deferred.

### Existing-face cliff retexture and native bridge spans

Retexture cliff faces in the canvas toolbar applies the learned native wall family to existing signed slope faces. Select the original Wall links sample and drag across high-side owning cells. It matches actual observed asymmetric end-drop profiles without changing any heights, collision or unrelated document fields. See godot/examples/asymmetric-cliff-retexture (eight missing faces repaired).

Tools > Bridge builder discovers a repeated source style from the selected original AREA (AREA060 has a four-cell-wide elevated plank bridge and 32-unit rise). Prepare blocked level water, raised open-center landings and source style, choose independent span length, preview and build. It places physical elevated deck cells, procedural terrain-following rail references and fascia, with original water art underneath; optional dock-plane depth/margins fill raised platforms. Below-terrain horizontal quads now render before opaque terrain and walls, so water does not cover neighboring foreground docks. Source-side record identifiers are normalized for exact save/reopen. Visual difference has independent draft extra-scene rectangles and an exclude-below-ground-underlays option for matched upper-structure comparisons. In the AREA060 proof, 35,466/35,466 isolated deck-and-rail pixels match exactly at yaw 0 and 48 px/cell. The independent ten-cell bridge has 40 deck cells, 20 rail records and 120 water-plane faces with two landing pads. See godot/examples/native-bridge-benchmark. Original media unchanged, standalone editor only; multiplayer/runtime qualification deferred.

### Native terrain-following fence paths and relief-aware material brush

**Tools > Fence / rail path builder** learns axis-specific procedural rail art from a selected native AREA. Draw an independent cardinal polyline using map clicks or coordinate entry, close the loop if needed, designate a segment range for an open gate, Preview and Place. The tool follows actual native terrain/side heights and skips unsupported orientations or occupied segments; the visual geometry is authored independently, and terrain collision is unchanged. The benchmark in godot/examples/native-fence-path contains 26 segments, two sloping segments and a two-cell gate gap; the isolated native AREA000 rail comparison matches 2,133/2,133 pixels. Visual difference also supports scene-only comparison.

**Smart terrain > Source relief** learns native base/exposure material families from the chosen source art, linked by observed transitions and welded edges. It matches the actual normalized signed corner-height and collision profiles, ranks observed art by source frequencies, exposure, and oriented neighboring seams, and changes only material references. Source relief and Source lighting are mutually exclusive. The independently sculpted AREA067-reference hill in godot/examples/native-relief-texturing covers 59 steep cells with native art; 13 unseen profiles remain unchanged and visibly need further source-qualified treatment. No source geometry or assets are embedded. Both tools support one-step undo/redo, exact save/reopen and reference-only examples; original data unchanged, standalone only, multiplayer/runtime qualification deferred.

### Source-guided slope blending and native water channels

In Smart terrain, select Source relief and optionally **Blend unknown slopes** (enabled by default). Exact source profiles retain priority. The approximation searches actual steep related source profiles with the same blocked/open collision class and shared low/high corners, scoring normalized signed corner shape and seams. Unsupported profiles are retained. The independent AREA067 hill now retextures all 72 steep cells (59 exact and 13 approximate, 16 native art variants), without any signed-height or collision changes. The strict exact-only toggle still preserves all 13 unmatched cells. This removes the visible green wedges, without claiming that the 13 new profiles exactly occur in retail.

Tools > **Water channel / shoreline builder** learns an animated water style from a selected native ground donor. Paint a flat level region using that donor’s semantic ground, select its ground swatch, draw an independent straight or diagonal centerline using clicks or coordinate entry, choose radius, preview and carve. The tool independently welds recessed bed and bank corners using observed source depth/rise; actual native 2x2, 2x1 and 1x1 palette-cycling water art is referenced above the bed. It excludes black masked shore variants for open water. Only qualified single horizontal non-solid water-plane templates can use animated palette material on a varying blocked foundation; ordinary building foundation checks are unchanged. Source-owned actors, effects, traversal regions, exits and two-cell spawn footprints cannot be replaced. The editor currently assigns ordinary blocked collision, rather than claiming native code-0x40 water traversal. The AREA067 donor proof in godot/examples/native-water-channel contains 108 water cells, 76 source-textured banks and 40 animated planes; 4,648/4,648 matched isolated source plane pixels, 36,515 changing blue surface pixels between palette ticks, exact save/reopen and one-step undo/redo. Original media unchanged. Separate standalone editor only; native gameplay/server and multiplayer remain deferred.

### Mountain stream and cascading animated water

Tools > **Mountain stream / cascade builder** starts from a native ground swatch and a selected northwestern water cell on level painted related ground. Select a signed upper water height; append available length:drop segments to design a two-cell-wide east-flowing mountain stream. The source learner surveys actual palette-cycling op0 quads on native water-code terrain, retaining only rectangular planar source-supported grades and visible open-water art. AREA023 Mount Glaus supplies seven exact grades (1:4, 1:10, 1:18, 2:1, 2:2, 2:7, 2:14) and compatible flat pools. No unsupported flow directions or drop profiles are generated. The separate authored course, submerged bed, bank and automatically feathered envelope share signed corner vertices; its outside boundary matches the original level ground. The source-derived bank material solver prioritizes exact profiles, then qualified approximate matches. Existing protected footprints and unrelated terrain are rejected, and non-solid animated surfaces may sit over blocked terrain only if every local terrain corner is at or below the exact source-qualified plane. Ordinary building foundation rules are unchanged. Fractional half-height anchor translations are preserved.

The independent reference-only AREA200 example in godot/examples/native-mountain-stream descends 35 native height units over six water planes (four sloped), 20 water cells and 364 bank/apron cells. All geometry is welded; 116 exact and 106 approximate bank textures selected, two unsupported profiles retained base material. The isolated source AREA023 drop-10 plane matches 15,450/15,450 pixels across four camera quadrants at matched 48 px/cell; actual animated blue water changes 8,875 pixels between palette ticks. One-step undo/redo, exact save/reopen, protected spawn, invalid slope and raised-bed rejection passed. Standalone only; runtime, multiplayer, and native water traversal remain deferred. Original disc and regular game/server unchanged.

### Source-qualified masonry pillars and open temple portals

Tools > **Construction designer > Masonry pillar / open portal** supports independently constructed native-scale masonry: closed four-sided shafts, plinths, caps, layered cornices, projecting side wings, supporting jambs and sloped canopy bays. Choose the native materials directly, or learn the shaft height and separate side/top art from an isolated native floor-cap swatch. AREA042 contains two isolated one-cell pillars at ground height 64 and top height 88. The improved opaque five-face box renderer uses the native terrain polygon sampler for eligible matching geometry; a matched isolated pillar comparison is pixel-exact (10,954/10,954 pixels at yaw 0). Complex and transparent forms still use the existing depth-buffered path.

The independent AREA200 template in godot/examples/native-masonry-portal builds a 117-face open gateway with four separately referenced sloped hood bays, 14 solid support cells and ten unobstructed passage cells. All four rotations preserve the support-only footprint, and the aperture remains physically open underneath its lintel. The reference-only map saves and reopens identically; no native temple geometry or positions are copied. The pillar comparison is exact, not a claim that the independently composed entire temple duplicates AREA042. Standalone editor only; runtime and multiplayer remain deferred; original disc, game and server unchanged.
### Interconnected stair flights and terraced masonry courtyards

The native stair/ramp builder now supports one to four independent ascending flights, broad intermediate and upper plazas, projecting side shoulders, first-course center/edge material roles, optional solid stair-side piers and stepped side/rear aprons. Set Courses / treads, Rise per course, Courtyard flights, Terrace width, Shared plaza depth and Apron width, then preview and build from a selected low-end cell. For multi-flight courtyards the level plazas share welded height edges with each staircase. The optional apron reduces outer retaining drops by one flight per band instead of stretching a thin wall across the entire elevation. Pick separate south/east wall references and enable native height-profile matching to use source-observed symmetric/asymmetric drop material variants; any unavailable profile uses the explicitly selected art and is counted in the result. Existing single-flight behavior is preserved.

AREA042 contains two-course 16-unit northbound stairs with separate first and upper course swatches. The independently authored three-flight reference-only example in godot/examples/native-terraced-courtyard spans 368 cells, rises 48 native units, and has 24 stair cells, 80 welded central-route edges, six solid piers and 84 exact native retaining-wall drop profiles (zero fallbacks). Its isolated two-course center section matches 11,095/11,095 original staircase pixels under the matched camera. Protected spawn/interaction/exit footprints, one-step undo/redo and reference-only save/reopen are supported. Original source unchanged; runtime and multiplayer remain deferred.
### Recessed animated masonry pools

Tools > **Stone pool / basin builder** learns a distinct architectural pool style from the selected original AREA. Unlike natural water channels, AREA042 uses repeated opaque palette-cycling 2x2 scene planes over submerged non-water-code bed cells, plus a raised solid stone ring. The source learner requires all eight straight/corner cap roles and both inner/outer south/east retaining-wall profiles; it does not relax natural channel or cascade rules. A rectangular basin or independently authored stepped outline can be created on level open painted terrain. Use even water width/depth, and optionally an even narrower north section and inset, choose a top-left anchor and preview. The bed and rim are blocked in this standalone editor-only implementation; original source traversal is not imitated. Existing spawn, objects, interactions and source navigation are protected, and adjacent elevation conflicts are rejected.

The independent AREA200 in godot/examples/native-masonry-pool uses 84 wet cells, 44 rim cells, 21 native animated planes, and 44 source-matched wall profiles. The original AREA042 style has 18 planes and 38 observed rim placements, 16 units of recess and a four-unit lip. Isolated water plane comparison: 18,592/18,592 pixels across four camera quadrants; isolated three-cell straight rim cap and wall: 5,909/5,909 pixels. 21,211 blue pixels change across animation ticks. The separate courtyard integration test adds a pool beside the independently built terraces without modifying existing elevation/collision, then reopens the combined document. Undo/redo and reference-only save/reopen verified. No original assets or source geometry embedded; game/server and original disc unchanged; runtime/multiplayer deferred.
### Native cutaway rooms and connected hallways

Tools > **Cutaway room / corridor builder** learns a periodic native room style from the selected original AREA. AREA160 qualifies a two-by-two repeating floor motif, two-phase edge trim, four-phase north/west wall modules, separate wall caps/end pieces, 8-unit floor elevation and 24-unit solid raised back walls. The source learner scans repeated floor/wall evidence rather than copying native coordinates or trigger codes; the 200-area probe currently qualifies AREA160 only. Independently size even rooms from 6-30 cells, choose a north/west wall opening or east/south foreground connection, set corridor length/width and optionally add a modular back wall. Place on empty custom canvas. Multiple rooms can touch at a common level with an actual open passage. The foreground remains cut away, matching the source art; no story/ladder/exit code is synthesized.

The example in godot/examples/native-connected-rooms creates a new 12x10 room and a 10x8 room joined by a two-cell corridor: 214 open floor cells, 46 solid raised wall cells, 14 corridor cells, six corridor back-wall cells, 95 wall face references. All four opening directions and the no-corridor layout were tested. The isolated native wall/floor section matches 33,233/33,233 pixels and the south floor lip matches 10,984/10,984 pixels. Bounds, occupied footprints, one-step undo for each room, redo and exact save/reopen passed. No source layout/assets embedded; standalone editor only; native runtime/multiplayer remain deferred.
### Native mine railway and hillside shelf

Select a verified native railway material in Terrain autotiles, then Tools > **Mine railway / hillside shelf builder**. AREA025 supplies 96 observed level two-cell north/south track rows (94 alternating courses), material phase pairs, genuine end and retaining-wall art, 8-unit structural drop and three-course 8-unit bank gradients. Choose an even independent track length, and optionally build the measured hillside cross-section from empty/level zero-height ground with adjustable high/low flat shoulders. Alternatively paint a two-cell level prepared track without changing elevations. All track and bank cells are blocked as in the native cinematic source; unobserved turns, grades and minecart behavior are not synthesized. Source-qualified lower-apron trees use independently spaced placements of the native vegetation reference, four-cell spacing, reusable original shadow swatches, and a dominant neutral grass swatch for extended apron surfaces.

The independent AREA200 example in godot/examples/native-hillside-railway has 48 rail cells, 312 hillside cells, 35 original-profile wall faces, 345 welded along-track edges and six native trees. Source comparison: 23,717 exact rail/cross-section pixels, 12,138 exact terminal pixels, and 15,491 exact isolated tree pixels (51,346 total). All source records, asset references, collision and original hashes are verified. Shape/overlap/bounds/spawn rejection, prepared-lane stroke, one-step undo/redo and exact save/reopen passed. Standalone editor only; original gameplay, server, saves and disc remain unchanged; runtime/multiplayer deferred.

### Irregular native caverns and winding tunnels

Select the native ground swatch in Terrain autotiles and choose Tools > **Cavern / winding tunnel builder**. Click or type the independent centerline, select open corridor radius and black-cap width, preview, then excavate on blank or level open custom terrain. The source learner detects connected floor, steep rock and dark cap families, the two most frequent observed rock grades (AREA024: 6 then 18 native units), the four oriented grades, and actual source-only flat cap transitions. A shared corner field guarantees a level connected open floor and welded two-stage rock walls; outer cap and slopes are solid. The source-only pure opaque-black cap is separately verified pixel-by-pixel from an original native descriptor excluded by the color palette learner. No artificial black texture or timber strips are inserted. Exact source profiles take priority; other bends use bounded nearby art of the same collision, high and low orientation and are counted as approximations. Existing solid/elevated structures, objects, spawn, authored navigation and interactions are protected. Source assets, script codes, and native layout are not copied.

The example in godot/examples/native-cavern-corridor contains 196 contiguous open floor cells, 518 solid rock/cap cells, 1,357 welded adjacencies, 215 exact steep profiles and 29 source-guided nearby profiles. 140 outer cells use the verified opaque-black reference. Four isolated matched-camera comparisons (floor, two rock grades and dark cap) match 8,686/8,686 reference pixels. Narrow diagonal corridors and minimal caps, bounds, protected spawn, undo/redo and exact save/reopen verified. Multiplayer/runtime remains deferred; original disc, game, server and saves unchanged.

### Native timber-lined galleries and raised platforms

Select the native wood Terrain autotile and choose Tools > **Timber gallery / raised platform builder**. AREA024 qualifies a 24-unit solid retaining wall, an observed repeating three-phase south-facing cap/face sequence, a repeated east-facing module, paired lower-floor trim, and actual 24-unit open timber deck floor/edge/corner roles. Select a contiguous level corridor beside a straight two-course solid north/west cavern bank and build an independently sized timber lining. It raises the front and backing cells to the existing rock-cap elevation, retains a real solid wall and preserves the open floor; every end face uses an exactly observed source profile. No source wall coordinates or story codes are placed. The raised deck mode creates a real open level platform on prepared lower terrain, selecting native cap/face combinations for the actual exposed south/east edges and corner. Extend directly to an existing matching-height deck or landing; a separately authored stair/ramp provides access from lower ground. The menu lists only source-observed heights with all deck roles.

The independent example in godot/examples/native-timber-gallery adds eight south and four east timber panels, twelve solid backing cells, twelve source-qualified floor trims, twelve raised open deck cells and 24 source-profile faces (four exact end profiles). All 1,552 untouched interior cells preserve their original authored heights/collision; a separate same-height deck extension test passed. Isolated three-phase south wall, east wall and two-sided deck-corner comparisons match 8,025 + 3,276 + 5,390 = 16,691 original pixels exactly. Protected spawn, bounds, one-step undo/redo for each action and exact save/reopen passed. Standalone editor only; runtime/multiplayer deferred; original game, server, source disc and saves unchanged.

### Native timber access ramps connecting raised platforms

In Tools > Timber gallery / raised platform builder, select **Connect upper deck with native timber access ramp**. The source learner detects repeated two-cell timber material pairs and welded native northbound grades, complete solid high flanks, left asymmetric wall profiles and lower landing art. AREA024 qualifies six paired ramp rows, including one complete three-course shaft with eight native height units per course and 24 total rise. Select the first of two open cells on the southern edge of a four-cell-wide upper landing; reserve three rows to the south for the supported ramp and one level lower landing row, followed by two existing open approach cells. The ramp uses ordinary authored open terrain, not the original event-dependent movement/trigger codes. It removes the now-obsolete four upper-deck fascia faces, creates two solid flank rows with each exact source profile, and rejects conflicts, unobserved outer faces or missing lower/upper connections.

The independent example in godot/examples/native-timber-access builds an 18-cell platform in a newly drawn cavern. Six open ramp cells, six solid side flanks and two lower landing cells form ten welded route edges between the deck and lower terrain. All eight visible retaining faces have source-observed height profiles, three of them exact asymmetric inner profiles and three exact darker outer profiles. 1,734 unaffected interior cells preserve their authored heights and collision. Isolated native ramp, left flank and lower landing matches are 6,010 + 7,644 + 2,324 = 15,978/15,978 pixels. Bounds, protected spawn, missing landing and repeated build rejection, one-step undo/redo, exact save/reopen and original source identity verified. Standalone editor only; native gameplay/multiplayer qualification deferred.

### Native castle hedges and lawn-shadow transitions

Select the darker native green hedge swatch in Terrain autotiles and choose Tools > **Castle hedge / garden path builder**. The native source learner finds a repeated solid green cap, measured retaining height, all four exposed face roles, and the nearby related native lawn. AREA026 qualifies 164 hedge samples at 16 native units above the lawn, with 57 south and 52 east measured side observations and eleven native 2x2-corner lawn/shadow patterns. Draw a cardinal centerline or closed loop on related painted level lawn; vary width from one to four cells and optionally designate a gate interval within a straight segment. New paths can join previously authored matching hedges; adjacent caps and side references are recomputed without copying original layout or story codes. Gate cells remain physically open. Exact exposed side profiles and observed cap connectivity roles take priority; unavailable connectivity masks are counted as nearby same-side native cap roles. Neighboring related lawn is retinted using original oriented shadow descriptors, prioritizing exact corner labels and counting nearest source-only alternatives. Unrelated surfaces, protected objects, spawn and authored navigation stay intact.

The independently authored AREA200 in godot/examples/native-hedge-garden has 199 solid hedge cells, 118 exact native retaining faces, 280 welded hedge adjacencies, eight retiled existing join cells, a six-cell open gate and all 825 open cells connected to the promenade. All 36 stone promenade cells retain their original references and collision. Across the three transactions 193 cap masks were exact and 14 were nearby same-face roles; 244 lawn shade selections were exact with four nearby alternatives. Isolated south, east, two-sided corner and lawn-shadow comparisons match 3,276 + 2,996 + 5,390 + 1,162 = 12,824/12,824 original pixels. Source-only save/reopen, protected spawn, bounds, unrelated terrain rejection, gate geometry and one-step undo/redo per stroke passed. Standalone only; native runtime/multiplayer qualification deferred.

### Castle garden stone enclosure

Tools > Castle stone enclosure / gate builder uses a selected non-green native
stone terrain cap and a related flat lawn. It learns the repeated solid height
and actual cap/retaining-face relationships from the selected donor; unlike
hedges, it derives the darker shadow material separately from native mixed
lawn tiles. Cardinal paths, closed loops, width 1–4, actual omitted gate cells,
join re-texturing, bounds and spawn protection, and one-transaction undo/redo
are shared with the hedge tool. AREA026 Ground 007 qualifies a 24-unit stone
wall with 11 source lawn shadow masks. See examples/native-garden-enclosure
for the independently authored outer wall, actual gate and preserved garden.
This example matches 13,104 isolated native comparison pixels exactly;
nearby source-backed cap/shadow choices are counted separately, not asserted
as exact connectivity masks. Native runtime qualification remains deferred.

### Raised stone platform / access ramp

Select the native stone cap (AREA026 Ground 007) and use Tools > Raised stone
platform / access ramp. Choose a rectangular deck 3-24 cells wide/deep, with
a centered east-descending access 1-6 cells wide. The tool derives the full
24-unit platform rise, four exact cap/fascia roles and the three measured
8-unit ramp courses (including asymmetric south fascia profiles) from the
donor. It generates ordinary open welded terrain; no source split-layer or
jump-down codes are copied, and adjacent ground geometry remains unchanged.
Use the explicit **Terrain faces only** visual-difference switch to isolate
floor and wall terrain from native scene overlays such as platform fences.
See examples/native-stone-platform for the independent authoring benchmark
(17,790 exact isolated pixels). Native 0x70 jump-down ledge support requires
future runtime proof-validator work, and native multiplayer is deferred.

### Native guard rail and alternative access

Raised stone platform / access ramp now offers both separately measured native
directions (east descending and north descending) for AREA026, plus optional
perimeter rail geometry. Each rail sits on the upper corner heights, including
when its storage cell is on the lower lawn. The two-axis source family has 94 X
and 96 Y observations and eight matching combined corners. New same-anchor
two-axis segments can use a genuine paired native record if both exact material
words match, reducing record usage without changing faces; the existing
single-side fence path behavior remains the default. A centered access gap is
actually omitted, and rails do not alter terrain or collision. The two
independent examples/native-guard-platforms decks use 44 rail faces in 42 records;
21,793 isolated source comparison pixels match exactly. Native gameplay and
jump-down qualification remain deferred.

### Castle roof / facade builder

Select a native roof semantic terrain swatch (AREA026 Ground 003). Tools >
Castle roof / facade builder learns complete body and terminal modules with
a measured alternating pair of center courses, raised ridge and exact
south/east facade profiles. Independently choose wing length 3-40 and
1-6 center-course pairs on a level paved plot (AREA026 Ground 002).
The tool builds real solid corner terrain, not an object mesh. The original
void backing uses the source's valid occupied zero-word descriptor so its
intentional transparency is preserved without dropping collision or
substituting synthetic art. See examples/native-castle-roof-wing for a
12×9 independently dimensioned wing. All 157,743 isolated comparison
pixels across 24 matched views agree; alternative orientations and
native runtime verification remain deferred.

### Perpendicular castle roof and paired dormer courses

The castle roof/facade builder now offers the native east-west six-cell
gable alongside its existing north-south variable-width mode. Select
AREA026 Ground 003, choose East-west gable, length 3–40, 0–10 paired
dormers, and interval 3–20. Prepare level donor paving (Ground 002);
one clear course precedes every first bay, and the terminal has its own
native east faces. Invalid overlapping or overfull bay spacing is rejected.

The source learner identifies a complete ascending/descending six-cell
end with real measured east wall faces and matching flat paving. It
collects compatible ordinary body columns and two-column raised bays
with exact positive edge profiles. The selected native material family
qualifies the ridge and eaves rather than blindly rotating textures.
All roof cells are solid, with preserved unrelated terrain and one undo.

Independent example: examples/native-castle-east-wing/AREA200.EMI;
90 solid cells, three bays, 33 exact wall faces, 135 welded edges,
170,292 exact isolated pixels across 12 native-camera comparisons.
No new native runtime protocol, multiplayer playability deferred.

### Joined perpendicular castle wings

Use the Joined L-shaped wings orientation in the castle roof / facade
tool with AREA026 Ground 003. Prepare level Ground 002 paving. Choose
east length (3–40 beyond junction), narrow south length (2–40 beyond
junction), south terminal center-course pairs (1–6), and optional east
dormer count and interval. The tool emits the independent nonrectangular
footprint as one undoable native terrain transaction.

The native 6x6 intersection has diagonally resolved corner geometry
(minimum on the outside ridge, maximum at the inside valley), a pair
of integral chimney cells with measured faces, 29 compatible narrow
south body witnesses, and actual narrow-to-wide transition into the
two-course expanded body and terminal. The example uses 198 solid
cells, 53 exact south/east faces, 327 welded internal edges and 16
one-sided negative joins, preserved rather than reported as welded.
All six isolated roles at four cameras match 449,688 source pixels.
See examples/native-castle-joined-wing/AREA200.EMI and receipt.json.
Native runtime validation remains deferred.

### Native paved raised castle estate

The raised stone platform/access ramp window offers Native paved
terrace (matches access ramp) when the ramp's real upper landing
material has all four native flat/retaining/corner source roles.
AREA026 Ground 007 learns Ground 002 paving, including 277 flat,
34 south, 44 east and two dual retaining witnesses. The option
leaves the original stone mode unchanged and applies the actual
paved cap/faces in one operation with the same qualified graded
access and optional railings; no hybrid border or event code is
invented.

The example at examples/native-castle-estate/AREA200.EMI combines
a 24x24 raised paved courtyard, 4x3 access slope, 92 rails in 91
native records, joined 198-cell roof on the +24 deck, a lower
54-cell hedge garden with aligned gate, and a smart-terrain paved
approach. All 1,512 open connected cells, exact original roof/ramp/
wall references, rail records, undo/redo and save/reopen are
verified in editor topology. 34 unsupported path transition masks
retain the existing original lawn art. Four distinct paving roles
and both access orientations match all 19,577 isolated native pixels.

The composed layout makes the existing renderer's terrain-then-
scene layering visible: rear rail quads can overlay intervening
high roofs in preview. This requires a separate native row-order
occlusion regression; runtime playability remains deferred.

### Native terrain-following rail preview occlusion

The composed castle estate revealed a real renderer-layer defect:
the editor previously drew all terrain before all scene records,
causing rear railings to appear on top of nearer high roof terrain.
Area_DrawGridActors and Area_CellDrawLayer in the native engine
append terrain row packets and dispatch next-row records; ordinary
Area_CellDrawSides op63–74 uses the same field scene draw mode.
The editor now queues qualified ungrouped side-op rail records at
their rotated cell-row boundary before visiting nearer terrain,
including rows that are unpainted, offscreen or excluded by a
comparison. Explicit scene-only isolation, authored mesh grouping,
underlays and non-side-op scene order remain unchanged.

Rendered before/after test of the same four strictly farther rail
and opaque roof witness pairs: 2,015 distinct overlap pixels all
incorrectly showed the rail before; all 2,015 show the roof after.
Four strictly nearer foreground rail controls preserve all 958
overlap pixels; all 2,956 non-overlapping opaque rail pixels are
unchanged. Comparison is actual rendered coverage, not a manual
mask; the front yaw-two witness was refined to exclude an adjacent
rail record, while all rear witnesses stayed identical. Qualified
estate screenshot shows the rear rail correctly disappearing beneath
the higher castle silhouette. All source map references, heights,
collision and 91 rail records are untouched. See
examples/native-castle-estate/rail-occlusion-before.json and
rail-occlusion-after.json. General scene ordering and native runtime
remain separate work.

## Woodland switchback terrain construction (AREA035)

Tools > Woodland switchback trail builder learns a connected native open path, steep earth and lawn style from the selected terrain family. Draw a cardinal centerline and specify width and signed rise. Independent level landings, two-unit trail courses and welded eight-unit earth banks preserve the exact route corners rather than copying a source map. Source art selection prefers exact observed shape and matching adjacency; ten uncommon bank shapes in the example use explicitly reported nearby oriented art while the geometry remains welded. All 165 open path profiles and 221/231 bank profiles are observed exactly, and 792 shared edges and 1,536 unaffected terrain cells were checked, including original source refs. Seven isolated grade roles at four camera yaws matched all 27,586 pixels. Negative grade, bounds, retrace, diagonal/insufficient grade rejection, spawn protection, undo/redo and exact save/reopen passed. See examples/native-woodland-trail. Native gameplay remains deferred.

## Native seeded woodland groves (AREA035)

Tools > Woodland grove / understory designer places verified native plant variants on an existing lawn using seeded irregular spacing, optional bounded rectangle and tree trunk occupancy. It learns a repeated complete 3×3 shade motif whose outer boundary predominantly matches the selected native lawn, and actual native vegetation records; the source-specific 0xF0-range markers are not copied into authored collision. The AREA035 independently authored sample contains 24 trees, 12 smaller plants, 216 shade cells and 12 small caps; all 396 trail/bank cells and 1,704 unaffected cells retain source references and original geometry. 38 repeated shade witnesses qualify four native tree variants; two small plant variants use verified native flat center art. All 261,066 isolated source comparison pixels across six plant roles and one shade role, each at four yaws, match exactly. Determinism, weighted and balanced mix, regional bounds, storage reservation, optional ordinary solid trunk, spawn protection, exact save/reopen and single undo/redo passed. Native runtime remains deferred. See examples/native-woodland-grove.

## Native vegetation and field-scene depth ordering

Native scene geometry and terrain share the field ordering table (Area_CellDrawLayer and the scene dispatchers). Ordinary field records are now interleaved with terrain by rotated row; the editor waits through actual projected horizontal ground-contact footprints for native plant pairs and indivisible authored mesh groups so flat terrain cannot clip their bases. Special non-field quad records (0x4000), underlays, source masks and explicit isolated comparison paths retain their separate handling. All 200 source AREAs confirm 19,057 op0 records with 1,159 separate-layer records and no mixed flags. Actual rendered before/after controls show 1,875 incorrect rear opaque plant pixels hidden by the nearer terrain across four yaws, all 5,895 foreground overlap pixels retained and 4,956 coplanar-root overlap pixels retained. Five existing cottage tree/house controls preserve all 6,221 rear/front overlapping pixels. This is a row/footprint editor preview correction; arbitrary intersecting 3D meshes and native runtime playability remain separate. See examples/native-woodland-grove/vegetation-occlusion.json and baseline receipts. Full cottage matched-camera MAE/ROI unchanged; tent screenshots unchanged across four views. No map, collision or original art modifications.

## Native irregular mountain terraces (AREA067)

Tools > Native mountain terrace designer learns the selected lawn's connected
native rock materials, observed open grades and native solid bank profiles.
Draw the summit outline, then the lower, shelf-landing and summit access
anchors on a cardinal line. Adjustable shelf/summit heights, shelf width,
access radius and middle landing length author welded shared vertices rather
than importing native layout. The builder pins the access and summit core,
reconciles neighboring bank elevations with source-measured grades, selects
oriented art by source profile, native adjacency and edge colors, and rejects
disconnected tiers, unavailable grade directions, protected objects and
unrelated existing terrain. One transaction permits exact undo/redo.

The independent 46x44 example contains 694 affected cells, all 420 open
cells connected, 178 level summit cells, 185 level shelf cells, and a
75-cell access lane. Of 274 solid banks, 234 match exact native profiles
and 40 use explicitly identified nearby source-oriented art while retaining
the authored geometry. All 420 open cells use exact native profiles.
1,388 shared edges and 1,154 unchanged lawn cells were verified; 28 native
art variants, no missing walls or unsafe seams. Four-camera isolated
comparisons of all four bank directions, the open access grade, shelf and
summit match 27,582 source pixels. Translated and reversed-access layouts,
malformed/insufficient grade rejection, protected spawn, save/reopen, and
unchanged disc references passed. See examples/native-mountain-terrace.
Native gameplay remains deferred.

## Native open rolling landscape / signed hill and valley designer (AREA196)

Tools > Native rolling hill / valley designer accepts up to 24 independent
elliptical features on the selected original outdoor ground. Choose a center
using the map, radius on each axis, signed rise/depth, and rotation; add,
edit or remove features and preview their combined signed contours. The
raised-cosine height field blends the features at shared integer vertices
and uses source-qualified open profiles, not imported source geography.
Small bounded source-guided corrections are allowed only at unpinned internal
vertices; unqualified grades or edge footprints fail without altering the
document. No artificial steep/blocked cells are introduced. Existing relief,
unrelated material, spawn, exits and objects are protected.

AREA196 Ground 001 supplies 167 pure-material open slope profiles and 43
flat source descriptors. The independently authored 50x46 example has two
+10 hills and a -3 valley, with 897 exact profile cells (62 flat, 617 grade
1, 215 grade 2 and 3 grade 3); no vertex adjustment needed. All 2112
interior cells are open and connected in editor topology, 3588 directed
shared-edge checks passed, and all 1215 unaffected cells retained geometry
and art. Five verified native art variants; zero missing walls or new
unsafe seams. Five isolated source roles across four camera angles matched
16,147 pixels exactly. Translated landscape, rotated negative basin,
invalid steep/border/material rejection, protected spawn, single undo/redo
and reference-only save/reopen passed. See examples/native-rolling-landscape.
Native gameplay remains deferred.

## Native slope-aware desert scenery and ground-detail scatter (AREA196)

Tools > Native desert scenery / ground detail scatter learns unconditional
native standing billboard anchors, eastern record storage, exact normalized
corner profiles, native blocked anchor caps, and repeatedly isolated open
ground detail families around the selected native material. Seed/count,
minimum spacing, bounded region, slope preference and variant balance
scatter original art references without copying source layout. Exact terrain
profiles preserve ground offset including native half-height positions. A
full open local ring protects passage around every blocked anchor; protected
content, other materials and occupied storage are excluded. Open details
never change collision. Partial counts are reported rather than fabricated.

AREA196 offers three native cactus variants across eight anchor profiles and
two ground-detail families across eleven isolated profiles. The independent
50x46 rolling desert has 24 standing props (21 on slopes), 40 open details
(all on slopes), all 2,112 corner fields unchanged, 2,048 untouched art
references, and all 2,088 remaining open cells connected. All 24 compiled
op39 positions, native words, frame boxes and storage cells verified.
Six isolated native roles at four yaws match 20,428 pixels exactly. Seed
determinism, alternate seeds, region bounds, partial placement, protection
of existing scenery and spawn, undo/redo and save/reopen passed; no missing
walls or unsafe seams. See examples/native-desert-landscape. Native gameplay
remains deferred.

## Native ladder access / raised landing (AREA099)

Tools > Native ladder access / raised landing learns contiguous flat
east-facing native B3 climbable wall strips, with paired ordinary open upper
and lower landings, exact native drop and cap/east face references, and
verified source reach classes. The artwork may be a natural rock climbable
face rather than a wooden ladder, as in AREA099. Build a variable-width
raised landing or install a source-qualified strip on an existing matching
east drop. A new landing requires an actual same-drop south retaining
face with a compatible ground family; existing-edge installation preserves
the previously authored cliff. The existing source traversal stamp and
compiler enforce the real B3 code and width proof. No new runtime semantics,
arbitrary rotations or synthetic traversal codes are introduced.

AREA099 Ground 001 provides five qualified runs: 21/24/24/27 native
units with buildable south wall art, and a 15-unit existing-edge-only
style. The independent 30x24 example has 15 raised cells and three B3
climb cells at a 21-unit east face (width classes 3,3,1), eight exact
native wall references, both upper and lower landings ordinary open,
601 outside terrain cells unchanged, and no missing walls or unsafe seams.
Two nonterminal ladder courses isolated across four camera angles matched
28,318 native pixels exactly. All four buildable styles, a translated wider
landing, existing-edge installation, protected spawn, undo/redo and
save/reopen passed. See examples/native-ladder-terrace. Native gameplay
and multiplayer remain deferred.

## Native polygon lake / island / causeway (AREA067)

Tools > Native polygon lake / island / causeway uses the same source-verified
animated surface and relief compiler as the channel builder. Select a native
Terrain autotile material after painting flat open ground. Click the outer
polygon corners, optionally an inner island polygon, then two cardinal
causeway anchors (outside the water outline, ending inside the island). The
3/5/7-cell nominal corridor has protected banks and at least one continuous
dry, level walkable lane. Preview blue water, brown banks and green dry core.
A lake may also omit the island, or leave an isolated island. The tool rejects
crossing outlines, fragmented wet areas, missing source spans, protected
navigation/scenery and out-of-bounds or unprepared ground. One undo per lake.

The independently drawn 34x30 example uses AREA067 Ground 001, 195 wet cells,
110 banks, 68 animated source planes (39 2x2, 19 1x1, 10 2x1) and 47 preserved
dry core cells, including 28 island-core cells. All 591 dry cells remain
connected and unchanged. Three native plane sizes across four camera angles
matched all 32,528 isolated reference pixels, with 50,213 blue pixels actually
changing during the source palette cycle. 90 bank profiles were exact and 20
used nearby source-oriented art; zero missing bank material, missing walls
or unsafe seams. The island/causeway geometry is independently authored, not
an observed original island. Island-only and no-island cases, invalid geometry,
protected spawn, save/reopen and undo/redo passed. Native gameplay is deferred.
See examples/native-polygon-lake.

## Native diagonal retaining edge / cut (AREA126, 132, 133, 134)

Select a supported original AREA in the asset palette, then choose Tools >
Native diagonal retaining edge / cut. Build mode previews a full cut across
the painted map from west to south/east, descending exactly 12 native
units from a level upper map at its void height. Select the first lower
cell and the southeast diagonal length (1–64). Both straight ends use
actual native south retaining courses; the lower diagonal cells retain
solid code 16, with a blocked upper edge and ordinary open adjacent
lower ground. Install mode places the same real diagonal faces and
triangular caps onto a prepared matching stepped boundary. Only the
observed +X/+Y orientation is supported. The source zero-word south wall
slot remains a real native reference, not an invented suppression.
The wall and cap share just one edge and render with the normal original
FT4 path; a prior CPU raster pass caused 12 mismatched sampling pixels
at edge-on angles, now eliminated.

The 30x26 independent example has eight diagonal courses (16 native
faces), 20 ordinary horizontal retaining courses, 364 lower cells
(including eight blockers), 28 upper edge blockers, 356 open connected
lower cells and 280 open connected upper cells. No missing wall or
unsafe seam. Eight isolated source/draft comparisons (two source
roles times four camera angles) matched all 23,064 pixels exactly.
Unrelated terrain, spawn/objects, source provenance, alternate
source AREA styles, shorter cut, prepared-edge install, undo/redo
and save/reopen passed. Both elevation bands are separately open;
traversal between them requires a separately authored access route.
See examples/native-diagonal-retaining. Native gameplay deferred.

## Native crystal spire / raised pedestal designer (AREA049)

Select AREA049 in the native asset palette, prepare level painted terrain
from that AREA, and choose Tools > Native spired pedestal / roof designer.
The tool learns eight repetitions of the original eight-face crystal
spire packet and two complete solid foundation variants: 3x3 with a
22-unit rise (two flat-perimeter source witnesses), and 5x5 with a 28-unit
rise (one flat-perimeter witness). The crossed crystal faces, triangular
top, stepped relief, exact south/east fascia and native perimeter art
are retained as source references. Click each independent center with
the selected variant, preview the full blocked foundation and open ring,
and apply in one undoable transaction. Do not place overlapping rings
or over existing navigation or objects.

A 36x28 independently designed sample contains two spires of each variant,
68 blocked foundation cells, 84 exact retaining faces, 80 open perimeter
cells and 32 real native scene faces. All 816 open cells are connected,
736 unrelated cells are unchanged, and no unsupported seam or missing wall
is introduced. Three native witnesses, roof and pedestal separately, across
four camera angles (24 comparisons) match all 183,472 source pixels exactly.

Two general fixes were prompted by this construction benchmark: validated
native mesh references now normalize integral JSON numbers consistently in
the map codec, catalog and saved templates to prevent false roundtrip
mismatches; and a complete translated original static op0 multi-face packet
retains its exact ordered grouping if every face, condition and relocated
storage cell is verified. Separating its crossed faces into individual
packets previously reordered the crystal at certain yaw angles. Face-budget
accounting remains unchanged and incomplete, transformed, or split-cell
packets continue along the existing compiler path. All 11 targeted prior
regressions passed, including 200-area codec, scene records, 1,453-mesh
catalog, drawer rotations, AREA053 and AREA160 full source scene comparisons.
Native gameplay and multiplayer are deferred. See examples/native-spired-pedestals.

## Searchable construction workbench

Use the Build tools toolbar button or Tools > Construction workbench.
The workbench groups 31 existing construction actions into Architecture,
Terrain, Paths & access, Water and Scenery. Search by structure, feature,
source AREA number or category. Each action explains what to prepare and
shows the verified native benchmark source(s), where applicable.
Choose the current palette, switch to the suggested source only, or select
the recommended AREA and exact terrain/wall swatch and open the builder
in one action. Alternate verified sources remain selectable; the original
builder's source eligibility rules still apply. No map data changes merely
by selecting a source or opening a tool. Existing 25 direct Tools commands,
four specialized construction forms and two cliff brushes are retained.

Headless qualification opened all 31 real tools, including 29 suggested
source launches, and tested search, category filter, alternate source
selection, source only, invalid current source, read-only native map
restrictions and unchanged draft/undo/redo state. Native gameplay remains
deferred; the standalone editor is independent of the regular game/server.

## Whole native animated torch (AREA074 and AREA120)

Original scene census across all 200 AREAs found 57 supported op16 records:
28 single-run and 29 two-run packets. The latter are synchronized crossed
flame planes, not evidence of rotating mechanical machinery. AREA074 and
AREA120 also contain a matching five-face metal/wood torch support immediately
before the two-run flame record. Their exact vertical contact, common
record cell, resident frames, flat native footprint and one blocked
support cell are verified before admitting a complete seven-face object.

Choose either AREA in the asset palette, select Whole native objects (3D),
and search Native animated torch. Double-click to activate Stamp composite;
place complete standing torches on the map. Each carries its original
solid support cell, both flame planes, all six original frames per plane,
12-tick period, exact thresholds and source-only material/geometry
references. The composite may be rotated with the existing composite builder.

The native compiler retains a complete contiguous op0/op16 source record
when all ordered members, conditions and shared relocated storage cells
match. The previous per-face path remains for partial or split-cell packets,
and the original scene/material budget still counts every face and frame.
The preview's depth sort now resolves equal-cell records in original byte
order, matching the sequential native Area_CellDrawLayer record traversal
rather than an unstable sort. This corrected an 8.24% same-cell color
mismatch in the first torch comparison. Visual Difference now provides
Animation tick so source and draft animation frames can be compared at
the same phase, rather than only tick zero.

The independent example contains four complete torches (28 faces, eight
record packets, 48 frame references, four source collision cells and 392
open cells) with safe spawn and no retail geometry copied to its draft.
All 48 comparisons (two original witnesses times four yaw angles times six
frame phases) matched 319,846 isolated pixels exactly; six distinct flame
images verified actual animation. Rotation, source identity, undo/redo,
repeat brush skip and exact save/reopen passed, together with nine prior
headless regression checks, including the original AREA053 two-plane campfire
and AREA160 source scene. Native gameplay/multiplayer remain deferred.
See examples/native-animated-torches.

## Native rotating-part reference preview (opcode 34)

The all-200-AREA billboard census found 1,156 original op39 records, all
single-frame. No animated billboard sequence was invented. The actual
missing native moving geometry is opcode 34 (Area_DrawParts), with 66
records and 266 model faces across 13 AREAs. Of those records, 52 have fixed
rotation and 14 have genuine continuous motion; the observed moving
cycles are 64 and 512 native ticks.

The reference preview now decodes signed 10-bit model vertices, signed
native origin, packed per-face rotation and packed angular rates. It
evaluates the original integer frame-count formula and the fixed-point
RotMatrix Rx*Ry*Rz coefficients before the existing editor orthographic
projection. All resident art comes from the user's selected original disc.
The new Freeze animation and tick controls on Reference permit inspection
of a stationary frame or resuming motion. The cell inspector lists the
number of model faces and exact native period. Reference canvas clipping
prevents tall geometry from painting over controls.

The source census was checked against all 200 maps. An independent Python
oracle calls the existing installed native runtime DLL's RotMatrix export:
1,038 distinct model matrices match exactly, and 44,016 model-space vertex
phase checks agree within float32 display representation. The real AREA037
windmill rendered at ticks 0, 7, 13, 21 and 64, with different intermediate
images and an identical full-cycle image at tick 64. Eight prior focused
regressions passed. These are native-math and editor-render tests, not
native camera pixel-parity or gameplay validation.

Custom placement of opcode 34 remains explicitly deferred: native
Area_DrawParts currently lacks the hosted borrowed-quad resolver and the
production runtime donor/scene validators do not accept relocated rotating
records. The editor therefore previews these original records, but does
not produce an incompatible custom map or disguise them as static quads.
Reference scenery selection and subsequent full-map recreation audit receipts
identify the preview-only records. The regular game/server build is unchanged.

## Reusable construction prefab library

Choose Edit > Construction prefabs. Select an entire rectangular region
of an authored AREA200 map, including a surrounding margin, name it and
click Capture selected rectangle. Save prefab creates a portable
.bof3prefab.json reference-only file in the editor's persistent prefabs
library (or a separate chosen authoring directory). The searchable
library reloads after editor restart. Use Load selected prefab or
double-click the row to inspect the actual 3D preview; select an upper-left
destination cell in another custom map and click Place at selected map cell.

Unlike the earlier in-memory floor clipboard, each persistent prefab
contains a bounded semantic mini-draft: exact floor references, all four
signed corner heights, void relief, independent/native-step terrain,
retaining-wall materials (including suppressed native east wall slots),
complete authored/native objects, and qualified source traversal, width
region and shading/plume references where fully included. Mini-drafts go
through the same normal document and native reference validators; no
proprietary image or native bundle bytes are saved. Original scripts,
spawn, exits, interactions, actors and zone settings are intentionally
not copied. Existing Copy/Paste region remains available for simple
or sparse terrain clipboard work.

Capture rejects partial structures/retaining edges instead of silently
flattening or omitting them. Placement checks the current donor hashes,
the entire bounds, existing scenery/navigation, exact geometry and
collision, source-width/traversal constraints and the boundary seam.
By default a rectangular prefab is placed at its saved absolute corner
heights; prepare matching surrounding terrain. Enable Match anchor terrain
height to align its upper-left corner to the destination, or enter an
additional signed elevation offset. The individual corner heights, native
wall profiles, relative model geometry and source traversal/width proof
offsets move together; the stored prefab is unchanged. The normal game/server is untouched,
and native gameplay/multiplayer validation is deferred.

The independently authored Crystal Courtyard combines a native stepped
crystal pedestal and two six-frame animated torches in a 15x14 region.
Persistent save/load across editor restart followed by two placements
produced 420 exactly matching floor/collision cells, 60 original wall
references, and six whole objects. Across six animation ticks 264
scene-face comparisons matched; all eight matched-camera renders matched
210,146 pixels exactly. Independently placed authored cottage geometry,
vegetation, native ladder traversal and source wall shading also passed
capture/paste. Partial geometry, wrong donor identity, embedded spawn,
overlap and out-of-bounds placements were rejected; two atomic undo/redo
transactions and exact saved-map reopen passed. Eight previous focused
regressions passed, including the older clipboard and preference restart.
See examples/native-construction-prefabs.

### Interactive prefab stamp

In Edit > Construction prefabs, load a prefab, choose the optional
automatic terrain alignment or manual signed offset, and click Activate
canvas stamp. Hover its upper-left destination; amber indicates checking,
green a fully validated footprint, red a blocked placement. A click
stamps the complete region once; the brush remains active and every
successful stamp is a separate undo step. Select Inspect / select to
leave the brush. A source-aware perimeter check rejects incompatible
retaining edges instead of silently distorting the source structure.

The signed-height test placed the courtyard twice each on newly authored
-8 and +12 elevation drafts. All 840 floor/collision comparisons and 528
scene-face animation-phase comparisons matched after height adjustment;
all 16 rendered matched-camera comparisons matched exactly (420,292
pixels). Both maps saved/reopened exactly. Native ladder traversal proof
offsets were also verified at +12. Native gameplay remains deferred.

### Source-compatible quarter-turn rotation

In the construction prefab library choose the 0°, 90°, 180° or 270°
placement orientation. The rectangular footprint, signed corner sequence,
whole authored/native mesh anchors, integer face vertices, collision and
native animation references rotate together. The library's original
prefab is not changed by placement. The preview and stamp both use the
validated rotated version.

The default rotates floor artwork only when a verified original floor
descriptor has the required UV permutation, matching page, palette,
brightness and ordering (or the static source image is exactly rotation
symmetric). Enable Keep ground texture direction explicitly for world-
aligned terrain artwork when a rotated donor descriptor is unavailable.
It does not change the geometry transform. Native side slots cover
descending east/south faces; supported east-to-south and south-to-east
turns preserve vertex/UV order. Incomplete north/west retaining geometry, suppressed
east faces, source-specific traversal/width/effect proofs, vegetation,
source-anchored sprites and source-qualified water planes are not silently
converted. Odd turns of nonplanar FT4 floors are refused because the
native triangle diagonal would change. Unsupported transforms are
explained in the library and cannot stamp the unrotated original.

An independently built asymmetric cottage was captured as a 15x12
prefab and placed in four directions using AREA001 asymmetric pavement
variants. All 720 floor/collision and 260 integer geometry comparisons
matched; three matched-camera rotation renders matched all 274,290
pixels exactly. The native torch matched all 126 animated face-phase
checks. Signed planar ramp rotations, east/south retaining slot
roundtrip, explicit world-aligned floor choice, diagonal refusal,
atomic undo/redo and exact save/reopen passed. Native gameplay remains
deferred; the regular game and server were not rebuilt.

### Complete north/west retaining faces

Tools > Native reverse retaining faces (also searchable in Construction
Workbench) is an optional custom-area construction tool. Choose the source
AREA or a native Wall link swatch, select the high-side cells, and preview
the required edges. The whole-map checkbox finds eligible profiles
without painting or changing terrain. Two modes distinguish source evidence:

* Complete walls: converts an existing opaque east/south native wall link
  FT4 into an intact 180-degree source-mesh placement on the adjacent
  lower cell. The exact four endpoint heights, source descriptor/UV,
  vertex order and signed placement height must match; no new tile slot
  or invented texture is used. Existing positive wall materials from the
  same source are preferred. Select a wall link swatch to restrict style.
* Original reverse scenes: installs only observed, reusable Always-visible
  native static quads whose four endpoints exactly match a north/west
  edge. Some of these are intentionally alpha-masked foliage/trim rather
  than opaque retaining walls. This option preserves that original art.

The read-only census of all 200 original AREA bundles found 33,322
painted-to-painted reverse edges and 29,923 reverse edges beside void.
Only 20 exact static full-edge scene quads matched the painted edges;
18 were admitted as reusable Always-visible native meshes from ten
source AREAs. There were 3,159 op63–74 side records; the original
Area_CellDrawSides source establishes their separate eight-unit trim
geometry. Area_CellUpload retains only the original east/south link
slots. The editor deliberately does not fill missing retail walls or
modify original map bytes. It refuses profiles without exact source
evidence, skips duplicate exact faces, and reports unsupported edges.

The independent AREA172 8-unit platform has 48 blocked top cells,
14 original east/south links and 14 complete north/west native mesh
faces. Exact original reverse-scene mode and opaque source-link mode
each preserved the complete collision width table and terrain. The
eight isolated source/rotated-mesh matched-camera comparisons matched
13,056 pixels exactly. Four actual editor views passed visual inspection.
Complete custom assemblies use view-facing culling for their connected
high surface, so back walls do not show through the top; the retail
renderer and ordinary scenery are unchanged. Undo/redo and exact
save/reopen passed; regular game/server and native gameplay qualification
remain unchanged/deferred.

### Rotating complete retaining assemblies

An enclosure made with Complete walls (opaque rotated native links) can
now rotate as a single construction prefab. Capture the entire structure
and surrounding low cells. The converter reconstructs the source-positive
wall FT4 vertex order from the authored terrain and the exact source
reverse meshes, rotates every ordered vertex about the selection, and
chooses the native representation by the resulting outward normal.
East/south faces retain original tile links; north/west faces become
source-derived scene FT4s anchored in the adjacent painted low cell.
A source link candidate must have the same resident donor material word
and the exact requested ordered vertices. Native source references and
texture orientation are retained, without storing extracted art. Shared
donor words may use an equivalent observed source descriptor offset.
The materialized result is checked for duplicates, missing faces, exact
world coordinates, source material identity, collision and corner heights.
If any reverse edge is unfilled or its source profile cannot represent
the transform, placement is refused instead of dropping a wall.

The independent 17x13 L-shaped signed-height terrace contains 42 raised
cells, 15 positive tile links and 15 exact reverse scene FT4s. All four
placements verified 120 ordered retaining faces and 884 corner/collision
cells; three inverse conversions preserved semantic geometry/materials.
An additional +8 placement preserved all faces after height translation.
The primary three matched-camera rotations matched 192,480/192,480 pixels.
A separate contrasting pavement variant matched 192,462/192,480 pixels
with identical silhouettes and exact ordered geometry/UV/materials; the
18 differing samples lie on two raster rows at odd quarter-turns. They
are not counted as exact and remain a renderer sampling discrepancy.
Original prefab preservation, incomplete-enclosure rejection, atomic
undo/redo, and exact saved-map reopen passed. The library and stamp
status now count generated reverse meshes as retaining faces.
### Camera-relative planar floor raster parity

The 18 contrasting pavement samples were caused by Godot's screen-space
polygon triangulation changing when the same affine quad began at a
different physical corner after a quarter-turn. The editor now submits
planar native floor vertices and their UVs in the same camera-relative
order. Nonplanar cells retain their original vertex order. No texture
pixels, source material descriptors, physical geometry, or collision data
are changed. Both the primary and contrasting pavement benchmarks require
strict pixel equality: 192,480/192,480 pixels each across three rotated
camera pairs (384,960 total).

### Reusable parametric construction material styles

Tools > Construction designer now offers three ready-to-use native
material sets: McNeil cottage (AREA000), fabric canopy (AREA053) and
temple stone (AREA042). Select a style and Apply material style; then
edit the form's dimensions or individual roles and regenerate the
preview. Styles intentionally store no geometry, dimensions, collision
layout, texture pixels or map coordinates. Compatible dimensions remain
unchanged, and switching forms clears the previous material roles.
The native archive fingerprint and every role's category, descriptor,
resident art and static palette status are verified before applying.
Missing/mismatched sources or malformed references leave the designer's
previous settings and materials intact.

Save style writes a .bof3style.json reference-only role set into the
local construction-styles preference directory by default. The designer
autoloads its library listing and can open an external style file.
A saved style is distinct from a reusable mesh object or map prefab.

The independent 37x29 market example uses the editor's terrain brush
and three styles for four newly authored constructions: a 4x3 workshop
(80 faces), 6x4 lodge (116 faces), 4x3 fabric canopy (24 faces), and
6x4 low temple portal (64 faces). The two cottages use the same material
set but different authored dimensions, roof heights and geometric faces.
The saved ten-role style was restored in a newly opened designer;
invalid source fingerprints, unknown roles, incompatible forms and
unverified unused swatches were rejected atomically. All four structures
compiled as original reference-only editor geometry, undo/redo and exact
map save/reopen passed. Native gameplay remains deferred.

### Vessel construction research: tapered ship bow and deck machinery

A headless census across the 200 supplied original AREAs measured
18,454 Always-visible static quads, including 85 diagonal vertical
quads and 23 connected non-axis-aligned wall groups. No group formed
a complete closed rounded tower. A separate axial extrusion census
identified 156 multi-faceted profile groups. Visual inspection of
AREA101 identifies one especially useful independent construction
benchmark: the tapered metal vessel bow, deck and rope winch.

The source learner identifies four verified examples in AREA101,
AREA130, AREA131 and AREA187 without copying source maps. Each has
three consecutive south-facing tapered bow panels, one-cell axial
courses with lateral displacement 1, 1/2, 1/2; the tip is 23 units
above sea level, falling one unit per course. Deck height is +12;
11 solid prow terrain cells follow measured profiles across five
columns (23→22→21→20→19→12). Three matching north and south cap
roles, the deliberate invisible south wall slots, three straight
body wall/deck roles, sea and north deck art, and the seven original
winch faces are independently source-qualified. The winch has
five original faceted rope surfaces and two end frames; its axial
span is two cells, maximum height 10.5 above the deck, and three
solid native support cells. AREA101/130 use sea level +8 and
AREA131/187 level 0. Native camera-facing artwork is incomplete
from rear directions, so a new authored vessel must explicitly
close the reverse hull without claiming those generated faces
are original source geometry.

This checkpoint is source analysis only. A selectable hull builder
will generate its own five-cell-wide tapered foredeck and adjustable
length, correctly match native surface material roles, preserve
blocked water/solid prow and open deck collision, and explicitly
complete reverse walls. The ordinary game/server remains unchanged;
native playability is deferred. Source scan scripts: audit_polygon_
architecture.gd, audit_architecture_extrusions.gd; focused source
learner test_ship_source.gd validates the four source examples and
rejects unrelated AREA049/126/053.

### Native shipyard / tapered hull designer

Tools > Native shipyard / tapered hull designer (also in Construction
workbench) uses the selected verified vessel source. Select the bow
tip in the blank custom area and set the main deck length (4–24 cells).
A single transaction builds an original fixed five-cell-wide tapered
foredeck and adjustable deck; the preview identifies blocked sea,
solid prow/edges, and open raised deck. Native hull material and plank
roles are learned from the source witness, including the deliberate
zero-word south seams. Repeated ordinary deck plank materials are
preferred over isolated hatches. Existing sea art/palette is retained,
not overwritten by the donor's invisible-water palette.

The 11 solid tapered foredeck cells have native signed corner profiles.
Three mathematically generated bow sections each include the true
angled wall and triangular cap, and their newly authored reverse
counterparts close the opposite hull. The end closure, north side and
reversed inner foredeck lip are independently authored from original
material references; a straight stern uses the repeating native side
material, not a claim of exact retail stern geometry. The level
wooden deck is 12 units above sea and has actual open terrain collision;
the surrounding sea and outer lip are blocked. The editor requires
painted level ground and protects existing objects, navigation,
inbound locations and spawn. The first original AREA101 cap is
degenerate; the new vessel supplies a proper authored triangular cap
using the verified material instead.

A general opt-in outward-facing visibility field on authored
construction quads is restricted to actual vertical top-to-bottom
faces. The preview derives visibility from face normals and camera yaw;
high-side terrain is identified by actual inward sampling of the
sloped or diagonal wall top edge. This closes the rear-camera black
triangles without changing retail draw order, normal objects, source
material data, geometry or collision. The final independent example
has two hulls from AREA131/101, main lengths 12 and 7, 129 hull cells,
63 open deck cells, all 231 terrain/collision cells checked, 102
unchanged sea references, 39 native positive links, 10 authored
stern links, 53 authored hull faces and exactly the 129 enclosed high
cells. Nine source bow roles preserve ordered vertices and material
words; 34 actual isolated matched-camera comparisons match all
63,877 pixels exactly. The whole hulls were visually inspected in all
four directions. Atomic undo/redo, original source role validation,
bounds/overlap rejection, open-deck spawn authoring and exact map
save/reopen passed. Native gameplay is deferred; deck machinery,
cabins, railings and connected boarding are the next construction
benchmarks.

### Native-style deck rope winch

The shipyard now has an optional native-size bow winch, built
atomically with the hull, and independent deck machinery controls.
Select a clear level deck cell, choose axial length (1–3, native size
2) and orientation; preview validity, then place. The original
five visible faceted rope surfaces and two end frames are generated
from measured integer geometry with native material references.
Three independently authored reverse/underside surfaces close the
drum so it can be viewed from all directions; they are not claimed as
source geometry. The axial span can be changed as an explicitly
scaled original variant. Native-size machinery blocks three deck
cells; scaled length three blocks four. Existing scene intersections,
overlapping collision, protected spawn, retained traversal and
non-level foundations are refused without modifying the draft.

Two new vessels have a native-size bow winch and a different
length-three, quarter-turned standalone winch. All seven source
faces match ordered geometry and original material; 28 actual
isolated matched-camera comparisons match all 34,334 pixels
exactly. All ten scaled rotated faces were verified in native
compiled coordinates, seven solid deck cells and 44 unaffected
open deck cells checked. All four full-vessel views were visually
inspected. Integrated and standalone undo/redo, safe spawn and
reference-only save/reopen passed. Native gameplay remains deferred.

### Native cabin and raised side walkway research

An independent learner identifies the full six-course, two-cell-wide
native vessel cabin in AREA101/130/131/187. The deck-relative roof is
22→26, then flat 26, and 26→22 on the final course. A 10-unit
chimney at the fifth course uses actual source cap and two native
side material roles. Six original south-side façade panel roles
include a two-part window, two-part porthole and remaining plain
wooden wall panels. Native east-facing end walls, a measured
north-facing sloped end panel and a scene-based interior window
partition were separately qualified. The side walkway has an
eight-unit platform followed by 8→4 and 4→0 open stair courses,
original floor and south retaining link references. Four source
witnesses match; unrelated native AREAs are rejected.
The source learner is a checkpoint for the next parametric authoring
tool, not a claim that cabin construction is already available.

### Independent ship cabin and physical deck stairwalk

The shipyard can now install a 6–9 course cabin, either with a new
vessel and optional winch or independently on an existing level
three-cell-wide deck. The two-cell-wide cabin uses actual native
floor/roof relief and solid collision, not a flat scene overlay.
Paired window/porthole materials, sloping end roof courses,
10-unit chimney, native east and south wall links and the open
8-unit side stairwalk are generated from the selected original
material roles. Additional courses use original wood trim; the
reverse wood and chimney closures and recessed window backing are
independently authored. The staircase has a level landing and
two real 4-unit descending courses connected to the open deck.
Protected actor, spawn, traversal and scene intersections fail
without changing the document.

The two fresh vessels (six and eight cabin courses, with bow
winches) contain 28 solid cabin roof cells and 14 traversable
stairwalk cells. All 42 terrain/collision checks and 35 ordered
native source material/geometry roles passed; 140 actual
isolated matched-camera comparisons across four angles matched
270,138 pixels exactly. All four full-vessel angles inspected:
the generated opaque rear walls and chimney close the reverse
view, and window/porthole art remains source-linked. Save/reopen,
integrated and independent undo/redo, and protected spawn/overlap
tests pass. Source, hull, winch, workbench and command-bar
regression checks passed. Native gameplay remains deferred.

Next source survey: AREA101/130/131/187 ship rails use procedural
opcode 64 with an original eight-unit vertical rail, both sides
at y=-3 and y=+2 relative to the bow. The 101/130 dock has a
two-cell-wide boarding opening at x=5–6, y=1–2 with open level
12-unit deck continuation along y=3–5, and an original wood wharf.
131/187 lack that dock. A future independent rail/gangway builder
can generate the same material roles with new dimensions and an
explicit open boarding gap, without importing retail exit scripts.

### Native deck railings, open boarding gangway and wooden wharf

Native deck railing material/geometry is qualified from repeated
procedural opcode 64 on AREA101, 130, 131 and 187; original height
is eight units. The shipyard generates both independent longitudinal
rails from the selected vessel length on the actual raised deck
lip. The boarding approach stays open. Dock material roles are
qualified from the real two-cell boarding threshold, alternating
wood floors and positive east/south dock support walls in AREA101
and AREA130. AREA131 and AREA187 are rail-only sources.

Select a completed vessel bow or build the vessel with the optional
rail and dock checkboxes. The gangway length is 2–8 cells; wharf
width 4–12 and depth 2–6. The original hull side lip opens across
two cells and the old south side walls are removed there. All new
dock tiles are genuine level open terrain, with source wood floor
and fascia references, generated reverse closure and a connected
native half-cell width route. The surrounding sea is preserved.
Existing scene collisions, protected navigation/spawn, duplicate
rails, obstructed boarding, insufficient widths and unprepared
foundations are rejected atomically. There is no copied retail
transition script or map rectangle.

Two new harbor examples with 44 rail sections, 64 deck-height
dock cells and four open boarding cells passed all 16 centerline
native width checks. Twelve ordered source material/geometry
roles and 64 matched-camera comparisons match 83,072 pixels
exactly. All four full harbor angles were inspected, with the
artist's original selected textured sea retained. Integrated
and standalone place, undo/redo, collision and reference-only
save/reopen passed; hull, cabin, workbench and command-bar
regressions passed. Native gameplay remains deferred.

Next source research: AREA101 has a distinct dock warehouse,
four axial bays across x5–8 relative bow and five full roof
courses y8–12 with ridge height +24 over its deck, plus a
partial two-bay lean-to at y13. Source roof profiles and native
positive façade/riser references are mapped in test-work;
retail transition cells must not be imported. A reusable
warehouse construction tool and cargo dressing are next.

### Native timber warehouse designer and larger wharf platforms

The searchable Construction Workbench and Tools menu now include
a timber dock warehouse designer (source AREA101). The original
five-course stepped roof is independently generated from measured
16–24-unit deck-relative corner heights, native floor swatches,
east gable and southern wall-link materials. Choose 3–8 axial
bays and a shorter optional lean-to (zero removes it).
The two-unit overlapping roof lip, reverse north/west timber
closure and lean-to end have real authored geometry using original
material references. Retail gate conditions are not copied; each
building has a solid native collision footprint, not a functional
retail interior entrance. Keep a clear level perimeter. Changes
to dimensions immediately preview the prospective footprint;
Preview and Build perform full geometry/material checks. The
wharf designer now supports up to ten rows of platform depth
to accommodate freestanding architecture and open paths.

Two new independent harbor warehouses (four-bay/two-bay lean-to
and five-bay/three-bay lean-to) use 50 genuine solid roof cells
and 30 newly authored reverse faces. Forty open perimeter cells
and two continuous native half-cell width paths from ship to
far wharf were checked. All 36 native ordered source roof and
wall roles match exactly; 144 actual matched-camera comparisons
matched 247,632 pixels. All four full harbor views were inspected.
Protected geometry, overlap, blocked sea, single undo/redo and
reference-only save/reopen pass. The workbench now has 34 tools,
28 direct commands and 32 source-qualified launches; workbench,
command bar and dock regressions passed. No runtime or server
changes; native gameplay remains deferred.

Next cargo source census: AREA101 opcode 39 barrel records
40568, 40784, 40832 and 40880 all use the actual native static
sprite word 931168554, offset box (-17,-31) size (32,40), exact
cell-centered ground anchor (x+0.5,y+0.5,z=20). Original barrel
anchors contain source collision context; new independently
arranged cargo can preserve the exact sprite geometry by
reference while assigning ordinary solid collision to target
cells, without importing source event state.

### Native cargo placement designer and anchored billboard depth

The Construction Workbench and Tools menu include a cargo layout
designer with source-verified barrel, sack, bale, basket, tub
and produce roles. Source AREA101, AREA024 and AREA038 provide
the tested harbor art; the catalog learns exact source sprite
digests, native frame boxes and ground anchors from the selected
owned disc AREA. No sprite pixels are written into a draft.
Rectangular, L-shaped and aisle arrangements offer spacing,
solid versus decorative placement, immediate footprint preview,
and atomic Build/undo. The default route-preservation check
compares actual native half-cell connectivity, rejecting a
group that disconnects an existing walking route. Wharf limits
are now 16 by 12 cells for larger yards.

An independently constructed ship, warehouse and wharf includes
17 original-reference cargo sprites (13 solid, 4 decorative,
8 distinct roles) with four reserved aisle cells. All 883
unchanged cells, native width connectivity, narrow-route veto,
save/reopen and undo passed. 32 isolated native matched-camera
comparisons matched 112,528 pixels. Full-scene rendering exposed
incorrect sprite-depth ordering when the source record was stored
one cell east of its physical sprite anchor. Actual sprite box
ground-contact depth now determines draw order; higher foreground
terrain still occludes the sprite. Four actual rendered views
passed all 15,364 coplanar sprite pixels and 7,136 elevated terrain
occlusion pixels. Workbench has 35 tools; 29 direct commands
and 33 verified-source launches. Native gameplay remains deferred.

Next benchmark: independently build raised native tables and
counters with tabletop props supported by real solid terrain
geometry (AREA037, AREA001 and AREA027); add original-reference
stools and preserve surrounding walk routes.
### Native raised tables, bars and stocked kitchen counters

Tools > Native tables / stocked counters (also in the searchable
Construction Workbench) authors real six-unit-high solid terrain
supports, complete tabletop and positive side/end material roles,
and new north/west closure faces. Choose AREA037 for the 2x2
cloth-covered square table, AREA001 for variable-length two-cell
wide timber bar/table, or AREA027 for a variable-length kitchen
counter. The long forms support 3-10 axial cells and use original
end pieces plus repeatable interior material roles. Optional
bottles, tableware, produce and cookware anchor directly to the
new tabletop; stools retain verified source-open floor collision.
A one-cell level margin, occupied-cell checks, reference-only
placement and native-width path preservation prevent inadvertent
obstruction. All placements are one undo transaction. Generated
back faces are newly authored using compatible source materials,
not claimed to be copied original geometry.

The independent 25x23 test interior contains five new structures,
44 genuine solid raised cells, 32 verified native wall panels,
32 authored reverse closure panels and 22 native-reference props.
All 439 unrelated open cells remained unchanged. Native walking
routes around furniture, exact anchor heights and frame boxes,
standalone save/reopen, actual GUI menu/preview/undo/redo and
protected overlap rejection passed. 38 original floor/wall roles
and 10 distinct prop roles were compared across four camera
angles: 192 rendered comparisons matched 203,440 pixels exactly.
All four full-room angles inspected with no visible sprite clipping.
Workbench now contains 36 tools, 30 direct menu commands and 34
verified-source launches. Command-bar and headless workbench
regressions passed. Native runtime/gameplay remains deferred.

Next: source-qualified solid drawers, cabinets and shelves with
real top, front, side and end geometry. Surveyed 1,208 distinct
native raised solid wall/top combinations across the owned disc;
candidate profiles include AREA011 and AREA012 eight-unit fixtures
and AREA005 twenty-four-unit timber fixtures. Verify full profiles
and material identity, then independently author their complete
geometry rather than stamping a flat drawer-face sheet.
### Native-style modular drawer, cupboard and crate designer

Tools > Native-style drawer / cabinet designer creates reusable
fully three-dimensional storage bodies from original material
references. AREA000 and AREA007 both contain the verified native
20-unit drawer and cupboard, 12-unit adjacent crate, eight-unit
exposed tall-to-low face and 28-unit end panel (extending eight
units below the source room floor). The designer learns eight
material roles and checks the repeated native witness. Its
1-10 bay forms include alternating drawers/cupboards, separate
drawer and cupboard banks, stepped drawer/crate storage and low
crate banks. It generates every top, front, back, outer end and
exposed internal step as new native integer FT4 geometry. The
visible upper 20/28 of the long side art is referenced via UV
crop; the original below-floor band is not stretched into the
new furniture. Source-measured top and front UVs remain intact.
These are one authored 3D composite per bank, not stamps of the
old seven-face source object. The solid footprint and all four
quarter-turn orientations are supported. Choose Save as reusable
3D composite to keep the authored bank in the normal library.

In a fresh independent interior five banks use 73 genuinely new
faces (22 UV-cropped sides) and 20 solid cells. Every compiled
vertex winding, original material identity and UV rectangle
was checked; 463 unrelated open floor cells retained their
actual corner heights and collision. Seven exact source
top/front/step unit roles passed 28 matched-camera comparisons,
78,240 exact pixels. All four full-room angles were inspected.
Native narrow-route barrier veto/explicit override, open routes,
actual Tools preview, rotation, reusable template save/reopen,
map save/reopen and single undo/redo passed. Workbench has 37
tools, 31 direct menu commands and 35 verified-source launches;
command-bar regression passed. Native game and server unchanged;
gameplay activation remains deferred.

Next high-value authoring gap: place native rotating parts in
custom drafts as original-disc references, with valid source
identity, independent position/height, genuine source phase
rendering and explicit editor-only activation boundary. Use the
already verified opcode 34 native rotation decoder; do not
substitute scripted static images or claim runtime support.
### Native moving fixtures (standalone authoring only)

Tools > Native moving fixtures / rotating models provides native
windmill blades (AREA037, 038, 069) and small rotating mechanisms
(AREA045). All 14 original moving opcode-34 records are supported,
including their real 64- and 512-tick phases; the 52 nonmoving
opcode-34 original records remain reference-preview-only. Choose
the source record, scrub or play its isolated native preview,
select a painted level target anchor, and optionally adjust
height within -64..64 original height units. The complete
phase-swept native bounding volume is checked against the map
and signed authoring heights. Placement, single-reference move,
height adjustment, removal and undo/redo use original AREA SHA,
record offset and position only; no source geometry/art bytes
are saved. The editor resolves packed model vertices, phase
rates and per-face original texture references on materialization.

The original renderer had two visible issues: adding local
fixed-point vertices to large world coordinates before projecting
could introduce single-pixel translation differences; and drawing
an independently attached rotor in its storage-cell row hid
front-facing blades behind the housing. The editor now projects
true fixed-point model offsets at the pivot and uses separated
adjacent housing bounds to preserve front/rear depth. Original
source records retain their field-order behavior. Attached
housing and rotating fixtures are independent objects, not
copied map layouts or static approximations. No collision is
invented for the moving parts; existing authored support
collision remains unchanged.

The new independent benchmark has two layered timber/masonry
windmill houses and one machinery stand with three exact moving
records (19 individual native moving faces). All 14 original
records were verified at every phase: 43,264 translated vertex
checks. Sixty phase/camera comparisons matched all 601,690 pixels
exactly with identical silhouettes and exact cycle closure.
The actual full scene preserved all 60,119 front-facing opaque
rotor pixels and correctly hid 36,566 behind the housings.
Four fresh scene views, native source rotation, workbench (38
tools / 32 direct commands / 36 verified launches), command bar,
29 existing flat overlays and two Gouraud quads passed.
Reference-only map save/reopen, lift/move/removal, duplicate and
forged identities, sweep bounds, undo/redo and runtime admission
refusal are independently tested. Runtime Area_DrawParts and
the wire validator remain unmodified; the installed native
game and port 7000 server remain Protocol91.

Future authoring work: independently place the currently
preview-only static angled opcode-34 fixtures as complete,
source-qualified geometry with explicit collision as appropriate,
rather than treating nonmoving packets as animated effects.
## Complete static angled native models

Tools > Native 3D fixtures / static and moving models now also
places the 52 original period-one opcode-34 records across
AREA001, 066, 124, 127, 143, 145, 148, 198 and 199. The model
catalog preserves 188 native faces in 48 fixtures: same-pivot
pairs in AREA001 and a three-record stacked model in AREA198
are indivisible groups. Static models use their real fixed-point
angles; phase playback is disabled. Each face references its
original local source texture. No model, texture, or native map
layout is copied into the saved draft.

Place at a painted anchor with the source corner-relief profile
and relative heights for all members; optional signed lift is
available. The preview displays the complete assembled geometry.
Placement, movement, removal (including generic effect removal)
and save/reopen preserve the group. The compiler independently
rejects missing members and inconsistent relative support.
Collision remains deliberately unchanged and editable separately.

The new blank AREA200 sample places eight independent fixtures
from seven source AREAs, including both two-record AREA001 door
models and the complete three-record AREA198 fixture (raised
40 units to show its otherwise buried geometry). Across four
camera angles, all 306,649 isolated comparison pixels matched
exactly in 32 comparisons; all 160 checked native vertices
translated exactly. Matching nonlevel support succeeds, incorrect
relief and fragmented source references fail. Undo/redo, group
move/remove, save/reopen, reference-only activation refusal, and
moving fixture, native rotation, workbench and command-bar
regressions passed. This is standalone authoring only; native
gameplay validation remains deferred and Protocol91 game/server
are unchanged.

## Native fixture construction prefabs

The persistent construction library now captures the actual complete
native model footprint, including all storage anchors, every member of
a same-pivot static model, and the conservative bounding rectangle for
the full native animation cycle. Previously the generic source-effect
footprint incorrectly attempted to decode opcode 34 as Gouraud polygons.
Selection and placement now refuse clipped fixtures and overlapping
existing sweeps. The compiler continues to validate original media
identity, complete groups, signed heights and source support profiles.

The reference-only benchmark Windmill with angled entry is an independently
authored layered housing, source AREA037 rotating rotor and complete
two-record angled AREA001 door. Capture it using Edit > Construction
prefabs or load the saved reference-only example in
godot/examples/fixture-prefab-benchmark. The preview plays actual native
model animation. Stamp into matching terrain at the original orientation
and desired elevation; the reference model is not flattened or converted
to approximate billboards. Quarter-turn orientation remains explicitly
unavailable for prefabs containing direction-bound model effects:
native fixed-point Rx*Ry*Rz rates cannot generally be rotated simply by
adding a vertical Euler angle. The existing ordinary construction
rotation remains qualified separately.

All 66 native model records and 44,016 original phase vertices fit their
verified footprint. Four fresh placements at -8 and +12 preserved
9,328 relocated phase vertices and all 976,792 isolated source
comparison pixels over 80 views; 117,504 front rotor pixels remained
visible and 70,568 rear pixels were correctly occluded by the housing.
Partial group, sweep overlap, source fingerprint, boundary, and unsupported
orientation rejection, atomic undo/redo, and exact saved-map and prefab
reopen passed. Prior construction prefab, interactive stamp, ordinary
quarter-turn rotation and command bar tests passed headlessly.
Standalone editor only; original disc assets and regular Protocol91
Godot game/server remain unchanged.

## Searchable whole native fixture palette

The asset palette now has Native 3D fixtures (all areas). It indexes the
62 actual grouped fixtures (48 static and 14 moving) across the 13 verified
source AREAs, lazily on first use rather than scanning all 200 raw texture
inventories during startup. Search by AREA number, static, moving, rotating,
door, rotor, machinery or source record. The normal All assets category
also includes fixtures belonging to the currently selected source AREA.
Terrain autotiles remains exclusively terrain. Short labels and source
fingerprints identify each item.

Every thumbnail is rendered on demand from the actual native grouped 3D
model using a small isolated viewport and original source materials, with
a visible native camera angle; no texture or model payload is stored in
the catalog. Icons are cached in memory by verified source hash and offset,
and obsolete thumbnail requests are cancelled when filtering or changing
media. The actual model can be opened by double-clicking or Configure
fixture, without placing at a stale map cursor; the phase/lift controls
and original full model/partial-anchor checks remain available. An invalid
source fingerprint or missing record cannot replace an active fixture.

The independent palette qualification verified all 62 source group
identities and real nonempty rendered thumbnails, multiword cross-area
filters, the actual mouse double-click path, grouped door and machinery
placement in a fresh custom draft, collision preservation, undo/redo,
save/reopen, and forged-source rejection. Five existing command-bar,
workbench, static/moving model, and prefab regression tests passed
headlessly. This remains standalone editor authoring; original media,
offline play and the normal Protocol91 game/server are unchanged.

## Exact native model and fixture-prefab orientation

The Native 3D fixture tool now has 0, 90, 180 and 270 degree placement
orientation (including reorientation of a placed whole fixture). The
source-only draft stores an optional normalized turn, not new geometry.
A genuine native model still evaluates its original fixed-point
Rx*Ry*Rz matrix at each original phase; the editor then applies the
exact world XY quarter-turn permutation to the decoded pivot offset
and each local vertex. Original signed pivot bytes are retained,
including six cases in which a turned -128 offset becomes +128:
the editor derives the actual position rather than truncating the
value to fit a signed packet byte. The authored turn travels only
through verified category-12 model-material metadata, so no native
runtime compatibility is implied.

The source corner profile is rotated and rebased to the new first
corner, and the actual full-cycle sweep and relative static group
anchors are turned together. Complete source groups, transformed
support relief, signed world height and bounds, source identity,
collision and material budgets remain enforced. A lone fixture
can be moved or rotated without leaving an invalid empty effect list.
Reference-only construction prefabs containing models now rotate
as a complete assembly, preserving genuine original animation.
Direction-bound traversal, width, flat/Gouraud shading and plume
records still refuse unsupported turning. Ordinary ground UV and
retaining-face qualification rules remain unchanged.

All 66 original opcode-34 records at four orientations (264 record
orientations) passed 176,064 exact fixed-point phase vertex checks,
including all six signed-byte edge cases. Independently authored
windmill/door assemblies were placed at four orientations, preserving
9,328 phase vertices. Eighty matched-camera comparisons matched all
976,792 pixels exactly; 117,504 front rotor pixels remained visible
and 70,568 rear pixels correctly occluded. Real UI turn, grouped
move/undo/redo, nonflat source support, forged and mismatched turns,
reference-only save/reopen, explicit runtime admission refusal,
and seven previous headless regression checks passed.
New Blank also resets the actual palette contents/source and search
when restoring the Terrain autotiles category, avoiding stale model
items under a terrain label. Standalone editor only; game/server
Protocol91, originals and saves are unchanged.

### Complete construction clipboard

Edit > Copy region / Paste region now preserves authored custom AREA200
floor references, all four signed corner heights, retaining-edge artwork,
whole composite footprints, original source-effect groups (including turned
native models and their complete swept footprint), source traversal and
collision-width references. Sparse selections preserve unselected holes.
The destination is resolved against the original source media again; no
disc assets, original scene scripts, account state, actors or exits are
copied. Select both sides of a retaining wall and all of a model or
traversal group. Complex construction refuses clipped, conflicting or
unsupported destination placement atomically, with one undo/redo step.
Ordinary terrain-only copy still permits draft sculpting without requiring
finished seams; newly introduced unpainted walls/unsafe relief are reported
in the status line. Legacy retail copy remains available.

An independently authored ladder terrace, rotated two-record door, rotating
machine and source-width witness were copied through the actual Edit menu.
All 224 terrain corners, collision codes and width classes, eight retaining
faces, three traversal references, one source-width region, four native
effect records and 2,076 animated model phase vertices were preserved.
Four matched-camera views matched all 255,700 pixels exactly. Sparse
nine-cell capture, forged source and clipped selection rejection, bounds,
overlap, one-step undo/redo and exact save/reopen passed. Seven focused
headless checks (mixed relief, legacy clipboard, resize, command bar,
fixture prefab, model rotation and complete clipboard) passed. Standalone
editor only; game/server Protocol91 and original files remain unchanged.

### Atomic region move, cut and deletion

On a custom AREA200 draft, select a region, then use Edit > Move region.
Select its new upper-left anchor (the destination mask is highlighted),
then Edit > Paste region or Ctrl+V. The original stays untouched until the
whole move succeeds; Escape or Cancel move discards the pending operation.
A failed or overlapping placement never partially changes either region.
Changes to the underlying draft invalidate the pending move. Cut region
(Ctrl+X) clears the complete selection into the clipboard; Delete region
clears it without replacing the clipboard. Removed terrain becomes empty
nonwalkable space, rather than synthesizing replacement art. All support
geometry, references and signed relief remain exact in the moved selection;
partial structures, native traversal groups, protected spawn, actors and
navigation are refused. A successful move or delete uses one undo/redo
step. Cut and subsequent paste are individually undoable.

The new independent mixed-construction benchmark used the actual Edit menu
to move 224 floors, eight retaining faces, four source effects, three
ladder traversal records, one source-width region and one independently
built machinery stand, including its rotated native machinery. The
source selection became empty and nonwalkable; four matched-camera
comparisons of the moved construction matched all 255,700 pixels.
Overlapping moves, invalid destination, cancellation, single-step
undo/redo, cut/paste back, delete preserving clipboard, protected spawn,
nine-cell sparse cut, partial model rejection and moved save/reopen all
passed. Four prior headless regression suites also passed. No existing
map, original disc, game/server or account save was changed.

### Original village workflow and auto-level foundation

The fresh Hillside Market benchmark (see `godot/examples/original-hillside-market`) was authored entirely from a blank AREA200 using editor brush and designer controls. It contains 1,068 painted cells (1,003 connected open cells), 7 authored structures and 15 vegetation placements. Four isometric views, exact reference-only save/reopen, safe spawn and undo/redo were verified. The exercise revealed that even a modest adjacent hill could block placing a pavilion, requiring separate manual leveling.

The Construction Designer now exposes **Preview leveled foundation** and **Level ground & place**. Nearest level uses the median of the actual signed support corner heights; uncheck it to select an explicit signed height. Green highlights support; amber highlights graded surroundings. The existing sculptor and composite compiler enforce exact flat support, native rise limits and verified references. Existing structures, native model sweeps, source traversal/width references, retaining edges, spawn, actors and navigation are protected; impossible sites reject without modifying terrain. Both grading and placement are one undoable edit. The pavilion's 12-cell foundation graded 16 cells (13 surrounding), and a separate herb bed leveled at +2; an explicit −1 foundation passed exact corner checks. Four previous headless regression suites passed. The installed regular game/server Protocol91 and native gameplay qualification remain unchanged. The next practical improvement is the 19 unavailable road transition variants observed in the village.

### Source companion path transitions

The original Hillside Market road brush identified five unavailable corner
signatures occurring in 19 cells. A full 200-AREA decoded texture census
found seven areas (000, 003, 005, 006, 012, 061, 095) using byte-identical
grass and dirt interior swatches. Native 2×2 corner samples recover small
concave and convex motifs obscured by the prior 5×5 samples. The companion
atlas verifies exact interior pixel equality against the owner's current
local media, requires a genuine oriented floor descriptor and same-height
native edge evidence for all four corners, and rejects ambiguous material
families in either painting direction. Its deterministic edge-strip score
selects only real static source textures. No art, pixels or native map
layout enter the saved document; existing AREA/descriptor/SHA references
retain their normal provenance validation.

Ordinary local terrain choices remain preferred. On authored custom
AREA200 drafts, previously unavailable native corner patterns may borrow
a compatible counterpart from the verified source group. Reopened
references are recognized without relying on a prior session's cache.
Unrelated materials remain untouched and unsupported patterns still
report as missing. Retail authoring behavior is unchanged.

The village headless rerun resolved all 19 previous misses (354 vs 335
painted cells); 1,003 connected open cells, existing structures and
reference-only save/reopen still passed. A new independent S-curve,
crossroads and branching path restored all 38 previously missing cells
across five corner patterns from AREA061, 095, 005 and 003. All 9,728
source preview sample pixels matched their selected donor; native relief,
collision and width bytes were unchanged. Repeated stroke, fresh palette
after reopen, grass repaint, one-step undo/redo and four regression suites
passed. Game/server Protocol91 unchanged, gameplay deferred.

### Native paired doorway correction

The Hillside Market comparison exposed a specific authoring error: the
original default cottage used AREA000 descriptor DB20, which is only one
half of a full-height south-facing gable entrance, as a small wall decal.
The actual native east-facing doorway at source cells (31,30) and (31,31)
consists of DB40 and DB48. These two 1-cell panels meet at the ridge and
share their ground-level sill. The source upper corners are 32/40 and
40/32, with adjacent ground height 8, i.e. relative 24/32 and 32/24.

The default McNeil cottage style now uses both genuine entrance bay
material references and enables **Native paired gable entrance**. The
designer builds two independently authored full-height adjoining panels,
centering the span along the gable's ridge and ground. The neighboring
wall and gable pieces stop at their actual boundaries, avoiding an
overlapping back wall or a window over the entrance. This works with
odd and even depths and all four building rotations. Legacy single-panel
decals remain available for genuinely independent materials; explicit
custom full-gable designs are unchanged. Missing complementary panels
are rejected instead of rendering a half door.

At the matched 4×4, 16-unit eave / 16-unit pitch geometry, all eight native
door panel vertices match exactly after translation. On the rendered
doorway plane, 14,675 of 14,904 pixels matched exactly; mean RGB deviation
fell from 17.6986% to 0.4291%. This comparison is restricted to the
entrance, not a claim of whole-house parity. Twenty-eight independent
even/odd-depth/rotation geometry cases, no duplicate backing wall, exact
save/reopen and undo/redo passed. Four prior headless regression suites
passed, and Hillside Market was independently rebuilt with the corrected
door pair and roads leading to the actual gables of all three cottages.
The installed standalone editor was updated; regular game/server
Protocol91, original media and saves are unchanged. Native gameplay
qualification remains deferred.

### Source-aware paired entrance learner

In the cottage Construction Designer, choose a native doorway half in
the **Wall links** palette, then use **Materials > Learn paired gable
entrance + proportions**. The tool finds actual adjacent source wall
links on a shared mirrored gable ridge with level ground, verifies
resident static material descriptors, and uses orientation-correct
material order. It sets both full-height bays, depth/eave/pitch as
needed to match the measured profile, and disables the legacy decal.
The user identifies the doorway visually; geometry alone does not claim
semantic door detection. Ambiguous or unsupported pairs fail without
altering the building settings. Materials remain reference-only.

Source AREA000 checks: DB00/DB08 (east, 24/32 relative heights),
DB20/DB28 (south, 26/34, reversed into canonical east-facing order),
and DB40/DB48 (east, 24/32). Both halves of all three styles selected
through the actual palette/Designer, 144 odd/even depth and rotation
cases, exact eight measured vertices per selection, and reference-only
object save/reopen passed. Matched-camera doorway region: DB00
14,904/14,904 exact pixels, DB20 14,698/14,904, DB40 14,675/14,904.
Total 44,277/44,712 (99.03%) exact, not whole-building parity.
Unrelated flat wall rejection and prior construction and style
regressions passed. Native gameplay qualification remains deferred.

### Coherent four-bay native gable facade

Select a verified native entrance half under **Wall links** and use
**Construction Designer > Materials > Learn complete four-bay gable
facade**. The outer two adjacent wall links must continue the same
mirrored source slope with a shared level ground line. The tool uses
four independently authored wall planes and verified reference-only
materials in orientation-correct order; width, roof material, and
other construction features remain independently adjustable. It
sets the four-cell depth and measured pitch/eave, with existing
profile-gable geometry, so no separate wall, corner beam or decal
covers the full gable. The two-bay option remains available, clearing
old outer bay materials when switching modes. A saved four-role style
reopens in full-profile mode; style files still contain material
references, not geometry or dimensions.

Three contrasting AREA000 profiles were checked from either entrance
half: canonical offsets DF88/DB00/DB08/DBDC,
DC80/DB28/DB20/DE08, and E080/DB40/DB48/DCCC. The measured relative
height profiles are 16/24/32/24/16 (east) and 18/26/34/26/18 (south).
All 24 rotation/source cases, generated exact wall vertices, style and
object save/reopen, unsupported selection non-mutation, atomic undo,
and paired-mode transition passed. Across the three matched-camera
full facade regions, 109,462/110,772 pixels (98.82%) matched exactly;
mean RGB deviation fell from 5.976% to 0.314%. Previously aligned
doorway pixels remain unchanged. This is a facade-region comparison,
not a whole-house parity claim. Legacy source entrance and
construction checks passed, including headless original McNeil
geometry regressions (historical visual capture intentionally skipped).
Game/server Protocol91 and original media unchanged; native gameplay
qualification deferred.

### Coherent source house material learner

Choose a native gable door half in **Wall links**, then **Construction
Designer > Materials > Learn coherent native house materials**. The
learner verifies the four-bay facade, each contiguous roof floor's
corner heights, and at least two repeated inner roof rows along the
ridge. It assigns distinct eave/ridge materials to both slopes, with
source-orientation-correct vertex/UV ordering for south-facing source
houses. The source floor flag is ignored only for identifying repeated
roof artwork; exact material offsets are retained. It selects observed
plain eave-height side-wall panels (including integrated window art)
and uses two alternating side variants only when four contiguous
matching observations prove the sequence. Taller dormer panels are
excluded. Ambiguous/unverified source styles are rejected. The source
house footprint, chimney/dormer placement and scene meshes are not
copied; width, roof and foundation geometry remain independently
authored. Native side panels suppress duplicate decals and beams on
the long wall; the earlier facade-only and legacy workflows remain.

AREA000 DB00/DB20/DB40 verified four roof course descriptors each,
5/4/5 repeated inner rows, and 2/4/2 verified eave-height side bays.
The south-facing style explicitly reorders roof and wall vertices
and repeats alternating original side art. Across the three isolated
matched-camera roof regions (20,103 samples), mean RGB deviation
decreased from 15.292% to 1.704% (18,771 exact pixels). Across the
three tested side regions (8,640 samples), RGB deviation decreased
from 24.918% to 1.435% (5,978 exact pixels). The south-facing house's
side foundation has a different native ground elevation; an
independently level foundation still stretches its native side
art slightly. These are region metrics, not whole-house parity.
24 independent width/rotation variants, style and object save/reopen,
source reference validation and atomic undo passed. Native runtime
and multiplayer qualification remain deferred.

### Fresh Workbench holdout and optional level entrance landing

A previously untuned compatible source house in AREA036, wall 6080 at
(18,21), was chosen after a 199-area structural survey; the new draft was
built from blank AREA200 using the actual Construction Workbench and
Designer. The coherent house material learner now supplies the required
basic wall, side and gable references even with no prior material style
applied. The plain side art is a coherent default on independently
authored faces, not a claim to reconstruct an unobserved back wall.
Workbench help identifies the one-action native material workflow.

Pinned matched-camera regions on the fresh shape: 10,530/10,530 door
pixels exact; 6,696/6,701 roof pixels exact; 2,643/2,700 side pixels exact;
878/878 sill pixels exact. The previous default style had door MAE
7.91%, roof 2.00%, side 25.28%, and sill 3.32%. The deliberate legacy
half-door diagnostic scored 19.14% door deviation and failed the new
door criterion. Native dormers/chimney and layout were not copied.
These are isolated regional comparisons, not whole-building parity.

The fresh rotated second cottage exposed a doorstep grade: ordinary
foundation leveling yielded open threshold corners [3,3,1,1]. Enable
**Level gable entrance landing (optional)** before **Preview leveled
foundation** or **Level ground & place** to include the actual exterior
two/three doorway cells in the same level operation. Green highlights
the original foundation, blue the landing, amber the welded feathered
ground. The median foundation height is computed from support cells
only; landing cells remain walkable and cannot cover protected or
nonadjacent terrain. The rotated cottage's two threshold cells became
[3,3,3,3]; the road stayed open with continuous welded edges and
native walkable grades. This example graded 59 cells, including 41
feathered and 16 support + two landing cells, in one undoable operation.
Sixteen signed odd/even-depth / quarter-turn landing cases and
nonadjacent rejection passed; reference-only save/reopen exact. Game
and server Protocol91 unchanged, native gameplay deferred.

### Source-evidenced baked contact terrain shade

Choose **Terrain autotiles** lawn and a solid authored structure in the
placement dropdown, then **Construction Workbench > Native contact
ground shade**. Preview the actual original terrain swatches; apply
to the selected or all qualifying buildings as one undoable terrain
material change. The tool derives complete, ground-reaching wall
edges from authored vertical face coverage and rotates those edges
with the placement; it does not infer shadows from a rectangular
collision footprint or generate overlays. Baked shade remains terrain
art (not a dynamic shadow simulation).

The original AREA000 lawn census identified 44 repeated witnesses
beside tall native solid terrain for four directional edge masks and
one diagonal corner mask: north 3, east 19, south 10, west 9, and
southwest vertex 3. The source pattern records retain exact floor
descriptor offsets. Only observed material families with measured
light/dark corner contrast are admitted; black/void masks and unrelated
road material are excluded. A corner is added only if two actual
qualified edge swatches share that vertex. Unsupported corners,
pre-existing painted transitions, scenery/vegetation, navigation
and paths are preserved. Moving a building does not move baked
terrain art; ordinary terrain authoring remains available.

A completely new landscaped 40x30 plot with roads, raised relief and
two independently constructed rotated houses verified 32 full
ground-reaching edges; 20 original source shade cells applied,
13 protected/unmatched candidates left alone. All 5,120 actual
ground material pixels matched their original source swatches.
Average normalized luma decreased by 0.05822 in modified cells;
height/collision bytes, scenery, other material references, wall
and relief geometry remained unchanged. Preview, repeat-idempotency,
unrelated material rejection, undo/redo and save/reopen passed.
Workbench includes 39 actual tool launches. Native gameplay deferred
and game/server Protocol91 unchanged.

### Source-evidenced shade beneath existing trees

Select the matching lawn in **Terrain autotiles**, then open
**Construction Workbench > Native shade beneath existing trees**.
Preview and apply to selected or all qualifying vegetation. Unlike
dynamic lighting this changes only referenced ground swatches.
It learns a repeated, exact 3x3 native shade motif from distinct
source tree anchors, grouped by vegetation opcode and image fingerprint.
The chosen motif must have substantial matching lawn on the border
and measurable center darkening; ambiguous, unobserved and incompatible
styles are not inferred. Existing paths, slopes, other structures,
navigation, overlapping vegetation and unrelated material remain intact.
For manually placed trees from another original AREA, choose the exact
native vegetation palette item; the placement retains the source record
reference. Solid plant is optional and now uses the verified source
root/storage footprint described below. Dedicated grove tools remain available.

Fresh AREA200 trial from AREA035 found 37 repeated source witnesses
across three verified vegetation variants. Six manually painted trees:
three matching trees received 27 shade cells (6,912 exact source
swatch pixels); the protected path, sloped site and incompatible AREA009
tree remained unchanged. Preview was nonmutating, repeated application
was idempotent, and undo/redo, unchanged collision/elevation/placements,
unmodified other swatches and reference-only save/reopen passed.
Workbench includes 40 tools; native gameplay remains deferred.

### Repainting shade left by moved or removed trees

Baked terrain shading deliberately is not a dynamic shadow. After
**Move here** or **Remove** on an individual tree, choose its matching
lawn in Terrain autotiles, select the former tree's anchor cell, then
open **Native shade beneath existing trees** in the Workbench.
**Preview repaint at selected former tree cell** and **Repaint orphan
shade** require all nine cells of the known native shade motif and
sixteen surrounding cells of clean, level, open lawn, all verified
from the selected original material family. A tree, another object,
a changed shade cell, unrelated source art, mixed terrain, slope,
navigation, or boundary prevents the repaint. The editor chooses
only clean native variants already present on that surrounding ring
using oriented edge matching, with no changes outside the nine cells.
This is an explicit fresh lawn repaint, not reconstruction of unknown
previous per-cell art. No format migration or hidden metadata required.
Then select the relocated tree and preview/apply shade normally.

Fresh AREA200: four individual trees were shaded from AREA035, one
moved and two deleted with ordinary placement controls. Repainted
two exact orphan motifs (18 cells / 4,608 exact native swatch pixels),
re-shaded the relocated tree at its new nine-cell footprint, and
preserved a fourth existing tree and one intentionally edited orphan
motif. Unrelated art, collision, elevations and scene records remained
unchanged during cleanup. Preview, one-step undo/redo, repeat refusal,
and reference-only save/reopen passed.

### Individually placed native vegetation with source-proven collision

In a custom AREA200, the Native vegetation palette now labels actual
original records with one- or two-cell solid footprints, including
separate witnessed variants when the same native plant artwork has
different collision. A visual-only entry has no qualified ordinary
solid footprint. Double-click the desired swatch, enable **Solid plant**
and paint on a level pair of open rendered interior cells. Unchecking
Solid plant keeps both cells open as before.

Original collision census: a crossed vegetation pair is stored one
cell east of the rendered root (Area_DrawCellSpritePairs). The native
root code F0..F8 identifies its vegetation type and has native reach
class zero. The east cell can be ordinary open ground with positive
reach or ordinary code 0x10 with reach zero. The editor verifies the
specific original record and its archive's native width nibbles at
both cells. It emits ordinary code 0x10 only at the exact blocked
one- or two-cell footprint, not retail F0..F8 interaction behavior.
Unresolved special storage codes, missing source width, outer rings,
void, sloped/blocked destinations, protected routes/objects and
overlapping storage are rejected. Runtime format is unchanged;
retail tree-cutting behavior and native gameplay remain deferred.

Fresh editor trial: AREA035 witnessed root (18,25), F6/width0, east
storage 0/width11; another root (9,3), F1/width0, east 0x10/width0.
Placed both through the normal palette along with one visual-only
tree: exactly three ordinary blocked cells, no terrain art or height
change. Move/remove releases the old footprint without changing ground
data, protects spawn and neighboring objects, and preserves independent
solid/visual mode through undo/redo and reference-only save/reopen.
Existing native shade now recognizes both cells of the tree's own
verified solid footprint and keeps reach classes unchanged.

### Automatic object-contact terrain autotiles

**Object shade** is enabled by default on new custom drafts. Ordinary
tree placement, move/removal, and ground-reaching building wall changes
automatically derive actual original shade variants for the underlying
material. Native tall solid terrain contact is also recognized. Shade
is regenerated on every accepted authoring change and never overwrites
the base material. The preview toggle shows the exact unshaded base;
removing an object or changing the underlying ground automatically
restores its authored references. Doors/open gaps only receive contact
shade where an actual qualifying ground-reaching wall edge warrants it;
unsupported scenery and materials are left alone, not simulated.

The game-compatible AREA file saves the verified shaded references
and a tiny adjacent editor shade sidecar retains exact original
per-cell references so reopened drafts can also revert naturally.
No native graphics or script bytes are embedded. Keep the sidecar
with the AREA when moving an editable project. Prior manually baked
shade continues to be ordinary authored art; the prior explicit
orphan-motif cleanup remains useful for legacy maps.

See AREA-GROUND-LOGIC.md and AREA-GROUND-LOGIC.json for the complete
200-area reference-only terrain logic census and limitations.

**Missing terrain pieces:** In Raw terrain (advanced), choose a verified source swatch and an orientation from the dropdown to rotate or mirror the native texture. Custom AREA200 saves only the source reference and orientation, not art. Protocol 92 supports transformed custom AREA200 floor references. Original native areas use unchanged rendering.
**Automatic missing corners:** The smart terrain brush can also derive qualified missing orientations from same-AREA and verified shared-material donor AREA swatches. It uses native source topology and actual neighboring edges, keeping valid original tile choices intact. Source references and rotations are retained through save/reopen. The normal game/server launch remains unchanged; native multiplayer gameplay qualification is deferred.

**Stable terrain painting:** The brush remembers sparse material-corner intent when a legacy native reference cannot represent the requested mask exactly. This prevents identical brush strokes from cycling through unrelated native pieces. The sidecar preserves those editor-only masks across palette switches, undo, saving and recovery. Actual artwork references stay unchanged and unavailable transitions are still reported; retain the adjacent editor sidecar with an editable map.

**Structural terrain materials:** A **(contact)** label marks source-verified strips meant for native wall/relief contact or special terrain. On flat ground, the smart brush selects only the original directional pieces verified for that contact; unsupported ordinary field placements are left unchanged. Existing valid terrain blends and deliberate advanced raw placement are unaffected.

**New native-style inward corners:** The smart terrain brush can now recover genuinely absent concave tiles from two compatible original source edge swatches, qualified for 37 material pairs across 27 donor AREAs. The editor stores only verified disc descriptor references, and the matching custom-only game renderer constructs the texture locally. The normal native AREA000–199 rendering path is explicitly unchanged. Cell Properties identifies joined tiles. Existing UV rotations, terrain geometry, copy/paste, prefab rotation and undo/reopen remain supported. Earlier game builds reject these new references; use the matching updated runtime. Multiplayer gameplay is deferred.

**Native ground details and woven floors:** Native details now preserves whole source-observed paired accents in AREA040 and AREA056 as well as standalone details. A material change or sculpt that invalidates the ring removes the complete pair, not just one piece; Level restores exact authored floor references. Copy/paste retains whole motifs at shifted locations. Six source-proven basketweave floors (AREA180–185) have a Weave swatch: it paints the genuine two-by-two pattern, extends an existing copied phase, and preserves separate room phases. Twelve additional four-piece floors from AREA135, 143, 151 and 157-165 are offered as Pattern swatches. They retain horizontal and vertical phase when copied or extended, leave explicit border/inset tiles alone, and preserve geometry and collision. No image pixels are persisted. Unqualified families remain unchanged.

**Native patterned floor and border:** Tools / Construction Workbench offers a source-learned patterned floor with an alternating one-cell rim and four matching corners (AREA158–165, Pattern 001). Select the first interior cell; choose even interior width and height (4–48 cells). A flat, open surface or empty canvas is required. Existing terrain is protected by default; the explicit replacement checkbox permits ordinary level ground only, not objects, authored walls, spawns, links, or navigation. Preview does not edit the draft. The optional native east/south threshold imports its proven two floor caps, never native action codes, exits or wall geometry. For actual raised room walls and corridors use the separate Cutaway room tool. One undo reverses the whole floor, and region copy/paste preserves the exact pattern and perimeter.

**Native patterned floor inset:** AREA157 Pattern 001 has a complete source-verified four-tile stair-symbol inset. In Construction Workbench choose Native patterned floor inset, paint the matching pattern, and choose any cell in the intended 2×2 square. The inset snaps to that floor's local phase, with a matching flat one-cell ring; no source action or collision is imported. Preview is nonmutating, Stamp and Remove are atomic, and copied panels keep their exact phase and art. A conflicting terrain/material brush (including another donor) retires leftover inset fragments to their proper original phase as part of the same undo; sculpt/Level uses the existing reversible texture ownership. The stair-symbol artwork is decorative, not a travel link or staircase geometry.

**Native patterned machinery block:** Select AREA157 Pattern 001 in Construction Workbench, choose native patterned machinery block, and set independently sized even core width/depth (4–24 cells). A one-cell border surrounds the core; the measured 24-unit rise uses real solid collision and source-linked south/east retaining fascia. Preview covers the whole block; building on painted level ground requires explicit replacement. Stack mode snaps the new block to complete 2×2 squares of a matching solid lower tier, preserving its rim and surrounding one-cell margin. Actual source gate/scenario behavior is not imported. The tool supports one undo per block, and region copy/paste includes the surrounding lower cells on both sides of each retaining edge.

**Focused qualification:** For each change, rerun the known impacted native source, canvas, persistence, and runtime candidates as appropriate. The exhaustive media corpus is optional, not a default editor regression. Protocol 92 was promoted after clean staged focused canvas, persistence, fourteen corner masks, native wire/hash and native-area rejection tests. The unrelated full suite was stopped after 49 source reconstructions and additional gate/collision checks; it is not claimed as a complete pass.

**Native industrial floor guide:** In Tools / Construction Workbench, select Native industrial floor guide (AREA157 Ground 002). Paint the matching dark floor and select the leftmost guide cell. Choose a downward arrow with closed ends (one to four dashes) or a repeated upward arrow (one or two arrows). Align existing floor explicitly if needed; the tool only aligns matching ordinary floor in the guide footprint and its one-cell ring. Preview and Stamp do not change collision or elevation; Remove restores the aligned base phase, and the same guide can be copied with its ring. Ordinary paint across a complete guide retires the remaining fragments and Raise/Level removes/restores the complete motif. Markings are decorative, not original actions or travel links. All art remains references to the player's own media.

**Native industrial floor lines:** In Tools / Construction Workbench, select Native industrial floor lines (AREA157 Ground 002). Start at the upper-left route cell. Straight east/south runs accept even lengths 2–16; the east-to-southeast bend accepts odd diagonal lengths 3–9. Use Preview route / terminal placement to see green line cells and orange terminal coordinates before building. Both ends must meet actual 24-unit raised terminal faces; the route and adjacent dark floor must be clear and level. Align existing floor explicitly, then preview or stamp the complete line. No wall geometry, collision or original gameplay actions are imported. Remove the full route using its original anchor and dimensions; region clipboard retains complete line and terminal structures. Painting over a line clears the remaining fragments, and reversible sculpting restores the native markings when their original level and terminal profile return.

**Complete machinery fascia:** New native patterned machine blocks and stacked tiers now create the complete four-sided wall perimeter. Reverse north/west faces reuse the exact opposite source fascia segments in reversed sequence with their FT4 order rotated 180 degrees; the source's fixed-camera scene has no complete reusable back-wall quads. The additional custom-only reference faces are anchored on the high side, preserve the original solid terrain and do not occupy neighboring floor. They follow every camera angle, including the reverse views, and copy with the full block and its existing margin. To repair a previously authored block, select its first interior cell and exact core dimensions in the existing Native machinery block dialog, then choose **Complete reverse sides of existing block**. Matching existing faces are skipped; stacked tiers can each be repaired independently. No original AREA, regular game or server files are changed.

## Artistic construction advisories and placement preview

- Selecting placeable billboard, vegetation, scene quad, animated quad or saved composite palette entries activates their placement tool. Hovering over the custom map previews the actual textured object at 80% opacity, before clicking; wall-link brushes preview after choosing their wall tool. The preview never changes the draft or undo history.
- Construction warnings are decisions, not artistic restrictions. Keep the requested representable design, use the recommended feathered terrain when offered, or cancel. The per-warning **Don't show this warning again** checkbox remembers acceptance locally. **View > Reset construction warnings** restores the prompts. **View > Highlight construction issues** shows orange cells for possible steep open terrain, large walkable terrain seams, overlapping objects, uneven construction foundations and blocked spawn points; it is independent of warning muting.
- Raise/lower steps may use the entire 255-unit signed height span. Native corner records still physically encode -128 through +127; source fingerprints, record storage, native map bounds, and other representability requirements cannot be waived. Existing source-specific geometry recipes may require native reference inputs. Artistic exceptions apply only to custom AREA200 drafts and do not certify gameplay or multiplayer connectivity. Native AREAs and disc files are unmodified.

## Dense scene compilation performance

Source archives, inventories, geometry indices, resident texture proofs and palette-cycle decoders are shared only within one map compilation. Every unique source is still freshly fingerprinted and each reference, geometry transform, placement and collision is validated; nothing persists across compilations. The accepted materialization also feeds the immediate viewport refresh instead of recompiling the same document.

On the independently authored AREA157 dense machinery and circuit drafts, seven-run median full materialization dropped from 325.687 ms to 86.496 ms (76 objects, 73.4% lower) and 282.860 ms to 87.830 ms (72 objects, 68.9% lower). All 16 result-field digests matched for both drafts, including scene bytes, borrowed materials, geometry groups and collision width. Both altered-fingerprint and altered-fragment cases still reject. The deterministic test is `test_dense_compile.gd` (media directory, baseline JSON-lines log, benchmark draft paths). Focused editor regressions covered machine construction and repair, circuit authoring, solid plants, animated torches, cottage construction and artistic warning/preview. Native gameplay remains deferred.

### Placement preview responsiveness

The preview compiler constructs only the backing grid needed for a regular palette object's footprint and overhangs (10×10 for the selected billboard/plant/wall and 16×16 for the tested cottage, instead of 66×66). Source-bound meshes retain the original wide backing, and smaller failed candidates retry with the wide backing. The native compiler, source references, rendering and 80% opacity are unchanged. Hover motion compares selected metadata and options instead of serializing an entire composite on each mouse event. Selection changes invalidate the cache.

Actual editor profile on the 76-object independent machinery draft: first billboard preview median 50.039→17.814 ms; 106-face cottage 73.389→39.446 ms; mouse-move handler for that cottage 0.759→0.002 ms (CPU handler only, not a frame-rate claim). All 20 1600×900 matched-camera full editor comparisons against the former backing were pixel-exact (28,800,000 pixels) for billboard, cottage, foreign plant, rotated wall and native animated torch fallback. The document and undo state remained unchanged. Focused artistic and command-menu regression tests passed. Use `test_editor_responsiveness.gd` with media, dense draft, cottage template and output directory to repeat this qualification.

### Terrain brush drag responsiveness

An active smart or legacy autotile stroke accumulates unique cells (and independent lighting centers). Mouse events that add nothing now reuse the current live preview and do not trigger another map redraw. New cells, new lighting centers, a new stroke, rule updates or document refresh invalidate it. The full final stroke is still planned and materialized on release, preserving its native references and atomic undo.

In a freshly authored 660-cell AREA094 paving draft, the 22 growing mouse events and 66 repeated events took 1,242.565 ms of total CPU handler time before and 311.439 ms after (74.9% reduction). Duplicate-event median fell from 14.763 ms to 0.006 ms; 23 backtracking events used 0.131 ms in total. Every growing-stage texture/preview digest, all final native bundle, document and collision-width digests, and undo/redo matched exactly. The saturated 144-cell lighting test verified that adding a second center invalidates the preview even without expanding its footprint. Focused smart-ground GUI, mixed autotile shade, legacy isometric path and native lighting tests passed. Test: `test_terrain_brush_performance.gd` (media directory, output directory).

### Complete construction prefab hover

Activate the canvas stamp from Edit > Construction prefabs. The complete source-verified prefab now follows the cursor at 80% opacity, showing its textured floors, corner elevations, retaining walls, whole objects and animated scenery in isometric view. The top-down view previews its floor footprint instead. Rotation and signed height/anchor alignment use the exact selected prefab orientation and placement offset. The existing green/amber/red footprint remains a separate placement advisory. Hovering reuses the compiled library display and does not modify the document, undo history or source files; actual placement still validates and follows construction advisory decisions.

The fresh Crystal Courtyard benchmark contains 210 floor cells, 30 retaining faces, a spire and two animated torches. Four stamps at signed offsets -8 and +12 passed 840 corner/collision checks, 528 geometry/animation phase checks and 16 actual ghost-to-placed matching-camera renders. All silhouettes matched exactly; 373,492 of 373,495 overlapping pixels matched (three subpixel raster-rounding differences). The independently authored asymmetric cottage passed all four orientation and camera alignment checks, and the existing artistic warning/object ghost regression passed. Save/reopen, undo/redo, and overlap/border handling remain verified. Native gameplay remains deferred.

### Construction prefabs in the asset palette

Saved reference-only constructions now appear under **Construction prefabs** and in **All assets** search. They are independent of the selected original AREA and are excluded from the terrain autotile palette. Click or double-click a saved name to load its exact complete construction as a canvas stamp with the existing textured hover; the list indexes names only, so typing a search does not decode every saved map. **Prefab options** opens the library and the same signed elevation, anchor-alignment and quarter-turn controls. Re-selecting the same entry preserves its placement settings; switching entries also retains those choices where representable. **Prefab library** captures/saves new complete constructions when no entry is selected, and **Refresh** reloads the list after changes to the library. A missing or invalid file cannot leave the old stamp active.

Qualification: after an actual editor restart, two freshly captured reference-only prefabs were searchable; actual ItemList double-click and single selection activated stamping without changing the draft or history. Repeated stamping in four orientations passed 720 floor/collision checks, 260 authored geometry-face checks, three matched-camera pixel comparisons (274,290 pixels exactly), 126 animated-face phase checks, undo/redo and save/reopen. An invalid library entry stopped the previous brush without modifying the map. The focused command-bar and signed-height courtyard stamp regressions passed. Native game/server unchanged.

### Native secondary-height bridge / duct

**Tools > Construction Workbench > Native secondary-height bridge / duct** learns the repeated four-lane timber deck and its native support faces from AREA067 (Maekyss Gorge). This is different from the AREA060 water bridge: the original AREA067 lower cells remain open at height 22 while a separate signed-byte table at bundle header offset 0x2A adds 24 units to the upper walking height, and scene quads draw the planks at height 46. AREA117 also has a 32-unit secondary-height crossing above an open industrial corridor. A read-only scan found 23 candidate raised horizontal groups, not all of which are secondary walking layers.

Select level painted lower ground and the first deck cell, then set span length. The tool creates independently sized native-reference plank and support geometry and stores the original source witness for the real secondary-height byte. It does not fill or block the lower corridor. The original per-cell row-packet ordering is preserved rather than drawing the entire deck as one opaque building; individual native faces remain correctly interleaved with terrain. The inspector displays the lower corners and separate upper offset. A 128-face composite can contain up to 25 five-face bays; larger spans can be joined in modules. Undo, redo, reference-only save/reopen, and rotating/stamping a complete prefab preserve the secondary-height data. No original AREA data is changed.

The independently authored 4- and 6-bay spans contain 40 secondary-height cells. All 54,556 sampled bridge pixels matched their native reference across four camera orientations; the lower terrain, art and collision are unchanged by bridge placement. The 24-cell rotated prefab and its actual height table passed; a falsified source height was rejected. The fresh landscape uses native grass/path autotiles and explicitly observed stone retaining faces. All 47 Workbench launches, the older AREA060 raised-water bridge regression, and focused ordinary composite authoring checks passed.

**Runtime distinction:** native Area_HeightEnableOffset reads the active actor's field flag bit 0, applies the additional table in Area_HeightSample/Area_HeightGet, and clears the latch after reading. Existing custom-mode movement, flag transitions, upper/lower reach, remote-player synchronization and native loader support have not been qualified here. Validation identifies this as editor-only layered authoring, not playable dual-level routing. Existing regular game/server binaries remain unchanged.

#### Industrial secondary-height ducts

AREA117 and AREA118 both contain three-lane raised industrial ducts with a 32-unit offset above an existing open lower floor. Four consecutive native bays establish a repeating two-row deck-art pattern and an 8-unit-thick east fascia; the original records store each top quad one cell west, and the side follows the original packet placement. The tool learns those bays, not the entire native object or map footprint. Choose the industrial donor via the existing bridge / duct Workbench entry and independently set the span length (up to 32 four-face bays per native 128-face template). The source quad's actual packet-cell displacement is now used for both the existing timber crossing and industrial duct construction instead of a timber-specific offset assumption.

AREA117's independently constructed four-bay segment matched all 49,236 isolated rendered pixels across four camera angles. In a fresh draft, three independent spans of 4, 9, and 6 cells generated 57 secondary-height cells, leaving the lower floor art, corner heights and collision unchanged. The nine-cell template rotated and stamped with all 27 native height bytes intact. Undo/redo, save/reopen, source identity, the original four-angle timber bridge regression, and all 47 Workbench launches passed. Upper approach C0 traversal flags and runtime qualification remain deferred; no original map, game binaries or server changes.

#### Industrial duct elbow

With AREA118 selected, the bridge/duct dialog offers a north-to-east elbow, independently adjustable straight lead (0–26 cells within the 128-face native template budget) and quarter-turn rotation. Native evidence is the 18 raised floor cells, one east and five south fascia pieces around original corner (10,22), including the actual bronze transfer strip and diagonal corner panels. The lead uses the two source-proven straight phases; the outlet is the witnessed two-bay continuation. The sparse L footprint records only actual deck coverage: no secondary height in empty rectangle corners and no lower collision change. A source scene reference may identify an exact static native quad even if the palette has deduplicated its texture word, retaining the correct packet bias.

The isolated freshly authored elbow matched all 73,057 source pixels over four camera angles. Three independent lengths (0,6,5) installed in a blank custom draft produced 87 precise lifted cells. A rotated prefab retained its 36 actual height bytes, and a forged extra footprint cell was rejected. Undo/redo, cold save/reopen, straight industrial and timber regressions, and all 47 Workbench launches passed. Rotated native packet ordering uses the source's one-sided cutaway convention; full arbitrary-angle rendering and native upper traversal are not yet qualified. Existing game/server binaries remain unchanged.

#### Graded industrial approach

AREA118's raised duct ends in a genuine main-terrain approach, not another constant secondary-height layer. The Workbench bridge/duct menu exposes **Graded east approach** when the selected donor verifies the source. Place the cursor just east of a three-lane elevated duct or level upper landing; select one to five measured six-unit slope courses. The editor creates a flat metal threshold, the source-matched three-lane cap sequence, and the native eight-unit sloped south fascia. Unpainted side backing stores only the signed terrain corners needed for the original thickness, not fictitious visible floor. The separate threshold fascia is supported by its actual rendered inner edge. Authored vertical geometry exactly along a native grid boundary can now use the adjacent painted supporting cell for its storage packet when required; unsupported horizontal faces still cannot float over unpainted ground.

The independent connected elbow/approach test creates a top at +32, a three-course endpoint +14 and a five-course endpoint +2. It preserves every existing lower corridor height, collision, floor and secondary-height byte. Isolated grade and side fascia matched all 40,550 source pixels across four camera angles. The source C0/A2 transition codes are not fabricated; the ramp is ordinary main terrain, and gameplay transition between secondary and main layers remains deferred. Undo, redo, save/reopen, the existing straight industrial/timber crossings, elbow, wooden ramp, and Workbench checks passed. Painted neighboring terrain is preserved or surfaced as the existing artistic advisory; no native source files or runtime binaries are changed.

### Natural terrain boundary variation
With **Native details** enabled, a source-qualified straight grass/dirt boundary now selects distinct native texture variants, including exact source UV reflections and rotations, using the actual neighboring edges. It retains all authored corner materials and the selected path footprint; it does not randomly widen a road or alter elevation or collision. Architectural/unqualified terrain is unchanged. The initial receipt covers AREA067 Ground 001 / Ground 005 and binds the qualification to the disc source hash. New material pairs need the same source and seam validation before enrollment.
An independent two-direction path plus branch regression reduced adjacent identical boundary swatches from 41/41 to 0/41 (longest repeated run 17 to 1); the mean edge-strip gap fell from 0.06319 to 0.03396 across the same 135 edges, with zero large seams and unchanged collision. Repeated paint, undo/redo, save/reopen and the native layered bridge pass. The existing unrelated AREA176 cross-orientation fixture has the same three additional large-seam discrepancy on both the installed baseline and this revision; it is not reported as passing. Further irregular contour and native material-pair qualification remains separate.

The expanded natural-edge catalog qualifies seven bidirectional grass/soil material pairs across AREA009, AREA035, AREA067, AREA096 and AREA178. Fourteen fresh production cases tested the same 6,300 touching texture edges: identical straight-boundary repetitions dropped 701 to 132, mean strip gap 0.02904 to 0.02593, and the 18 existing large seams did not increase. All authored masks, elevations and collision widths were unchanged; repeating each stroke made zero changes. The independently drawn woodland lane with 16 native scenery placements also passed save/reopen. Cedar Woods' native map is unmodified; these variations apply to custom areas with Native details enabled.
AREA067's actual flat native graph also includes 63 Grass 0/Role 3 mixed cells, 35 Grass 0/Dirt 4 mixed cells, and 45 direct same-level neighboring Role 3 / Dirt 4 interior contacts. Role 3 behaves as a speckled intermediary rather than a conventional two-material corner mask; standalone 3/4 mixed masks are absent. A gradual organic brush should therefore study actual native neighborhood artwork instead of assuming a third uniform transition ring. This remains a separate next improvement.

The native speckled inner dirt fringe is now qualified for AREA067 Ground 001 / Ground 005. Four actual flat source contacts put the exact Ground 004 speckled soil tile beside the dirt-facing side of a grass/dirt edge, versus 13 ordinary dirt contacts (observed density 4/17). The Native details brush uses only those source-proven direction/tile combinations where all four actual neighbor edge strips fit. No synthetic material, geometric widening, collision change, or unsupported fourth orientation is introduced. The nine placements in the independently drawn winding road/clearing reproduce 2,304 exact displayed native source texture pixels; all 31 measured adjacent seams remain within the native envelope (mean 0.03816 to 0.04894 as the texture becomes more varied; peak 0.08731; zero large seams). Full combined natural-edge qualification, repeat stroke, cold reopen with persisted authored terrain intent, toggle-off repaint, undo and grass repaint passed. The art remains dirt semantically while the original artwork shows speckles. The standalone editor's existing terrain intent sidecar protects that distinction through native map save/reopen; region/prefab transfer of sparse authored intent is not yet supported and remains a separate editing improvement.

Native meadow interior variation is available under Native details for AREA067, AREA096 and Cedar Woods AREA009 Ground 001. Unlike a color-inferred random texture, every candidate must have an original flat, open, same-material interior witness away from scene geometry and repeated cardinal witnesses; local art matches the witnessed pixels exactly. AREA096 supplied 12 scene-free interior examples among 66; Cedar Woods reuses only the two byte-identical local variants witnessed in AREA096 (10 examples), not an unrelated texture. AREA067 supplied one clean interior example and two cardinal examples of its original leaf tuft among 11 clean interiors. Sparse deterministic spacing uses the source density up to the isolated-detail spacing capacity, avoiding a fixed repeating grid. When a new path enters the field, the surrounding variation is restored to the native base where the necessary interior context disappears.
Three independently painted 1,064-cell meadows produced 302 native details and reduced identical touching swatches from 6,186 to 4,978. The largest observed seam gap was 0.05003, with no large seams, changed collision, or repeat-stroke mutations. Painting the same field in two separate strokes yielded identical reference documents. The actual AREA067 editor scene had 86 exact displayed details (22,016 native pixels); the winding dirt path restored/displaced 15, retained 71 and saved/reopened with 12 native scenery placements. Existing affected AREA009/067/096 transition pairs, AREA067 native soil fringe and layered bridge validations pass. The renderer, source discs and standard game/server are unchanged.

### Native industrial cutaway rooms (AREA117/118)
The existing Cutaway room / corridor Workbench supports native industrial art with real 24-unit solid north/west walls, black directional caps, a verified inside corner, separate 24/32-unit terminal profiles, and phase-correct green/dark metal flooring. The darker style is available only in AREA118. The optional decorative wall panels are complete, contiguous five-piece original material motifs; they do not import original trigger codes and are not playable doors. An open connection removes the appropriate wall cells instead. Original arrangement coordinates are inspection witnesses only. User can keep an overlapping design after the ordinary construction warning; native format constraints still apply.
Source 117: 72 south and 17 east qualified wall observations; 118: 46 south and 55 east. The independent two-room bench contains 288 open floor and 50 solid wall cells; 38,312 isolated actual-render pixels matched the two native five-piece wall panels exactly, with no missing or unsafe wall edges. Alternate native 32-unit terminals in AREA117, open north corridor, atomic GUI placement, undo/redo and cold save/reopen verified. Original game/server remain unchanged; gameplay deferred.

Industrial room elevation and passage width can now be chosen independently (including the witnessed three-lane industrial grade). A new reference-only three-room layout uses the native straight duct, elbow, five 6-unit grades, and a receiving room at elevation +2 to exactly meet the 32-unit deck: no fabricated 2-unit jump or copied native map. The source AREA118 ramp itself ends over void, so the connected landing is an independent authored design rather than a claim of copying a source endpoint. A painted receiving floor must have the matching open edge; mismatches generate a construction warning that the designer may accept. The test verifies 42 open/connected lane cells and all shared grade edge vertices, 0 missing walls and 0 unsafe seams, no copied game trigger, undo/redo and cold reopen. Native runtime traversal is deferred.

### Native industrial pipework (AREA119)
The Construction Workbench adds actual one-cell hollow 32-unit uprights, and a configurable 32-unit riser with an 8-unit-high eastward run and tapered final cell. These are native solid terrain and side links, not flat decals. Two source hollow-post witnesses and the contiguous riser/start/repeated-middle/end/taper run prove the measured 32, 24, 8 and triangular 8-to-0 side profiles. The independent room used two distinct runs (four and twelve flat cells) and one hollow post, with 21 blocked pipe cells and no missing or unsafe edges. All 84,683 isolated native comparison pixels across four camera angles matched exactly. Preview, GUI atomic placement, undo/redo and cold reopen verified.

### Native sloped-front machinery (AREA119)
The existing industrial pipework form now supports inclined machines, adjustable bank count/spacing, and optional adjustable low intake leads. Three native 4x3 body/inlet assemblies share the same 24/32-unit relief, 16-unit front slope and native positive side links; one complete three-piece low intake gives the exact start/middle/end sequence. The independently authored example has five machines and 92 blocked machine/pipe cells, with two separate bank arrangements and different intake lengths. The isolated native machine and intake matched all 122,015 actual rendered pixels at four camera angles. Shortened leads receive the normal keep-design advisory; no original script, encounter or collision code is copied. Source-only references, actual brush, GUI, undo/redo and cold reopen verified.

### Complete native floor grates (AREA119)
The explicit patterned inset Workbench now supports complete rectangular manual motifs. AREA119 has one observed 4x4 walkable grate, all 16 descriptors, all 16 directional exterior neighbors and all 20 one-cell ring positions match the exact green floor phase. Its intentionally dark metal edge is not an organic transition. This source-specific complete motif is strictly manual, never scattered by terrain brushes, and mixed generic classifier labels do not change the background family. Complete stamp, erase from any piece, same-family brush preservation, conflicting paint removal, sculpt retirement and Level restoration, copy/paste and save/reopen passed. Floor geometry and collision stay intact; nonmatching painted floor can be kept via advisory. Two actual canvas grates matched all 8,192 texture pixels, and quarter-turn prefab stamping matched another 4,096 pixels. A general prefab UV issue was identified and fixed: rotating a cached image in-place corrupted a repeated descriptor; the pixel verifier now rotates a detached image. Quarter-turned explicit motifs preserve both art and local floor phase. The matcher transforms the complete source footprint and one-cell ring, verifies native UV and pixel identity, and supports aliases without accepting unrelated fragments. A 90/180/270-degree prefab can be erased and restamped; conflicting paint removes every remaining fragment, and same-family repaint preserves the intact panel when its ring is retained. Sculpt retires all sixteen parts and Level restores the original authored references, including after save/reopen and serialized ownership recovery. The focused grate test passed 141 rotated reference checks. Original runtime and multiplayer remain unchanged.


### Native green industrial floor linework (AREA119)

The Construction Workbench offers native green floor routes using nine source-proven inlaid artwork descriptors. A source re-read verifies 24 directional line joins, 17 distinct exterior floor contacts (48 actual observations), all nine roles and the original elbow and tee. Choose either vertical floor phase, a horizontal run, an east/south elbow or a tee with an adjustable north branch. Lengths and branches support the native map dimensions; the tee is an odd local distance to keep the two-by-two source art aligned. The preview marks the route and its terminal contact cells. Separate phase alignment does not construct terrain. Open uncapped line ends or nonmatching floor can be retained with a design advisory. The editor does not fabricate artwork for an unsupported connector.

The connected artwork can be erased from any segment: only directionally joined pieces with matching native local floor phase are recognized. Same-family repaint preserves the complete route when the surrounding phase is unchanged. Conflicting paint retires surviving parts of the connected route; changed terrain retires native linework and Level restores its authored references. Copying a complete route and its floor at an odd shifted position retains source ownership and phase. The Workbench direction selector supports direct 0/90/180/270-degree stamping and rotated base alignment. Prefab-rotated connected route ownership is recognized by pixel-proven source UV identities, observed canonical direction pairs, inverse-rotated local floor phase, and its actual surrounding floor. Ambiguous competing restorations are not guessed. Complete erased linework leaves the exact turned floor; conflicting paint, same-family paint with matching ring, sculpt retirement and Level restoration all respect the transformed references. Cold reload of sculpt ownership and unrelated adjacent line preservation passed. The three branched rotations matched 41,472 source texture pixels, 645 rotated reference checks and 108 additional phase cells for twelve independently turned straight/elbow forms.

The new independently constructed workshop with cutaway metal walls, four hollow upright terminal/support posts, two inclined machines and one grate passed materialization and save/reopen. The focused green line regression verified 54 native line cells (13,824 sampled canvas pixels), 102 source-proven configuration trials, preview, shifted copying, erase, repaint, sculpt/Level, warning override and cold reopen. Native runtime/server and multiplayer validation are unchanged.


### Native metal staircase and mezzanine (AREA119)

The Construction Workbench adds a source-proven two-lane industrial staircase with a 24-unit change of elevation over three eight-unit terrain courses. The designer installs the stair into prepared high/low floors, or raises an independently sized mezzanine and cuts the stair into its edge. The first descending tread is the anchor; the high bank extends north/west and the receiving floor extends east/south. Its native asymmetric retaining faces are selected from exact source geometry profiles. The two foot cells preserve the original 0x20 split-layer class and reach-zero source witnesses using reference-only native traversal records. No native scenario, scene layout or user disc bytes are copied. Negative deck edges are enclosed with source-proven rotated native retaining links; normal view culling and terrain/collision are preserved.

The isolated source terrain comparison now correctly retains positive wall links when reverse scene faces are intentionally omitted in terrain-only mode. Ordinary enclosed rendering is unchanged.

The independently built pair of differently sized platforms has 246 authored cells, 48 positive terrain retaining faces, 46 reverse faces, and four source threshold references. All 111,217 isolated native comparison pixels across four camera angles matched exactly. The prepared-floor installation reproduces the same stair, translated prefab preservation, undo/redo, cold save/reopen, actual Workbench, and the prior generic stairs, native industrial approach and reverse-retaining regressions passed. The source-bound descending direction is supported; rotated native split-layer traversal and gameplay remain unqualified. The normal Godot client and server remain unchanged.


### Native laboratory tables and electrical cabinets (AREA119)

The Construction Workbench supports independently sized arrays of two six-unit tabletop styles, or a compact electrical cabinet with its original adjacent south cable tile. Native table art consists of eight source-verified main-terrain caps and six exact directional retaining faces per table. The two overlapping native overhead-duct rows are intentionally excluded. Five cabinet witnesses at two elevations verify the same raised cap, east/south fascia and walkable cable. The author's furniture uses solid collision; the original C0 and 0x51 scenario/action-related classes and the cabinet's original two-unit secondary lift are not imported. This is decorative custom furniture, not a recreated retail switch or scripted encounter.

The actual Workbench built six tables in independently spaced rows, followed by four independently spaced electrical cabinets and one translated table prefab. All 73,496 isolated tabletop pixels and 9,888 cabinet/cable pixels matched the native main terrain across four camera angles. The fixture cable remains open and flat, the cabinet and tabletop are solid, and no source interaction is attached. Preview, whole-operation undo/redo, prefab placement and save/reopen passed; native gameplay and multiplayer remain deferred. The standard Godot client and server remain unchanged.


### Native AREA119 terrain and construction surface separation

The original AREA119 color classifier had mistaken cabinet cable art for repeatable flooring because the tiles occur five times and have consistent colors. All five cable cells (source tile 637) are physically paired with the raised 0x51 cabinet immediately north. Two recurring floor materials remain in Terrain autotiles; three source-proven machine/duct cap families move to Construction surfaces while retaining their original material IDs. The cable is available via the laboratory builder or explicit Raw terrain (advanced) only, not an ordinary ground swatch. The role catalog is verified by native source digest and exact seed sets, and rejects ordinary candidate/fringe use of pure construction or fixture families. Other source AREAs are not reclassified without evidence.

The lower native floor's four-piece phase was qualified by 1,260 of 1,266 source adjacency observations, and 546 independently brush-painted interior cells matched the corresponding exact phase. Source-proven cabinet/cable pairs survive ordinary same-material painting; deliberate raw cap repaint restores an orphan cable to the exact underlying phase inferred from three adjacent floor references. Shifted prefab placement and cold reopen preserve the pair and its phase. The initial cabinet rotation limitation is resolved by the source-verified full rear fascia and linked cap transform described below.


### Complete furniture rear faces and linked-cap prefab rotation

AREA119 native tables and electrical cabinets use genuine primary terrain caps with east and south link descriptors. Their native north/west visible sides are not supplied as descending link slots. The laboratory Workbench now offers optional **Complete north/west fascia for rotation** (enabled by default), with repair of a selected existing original-direction fixture. Rear sides use precisely rotated appropriate opposite source fascia with exact ordered vertices and reference-only materials. This is a deliberate custom construction completion, not a claim that the retail AREA contains those faces. Designers can retain the original two-face style.

Linked donor cap art can be UV-turned without rotating or inheriting its source descriptor chain: a verified authored AREA200 floor-only carrier owns geometry and the independently authored link references own side faces. Both codecs and the native decoder admit static linked cap transforms only for custom blank AREA200 borrowed floor references; original/native areas and corner recipes retain the prior restrictions. No source files or embedded donor pixels are changed.

Four independently placed orientations of both the completed cabinet and instrument table passed 24 matched-camera comparisons, totaling **351,432 pixel-exact** pixels. Rotated cable pair recognition resolves the surrounding source floor phase and restores it after a deliberate raw cap repaint; exact rotation, same-family paint reconciliation, copied placement, repair, collision, and save/reopen all passed. Native hosted world preparation accepted 18 linked-cap orientation references and rejected invalid orientation, wrong category, invalid source offset, and retail logical ID; valid recovery passed. Prior prefab rotation, retaining, laboratory and palette regressions passed. No multiplayer traversal was performed. The protocol remains 92; a matched runtime/client update is needed for linked-cap transform support, restricted to custom maps.


### Native industrial control terminals and floor pads (AREA119)

The Workbench provides single lever pedestals with two fixed visual positions, the two-cell sloped control desk, and original yellow floor-pad billboard. Native switches are not all flat terrain: the single pedestal is a genuine two-unit sloped cap above a six-unit rise, with a five-face handle witnessed in two source scene states. The double console slopes in the opposite direction. The original yellow pad is an opcode-39 camera-facing sprite and remains a native non-solid billboard. The new authored controls use solid physical terrain with optional complete rear fascia derived from the complementary single/double native profiles. The native 0x51 interaction code and conditional retail scenario flag are not imported; the handle's selected pose is fixed decorative geometry.

The independent 12-control layout passed 30,559 isolated native terrain/cap/side pixels, 2,748 five-face lever pixels and 3,560 native pad pixels across four camera angles, all exact. Four lever and four desk quarter turns, source-reference cold reopen, and complete collision geometry passed. The matched installed native runtime accepted the control and pad test world; five original handle material words and the genuine billboard reference were independently checked, two malformed references rejected, and valid recovery passed. Native interactions and multiplayer traversal remain deferred. No game/client or server implementation changes are required.

### AREA117 construction-surface palette roles

Audited original AREA117/118/143/157 ground families. AREA117 SHA eae481b811d132c5a1be46314188336ae703fa71e75d13a42c92b1faa9b5369e proves three misleading pure seed families: 0x0180403E (tile 430, twelve ribbed raised-rail cells including two sloped approaches), 0x14800140 (tile 205, six sloped console cells plus related inlaid artwork), 0x41800099 (tile 441, three computer desk cap seed occurrences alongside tile 442). Native isometric views at (38,28), (40,32), (81,42) establish structural usage, not ordinary soil/floor. Keep stable IDs 2/5/6 under Construction surfaces and 0/1/3/4 in Terrain autotiles; explicit raw artwork remains accessible. Do not generalize based on low frequency alone: AREA118, AREA143 and AREA157 need separate topology/visual evidence. Workbench source lookup now routes a structural donor to its own category. Fresh AREA200 GUI test paints 615 ordinary cells with no pure structural selections, preserves a deliberately borrowed rail cap during adjacent paint, and verifies all five selected donor paths. Existing AREA119 regression passed (546 exact floor-phase interiors, cabinet and cable preservation/copy/reopen).

### Native ribbed industrial bank rail (AREA117)

The Construction Workbench now creates an independently dimensioned two-lane ribbed rail over a 16-unit bank, with separate upper-apron and recessed-side lengths, a four-unit rise and fall, and the original inclined 8-unit console panels. Original AREA117 coordinates (38,25) through (39,36) establish cap 430/325/341/355 and 0x20 reach class zero; side links E008, E048 and E080 match the four exact profiles (0,4), (4,4), (12,12), (12,8). The adjacent console at (40,31) has tile205, code16, [16,8,16,8]; source cap and east/south retaining witnesses establish the recess and termination. The builder constructs new dimensions rather than copying a map. Original source traversal records are retained as exact reference-only translated proofs; rotation is not fabricated for direction-bound traversal records. No original game scenario or user asset files are touched.

An optional complete reverse-facing bank uses source matched native links; the single unmatched west rising triangle is explicitly authored using the corresponding reflected source fascia, with actual compiled vertices and unchanged collision verified. No other reverse profiles remain unsupported in the first independent proof. Matched-camera comparisons of the rail and console terrain (excluding the custom rear additions) yielded 126,873 exact pixels across eight views. The GUI preview/commit, two independently sized banks (42 zero-reach source references), translated prefab, direction-bound rotation notice and cold reopen passed. All 53 Workbench launches passed. Multiplayer/native traversal remains deferred; game and server untouched.

### Native multi-tier industrial computer banks (AREA117)

Source geometry at (84,42)..(85,47) and (81,44)..(82,45) provides two-lane monitor/keyboard and tower stations with 8-unit desk plinth, 16-unit monitor/tower caps, and genuine two-unit keyboard slope. Original monitor left cap 97 has a suppressed east descriptor because native Always scene packets 61604 and 61640 provide the separate degenerate seam and display face (words 01700803, 275090EA); both are exact original scene references, not a texture pasted onto the ground. Shared terrain module compiler passes explicit suppressed source proofs to the existing codec, which independently validates source cap and both corner sets. The monitor's native 0x51 interaction and one-unit secondary table byte are not copied to the decorative solid desk; the actual primary terrain and all source render vertices remain identical. Terminal monitor uses the original variant cap112 and east fascia A6 rather than the first monitor's cap100 / A7. Users may freely choose independent station count, parallel banks, gap, and monitor-only/tower-only/alternating styles.

Native reverse-facing fascia is compiled as source-linked meshes; one two-unit north wedge per monitor lacks a matching original reverse-link shape, so the optional reflected artwork completes its measured corners as an explicitly custom standalone face (disable the separate checkbox for native-only export). All 8 reflected wedges in four independent banks have exact compiled vertices and no new collision; the source-native-only copy passed existing runtime world preparation, two malformed source references were rejected and valid recovery passed using isolated test cards. The full authored-wedge world is still standalone-only; no runtime changes or multiplayer gameplay qualification. Actual Workbench preview/commit, 64 new terrain cells, eight original screen assemblies, 87,515 exact native terrain pixels (including tower variant) plus 4,480 exact monitor pixels across four angles, translated monitor capture, direction-bound suppressed rotation notice, four tower-only turns and cold reopen all passed. Native-only toggle verified. Prior shared Pipe, Bench and Terminal tests, and all 54 Workbench launch paths passed.


### Outdoor ground and construction surface palette separation (AREA000/026/036)

Native reference views and every exact seed occurrence established 13 exclusively structural material families: seven McNeil roof courses (88 cells), three castle roof/hedge families (599 cells), and three cottage roof courses (12 cells). These move to Construction surfaces without renumbering families, modifying disc assets, or blocking intentional painting. Exact source hashes, descriptor seed sets and counts qualify each role. Mixed-use castle family 8 remains available for terrain because it contains low pool-floor occurrences; natural relief and stairs are retained. Ordinary terrain selection rejects incidental pure structural art and preserves explicitly placed caps at fringe cells. Workbench recommendations continue to select the actual appropriate palette.

The focused GUI brush test painted 1,480 pure ground cells across three fresh maps and verified all 13 explicit structural donor selections and neighboring-paint preservation. All 54 Workbench launches, independent cottage with 16 entrance landing cases and exact baked shade/base sidecar reopen, native hedge with 199 authored cells, and the independent castle estate with 19,577 exact native isolated comparison pixels passed. AREA117 palette regression passed. No game or server change; retail disc and original saves remain untouched.


### Native interior structural cap roles (AREA118 and AREA143)

Actual source render and geometry witnesses distinguish the raised greenhouse hydroponic planter cap (AREA118 family 2, twelve seed occurrences across six six-unit-high beds) from repeatable industrial floor. Four original code-zero cap cells are still part of a planter; open collision alone does not establish a ground material. AREA143 family 6 has 24 exclusive raised masonry wall-cap occurrences, so both material families now reside in Construction surfaces. The original terrain material IDs and raw artistic access are preserved. AREA118's genuine traversable elevated metal structures, AREA143 mixed rubble/soil, AREA157 blocked but authentic patterned floor, and AREA160 floor remain available in Terrain autotiles.

All 2,494 pure ground cells in the combined seven-area palette brush regression passed, including explicit cap fringe preservation, stable material IDs, and the AREA157/160 mixed-use holdouts. The AREA143 native inset and inside/outside-corner visual tests passed (36 production corner changes and 2,048 inset pixels). The next construction benchmark is the complete variable-sized raised greenhouse bed using native perimeter artwork, not isolated plant texture stamps.


### Native animated raised hydroponic beds (AREA118)

The new greenhouse Workbench tool authors solid six-unit-high raised beds with independently adjustable repeating interior column pairs, depth, bank rows/columns and spacing. All six original 4×3 bed witnesses verify the perimeter cap, both original east/south six-unit retaining profiles, and source-linked interior plant art. Two are natively solid at (57,87) and (63,87); action and secondary height codes in the other four source beds are not imported. The narrower/source-size and wider/deeper examples are independent constructions, not copied AREA scenery layouts. The optional completed north/west sides use exact rotated source fascia for custom designs via the same verified retaining-face helper as laboratory furniture.

All 16 matched-camera/phase comparisons against the native solid source bed (four camera directions and all four eight-tick phases of the source 32-tick palette cycle) matched **205,416 pixels exactly**; four visibly distinct animation phases verified. The new six-bed layout has 108 solid six-unit cells, 50 verified positive fascia and 50 completed reverse faces; larger beds repeat the native central cap pair and preserve the native perimeter. Preview, one-step construction, undo/redo, save/reopen, and complete animated prefab translation passed. Quarter-turn rotation currently reports the unsupported animated cap transform rather than flattening or stripping its palette cycle. All 55 Workbench launches and focused native laboratory furniture, linked static fixture rotation, and AREA118 ramp regressions passed. Native gameplay/runtime animation remains deferred; game and server unchanged.


### Palette-preserving complete animated prefab rotation

The prior animated-cap rotation limitation is now resolved. Quarter-turns retain the same original donor descriptor and qualified palette cycle; they compose the three UV bits rather than choosing a static image or dropping an animation. The proof verifies the exact source UV permutation (therefore independent of the palette values) and pixel equality at every resident cycle transition and wrap boundary. A cached per-source proof avoids repeated decoding for repeated cells. Static exact-UV, fixed-ground and real geometric/format constraints remain unchanged. The custom AREA200 codec and hosted native decoder preserve the same source page, CLUT, opacity, and independent op80 palette frames; no wire schema or protocol change, and original native areas still reject orientation records.

The newly authored 6×4 greenhouse was pasted in four orientations. Across all 48 full-scene comparisons (three turns × four camera angles × four visible animation phases), **1,874,064 pixels matched exactly**. All 96 animated cap cell references retained their original source; four sequential turns restored the exact reference identities. Native world preparation independently decoded 36 rotated source cap descriptors and matched all 324 expected UV/palette hashes at cycle thresholds and wrap, rejecting four malformed/native-ID cases and accepting valid recovery. Static linked cap native wire (18 orientations), planter, complete static furniture rotation, general prefab rotation and terrain-intent regressions passed. The source-bound native gameplay and multiplayer playability audit remains deferred; this is a targeted matched client/runtime-only update.

### Read-only map diagnostics and authoring readiness

Tools > Validate document now opens a searchable, severity-filtered diagnostic panel with exact compiler budget totals and location-aware findings. It reports missing wall sides, construction and terrain-seam advisories, source-reference digest/descriptor mismatches, authored spawn/exit readiness, unresolved source self-gate arrivals, and editor-only native activation features. Ordinary-floor geometric islands are advisory rather than a native movement verdict; intentional artistic choices remain permitted. A finding can navigate directly to its cell without placing or modifying anything, and optional highlights follow the filtered report. Map edits invalidate old findings until Refresh. Budget counts and source validity remain separate from gameplay qualification.

The independent two-island woodland example passed in headless and real visible editor runs: two exact missing wall edges, two isolated ordinary-floor components, mismatching donor fingerprint and misaligned descriptor offset localized to their exact cells, corrected relief cleared stale findings, and save/reopen and native AREA000 inspection preserved the document. The focused command bar and unrestricted artistic-authoring regressions also passed (40-unit raise, 80% preview, warning/mute, overlap and undo). No native runtime or server change, and multiplayer gameplay remains deferred.

### Persistent cross-AREA saved swatches

The Asset palette now has a Saved swatches menu. Pin or unpin the selected native ground material, construction surface, wall link, fragment, billboard, vegetation, animated part, composite sheet or whole native 3D object. Selecting a bookmark automatically jumps to its exact original AREA and palette, finds the matching source record or material family, and activates the ordinary double-click tool. Removing a bookmark is independent of the document. Bookmarks persist in local editor preferences as source AREA/fingerprint and stable descriptor/family or generated geometry identities only, not image data. A changed donor fingerprint or unavailable catalog entry is reported instead of substituting another asset.

A fresh independent custom AREA200 from the blank editor exercised six saved references across AREA000, AREA009 and AREA035 with 936 painted cells, a newly authored cottage, six vegetation placements, a graded rise, winding dirt roads, and 11 cells of native automatic shade. All six exact source activations, preference persistence, invalid-source rejection, removal, document/undo nonmutation, save/reopen, and the existing command-bar/double-click regression passed in headless and visible editor runs. The deliberately adjacent two separate grass families expose the remaining arbitrary cross-source boundary transition gap; no native material equivalence is claimed merely because both are grassy.

### Cross-AREA opaque transition research (not yet installed)

The fresh saved-swatches benchmark exposed an unrelated-source abrupt meadow boundary. The full 200-AREA seed index has no shared exact seed hash or native donor containing both AREA000 family 1 and AREA035 family 0. Do not conflate the two ground materials based on color. A direct reverse decomposition of AREA000 grass/dirt baked tiles also failed to recover a single exact pixel-aligned pair of pure source swatches (best 108/256 among the original 12 sampled transition art variants).

The experimental native_transition_mask.gd and audit_cross_material_mask.gd extract binary, opaque transition silhouettes from statistically supported original seed color classes, retaining high-confidence original pixel labels and independently checking actual same-height 3x3 native neighborhood contacts. Each admitted mask requires matching exact pure-center neighbor corners, at least 125 strongly classified pixels, at most 32 unknown source colors and at least 12/16 correct pixels in each corner sector. The provenance catalog has 12 qualified original source candidates (source fingerprint, offset, labels, actual native witness, and reconstructed mask digest only; no image or mask pixel data). Mirroring, turning and material reversal produce the twelve ordinary mixed corner configurations. The two diagonals are explicitly composed from two witnessed convex masks rather than falsely identified as native tiles. Every transformed option is independently checked against the four corner sectors.

Fresh proof-of-concept layouts using AREA000 meadow and AREA035 meadow or dirt retained the exact original opaque pixel color at 18,176 generated transition positions each, including one composed diagonal in each layout. Over 212 affected edges the grass/grass mean seam difference improved 0.0472874 to 0.0360774 (23.7%); grass/dirt improved 0.0767829 to 0.0374263 (51.3%) and eliminated all 60 measured large seams. This is a source-inspired shape extraction, not exact reconstruction of native baked transitions, and not yet a production paint/save/runtime feature. Next implement a source-reference-only recipe on the custom AREA200 authoring path, preserve base terrain/undo, qualify repeated edits and scene/terrain shading, and match the native custom renderer without altering original AREA rendering.

### Standalone cross-AREA terrain blend authoring

Tools > Cross-AREA terrain blend lets a designer capture two ordinary native Terrain autotiles from different original AREAs, paint their existing ground as desired, and explicitly apply or refresh source-inspired opaque blends along the background fringe (whole map or selected region). Actual varied native flat source tiles are retained as the background and foreground inputs; each new mixed tile stores the exact two source descriptors, qualified shape witness identities, and optional orientation, not baked source pixels. It reconstructs the masks against original media fingerprints and verifies the mask hashes. Three neighbor-fit sweeps choose compatible source-derived shapes. The clear operation restores the exact base reference; applying, clearing, and undo/redo preserve geometry, collision, native asset origin and unrelated terrain. No arbitrary restriction is added to artistic design. Unsupported/enclosed footprints remain as authored. Native runtime activation is explicitly deferred for such maps; the original game and server are unchanged. Normal native ground shading remains enabled for ordinary cells; mixed recipe cells are not yet automatically shaded to avoid destroying their source recipe.

In a fresh hand-painted AREA200 using actual AREA000 meadow and AREA035 dirt, the editor placed 41 mixed fringe tiles, including one composed diagonal, and verified all 10,496 composed pixels against their two original opaque source colors. On 48 affected edges, average seam difference fell from 0.103851 to 0.036591 (64.8%); the actual 3D map geometry and reach-width table were unchanged. Exact repeat application, one-step undo/redo and clear, save/reopen, reference-only prefab capture and quarter-turn pixel equality, corrupted source-mask localization, and original-area/runtime rejection passed. Both visible and headless editor runs passed, plus focused command bar, native auto shade, saved swatches, diagnostics and prior prefab rotation checks. Next qualify hosted native rendering for the custom-only recipe and compatible mixed-terrain shade handling.

### Native custom-only cross-AREA opaque blend rendering

The custom ONLINE renderer now supports the standalone blend recipes. The game independently reconstructs the qualified mask from exact original AREA fingerprint, descriptor, audited seed offsets and witness cell; it verifies the existing mask digest. The ordinary geometry/width schema stays unchanged. Each 16-byte marked floor reference is followed by a 44-byte local world-wire extension (material ID, second original AREA/descriptor, 256-bit transient mask). The executable independently verifies one of 128 qualified packed-mask SHA256 identities and both original static opaque floor descriptors. No original texture or mask image is embedded in the map or executable.

The native renderer samples actual 15-bit source colors and original luminance. Equal-shade sources are repacked into one tiny 16x16 indexed page; different source shades use two strictly complementary opaque masks so every final texel draws exactly once with its original luminance, without approximation or fractional transparency. Each temporary 8-word x 16-row page and 256-entry CLUT is restored after its native primitive. All four complete rotations preserve the source colors. Original AREA000-199 remain unable to use this custom-only mode.

Native world qualification compared all 35 unique emitted source-color/shade/rotation hashes to an independent Godot source decoder, including a real 128/112 native shade pair. All eight malformed wire cases rejected and the valid world recovered. A fresh isolated test account entered the original authored blend map, rendered the terrain, moved and saved, then traveled to original Cedar Woods with untouched native geometry; a separate test drew the differing-shade material with both passes restored. The editor's authoring save/reopen, geometry and rotation test still passes. The mixed-cell automatic object shade refinement is next; normal ordinary-cell shading remains unchanged.

The complete independent game mask-catalog test also replayed all 12 source receipts and matched all 128 packed digest identities. Focused previous same-source corner wire (7 exact hashes, five invalid cases rejected), linked animated-cap wire (36 orientations/324 exact palette states), and exported GDExtension smoke check passed.

### Automatic wall shade on cross-AREA blends

The automatic object-shade layer now preserves a blended cell's mask, shape witnesses, complete orientation, and authored base. Genuine wall/cliff contacts use the correct source-frame direction after rotation. Each visible constituent is assessed independently against native exact mixed-material shade receipts or repeated same-family wall-contact variants. The latter must retain close bright-side artwork and visibly darken the contact side; unrelated or unsupported variants remain unchanged. The derived document contains only qualified original texture references, not new shade pixels or an altered mask. Existing native custom blend rendering is sufficient; no game or protocol change is required.

An independently painted McNeil grass / AREA035 soil field supported 72 native direction/contact choices and all 288 quarter-turn comparisons. The actual retaining-wall brush derived nine blended contact cells without changing the original draft's refs, heights or collision. Undo/redo, exact baked save and authoring-sidecar restoration, and editor reopen passed. The unmodified saved custom world prepared in the native GDExtension with 12/12 independent emitted material hashes matching. Focused normal object shade, mixed-contact shade and base cross-AREA blend regressions passed. Native tree-motif shading on cross-source blends is the next targeted improvement; unsupported constituent art is currently left intact.

### Native tree-shade motifs on mixed-source grass

A repeated native tree motif now contributes its real ground shade wherever the same verified source lawn is visible in an opaque cross-AREA blend. Tree sprite identity, source family, nine-cell position and genuine flat footprint are checked independently. A compatible native shaded donor changes only that constituent; unavailable opaque shade art, unrelated terrain and paths remain untouched. The original blend mask and both source identities are retained. The derived layer is reversible on moving/removing the tree and stored as native source pointers plus the existing exact authoring sidecar.

The new independent AREA035 meadow / McNeil soil trail admitted 82 tree sites, and 556 source motif rotation checks passed. The actual editor authored nine shaded cells, including three blended cells (768 source-composed pixels). All nine cells matched pixel-for-pixel after rotating and pasting the complete tree-and-ground prefab in all three quarter-turns. Native crossed vegetation retains its original sprite and east storage record while its root moves; visual-only plants and source-backed one-cell solid plants now rotate with the region (nine cases, 225 collision cells verified). Two-cell solid roots remain direction-bound by the original native storage/collision layout. The exact saved shade draft passed native world preparation with 14/14 independently decoded emitted hashes. Moving, deleting, undo/redo, save/reopen and focused existing tree/solid/prefab/contact-shade tests passed. No game or protocol update is needed.

### Live cross-AREA terrain brush

Tools > Cross-AREA terrain blend now includes **Live blend while painting or erasing**. Capture the two qualified source Terrain autotiles once; ordinary terrain strokes, erasing and repainting then regenerate their shared opaque fringe on release within the same undo transaction. The selected source pair and enabled state persist in local editor preferences and are revalidated against the original media. The user can disable live reflow without losing existing art or change the active pair. Manual Apply and Clear remain available.

The reflow compares the actual authored floor/reference changes, evaluates the complete shared-corner neighborhood plus edge context, and retains prior native recipes when the same source material, direction and nearest foreground still apply. It clears stale outlines when foreground is removed. Other material pairs are never treated as pure sources or overwritten by refresh. Painting unconnected terrain avoids the blend compiler. The original carrier's ordinary native floor can now participate on either side; clearing or removing a local blend restores its original unborrowed floor rather than leaving a redundant source ref. Both ordinary and blended refs remain source-only and native custom ONLINE rendering is unchanged.

A newly authored meandering path grew from 15 to 30 live transitions through successive regular brush strokes, with exact corner states, one-step undo/redo and no extra edit on repeating a stroke. Background repaint and floor erasure removed stale shapes. A second differing source pair preserved all 26 existing transition refs, and the unmodified native world matched all 12 independent emitted source hashes. Cedar Woods carrier background and foreground trials qualified 44 and 25 blend cells, respectively; exact Clear recovery, repeat, save/reopen, and unchanged native geometry/collision passed. The pair preference survived editor restart, clipboard references remained portable, and focused prior manual blend, blended wall/tree shade, command bar and isolated preferences regressions passed. The normal game/server remain unchanged.


### Saved live terrain pairs and shared material junctions

The Cross-AREA terrain blend dialog now stores reusable source pairs with individual enable/disable, reload, priority, and removal controls. Enable Live blend once; ordinary brush edits update every relevant enabled pair in the same undo transaction. Unsaved current choices also work, and a disabled saved pair is not silently reactivated by loading it for manual use. Preferences and source identities survive restart, while the actual map stays reference-only.

A valid existing recipe has precedence while its original foreground remains witnessed; otherwise the saved list order chooses new competing pairs. When an old foreground is erased, its stale recipe is retired and another eligible pair can take over. A chained pair cannot consume a pure foreground witness needed by an existing transition. Real unresolved shared-material junctions are nonblocking, location-aware advisories in Validate document and Highlight construction issues, rather than invented three-source art. Manual painting is always retained.

A new McNeil meadow, soil trail and Cedar Woods glade had 40 and 30 live fringe cells with four shared background junctions. Both registered pairs reflowed without switching the pair selection; reversing priority selected the correct different foreground at the newly competing cell, and erasing the original witness transferred its existing recipe in one undo. A separate exact three-source chain retained three necessary pure witnesses in the first priority order (33/19 blends), compared with 29/22 in reverse; all source corner masks remained correct. The saved multi-pair native world matched 34/34 independent emitted texture hashes. Preference order/enable state, exact restart, repeat-stroke, undo/redo, diagnostic navigation, existing carrier and manual blending, and tree-shade regressions passed. No runtime or protocol change is required.


### Genuine three-material junction research (prototype, not installed)

The 200-AREA full native-corner audit found 23 flat opaque three-family placements with all three exact original center materials present; four source descriptors (AREA000/067/074/091) met the strict actual-neighbor witness rule. None passed direct three-color segmentation. The independent positional seed holdout confirmed that native art is flat merged, with color-class ambiguity and hand-authored detail: even a position-aware model could remove an entire apparent material in AREA067. These are not three independently recoverable transparent layers. No direct segmentation is promoted to the editor.

A new authoring option instead assembles two qualified native opaque contours and, only where they overlap, a third independently qualified foreground-to-foreground contour. Every texel selects exactly one original source color. The complete piece must satisfy all four actual corner states and direct edge contacts, with no arbitrary gradient or original mask claim. It covers 28 of 36 valid three-class corner arrangements. On the four native witness tiles, eight of twelve fixed-background trials reduced the pixel-color error versus the actual two-material fallback; four did not. We only qualify an authored candidate after evaluating its real neighbors, not merely because a corner pattern exists.

A fresh two-pair McNeil lawn / AREA035 soil / Cedar Woods glade had 15 shared junctions, 11 with all three actual corner identities assignable. Of 440 proposed source-contour images, eight improved the actual neighborhood without overwriting the underlying authored materials. The 2,048 output texels reproduced exactly from their three original references and auditable shape identifiers; all 31 affected rendered edges improved from 0.071829 to 0.053246 (25.9%). Unqualified cases stayed as the existing two-material fallback. The prototype modifies only the local editor display for demonstration, not the map schema, native geometry, collision, or installed build. The receipt contains original descriptors, corner/seed evidence, classification measurements and reference-only prototype recipes; no source artwork or raw masks. Next is a backward-compatible custom-only recipe and native rendering qualification, followed by live integration. The regular game/server remain untouched.


### Three-material opaque contour recipes and live terrain brush

The independent three-corner prototype now has a reference-only `opaque-native-3`
floor recipe. The two native binary contour witnesses and (only when their masks
overlap) a verified foreground divider define disjoint material classes. The
recipe stores three native source cap references, four corner labels, rotation,
mask labels, and witness references; it stores no copied art or mask pixels.
Malformed corner labels, proof digests, duplicate source references, absent
divider evidence, and noncustom target IDs are rejected. Two-source
`opaque-native-1` stays unchanged.

The independently authored eight-junction fixture passed save/reopen,
four prefab rotations, clear, eight malformed document cases, exact geometry and
width-table preservation, and all 2,048 source-pixel comparisons. The staged
Godot world compiler reconstructs the original native mask receipts independently
and sends a 120-byte temporary extension only for the custom floor category
0x60000001 (plus rotation); the previous 44-byte binary record is unchanged.
The native decoder verifies each binary proof hash, corner class, opaque source,
divider, and edge arrangement. Equal shades are grouped; up to three exclusive
palette layers preserve original illumination. Native C++ preparation logged
53/53 matching independent 15-bit color/lighting/rotation hashes (8 triple and
45 binary), including a three-layer 128/112/80 shade case; ten malformed mixed
wire variants were rejected. The prior live two-pair regression passed.
The actual ordinary terrain brush now selects these three-source junctions only
when two enabled source-pair presets share a background and genuine nearby
flat same-height foreground witnesses establish all three corner classes.
Existing exact witnessed recipes remain stable; other competing cells use the
previous paired choice. Selection compares actual rendered neighboring caps
including orientation or corner recipes, and requires lower summed edge gap.
The live editor produced eight new three-source cells, preserved exact
geometry/collision, repeated the stroke without another undo, fell back to
the remaining source pair after removing one foreground, restored the authored
background after removing both, and reopened the same saved references.
The prior multi-pair, chained-pair, local-carrier and prototype tests all passed.
The staged native game drew all three lighting layers at the same cell, with
each page and CLUT restored and 9-word packets consumed. A fresh isolated
account moved, traveled to original Cedar Woods (AREA009 FNV ad0717e5), returned
to AREA200, and saved. Custom-only rendering and original media separation
remain unchanged. Automatic three-source object shade is qualified in the subsequent section.

### Native three-source contact and tree shade

The same live three-source contours now participate in automatic source-grounded
wall/cliff and vegetation shade. Each opaque texel keeps its existing material
class; its source cap may change only to a real qualified native shade witness
that darkens the visible class. Conflicting source identities, unavailable
motifs and unsupported material combinations preserve the original art.
Automatic shade is still a derived non-destructive overlay: moving/removing the
object or undo restores the original reference-only map and exact contour.
The existing native three-source renderer needs no update.

On the independently authored eight-junction field, the measured source probe
found 24 contact directions and 160 tree-signature/position candidates.
The real wall stroke passed 96 rotated contact checks; the placed McNeil tree
shades two three-material cells and passed 57 site checks, eight individual
rotations, 4,608 full rotated prefab texture pixels, exact geometry/collision,
move, undo/redo, save/reopen and removal restoration. The previous binary
contact/tree and live triple brush tests also passed. The native world compiler
and installed C++ decoder independently matched 52/52 wall and 54/54 tree
source-color/lighting hashes of the actual baked maps without rewriting the
references. No original assets are stored in the map.


### Native initial actor frame previews

The original scene definitions, script directory, initial facing selectors, frame tables, texture-page and CLUT addressing now resolve real source sprite artwork in the actor palette and isometric viewport. The source audit decoded 3,838 initial setup frames in 170 of 200 original areas (2,179 type-1 records, 1,414 routed type-0 records and 245 unsearched type-9 records). That includes 2,424 of the 2,503 source no-route/searchable records eligible for reference placement. Conditional original actors appear only when the explicit editor setup state selects them; unknown state, hidden spawns, ambiguous selectors, unsupported semi-transparency and invalid/missing source data retain explicit markers rather than guessed art. Custom references preview static donor artwork, not active NPCs. No actor frame data is serialized, no scripts are executed, and no runtime activation is promoted.

The optional native initial-frame audit compared the editor source decoder to 21 actual game observations (10 distinct setup records: seven conditional NPCs and three searchable objects). All matched the native selector, mirror, scene, texture page/row, palette addressing, section and sprite-cell hash; all 16 observations with complete palette uploads also matched their full palette hash. The source decoder requires every consumed texel and palette entry to exist. These are initial frame/art checks, not animation or native scene-raster parity claims.

Actual graphical editor tests verified condition toggling, rendering at all four camera turns, native record relocation and undo, new blank reference placement, movement, removal, save/reopen, unchanged geometry/collision, and reference-only serialization. Focused prior blank actor, retail actor codec, and live three-source terrain regression tests passed. The optional native audit was compiled and executed only in an isolated staging installation and isolated game accounts; the installed game/server and ordinary port 7000 remain unchanged. Custom actor activation and two-client playability remain deferred.


### Artistic freedom: manual tile brushes

Raw terrain swatches automatically select the exact tile brush (including in All assets). The original-source manual brush no longer stops at AREA000/009/023: all original AREA documents can author verified terrain art on existing rendered cells. Where the selected tile does not share the destination's original descriptor chain, **Keep my design** uses an explicit source-art-only override, preserving the original wall chain, relief, collision, and all native map bytes. Original-area edits outside the qualified slots and same-area visual overrides are standalone-only and remain excluded from native admission. Original void/border geometry is not altered by a texture brush; author new land in custom AREA200. Custom raw floor UV transforms also retain verified native animated palette cycles; the former static-only UI restriction was obsolete.

Smart terrain retains the native-reference transition solver and offers **Keep my design** when a chosen material has no recommended tile for a requested slope, structural contact or relief accent. It uses the exact selected source swatch for those rejected cells without changing elevation or collision; **Use recommended terrain** retains the ordinary solver result, and **Don't show this warning again** remembers the decision across brush sizes. This applies to requested cells, not the solver's surrounding transition candidates. Original media, source fingerprints, actual storage ranges and resident texture validation remain mandatory. No game/server update.

The focused manual brush regression exercised actual UI strokes in original AREA000 and AREA054, a rotated animated AREA118 cap on custom AREA200, smart-override slope painting and persistent warning muting in AREA067, exact geometry/collision preservation, one-step undo, reference-only save/reopen and deferred native admission. Ordinary terrain painting, smart ground GUI and live triple-material brush regressions passed.
