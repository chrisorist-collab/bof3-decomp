# Protocol 48: responsive workspace and native terrain/object authoring

This follow-up addresses the owner playtest observations without changing
offline gameplay or distributing the original game's assets.

## Workspace
The standalone editor uses actual window pixels, not a scaled fixed-size
1280x800 canvas. The font defaults to 14px; use the UI size selector (12-20px)
on the viewport toolbar to remember your preferred density. At 2048x1080
the root content fills all 2048x1080 pixels. The side panels, map viewport
and palette expand independently.

## Terrain palette
The Terrain button selects **Terrain autotiles**, an exclusive palette of
source-derived material families. Select a swatch and paint; the native
corner rules select variants and adjoining transition pieces on the same
shared height surface. The original source is the current donor AREA, not
a fabricated atlas. The corpus contains 1,848 material swatches across 200
AREA files, 20,817 distinct native corner patterns, 30,767 descriptor
transition parts and 441,518 observed oriented same-height adjacency pairs.
No art or texture pixels are serialized. Other source art remains available
through the asset palette, including Raw terrain (advanced) for manual
diagnostics. Missing genuine transitions and unrelated foreign corner
families are retained and explicitly reported, not filled with invented
tiles. Painting never alters height/collision.

## Terrain sculpting
Choose Raise terrain, Lower terrain, Level terrain, Draw ramp, or Raise
mountain (solid) from the Canvas tool menu. Use paint radius for the brush
width. Raise/lower are relative steps; level and ramp end are absolute
native corner heights. A ramp interpolates from its first painted cell to
the endpoint. The shared-vertex graph feathers neighboring cells while
keeping existing native discontinuities and protecting borders. The
mountain tool makes the painted footprint nonwalkable and creates steeper
sides, while neighboring open terrain remains walkable. The user can repaint
a sculpted mountain using the smart terrain palette without losing its
heights/solidity. Blank elevations use -16..16 native corner units; walkable
cells may rise at most 2 units and solid cells at most 8. Source corpus
measurements show 166 areas containing original solid terrain with more
than 2 units of rise. One drag is one undo. A blank height vertex needs four
painted neighboring floors, so paint enough space around a desired hill.
Existing native props/scripts retain their own original geometry/state.

## Whole native 3D objects
Select **Whole native objects (3D)**, not Composite sheets (2D), to place a
geometry-backed object. All 200 sources were scanned, producing 1,453
distinct source-supported meshes with 11,998 native face references and
1,200 solid bodies. This includes original floor plateaux and linked
walls as well as joined native scene quads. The actual AREA000 drawer is
seven original faces, with two source collision cells, not a flat face.
Templates preserve the original texture orientation, elevation, depth,
side/top geometry, and exact source-owned collision footprint when solid.
Open the builder for preview, rotation, elevation and a personalized
reference-only copy; existing flat sheets remain available. Catalog entries
are source-supported connected groups, not semantic labels for every
retail prop. Neither unsupported geometry nor missing textures are guessed.
Placement uses the current ONLINE replacement-slot and resource limits.

## Regression gates
Windows media build includes all previous codec/authoring tests, smart ground
sample/corpus/GUI tests, sculpt brush tests (including safe ramps, steep
nonwalkable slopes, welded corners, undo/redo, save/reopen), all-area whole
mesh provenance and actual drawer geometry/collision rotation tests.
The catalog and authoring formats use reference-only source hashes, original
offsets and coordinates. Protocol 48 is shared by game and server.

## Native proof and logical custom map identity

Protocol 48 native wire accepted valid sculpted terrain and rejected a
steep open-cell mutation and a broken welded vertex. Two independent
native ONLINE players traversed a ramp to corner height 8 (256 world
units, with multiple real height samples) and approached a steep solid
mountain but could not cross its collision boundary. Both saved cleanly.
The seven-face source drawer installed in native runtime, rejected three
tampered geometry/material wire cases, rendered its top/front/side and
blocked both native players on its original two-cell solid footprint.

Protocol 49 supplies those editor tools in a custom map world that no
longer needs to replace Cedar Woods. AREA200 is the first registered
logical custom area; no native disc lookup or native retail array is
indexed with 200. Blank authoring refers to original AREA009 as a base
dependency; the server and client select AREA200 independently from the
untouched retail Woods. F1 is available through the Starter Development
launchers or private editor playtest. The existing explicit retail
override path remains available as before.

## Reference stamp workflow (Protocol 63–66)

The read-only **Reference** workspace lets you select an original top-left
anchor and a width/height (up to 32 × 32). A stamp is a brush, not a raw
archive import. On the draft canvas, hover to preview the selected cells
or object anchors, then click the intended destination anchor.

- **Pick masked terrain stamp**: qualified source floor material references;
  transparent holes do not erase existing terrain. Heights and collision
  remain independently editable. Repeating patterns still use 1–8 tiles.
- **Pick relief / walls stamp**: matching rendered/void footprint, native
  corner heights and optional source wall references. Height offset can
  change the whole region's elevation. The collision option maps ordinary
  open/solid cells; special source classes remain blocked, not scripts.
- **Pick scenery stamp**: complete supported non-solid original meshes,
  animated effects, billboards, plants and side records selected by their
  physical anchor; uncheck categories as needed. Whole objects remain
  whole even when they extend beyond the selection. No NPC or scenario
  code is copied. Exact duplicate placements are skipped.
- **Pick return rim**: selects the original A6 return boundary within the
  rectangle for authoring. Click a draft anchor, set the explicit ONLINE
  destination in the exit dialog, and choose **Apply boundary exits
  (reachable only)**. The normal inspect-region selection can also use this
  command. Only cells with a welded ordinary open approach are opened;
  inaccessible corners, existing gates and spawn footprints stay intact.

Each completed stamp is one undoable transaction, with verified media
provenance and native material/geometry budgets. A 100 KiB optional camp
example is supplied under `worlds/examples/area053-camp/AREA200.EMI`.
Open it from the editor and use private playtest; do not replace the normal
Starter Meadow or connect it to existing accounts. Both use logical
AREA200 and cannot coexist as separate maps in one world.
