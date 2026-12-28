extends RefCounted
## Flat blank-area compiler for the audited ONLINE replacement slot.
const Paint:=preload("res://terrain_paint.gd")
const Records:=preload("res://scene_records.gd")
const IDs:=preload("res://area_identity.gd")
const SLOT:=IDs.STARTER_CARRIER
const CUSTOM_SLOT:=IDs.CUSTOM_STARTER
const MAX_BYTES:=0x28000
const CUSTOM_MIN_AXIS:=10
const CUSTOM_MAX_AXIS:=250
const CUSTOM_MAX_CELLS:=9600

static func fail(reason:String)->Dictionary:
	return {"ok":false,"error":reason}

static func whole(v:Variant,lo:int,hi:int)->bool:
	return (v is int or v is float) and is_finite(float(v)) and float(v)==floor(float(v)) and v>=lo and v<=hi

static func new_document(source:Dictionary,target:int=SLOT)->Dictionary:
	# Legacy callers may still explicitly compile the old AREA009 override.
	return {"format":"BOF3-AREA-OVERRIDE","version":7,"serial":"SLUS-00422","target_area":target,"base_area":source.area,"source_sha256":source.source_sha256,"edits":[],"blank_cells":[],"spawn":{},"new_exits":[],"composites":[]}

## The independent logical custom map may exceed its AREA009 carrier grid.
## 9600 cells need at most 4800 width bytes, within the 6144-byte native width
## arena between 0x80032000 and 0x80033800. Legacy AREA009 stays unchanged.
const SHAPES:=[Vector2i(90,50),Vector2i(75,60),Vector2i(60,75),Vector2i(100,45),Vector2i(45,100),Vector2i(50,90)]

static func max_objects(doc:Dictionary)->int:
	return 512 if int(doc.get("target_area",SLOT))==CUSTOM_SLOT else 128

static func min_axis(doc:Dictionary)->int:
	return CUSTOM_MIN_AXIS if int(doc.get("target_area",SLOT))==CUSTOM_SLOT else 16

static func max_axis(doc:Dictionary)->int:
	return CUSTOM_MAX_AXIS if int(doc.get("target_area",SLOT))==CUSTOM_SLOT else 100

static func max_cells(doc:Dictionary,s:Dictionary)->int:
	return CUSTOM_MAX_CELLS if int(doc.get("target_area",SLOT))==CUSTOM_SLOT else int(s.width)*int(s.height)

static func dimensions(doc:Dictionary,s:Dictionary)->Vector2i:
	var d:Variant=doc.get("dimensions",{"width":s.width,"height":s.height})
	if not d is Dictionary or d.size()!=2 or not d.has_all(["width","height"]) or not whole(d.width,min_axis(doc),max_axis(doc)) or not whole(d.height,min_axis(doc),max_axis(doc)):return Vector2i.ZERO
	var size:=Vector2i(int(d.width),int(d.height))
	return size if size.x*size.y<=max_cells(doc,s) else Vector2i.ZERO

static func layout(doc:Dictionary,s:Dictionary)->Dictionary:
	var result:=s.duplicate()
	result.target_area=int(doc.target_area)
	result.artistic_override=bool(doc.get("artistic_override",false)) and int(doc.target_area)==CUSTOM_SLOT
	# Editor-only camera culling for explicit full-surface retaining assemblies.
	result.reverse_wall_preview=doc.get("composites",[]).any(func(r):return str(r.get("template",{}).get("name","")).begins_with("Native rotated retaining ") or r.get("template",{}).has("authored_face_cull"))
	var size:=dimensions(doc,s)
	result.width=size.x
	result.height=size.y
	var count:=size.x*size.y
	result.code=0x30+4*count
	result.grid=result.code+((count+3)&~3)
	result.original_tiles=s.tiles
	result.tiles=result.grid+((count+1)&~1)*2
	return result

static func resize(doc:Dictionary,s:Dictionary,size:Vector2i)->Dictionary:
	if size.x<min_axis(doc) or size.y<min_axis(doc) or size.x>max_axis(doc) or size.y>max_axis(doc) or size.x*size.y>max_cells(doc,s):return fail("Choose %d-%d cells per axis, at most %d total."%[min_axis(doc),max_axis(doc),max_cells(doc,s)])
	var candidate:=doc.duplicate(true)
	if size==Vector2i(s.width,s.height):candidate.erase("dimensions")
	else:candidate.dimensions={"width":size.x,"height":size.y}
	# No cropping or coordinate translation: all existing authored dependencies
	# must still fit the new dimensions. An invalid resize is a no-op.
	var checked:=compile(candidate,s)
	return {"ok":true,"document":canonical(candidate),"bundle":checked.bundle} if checked.ok else checked

static func valid_camera(bounds:Variant,w:int,h:int)->bool:
	return bounds is Dictionary and bounds.size()==4 and bounds.has_all(["x0","y0","x1","y1"]) and whole(bounds.x0,1,w-2) and whole(bounds.y0,1,h-2) and whole(bounds.x1,int(bounds.x0),w-2) and whole(bounds.y1,int(bounds.y0),h-2)

static func set_camera(doc:Dictionary,s:Dictionary,bounds:Dictionary,restore:bool=false)->Dictionary:
	var candidate:=doc.duplicate(true)
	if restore:candidate.erase("camera_bounds")
	else:candidate.camera_bounds=bounds.duplicate(true)
	var checked:=compile(candidate,s)
	return {"ok":true,"document":canonical(candidate),"bundle":checked.bundle} if checked.ok else checked

## Only east/south invisible border neighbors participate in native wall geometry.
static func source_border_position(p:Vector2i,w:int,h:int)->bool:
	return (p.x==w-1 and p.y>=1 and p.y<h-1) or (p.y==h-1 and p.x>=1 and p.x<w-1)

static func source_border_region(doc:Dictionary,p:Vector2i,w:int,h:int)->bool:
	if not source_border_position(p,w,h) or int(doc.get("target_area",-1))!=CUSTOM_SLOT:return false
	for r in doc.get("source_width_regions",[]):
		if p.x==w-1 and int(r.dx)+int(r.w)==p.x and p.y>=int(r.dy) and p.y<int(r.dy)+int(r.h):return true
		if p.y==h-1 and int(r.dy)+int(r.h)==p.y and p.x>=int(r.dx) and p.x<int(r.dx)+int(r.w):return true
	return false

static func valid_position(row:Dictionary,w:int,h:int)->bool:
	return whole(row.get("x"),1,w-2) and whole(row.get("y"),1,h-2)

static func open_footprint(cells:Dictionary,x2:int,y2:int)->bool:
	for y in range(y2/2,(y2+1)/2+1):
		for x in range(x2/2,(x2+1)/2+1):
			var cell:Dictionary=cells.get(Vector2i(x,y),{})
			if cell.is_empty() or cell.solid:return false
	return true

## Native GameLocale.type high nibble 0..3 is an exit sound selector,
## stripped by Area_RequestLinkAtCell before using the low facing bits.
## Only the exact source gate proof may preserve a nonzero selector.
static func source_exit_facing(value:Variant)->bool:
	return whole(value,0,0x37) and (int(value)&~0x37)==0

static func exit_destination_fields(row:Dictionary,source_sound:bool=false)->bool:
	return whole(row.get("area"),0,IDs.CUSTOM_STARTER) and (IDs.native(int(row.area)) or int(row.area)==CUSTOM_SLOT) and whole(row.get("x2"),2,509) and whole(row.get("y2"),2,509) and (whole(row.get("facing"),0,7) or (source_sound and source_exit_facing(row.get("facing"))))

static func exit_destinations(row:Dictionary)->Array:
	var out:Array=[]
	for branch:Dictionary in row.get("branches",[]):
		if row.has("gate"):
			var entry:=branch.duplicate()
			entry.x=row.x;entry.y=row.y;entry.gate=row.gate
			out.append(entry)
		else:out.append(branch)
	out.append(row)
	return out

