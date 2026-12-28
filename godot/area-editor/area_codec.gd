extends RefCounted
## Source-owned AREA archive and map bundle reader. No asset bytes enter saved documents.
## Layout: include/sys/emi.h, include/area/area.h. All offsets checked before reads.

const Blank:=preload("res://blank_area.gd")
const Paint:=preload("res://terrain_paint.gd")
const Borrow:=preload("res://borrowed_material.gd")
const CornerRecipe:=preload("res://native_corner_recipe.gd")
const Records:=preload("res://scene_records.gd")
const MAX_BORROWED_FLOORS:=4096 # existing native override limit
const MAX_CUSTOM_FLOORS:=Blank.CUSTOM_MAX_CELLS
const MAX_CUSTOM_SURFACES:=3*MAX_CUSTOM_FLOORS
const Program := preload("res://area_program.gd")
const Media := preload("res://disc_media.gd")
const SERIAL := "SLUS-00422"
const FORMAT := "BOF3-AREA-OVERRIDE"
const VERSION := 1
const SECTOR := 2048
const MAP_ADDRESS := 0x80104000
const MAP_HEADER := 0x30
const MAX_MAP_BYTES := 0x28000 # gap to g_AreaCells at 0x8012c000; audited payloads smaller
const MAX_ARCHIVE_BYTES := 16 * 1024 * 1024
const CATALOG_PATH := "res://area_catalog.json"

static func fail(reason: String) -> Dictionary:
	return {"ok": false, "error": reason}

static func sha256(bytes: PackedByteArray) -> String:
	var hash := HashingContext.new()
	hash.start(HashingContext.HASH_SHA256)
	hash.update(bytes)
	return hash.finish().hex_encode()

static func catalog() -> Dictionary:
	var parsed: Variant = JSON.parse_string(FileAccess.get_file_as_string(CATALOG_PATH))
	return parsed if parsed is Dictionary else {}

static func check_media(root: String) -> Dictionary:
	var cat := catalog()
	if cat.size() != 200:
		return fail("The source catalog is unavailable.")
	var raw:=Media.read_file(root,"SLUS_004.22",1445888)
	if raw.is_empty():
		return fail("Select a matching US SLUS-00422 extracted folder, CUE or BIN.")
	var ctx:=HashingContext.new()
	ctx.start(HashingContext.HASH_SHA1)
	ctx.update(raw)
	if ctx.finish().hex_encode() != "0ac477508838b16d07a34610b72e0b6389c722d4":
		return fail("Select a matching US SLUS-00422 disc (folder, CUE or BIN).")
	return {"ok": true}

static func read_original(root: String, area: int) -> Dictionary:
	var source: Dictionary = catalog().get(str(area), {})
	if source.is_empty():
		return fail("AREA ID is out of range.")
	var raw:=Media.read_file(root,str(source.path),int(source.size))
	if raw.is_empty() or raw.size()>MAX_ARCHIVE_BYTES:
		return fail("Original media missing or wrong source size: "+str(source.path))
	var ctx := HashingContext.new()
	ctx.start(HashingContext.HASH_SHA1)
	ctx.update(raw)
	if ctx.finish().hex_encode() != source.sha1:
		return fail("Original archive fingerprint mismatch: " + str(source.path))
	var parsed := parse_archive(raw)
	if not parsed.ok:
		return parsed
	parsed["area"] = area
	parsed["source_path"] = source.path
	parsed["source_sha256"] = sha256(raw)
	parsed["media_root"] = root
	return parsed

static func parse_archive(raw: PackedByteArray) -> Dictionary:
	if raw.size() < SECTOR or raw.size() > MAX_ARCHIVE_BYTES or raw.slice(8,16).get_string_from_ascii() != "MATH_TBL":
		return fail("Invalid EMI archive header.")
	var count := raw.decode_u32(0)
	if raw.decode_u32(4) != 1 or count == 0 or count > (SECTOR-16)/16:
		return fail("Invalid EMI version or TOC count.")
	var entries: Array[Dictionary] = []
	var cursor := SECTOR
	var map_index := -1
	for index in count:
		var row := 16 + index * 16
		var length := raw.decode_u32(row)
		var address := raw.decode_u32(row+4)
		var kind := raw.decode_u16(row+12)
		var padded := (length + SECTOR - 1) & ~(SECTOR-1)
		if length <= 0 or cursor > raw.size() or padded > raw.size() - cursor:
			return fail("EMI entry %d exceeds archive." % index)
		entries.append({"index":index,"offset":cursor,"size":length,"address":address,"type":kind,"first_word":raw.decode_u32(row+8)})
		if address == MAP_ADDRESS:
			if map_index != -1 or kind != 0:
				return fail("Ambiguous or unsupported map entry.")
			map_index = index
		cursor += padded
	if map_index < 0:
		return fail("No original area map bundle.")
	var entry: Dictionary = entries[map_index]
	var bundle := raw.slice(entry.offset, entry.offset+entry.size)
	if bundle.size() < 4 or bundle.decode_u32(0) != entry.first_word:
		return fail("Map payload header does not match its TOC.")
	var parsed := parse_bundle(bundle)
	if not parsed.ok:
		return parsed
	parsed["archive"] = raw
	parsed["entries"] = entries
	parsed["map_entry"] = map_index
	parsed["bundle"] = bundle
	return parsed

static func parse_bundle(bytes: PackedByteArray) -> Dictionary:
	if bytes.size() < MAP_HEADER or bytes.size() > MAX_MAP_BYTES:
		return fail("Map bundle outside native arena budget.")
	var w := int(bytes[0])
	var h := int(bytes[1])
	var n := w*h
	var code := bytes.decode_u16(0x14)*4
	var grid := bytes.decode_u16(2)*4
	var tiles := grid + ((n+1)&~1)*2
	if w < 3 or h < 3 or code != MAP_HEADER+4*n or grid != code+((n+3)&~3) or tiles > bytes.size():
		return fail("Malformed corner, cell-code, or grid table.")
	var offsets := {}
	for pos in [4,6,8,10,12,14,16,18,0x20,0x22,0x24,0x28,0x2a]:
		var offset := bytes.decode_u16(pos)*4
		if offset > bytes.size():
			return fail("Map section 0x%02X exceeds bundle." % pos)
		offsets[pos] = offset
	return {"ok":true,"width":w,"height":h,"code":code,"grid":grid,"tiles":tiles,"sections":offsets}

static func cell(source: Dictionary, x: int, y: int) -> Dictionary:
	if not source.get("ok",false) or x<0 or y<0 or x>=source.width or y>=source.height:
		return fail("Cell outside native map.")
	var i: int = y*source.width+x
	var b: PackedByteArray = source.bundle
	var heights: Array[int] = []
	for k in 4:
		heights.append(b.decode_s8(MAP_HEADER+i*4+k))
	return {"ok":true,"corners":heights,"code":b[source.code+i],"tile":b.decode_u16(source.grid+i*2)}

## Original optional secondary height table; absent/truncated tables are not evidence.
static func height_lift(source:Dictionary,x:int,y:int)->int:
	if not source.get("ok",false) or x<0 or y<0 or x>=source.width or y>=source.height:return 0
	var b:PackedByteArray=source.bundle
	var table:int=b.decode_u16(0x2a)*4
	if table<48 or table+int(source.width)*int(source.height)>b.size():return 0
	return b.decode_s8(table+y*int(source.width)+x)

static func new_document(source: Dictionary) -> Dictionary:
	return {"format":FORMAT,"version":VERSION,"serial":SERIAL,"target_area":source.area,"base_area":source.area,"source_sha256":source.source_sha256,"edits":[]}

static func integer(value: Variant, minimum: int, maximum: int) -> bool:
	return (value is int or value is float) and is_finite(float(value)) and float(value)==floor(float(value)) and value>=minimum and value<=maximum

static func materialize(doc: Dictionary, source: Dictionary) -> Dictionary:
	# Version 1 supports signed corner heights and an explicit solid-floor override, not arbitrary byte patches.
	if not source.get("ok",false):
		return fail("No validated original source.")
	if integer(doc.get("version"),7,11):
		var compiled:=Blank.compile(doc,source)
		if not compiled.ok:return compiled
		var layout:=Blank.layout(doc,source)
		var native=load("res://composite_native.gd")
		var props:Dictionary=native.compile_many(layout,compiled.bundle,doc.composites,source.get("media_root",""),true,source,doc.get("source_effect_refs",[]))
		if not props.ok:return props
		if not doc.get("artistic_override",false) and doc.composites.any(func(p):return p.template.has("native_vegetation") and p.template.get("solid",false)):
			var plant_guard:Dictionary=load("res://vegetation_collision.gd").protect(doc)
			if not plant_guard.ok:return plant_guard
		compiled.bundle=props.bundle
		compiled.borrowed=props.borrowed
		compiled.editor_only_construction=doc.composites.any(func(p):return p.template.has("authored_mesh"))
		compiled.editor_only_rotation=props.get("editor_only_rotation",false)
		compiled.editor_only_height_layer=props.get("editor_only_height_layer",false)
		compiled.construction_groups=props.get("construction_groups",[])
		compiled.source_effect_proofs=props.get("source_effect_proofs",[])
		var floors:=_borrowed_floor_payload(doc,layout,compiled.bundle,compiled.borrowed)
		if not floors.ok:return floors
		var walls:=_borrowed_wall_payload(doc,layout,compiled.bundle,compiled.borrowed)
		if not walls.ok:return walls
		compiled.borrowed_floors=floors.rows+walls.rows
		compiled.custom_blends=doc.get("borrowed_tiles",[]).any(func(r):return r.has("blend"))
		compiled.editor_only_triple=doc.get("borrowed_tiles",[]).any(func(r):return r.get("blend",{}).get("format","")=="opaque-native-3")
		var surface_limit:=MAX_CUSTOM_SURFACES if int(doc.target_area)==200 else MAX_BORROWED_FLOORS
		if compiled.borrowed_floors.size()>surface_limit or compiled.borrowed_floors.size()>3*int(layout.width)*int(layout.height):return fail("Combined floor and wall placement budget exceeds the logical area surface limit.")
		compiled.wall_missing=walls.missing
		var walk_caps:Dictionary={}
		if doc.has("source_walk_cells"):
			var walk:=apply_source_walk_cells(doc,source,layout,compiled.bundle)
			if not walk.ok:return walk
			compiled.bundle=walk.bundle;compiled.source_walk_proofs=walk.proofs;walk_caps=walk.caps
			compiled.relief_unsafe_seams=maxi(0,int(compiled.relief_unsafe_seams)-source_walk_gate_seams(doc,layout,compiled.bundle,walk.proofs))
		compiled.width_table=Blank.width_table(compiled.bundle,layout.width,layout.height,layout.code,layout.grid,bool(doc.get("native_steps",false)))
		for dst:int in walk_caps:
			var prior:=int(compiled.width_table[dst/2]&15) if dst&1 else int(compiled.width_table[dst/2]>>4)
			var cap:=int(walk_caps[dst]) if compiled.bundle[layout.code+dst]==0xb3 else Blank.intersect_width(prior,int(walk_caps[dst]))
			if dst&1:compiled.width_table[dst/2]=(compiled.width_table[dst/2]&240)|cap
			else:compiled.width_table[dst/2]=(compiled.width_table[dst/2]&15)|(cap<<4)
		if doc.has("source_width_regions"):
			var capped:=apply_source_width_regions(doc,source,layout,compiled.bundle,compiled.width_table)
			if not capped.ok:return capped
			compiled.width_table=capped.width;compiled.source_width_matched=capped.matched;compiled.source_width_capped=capped.capped
			if compiled.relief_unsafe_seams>0 and int(doc.target_area)==Blank.CUSTOM_SLOT and doc.get("native_steps",false):
				compiled.relief_unsafe_seams=maxi(0,int(compiled.relief_unsafe_seams)-source_lateral_gate_seams(doc,source,layout,compiled.bundle,compiled.width_table)-source_rear_gate_seams(doc,source,layout,compiled.bundle,compiled.width_table))
		if not doc.get("artistic_override",false) and not doc.spawn.is_empty() and not exit_destination(compiled.bundle,int(doc.spawn.x2),int(doc.spawn.y2)):return fail("A composite blocks the authored spawn.")
		compiled.pending_self_gates=0
		for row in doc.new_exits:
			for link:Dictionary in Blank.exit_destinations(row):
				if int(link.area)==int(doc.target_area):
					var g:Dictionary=link.get("gate",{})
					if not g.has("source_exit"):
						if not exit_destination(compiled.bundle,int(link.x2),int(link.y2)):return fail("A composite blocks an authored exit destination.")
					else:
						var proof:=source_gate_row(source.media_root,link)
						if not proof.ok or not original_exit_destination(source.media_root,link,proof.source.bundle) or not exact_source_gate_geometry(compiled.bundle,link,proof):return fail("Original self-gate reference or geometry differs.")
						var original_open:=exit_destination(proof.source.bundle,int(link.x2),int(link.y2))
						var outward:=Vector2i(link.x2,link.y2)
						if not original_open:outward+=2*[Vector2i.UP,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.LEFT][(int(link.facing)&7)/2]
						if original_open!=exit_destination(compiled.bundle,int(link.x2),int(link.y2)) or not original_exit_destination(source.media_root,link,compiled.bundle) or not source_gate_arrival_reach(compiled.bundle,compiled.width_table,layout.width,layout.height,outward,int(link.facing)&7,not original_open):compiled.pending_self_gates+=1
				if int(link.area)!=int(doc.target_area):
					if not Blank.IDs.native(int(link.area)):return fail("Cross-authored-map exits need a separately qualified logical map.")
					var target:=read_original(source.media_root,int(link.area))
					if not target.ok or not original_exit_destination(source.media_root,link,target.bundle,int(doc.target_area)==Blank.CUSTOM_SLOT):return fail("Exit destination is not open or a verified original threshold entry.")
					var g:Dictionary=link.get("gate",{})
					if g.get("relief",false) or int(g.get("span",2))!=2 or int(g.get("code",0))==0xa2 or (int(doc.target_area)==Blank.CUSTOM_SLOT and g.has("source_exit")):
						if not exact_source_gate_geometry(compiled.bundle,link,source_gate_row(source.media_root,link)):return fail("Extended gate geometry differs from verified source.")
		for row:Dictionary in doc.get("inbound_links",[]):
			var original:=read_original(source.media_root,int(row.original_target))
			var link:Dictionary={"area":row.original_target,"x2":row.x2,"y2":row.y2,"facing":row.facing,"gate":{"source_exit":{"area":row.source_area,"row":row.row,"source_sha256":row.source_sha256}}}
			if not original.ok or not original_exit_destination(source.media_root,link,original.bundle) or not original_exit_destination(source.media_root,link,compiled.bundle):
				return fail("Inbound link must match a verified source exit and its exact recreated destination.")
			var original_open:=exit_destination(original.bundle,int(row.x2),int(row.y2))
			if original_open!=exit_destination(compiled.bundle,int(row.x2),int(row.y2)):return fail("Inbound destination geometry differs from the original entry class.")
			var outward:=Vector2i(row.x2,row.y2)
			if not original_open:
				if int(row.facing) not in [1,3,5,7]:return fail("Invalid source threshold direction.")
				outward+=2*[Vector2i.UP,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.LEFT][int(row.facing)/2]
			if not Blank.reach_zero(compiled.width_table,layout.width,layout.height,outward.x,outward.y):return fail("Inbound destination does not have native-reachable outward ground.")
		if doc.has("source_actor_refs"):
			var actor_refs:=resolve_blank_actor_refs(doc,source,layout,compiled.bundle)
			if not actor_refs.ok:return actor_refs
			compiled.editor_actor_refs=actor_refs.rows;compiled.editor_only_actors=true
		return compiled
	if not integer(doc.get("version"),VERSION,6):return fail("Unsupported reference-only AREA format.")
	var version:=int(doc.version)
	var keys := ["format","version","serial","target_area","base_area","source_sha256","edits"]
	if version in [2,3,4,5,6]: keys.append("actors")
	if version in [3,4,5,6]: keys.append("composites")
	if version in [4,5,6]: keys.append("tiles")
	if version in [5,6]: keys.append("exits")
	if version==6: keys.append("borrowed_tiles")
	if doc.has("scene_hidden"):keys.append("scene_hidden")
	if doc.size()!=keys.size():
		return fail("Unexpected document fields.")
	for key in keys:
		if not doc.has(key):
			return fail("Missing document field: "+key)
	if doc.format!=FORMAT or not integer(doc.version,VERSION,6) or doc.serial!=SERIAL:
		return fail("Unsupported reference-only AREA format.")
	if not integer(doc.target_area,source.area,source.area) or not integer(doc.base_area,source.area,source.area) or doc.source_sha256!=source.source_sha256:
		return fail("Document references a different original archive.")
	if not doc.edits is Array or doc.edits.size()>source.width*source.height:
		return fail("Invalid edit count.")
	var bytes: PackedByteArray = source.bundle.duplicate()
	var seen := {}
	for edit in doc.edits:
		if not edit is Dictionary or edit.size() not in [3,4] or not edit.has_all(["x","y","corners"]) or (edit.size()==4 and not edit.has("solid")):
			return fail("Unsupported edit record.")
		if not integer(edit.x,1,source.width-2) or not integer(edit.y,1,source.height-2):
			return fail("Edit outside interior native cells.")
		if not edit.corners is Array or edit.corners.size()!=4:
			return fail("Expected four signed corner heights.")
		var i: int = int(edit.y)*source.width+int(edit.x)
		if seen.has(i):
			return fail("Duplicate cell edit.")
		seen[i]=true
		for k in 4:
			if not integer(edit.corners[k],-128,127):
				return fail("Corner height outside signed byte range.")
			bytes.encode_s8(MAP_HEADER+4*i+k,int(edit.corners[k]))
		if edit.has("solid"):
			if not edit.solid is bool or edit.solid!=true or bytes[source.code+i]!=0 or bytes.decode_u16(source.grid+2*i)==0:
				return fail("Solid override requires an original open, rendered floor cell.")
			bytes[source.code+i]=0x10
	if version in [4,5,6]:
		if not doc.tiles is Array or doc.tiles.size()>source.width*source.height:
			return fail("Invalid terrain paint collection.")
		var known:=Paint.inventory(source)
		var painted:Dictionary={}
		for row in doc.tiles:
			if not row is Dictionary or row.size()!=3 or not row.has_all(["x","y","tile"]):
				return fail("Invalid terrain paint record.")
			if not integer(row.x,1,source.width-2) or not integer(row.y,1,source.height-2) or not integer(row.tile,1,65535):
				return fail("Terrain paint record outside bounds.")
			var cell_pos:=Vector2i(row.x,row.y)
			if painted.has(cell_pos):return fail("Duplicate terrain paint cell.")
			if not Paint.compatible(source,bytes,cell_pos.x,cell_pos.y,int(row.tile),known):
				return fail("Terrain tile would change a native wall chain or ordering flags.")
			painted[cell_pos]=true
			bytes.encode_u16(source.grid+2*(cell_pos.y*source.width+cell_pos.x),int(row.tile))
	if doc.has("scene_hidden"):
		var hidden:=scene_visibility(source,doc.scene_hidden)
		if not hidden.ok:return hidden
		for offset:int in hidden.offsets:bytes.encode_u16(offset,0x4000)
	var borrowed:Array=[]
	if version in [3,4,5,6]:
		if not doc.composites is Array or doc.composites.size()>128:return fail("Invalid composite placement count.")
		var native=load("res://composite_native.gd")
		var result:Dictionary=native.compile_many(source,bytes,doc.composites,source.get("media_root",""))
		if not result.ok:return result
		bytes=result.bundle
		borrowed=result.borrowed
	var floors:=_borrowed_floor_payload(doc,source,bytes,borrowed)
	if not floors.ok:return floors
	var actor_result:=_actor_payload(doc,source,bytes)
	if not actor_result.ok: return actor_result
	var exit_result:=_exit_payload(doc,source,bytes)
	if not exit_result.ok:return exit_result
	var editor_only_paint:bool=(source.area not in [0,9,23] and (not doc.get("tiles",[]).is_empty() or not doc.get("borrowed_tiles",[]).is_empty())) or doc.get("borrowed_tiles",[]).any(func(r):return int(r.area)==int(source.area))
	return {"ok":true,"bundle":bytes,"setup":actor_result.setup,"actors":actor_result.actors,"editor_only_actors":actor_result.get("editor_only_actors",false),"editor_only_paint":editor_only_paint,"exits":exit_result.exits,"borrowed":borrowed,"borrowed_floors":floors.rows}

