extends RefCounted
## Source-owned AREA archive and map bundle reader. No asset bytes enter saved documents.
## Layout: include/sys/emi.h, include/area/area.h. All offsets checked before reads.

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

static func new_document(source: Dictionary) -> Dictionary:
	return {"format":FORMAT,"version":VERSION,"serial":SERIAL,"target_area":source.area,"base_area":source.area,"source_sha256":source.source_sha256,"edits":[]}

static func integer(value: Variant, minimum: int, maximum: int) -> bool:
	return (value is int or value is float) and is_finite(float(value)) and float(value)==floor(float(value)) and value>=minimum and value<=maximum

static func materialize(doc: Dictionary, source: Dictionary) -> Dictionary:
	# Version 1 supports signed corner heights and an explicit solid-floor override, not arbitrary byte patches.
	if not source.get("ok",false):
		return fail("No validated original source.")
	var keys := ["format","version","serial","target_area","base_area","source_sha256","edits"]
	if doc.get("version")==2: keys.append("actors")
	if doc.size()!=keys.size():
		return fail("Unexpected document fields.")
	for key in keys:
		if not doc.has(key):
			return fail("Missing document field: "+key)
	if doc.format!=FORMAT or not integer(doc.version,VERSION,2) or doc.serial!=SERIAL:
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
	var actor_result:=_actor_payload(doc,source,bytes)
	if not actor_result.ok: return actor_result
	return {"ok":true,"bundle":bytes,"setup":actor_result.setup,"actors":actor_result.actors}

static func _actor_payload(doc:Dictionary,source:Dictionary,map_bytes:PackedByteArray)->Dictionary:
	if not doc.has("actors"): return {"ok":true,"setup":PackedByteArray(),"actors":[]}
	if source.area not in [0,9,23] or int(doc.version)!=2 or not doc.actors is Array or doc.actors.size()>128:
		return fail("Actor placement is not supported for this replacement slot or schema.")
	var program:=Program.inspect(source)
	var inventory:Dictionary=program.get("setup_inventory",{})
	var setup:PackedByteArray=program.get("setup_bytes",PackedByteArray())
	if not inventory.get("ok",false) or setup.is_empty(): return fail("Original setup stream is unresolved.")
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
	return {"ok":true,"setup":setup,"actors":doc.actors}

static func move_actor(doc:Dictionary,source:Dictionary,offset:int,x2:int,y2:int)->Dictionary:
	var candidate:Dictionary=doc.duplicate(true)
	candidate.version=2
	if not candidate.has("actors"): candidate["actors"]=[]
	candidate.actors=candidate.actors.filter(func(row):return int(row.offset)!=offset)
	var program:=Program.inspect(source)
	for row in program.get("setup_inventory",{}).get("records",[]):
		if int(row.source_address)-int(program.setup)==offset and row.type in [1,9]:
			if int(row.x*2)!=x2 or int(row.y*2)!=y2:
				candidate.actors.append({"offset":offset,"x2":x2,"y2":y2})
			if candidate.actors.is_empty():
				candidate.erase("actors")
				candidate.version=1
			var validated:=materialize(candidate,source)
			return {"ok":true,"document":canonical(candidate),"bundle":validated.bundle} if validated.ok else validated
	return fail("Select a source-proven editable setup record.")


static func compose_archive(doc:Dictionary,source:Dictionary)->Dictionary:
	# In-memory prototype for a same-size data-only override. Original executable
	# overlay, graphics, sound and TOC records remain exactly the user's bytes.
	# Never save this materialization as the shared mod document.
	var merged:=materialize(doc,source)
	if not merged.ok: return merged
	if not merged.actors.is_empty(): return fail("Actor edits use native setup interpretation, not raw archive composition.")
	var entry:Dictionary=source.entries[source.map_entry]
	if merged.bundle.size()!=entry.size:
		return fail("Variable-size map materialization requires audited loader support.")
	var result:PackedByteArray=source.archive.duplicate()
	for i in merged.bundle.size():
		result[entry.offset+i]=merged.bundle[i]
	return {"ok":true,"archive":result,"bundle":merged.bundle}
static func canonical(doc: Dictionary) -> Dictionary:
	var copy: Dictionary = doc.duplicate(true)
	copy.edits.sort_custom(func(a,b): return a.y<b.y or (a.y==b.y and a.x<b.x))
	if copy.has("actors"):
		copy.actors.sort_custom(func(a,b): return int(a.offset)<int(b.offset))
		for actor in copy.actors:
			for key in ["offset","x2","y2"]: actor[key]=int(actor[key])
	# JSON numeric values parse as floats. Normalize all schema numbers to ints.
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
	if full.get_file().to_upper()!="AREA%03d.EMI" % source.area:
		return fail("Save as AREA%03d.EMI in a separate mod directory." % source.area)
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