static func compile(doc:Dictionary,s:Dictionary)->Dictionary:
	if not s.get("ok",false) or s.area!=SLOT:return fail("Blank maps need verified AREA009 carrier media.")
	var fields:=["format","version","serial","target_area","base_area","source_sha256","edits","blank_cells","spawn","new_exits","composites"]
	if whole(doc.get("version"),8,8):fields.append("borrowed_tiles")
	if whole(doc.get("version"),9,9):
		fields.append("elevations")
		if doc.has("borrowed_tiles"):fields.append("borrowed_tiles")
	if whole(doc.get("version"),10,10):
		fields.append("zone_settings")
		for key in ["borrowed_tiles","elevations"]:
			if doc.has(key):fields.append(key)
	if whole(doc.get("version"),11,11):
		fields.append("interactions")
		for key in ["borrowed_tiles","elevations","zone_settings"]:
			if doc.has(key):fields.append(key)
	if doc.has("design_override"):
		if doc.get("design_override")!=true or not doc.get("artistic_override",false):return fail("Invalid temporary authoring exception.")
		fields.append("design_override")
	if doc.has("artistic_override"):fields.append("artistic_override")
	if doc.has("artistic_override") and (doc.get("artistic_override")!=true or int(doc.get("target_area",-1))!=CUSTOM_SLOT):return fail("Artistic exceptions apply only to authored custom areas.")
	var artistic:bool=doc.get("artistic_override",false)
	if doc.has("dimensions"):fields.append("dimensions")
	if doc.has("camera_bounds"):fields.append("camera_bounds")
	if doc.has("base_height"):fields.append("base_height")
	for key in ["void_height","terraces","wall_tiles","inbound_links","corner_cells","native_steps","source_width_regions","source_effect_refs","source_walk_cells","source_actor_refs"]:
		if doc.has(key):fields.append(key)
	if doc.size()!=fields.size() or not doc.has_all(fields) or doc.format!="BOF3-AREA-OVERRIDE" or not whole(doc.version,7,11) or doc.serial!="SLUS-00422" or not whole(doc.target_area,SLOT,CUSTOM_SLOT) or not int(doc.target_area) in [SLOT,CUSTOM_SLOT] or not whole(doc.base_area,SLOT,SLOT) or doc.source_sha256!=s.source_sha256:
		return fail("Blank draft dependencies or schema do not match the original AREA009.")
	if doc.has("base_height") and (not whole(doc.base_height,-128,127) or int(doc.base_height)==0):return fail("Invalid authored base height.")
	if not doc.edits is Array or not doc.edits.is_empty() or not doc.blank_cells is Array or not doc.spawn is Dictionary or not doc.new_exits is Array or not doc.composites is Array or doc.composites.size()>max_objects(doc):
		return fail("Invalid blank draft record collections.")
	if doc.has("borrowed_tiles") and (not doc.borrowed_tiles is Array or doc.borrowed_tiles.is_empty()):return fail("V8 blank map needs borrowed floor records.")
	var size:=dimensions(doc,s)
	if size==Vector2i.ZERO:return fail("Unsupported native grid dimensions.")
	var w:int=size.x
	var h:int=size.y
	if doc.has("camera_bounds") and not valid_camera(doc.camera_bounds,w,h):return fail("Camera bounds must be an ordered rectangle inside the native grid.")
	var seen_walk:Dictionary={}
	if doc.has("source_walk_cells"):
		if int(doc.target_area)!=CUSTOM_SLOT or not doc.get("native_steps",false) or not doc.source_walk_cells is Array or doc.source_walk_cells.is_empty() or doc.source_walk_cells.size()>CUSTOM_MAX_CELLS:return fail("Source traversal needs custom native-step relief.")
		for row in doc.source_walk_cells:
			if not row is Dictionary or row.size()!=7 or not row.has_all(["x","y","area","sx","sy","source_sha256","z"]) or not valid_position(row,w,h) or not whole(row.area,0,199) or not whole(row.sx,1,254) or not whole(row.sy,1,254) or not whole(row.z,-255,255) or not row.source_sha256 is String or row.source_sha256.length()!=64:return fail("Invalid source traversal reference.")
			var key:=Vector2i(row.x,row.y)
			if seen_walk.has(key):return fail("Duplicate source traversal cell.")
			seen_walk[key]=true
	if doc.has("source_effect_refs"):
		if int(doc.target_area)!=CUSTOM_SLOT or not doc.source_effect_refs is Array or doc.source_effect_refs.is_empty() or doc.source_effect_refs.size()>128 or doc.composites.size()+doc.source_effect_refs.size()>max_objects(doc):return fail("Source effects require custom AREA200 and a bounded scene budget.")
		var seen_effects:Dictionary={}
		for r in doc.source_effect_refs:
			if not r is Dictionary or r.size()!=5+int(r.has("lift"))+int(r.has("turn")) or (r.has("lift") and not whole(r.lift,-64,64)) or (r.has("turn") and not whole(r.turn,0,3)) or not r.has_all(["area","source_sha256","offset","x","y"]) or not whole(r.area,0,199) or not r.source_sha256 is String or r.source_sha256.length()!=64 or not whole(r.offset,48,MAX_BYTES-4) or int(r.offset)%4!=0 or not whole(r.x,1,w-2) or not whole(r.y,1,h-2):return fail("Invalid source effect reference.")
			var key:=str([int(r.x),int(r.y),int(r.area),int(r.offset)])
			if seen_effects.has(key):return fail("Duplicate source effect reference.")
			seen_effects[key]=true
	if doc.has("source_width_regions"):
		if int(doc.target_area)!=CUSTOM_SLOT or not doc.source_width_regions is Array or doc.source_width_regions.is_empty() or doc.source_width_regions.size()>32:return fail("Source width regions require custom AREA200 and at most 32 original references.")
		var area_budget:=0
		for r in doc.source_width_regions:
			if not r is Dictionary or r.size()!=9 or not r.has_all(["area","source_sha256","sx","sy","dx","dy","w","h","z"]) or not whole(r.area,0,199) or not r.source_sha256 is String or r.source_sha256.length()!=64 or not whole(r.sx,1,254) or not whole(r.sy,1,254) or not whole(r.dx,1,w-2) or not whole(r.dy,1,h-2) or not whole(r.w,1,CUSTOM_MAX_AXIS) or not whole(r.h,1,CUSTOM_MAX_AXIS) or int(r.dx)+int(r.w)>w-1 or int(r.dy)+int(r.h)>h-1 or not whole(r.z,-255,255):return fail("Invalid source width reference region.")
			area_budget+=int(r.w)*int(r.h)
		if area_budget>32768:return fail("Source width references cover too many overlapping cells.")
	if doc.has("zone_settings"):
		var settings:=validate_settings(doc.zone_settings,w,h)
		if not settings.ok:return settings
	if doc.blank_cells.size()>(w-2)*(h-2) or doc.new_exits.size()>128:return fail("Blank draft exceeds native cell or exit budget.")
	var known:=Paint.inventory(s)
	var cells:Dictionary={}
	for row in doc.blank_cells:
		if not row is Dictionary or row.size()!=4 or not row.has_all(["x","y","tile","solid"]) or not valid_position(row,w,h) or not whole(row.tile,1,65535) or not row.solid is bool:
			return fail("Invalid blank floor record.")
		var key:=Vector2i(row.x,row.y)
		if cells.has(key) or not (int(known.get(int(row.tile),0))&1):return fail("Duplicate floor or descriptor without a proven floor-only chain.")
		cells[key]=row
	if doc.has("source_actor_refs"):
		if int(doc.target_area)!=CUSTOM_SLOT or not doc.source_actor_refs is Array or doc.source_actor_refs.is_empty() or doc.source_actor_refs.size()>128:return fail("Source actor references require a custom AREA200 draft and a bounded collection.")
		var identities:Dictionary={}
		for r in doc.source_actor_refs:
			if not r is Dictionary or r.size()!=5 or not r.has_all(["area","offset","source_sha256","x2","y2"]) or not whole(r.area,0,199) or not whole(r.offset,0,MAX_BYTES-1) or not r.source_sha256 is String or r.source_sha256.length()!=64 or not whole(r.x2,2,2*(w-2)) or not whole(r.y2,2,2*(h-2)):return fail("Invalid source actor reference or position.")
			var key:=str([int(r.area),int(r.offset),int(r.x2),int(r.y2)])
			if identities.has(key) or not open_footprint(cells,int(r.x2),int(r.y2)):return fail("Source actor references require unique placements on open painted floor.")
			identities[key]=true
	if doc.has("wall_tiles"):
		if not doc.wall_tiles is Array or doc.wall_tiles.is_empty():return fail("Invalid authored wall references.")
		for r in doc.wall_tiles:
			if not r is Dictionary or r.size()!=6+int(r.has("suppressed")) or (r.has("suppressed") and (not r.suppressed is bool or r.suppressed!=true or r.get("side")!=2 or int(doc.target_area)!=CUSTOM_SLOT)) or not r.has_all(["x","y","side","area","offset","source_sha256"]) or not valid_position(r,w,h) or not whole(r.side,1,2) or not whole(r.area,0,199) or not whole(r.offset,0,MAX_BYTES-4) or not r.source_sha256 is String:return fail("Invalid authored wall reference.")
	var base_height:=int(doc.get("base_height",0))
	var void_height:=int(doc.get("void_height",base_height))
	if doc.has("void_height") and (not whole(doc.void_height,-128,127) or void_height>base_height):return fail("Void height must be signed and no higher than the base.")
	var terraces:Dictionary={}
	if doc.has("terraces"):
		if not doc.terraces is Array or doc.terraces.is_empty() or doc.terraces.size()>w*h:return fail("Invalid terrace collection.")
		for t in doc.terraces:
			if not t is Dictionary or t.size()!=3 or not t.has_all(["x","y","z"]) or not valid_position(t,w,h) or not whole(t.z,base_height+1,127):return fail("Terraces must rise above base within signed height range.")
			var pos:=Vector2i(t.x,t.y)
			if terraces.has(pos) or not cells.has(pos) or not cells[pos].solid:return fail("Terraces require unique solid painted floors.")
			terraces[pos]=int(t.z)
	var heights:Dictionary={}
	if doc.has("elevations"):
		if doc.has("terraces") or doc.has("void_height"):return fail("Flat terraces and welded relief cannot yet share a draft.")
		if not doc.elevations is Array or doc.elevations.is_empty() or doc.elevations.size()>w*h:return fail("V9 needs unique authored height vertices.")
		for v in doc.elevations:
			if not v is Dictionary or v.size()!=3 or not v.has_all(["x","y","z"]) or not whole(v.x,2,w-2) or not whole(v.y,2,h-2) or not whole(v.z,-128,127) or int(v.z)==base_height:return fail("Invalid height vertex.")
			var pos:=Vector2i(v.x,v.y)
			if heights.has(pos):return fail("Duplicate height vertex.")
			for offset in [Vector2i.ZERO,Vector2i.LEFT,Vector2i.UP,Vector2i(-1,-1)]:
				if not cells.has(pos+offset) or terraces.has(pos+offset):return fail("Welded relief needs four neighboring non-terrace painted floors.")
			heights[pos]=int(v.z)
	var native_steps:=bool(doc.get("native_steps",false))
	if doc.has("native_steps") and (doc.native_steps!=true or int(doc.target_area)!=CUSTOM_SLOT or not doc.has("corner_cells")):return fail("Native steps require custom AREA200 independent relief.")
	var independent:Dictionary={}
	if doc.has("corner_cells"):
		if doc.has("terraces") or doc.has("elevations") or not doc.corner_cells is Array or doc.corner_cells.is_empty() or doc.corner_cells.size()>(w-2)*(h-2)+(w+h-4 if native_steps and doc.has("source_width_regions") else 0):return fail("Independent corner relief cannot mix with legacy vertex or terrace records.")
		for r in doc.corner_cells:
			if not r is Dictionary or r.size()!=3 or not r.has_all(["x","y","corners"]) or not r.corners is Array or r.corners.size()!=4:return fail("Invalid independent corner record.")
			if not valid_position(r,w,h) and not (native_steps and whole(r.x,1,w-1) and whole(r.y,1,h-1) and source_border_region(doc,Vector2i(r.x,r.y),w,h)):return fail("Independent corner record crosses the native border without a source region.")
			var p:=Vector2i(r.x,r.y)
			if independent.has(p):return fail("Duplicate independent corner cell.")
			for z in r.corners:
				if not whole(z,-128,127):return fail("Native corner height is outside signed range.")
			var span:int=int(r.corners.max())-int(r.corners.min())
			var limit:=(8 if native_steps else 4) if cells.has(p) and not cells[p].solid else (255 if native_steps else 16)
			if artistic:pass
			elif native_steps and cells.has(p) and not cells[p].solid:
				if not native_open_edges(r.corners) and not seen_walk.has(p):return fail("Independent open relief exceeds the eight-unit axis edge limit.")
			elif span>limit:return fail("Independent corner rise exceeds %d on this cell."%limit)
			independent[p]=r.corners
	if not doc.spawn.is_empty():
		var spawn:Dictionary=doc.spawn
		if spawn.size()!=3 or not spawn.has_all(["x2","y2","facing"]) or not whole(spawn.x2,2,2*(w-2)) or not whole(spawn.y2,2,2*(h-2)) or not whole(spawn.facing,0,7) or not open_footprint(cells,int(spawn.x2),int(spawn.y2)):return fail("Spawn must fit on authored open floor.")
	var links:Dictionary={}
	var link_count:=0
	for row in doc.new_exits:
		if not row is Dictionary or row.size()!=6+int(row.has("branches"))+int(row.has("gate")) or not row.has_all(["x","y","area","x2","y2","facing"]) or not valid_position(row,w,h) or not exit_destination_fields(row,int(doc.target_area)==CUSTOM_SLOT and row.get("gate",{}) is Dictionary and row.get("gate",{}).has("source_exit")):
			return fail("Invalid authored exit.")
		var key:=Vector2i(row.x,row.y)
		if links.has(key) or not cells.has(key) or cells[key].solid:return fail("An exit needs a unique authored open floor.")
		if row.has("gate"):
			var g:Variant=row.gate
			if not g is Dictionary or g.size()!=3+int(g.has("source_exit"))+int(g.has("span"))+int(g.has("relief")) or not g.has_all(["side","z","code"]) or not whole(g.side,1,4) or not whole(g.z,-128 if doc.has("corner_cells") else base_height,127) or not whole(g.code,0xa1,0xa3) or (int(g.code)==0xa2 and (not g.has("source_exit") or int(doc.target_area)!=CUSTOM_SLOT)) or (row.has("branches") and (not g.has("source_exit") or int(doc.target_area)!=CUSTOM_SLOT)) or doc.has("elevations") or not whole(g.get("span",2),1,9) or (int(g.get("span",2)) not in [2,3] and (not g.has("source_exit") or int(doc.target_area)!=CUSTOM_SLOT)) or (g.has("relief") and (g.relief!=true or not doc.has("corner_cells") or not g.has("source_exit"))):return fail("Grouped gates require native A1/A3 or original-reference A2 geometry; conditional groups need exact original source proof.")
			if g.has("source_exit"):
				var p:Variant=g.source_exit
				if not p is Dictionary or p.size()!=3 or not p.has_all(["area","row","source_sha256"]) or not whole(p.area,0,199) or not whole(p.row,0,255) or not p.source_sha256 is String or p.source_sha256.length()!=64 or not (IDs.native(int(row.area)) or (int(row.area)==CUSTOM_SLOT and int(doc.target_area)==CUSTOM_SLOT)):return fail("Invalid original exit reference.")
		var alternatives:Variant=row.get("branches",[])
		if not alternatives is Array or alternatives.size()>8 or (row.has("branches") and alternatives.is_empty()):return fail("Expected 1-8 ordered exit alternatives.")
		var tags:Dictionary={}
		for branch in alternatives:
			if not branch is Dictionary or branch.size()!=5 or not branch.has_all(["condition","area","x2","y2","facing"]) or not exit_destination_fields(branch,int(doc.target_area)==CUSTOM_SLOT and row.get("gate",{}) is Dictionary and row.get("gate",{}).has("source_exit")) or not Records.valid_authored_condition(branch.condition) or int(branch.condition)>=0x4000 or tags.has(int(branch.condition)):
				return fail("Invalid or duplicate exit flag alternative.")
			tags[int(branch.condition)]=true
		link_count+=1+alternatives.size()
		if link_count>128:return fail("Total exit alternatives and fallbacks exceed 128.")
		for destination:Dictionary in exit_destinations(row):
			if int(destination.area)==int(doc.target_area) and not destination.get("gate",{}).has("source_exit") and not open_footprint(cells,int(destination.x2),int(destination.y2)):return fail("Exit points outside authored open floor.")
		if not doc.spawn.is_empty() and Vector2i(int(doc.spawn.x2)/2,int(doc.spawn.y2)/2)==key:return fail("Spawn cannot be on an exit trigger.")
		links[key]=row
	# Directional gates are a true perpendicular pair, not two independent exits.
	var gate_approaches:Dictionary={}
	for key:Vector2i in links:
		var row:Dictionary=links[key]
		if not row.has("gate"):continue
		var delta:=gate_delta(int(row.gate.side))
		var tangent:=Vector2i(abs(delta.y),abs(delta.x))
		var group:=gate_group(doc.new_exits,row)
		if group.size()!=int(row.gate.get("span",2)):return fail("Grouped gate needs its exact contiguous trigger span.")
		var approach:=key+delta
		if not cells.has(approach) or cells[approach].solid or links.has(approach) or gate_approaches.has(approach):return fail("Grouped gate needs its own adjacent open approach.")
		gate_approaches[approach]=true
	if doc.has("inbound_links"):
		if int(doc.target_area)!=CUSTOM_SLOT or not doc.inbound_links is Array or doc.inbound_links.is_empty() or doc.inbound_links.size()>128:return fail("Inbound links require a custom ONLINE AREA and 1-128 source references.")
		var seen_inbound:Dictionary={}
		for r in doc.inbound_links:
			if not r is Dictionary or r.size()!=7 or not r.has_all(["source_area","row","source_sha256","original_target","x2","y2","facing"]) or not whole(r.source_area,0,199) or not whole(r.original_target,0,199) or not whole(r.row,0,255) or not r.source_sha256 is String or r.source_sha256.length()!=64 or not whole(r.x2,2,2*(w-2)) or not whole(r.y2,2,2*(h-2)) or not whole(r.facing,0,7):
				return fail("Invalid source-bound inbound exit.")
			var key:=Vector2i(r.source_area,r.row)
			if seen_inbound.has(key):return fail("Duplicate inbound source exit.")
			seen_inbound[key]=true
	if doc.has("interactions"):
		var signs:=validate_interactions(doc.interactions,cells,doc.spawn,doc.new_exits,w,h)
		if not signs.ok:return signs
	var native:=layout(doc,s)
	var bytes:=PackedByteArray()
	var shift:int=native.tiles-s.tiles
	# Preserve the original carrier prefix length on shrink; on expansion,
	# relocate the complete original descriptor/UV tail into a larger base.
	var base_size:=int(s.bundle.size())+maxi(0,shift)
	if ((base_size+3)&~3)+4+w*h>MAX_BYTES:return fail("Expanded grid exceeds native map arena.")
	bytes.resize(base_size)
	for i in 0x30:bytes[i]=s.bundle[i]
	for i in range(s.tiles,s.bundle.size()):bytes[i+shift]=s.bundle[i]
	for offset in [4,6,8,10,12,14,16,18]:
		var uv:=int(s.bundle.decode_u16(offset))*4
		if uv<s.tiles or uv>s.bundle.size():return fail("Unsupported source UV section boundary.")
		bytes.encode_u16(offset,(uv+shift)/4)
	bytes[0]=w;bytes[1]=h
	bytes.encode_u16(2,native.grid/4)
	bytes.encode_u16(0x14,native.code/4)
	# Remove all inherited geometry and code, including every original trigger.
	for i in w*h:
		for k in 4:bytes.encode_s8(0x30+4*i+k,void_height)
		bytes[native.code+i]=0x10
		bytes.encode_u16(native.grid+2*i,0)
	for key:Vector2i in independent:
		var i:=key.y*w+key.x
		for k in 4:bytes.encode_s8(0x30+4*i+k,int(independent[key][k]))
	for key:Vector2i in cells:
		var i:=key.y*w+key.x
		var corners:Array[int]=[]
		for k in 4:
			var g:Dictionary=links.get(key,{}).get("gate",{})
			var z:int=independent[key][k] if independent.has(key) else terraces.get(key,heights.get(key+Vector2i(k&1,k>>1),base_height))
			corners.append(z if g.get("relief",false) else int(g.get("z",z)))
		# Original solid mountains regularly have four/eight-unit slopes.
		# Keep the existing walkable rise gate; permit eight only for
		# explicitly solid authored floor, never for a spawn or exit.
		var rise_limit:=(255 if native_steps else (16 if doc.has("corner_cells") else 8)) if bool(cells[key].solid) and not links.has(key) else (8 if native_steps else (4 if doc.has("corner_cells") else 2))
		if artistic:pass
		elif native_steps and (not bool(cells[key].solid) or links.has(key)):
			if not native_open_edges(corners) and (not seen_walk.has(key) or links.has(key)):return fail("Slope exceeds eight native units on an axis edge.")
		elif corners.max()-corners.min()>rise_limit:return fail("Slope exceeds the native terrain rise budget (%d corner units per cell)."%rise_limit)
		for k in 4:bytes.encode_s8(0x30+4*i+k,corners[k])
		bytes.encode_u16(native.grid+2*i,int(cells[key].tile))
		bytes[native.code+i]=int(links[key].get("gate",{}).get("code",0xa1)) if links.has(key) else (0x10 if cells[key].solid else 0)
	# Party_ClassifyStepCell requires a walkable C0 threshold behind
	# the A1 link. Derive approaches from neighboring authored open floor.
	for key:Vector2i in links:
		var approaches:=0
		var directions:Array=[gate_delta(int(links[key].gate.side))] if links[key].has("gate") else [Vector2i.LEFT,Vector2i.RIGHT,Vector2i.UP,Vector2i.DOWN]
		for delta in directions:
			var adjacent:Vector2i=key+delta
			if not cells.has(adjacent) or cells[adjacent].solid or links.has(adjacent):continue
			bytes[native.code+adjacent.y*w+adjacent.x]=0xc0
			approaches+=1
		if approaches==0:return fail("An authored exit needs an adjacent open approach.")
	# Native record interpreters stop on a zero word; no source scene geometry,
	# opcode stream, palette-cycle list or cell patches survive blank authoring.
	var tail:=(bytes.size()+3)&~3
	if tail+4+w*h>MAX_BYTES:return fail("Blank geometry exceeds native map arena.")
	bytes.resize(tail+4+w*h)
	for offset in [0x20,0x22,0x24,0x28]:bytes.encode_u16(offset,tail/4)
	bytes.encode_u16(0x2a,(tail+4)/4)
	var authored:=s.duplicate()
	authored.bundle=bytes
	authored.width=w;authored.height=h
	if not Records.scan(authored).ok:return fail("Blank scene list failed structural validation.")
	var unsafe:=0
	if doc.has("corner_cells"):
		for key:Vector2i in cells:
			if cells[key].solid:continue
			for d in [Vector2i.RIGHT,Vector2i.DOWN]:
				var other:Vector2i=key+d
				if not cells.has(other) or cells[other].solid:continue
				var p:=key.y*w+key.x;var q:=other.y*w+other.x
				var a:Array=[1,3] if d.x else [2,3]
				var unequal:=bytes.decode_s8(48+4*p+a[0])!=bytes.decode_s8(48+4*q) or bytes.decode_s8(48+4*p+a[1])!=bytes.decode_s8(48+4*q+(2 if d.x else 1))
				if unequal and (not native_steps or links.has(key) or links.has(other)) and not ((links.get(key,{}).has("gate") and gate_delta(int(links[key].gate.side))==d) or (links.get(other,{}).has("gate") and gate_delta(int(links[other].gate.side))==-d)):unsafe+=1
	return {"ok":true,"bundle":bytes,"setup":PackedByteArray(),"actors":[],"exits":[],"borrowed":[],"borrowed_floors":[],"blank_draft":true,"relief_unsafe_seams":unsafe}