## Visibility is intentionally limited to draw-only native records. Source
## script and actor conditions, cell codes, collision and executable bytes
## cannot be changed by this operation. The original condition is restored
## by removing its reference, not by authoring a replacement flag value.
static func scene_visibility(source:Dictionary,offsets:Variant)->Dictionary:
	if source.area not in [0,9,23] or not offsets is Array or offsets.is_empty() or offsets.size()>128:
		return fail("Original visibility needs 1-128 source records in a qualified AREA.")
	var records:Dictionary={}
	for row in preload("res://scene_records.gd").scan(source).records:
		if row.op in [0,16,39] and source.bundle.decode_u16(row.offset)!=0x4000:records[row.offset]=row
	var seen:Dictionary={}
	for offset in offsets:
		if not integer(offset,48,source.bundle.size()-4) or not records.has(int(offset)) or seen.has(int(offset)):
			return fail("Unknown, duplicate, or non-render-only original scene record.")
		seen[int(offset)]=true
	return {"ok":true,"offsets":seen.keys()}

static func set_scene_hidden(doc:Dictionary,source:Dictionary,offset:int,hide:bool)->Dictionary:
	if int(doc.version)>=7:return fail("Blank maps do not have inherited scene records.")
	var candidate:=doc.duplicate(true)
	var offsets:Array=candidate.get("scene_hidden",[])
	if hide and not offsets.has(offset):offsets.append(offset)
	if not hide:offsets.erase(offset)
	if offsets.is_empty():candidate.erase("scene_hidden")
	else:candidate.scene_hidden=offsets
	var checked:=materialize(candidate,source)
	return {"ok":true,"document":canonical(candidate),"bundle":checked.bundle} if checked.ok else checked

static func borrowed_floor_compatible(source:Dictionary,current:PackedByteArray,pos:Vector2i)->bool:
	if pos.x<1 or pos.y<1 or pos.x>=source.width-1 or pos.y>=source.height-1:return false
	var off:int=source.grid+2*(pos.y*source.width+pos.x)
	return source.bundle.decode_u16(off)!=0 and source.bundle.decode_u16(off)==current.decode_u16(off)

static func _borrowed_floor_payload(doc:Dictionary,source:Dictionary,bytes:PackedByteArray,materials:Array)->Dictionary:
	var rows:Array=[]
	if not doc.has("borrowed_tiles"):return {"ok":true,"rows":rows}
	var floor_limit:=MAX_CUSTOM_FLOORS if int(doc.get("version",0))>=7 and int(doc.get("target_area",-1))==200 else MAX_BORROWED_FLOORS
	if not doc.borrowed_tiles is Array or doc.borrowed_tiles.size()>floor_limit or doc.borrowed_tiles.is_empty():
		return fail("Borrowed floor placement exceeds the qualified logical area cell budget (%d)."%floor_limit)
	var donors:Dictionary={}
	var inventories:Dictionary={}
	var transform_decoders:Dictionary={}
	var ids:Dictionary={}
	var seen:Dictionary={}
	# Separate materials are appended after composite references. Stable order
	# comes from cell coordinates, not the user's stroke ordering.
	var sorted:Array=doc.borrowed_tiles.duplicate()
	for row in sorted:
		if not row is Dictionary or row.size()!=5+int(row.has("orientation"))+int(row.has("join"))+int(row.has("blend")) or not row.has_all(["x","y","area","offset","source_sha256"]):
			return fail("Invalid borrowed floor reference.")
		if row.has("blend") and (row.has("orientation") or row.has("join") or int(doc.version)<7 or int(doc.target_area)!=200 or not load("res://cross_area_blend.gd").recipe_valid(row.blend)):return fail("Invalid custom-only opaque cross-AREA floor recipe.")
		if row.has("join") and (row.has("orientation") or int(doc.version)<7 or int(doc.target_area)!=200 or not CornerRecipe.valid_shape(row.join)):return fail("Invalid custom native corner recipe.")
		if row.has("orientation") and (int(doc.version)<7 or int(doc.target_area)!=200 or not integer(row.orientation,0,7)):return fail("Floor UV orientation requires a custom AREA200 reference and a value from 0 to 7.")
		if not integer(row.x,1,source.width-2) or not integer(row.y,1,source.height-2) or not integer(row.area,0,199) or (int(row.area)==int(source.area) and int(doc.version)>=7 and int(doc.target_area)!=200) or not integer(row.offset,0,MAX_MAP_BYTES-4) or not row.source_sha256 is String:
			return fail("Borrowed floor reference is outside its supported bounds or source identity.")
	sorted.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
	var local:Dictionary={}
	for row in doc.get("tiles",[]):local[Vector2i(row.x,row.y)]=true
	for row in sorted:
		var pos:=Vector2i(row.x,row.y)
		var blank:=int(doc.version)>=7
		var base_tile:=bytes.decode_u16(source.grid+2*(pos.y*source.width+pos.x))
		if seen.has(pos) or local.has(pos) or (base_tile==0 if blank else not borrowed_floor_compatible(source,bytes,pos)):
			return fail("Borrowed floor requires a unique existing rendered cell with unchanged native descriptor chain.")
		seen[pos]=true
		var area:=int(row.area)
		if not donors.has(area):
			var donor:=read_original(source.media_root,area)
			if not donor.ok:return donor
			donors[area]=donor
			inventories[area]=Paint.inventory(donor)
		var donor:Dictionary=donors[area]
		if row.source_sha256!=donor.source_sha256 or (int(row.offset)-int(donor.tiles))%4!=0:
			return fail("Borrowed floor source digest or descriptor offset mismatch.")
		var tile:=int((int(row.offset)-int(donor.tiles))/4)
		if not inventories[area].has(tile):return fail("Borrowed floor must refer to a native donor terrain tile.")
		# The carrier owns geometry; the verified donor owns ordering for authored blank floors.
		var orientation:=int(row.get("orientation",-1))
		var key:=str(area)+":"+str(int(row.offset))+":"+str(orientation)+(":"+CornerRecipe.key(int(row.offset),row.join) if row.has("join") else "")
		if row.has("blend"):key+=":"+JSON.stringify(load("res://cross_area_blend.gd").canonical(row.blend),"",true)
		if not ids.has(key):
			if row.has("blend") and load("res://cross_area_blend.gd").image(source.media_root,row)==null:return fail("Cross-AREA blend requires verified opaque native source textures and a reconstructed source mask.")
			var word:int=donor.bundle.decode_u32(int(row.offset))
			if row.has("join"):
				if not transform_decoders.has(area):transform_decoders[area]=preload("res://native_tiles.gd").new(donor)
				var jd=transform_decoders[area]
				if not CornerRecipe.valid_source(donor,inventories[area],jd,int(row.offset),row.join) or CornerRecipe.image(donor,jd,int(row.offset),row.join)==null:return fail("Corner recipe needs two opaque, static, matching native flat floor edges.")
			if orientation>=0:
				if not (int(inventories[area][tile])&1) and (not blank or int(doc.target_area)!=200):return fail("Linked cap UV transforms require authored custom AREA200 terrain.")
				# The blank compiler already verifies the destination carrier
				# is floor-only. Only the donor cap word is transformed;
				# native east/south link art has its own independent entry.
				if not transform_decoders.has(area):transform_decoders[area]=preload("res://native_tiles.gd").new(donor)
				var decoder=transform_decoders[area]
				# The same qualified cap page, palette and independent source
				# op80 cycles are retained. Only the three UV orientation bits
				# change; the custom-only layout and native donor checks remain.
				var transformed:=(word&~0x70000)|(orientation<<16)
				if decoder._uv(transformed).size()!=4:return fail("Transformed native floor UV is unavailable.")
				word=(word&~0x70000)|(orientation<<16)
			if not Borrow.validate(donor,word,true):return fail("Borrowed floor donor page or palette is not resident.")
			var target_id:int=source.get("target_area",source.area)
			var id:=Borrow.id_for(200 if int(doc.version)<7 and source.area not in [0,9,23] else target_id,materials.size())
			if id<1:return fail("Combined borrowed material budget exceeded for this logical area.")
			ids[key]=id
			materials.append({"id":id,"area":area,"offset":int(row.offset),"category":1,"word":word,"source_sha256":str(row.source_sha256)})
			if orientation>=0:materials[-1].orientation=orientation
			if row.has("join"):materials[-1].join=row.join.duplicate()
			if row.has("blend"):materials[-1].blend=load("res://cross_area_blend.gd").canonical(row.blend)
		rows.append({"x":pos.x,"y":pos.y,"id":ids[key]})
	return {"ok":true,"rows":rows}

