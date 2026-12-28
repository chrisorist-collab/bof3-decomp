extends RefCounted
## Standalone, reusable art-reference templates. Not a native map placement format.
const Codec:=preload("res://area_codec.gd")
const Inventory:=preload("res://asset_inventory.gd")
const NativeMesh:=preload("res://native_mesh.gd")
const FORMAT:="BOF3-COMPOSITE-REFERENCE"
static func new_document()->Dictionary:
	return {"format":FORMAT,"version":1,"serial":Codec.SERIAL,"name":"Untitled","width":8,"height":8,"anchor_x":0,"anchor_y":7,"elevation":0,"facing":0,"collision_width":1,"collision_height":1,"solid":false,"pieces":[]}

static func ref(source:Dictionary,fragment:Dictionary,x:int,y:int)->Dictionary:
	return {"area":source.area,"source_sha256":source.source_sha256,"offset":fragment.offset,"category":fragment.category,"x":x,"y":y}

static func set_piece(doc:Dictionary,x:int,y:int,piece:Dictionary)->Dictionary:
	var copy:=doc.duplicate(true)
	copy.pieces=copy.pieces.filter(func(p):return int(p.x)!=x or int(p.y)!=y)
	if not piece.is_empty():copy.pieces.append(piece)
	copy.pieces.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
	return copy