# Native field movement samples each edge and checks step height; a diagonal
# corner span alone is not a traversability bound. Mount Glaus (20,54)
# spans nine diagonally but its four axis edges rise at most six.
static func native_open_edges(c:Array)->bool:
	return absi(int(c[1])-int(c[0]))<=8 and absi(int(c[2])-int(c[0]))<=8 and absi(int(c[3])-int(c[1]))<=8 and absi(int(c[3])-int(c[2]))<=8

static func canonical(doc:Dictionary)->Dictionary:
	var out:=doc.duplicate(true)
	out.erase("design_override")
	for key in ["version","target_area","base_area"]:out[key]=int(out[key])
	if out.has("base_height"):out.base_height=int(out.base_height)
	if out.has("void_height"):out.void_height=int(out.void_height)
	for field in ["terraces","wall_tiles"]:
		if not out.has(field):continue
		for row in out[field]:
			for key in row:
				if key not in ["source_sha256","suppressed"]:row[key]=int(row[key])
		out[field].sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and (a.x<b.x or (a.x==b.x and int(a.get("side",0))<int(b.get("side",0))))))
	if out.has("corner_cells"):
		for r in out.corner_cells:
			r.x=int(r.x);r.y=int(r.y)
			for k in 4:r.corners[k]=int(r.corners[k])
		out.corner_cells.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
	if out.has("source_walk_cells"):
		for row in out.source_walk_cells:
			for key in ["x","y","area","sx","sy","z"]:row[key]=int(row[key])
		out.source_walk_cells.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
	if out.has("source_actor_refs"):
		for row in out.source_actor_refs:
			for key in ["area","offset","x2","y2"]:row[key]=int(row[key])
		out.source_actor_refs.sort_custom(func(a,b):return JSON.stringify(a,"",true,true)<JSON.stringify(b,"",true,true))
	if out.has("source_effect_refs"):
		for row in out.source_effect_refs:
			for key in ["area","offset","x","y"]:row[key]=int(row[key])
			if row.has("lift"):
				row.lift=int(row.lift)
				if row.lift==0:row.erase("lift")
			if row.has("turn"):
				row.turn=int(row.turn)
				if row.turn==0:row.erase("turn")
		out.source_effect_refs.sort_custom(func(a,b):return JSON.stringify(a,"",true,true)<JSON.stringify(b,"",true,true))
	if out.has("source_width_regions"):
		for row in out.source_width_regions:
			for key in ["area","sx","sy","dx","dy","w","h","z"]:row[key]=int(row[key])
		out.source_width_regions.sort_custom(func(a,b):return JSON.stringify(a,"",true,true)<JSON.stringify(b,"",true,true))
	if out.has("dimensions"):
		for key in ["width","height"]:out.dimensions[key]=int(out.dimensions[key])
	if out.has("camera_bounds"):
		for key in ["x0","y0","x1","y1"]:out.camera_bounds[key]=int(out.camera_bounds[key])
	for row in out.blank_cells:
		for key in ["x","y","tile"]:row[key]=int(row[key])
	out.blank_cells.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
	if out.has("elevations"):
		for row in out.elevations:
			for key in ["x","y","z"]:row[key]=int(row[key])
		out.elevations.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
	if out.has("borrowed_tiles"):
		for row in out.borrowed_tiles:
			for key in ["x","y","area","offset"]:row[key]=int(row[key])
			if row.has("orientation"):row.orientation=int(row.orientation)
			if row.has("join"):row.join=row.join.map(func(v):return int(v))
			if row.has("blend"):row.blend=load("res://cross_area_blend.gd").canonical(row.blend)
		out.borrowed_tiles.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
	for key in out.spawn:out.spawn[key]=int(out.spawn[key])
	for placement in out.composites:
		placement.x=int(placement.x)
		placement.y=int(placement.y)
		if placement.has("condition"):placement.condition=int(placement.condition)
		var template:Dictionary=placement.template
		for key in ["version","width","height","anchor_x","anchor_y","facing","collision_width","collision_height"]:template[key]=int(template[key])
		template.elevation=float(template.elevation) if (template.has("native_mesh") or template.has("authored_surface")) and float(template.elevation)!=floor(float(template.elevation)) else int(template.elevation)
		for field in ["native_side","native_billboard","native_vegetation"]:
			if template.has(field):template[field]=int(template[field])
		for piece in template.pieces:
			for key in ["area","offset","category","x","y"]:piece[key]=int(piece[key])
		if template.has("authored_lift"):
			for key in ["area","x","y","height"]:template.authored_lift[key]=int(template.authored_lift[key])
		if template.has("native_mesh"):
			for face in template.native_mesh:
				for key in face:face[key]=int(face[key])
		if template.has("authored_footprint"):
			for cell in template.authored_footprint:
				cell[0]=int(cell[0]);cell[1]=int(cell[1])
		if template.has("authored_alpha_modes"):
			for i in template.authored_alpha_modes.size():template.authored_alpha_modes[i]=int(template.authored_alpha_modes[i])
		if template.has("authored_uv"):
			for uv in template.authored_uv:
				for i in 4:uv[i]=int(uv[i])
		if template.has("authored_mesh"):
			for face in template.authored_mesh:
				for vertex in face:
					for i in 3:vertex[i]=int(vertex[i])
	for row in out.new_exits:
		for key in ["x","y","area","x2","y2","facing"]:row[key]=int(row[key])
		if row.has("gate"):
			for key in ["side","z","code"]:row.gate[key]=int(row.gate[key])
			if row.gate.has("span"):row.gate.span=int(row.gate.span)
			if row.gate.has("source_exit"):
				row.gate.source_exit.area=int(row.gate.source_exit.area);row.gate.source_exit.row=int(row.gate.source_exit.row)
		for branch in row.get("branches",[]):
			for key in branch:branch[key]=int(branch[key])
	out.new_exits.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
	if out.has("inbound_links"):
		for row in out.inbound_links:
			for key in row:
				if key!="source_sha256":row[key]=int(row[key])
		out.inbound_links.sort_custom(func(a,b):return a.source_area<b.source_area or (a.source_area==b.source_area and a.row<b.row))
	if out.has("zone_settings"):
		for key in ["rate","music_area"]:out.zone_settings[key]=int(out.zone_settings[key])
		for zone in out.zone_settings.zones:
			for key in zone:zone[key]=int(zone[key])
		out.zone_settings.zones.sort_custom(func(a,b):return a.y0<b.y0 or (a.y0==b.y0 and a.x0<b.x0))
	if out.has("interactions"):
		for item in out.interactions:
			item.x=int(item.x);item.y=int(item.y)
			if item.has("condition"):item.condition=int(item.condition)
		out.interactions.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
	return out