## Authored edge references are independent of carrier descriptor chains.
## Side 1 = south, side 2 = east. Reuse donor words, not geometry or art.
static func _borrowed_wall_payload(doc:Dictionary,source:Dictionary,bytes:PackedByteArray,materials:Array)->Dictionary:
	var refs:Variant=doc.get("wall_tiles",[])
	if not refs is Array or refs.size()>2*source.width*source.height:return fail("Invalid wall reference collection.")
	var required:Dictionary={}
	for y in source.height:
		for x in source.width:
			if bytes.decode_u16(source.grid+2*(y*source.width+x))==0:continue
			for side in [1,2]:
				if Records.edge(bytes,source.width,source.height,x,y,side==2):required[Vector3i(x,y,side)]=true
	var rows:Array=[]
	var seen:Dictionary={}
	var donors:Dictionary={}
	var inventories:Dictionary={}
	var ids:Dictionary={}
	var floor_proofs:Dictionary={}
	for floor in doc.get("borrowed_tiles",[]):
		floor_proofs[Vector2i(floor.x,floor.y)]=floor
	var suppressed_sources:Dictionary={}
	for row in refs:
		if not row is Dictionary or row.size()!=6+int(row.has("suppressed")) or (row.has("suppressed") and (not row.suppressed is bool or row.suppressed!=true or row.get("side")!=2 or int(doc.target_area)!=200)) or not row.has_all(["x","y","side","area","offset","source_sha256"]) or not integer(row.x,1,source.width-2) or not integer(row.y,1,source.height-2) or not integer(row.side,1,2) or not integer(row.area,0,199) or (int(row.area)==int(source.area) and int(doc.target_area)!=200) or not integer(row.offset,0,MAX_MAP_BYTES-4) or not row.source_sha256 is String:return fail("Invalid wall reference.")
		var pos:=Vector3i(row.x,row.y,row.side)
		if seen.has(pos) or not required.has(pos):return fail("Wall material must cover one unique real descending edge.")
		seen[pos]=true
		var area:=int(row.area)
		if not donors.has(area):
			var donor:=read_original(source.media_root,area)
			if not donor.ok:return donor
			donors[area]=donor
			var inventory:Dictionary={}
			for ref in preload("res://asset_inventory.gd").build(donor):
				if ref.category==2:inventory[ref.offset]=ref.word
			inventories[area]=inventory
		var donor:Dictionary=donors[area]
		var word:int=inventories[area].get(int(row.offset),0)
		if donor.source_sha256!=row.source_sha256:return fail("Wall source fingerprint differs.")
		var suppressed:bool=row.get("suppressed",false)==true
		if suppressed:
			if not suppressed_sources.has(area):
				var witnesses:Dictionary={}
				for sy in range(1,donor.height-1):
					for sx in range(1,donor.width-1):
						var east_offset:=Records.wall_offset(donor,sx,sy,true,true)
						if east_offset<0 or donor.bundle.decode_u32(east_offset)!=0:continue
						if not witnesses.has(east_offset):witnesses[east_offset]=[]
						witnesses[east_offset].append(Vector2i(sx,sy))
				suppressed_sources[area]=witnesses
			var floor:Dictionary=floor_proofs.get(Vector2i(pos.x,pos.y),{})
			if floor.get("area",-1)!=area or floor.has("orientation") or floor.has("join") or floor.has("blend"):return fail("Suppressed east edge needs the corresponding untransformed original floor.")
			var exact:=false
			for orig:Vector2i in suppressed_sources[area].get(int(row.offset),[]):
				var src_index:int=orig.y*donor.width+orig.x
				var dst_index:int=pos.y*source.width+pos.x
				var tile:int=donor.bundle.decode_u16(donor.grid+2*src_index)
				if int(floor.offset)!=int(donor.tiles)+4*tile:continue
				var source_east:bool=donor.bundle.decode_u16(donor.grid+2*(src_index+1))!=0
				var target_east:bool=bytes.decode_u16(source.grid+2*(dst_index+1))!=0
				if source_east!=target_east:continue
				var z:int=bytes.decode_s8(48+4*dst_index)-donor.bundle.decode_s8(48+4*src_index)
				var same:=true
				for i in 8:
					if bytes.decode_s8(48+4*dst_index+i)!=donor.bundle.decode_s8(48+4*src_index+i)+z:same=false;break
				if same:exact=true;break
			if not exact:return fail("Suppressed east edge does not match original floor and corner geometry.")
		elif not inventories[area].has(int(row.offset)) or not Borrow.validate(donor,word,true):return fail("Wall donor is not a verified resident native wall descriptor.")
		var key:=str(area)+":"+str(word) if not suppressed else str(area)+":suppressed:"+str(int(row.offset))
		if not ids.has(key):
			var id:=Borrow.id_for(int(source.target_area),materials.size())
			if id<1:return fail("Combined borrowed material budget exceeded.")
			ids[key]=id
			materials.append({"id":id,"area":area,"offset":int(row.offset),"category":11 if suppressed else 2,"word":word,"source_sha256":str(row.source_sha256)})
		rows.append({"x":pos.x,"y":pos.y,"side":pos.z,"id":ids[key]})
	rows.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and (a.x<b.x or (a.x==b.x and a.side<b.side))))
	return {"ok":true,"rows":rows,"missing":required.size()-seen.size()}

static func paint_wall_edges(doc:Dictionary,source:Dictionary,points:Array[Vector2i],side:int,donor:Dictionary,offset:int)->Dictionary:
	var candidate:=doc.duplicate(true)
	var refs:Dictionary={}
	for row in candidate.get("wall_tiles",[]):refs[Vector3i(row.x,row.y,row.side)]=row
	for pos in points:
		refs[Vector3i(pos.x,pos.y,side)]={"x":pos.x,"y":pos.y,"side":side,"area":donor.area,"offset":offset,"source_sha256":donor.source_sha256}
	candidate.wall_tiles=refs.values()
	var result:=materialize(candidate,source)
	return {"ok":true,"document":Blank.canonical(candidate),"bundle":result.bundle} if result.ok else result

## A blank borrowed floor uses a verified local floor-only chain for geometry.
## The native draw hook consumes the independently verified donor ordering flags.
static func blank_floor_anchor(source:Dictionary,donor:Dictionary,offset:int,custom_carrier:bool=false)->int:
	if not donor.get("ok",false) or (int(donor.area)==int(source.area) and not custom_carrier) or (offset-int(donor.tiles))%4!=0 or not Paint.inventory(donor).has(int((offset-int(donor.tiles))/4)):return -1
	var word:=int(donor.bundle.decode_u32(offset))
	if not Borrow.validate(donor,word,true):return -1
	var known:=Paint.inventory(source)
	var ids:=known.keys()
	ids.sort()
	for tile in ids:
		if int(known[tile])&1 and (source.bundle.decode_u32(source.tiles+4*int(tile))&Paint.ORDER_MASK)==(word&Paint.ORDER_MASK):return int(tile)
	# A donor ordering class absent from the carrier still uses a qualified
	# floor-only native geometry chain; its ordering flags travel with the donor.
	for tile in ids:
		if int(known[tile])&1:return int(tile)
	return -1

static func paint_borrowed_tiles(doc:Dictionary,source:Dictionary,points:Array[Vector2i],donor:Dictionary,offset:int,orientation:int=-1)->Dictionary:
	if orientation < -1 or orientation>7 or (orientation>=0 and (int(doc.version)<7 or int(doc.target_area)!=200)):return fail("UV transforms require custom AREA200.")
	if int(doc.version)>=7:
		var anchor:=blank_floor_anchor(source,donor,offset,int(doc.target_area)==200)
		if anchor<0:return fail("No verified floor-only carrier geometry or resident donor material.")
		var candidate:=doc.duplicate(true)
		var painted:=Blank.paint(candidate,source,points,anchor,false)
		if not painted.ok:return painted
		candidate=painted.document
		var refs:Dictionary={}
		for row in doc.get("borrowed_tiles",[]):refs[Vector2i(row.x,row.y)]=row
		var changed:=0
		var size:=Blank.dimensions(doc,source)
		for pos in points:
			if pos.x<1 or pos.y<1 or pos.x>=size.x-1 or pos.y>=size.y-1:continue
			var ref:Dictionary={"x":pos.x,"y":pos.y,"area":int(donor.area),"offset":offset,"source_sha256":str(donor.source_sha256)}
			if orientation>=0:ref.orientation=orientation
			if refs.get(pos,{})!=ref:changed+=1
			refs[pos]=ref
		if refs.is_empty():return {"ok":true,"document":doc,"bundle":materialize(doc,source).bundle,"changed":0,"skipped":painted.skipped}
		candidate.version=11 if candidate.has("interactions") else (10 if candidate.has("zone_settings") else (9 if candidate.has("elevations") else 8))
		candidate.borrowed_tiles=refs.values()
		var checked:=materialize(candidate,source)
		return {"ok":true,"document":canonical(candidate),"bundle":checked.bundle,"changed":changed,"skipped":painted.skipped} if checked.ok else checked
	var start:=materialize(doc,source)
	if not start.ok:return start
	if not donor.get("ok",false) or (offset-int(donor.tiles))%4!=0 or not Paint.inventory(donor).has(int((offset-int(donor.tiles))/4)):
		return fail("Select a verified original terrain tile.")
	var candidate:=doc.duplicate(true)
	var rows:Dictionary={}
	for row in candidate.get("borrowed_tiles",[]):rows[Vector2i(row.x,row.y)]=row
	var local:Dictionary={}
	for row in candidate.get("tiles",[]):local[Vector2i(row.x,row.y)]=row
	var changed:=0
	var skipped:=0
	for pos:Vector2i in points:
		if pos.x<1 or pos.y<1 or pos.x>=source.width-1 or pos.y>=source.height-1 or source.bundle.decode_u16(source.grid+2*(pos.y*source.width+pos.x))==0:
			skipped+=1
			continue
		var row:Dictionary={"x":pos.x,"y":pos.y,"area":int(donor.area),"offset":offset,"source_sha256":str(donor.source_sha256)}
		if rows.get(pos,{})==row:continue
		rows[pos]=row
		local.erase(pos)
		changed+=1
	candidate.tiles=local.values()
	candidate.borrowed_tiles=rows.values()
	normalize_schema(candidate)
	var checked:=materialize(candidate,source)
	return {"ok":true,"document":canonical(candidate),"bundle":checked.bundle,"changed":changed,"skipped":skipped} if checked.ok else checked

static func _actor_payload(doc:Dictionary,source:Dictionary,map_bytes:PackedByteArray)->Dictionary:
	if not doc.has("actors") or (doc.actors is Array and doc.actors.is_empty()): return {"ok":true,"setup":PackedByteArray(),"actors":[]}
	if int(source.area)<0 or int(source.area)>=200 or int(doc.version) not in [2,3,4,5,6] or not doc.actors is Array or doc.actors.size()>128:
		return fail("Actor placement is not supported for this replacement slot or schema.")
	var program:=Program.inspect(source)
	var inventory:Dictionary=program.get("setup_inventory",{})
	var qualified:=int(source.area) in [0,9,23]
	# For standalone editing use the fully scanned source stream. Only the previously
	# qualified native slots may publish setup bytes to the runtime.
	var setup:PackedByteArray=program.get("setup_bytes" if qualified else "preview_bytes",PackedByteArray())
	if not program.get("ok",false) or not inventory.get("ok",false) or setup.is_empty(): return fail("Original setup stream is unresolved.")
	var known:Dictionary={}
	for row in inventory.records:
		if row.type in [1,9]: known[int(row.source_address)-int(program.setup)]=row
	var seen:Dictionary={}
	for edit in doc.actors:
		if not edit is Dictionary or edit.size()!=3 or not edit.has_all(["offset","x2","y2"]):
			return fail("Invalid actor position record.")
		if not integer(edit.offset,0,setup.size()-1) or not known.has(int(edit.offset)) or seen.has(int(edit.offset)):
			return fail("Actor must refer to a unique original no-route or searchable record.")
		seen[int(edit.offset)]=true
		if not integer(edit.x2,2,2*(source.width-2)) or not integer(edit.y2,2,2*(source.height-2)):
			return fail("Actor position outside interior native cells.")
		# All destination cells touched by the half-cell placement must be open
		# rendered native floors, including authored collision changes.
		for y in range(int(edit.y2)/2,(int(edit.y2)+1)/2+1):
			for x in range(int(edit.x2)/2,(int(edit.x2)+1)/2+1):
				var i:int=y*source.width+x
				if map_bytes[source.code+i]!=0 or map_bytes.decode_u16(source.grid+2*i)==0:
					return fail("Actor destination is not an open rendered floor.")
	return {"ok":true,"setup":setup if qualified else PackedByteArray(),"actors":doc.actors,"editor_only_actors":not qualified}

## V5 changes only destinations of source-owned native link rows; marker cells,
## match precedence, conditional flags and entry request/transition semantics
## remain native. New geometry/trigger creation is a later boundary.
static func exit_rows(source:Dictionary)->Array[Dictionary]:
	var out:Array[Dictionary]=[]
	var program:=Program.inspect(source)
	if not program.get("ok",false):return out
	for row:Dictionary in program.exits:
		var trigger_cells:Array[Vector2i]=[]
		for i in row.span:
			trigger_cells.append(Vector2i(row.x+(i if row.mode==0 else 0),row.y+(i if row.mode!=0 else 0)))
		if row.key!=0xffff:
			out.append({"row":row.id,"choice":-1,"area":row.key,"x2":(int(row.entry_x)>>7)&511,"y2":(int(row.entry_y)>>7)&511,"facing":int(row.facing)&15,"entry_type":row.facing,"address":row.source_address,"cells":trigger_cells,"condition":"Unconditional"})
		else:
			for branch:Dictionary in row.choices:
				out.append({"row":row.id,"choice":branch.id,"area":branch.area,"x2":(int(branch.entry_x)>>7)&511,"y2":(int(branch.entry_y)>>7)&511,"facing":int(branch.facing)&15,"entry_type":branch.facing,"address":branch.source_address,"cells":trigger_cells,"condition":"Fallback (no flags matched)" if branch.fallback else "First matching scene flag %d:%d"%[branch.flag_row,branch.flag_bit]})
	return out

static func exit_destination(bundle:PackedByteArray,x2:int,y2:int)->bool:
	var parsed:=parse_bundle(bundle)
	if not parsed.ok or x2<2 or y2<2 or x2>2*(parsed.width-2) or y2>2*(parsed.height-2):return false
	# Keep the half-cell footprint entirely on rendered open floor. Reach and
	# conditional setup are independently checked after native entry.
	for y in range(y2/2,(y2+1)/2+1):
		for x in range(x2/2,(x2+1)/2+1):
			var cell_id:int=y*parsed.width+x
			if bundle[parsed.code+cell_id]!=0 or bundle.decode_u16(parsed.grid+2*cell_id)==0:return false
	return true