## The optional context is shared only by one compile_many call; each
## standalone validation uses a fresh snapshot as well.
static func validate(doc:Dictionary,media:String,context:Variant=null)->Dictionary:
	var keys:=new_document().keys()
	if not doc.has("solid"):keys.erase("solid")
	if doc.has("billboard"):
		keys.append("billboard")
		if not doc.billboard is bool or not doc.billboard:return Codec.fail("Invalid native billboard option.")
	if doc.has("native_side"):
		keys.append("native_side")
		if doc.get("solid",false) or doc.has("native_mesh") or doc.has("vegetation") or doc.has("billboard") or not Codec.integer(doc.native_side,48,Codec.MAX_MAP_BYTES-4):return Codec.fail("Invalid native side reference.")
	if doc.has("native_vegetation"):
		keys.append("native_vegetation")
		if not doc.get("vegetation",false) or not Codec.integer(doc.native_vegetation,48,Codec.MAX_MAP_BYTES-4):return Codec.fail("Invalid source vegetation reference.")
	if doc.has("native_billboard"):
		keys.append("native_billboard")
		if not doc.get("billboard",false) or doc.get("solid",false) or not Codec.integer(doc.native_billboard,48,Codec.MAX_MAP_BYTES-20):return Codec.fail("Invalid source-anchored billboard reference.")
	if doc.has("solid") and not doc.solid is bool:return Codec.fail("Invalid solid footprint option.")
	if doc.has("vegetation"):
		keys.append("vegetation")
		if not doc.vegetation is bool or not doc.vegetation or doc.get("billboard",false):return Codec.fail("Invalid whole native vegetation option.")
	if doc.has("authored_footprint"):
		keys.append("authored_footprint")
		if not doc.has("authored_mesh") or not doc.authored_footprint is Array or doc.authored_footprint.is_empty():return Codec.fail("Invalid authored footprint.")
	if doc.has("authored_mesh"):
		keys.append("authored_mesh")
		if doc.has("native_mesh") or doc.has("native_side") or doc.get("vegetation",false) or doc.get("billboard",false) or not doc.authored_mesh is Array or not doc.get("pieces",null) is Array or doc.authored_mesh.size()!=doc.pieces.size() or doc.authored_mesh.size()<1 or doc.authored_mesh.size()>128:
			return Codec.fail("Invalid original construction geometry.")
	if doc.has("authored_lift"):
		keys.append("authored_lift")
		var lift:Variant=doc.authored_lift
		if not doc.has("authored_mesh") or doc.get("solid",false) or doc.elevation!=0 or doc.has("authored_surface") or not lift is Dictionary or lift.size()!=5 or not lift.has_all(["area","source_sha256","x","y","height"]) or not Codec.integer(lift.area,0,199) or not lift.source_sha256 is String or not Codec.integer(lift.height,1,127) or not Codec.integer(lift.x,0,255) or not Codec.integer(lift.y,0,255):return Codec.fail("Invalid source-evidenced secondary deck height.")
	if doc.has("authored_surface"):
		keys.append("authored_surface")
		if not doc.authored_surface is bool or doc.authored_surface!=true or not doc.has("authored_mesh") or doc.get("solid",false) or int(doc.get("facing",0))!=0 or doc.has("authored_alpha_modes") or doc.has("authored_uv") or doc.has("authored_footprint") or doc.authored_mesh.size()!=1:return Codec.fail("Native water surfaces are one source-qualified non-solid plane.")
	if doc.has("authored_face_cull"):
		keys.append("authored_face_cull")
		if not doc.has("authored_mesh") or not doc.authored_face_cull is Array or doc.authored_face_cull.size()!=doc.authored_mesh.size() or not doc.authored_face_cull.all(func(v):return v is bool) or not doc.authored_face_cull.has(true):return Codec.fail("Outward face visibility must match authored geometry.")
	if doc.has("authored_alpha_modes"):
		keys.append("authored_alpha_modes")
		if not doc.has("authored_mesh") or not doc.authored_alpha_modes is Array or doc.authored_alpha_modes.size()!=doc.authored_mesh.size() or not doc.authored_alpha_modes.all(func(v):return Codec.integer(v,0,3)):return Codec.fail("Native alpha modes must match authored faces.")
	if doc.has("authored_uv"):
		keys.append("authored_uv")
		if not doc.has("authored_mesh") or not doc.authored_uv is Array or doc.authored_uv.size()!=doc.authored_mesh.size():return Codec.fail("Texture regions must match the authored face count.")
		for uv in doc.authored_uv:
			if not uv is Array or uv.size()!=4 or not uv.all(func(v):return Codec.integer(v,0,256)) or uv[0]>=uv[2] or uv[1]>=uv[3]:return Codec.fail("Invalid normalized texture region.")
	if doc.has("native_mesh"):
		keys.append("native_mesh")
		if doc.get("billboard",false) or doc.get("vegetation",false) or not doc.native_mesh is Array or not doc.get("pieces",null) is Array or doc.native_mesh.size()!=doc.pieces.size() or doc.native_mesh.size()<1 or doc.native_mesh.size()>128:
			return Codec.fail("Invalid native source mesh.")
	if doc.size()!=keys.size() or not doc.has_all(keys):return Codec.fail("Invalid template fields.")
	if doc.format!=FORMAT or doc.version!=1 or doc.serial!=Codec.SERIAL:return Codec.fail("Unsupported composite format.")
	if not doc.name is String or doc.name.length()>100:return Codec.fail("Invalid name.")
	for key in ["width","height","collision_width","collision_height"]:
		if not Codec.integer(doc[key],1,32):return Codec.fail("Invalid dimensions.")
	if not Codec.integer(doc.anchor_x,0,doc.width-1) or not Codec.integer(doc.anchor_y,0,doc.height-1):return Codec.fail("Anchor outside canvas.")
	if doc.has("authored_footprint"):
		var seen:Dictionary={}
		for p in doc.authored_footprint:
			if not p is Array or p.size()!=2 or not Codec.integer(p[0],0,int(doc.collision_width)-1) or not Codec.integer(p[1],0,int(doc.collision_height)-1):return Codec.fail("Authored footprint exceeds its bounds.")
			var cell:=Vector2i(int(p[0]),int(p[1]))
			if seen.has(cell):return Codec.fail("Duplicate authored footprint cell.")
			seen[cell]=true
		if not seen.has(Vector2i.ZERO):return Codec.fail("Authored footprint must include its anchor.")
	var elevation_ok:=Codec.integer(doc.elevation,-128,127)
	if doc.has("native_mesh") and (doc.elevation is int or doc.elevation is float):elevation_ok=Codec.integer(float(doc.elevation)*16.0,-2048,2032)
	if doc.has("authored_surface") and (doc.elevation is int or doc.elevation is float):elevation_ok=Codec.integer(float(doc.elevation)*2.0,-256,254)
	if not elevation_ok or not Codec.integer(doc.facing,0,3):return Codec.fail("Invalid transform.")
	if not doc.pieces is Array or doc.pieces.size()>doc.width*doc.height:return Codec.fail("Invalid piece count.")
	if doc.has("native_side") and (doc.width!=1 or doc.height!=1 or doc.anchor_x!=0 or doc.anchor_y!=0 or doc.elevation!=0 or doc.facing!=0 or doc.collision_width!=1 or doc.collision_height!=1 or doc.pieces.size()!=1):return Codec.fail("Source side requires one exact native record.")
	if doc.get("vegetation",false) and (doc.width!=1 or doc.height!=1 or doc.anchor_x!=0 or doc.anchor_y!=0 or doc.elevation!=0 or doc.facing!=0 or (doc.collision_width!=1 and not (doc.has("native_vegetation") and doc.get("solid",false) and doc.collision_width==2)) or doc.collision_height!=1 or doc.pieces.size()!=1):
		return Codec.fail("Whole native vegetation needs a single ground-anchored source record.")
	if doc.get("billboard",false) and (doc.width!=1 or doc.height!=1 or doc.anchor_x!=0 or doc.anchor_y!=0 or doc.elevation!=0 or doc.facing!=0 or doc.collision_width!=1 or doc.collision_height!=1 or doc.pieces.size()!=1):
		return Codec.fail("A native billboard uses one source sprite at ground height.")
	var cache:Dictionary=context if context is Dictionary else {}
	if cache.get("media","")!=media or not cache.has_all(["sources","inventories","decoders","scene_indexes","residency"]):
		cache.clear()
		cache.merge({"media":media,"sources":{},"inventories":{},"decoders":{},"scene_indexes":{},"residency":{}})
	var sources:Dictionary=cache.sources
	var inventories:Dictionary=cache.inventories
	var coords:Dictionary={}
	var resolved:Array[Dictionary]=[]
	var mesh_faces:Array[Dictionary]=[]
	var mesh_index:Dictionary={}
	var mesh_area:=-1
	var seen_faces:Dictionary={}
	var construction_decoders:Dictionary=cache.decoders
	for piece in doc.pieces:
		if not piece is Dictionary or piece.size()!=6 or not piece.has_all(["area","source_sha256","offset","category","x","y"]):return Codec.fail("Invalid piece fields.")
		if not Codec.integer(piece.area,0,199) or not Codec.integer(piece.offset,48,Codec.MAX_MAP_BYTES-4) or not Codec.integer(piece.category,1,8) or piece.category==5 or not Codec.integer(piece.x,0,doc.width-1) or not Codec.integer(piece.y,0,doc.height-1):return Codec.fail("Invalid piece bounds.")
		if doc.get("billboard",false) and piece.category!=4:return Codec.fail("Native billboard requires a verified sprite frame.")
		if doc.has("native_side")!=(piece.category==8):return Codec.fail("Native sides require an exact source side template.")
		if bool(doc.get("vegetation",false))!=(piece.category==6):return Codec.fail("Plant records must be placed as a whole native vegetation object.")
		var area:=int(piece.area)
		var cell:=Vector2i(piece.x,piece.y)
		if coords.has(cell):return Codec.fail("Duplicate canvas coordinate.")
		coords[cell]=true
		if not sources.has(area):
			var source:=Codec.read_original(media,area)
			if not source.ok:return source
			sources[area]=source
			var index:Dictionary={}
			for fragment:Dictionary in Inventory.build(source):
				var fragment_key:=Vector2i(int(fragment.offset),int(fragment.category))
				if not index.has(fragment_key):index[fragment_key]=fragment
			inventories[area]=index
		var source:Dictionary=sources[area]
		if piece.source_sha256!=source.source_sha256:return Codec.fail("Source archive fingerprint mismatch.")
		var found:Dictionary=inventories[area].get(Vector2i(int(piece.offset),int(piece.category)),{})
		if doc.has("native_side"):
			var exact:=Inventory.source_side(source,int(doc.native_side))
			if exact.is_empty() or int(exact.offset)!=int(piece.offset) or int(piece.category)!=8:return Codec.fail("Source side reference mismatch.")
			found=exact
		if doc.has("native_vegetation"):
			var exact:=Inventory.source_vegetation(source,int(doc.native_vegetation))
			if exact.is_empty() or int(exact.offset)!=int(piece.offset) or int(piece.category)!=6:return Codec.fail("Source vegetation record does not match its original reference.")
			found=exact
			if doc.get("solid",false):
				var proof:=preload("res://vegetation_collision.gd").proof(source,int(doc.native_vegetation))
				if not proof.ok:return proof
				if int(doc.collision_width)!=int(proof.width):return Codec.fail("Solid vegetation footprint differs from the exact source anchor/storage reach classes.")
		if doc.has("native_billboard"):
			var exact:=Inventory.source_billboard(source,int(doc.native_billboard))
			if exact.is_empty() or int(exact.offset)!=int(piece.offset) or int(piece.category)!=4:return Codec.fail("Source static billboard record does not match the referenced frame.")
			found=exact
		if found.is_empty() and doc.has("authored_lift") and int(piece.category)==3:
			# The palette deduplicates identical texture words. Secondary-height
			# construction needs the particular native packet offset to preserve
			# its row bias even when another quad uses identical art.
			if not cache.scene_indexes.has(area):cache.scene_indexes[area]=NativeMesh.scene_index(source)
			var quad_entry:Dictionary=cache.scene_indexes[area].get(int(piece.offset)-16,{})
			if not quad_entry.is_empty() and int(quad_entry.record.op)==0 and int(quad_entry.quad.word)==source.bundle.decode_u32(int(piece.offset)):
				found={"category":3,"offset":int(piece.offset),"word":int(quad_entry.quad.word),"cell":Vector2i(quad_entry.record.x,quad_entry.record.y)}
		if found.is_empty():return Codec.fail("Not a verified native fragment.")
		var row:Dictionary={"piece":piece,"source":source,"fragment":found}
		if doc.has("authored_mesh"):
			if int(piece.category) not in [1,2,3] or not preload("res://borrowed_material.gd").validate_cached(source,int(found.word),cache.residency):
				return Codec.fail("Construction requires a resident static native art swatch.")
			if not construction_decoders.has(area):construction_decoders[area]=preload("res://native_tiles.gd").new(source)
			if doc.has("authored_surface"):
				if int(piece.category)!=3 or not construction_decoders[area].has_cycle(int(found.word)):return Codec.fail("Water surface must use a verified original animated water plane reference.")
			elif construction_decoders[area].has_cycle(int(found.word)):return Codec.fail("Animated palette materials are not supported by the static construction brush.")
			var face:=NativeMesh.authored_face(doc.authored_mesh[resolved.size()],int(found.word))
			if face.is_empty():return Codec.fail("Invalid original construction face.")
			if doc.get("authored_face_cull",[]).size()>resolved.size() and doc.authored_face_cull[resolved.size()]:
				var v:Array=face.vertices
				if v[0].x!=v[2].x or v[0].y!=v[2].y or v[1].x!=v[3].x or v[1].y!=v[3].y or v[0].z<v[2].z or v[1].z<v[3].z or (v[0].z==v[2].z and v[1].z==v[3].z):return Codec.fail("Outward visibility is reserved for vertical top-to-bottom faces.")
				row.outward_cull=true
			if doc.has("authored_surface"):
				var span:=Vector2i(int(doc.collision_width),int(doc.collision_height))
				if not preload("res://water_source.gd").qualified_surface(source,int(piece.offset),span,face.vertices):return Codec.fail("Water plane dimensions, orientation or slope differ from the source-qualified art footprint.")
			for v:Vector3 in face.vertices:
				if v.x>float(doc.collision_width)+1.0 or v.y>float(doc.collision_height)+1.0:return Codec.fail("Construction exceeds its declared footprint/eave bounds.")
			if doc.has("authored_lift"):
				# Native packet bias comes from the original referenced quad.
				if not cache.scene_indexes.has(area):cache.scene_indexes[area]=NativeMesh.scene_index(source)
				var entry:Dictionary=cache.scene_indexes[area].get(int(piece.offset)-16,{})
				if entry.is_empty() or int(entry.record.op)!=0:return Codec.fail("Secondary deck needs a verified native static quad.")
				var center:=Vector2.ZERO
				for p:Vector3 in entry.quad.vertices:center+=Vector2(p.x,p.y)*0.25
				face.cell+=Vector2i(entry.record.x,entry.record.y)-Vector2i(center.floor())
			row.mesh_face=face
			row.authored=true
			if doc.has("authored_uv"):row.uv_rect=doc.authored_uv[resolved.size()]
			if doc.has("authored_alpha_modes"):row.alpha_mode=int(doc.authored_alpha_modes[resolved.size()])
		if doc.has("native_mesh"):
			if mesh_area<0:
				mesh_area=area
				if not cache.scene_indexes.has(area):cache.scene_indexes[area]=NativeMesh.scene_index(source)
				mesh_index=cache.scene_indexes[area]
			if area!=mesh_area:return Codec.fail("A source mesh must refer to one original AREA.")
			var face_ref:Variant=doc.native_mesh[resolved.size()]
			if not face_ref is Dictionary:return Codec.fail("Invalid source mesh face reference.")
			var signature:=JSON.stringify(face_ref,"",true,true)
			if seen_faces.has(signature):return Codec.fail("Duplicate source mesh face.")
			seen_faces[signature]=true
			var native:=NativeMesh.face(source,face_ref,mesh_index)
			if not NativeMesh.matches(found,native,face_ref):return Codec.fail("Mesh face is not the referenced original geometry and material.")
			row.mesh_face=native
			mesh_faces.append(native)
		resolved.append(row)
	if doc.has("authored_mesh"):
		if int(doc.anchor_x)!=0 or int(doc.anchor_y)!=0:return Codec.fail("Construction anchor is the footprint origin.")
		if doc.has("authored_lift"):
			var witness:Dictionary=doc.authored_lift
			var donor:Dictionary=resolved[0].source
			if donor.area!=witness.area or donor.source_sha256!=witness.source_sha256 or Codec.height_lift(donor,int(witness.x),int(witness.y))!=int(witness.height):return Codec.fail("Secondary deck height differs from the verified native source table.")
			var covered:Dictionary={}
			for row in resolved:
				var v:Array=row.mesh_face.vertices
				if not v.all(func(p):return p.z==float(witness.height)):continue
				var lo:=Vector2(INF,INF);var hi:=Vector2(-INF,-INF)
				for pt:Vector3 in v:lo=lo.min(Vector2(pt.x,pt.y));hi=hi.max(Vector2(pt.x,pt.y))
				if lo==lo.floor() and hi-lo==Vector2.ONE and lo.x>=0 and lo.y>=0 and hi.x<=doc.collision_width and hi.y<=doc.collision_height:covered[Vector2i(lo)]=true
			var expected:Dictionary={}
			if doc.has("authored_footprint"):
				for p:Array in doc.authored_footprint:expected[Vector2i(int(p[0]),int(p[1]))]=true
			else:
				for y in int(doc.collision_height):
					for x in int(doc.collision_width):expected[Vector2i(x,y)]=true
			if covered.size()!=expected.size() or not covered.keys().all(func(p):return expected.has(p)):return Codec.fail("Every secondary height cell requires its own actual deck face.")

		return {"ok":true,"resolved":resolved,"mesh_layout":{"anchor":Vector2i.ZERO,"low":Vector3.ZERO}}
	if doc.has("native_mesh"):
		var layout:=NativeMesh.layout(mesh_faces,sources[mesh_area])
		if layout.is_empty() or layout.size.x>32 or layout.size.y>32 or layout.high.z-layout.low.z>255.0:
			return Codec.fail("Source mesh exceeds qualified footprint or height.")
		return {"ok":true,"resolved":resolved,"mesh_layout":layout}
	return {"ok":true,"resolved":resolved}

