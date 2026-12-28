extends RefCounted
## An editor-local, semantic selection. No native payload bytes are copied.
## Existing spawn, scenario, trigger and zone settings are never duplicated.
const C:=preload("res://area_codec.gd")
const Construction:=preload("res://region_construction_clipboard.gd")
const CORNERS:=[Vector2i.ZERO,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.ONE]

static func capture(doc:Dictionary,source:Dictionary,points:Array[Vector2i])->Dictionary:
	if int(doc.get("target_area",-1))==200 and int(doc.get("version",0))>=7:return Construction.capture(doc,source,points)
	if points.is_empty() or points.size()>4096:return C.fail("Select up to 4096 cells.")
	var merged:=C.materialize(doc,source)
	if not merged.ok:return merged
	var data:PackedByteArray=merged.bundle
	var size:=Vector2i(data[0],data[1])
	var selected:Dictionary={}
	var low:=points[0]
	for pos:Vector2i in points:
		if pos.x<1 or pos.y<1 or pos.x>=size.x-1 or pos.y>=size.y-1:return C.fail("Selection reaches outside native interior cells.")
		selected[pos]=true;low=low.min(pos)
	var known:=C.Paint.inventory(source)
	var mixed:=doc.has("corner_cells")
	var original_cells:Dictionary={}
	for row:Dictionary in doc.get("blank_cells",[]):original_cells[Vector2i(row.x,row.y)]=row
	var foreign:Dictionary={}
	for ref:Dictionary in doc.get("borrowed_tiles",[]):foreign[Vector2i(ref.x,ref.y)]=ref
	var cells:Array=[]
	var vertices:Dictionary={}
	for pos:Vector2i in selected:
		var index:int=pos.y*size.x+pos.x
		var tile:=data.decode_u16(4*data.decode_u16(2)+2*index)
		if not tile:continue
		if not (int(known.get(tile,0))&1):return C.fail("Selected source contains a linked wall/unsupported floor. Use a floor-only selection.")
		var code:int=data[4*data.decode_u16(0x14)+index]
		if int(doc.version)<7 and (code not in [0,0x10] or C.Paint.edge_mask(data,source.width,source.height,pos.x,pos.y)!=0):
			return C.fail("Original triggers, wall chains and unsupported collision must be excluded from a terrain selection.")
		var corners:Array[int]=[]
		for k in 4:
			var z:=data.decode_s8(48+4*index+k)
			var vertex:Vector2i=pos-low+CORNERS[k]
			if not mixed:
				if vertices.has(vertex) and vertices[vertex]!=z:return C.fail("Selected source has an unwelded cliff.")
				vertices[vertex]=z
			corners.append(z)
		var solid:bool=bool(original_cells[pos].solid) if original_cells.has(pos) else code==0x10
		if corners.max()-corners.min()>((16 if solid else 4) if mixed else 2):return C.fail("Selected slope exceeds native blank terrain rise.")
		var ref:Dictionary=foreign.get(pos,{"area":source.area,"source_sha256":source.source_sha256,"offset":source.tiles+4*tile})
		cells.append({"rel":pos-low,"local_tile":tile,"area":int(ref.area),"sha":str(ref.source_sha256),"offset":int(ref.offset),"solid":solid,"corners":corners})
		if ref.has("orientation"):cells[-1].orientation=int(ref.orientation)
		if ref.has("join"):cells[-1].join=ref.join.duplicate()
	if cells.is_empty():return C.fail("Selection contains no rendered floors.")
	var props:Array=[]
	for row:Dictionary in doc.get("composites",[]):
		var pos:=Vector2i(row.x,row.y)
		if selected.has(pos):
			var prop:Dictionary={"rel":pos-low,"template":row.template.duplicate(true)}
			if row.has("condition"):prop.condition=int(row.condition)
			props.append(prop)
	return {"ok":true,"source_area":source.area,"source_sha256":source.source_sha256,"cells":cells,"vertices":vertices,"props":props,"independent":mixed}