## Original thresholds are not generic spawn cells. A reference to the
## exact original unconditional gate row admits only its own tuple and
## a rendered, outward-facing C0 footprint backed by native source.
static func source_gate_row(media:String,link:Dictionary)->Dictionary:
	var gate:Dictionary=link.get("gate",{})
	var provenance:Dictionary=gate.get("source_exit",{})
	if provenance.is_empty():return {"ok":false}
	var source:=read_original(media,int(provenance.area))
	if not source.ok or source.source_sha256!=provenance.source_sha256:return {"ok":false}
	var program:=Program.inspect(source)
	if not program.ok:return {"ok":false}
	var target:=int(provenance.area) if int(link.area)==Blank.CUSTOM_SLOT else int(link.area)
	for row in program.get("exits",[]):
		if int(row.id)!=int(provenance.row) or int(row.mode) not in [0,1] or int(row.span)!=int(gate.get("span",2)):continue
		if int(row.key)!=0xffff:
			if link.has("condition") or not link.get("branches",[]).is_empty():return {"ok":false}
			if int(row.key)==target and int(row.get("entry_x",-1))==int(link.x2)*128 and int(row.get("entry_y",-1))==int(link.y2)*128 and int(row.facing)==int(link.facing):return {"ok":true,"source":source,"row":row}
			return {"ok":false}
		var choices:Array=row.get("choices",[])
		if choices.size()<2 or choices.size()>9:return {"ok":false}
		if link.has("condition"):
			for c:Dictionary in choices:
				if not c.fallback and int(link.condition)==((int(c.flag_row)<<8)|int(c.flag_bit)) and source_choice_matches(c,link,int(provenance.area)):return {"ok":true,"source":source,"row":row}
			return {"ok":false}
		var branches:Array=link.get("branches",[])
		if branches.size()!=choices.size()-1 or not source_choice_matches(choices.back(),link,int(provenance.area)):return {"ok":false}
		for i in branches.size():
			var c:Dictionary=choices[i];var branch:Dictionary=branches[i]
			if int(branch.condition)!=((int(c.flag_row)<<8)|int(c.flag_bit)) or not source_choice_matches(c,branch,int(provenance.area)):return {"ok":false}
		return {"ok":true,"source":source,"row":row}
	return {"ok":false}

static func source_choice_matches(choice:Dictionary,link:Dictionary,source_area:int)->bool:
	var area:=source_area if int(link.area)==Blank.CUSTOM_SLOT else int(link.area)
	return int(choice.area)==area and int(choice.entry_x)==int(link.x2)*128 and int(choice.entry_y)==int(link.y2)*128 and int(choice.facing)==int(link.facing)

static func exact_source_gate_geometry(bundle:PackedByteArray,link:Dictionary,proof:Dictionary)->bool:
	if not proof.ok:return false
	var row:Dictionary=proof.row;var gate:Dictionary=link.gate
	var pos:=Vector2i(link.x,link.y);var anchor:=Vector2i(row.x,row.y)
	var step:=Vector2i.DOWN if int(row.mode)==1 else Vector2i.RIGHT
	var delta:=Blank.gate_delta(int(gate.side))
	if step.x*delta.x+step.y*delta.y!=0:return false
	var in_group:=false
	for i in int(row.span):
		if pos==anchor+i*step:in_group=true
	if not in_group:return false
	var parsed:=parse_bundle(bundle)
	if not parsed.ok:return false
	var draft:Dictionary=parsed.duplicate();draft.bundle=bundle
	for p in [pos,pos+delta]:
		var src:=cell(proof.source,p.x,p.y);var dst:=cell(draft,p.x,p.y)
		if not src.ok or not dst.ok or not src.tile or not dst.tile or src.code!=dst.code or src.corners!=dst.corners:return false
		if src.code!=(int(gate.code) if p==pos else 0xc0):return false
	return true

static func source_gate_arrival_reach(bundle:PackedByteArray,width:PackedByteArray,w:int,h:int,outward:Vector2i,facing:int,threshold:bool)->bool:
	if Blank.reach_zero(width,w,h,outward.x,outward.y):return true
	if not threshold or facing not in [1,3,5,7]:return false
	# Exact original narrow thresholds can require another cell along their
	# native arrival direction. Every intermediate half-step must be open.
	var direction:Vector2i=[Vector2i.UP,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.LEFT][facing/2]
	for step in [1,2]:
		var q:Vector2i=outward+int(step)*direction
		if not exit_destination(bundle,q.x,q.y):break
		if Blank.reach_zero(width,w,h,q.x,q.y):return true
	# Extended source threshold corridors are allowed only after the exact
	# source/draft path proof in original_exit_destination. Check all
	# intermediate half-footprints and require eventual ordinary reach.
	if exit_destination(bundle,outward.x,outward.y):return false
	var start:=outward-2*direction
	for step in range(1,7):
		var q:=start+step*direction
		if not threshold_chain_footprint(bundle,q):return false
		if exit_destination(bundle,q.x,q.y):return Blank.reach_zero(width,w,h,q.x,q.y)
	return false

static func original_exit_destination(media:String,link:Dictionary,bundle:PackedByteArray,external:bool=false)->bool:
	var provenance:Dictionary=link.get("gate",{}).get("source_exit",{})
	if provenance.is_empty():return exit_destination(bundle,int(link.x2),int(link.y2))
	var proof:=source_gate_row(media,link)
	if not proof.ok:return false
	if exit_destination(bundle,int(link.x2),int(link.y2)):return true
	var size:=parse_bundle(bundle)
	var x2:=int(link.x2);var y2:=int(link.y2)
	var facing:=int(link.facing)&7
	if not size.ok or facing<0 or facing>7 or (facing%2==0 and not external) or x2<2 or y2<2 or x2>2*(size.width-2) or y2>2*(size.height-2):return false
	for y in range(y2/2,(y2+1)/2+1):
		for x in range(x2/2,(x2+1)/2+1):
			var i:int=y*size.width+x
			if bundle[size.code+i]!=0xc0 or bundle.decode_u16(size.grid+2*i)==0:return false
	var directions:Array[Vector2i]=[Vector2i.UP,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.LEFT]
	if facing%2==1:
		var delta:Vector2i=directions[facing/2]
		if exit_destination(bundle,x2+2*delta.x,y2+2*delta.y):return true
		# Source-verified self entry can contain adjacent C0 threshold cells
		# before opening to a normal floor. Never extend this to arbitrary
		# authored or external cells or a source split/script/solid path.
		if external or int(link.area)!=Blank.CUSTOM_SLOT:return false
		return exact_source_threshold_chain(proof.source.bundle,bundle,Vector2i(x2,y2),facing)
	# Original external doors may arrive facing diagonally on C0. The exact
	# source tuple is already proved. Require at least one cardinal open escape.
	var escapes:=0
	for delta in directions:escapes+=int(exit_destination(bundle,x2+2*delta.x,y2+2*delta.y))
	return escapes>=1

static func _exit_payload(doc:Dictionary,source:Dictionary,map_bytes:PackedByteArray)->Dictionary:
	if not doc.has("exits") or (int(doc.version)==6 and doc.exits is Array and doc.exits.is_empty()):return {"ok":true,"exits":[]}
	if source.area not in [0,9,23] or not doc.exits is Array or doc.exits.size()>128 or doc.exits.is_empty():return fail("Exit edits require a nonempty source-indexed V5 list in AREA000/009/023.")
	var known:Dictionary={}
	for row:Dictionary in exit_rows(source):known[Vector2i(row.row,row.choice)]=row
	var seen:Dictionary={}
	var destinations:Dictionary={source.area:map_bytes}
	for edit in doc.exits:
		if not edit is Dictionary or edit.size()!=6 or not edit.has_all(["row","choice","area","x2","y2","facing"]):return fail("Invalid exit destination record.")
		if not integer(edit.row,0,255) or not integer(edit.choice,-1,255) or not integer(edit.area,0,199) or int(edit.area) not in [0,9,23] or not integer(edit.x2,2,509) or not integer(edit.y2,2,509) or not integer(edit.facing,0,7):return fail("Exit destination must be a half-cell in a qualified area, with standard facing.")
		var id:=Vector2i(edit.row,edit.choice)
		if not known.has(id) or seen.has(id):return fail("Exit must refer to a unique original link row and branch.")
		seen[id]=true
		var original:Dictionary=known[id]
		if int(original.entry_type)&0xf0 or int(original.facing)>7 or original.cells.is_empty():return fail("Special native entry mode or invalid trigger is read-only.")
		for cell_pos:Vector2i in original.cells:
			var original_cell:=cell(source,cell_pos.x,cell_pos.y)
			if not original_cell.ok or (int(original_cell.code)&0xf0)!=0xa0:return fail("Original link trigger is not an audited exit cell.")
		if not destinations.has(int(edit.area)):
			var target:=read_original(source.media_root,int(edit.area))
			if not target.ok:return target
			destinations[int(edit.area)]=target.bundle
		if not exit_destination(destinations[int(edit.area)],int(edit.x2),int(edit.y2)):return fail("Exit destination is not an interior open rendered floor.")
	return {"ok":true,"exits":doc.exits}

static func normalize_schema(doc:Dictionary)->void:
	if int(doc.version)>=7:
		if doc.has("zone_settings") or doc.has("interactions"):
			if doc.get("borrowed_tiles",[]).is_empty():doc.erase("borrowed_tiles")
			if doc.get("elevations",[]).is_empty():doc.erase("elevations")
			doc.version=11 if doc.has("interactions") else 10
			return
		if not doc.get("elevations",[]).is_empty():
			if doc.get("borrowed_tiles",[]).is_empty():doc.erase("borrowed_tiles")
			doc.version=9
			return
		if doc.get("borrowed_tiles",[]).is_empty():
			doc.erase("borrowed_tiles")
			doc.version=7
		else:doc.version=8
		return
	# Highest semantic feature owns the schema; removing a feature never erases
	# unrelated terrain, objects, actors or edited links.
	var keys:=["actors","composites","tiles","exits","borrowed_tiles"]
	var version:=1
	for i in keys.size():
		if not doc.get(keys[i],[]).is_empty():version=i+2
	for i in keys.size():
		if i<version-1:
			if not doc.has(keys[i]):doc[keys[i]]=[]
		else:doc.erase(keys[i])
	doc.version=version

static func edit_exit(doc:Dictionary,source:Dictionary,row:int,choice:int,area:int,x2:int,y2:int,facing:int,restore:bool=false)->Dictionary:
	if int(doc.version)>=7:return fail("This operation is not yet supported on blank drafts.")
	var original:Dictionary={}
	for item:Dictionary in exit_rows(source):
		if item.row==row and item.choice==choice:original=item;break
	if original.is_empty():return fail("Select an original exit row and branch.")
	var candidate:=doc.duplicate(true)
	var edits:Array=candidate.get("exits",[])
	edits=edits.filter(func(e):return int(e.row)!=row or int(e.choice)!=choice)
	if not restore and (area!=original.area or x2!=original.x2 or y2!=original.y2 or facing!=original.facing):
		edits.append({"row":row,"choice":choice,"area":area,"x2":x2,"y2":y2,"facing":facing})
	candidate.exits=edits
	normalize_schema(candidate)
	var validated:=materialize(candidate,source)
	return {"ok":true,"document":canonical(candidate),"bundle":validated.bundle} if validated.ok else validated

static func move_actor(doc:Dictionary,source:Dictionary,offset:int,x2:int,y2:int)->Dictionary:
	if int(doc.version)>=7:return fail("This operation is not yet supported on blank drafts.")
	var candidate:Dictionary=doc.duplicate(true)
	candidate.version=6 if candidate.has("borrowed_tiles") else (5 if candidate.has("exits") else (4 if candidate.has("tiles") else (3 if candidate.has("composites") else 2)))
	if not candidate.has("actors"): candidate["actors"]=[]
	candidate.actors=candidate.actors.filter(func(row):return int(row.offset)!=offset)
	var program:=Program.inspect(source)
	for row in program.get("setup_inventory",{}).get("records",[]):
		if int(row.source_address)-int(program.setup)==offset and row.type in [1,9]:
			if int(row.x*2)!=x2 or int(row.y*2)!=y2:
				candidate.actors.append({"offset":offset,"x2":x2,"y2":y2})
			normalize_schema(candidate)
			var validated:=materialize(candidate,source)
			return {"ok":true,"document":canonical(candidate),"bundle":validated.bundle} if validated.ok else validated
	return fail("Select a source-proven editable setup record.")


## New custom placements retain only a verified native setup-record identity.
## Their exact source conditions are read-only; execution and sprites are not fabricated.
static func resolve_blank_actor_refs(doc:Dictionary,source:Dictionary,layout:Dictionary,bundle:PackedByteArray)->Dictionary:
	var origins:Dictionary={};var rows:Array[Dictionary]=[]
	for ref:Dictionary in doc.get("source_actor_refs",[]):
		var id:=int(ref.area)
		if not origins.has(id):
			var donor:=read_original(source.media_root,id)
			if not donor.ok:return donor
			var program:=Program.inspect(donor)
			if not program.get("ok",false) or not program.get("setup_inventory",{}).get("ok",false) or program.get("preview_bytes",PackedByteArray()).is_empty():return fail("Original actor setup stream is unresolved.")
			var records:Dictionary={}
			for r:Dictionary in program.setup_inventory.records:
				if int(r.type) in [1,9] and r.has_all(["x","y","source_address"]):records[int(r.source_address)-int(program.setup)]=r
			origins[id]={"hash":donor.source_sha256,"records":records}
		var origin:Dictionary=origins[id]
		if origin.hash!=ref.source_sha256 or not origin.records.has(int(ref.offset)):return fail("Source actor hash, setup record or supported type does not match.")
		for y in range(int(ref.y2)/2,(int(ref.y2)+1)/2+1):
			for x in range(int(ref.x2)/2,(int(ref.x2)+1)/2+1):
				var i:=y*int(layout.width)+x
				if int(bundle[int(layout.code)+i])!=0 or int(bundle.decode_u16(int(layout.grid)+2*i))==0:return fail("Source actor destination is not an open rendered authored floor.")
		var row:Dictionary=ref.duplicate(true);var record:Dictionary=origin.records[int(ref.offset)]
		row.type=record.type;row.facing=record.get("facing",-1);row.scene_record=record.get("scene_record",-1);row.conditions=record.get("conditions",[]);rows.append(row)
	return {"ok":true,"rows":rows}

static func edit_blank_actor_ref(doc:Dictionary,source:Dictionary,area:int,offset:int,x2:int,y2:int,index:int=-1)->Dictionary:
	if int(doc.version)<7 or int(doc.target_area)!=Blank.CUSTOM_SLOT:return fail("Open a custom AREA200 draft first.")
	var donor:=read_original(source.media_root,area)
	if not donor.ok:return donor
	var candidate:=doc.duplicate(true);var refs:Array=candidate.get("source_actor_refs",[])
	if index<-1 or index>=refs.size():return fail("Select an existing source actor placement.")
	var row:Dictionary={"area":area,"offset":offset,"source_sha256":donor.source_sha256,"x2":x2,"y2":y2}
	if index<0:refs.append(row)
	else:refs[index]=row
	candidate.source_actor_refs=refs
	var checked:=materialize(candidate,source)
	return {"ok":true,"document":canonical(candidate),"bundle":checked.bundle} if checked.ok else checked