static func paint(doc:Dictionary,s:Dictionary,points:Array[Vector2i],tile:int,erase:bool)->Dictionary:
	var known:=Paint.inventory(s)
	if not erase and not (int(known.get(tile,0))&1):return fail("Choose a native floor-only terrain descriptor from AREA009.")
	var candidate:=doc.duplicate(true)
	var cells:Dictionary={}
	for row in candidate.blank_cells:cells[Vector2i(row.x,row.y)]=row
	var foreign:Dictionary={}
	for row in candidate.get("borrowed_tiles",[]):foreign[Vector2i(row.x,row.y)]=row
	var changed:=0
	var skipped:=0
	var size:=dimensions(doc,s)
	for pos in points:
		if pos.x<1 or pos.y<1 or pos.x>=size.x-1 or pos.y>=size.y-1:skipped+=1;continue
		var had_foreign:=foreign.erase(pos)
		if erase:
			if cells.erase(pos):changed+=1
		else:
			var row:Dictionary={"x":pos.x,"y":pos.y,"tile":tile,"solid":cells.get(pos,{}).get("solid",false)}
			if row!=cells.get(pos,{}) or had_foreign:cells[pos]=row;changed+=1
	candidate.blank_cells=cells.values()
	if foreign.is_empty():
		candidate.erase("borrowed_tiles")
		candidate.version=9 if candidate.has("elevations") else 7
	else:
		candidate.borrowed_tiles=foreign.values()
		candidate.version=9 if candidate.has("elevations") else 8
	if candidate.has("interactions"):candidate.version=11
	elif candidate.has("zone_settings"):candidate.version=10
	var result:=compile(candidate,s)
	return {"ok":true,"document":canonical(candidate),"bundle":result.bundle,"changed":changed,"skipped":skipped} if result.ok else result