static func paste(doc:Dictionary,source:Dictionary,clip:Dictionary,anchor:Vector2i)->Dictionary:
	if clip.get("construction",false):return Construction.paste(doc,source,clip,anchor)
	if int(doc.get("target_area",-1))==200 and clip.get("ok",false):
		var points:Dictionary={}
		for row in clip.cells:points[anchor+row.rel]=true
		var guarded:=Construction.protect(doc,source,points)
		if not guarded.ok:return guarded
	if int(doc.get("version",0))<7 or source.area!=C.Blank.SLOT:return C.fail("Paste currently targets an authored blank AREA009 map.")
	if not clip.get("ok",false) or clip.get("cells",[]).is_empty():return C.fail("Copy a floor selection first.")
	var candidate:=doc.duplicate(true)
	var independent:bool=doc.has("corner_cells") or bool(clip.get("independent",false))
	var relief:Dictionary={}
	if independent:
		var before:=C.Blank.compile(doc,source)
		if not before.ok:return before
		var dim:=C.Blank.dimensions(doc,source)
		var base:=int(doc.get("base_height",0));var void_z:=int(doc.get("void_height",base))
		for y in range(1,dim.y-1):
			for x in range(1,dim.x-1):
				var p:=Vector2i(x,y);var i:=y*dim.x+x
				var z:Array[int]=[]
				for k in 4:z.append(before.bundle.decode_s8(48+4*i+k))
				var default_z:=base if before.bundle.decode_u16(4*before.bundle.decode_u16(2)+2*i) else void_z
				if z!=[default_z,default_z,default_z,default_z]:relief[p]={"x":x,"y":y,"corners":z}
		candidate.erase("terraces");candidate.erase("elevations")
	var cells:Dictionary={}
	for row:Dictionary in candidate.blank_cells:cells[Vector2i(row.x,row.y)]=row
	var foreign:Dictionary={}
	for row:Dictionary in candidate.get("borrowed_tiles",[]):foreign[Vector2i(row.x,row.y)]=row
	var heights:Dictionary={}
	for row:Dictionary in candidate.get("elevations",[]):heights[Vector2i(row.x,row.y)]=int(row.z)
	var anchors:Dictionary={}
	for row:Dictionary in candidate.composites:anchors[Vector2i(row.x,row.y)]=row
	var donors:Dictionary={}
	var tiles:Dictionary={}
	var native_known:=C.Paint.inventory(source)
	var size:=C.Blank.dimensions(doc,source)
	for row:Dictionary in clip.cells:
		var pos:Vector2i=anchor+row.rel
		if pos.x<1 or pos.y<1 or pos.x>=size.x-1 or pos.y>=size.y-1:return C.fail("Pasted region would exceed the native area.")
		var tile:=-1
		var area:=int(row.area)
		if area==source.area:
			if row.sha!=source.source_sha256:return C.fail("Clipboard source disc fingerprint does not match.")
			tile=int((int(row.offset)-int(source.tiles))/4)
			if int(row.offset)!=int(source.tiles)+4*tile or not (int(native_known.get(tile,0))&1):return C.fail("Clipboard native tile is not floor-only.")
			foreign.erase(pos)
		else:
			if not donors.has(area):
				var donor:=C.read_original(source.media_root,area)
				if not donor.ok:return donor
				donors[area]=donor
			var donor:Dictionary=donors[area]
			if donor.source_sha256!=row.sha:return C.fail("Clipboard donor disc fingerprint mismatch.")
			var key:=Vector2i(area,row.offset)
			if not tiles.has(key):tiles[key]=C.blank_floor_anchor(source,donor,int(row.offset))
			tile=int(tiles[key])
			if tile<1:return C.fail("Clipboard donor floor lacks a resident compatible descriptor.")
			# Preserve the exact former local geometry descriptor when the
			# source was an authored AREA009 borrowed-floor cell.
			if clip.source_area==source.area and clip.source_sha256==source.source_sha256:
				tile=int(row.local_tile)
			foreign[pos]={"x":pos.x,"y":pos.y,"area":area,"offset":int(row.offset),"source_sha256":str(row.sha)}
			if row.has("orientation"):foreign[pos].orientation=int(row.orientation)
			if row.has("join"):foreign[pos].join=row.join.duplicate()
		cells[pos]={"x":pos.x,"y":pos.y,"tile":tile,"solid":bool(row.solid)}
		if independent:
			var z:Array=row.get("corners",[])
			if z.size()!=4:return C.fail("Clipboard needs four corner values for mixed relief.")
			var base:=int(candidate.get("base_height",0))
			if z==[base,base,base,base]:relief.erase(pos)
			else:relief[pos]={"x":pos.x,"y":pos.y,"corners":z.duplicate()}
	for relative:Vector2i in clip.vertices:
		if independent:continue
		var pos:=anchor+relative
		var elevation:=int(clip.vertices[relative])
		if elevation==int(doc.get("base_height",0)):heights.erase(pos)
		else:heights[pos]=elevation
	var added:=0
	for prop:Dictionary in clip.props:
		var pos:Vector2i=anchor+prop.rel
		if anchors.has(pos):
			if anchors[pos].template==prop.template and int(anchors[pos].get("condition",0x4001))==int(prop.get("condition",0x4001)):continue
			return C.fail("A destination object already occupies a pasted anchor.")
		var placement:Dictionary={"x":pos.x,"y":pos.y,"template":prop.template.duplicate(true)}
		if prop.has("condition"):placement.condition=int(prop.condition)
		candidate.composites.append(placement)
		anchors[pos]=placement;added+=1
	candidate.blank_cells=cells.values()
	if foreign.is_empty():candidate.erase("borrowed_tiles")
	else:candidate.borrowed_tiles=foreign.values()
	if independent:
		candidate.erase("elevations")
		if relief.is_empty():candidate.erase("corner_cells")
		else:candidate.corner_cells=relief.values()
	elif heights.is_empty():candidate.erase("elevations")
	else:
		candidate.elevations=[]
		for pos:Vector2i in heights:candidate.elevations.append({"x":pos.x,"y":pos.y,"z":heights[pos]})
	C.normalize_schema(candidate)
	if independent and candidate.has("wall_tiles"):
		var intermediate:=C.Blank.compile(candidate,source)
		if not intermediate.ok:return intermediate
		candidate.wall_tiles=candidate.wall_tiles.filter(func(r):return C.Records.edge(intermediate.bundle,size.x,size.y,int(r.x),int(r.y),int(r.side)==2))
		if candidate.wall_tiles.is_empty():candidate.erase("wall_tiles")
	var merged:=C.materialize(candidate,source)
	if not merged.ok:return merged
	if not candidate.spawn.is_empty():
		var x2:=int(candidate.spawn.x2);var y2:=int(candidate.spawn.y2)
		if not C.Blank.reach_zero(merged.width_table,merged.bundle[0],merged.bundle[1],x2,y2) or not C.Blank.reach_zero(merged.width_table,merged.bundle[0],merged.bundle[1],x2+2,y2):return C.fail("Paste blocks an ONLINE spawn position.")
	return {"ok":true,"document":C.canonical(candidate),"bundle":merged.bundle,"cells":clip.cells.size(),"props":added}