static func remove_blank_actor_ref(doc:Dictionary,source:Dictionary,index:int)->Dictionary:
	var candidate:=doc.duplicate(true);var refs:Array=candidate.get("source_actor_refs",[])
	if index<0 or index>=refs.size():return fail("Select an existing source actor placement.")
	refs.remove_at(index)
	if refs.is_empty():candidate.erase("source_actor_refs")
	else:candidate.source_actor_refs=refs
	var checked:=materialize(candidate,source)
	return {"ok":true,"document":canonical(candidate),"bundle":checked.bundle} if checked.ok else checked

static func compose_archive(doc:Dictionary,source:Dictionary)->Dictionary:
	# In-memory prototype for a same-size data-only override. Original executable
	# overlay, graphics, sound and TOC records remain exactly the user's bytes.
	# Never save this materialization as the shared mod document.
	var merged:=materialize(doc,source)
	if not merged.ok: return merged
	if merged.get("editor_only_actors",false) or not merged.actors.is_empty() or not merged.exits.is_empty() or not merged.borrowed_floors.is_empty(): return fail("Actor, exit and borrowed floor edits use native interpretation, not raw archive composition.")
	var entry:Dictionary=source.entries[source.map_entry]
	if merged.bundle.size()!=entry.size:
		return fail("Variable-size map materialization requires audited loader support.")
	var result:PackedByteArray=source.archive.duplicate()
	for i in merged.bundle.size():
		result[entry.offset+i]=merged.bundle[i]
	return {"ok":true,"archive":result,"bundle":merged.bundle}
static func place_composite(doc:Dictionary,source:Dictionary,template:Dictionary,x:int,y:int)->Dictionary:
	return place_composite_stroke(doc,source,template,[Vector2i(x,y)],false)

## Apply the entire brush transaction, or keep the original document unchanged.
## The native compiler remains authoritative for geometry, references and budgets.
static func place_composite_stroke(doc:Dictionary,source:Dictionary,template:Dictionary,points:Array[Vector2i],skip_existing:bool=true)->Dictionary:
	if points.is_empty():return fail("Select a composite placement cell.")
	var candidate:=doc.duplicate(true)
	if int(doc.version)<7:
		candidate.version=6 if candidate.has("borrowed_tiles") else (5 if candidate.has("exits") else (4 if candidate.has("tiles") else 3))
		if not candidate.has("actors"):candidate.actors=[]
		if not candidate.has("composites"):candidate.composites=[]
	var anchors:Dictionary={}
	if skip_existing:
		for row in candidate.composites:anchors[Vector2i(int(row.x),int(row.y))]=true
	var changed:=0
	for p:Vector2i in points:
		if anchors.has(p):continue
		candidate.composites.append({"x":p.x,"y":p.y,"template":template.duplicate(true)})
		anchors[p]=true
		changed+=1
	if changed==0:return {"ok":true,"document":doc,"changed":0,"skipped":points.size()}
	var compiled:=materialize(candidate,source)
	if not compiled.ok:return compiled
	if int(doc.version)>=7 and not doc.get("artistic_override",false) and not doc.spawn.is_empty():
		var x2:=int(doc.spawn.x2)
		var y2:=int(doc.spawn.y2)
		if not Blank.reach_zero(compiled.width_table,compiled.bundle[0],compiled.bundle[1],x2,y2) or not Blank.reach_zero(compiled.width_table,compiled.bundle[0],compiled.bundle[1],x2+2,y2):
			return fail("The brush blocks an ONLINE spawn position.")
	return {"ok":true,"document":canonical(candidate),"bundle":compiled.bundle,"changed":changed,"skipped":points.size()-changed}

## Native Area_TestCondition: 20 rows of 64 bits in SaveData.
static func valid_composite_condition(value:Variant)->bool:
	return preload("res://scene_records.gd").valid_authored_condition(value)

static func set_composite_condition(doc:Dictionary,source:Dictionary,index:int,tag:int)->Dictionary:
	if not doc.has("composites") or index<0 or index>=doc.composites.size() or not valid_composite_condition(tag):return fail("Select a placement and valid native scene flag.")
	var candidate:=doc.duplicate(true)
	if tag==0x4001:candidate.composites[index].erase("condition")
	else:candidate.composites[index].condition=tag
	var result:=materialize(candidate,source)
	return {"ok":true,"document":canonical(candidate),"bundle":result.bundle} if result.ok else result

static func edit_composite(doc:Dictionary,source:Dictionary,index:int,x:int,y:int,remove:bool=false)->Dictionary:
	if not doc.has("composites") or index<0 or index>=doc.composites.size():return fail("Select a placed composite.")
	var candidate:=doc.duplicate(true)
	if remove:
		candidate.composites.remove_at(index)
		normalize_schema(candidate)
	else:
		candidate.composites[index].x=x
		candidate.composites[index].y=y
	var checked:=materialize(candidate,source)
	return {"ok":true,"document":canonical(candidate),"bundle":checked.bundle} if checked.ok else checked

static func paint_tiles(doc:Dictionary,source:Dictionary,points:Array[Vector2i],tile:int,restore:bool=false)->Dictionary:
	if int(doc.version)>=7:
		var result:=Blank.paint(doc,source,points,tile,restore)
		if not result.ok:return result
		var merged:=materialize(result.document,source)
		if not merged.ok:return merged
		result.bundle=merged.bundle
		return result
	var start:=materialize(doc,source)
	if not start.ok:return start
	var current:PackedByteArray=start.bundle
	var candidate:=doc.duplicate(true)
	var known:=Paint.inventory(source)
	var rows:Dictionary={}
	for row in candidate.get("tiles",[]):rows[Vector2i(row.x,row.y)]=row
	var foreign:Dictionary={}
	for row in candidate.get("borrowed_tiles",[]):foreign[Vector2i(row.x,row.y)]=row
	var changed:=0
	var skipped:=0
	for pos:Vector2i in points:
		if pos.x<1 or pos.y<1 or pos.x>=source.width-1 or pos.y>=source.height-1:
			skipped+=1
			continue
		var index:int=pos.y*source.width+pos.x
		var old:int=source.bundle.decode_u16(source.grid+2*index)
		var value:int=old if restore else tile
		if not Paint.compatible(source,current,pos.x,pos.y,value,known):
			skipped+=1
			continue
		if current.decode_u16(source.grid+2*index)==value and not foreign.has(pos):continue
		foreign.erase(pos)
		if value==old:rows.erase(pos)
		else:rows[pos]={"x":pos.x,"y":pos.y,"tile":value}
		changed+=1
	if changed==0:return {"ok":true,"document":doc,"bundle":current,"changed":0,"skipped":skipped}
	candidate.tiles=rows.values()
	candidate.borrowed_tiles=foreign.values()
	normalize_schema(candidate)
	var checked:=materialize(candidate,source)
	return {"ok":true,"document":canonical(candidate),"bundle":checked.bundle,"changed":changed,"skipped":skipped} if checked.ok else checked

## Manual painting of an original cap never replaces the destination's
## wall chain merely because the chosen source tile has a different chain.
## Compatible native edits retain the ordinary path; other visible caps
## become explicit editor-only visual references, preserving collision.
static func paint_exact_original(doc:Dictionary,source:Dictionary,points:Array[Vector2i],tile:int)->Dictionary:
	var start:=materialize(doc,source)
	if not start.ok:return start
	var known:=Paint.inventory(source)
	if not known.has(tile):return fail("Select a verified source tile.")
	var direct:Array[Vector2i]=[]
	var visual:Array[Vector2i]=[]
	for p in points:
		if Paint.compatible(source,start.bundle,p.x,p.y,tile,known):direct.append(p)
		elif p.x>0 and p.y>0 and p.x<source.width-1 and p.y<source.height-1 and source.bundle.decode_u16(source.grid+2*(p.y*source.width+p.x))!=0:visual.append(p)
	var result:=paint_tiles(doc,source,direct,tile)
	if not result.ok or visual.is_empty():return result
	var alternate:=paint_borrowed_tiles(result.document,source,visual,source,int(source.tiles)+4*tile)
	if not alternate.ok:return alternate
	alternate.changed+=result.changed
	alternate.skipped=points.size()-direct.size()-visual.size()
	alternate.manual_visual_count=visual.size()
	return alternate

static func canonical(doc: Dictionary) -> Dictionary:
	if int(doc.version)>=7:return Blank.canonical(doc)
	var copy: Dictionary = doc.duplicate(true)
	copy.edits.sort_custom(func(a,b): return a.y<b.y or (a.y==b.y and a.x<b.x))
	if copy.has("actors"):
		copy.actors.sort_custom(func(a,b): return int(a.offset)<int(b.offset))
		for actor in copy.actors:
			for key in ["offset","x2","y2"]: actor[key]=int(actor[key])
	# JSON numeric values parse as floats. Normalize all schema numbers to ints.
	if copy.has("composites"):
		for placement in copy.composites:
			placement.x=int(placement.x)
			placement.y=int(placement.y)
			if placement.has("condition"):placement.condition=int(placement.condition)
			var template:Dictionary=placement.template
			for key in ["version","width","height","anchor_x","anchor_y","facing","collision_width","collision_height"]:
				template[key]=int(template[key])
			template.elevation=float(template.elevation) if template.has("native_mesh") and float(template.elevation)!=floor(float(template.elevation)) else int(template.elevation)
			for piece in template.pieces:
				for key in ["area","offset","category","x","y"]:piece[key]=int(piece[key])
			if template.has("native_mesh"):
				for face in template.native_mesh:
					for key in face:face[key]=int(face[key])
	if copy.has("tiles"):
		copy.tiles.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
		for row in copy.tiles:
			for key in ["x","y","tile"]:row[key]=int(row[key])
	if copy.has("borrowed_tiles"):
		copy.borrowed_tiles.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
		for row in copy.borrowed_tiles:
			for key in ["x","y","area","offset"]:row[key]=int(row[key])
	if copy.has("exits"):
		copy.exits.sort_custom(func(a,b):return int(a.row)<int(b.row) or (int(a.row)==int(b.row) and int(a.choice)<int(b.choice)))
		for row in copy.exits:
			for key in ["row","choice","area","x2","y2","facing"]:row[key]=int(row[key])
	if copy.has("scene_hidden"):
		for i in copy.scene_hidden.size():copy.scene_hidden[i]=int(copy.scene_hidden[i])
		copy.scene_hidden.sort()
	copy.version=int(copy.version)
	copy.target_area=int(copy.target_area)
	copy.base_area=int(copy.base_area)
	for edit in copy.edits:
		edit.x=int(edit.x)
		edit.y=int(edit.y)
		for k in edit.corners.size():
			edit.corners[k]=int(edit.corners[k])
	return copy

static func edit_cell(doc: Dictionary, source: Dictionary, x: int, y: int, corners: Array) -> Dictionary:
	if int(doc.version)>=7:return fail("This operation is not yet supported on blank drafts.")
	var candidate: Dictionary = doc.duplicate(true)
	var was_solid:=false
	for e in candidate.edits:
		if int(e.x)==x and int(e.y)==y: was_solid=e.get("solid",false)
	candidate.edits = candidate.edits.filter(func(e): return int(e.x)!=x or int(e.y)!=y)
	var original := cell(source,x,y)
	if not original.ok:
		return original
	if corners!=original.corners or was_solid:
		var edit:Dictionary={"x":x,"y":y,"corners":corners.duplicate()}
		if was_solid: edit["solid"]=true
		candidate.edits.append(edit)
	var validated := materialize(candidate,source)
	return {"ok":true,"document":canonical(candidate),"bundle":validated.bundle} if validated.ok else validated

static func region_cells(a:Vector2i,b:Vector2i,mode:int,radius:int,width:int,height:int)->Array[Vector2i]:
	var points:Array[Vector2i]=[]
	if mode==0:
		for y in range(maxi(1,b.y-radius),mini(height-2,b.y+radius)+1):
			for x in range(maxi(1,b.x-radius),mini(width-2,b.x+radius)+1):
				points.append(Vector2i(x,y))
	elif mode==1:
		for y in range(maxi(1,mini(a.y,b.y)),mini(height-2,maxi(a.y,b.y))+1):
			for x in range(maxi(1,mini(a.x,b.x)),mini(width-2,maxi(a.x,b.x))+1):
				points.append(Vector2i(x,y))
	elif mode==2:
		# Integer Bresenham, independent of the viewport projection.
		var p:=a
		var dx:=absi(b.x-a.x)
		var dy:=-absi(b.y-a.y)
		var sx:=1 if a.x<b.x else -1
		var sy:=1 if a.y<b.y else -1
		var err:=dx+dy
		while true:
			if p.x>0 and p.y>0 and p.x<width-1 and p.y<height-1: points.append(p)
			if p==b: break
			var e2:=2*err
			if e2>=dy:
				err+=dy
				p.x+=sx
			if e2<=dx:
				err+=dx
				p.y+=sy
	return points

static func edit_region(doc:Dictionary,source:Dictionary,points:Array[Vector2i],corners:Array,restore:bool=false)->Dictionary:
	if int(doc.version)>=7:
		var changed:=Blank.edit_heights(doc,source,points,corners,restore)
		if not changed.ok:return changed
		var merged:=materialize(changed.document,source)
		if not merged.ok:return merged
		changed.bundle=merged.bundle
		return changed
	# Materialize once, not once per selected cell. Preserve authored solidity
	# and each cell's individual original heights when restoring a region.
	if not materialize(doc,source).ok: return fail("Invalid starting document.")
	if not restore:
		if corners.size()!=4: return fail("Expected four signed corner heights.")
		for value in corners:
			if not integer(value,-128,127): return fail("Corner height outside signed byte range.")
	var candidate:Dictionary=doc.duplicate(true)
	var edits:Dictionary={}
	for row in candidate.edits: edits[Vector2i(int(row.x),int(row.y))]=row
	for p in points:
		if p.x<=0 or p.y<=0 or p.x>=source.width-1 or p.y>=source.height-1:
			return fail("Selection includes a non-editable border cell.")
		var original:=cell(source,p.x,p.y)
		var values:Array=original.corners if restore else corners
		var solid:bool=edits.get(p,{}).get("solid",false)
		if values==original.corners and not solid:
			edits.erase(p)
		else:
			var row:Dictionary={"x":p.x,"y":p.y,"corners":values.duplicate()}
			if solid: row["solid"]=true
			edits[p]=row
	candidate.edits=edits.values()
	var validated:=materialize(candidate,source)
	return {"ok":true,"document":canonical(candidate),"bundle":validated.bundle} if validated.ok else validated