## Translate the complete authored height plane, preserving relative relief.
## Void cells share the plane but stay unrendered and nonwalkable.
static func set_base_height(doc:Dictionary,s:Dictionary,height:int)->Dictionary:
	if not whole(height,-128,127):return fail("Native corner height is -128 to 127.")
	var candidate:=doc.duplicate(true)
	var old:=int(doc.get("base_height",0))
	if height==0:candidate.erase("base_height")
	else:candidate.base_height=height
	if candidate.has("void_height"):
		candidate.void_height=int(candidate.void_height)+height-old
		if not whole(candidate.void_height,-128,127):return fail("Base translation would overflow void height.")
	for t in candidate.get("terraces",[]):
		t.z=int(t.z)+height-old
		if not whole(t.z,-128,127):return fail("Base translation would overflow terrace.")
	for row in candidate.new_exits:
		if row.has("gate"):
			row.gate.z=int(row.gate.z)+height-old
			if not whole(row.gate.z,-128,127):return fail("Base translation would overflow gate.")
	for r in candidate.get("corner_cells",[]):
		for k in 4:
			r.corners[k]=int(r.corners[k])+height-old
			if not whole(r.corners[k],-128,127):return fail("Base translation would overflow independent corner height.")
	for v:Dictionary in candidate.get("elevations",[]):
		v.z=int(v.z)+height-old
		if not whole(v.z,-128,127):return fail("Base translation would overflow a native corner height.")
	var result:=compile(candidate,s)
	return {"ok":true,"document":canonical(candidate),"bundle":result.bundle} if result.ok else result

## Absolute solid terrace authoring. This deliberately does not weld cliffs
## into walkable slopes; a draft may have unpainted wall sides until activation.
static func set_terraces(doc:Dictionary,s:Dictionary,points:Array[Vector2i],z:int,void_z:int)->Dictionary:
	if doc.has("corner_cells"):return fail("Use independent corner relief for this mixed terrain draft.")
	var candidate:=doc.duplicate(true)
	var base:=int(doc.get("base_height",0))
	if not whole(z,base,127) or not whole(void_z,-128,base):return fail("Terrace and void heights are outside range.")
	if void_z==base:candidate.erase("void_height")
	else:candidate.void_height=void_z
	var rows:Dictionary={}
	for t in candidate.get("terraces",[]):rows[Vector2i(t.x,t.y)]=t
	for p in points:
		if z==base:rows.erase(p)
		else:rows[p]={"x":p.x,"y":p.y,"z":z}
	if rows.is_empty():candidate.erase("terraces")
	else:candidate.terraces=rows.values()
	var result:=compile(candidate,s)
	return {"ok":true,"document":canonical(candidate),"bundle":result.bundle} if result.ok else result