static func save(doc:Dictionary,media:String,path:String)->Dictionary:
	var result:=validate(doc,media)
	if not result.ok:return result
	if not path.to_lower().ends_with(".bof3object.json"):return Codec.fail("Choose a .bof3object.json template path.")
	var full:=path.replace("\\","/").simplify_path()
	var original:=media.replace("\\","/").simplify_path().trim_suffix("/")
	if full.to_lower().begins_with(original.to_lower()+"/") or full.to_lower()==original.to_lower():
		return Codec.fail("Use a separate authoring folder, not original media.")
	if FileAccess.file_exists(full):
		var old:=load_document(full,media)
		if not old.ok:return Codec.fail("Refusing to overwrite an unverified template.")
	var temp:=full+".tmp."+str(Time.get_ticks_usec())
	var file:=FileAccess.open(temp,FileAccess.WRITE)
	if file==null:return Codec.fail("Cannot write template.")
	file.store_string(JSON.stringify(doc,"  ")+"\n")
	file.flush()
	file.close()
	var err:=DirAccess.rename_absolute(temp,full)
	if err!=OK:
		DirAccess.remove_absolute(temp)
		return Codec.fail("Could not replace template: "+error_string(err))
	return {"ok":true}

## JSON reads integers as floats; normalize only complete integral native
## face-reference fields, not fractional geometry, transforms or bad inputs.
static func normalize_native_refs(template:Dictionary)->void:
	if template.get("authored_lift",null) is Dictionary:
		for key in ["area","x","y","height"]:
			if NativeMesh.integer(template.authored_lift.get(key),0,255):template.authored_lift[key]=int(template.authored_lift[key])
	if not template.get("native_mesh",null) is Array:return
	for face in template.native_mesh:
		if not face is Dictionary:continue
		for key in face:
			if NativeMesh.integer(face[key],0,Codec.MAX_MAP_BYTES):face[key]=int(face[key])

static func load_document(path:String,media:String)->Dictionary:
	if not FileAccess.file_exists(path):return Codec.fail("Template not found.")
	var file:=FileAccess.open(path,FileAccess.READ)
	if file==null or file.get_length()>1024*1024:return Codec.fail("Template too large or unreadable.")
	var parsed:Variant=JSON.parse_string(file.get_as_text())
	if not parsed is Dictionary:return Codec.fail("Invalid JSON template.")
	var checked:=validate(parsed,media)
	if not checked.ok:return checked
	normalize_native_refs(parsed)
	checked.document=parsed
	return checked