static func edit_welded_region(doc:Dictionary,source:Dictionary,points:Array[Vector2i],corners:Array,restore:bool=false)->Dictionary:
	if int(doc.version)>=7:return edit_region(doc,source,points,corners,restore)
	# Area_HeightSample confirms shared corner identity: E (1,3)->(0,2),
	# S (2,3)->(0,1), and four-cell diagonal. Retain original height
	# discontinuities: only equal source corner heights belong to a seam.
	var previous:=materialize(doc,source)
	if not previous.ok:return previous
	if not restore:
		if corners.size()!=4:return fail("Expected four signed corner heights.")
		for value in corners:
			if not integer(value,-128,127):return fail("Corner height outside signed byte range.")
	var requested:Dictionary={}
	for p in points:
		if p.x<=0 or p.y<=0 or p.x>=source.width-1 or p.y>=source.height-1:return fail("Selection includes a non-editable border cell.")
		var original:=cell(source,p.x,p.y)
		if original.tile==0:return fail("Welded height editing needs rendered terrain cells.")
		var values:Array=original.corners if restore else corners
		for k in 4:
			var vertex:=Vector3i(p.x+(k&1),p.y+(k>>1),int(original.corners[k]))
			var value:=int(values[k])
			if requested.has(vertex) and int(requested[vertex])!=value:
				return fail("Selected cells request conflicting heights at a shared corner. Use matching region heights or edit a single slope.")
			requested[vertex]=value
	var edits:Dictionary={}
	for row in doc.edits: edits[Vector2i(int(row.x),int(row.y))]=row.duplicate(true)
	for vertex:Vector3i in requested:
		var desired:=int(requested[vertex])
		for cy in range(vertex.y-1,vertex.y+1):
			for cx in range(vertex.x-1,vertex.x+1):
				if cx<0 or cy<0 or cx>=source.width or cy>=source.height:continue
				var p:=Vector2i(cx,cy)
				var original:=cell(source,cx,cy)
				var k:int=(vertex.x-cx)+2*(vertex.y-cy)
				if original.tile==0 or int(original.corners[k])!=vertex.z:continue
				var row:Dictionary=edits.get(p,{"x":cx,"y":cy,"corners":original.corners.duplicate()})
				if int(row.corners[k])==desired:continue
				if cx==0 or cy==0 or cx==source.width-1 or cy==source.height-1:
					return fail("Welded change would alter a protected border. Choose interior terrain.")
				row.corners[k]=desired
				edits[p]=row
	var candidate:Dictionary=doc.duplicate(true)
	candidate.edits=[]
	for p:Vector2i in edits:
		var row:Dictionary=edits[p]
		var original:=cell(source,p.x,p.y)
		if row.get("solid",false) or row.corners!=original.corners:candidate.edits.append(row)
	var validated:=materialize(candidate,source)
	return {"ok":true,"document":canonical(candidate),"bundle":validated.bundle} if validated.ok else validated


static func set_solid(doc:Dictionary,source:Dictionary,x:int,y:int,solid:bool)->Dictionary:
	if int(doc.version)>=7:
		var result:=Blank.set_solid(doc,source,x,y,solid)
		if not result.ok:return result
		var merged:=materialize(result.document,source)
		if not merged.ok:return merged
		result.bundle=merged.bundle
		return result
	# AREA_CELL_OPEN (0x00) -> AREA_CELL_SOLID (0x10). Do not clear original
	# props, hazards, exits, actor footprints, split layers or script cells.
	var original:=cell(source,x,y)
	if not original.ok: return original
	if original.code!=0 or original.tile==0:
		return fail("Only original open, rendered floors support authored solidity.")
	var candidate:Dictionary=doc.duplicate(true)
	var corners:Array=original.corners.duplicate()
	for edit in candidate.edits:
		if int(edit.x)==x and int(edit.y)==y: corners=edit.corners.duplicate()
	candidate.edits=candidate.edits.filter(func(e):return int(e.x)!=x or int(e.y)!=y)
	if solid or corners!=original.corners:
		var edit:Dictionary={"x":x,"y":y,"corners":corners}
		if solid: edit["solid"]=true
		candidate.edits.append(edit)
	var validated:=materialize(candidate,source)
	return {"ok":true,"document":canonical(candidate),"bundle":validated.bundle} if validated.ok else validated
static func load_document(path: String, source: Dictionary) -> Dictionary:
	var f:= FileAccess.open(path,FileAccess.READ)
	if f==null or f.get_length()>4*1024*1024:
		return fail("Unable to read override document or size exceeds limit.")
	var parsed: Variant = JSON.parse_string(f.get_as_text())
	if not parsed is Dictionary:
		return fail("Not a reference-only AREA override.")
	var result:=materialize(parsed,source)
	if result.ok:
		result["document"]=canonical(parsed)
	return result

static func save_document(path: String, root: String, doc: Dictionary, source: Dictionary) -> Dictionary:
	var result := materialize(doc,source)
	if not result.ok:
		return result
	# Documents live only in a separate authoring folder. Never overwrite retail archives.
	var full := path.replace("\\","/").simplify_path()
	var media := root.replace("\\","/").simplify_path().trim_suffix("/")
	if full.to_lower().begins_with(media.to_lower()+"/") or full.to_lower()==media.to_lower():
		return fail("Choose a separate mod directory, not original media.")
	if full.get_file().to_upper()!="AREA%03d.EMI" % int(doc.target_area):
		return fail("Save as AREA%03d.EMI in a separate mod directory." % int(doc.target_area))
	if FileAccess.file_exists(full):
		var existing:=FileAccess.open(full,FileAccess.READ)
		if existing==null or existing.get_length()>4*1024*1024:
			return fail("Refusing to overwrite a non-editor file.")
		var old:Variant=JSON.parse_string(existing.get_as_text())
		if not old is Dictionary or old.get("format","")!=FORMAT:
			return fail("Refusing to overwrite a non-editor file.")
		existing.close()
	var temporary := full+".tmp."+str(Time.get_ticks_usec())
	var f:=FileAccess.open(temporary,FileAccess.WRITE)
	if f==null:
		return fail("Cannot write the mod directory.")
	f.store_string(JSON.stringify(canonical(doc),"",true,true)+"\n")
	f.flush()
	f.close()
	var err:=DirAccess.rename_absolute(temporary,full)
	if err!=OK:
		DirAccess.remove_absolute(temporary)
		return fail("Could not atomically replace override: "+error_string(err))
	return {"ok":true}

## Reference terrain stamp: apply a checked sparse map of donor offsets in
## one transaction. The destination owns its height/collision and all actors,
## exits and flags; empty source cells deliberately do not erase anything.
static func paint_reference_patch(doc:Dictionary,source:Dictionary,donor:Dictionary,patch:Dictionary)->Dictionary:
	if int(doc.version)<7 or patch.is_empty() or patch.size()>Blank.CUSTOM_MAX_CELLS or not donor.get("ok",false):return fail("Choose a bounded source terrain stamp and a blank draft.")
	var target_size:=Blank.dimensions(doc,source)
	var local:=int(donor.area)==int(source.area) and int(doc.target_area)!=200
	var known:=Paint.inventory(source);var donor_known:=known if local else Paint.inventory(donor)
	var anchors:Dictionary={};var carrier_ids:=known.keys();carrier_ids.sort()
	var fallback:=-1;var order_anchors:Dictionary={}
	for tile in carrier_ids:
		if not (int(known[tile])&1):continue
		if fallback<0:fallback=int(tile)
		var order:int=source.bundle.decode_u32(source.tiles+4*int(tile))&Paint.ORDER_MASK
		if not order_anchors.has(order):order_anchors[order]=int(tile)
	var candidate:=doc.duplicate(true);var cells:Dictionary={};var refs:Dictionary={}
	for row in candidate.blank_cells:cells[Vector2i(row.x,row.y)]=row
	for row in candidate.get("borrowed_tiles",[]):refs[Vector2i(row.x,row.y)]=row
	var changed:=0
	for pos:Vector2i in patch:
		if pos.x<1 or pos.y<1 or pos.x>=target_size.x-1 or pos.y>=target_size.y-1:return fail("Stamp crosses the native interior border. Move the anchor.")
		var offset:=int(patch[pos])
		if not anchors.has(offset):
			if offset<donor.tiles or offset+4>donor.bundle.size() or (offset-donor.tiles)%4:return fail("Bad source stamp offset.")
			var tile:=int((offset-donor.tiles)/4)
			if not donor_known.has(tile):return fail("Stamp includes a non-terrain reference.")
			if local:
				if not (int(known[tile])&1):return fail("Stamp contains a local descriptor without floor-only geometry.")
				anchors[offset]=tile
			else:
				var word:int=donor.bundle.decode_u32(offset)
				if not Borrow.validate(donor,word,true) or fallback<0:return fail("Stamp includes an unqualified donor material.")
				anchors[offset]=int(order_anchors.get(word&Paint.ORDER_MASK,fallback))
		var cell:Dictionary={"x":pos.x,"y":pos.y,"tile":int(anchors[offset]),"solid":cells.get(pos,{}).get("solid",false)}
		var ref:Dictionary={} if local else {"x":pos.x,"y":pos.y,"area":int(donor.area),"offset":offset,"source_sha256":str(donor.source_sha256)}
		if cells.get(pos,{})!=cell or refs.get(pos,{})!=ref:changed+=1
		cells[pos]=cell
		if local:refs.erase(pos)
		else:refs[pos]=ref
	candidate.blank_cells=cells.values()
	if refs.is_empty():candidate.erase("borrowed_tiles")
	else:candidate.borrowed_tiles=refs.values()
	candidate.version=11 if candidate.has("interactions") else (10 if candidate.has("zone_settings") else (9 if candidate.has("elevations") else (8 if not refs.is_empty() else 7)))
	var checked:=materialize(candidate,source)
	return {"ok":true,"document":canonical(candidate),"bundle":checked.bundle,"changed":changed,"skipped":0} if checked.ok else checked

## Independent source relief template. A masked source shape carries corner
## heights and optional wall references, not story scripts or native triggers.
static func reference_relief_mask(donor:Dictionary,region:Rect2i)->Dictionary:
	if not donor.get("ok",false) or region.size.x<1 or region.size.y<1 or region.size.x>Blank.CUSTOM_MAX_AXIS or region.size.y>Blank.CUSTOM_MAX_AXIS or region.size.x*region.size.y>Blank.CUSTOM_MAX_CELLS:return fail("Select an original region within 250 cells per axis and 9,600 total.")
	if region.position.x<1 or region.position.y<1 or region.end.x>int(donor.width)-1 or region.end.y>int(donor.height)-1:return fail("Relief source rectangle must stay inside the native border.")
	var offsets:Array[Vector2i]=[]
	for y in region.size.y:
		for x in region.size.x:
			var pos:=region.position+Vector2i(x,y)
			var c:=cell(donor,pos.x,pos.y)
			var eligible:bool=int(c.tile)>0
			if not eligible:
				for d in [Vector2i.LEFT,Vector2i.RIGHT,Vector2i.UP,Vector2i.DOWN]:
					var q:=cell(donor,pos.x+d.x,pos.y+d.y)
					if q.ok and q.tile:eligible=true;break
			if eligible:offsets.append(Vector2i(x,y))
	if offsets.is_empty():return fail("The selected rectangle contains no terrain relief.")
	return {"ok":true,"offsets":offsets}

