# Native composite catalog

The built-in reference catalog is generated from the player's verified US BOF3 AREA
corpus. It is separate from the user's saved .bof3object.json templates and
does not alter the original disc or asset files.

## Usage

Choose a donor AREA in the editor's asset palette, then select **Native composite
catalog**. The catalog is also included in **All assets**. Search by the area,
Panel, Surface, Atlas sheet or name. Select a thumbnail and open **Composite
builder** to edit a copy, or use **Place selected** / the decoration brush. The
builder assembles the grid from the leftmost column and top row, with a bottom-left
placement anchor. Saved copies become editable personal library entries.

## Source discovery

All 200 AREA archives were inventoried, including 75,798 terrain fragment
descriptors, 465 billboard descriptors, 204 whole-vegetation descriptors,
75,162 linked wall occurrences and 21,256 static/animated scene quad occurrences.
The first pass follows exact shared native quad vertices and congruent geometry;
cross-record matches also require adjacent oriented texture coordinates on the
same texture page/palette and matching scene condition. The second pass identifies
irregular sheets with directly adjacent oriented atlas coordinates and shared
native polygon edges. Each piece retains its original AREA SHA-256, category,
descriptor offset and normalized canvas coordinate. Animation frames retain
their original reference/timing semantics. No native artwork, images, geometry
payloads or original archives are included in the generated JSON.

After deduplicating identical area-local art layouts and removing repeated
single-texture strips, the catalog contains **5,292** reusable templates with
**13,199** reference pieces, including 1,722 irregular atlas sheets. An original
standalone tile, billboard or whole vegetation record remains in its native asset
category; repeated floor patterns are not invented as composite objects. Exact
source-evidence limits apply: 16,767 occurrences did not meet the parallelogram
or initial source-reference test (the atlas pass recovers some); ambiguous,
nonresident, oversized and disconnected/sparse groups are not guessed.

The result represents reusable 2D assembled art sheets, not a semantic catalog
of every complete 3D retail object. Roof and irregular surface sheets are laid
out as standard editable composite panels, not reconstructed as their original
native roof meshes. Placement continues to obey existing ONLINE-only supported
AREA slot, footprint, resource, and native height limits. Catalog browsing is
available for all donor AREAs.

## Reproducibility / validation

Run Godot from the repository with a verified media directory and output path:

    Godot --headless --path godot/area-editor --script test_generate_native_catalog.gd -- <media> <output-json>
    Godot --headless --path godot/area-editor --script test_native_catalog.gd -- <media> <test-output-dir> <starter-area-file>

Validation traverses every template and piece, confirms source fingerprints,
distinct tile layout, reference provenance and resident native materials; checks
the ordinary document validator for each nonempty AREA; verifies the palette,
search, thumbnails, editable copy and donor selection; compiles four representative
placements from AREA000, AREA009, AREA023 and AREA140 into the existing ONLINE
starter area. It is included in the media-specific Windows build gate. No
changes to the game network wire protocol are required.


## Protocol 48: whole native objects

The previous 5,292 sheets remain available under Composite sheets (2D).
The separate Whole native objects (3D) catalog contains exact source geometry
groups recovered from joined native polygon or terrain top/wall records.
See AREA-EDITOR-WORKSPACE.md for the new native mesh count, workflow and scope.