static func edit_heights(doc:Dictionary,s:Dictionary,points:Array[Vector2i],corners:Array,restore:bool=false)->Dictionary:
	if doc.has("corner_cells"):return set_cell_relief(doc,s,points,corners,-1,restore)
	if not restore:
		if corners.size()!=4:return fail("Expected four signed height corners.")
		for z in corners:
			if not whole(z,-128,127):return fail("Native corner height range is -128 to 127.")
	var painted:Dictionary={}
	for row in doc.blank_cells:painted[Vector2i(row.x,row.y)]=true
	var requested:Dictionary={}
	for p in points:
		if not painted.has(p):return fail("Height edits need painted floor.")
		for k in 4:
			var pos:=p+Vector2i(k&1,k>>1)
			var value:=int(doc.get("base_height",0)) if restore else int(corners[k])
			if requested.has(pos) and requested[pos]!=value:return fail("Conflicting shared heights. Use matching plateau corners or edit one slope.")
			requested[pos]=value
	var base_height:=int(doc.get("base_height",0))
	var heights:Dictionary={}
	for row in doc.get("elevations",[]):heights[Vector2i(row.x,row.y)]=int(row.z)
	for p in requested:
		if requested[p]==base_height:heights.erase(p)
		else:heights[p]=requested[p]
	var candidate:=doc.duplicate(true)
	candidate.elevations=[]
	for p:Vector2i in heights:candidate.elevations.append({"x":p.x,"y":p.y,"z":heights[p]})
	if candidate.elevations.is_empty():
		candidate.erase("elevations")
		candidate.version=8 if candidate.has("borrowed_tiles") else 7
	else:candidate.version=9
	if candidate.has("interactions"):candidate.version=11
	elif candidate.has("zone_settings"):candidate.version=10
	var result:=compile(candidate,s)
	return {"ok":true,"document":canonical(candidate),"bundle":result.bundle} if result.ok else result

## Independent height authoring: rendered or unrendered cell corners.
## Converting a welded/terrace document preserves all existing heights.
static func set_cell_relief(doc:Dictionary,s:Dictionary,points:Array[Vector2i],corners:Array,solid_mode:int=-1,restore:bool=false,native_steps:bool=false)->Dictionary:
	if points.is_empty() or solid_mode not in [-1,0,1] or (not restore and corners.size()!=4):return fail("Choose cells and four signed corner heights.")
	var patch:Dictionary={}
	for p in points:patch[p]={"corners":corners,"solid":solid_mode,"restore":restore}
	return set_cell_relief_patch(doc,s,patch,native_steps)

static func set_cell_relief_patch(doc:Dictionary,s:Dictionary,patch:Dictionary,native_steps:bool=false,walk_updates:Array=[],source_border:bool=false)->Dictionary:
	if patch.is_empty():return fail("Choose at least one corner cell.")
	var candidate:=doc.duplicate(true)
	var size:=dimensions(doc,s)
	var painted:Dictionary={}
	for row in candidate.blank_cells:painted[Vector2i(row.x,row.y)]=row
	var rows:Dictionary={}
	for row in doc.get("corner_cells",[]):rows[Vector2i(row.x,row.y)]=row
	var base:=int(doc.get("base_height",0))
	var void_z:=int(doc.get("void_height",base))
	if doc.has("elevations") or doc.has("terraces"):
		var old:=compile(doc,s)
		if not old.ok:return old
		for y in range(1,size.y-1):
			for x in range(1,size.x-1):
				var p:=Vector2i(x,y)
				var z:Array[int]=[]
				for k in 4:z.append(old.bundle.decode_s8(48+4*(y*size.x+x)+k))
				var default_z:=base if painted.has(p) else void_z
				if z!=[default_z,default_z,default_z,default_z]:rows[p]={"x":x,"y":y,"corners":z}
		candidate.erase("elevations");candidate.erase("terraces")
		candidate.version=11 if candidate.has("interactions") else (10 if candidate.has("zone_settings") else (8 if candidate.has("borrowed_tiles") else 7))
	for p:Vector2i in patch:
		var row:Dictionary=patch[p]
		var corners:Array=row.corners
		var solid_mode:int=row.solid
		var restore:bool=row.restore
		if solid_mode not in [-1,0,1] or (not restore and corners.size()!=4):return fail("Choose four signed corner heights.")
		for height in corners:
			if not whole(height,-128,127):return fail("Native corner height is outside signed range.")
		if p.x<1 or p.y<1 or p.x>=size.x-1 or p.y>=size.y-1:
			if not (source_border and native_steps and solid_mode==-1 and source_border_region(candidate,p,size.x,size.y)):return fail("Corner relief must stay inside the native border.")
		if solid_mode==0 and not painted.has(p):return fail("A void cell must remain blocked.")
		if solid_mode>=0 and painted.has(p):painted[p].solid=solid_mode==1
		var z:=base if painted.has(p) else void_z
		var values:Array=[z,z,z,z] if restore else corners.duplicate()
		if values==[z,z,z,z]:rows.erase(p)
		else:rows[p]={"x":p.x,"y":p.y,"corners":values}
	candidate.blank_cells=painted.values()
	if rows.is_empty():
		candidate.erase("corner_cells");candidate.erase("native_steps")
	else:
		candidate.corner_cells=rows.values()
		if native_steps:candidate.native_steps=true
	if not walk_updates.is_empty():
		var refs:Dictionary={}
		for ref in candidate.get("source_walk_cells",[]):refs[Vector2i(ref.x,ref.y)]=ref
		for ref in walk_updates:refs[Vector2i(ref.x,ref.y)]=ref
		candidate.source_walk_cells=refs.values()
	var checked:=compile(candidate,s)
	if not checked.ok:return checked
	if candidate.has("wall_tiles"):
		candidate.wall_tiles=candidate.wall_tiles.filter(func(r):return Records.edge(checked.bundle,size.x,size.y,int(r.x),int(r.y),int(r.side)==2))
		if candidate.wall_tiles.is_empty():candidate.erase("wall_tiles")
	return {"ok":true,"document":canonical(candidate),"bundle":checked.bundle}

static func set_solid(doc:Dictionary,s:Dictionary,x:int,y:int,solid:bool)->Dictionary:
	var candidate:=doc.duplicate(true)
	for row in candidate.blank_cells:
		if int(row.x)==x and int(row.y)==y:
			row.solid=solid
			if candidate.has("source_walk_cells"):
				candidate.source_walk_cells=candidate.source_walk_cells.filter(func(r):return Vector2i(r.x,r.y)!=Vector2i(x,y))
				if candidate.source_walk_cells.is_empty():candidate.erase("source_walk_cells")
			var compiled:=compile(candidate,s)
			return {"ok":true,"document":canonical(candidate),"bundle":compiled.bundle} if compiled.ok else compiled
	return fail("Paint a floor before assigning its collision.")

static func define_spawn(doc:Dictionary,s:Dictionary,x2:int,y2:int,facing:int)->Dictionary:
	var candidate:=doc.duplicate(true)
	candidate.spawn={"x2":x2,"y2":y2,"facing":facing}
	var compiled:=compile(candidate,s)
	return {"ok":true,"document":canonical(candidate),"bundle":compiled.bundle} if compiled.ok else compiled

static func gate_delta(side:int)->Vector2i:
	return [Vector2i.ZERO,Vector2i.LEFT,Vector2i.RIGHT,Vector2i.UP,Vector2i.DOWN][clampi(side,0,4)]

static func same_destination(a:Dictionary,b:Dictionary)->bool:
	for key in ["area","x2","y2","facing"]:
		if int(a.get(key,-1))!=int(b.get(key,-2)):return false
	return true

## Find only the contiguous group, including its anchor and all members.
static func gate_group(rows:Array,row:Dictionary)->Array[Vector2i]:
	var p:=Vector2i(row.x,row.y)
	var delta:=gate_delta(int(row.gate.side))
	var tangent:=Vector2i(abs(delta.y),abs(delta.x))
	var matching:Dictionary={}
	for r in rows:
		if r.get("gate",{})==row.gate and same_destination(row,r) and r.get("branches",[])==row.get("branches",[]):matching[Vector2i(r.x,r.y)]=true
	while matching.has(p-tangent):p-=tangent
	var group:Array[Vector2i]=[]
	while matching.has(p):
		group.append(p);p+=tangent
	return group