static func stamp_reference_relief(doc:Dictionary,source:Dictionary,donor:Dictionary,region:Rect2i,anchor:Vector2i,height_offset:int,copy_collision:bool,copy_walls:bool,native_steps:bool=false,source_width:bool=false)->Dictionary:
	if int(doc.version)<7:return fail("Relief stamps need an authored blank draft.")
	var mask:=reference_relief_mask(donor,region)
	if not mask.ok:return mask
	if copy_walls and int(donor.area)==int(source.area) and int(doc.target_area)!=200:return fail("Source wall references require a cross-area donor. Uncheck source walls for this carrier.")
	if source_width and (not copy_collision or int(doc.target_area)!=200):return fail("Original width constraints require source collision and a custom AREA200 draft.")
	var size:=Blank.dimensions(doc,source)
	var painted:Dictionary={}
	for row in doc.blank_cells:painted[Vector2i(row.x,row.y)]=true
	var patch:Dictionary={};var wall_refs:Dictionary={};var walk_updates:Array=[];var donor_width:=PackedByteArray()
	for row in doc.get("wall_tiles",[]):wall_refs[Vector3i(row.x,row.y,row.side)]=row
	if source_width and native_steps and height_offset==0 and size==Vector2i(donor.width,donor.height) and anchor==region.position:
		var missing:Dictionary={}
		var existing:Dictionary={}
		for delta:Vector2i in mask.offsets:existing[delta]=true
		for record in Records.scan(donor).records:
			if int(record.op)<63 or int(record.op)>74:continue
			var pos:=Vector2i(record.x,record.y)
			if not region.has_point(pos) or pos.x<2 or pos.y<2 or pos.x>=donor.width-1 or pos.y>=donor.height-1:continue
			if int(cell(donor,pos.x,pos.y).tile)>0 or preload("res://asset_inventory.gd").void_side_has_support(donor,pos,int(record.op)):continue
			if int(cell(donor,pos.x-1,pos.y).tile)>0 or int(cell(donor,pos.x,pos.y-1).tile)>0:continue
			for q:Vector2i in [pos,pos-Vector2i.RIGHT,pos-Vector2i.DOWN]:
				if not region.has_point(q) or int(cell(donor,q.x,q.y).tile)>0:continue
				var delta:Vector2i=q-region.position
				if not existing.has(delta):missing[delta]=true
		for delta:Vector2i in missing:mask.offsets.append(delta)
	var wall_count:=0
	var new_wall_keys:Dictionary={}
	for delta:Vector2i in mask.offsets:
		var dest:=anchor+delta
		if dest.x<1 or dest.y<1 or dest.x>=size.x-1 or dest.y>=size.y-1:return fail("Relief stamp crosses the native interior border.")
		var orig:=region.position+delta
		var c:=cell(donor,orig.x,orig.y)
		var rendered:=int(c.tile)>0
		if painted.has(dest)!=rendered:return fail("Relief requires matching rendered and void cells. Stamp or paint the floor art first.")
		var values:Array=[]
		for z in c.corners:
			if int(z)+height_offset<-128 or int(z)+height_offset>127:return fail("Relief height offset exceeds the native signed corner range.")
			values.append(int(z)+height_offset)
		var solid:=-1 if not copy_collision else (0 if rendered and int(c.code)==0 else 1)
		if native_steps and copy_collision and rendered and int(c.code)==0 and not Blank.native_open_edges(values):
			if donor_width.is_empty():
				for entry in donor.entries:
					if int(entry.type)==0 and int(entry.address)==0x80032000:
						if not donor_width.is_empty():return fail("Ambiguous original steep terrain width table.")
						donor_width=donor.archive.slice(entry.offset,entry.offset+entry.size)
			var at:int=orig.y*int(donor.width)+orig.x
			if donor_width.size()<(int(donor.width)*int(donor.height)+1)/2 or donor_width.size()>0x1800:return fail("No original steep terrain width table.")
			var cls:int=donor_width[at/2]&15 if at&1 else donor_width[at/2]>>4
			if cls!=0:return fail("Steep ordinary original cell has nonzero native reach.")
			walk_updates.append({"x":dest.x,"y":dest.y,"area":donor.area,"sx":orig.x,"sy":orig.y,"source_sha256":donor.source_sha256,"z":height_offset})
		patch[dest]={"corners":values,"solid":solid,"restore":false}
		if copy_walls and rendered:
			for side in [1,2]:
				var key:=Vector3i(dest.x,dest.y,side)
				var offset:=Records.wall_offset(donor,orig.x,orig.y,side==2,int(doc.target_area)==200)
				if offset<0:continue
				wall_refs[key]={"x":dest.x,"y":dest.y,"side":side,"area":donor.area,"offset":offset,"source_sha256":donor.source_sha256}
				if side==2 and donor.bundle.decode_u32(offset)==0:wall_refs[key].suppressed=true
				new_wall_keys[key]=true;wall_count+=1
	var qualified:=doc.duplicate(true)
	if source_width:
		var r:Dictionary={"area":int(donor.area),"source_sha256":str(donor.source_sha256),"sx":region.position.x,"sy":region.position.y,"dx":anchor.x,"dy":anchor.y,"w":region.size.x,"h":region.size.y,"z":height_offset}
		var refs:Array=qualified.get("source_width_regions",[]).duplicate(true)
		refs=refs.filter(func(old):return not (int(old.dx)==anchor.x and int(old.dy)==anchor.y and int(old.w)==region.size.x and int(old.h)==region.size.y))
		refs.append(r);qualified.source_width_regions=refs
		# The source border never becomes a rendered or walkable cell. Preserve
		# only neighbors of selected original interior terrain at matching edges.
		if native_steps:
			for east in [true,false]:
				var bound:int=region.end.x if east else region.end.y
				var target_bound:int=anchor.x+region.size.x if east else anchor.y+region.size.y
				if bound!=(int(donor.width)-1 if east else int(donor.height)-1) or target_bound!=(size.x-1 if east else size.y-1):continue
				for k in (region.size.y if east else region.size.x):
					var orig:=Vector2i(bound,region.position.y+k) if east else Vector2i(region.position.x+k,bound)
					var inward:=orig-(Vector2i.RIGHT if east else Vector2i.DOWN)
					if not cell(donor,inward.x,inward.y).tile:continue
					var dest:=anchor+orig-region.position
					var corners:Array=[]
					for z in cell(donor,orig.x,orig.y).corners:
						if int(z)+height_offset<-128 or int(z)+height_offset>127:return fail("Source border height exceeds signed range.")
						corners.append(int(z)+height_offset)
					patch[dest]={"corners":corners,"solid":-1,"restore":false}
	var relief:=Blank.set_cell_relief_patch(qualified,source,patch,native_steps,walk_updates,source_width)
	if not relief.ok:return relief
	var candidate:Dictionary=relief.document
	if copy_walls:
		# Retain unrelated live edges, remove stale ones only after relief changes.
		var kept:Array=[]
		for key:Vector3i in wall_refs:
			if Records.edge(relief.bundle,size.x,size.y,key.x,key.y,key.z==2):kept.append(wall_refs[key])
			elif new_wall_keys.has(key):return fail("Chosen source wall has no descending edge at the destination.")
		if kept.is_empty():candidate.erase("wall_tiles")
		else:candidate.wall_tiles=kept
	var checked:=materialize(candidate,source)
	return {"ok":true,"document":canonical(candidate),"bundle":checked.bundle,"cells":patch.size(),"walls":wall_count} if checked.ok else checked

## Source walking classes retain native party-walk decisions, not arbitrary
## event triggers. Source split-layer and 0x60 cells have no reach footprint.
static func source_walk_code(code:int)->bool:
	return (code&0xf0)==0x20 or code in [0x60,0xc0,0x30,0xb3,0xd0]

static func source_walk_selection(donor:Dictionary,region:Rect2i,counter_only:bool=false)->Dictionary:
	if not donor.get("ok",false) or region.position.x<1 or region.position.y<1 or region.size.x<1 or region.size.y<1 or region.end.x>int(donor.width)-1 or region.end.y>int(donor.height)-1:return fail("Traversal selection crosses the source interior.")
	var offsets:Array[Vector2i]=[]
	for y in region.size.y:
		for x in region.size.x:
			var c:=cell(donor,region.position.x+x,region.position.y+y)
			if c.ok and int(c.tile)>0 and source_walk_code(int(c.code)) and (int(c.code)==0x30)==counter_only:offsets.append(Vector2i(x,y))
	return {"ok":true,"offsets":offsets} if not offsets.is_empty() else fail("No original counter cells in the selection." if counter_only else "No original walkable special terrain in the selection.")

static func apply_source_walk_cells(doc:Dictionary,source:Dictionary,layout:Dictionary,bundle:PackedByteArray)->Dictionary:
	var bytes:=bundle.duplicate();var donors:Dictionary={};var widths:Dictionary={};var proofs:Array=[];var caps:Dictionary={};var ladders:Dictionary={}
	for r:Dictionary in doc.source_walk_cells:
		var area:=int(r.area)
		if not donors.has(area):
			var donor:=read_original(source.media_root,area)
			if not donor.ok:return donor
			var raw:Dictionary={}
			for e:Dictionary in donor.entries:
				if int(e.type)==0 and int(e.address)==0x80032000:
					if not raw.is_empty():return fail("Ambiguous source traversal reach table.")
					raw=e
			if raw.is_empty() or int(raw.size)<(int(donor.width)*int(donor.height)+1)/2 or int(raw.size)>0x1800:return fail("No source traversal reach table.")
			donors[area]=donor;widths[area]=donor.archive.slice(raw.offset,raw.offset+raw.size)
		var d:Dictionary=donors[area]
		if d.source_sha256!=r.source_sha256 or int(r.sx)>=int(d.width)-1 or int(r.sy)>=int(d.height)-1:return fail("Source traversal reference differs from the local disc.")
		var src:=int(r.sy)*int(d.width)+int(r.sx);var dst:=int(r.y)*int(layout.width)+int(r.x)
		var code:=int(d.bundle[d.code+src]);var native_width:PackedByteArray=widths[area]
		var cls:=int(native_width[src/2]&15) if src&1 else int(native_width[src/2]>>4)
		var steep_zero:bool=code==0 and cls==0 and not Blank.native_open_edges(cell(d,int(r.sx),int(r.sy)).corners)
		if (not source_walk_code(code) and not steep_zero) or not d.bundle.decode_u16(d.grid+2*src) or (code not in [0xc0,0xb3] and cls!=0) or (code==0xb3 and cls not in [0,1,3]):return fail("Source class is not a supported native walking reference.")
		# Counter witnesses apply only to an already blocked painted floor; they never open it.
		# For ordinary traversal, newly painted solids, gates and props win.
		if bytes[layout.code+dst]!=(0x10 if code==0x30 else 0) or not bytes.decode_u16(layout.grid+2*dst):
			if bytes[layout.code+dst]==0:
				var checked_corners:Array=[]
				for k in 4:checked_corners.append(bytes.decode_s8(48+4*dst+k))
				if not Blank.native_open_edges(checked_corners):return fail("Steep open geometry needs an active, exact source split-layer witness.")
			continue
		var same:=true;var corners:Array=[]
		for k in 4:
			corners.append(bytes.decode_s8(48+4*dst+k))
			if d.bundle.decode_s8(48+4*src+k)+int(r.z)!=corners[k]:same=false
		# A changed relief cell cannot silently become unrestricted open ground.
		if not same:bytes[layout.code+dst]=0x10;continue
		# The compiler may provisionally accept a steep cell only for a source
		# witness. Exact native split layers or zero-reach ordinary source cells can retain an axis rise >8.
		if code!=0x30 and (code&0xf0)!=0x20 and not steep_zero and not Blank.native_open_edges(corners):return fail("Only exact native split-layer or blocked ordinary cells can retain a steep source edge.")
		bytes[layout.code+dst]=code;caps[dst]=cls
		if code==0xb3:ladders[dst]=[area,src,int(d.width),int(r.z)]
		proofs.append({"dst":dst,"area":area,"src":src,"z":int(r.z)})
	# B3 is not a general open rectangle. The original width class 3
	# needs its adjacent source-matched Y ladder face; otherwise cap at 1.
	for dst:int in ladders:
		if caps[dst]!=3:continue
		var r:Array=ladders[dst]
		var next:Array=ladders.get(dst+int(layout.width),[])
		if next!=[r[0],r[1]+r[2],r[2],r[3]]:caps[dst]=1
	return {"ok":true,"bundle":bytes,"proofs":proofs,"caps":caps}

## A source A2 trigger can have its original unequal side seam adjoining
## a split layer. This is not a new gate approach: both ends are exact
## source references at the original coordinates and the party retains
## its native split-layer and step checks.
static func source_walk_gate_seams(doc:Dictionary,layout:Dictionary,bundle:PackedByteArray,proofs:Array)->int:
	var active:Dictionary={};var refs:Dictionary={}
	var w:=int(layout.width)
	for proof in proofs:active[int(proof.dst)]=true
	for r in doc.source_walk_cells:
		var idx:=int(r.y)*w+int(r.x)
		if active.has(idx):refs[Vector2i(r.x,r.y)]=r
	var seams:=0
	for gate in doc.new_exits:
		var spec:Dictionary=gate.get("gate",{});var origin:Dictionary=spec.get("source_exit",{})
		if origin.is_empty() or not spec.get("relief",false) or int(spec.get("code",0))!=0xa2:continue
		var at:=Vector2i(gate.x,gate.y);var approach:=Blank.gate_delta(int(spec.side))
		for d:Vector2i in [Vector2i.LEFT,Vector2i.RIGHT,Vector2i.UP,Vector2i.DOWN]:
			if d==approach:continue
			var target:=at+d
			if not refs.has(target):continue
			var r:Dictionary=refs[target];var idx:=target.y*w+target.x
			if int(r.area)!=int(origin.area) or int(r.sx)!=target.x or int(r.sy)!=target.y or int(r.z)!=0 or (bundle[layout.code+idx]&0xf0)!=0x20:continue
			var first:=at if d.x>0 or d.y>0 else target
			var last:=target if first==at else at
			var i:=first.y*w+first.x;var j:=last.y*w+last.x
			if bundle.decode_s8(48+4*i+(1 if d.x else 2))!=bundle.decode_s8(48+4*j) or bundle.decode_s8(48+4*i+3)!=bundle.decode_s8(48+4*j+(2 if d.x else 1)):seams+=1
	return seams

static func stamp_source_walk(doc:Dictionary,source:Dictionary,donor:Dictionary,region:Rect2i,anchor:Vector2i,z:int,counter_only:bool=false)->Dictionary:
	if int(doc.get("target_area",-1))!=200 or not doc.get("native_steps",false):return fail("Source traversal requires custom AREA200 with native-step relief.")
	var picked:=source_walk_selection(donor,region,counter_only)
	if not picked.ok:return picked
	var current:=materialize(doc,source)
	if not current.ok:return current
	var layout:=Blank.layout(doc,source);var size:=Vector2i(layout.width,layout.height)
	var candidate:=doc.duplicate(true);var cells:Dictionary={};var refs:Dictionary={}
	for r:Dictionary in candidate.blank_cells:cells[Vector2i(r.x,r.y)]=r
	for r:Dictionary in candidate.get("source_walk_cells",[]):refs[Vector2i(r.x,r.y)]=r
	var added:Dictionary={}
	for delta:Vector2i in picked.offsets:
		var p:=anchor+delta;var orig:=region.position+delta
		if p.x<1 or p.y<1 or p.x>=size.x-1 or p.y>=size.y-1 or not cells.has(p):return fail("Traversal needs existing matching rendered floor.")
		var src:=orig.y*int(donor.width)+orig.x;var dst:=p.y*size.x+p.x
		var code:=int(donor.bundle[donor.code+src])
		var actual:=int(current.bundle[layout.code+dst])
		if actual in [0xa1,0xa2,0xa3,0xc0]:
			if actual==0xc0 and code==0xc0:continue
			return fail("Traversal cannot overwrite a native gate or approach.")
		for k in 4:
			if donor.bundle.decode_s8(48+4*src+k)+z!=current.bundle.decode_s8(48+4*dst+k):return fail("Traversal must match the source's exact signed corners; stamp relief first.")
		cells[p].solid=counter_only
		refs[p]={"x":p.x,"y":p.y,"area":int(donor.area),"sx":orig.x,"sy":orig.y,"source_sha256":donor.source_sha256,"z":z}
		added[dst]=code
	if added.is_empty():return {"ok":true,"document":canonical(candidate),"changed":0}
	candidate.source_walk_cells=refs.values()
	var checked:=materialize(candidate,source)
	if not checked.ok:return checked
	for dst:int in added:
		if int(checked.bundle[layout.code+dst])!=int(added[dst]):return fail("A solid object or another edit blocks a source traversal cell.")
	return {"ok":true,"document":canonical(candidate),"bundle":checked.bundle,"changed":added.size()}