## A grouped doorway is authored through one operation, including its
## contiguous trigger cells and directional native C0 approaches.
static func define_gate(doc:Dictionary,s:Dictionary,anchor:Vector2i,side:int,z:int,code:int,area:int,x2:int,y2:int,facing:int,source_exit:Dictionary={},span:int=2,relief:bool=false,branches:Array=[])->Dictionary:
	if side<1 or side>4 or span<1 or span>9 or (span not in [2,3] and (source_exit.is_empty() or int(doc.target_area)!=CUSTOM_SLOT)):return fail("Extended gate spans require exact original reference geometry.")
	var candidate:=doc.duplicate(true)
	var delta:=gate_delta(side)
	var tangent:=Vector2i(abs(delta.y),abs(delta.x))
	var gate:Dictionary={"side":side,"z":z,"code":code}
	if not source_exit.is_empty():gate.source_exit=source_exit.duplicate(true)
	if span!=2:gate.span=span
	if relief:gate.relief=true
	var old_pair:Array[Vector2i]=[]
	for row in doc.new_exits:
		if Vector2i(row.x,row.y)!=anchor or not row.has("gate"):continue
		old_pair=gate_group(doc.new_exits,row)
	candidate.new_exits=candidate.new_exits.filter(func(e):return Vector2i(e.x,e.y) not in old_pair)
	for i in span:
		var p:=anchor+i*tangent
		# Recreating a verified original doorway explicitly opens its native
		# trigger/approach footprint, which was blocked during relief authoring.
		if not source_exit.is_empty() and int(doc.target_area)==CUSTOM_SLOT:
			for cell in candidate.blank_cells:
				if Vector2i(cell.x,cell.y) in [p,p+delta]:cell.solid=false
		candidate.new_exits=candidate.new_exits.filter(func(e):return Vector2i(e.x,e.y)!=p)
		var entry:Dictionary={"x":p.x,"y":p.y,"area":area,"x2":x2,"y2":y2,"facing":facing,"gate":gate.duplicate()}
		if not branches.is_empty():entry.branches=branches.duplicate(true)
		candidate.new_exits.append(entry)
	var result:=compile(candidate,s)
	if not result.ok:return result
	# Changing a height can remove an exposed edge. Its texture reference no
	# longer has geometry to cover; keep every still-valid reference.
	if candidate.has("wall_tiles"):
		var size:=dimensions(candidate,s)
		candidate.wall_tiles=candidate.wall_tiles.filter(func(r):return Records.edge(result.bundle,size.x,size.y,int(r.x),int(r.y),int(r.side)==2))
		if candidate.wall_tiles.is_empty():candidate.erase("wall_tiles")
	return {"ok":true,"document":canonical(candidate),"bundle":result.bundle}

static func define_exit(doc:Dictionary,s:Dictionary,x:int,y:int,area:int,x2:int,y2:int,facing:int,remove:bool=false)->Dictionary:
	var candidate:=doc.duplicate(true)
	var removed:Array[Vector2i]=[Vector2i(x,y)]
	for row in doc.new_exits:
		if Vector2i(row.x,row.y)!=Vector2i(x,y) or not row.has("gate"):continue
		if not remove:return fail("Use the grouped gate tool to edit this doorway.")
		removed=gate_group(doc.new_exits,row)
	candidate.new_exits=candidate.new_exits.filter(func(e):return Vector2i(e.x,e.y) not in removed)
	if not remove:
		var row:Dictionary={"x":x,"y":y,"area":area,"x2":x2,"y2":y2,"facing":facing}
		for prior in doc.new_exits:
			if int(prior.x)==x and int(prior.y)==y and prior.has("branches"):row.branches=prior.branches.duplicate(true)
		candidate.new_exits.append(row)
	var compiled:=compile(candidate,s)
	if compiled.ok and remove and candidate.has("wall_tiles"):
		var size:=dimensions(candidate,s)
		candidate.wall_tiles=candidate.wall_tiles.filter(func(r):return Records.edge(compiled.bundle,size.x,size.y,int(r.x),int(r.y),int(r.side)==2))
		if candidate.wall_tiles.is_empty():candidate.erase("wall_tiles")
	return {"ok":true,"document":canonical(candidate),"bundle":compiled.bundle} if compiled.ok else compiled


static func set_exit_branches(doc:Dictionary,s:Dictionary,x:int,y:int,branches:Array)->Dictionary:
	var candidate:=doc.duplicate(true)
	for row in candidate.new_exits:
		if int(row.x)!=x or int(row.y)!=y:continue
		if row.has("gate"):return fail("Grouped gates currently have one shared destination.")
		if branches.is_empty():row.erase("branches")
		else:row.branches=branches.duplicate(true)
		var checked:=compile(candidate,s)
		return {"ok":true,"document":canonical(candidate),"bundle":checked.bundle} if checked.ok else checked
	return fail("Set the fallback exit before adding alternatives.")

## Build the independent EMI width payload consumed by Area_GetWidth at
## 0x80032000. Legal only on the flat authored canvas; native story maps
## keep their original table. Exit cells are not open reach cells, per
## Area_CellIsBlocked; their transition is dispatched separately.
static func width_table(bytes:PackedByteArray,w:int,h:int,code:int,grid:int,native_steps:bool=false)->PackedByteArray:
	var table:=PackedByteArray()
	table.resize((w*h+1)/2)
	var stride:=w+1
	var prefix:=PackedInt32Array()
	prefix.resize(stride*(h+1))
	for y in h:
		for x in w:
			var i:=y*w+x
			var blocked:=bytes[code+i] not in [0,0xc0] or bytes.decode_u16(grid+2*i)==0
			if native_steps and not blocked:
				var at:=48+4*i
				blocked=not native_open_edges([bytes.decode_s8(at),bytes.decode_s8(at+1),bytes.decode_s8(at+2),bytes.decode_s8(at+3)])
			prefix[(y+1)*stride+x+1]=int(blocked)+prefix[y*stride+x+1]+prefix[(y+1)*stride+x]-prefix[y*stride+x]
	# Each open rectangle must also contain no internal steep edge in step mode.
	var east:=PackedInt32Array();var south:=PackedInt32Array()
	if native_steps:
		east.resize(stride*(h+1));south.resize(stride*(h+1))
		for y in h:
			for x in w:
				var at:=48+4*(y*w+x)
				var ex:=x+1<w and (absi(bytes.decode_s8(at+1)-bytes.decode_s8(at+4))>2 or absi(bytes.decode_s8(at+3)-bytes.decode_s8(at+6))>2)
				var sy:=y+1<h and (absi(bytes.decode_s8(at+2)-bytes.decode_s8(at+4*w))>2 or absi(bytes.decode_s8(at+3)-bytes.decode_s8(at+4*w+1))>2)
				east[(y+1)*stride+x+1]=int(ex)+east[y*stride+x+1]+east[(y+1)*stride+x]-east[y*stride+x]
				south[(y+1)*stride+x+1]=int(sy)+south[y*stride+x+1]+south[(y+1)*stride+x]-south[y*stride+x]
	for y in h:
		for x in w:
			var extent:=0
			for n in range(1,5):
				if not _step_rect(prefix,east,south,stride,w,h,x,y,n,n):break
				extent=n
			var width_class:=0
			if extent>0:
				# Values 1..4 describe 1x1 with optional X/Y extensions,
				# 5..8 describe 2x2, etc. Class 13 is a conservative
				# native saturation for fully open 4x4 footprints.
				width_class=mini(13,4*(extent-1)+1+int(_step_rect(prefix,east,south,stride,w,h,x,y,extent+1,extent))+2*int(_step_rect(prefix,east,south,stride,w,h,x,y,extent,extent+1)))
			var i:=y*w+x
			if i&1:table[i/2]|=width_class
			else:table[i/2]=width_class<<4
	return table

## The native reach routine checks exact origin fractions, not just the
## authored cells. Use the same contract at manifest time as at native install.
static func intersect_width(a:int,b:int)->int:
	# The native nibble encodes a square extent and two independent axis extensions.
	# Numeric min is wrong for e.g. X-only class 2 vs Y-only class 3.
	if a==0 or b==0:return 0
	var ae:=(a-1)>>2;var be:=(b-1)>>2
	if ae<be:return a
	if be<ae:return b
	return 4*ae+1+((a-1)&(b-1)&3)

static func reach_zero(table:PackedByteArray,w:int,h:int,x2:int,y2:int)->bool:
	if x2<2 or y2<2 or x2>2*(w-2) or y2>2*(h-2):return false
	var index:int=(y2/2)*w+x2/2
	var cls:int=table[index/2]&15 if index&1 else table[index/2]>>4
	if cls>=5:return true
	if x2&1:return not (y2&1) and cls in [2,4]
	if y2&1:return cls in [3,4]
	return cls==1

static func _step_rect(prefix:PackedInt32Array,east:PackedInt32Array,south:PackedInt32Array,stride:int,w:int,h:int,x:int,y:int,dx:int,dy:int)->bool:
	if not _open_rect(prefix,stride,w,h,x,y,dx,dy):return false
	return east.is_empty() or ((dx==1 or _open_rect(east,stride,w,h,x,y,dx-1,dy)) and (dy==1 or _open_rect(south,stride,w,h,x,y,dx,dy-1)))

static func _open_rect(prefix:PackedInt32Array,stride:int,w:int,h:int,x:int,y:int,dx:int,dy:int)->bool:
	if x+dx>w or y+dy>h:return false
	return prefix[(y+dy)*stride+x+dx]-prefix[y*stride+x+dx]-prefix[(y+dy)*stride+x]+prefix[y*stride+x]==0

## Zone records control the original encounter cadence without replacing
## the resident AREA009 enemy formations. Music references an original
## fixed-cue area row, never audio data.
static func default_settings()->Dictionary:
	return {"rate":2,"music_area":-1,"zones":[]}