## Width-table restrictions are semantic references, never copied into saved maps.
## A changed cell no longer inherits its original width. Matching overlaps only
## reduce reachable footprint classes; explicit user geometry remains primary.
static func apply_source_width_regions(doc:Dictionary,source:Dictionary,layout:Dictionary,bundle:PackedByteArray,width:PackedByteArray)->Dictionary:
	var table:=width.duplicate();var donors:Dictionary={};var raw_widths:Dictionary={};var matched:=0;var capped:=0;var border_proved:Dictionary={}
	for r in doc.source_width_regions:
		var id:=int(r.area)
		if not donors.has(id):
			var d:=read_original(source.media_root,id)
			if not d.ok:return d
			var row:Dictionary={}
			for e:Dictionary in d.entries:
				if int(e.type)==0 and int(e.address)==0x80032000:
					if not row.is_empty():return fail("Ambiguous original native width table.")
					row=e
			if row.is_empty() or int(row.size)<(int(d.width)*int(d.height)+1)/2 or int(row.size)>0x1800:return fail("Original area has no qualified native width table.")
			donors[id]=d;raw_widths[id]=d.archive.slice(row.offset,row.offset+row.size)
		var donor:Dictionary=donors[id];var original_width:PackedByteArray=raw_widths[id]
		if donor.source_sha256!=r.source_sha256 or int(r.sx)+int(r.w)>int(donor.width)-1 or int(r.sy)+int(r.h)>int(donor.height)-1:return fail("Source width reference does not match the original map.")
		if doc.get("native_steps",false):
			for east in [true,false]:
				var source_bound:int=(int(r.sx)+int(r.w)) if east else (int(r.sy)+int(r.h))
				var dest_bound:int=(int(r.dx)+int(r.w)) if east else (int(r.dy)+int(r.h))
				if source_bound!=(int(donor.width)-1 if east else int(donor.height)-1) or dest_bound!=(int(layout.width)-1 if east else int(layout.height)-1):continue
				for k in (int(r.h) if east else int(r.w)):
					var src:=Vector2i(source_bound,int(r.sy)+k) if east else Vector2i(int(r.sx)+k,source_bound)
					var dst:=Vector2i(dest_bound,int(r.dy)+k) if east else Vector2i(int(r.dx)+k,dest_bound)
					var inward:=src-(Vector2i.RIGHT if east else Vector2i.DOWN)
					if not cell(donor,inward.x,inward.y).tile:continue
					var si:int=src.y*donor.width+src.x;var di:int=dst.y*layout.width+dst.x
					var same:=true
					for j in 4:
						if donor.bundle.decode_s8(48+4*si+j)+int(r.z)!=bundle.decode_s8(48+4*di+j):same=false;break
					if same:border_proved[dst]=true
		for yy in int(r.h):
			for xx in int(r.w):
				var src:=int(r.sy+yy)*int(donor.width)+int(r.sx+xx);var dst:=int(r.dy+yy)*int(layout.width)+int(r.dx+xx)
				if donor.bundle[donor.code+src] not in [0,0xc0] or bundle[layout.code+dst] not in [0,0xc0] or not donor.bundle.decode_u16(donor.grid+2*src) or not bundle.decode_u16(layout.grid+2*dst):continue
				var same:=true
				for k in 4:
					if donor.bundle.decode_s8(48+4*src+k)+int(r.z)!=bundle.decode_s8(48+4*dst+k):same=false;break
				if not same:continue
				matched+=1
				var a:=int(table[dst/2]&15) if dst&1 else int(table[dst/2]>>4)
				var b:=int(original_width[src/2]&15) if src&1 else int(original_width[src/2]>>4)
				var c:=Blank.intersect_width(a,b)
				if c!=a:
					capped+=1
					if dst&1:table[dst/2]=(table[dst/2]&240)|c
					else:table[dst/2]=(table[dst/2]&15)|(c<<4)
	for row in doc.get("corner_cells",[]):
		var pos:=Vector2i(row.x,row.y)
		if Blank.source_border_position(pos,layout.width,layout.height) and not border_proved.has(pos):return fail("Source border relief does not match a verified original neighboring edge.")
	return {"ok":true,"width":table,"matched":matched,"capped":capped}

## Place a group of verified non-solid source scenery templates, preserving
## their relative anchors. Exact duplicates are no-ops. The native compiler,
## not the selection UI, independently checks every source ref and capacity.
static func place_reference_scene_group(doc:Dictionary,source:Dictionary,entries:Array,anchor:Vector2i)->Dictionary:
	if int(doc.version)<7 or entries.is_empty() or entries.size()>Blank.max_objects(doc):return fail("Pick a supported source scenery region for a blank draft.")
	var candidate:=doc.duplicate(true)
	var size:=Blank.dimensions(doc,source)
	var existing:Dictionary={}
	for row in candidate.composites:
		var key:=str(Vector2i(int(row.x),int(row.y)))+":"+JSON.stringify(row.template)
		existing[key]=int(row.get("condition",0x4001))
	var existing_effects:Dictionary={}
	for row in candidate.get("source_effect_refs",[]):existing_effects[str([int(row.x),int(row.y),int(row.area),int(row.offset)])]=true
	var changed:=0
	for entry in entries:
		if not entry is Dictionary or not entry.has("offset") or not entry.offset is Vector2i or (entry.has("template")==entry.has("effect")):return fail("Invalid source scenery stamp entry.")
		var p:Vector2i=anchor+entry.offset
		if p.x<1 or p.y<1 or p.x>=size.x-1 or p.y>=size.y-1:return fail("Scenery stamp crosses the native interior border.")
		if entry.has("effect"):
			if not entry.effect is Dictionary or not entry.effect.has_all(["area","offset","source_sha256"]):return fail("Invalid source effect stamp entry.")
			var row:Dictionary={"x":p.x,"y":p.y,"area":entry.effect.area,"offset":entry.effect.offset,"source_sha256":entry.effect.source_sha256}
			var effect_key:=str([int(row.x),int(row.y),int(row.area),int(row.offset)])
			if existing_effects.has(effect_key):continue
			if not candidate.has("source_effect_refs"):candidate.source_effect_refs=[]
			candidate.source_effect_refs.append(row);existing_effects[effect_key]=true;changed+=1
			continue
		if not entry.template is Dictionary:return fail("Invalid source object template.")
		var template:Dictionary=entry.template
		if template.get("solid",false) or not (template.has("native_mesh") or template.has("native_billboard") or template.has("native_vegetation") or template.has("native_side")):return fail("Only verified non-solid source scene templates belong to a scenery stamp.")
		var condition:int=int(entry.get("condition",0x4001))
		if not valid_composite_condition(condition) and not Records.valid_source_context_condition(condition):return fail("Unsupported source scenery visibility condition.")
		var key:=str(p)+":"+JSON.stringify(template)
		if existing.has(key):
			if int(existing[key])!=condition:return fail("A different visibility condition already occupies the same source-object anchor. Edit it explicitly.")
			continue
		var placement:Dictionary={"x":p.x,"y":p.y,"template":template.duplicate(true)}
		if condition!=0x4001:placement.condition=condition
		candidate.composites.append(placement)
		existing[key]=condition;changed+=1
	if changed==0:return {"ok":true,"document":doc,"changed":0,"skipped":entries.size()}
	if candidate.composites.size()+candidate.get("source_effect_refs",[]).size()>Blank.max_objects(candidate):return fail("Scenery stamp exceeds the authored-object budget.")
	var checked:=materialize(candidate,source)
	if not checked.ok:return checked
	if not doc.spawn.is_empty():
		var x2:=int(doc.spawn.x2);var y2:=int(doc.spawn.y2)
		if not Blank.reach_zero(checked.width_table,checked.bundle[0],checked.bundle[1],x2,y2) or not Blank.reach_zero(checked.width_table,checked.bundle[0],checked.bundle[1],x2+2,y2):return fail("Scenery stamp would block an ONLINE spawn.")
	return {"ok":true,"document":canonical(candidate),"bundle":checked.bundle,"changed":changed,"skipped":entries.size()-changed}

## Source A1 trigger cells are blocked for ordinary movement. Their original
## lateral discontinuities may survive only when both native cells, geometry,
## exit program reference, and non-widened reach class are independently verified.
static func source_lateral_gate_seams(doc:Dictionary,source:Dictionary,layout:Dictionary,bundle:PackedByteArray,width:PackedByteArray)->int:
	var proved:Dictionary={}
	var dst:=layout.duplicate();dst.bundle=bundle
	for gate in doc.new_exits:
		var spec:Dictionary=gate.get("gate",{})
		if not spec.has("source_exit") or (not spec.get("relief",false) and int(spec.get("code",0)) not in [0xa1,0xa3]) or int(spec.get("code",0)) not in [0xa1,0xa2,0xa3]:continue
		var proof:=source_gate_row(source.media_root,gate)
		if not proof.ok or not exact_source_gate_geometry(bundle,gate,proof):continue
		var original:Dictionary=proof.source
		var raw:=PackedByteArray()
		for e in original.entries:
			if e.type==0 and int(e.address)==0x80032000:raw=original.archive.slice(e.offset,e.offset+e.size)
		if raw.size()<(int(original.width)*int(original.height)+1)/2:continue
		var p:=Vector2i(gate.x,gate.y);var approach:=Blank.gate_delta(int(spec.side))
		for delta:Vector2i in [Vector2i(-approach.y,approach.x),Vector2i(approach.y,-approach.x)]:
			var q:=p+delta
			var covered:=false
			for r in doc.source_width_regions:
				if int(r.area)==int(original.area) and str(r.source_sha256)==str(original.source_sha256) and int(r.sx)==int(r.dx) and int(r.sy)==int(r.dy) and int(r.z)==0:
					var region:=Rect2i(int(r.dx),int(r.dy),int(r.w),int(r.h))
					if region.has_point(p) and region.has_point(q):covered=true;break
			if not covered:continue
			var a:=cell(original,p.x,p.y);var b:=cell(original,q.x,q.y);var c:=cell(dst,p.x,p.y);var d:=cell(dst,q.x,q.y)
			if not a.ok or not b.ok or not c.ok or not d.ok or not a.tile or not b.tile or not c.tile or not d.tile or b.code in [0x10,0x30] or a.code!=c.code or b.code!=d.code or a.corners!=c.corners or b.corners!=d.corners:continue
			# A2 ordinary lateral cells are independent of the existing split-layer proof.
			if (int(spec.code) in [0xa2,0xa3] or (int(spec.code)==0xa1 and not spec.get("relief",false))) and int(b.code)!=0:continue
			var intact:=true
			for cell_pos in [p,q]:
				var i:int=cell_pos.y*original.width+cell_pos.x;var j:int=cell_pos.y*layout.width+cell_pos.x
				var prior:int=raw[i/2]&15 if i&1 else raw[i/2]>>4;var actual:int=width[j/2]&15 if j&1 else width[j/2]>>4
				if Blank.intersect_width(prior,actual)!=actual or (cell_pos==p and (prior!=0 or actual!=0)):intact=false
			if not intact:continue
			var first:=p if delta.x>0 or delta.y>0 else q
			var last:=q if first==p else p
			var f:=cell(dst,first.x,first.y);var l:=cell(dst,last.x,last.y)
			if f.corners[1 if delta.x else 2]!=l.corners[0] or f.corners[3]!=l.corners[2 if delta.x else 1]:proved[str([first,last])]=true
	return proved.size()

## Some original A3 gate records have a closed ordinary floor directly
## behind the threshold. Preserve the exact source rear step, never a
## traversable new seam. Both cells must have original and current reach 0.
static func source_rear_gate_seams(doc:Dictionary,source:Dictionary,layout:Dictionary,bundle:PackedByteArray,width:PackedByteArray)->int:
	var proved:Dictionary={}
	var dst:=layout.duplicate();dst.bundle=bundle
	for gate in doc.new_exits:
		var spec:Dictionary=gate.get("gate",{})
		if not spec.has("source_exit") or int(spec.get("code",0))!=0xa3:continue
		var proof:=source_gate_row(source.media_root,gate)
		if not proof.ok or not exact_source_gate_geometry(bundle,gate,proof):continue
		var original:Dictionary=proof.source
		var p:=Vector2i(gate.x,gate.y);var d:Vector2i=-Blank.gate_delta(int(spec.side));var q:=p+d
		var covered:=false
		for r in doc.source_width_regions:
			if int(r.area)==int(original.area) and str(r.source_sha256)==str(original.source_sha256) and int(r.sx)==int(r.dx) and int(r.sy)==int(r.dy) and int(r.z)==0:
				var region:=Rect2i(int(r.dx),int(r.dy),int(r.w),int(r.h))
				if region.has_point(p) and region.has_point(q):covered=true;break
		if not covered:continue
		var a:=cell(original,p.x,p.y);var b:=cell(original,q.x,q.y);var c:=cell(dst,p.x,p.y);var e:=cell(dst,q.x,q.y)
		if not a.ok or not b.ok or not c.ok or not e.ok or not a.tile or not b.tile or not c.tile or not e.tile or a.code!=0xa3 or b.code!=0 or a.code!=c.code or b.code!=e.code or a.corners!=c.corners or b.corners!=e.corners:continue
		var raw:=PackedByteArray()
		for entry in original.entries:
			if entry.type==0 and int(entry.address)==0x80032000:raw=original.archive.slice(entry.offset,entry.offset+entry.size)
		if raw.size()<(int(original.width)*int(original.height)+1)/2:continue
		var intact:=true
		for pos:Vector2i in [p,q]:
			var i:int=pos.y*original.width+pos.x;var j:int=pos.y*layout.width+pos.x
			var prior:int=raw[i/2]&15 if i&1 else raw[i/2]>>4;var actual:int=width[j/2]&15 if j&1 else width[j/2]>>4
			if prior!=0 or actual!=0:intact=false
		if not intact:continue
		var first:=p if d.x>0 or d.y>0 else q;var last:=q if first==p else p
		var f:=cell(dst,first.x,first.y);var l:=cell(dst,last.x,last.y)
		if f.corners[1 if d.x else 2]!=l.corners[0] or f.corners[3]!=l.corners[2 if d.x else 1]:proved[str([first,last])]=true
	return proved.size()
## Return true only for an interior, rendered footprint of ordinary floor
## and/or original C0 threshold; no A1/A2/A3, split layer, void or solid.
static func threshold_chain_footprint(bundle:PackedByteArray,p:Vector2i)->bool:
	var layout:=parse_bundle(bundle)
	if not layout.ok or p.x<2 or p.y<2 or p.x>2*(layout.width-2) or p.y>2*(layout.height-2):return false
	for y in range(p.y/2,(p.y+1)/2+1):
		for x in range(p.x/2,(p.x+1)/2+1):
			var i:int=y*layout.width+x
			if not bundle.decode_u16(layout.grid+2*i) or int(bundle[layout.code+i]) not in [0,0xc0]:return false
	return true

static func exact_source_threshold_chain(original:PackedByteArray,draft:PackedByteArray,entry:Vector2i,facing:int)->bool:
	if facing not in [1,3,5,7]:return false
	var a:=parse_bundle(original);var b:=parse_bundle(draft)
	if not a.ok or not b.ok or a.width!=b.width or a.height!=b.height:return false
	var dir:Vector2i=[Vector2i.UP,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.LEFT][facing/2]
	for step in range(7):
		var p:=entry+step*dir
		if not threshold_chain_footprint(original,p) or not threshold_chain_footprint(draft,p):return false
		for y in range(p.y/2,(p.y+1)/2+1):
			for x in range(p.x/2,(p.x+1)/2+1):
				var i:int=y*a.width+x
				if original[a.code+i]!=draft[b.code+i] or original.decode_u32(48+4*i)!=draft.decode_u32(48+4*i):return false
		if step>=2 and exit_destination(original,p.x,p.y) and exit_destination(draft,p.x,p.y):return true
	return false