static func validate_settings(settings:Variant,w:int,h:int)->Dictionary:
	if not settings is Dictionary or settings.size()!=3 or not settings.has_all(["rate","music_area","zones"]) or not whole(settings.rate,0,6) or not whole(settings.music_area,-1,23) or int(settings.music_area) not in [-1,1,9,10,23] or not settings.zones is Array or settings.zones.size()>16:
		return fail("Invalid native encounter/music settings.")
	for i in settings.zones.size():
		var z:Variant=settings.zones[i]
		if not z is Dictionary or z.size()!=5 or not z.has_all(["x0","y0","x1","y1","rate"]) or not whole(z.x0,1,w-2) or not whole(z.x1,int(z.x0),w-2) or not whole(z.y0,1,h-2) or not whole(z.y1,int(z.y0),h-2) or not whole(z.rate,0,6):
			return fail("Invalid encounter rectangle.")
		for j in i:
			var a:Dictionary=settings.zones[j]
			if z.x0<=a.x1 and z.x1>=a.x0 and z.y0<=a.y1 and z.y1>=a.y0:return fail("Encounter rectangles must not overlap.")
	return {"ok":true}

static func set_settings(doc:Dictionary,s:Dictionary,settings:Dictionary,restore:bool=false)->Dictionary:
	var candidate:=doc.duplicate(true)
	if restore:
		candidate.erase("zone_settings")
		candidate.version=9 if candidate.has("elevations") else (8 if candidate.has("borrowed_tiles") else 7)
	else:
		candidate.zone_settings=settings.duplicate(true)
		candidate.version=10
	if candidate.has("interactions"):candidate.version=11
	var checked:=compile(candidate,s)
	return {"ok":true,"document":canonical(candidate),"bundle":checked.bundle} if checked.ok else checked

## Local declarative sign text. It contains no original game script or data.
static func valid_sign_text(value:Variant)->bool:
	if not value is String or value.is_empty() or value.length()>92:return false
	var lines:PackedStringArray=str(value).split("\n",true)
	if lines.size()<1 or lines.size()>3:return false
	for line:String in lines:
		if line.strip_edges().is_empty() or line.length()>30:return false
		for ch in line:
			if not "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 ?!.,-:'()".contains(ch):return false
	return true

static func validate_interactions(rows:Variant,cells:Dictionary,spawn:Dictionary,exits:Array,w:int,h:int)->Dictionary:
	if not rows is Array or rows.is_empty() or rows.size()>32:return fail("Expected 1-32 authored signs.")
	var seen:Dictionary={}
	for row in rows:
		if not row is Dictionary or row.size()!=3+int(row.has("condition")) or not row.has_all(["x","y","text"]) or not valid_position(row,w,h) or not valid_sign_text(row.text) or not Records.valid_authored_condition(row.get("condition",0x4001)):return fail("Signs need painted cells, a valid native condition and 1-3 text lines, 30 characters per line.")
		var pos:=Vector2i(row.x,row.y)
		if not cells.has(pos) or seen.has(pos):return fail("Sign must be on a unique painted floor.")
		seen[pos]=true
		if not spawn.is_empty() and pos.y==int(spawn.y2)/2 and pos.x in [int(spawn.x2)/2,int(spawn.x2)/2+1]:return fail("Signs cannot occupy player spawn cells.")
		for link:Dictionary in exits:
			if pos.distance_to(Vector2i(link.x,link.y))<=1.0:return fail("Signs cannot occupy an exit or its approach.")
	return {"ok":true}

static func set_interactions(doc:Dictionary,s:Dictionary,rows:Array)->Dictionary:
	var candidate:=doc.duplicate(true)
	if rows.is_empty():
		candidate.erase("interactions")
		candidate.version=10 if candidate.has("zone_settings") else (9 if candidate.has("elevations") else (8 if candidate.has("borrowed_tiles") else 7))
	else:
		candidate.interactions=rows.duplicate(true)
		candidate.version=11
	var checked:=compile(candidate,s)
	return {"ok":true,"document":canonical(candidate),"bundle":checked.bundle} if checked.ok else checked

static func migrate_to_custom(doc:Dictionary,source:Dictionary)->Dictionary:
	if int(doc.get("target_area",-1))!=SLOT or int(doc.get("version",0))<7:
		return fail("Only legacy authored blank AREA009 maps can be converted.")
	var candidate:=doc.duplicate(true)
	candidate.target_area=CUSTOM_SLOT
	for row:Dictionary in candidate.new_exits:
		if int(row.area)==SLOT:row.area=CUSTOM_SLOT
		for branch:Dictionary in row.get("branches",[]):
			if int(branch.area)==SLOT:branch.area=CUSTOM_SLOT
	var checked:=compile(candidate,source)
	return {"ok":true,"document":canonical(candidate)} if checked.ok else checked

## Batch authoring of standard static ONLINE exit triggers, not native
## scenario return-point execution. A selected solid rim is opened only where
## a real, welded ordinary approach already exists. Unreachable corners stay
## blocked. Existing grouped gates, spawn footprints and branches are kept.
static func _boundary_edge_welded(bytes:PackedByteArray,w:int,p:Vector2i,q:Vector2i)->bool:
	var d:=q-p
	var a:Array=([0,2] if d.x<0 else [1,3]) if d.x else ([0,1] if d.y<0 else [2,3])
	var b:Array=([1,3] if d.x<0 else [0,2]) if d.x else ([2,3] if d.y<0 else [0,1])
	for i in 2:
		if bytes.decode_s8(48+4*(p.y*w+p.x)+a[i])!=bytes.decode_s8(48+4*(q.y*w+q.x)+b[i]):return false
	return true

static func define_boundary_exits(doc:Dictionary,s:Dictionary,points:Array[Vector2i],area:int,x2:int,y2:int,facing:int)->Dictionary:
	if points.is_empty() or points.size()>4096:return fail("Select a bounded painted exit region.")
	if not exit_destination_fields({"area":area,"x2":x2,"y2":y2,"facing":facing}):return fail("Invalid exit destination.")
	var before:=compile(doc,s)
	if not before.ok:return before
	var size:=dimensions(doc,s);var w:=size.x
	var code:=int(before.bundle.decode_u16(0x14))*4
	var cells:Dictionary={};var selected:Dictionary={};var links:Dictionary={};var protected:Dictionary={}
	for row in doc.blank_cells:cells[Vector2i(row.x,row.y)]=row
	for p in points:selected[p]=true
	for row in doc.new_exits:links[Vector2i(row.x,row.y)]=true
	if not doc.spawn.is_empty():
		var spawn:=Vector2i(int(doc.spawn.x2)/2,int(doc.spawn.y2)/2)
		protected[spawn]=true;protected[spawn+Vector2i.RIGHT]=true
	if area==int(doc.target_area):
		for y in range(y2/2,(y2+1)/2+1):
			for x in range(x2/2,(x2+1)/2+1):protected[Vector2i(x,y)]=true
	var eligible:Dictionary={};var directions:=[Vector2i.LEFT,Vector2i.RIGHT,Vector2i.UP,Vector2i.DOWN]
	for p:Vector2i in selected:
		if p.x<1 or p.y<1 or p.x>=size.x-1 or p.y>=size.y-1 or not cells.has(p) or links.has(p) or protected.has(p):continue
		if int(before.bundle[code+p.y*w+p.x])==0xc0:continue
		var heights:Array[int]=[]
		for k in 4:heights.append(before.bundle.decode_s8(48+4*(p.y*w+p.x)+k))
		if heights.max()-heights.min()>(4 if doc.has("corner_cells") else 2):continue
		var approach:=false;var seam:=false
		for d:Vector2i in directions:
			var q:=p+d
			if not cells.has(q) or cells[q].solid:continue
			if not _boundary_edge_welded(before.bundle,w,p,q):seam=true
			if not selected.has(q) and not links.has(q) and int(before.bundle[code+q.y*w+q.x])==0:approach=true
		if approach and not seam:eligible[p]=true
	var clashes:Dictionary={}
	for p:Vector2i in eligible:
		for d in [Vector2i.RIGHT,Vector2i.DOWN]:
			var q:Vector2i=p+d
			if eligible.has(q) and not _boundary_edge_welded(before.bundle,w,p,q):clashes[p]=true;clashes[q]=true
	for p in clashes:eligible.erase(p)
	if eligible.is_empty():return fail("No selected rim cell has a welded, ordinary open approach. Existing exits and inaccessible corners remain unchanged.")
	var candidate:=doc.duplicate(true)
	for row in candidate.blank_cells:
		var p:=Vector2i(row.x,row.y)
		if eligible.has(p):row.solid=false
	for p:Vector2i in eligible:candidate.new_exits.append({"x":p.x,"y":p.y,"area":area,"x2":x2,"y2":y2,"facing":facing})
	var checked:=compile(candidate,s)
	if not checked.ok:return checked
	if int(checked.get("relief_unsafe_seams",0))>0:return fail("Boundary would leave an unwelded walking seam.")
	return {"ok":true,"document":canonical(candidate),"bundle":checked.bundle,"created":eligible.size(),"skipped":selected.size()-eligible.size()}
