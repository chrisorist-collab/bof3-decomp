extends RefCounted
## Discover saved reference templates, validate against selected disc and derive
## thumbnails locally. No texture or preview bytes are stored in the library.
const Doc:=preload("res://composite_document.gd")
const Tiles:=preload("res://native_tiles.gd")
const NativeMesh:=preload("res://native_mesh.gd")
const MeshPreview:=preload("res://native_mesh_preview.gd")
static func scan(preferences:RefCounted,media:String)->Dictionary:
	var paths:Dictionary={}
	for folder:String in preferences.folders():
		var dir:=DirAccess.open(folder)
		if dir==null:continue
		for file:String in dir.get_files():
			if file.to_lower().ends_with(".bof3object.json") and not dir.is_link(file):
				var full:=folder.path_join(file).simplify_path()
				paths[full.to_lower()]=full
	for file:String in preferences.files():
		if file.to_lower().ends_with(".bof3object.json") and FileAccess.file_exists(file):
			paths[file.to_lower()]=file
	var rows:Array[Dictionary]=[]
	var skipped:=0
	var decoders:Dictionary={}
	var names:=paths.values()
	names.sort()
	for file:String in names:
		var loaded:=Doc.load_document(file,media)
		if not loaded.ok:
			skipped+=1
			continue
		var preview:=MeshPreview.render(loaded.resolved,decoders,int(loaded.document.facing),112) if (loaded.document.has("native_mesh") or loaded.document.has("authored_mesh")) else _thumbnail(loaded.resolved,decoders)
		rows.append({"kind":"composite","path":file,"name":loaded.document.name,"template":loaded.document,"thumbnail":preview})
	rows.sort_custom(func(a,b):return a.name.to_lower()<b.name.to_lower() if a.name.to_lower()!=b.name.to_lower() else a.path<b.path)
	return {"rows":rows,"skipped":skipped}
static func _thumbnail(resolved:Array,decoders:Dictionary,tile_size:int=16)->Texture2D:
	if resolved.is_empty():return null
	var low:=Vector2i(32,32)
	var high:=Vector2i.ZERO
	for row:Dictionary in resolved:
		var cell:=Vector2i(row.piece.x,row.piece.y)
		low=low.min(cell)
		high=high.max(cell)
	var size:=high-low+Vector2i.ONE
	var image:=Image.create_empty(size.x*tile_size,size.y*tile_size,false,Image.FORMAT_RGBA8)
	for row:Dictionary in resolved:
		var area:int=row.piece.area
		if not decoders.has(area):decoders[area]=Tiles.new(row.source)
		var uv:Array[Vector2i]=[]
		if row.fragment.has("preview_uv"):uv.assign(row.fragment.preview_uv)
		var texture:Texture2D=decoders[area].texture_word(int(row.fragment.get("preview_word",row.fragment.word)),uv)
		if not texture:continue
		var piece:=texture.get_image()
		piece.convert(Image.FORMAT_RGBA8)
		piece.resize(tile_size,tile_size,Image.INTERPOLATE_NEAREST)
		image.blit_rect(piece,Rect2i(Vector2i.ZERO,Vector2i(tile_size,tile_size)),(Vector2i(row.piece.x,row.piece.y)-low)*tile_size)
	return ImageTexture.create_from_image(image)

## Built-in catalog contains exclusively source hashes, offsets and coordinates.
## Resolve selected AREA lazily against the player's local media.
static var _native_catalog:Dictionary={}
static func native_catalog()->Dictionary:
	if _native_catalog.is_empty():
		var data:Variant=JSON.parse_string(FileAccess.get_file_as_string("res://composite_catalog.json"))
		if data is Dictionary and data.get("format")=="BOF3-NATIVE-COMPOSITE-CATALOG" and data.get("version")==1 and data.get("serial")==Doc.Codec.SERIAL:
			_native_catalog=data
	return _native_catalog

static func native_rows(source:Dictionary,inventory:Array[Dictionary],decoder:RefCounted)->Array[Dictionary]:
	var rows:Array[Dictionary]=[]
	var area:int=source.area
	var entry:Dictionary=native_catalog().get("areas",{}).get(str(area),{})
	if entry.get("sha256","")!=source.source_sha256:return rows
	var fragments:Dictionary={}
	for f in inventory:fragments["%d:%d"%[f.category,f.offset]]=f
	var decoders:Dictionary={area:decoder}
	for row:Dictionary in entry.get("rows",[]):
		var template:Dictionary=row.template
		var resolved:Array[Dictionary]=[]
		for piece:Dictionary in template.pieces:
			var key:="%d:%d"%[piece.category,piece.offset]
			if int(piece.area)!=area or piece.source_sha256!=source.source_sha256 or not fragments.has(key):break
			resolved.append({"piece":piece,"source":source,"fragment":fragments[key]})
		if resolved.size()!=template.pieces.size():continue
		var preview:=_thumbnail(resolved,decoders,32)
		if preview==null:continue
		var label:String=template.name
		rows.append({"kind":"composite","generated":true,"path":"native:AREA%03d/%d"%[area,rows.size()+1],"name":label,"template":template,"thumbnail":preview,"native_kind":row.kind,"record":row.record})
	return rows

static var _mesh_catalog:Dictionary={}
static func mesh_catalog()->Dictionary:
	if _mesh_catalog.is_empty():
		var data:Variant=JSON.parse_string(FileAccess.get_file_as_string("res://native_mesh_catalog.json"))
		if data is Dictionary and data.get("format")=="BOF3-NATIVE-MESH-CATALOG" and data.get("version")==1 and data.get("serial")==Doc.Codec.SERIAL:
			for area in data.get("areas",{}).values():
				for row in area.get("rows",[]):Doc.normalize_native_refs(row.template)
			_mesh_catalog=data
	return _mesh_catalog

static func mesh_rows(source:Dictionary,inventory:Array[Dictionary],decoder:RefCounted)->Array[Dictionary]:
	var rows:Array[Dictionary]=[]
	var area:int=source.area
	var entry:Dictionary=mesh_catalog().get("areas",{}).get(str(area),{})
	if entry.get("sha256","")!=source.source_sha256:return rows
	var fragments:Dictionary={}
	for f in inventory:fragments["%d:%d"%[f.category,f.offset]]=f
	var idx:=NativeMesh.scene_index(source)
	var decoders:Dictionary={area:decoder}
	for row:Dictionary in entry.get("rows",[]):
		var template:Dictionary=row.template
		var resolved:Array[Dictionary]=[]
		for i in template.pieces.size():
			var piece:Dictionary=template.pieces[i]
			var key:="%d:%d"%[piece.category,piece.offset]
			if int(piece.area)!=area or piece.source_sha256!=source.source_sha256 or not fragments.has(key):break
			var f:=NativeMesh.face(source,template.native_mesh[i],idx)
			if not NativeMesh.matches(fragments[key],f,template.native_mesh[i]):break
			resolved.append({"piece":piece,"source":source,"fragment":fragments[key],"mesh_face":f})
		if resolved.size()!=template.pieces.size():continue
		var preview:=MeshPreview.render(resolved,decoders,0,112)
		if preview==null:continue
		rows.append({"kind":"composite","generated":true,"path":"native-mesh:AREA%03d/%d"%[area,rows.size()+1],"name":template.name,"template":template,"thumbnail":preview,"native_kind":row.kind,"record":row.record})
	rows.append_array(preload("res://native_torch.gd").rows(source,inventory,decoder))
	rows.append_array(scene_rows(source,inventory,decoder))
	rows.append_array(source_billboard_rows(source,decoder))
	rows.append_array(source_vegetation_rows(source,decoder))
	rows.append_array(source_side_rows(source,decoder))
	return rows

## Source-scene-only objects: keep the authored polygon layers separate from
## terrain. Join faces sharing an exact edge or a native record (e.g. animated
## crossing planes), not by proximity or matching texture alone.
static func _scene_root(parents:Array[int],i:int)->int:
	while parents[i]!=i:
		parents[i]=parents[parents[i]]
		i=parents[i]
	return i

static func scene_rows(source:Dictionary,inventory:Array[Dictionary],decoder:RefCounted,large_source:bool=false,include_conditional:bool=false)->Array[Dictionary]:
	var result:Array[Dictionary]=[]
	var idx:=NativeMesh.scene_index(source)
	var parents:Array[int]=[]
	var candidates:Array[Dictionary]=[]
	var join_keys:Dictionary={}
	var material_ok:Dictionary={}
	var borrow:=preload("res://borrowed_material.gd")
	for off in idx:
		var entry:Dictionary=idx[off]
		var ref:Dictionary={"type":0,"record":entry.record.offset,"quad":int(off)}
		var face:=NativeMesh.face(source,ref,idx)
		if face.is_empty() or (int(face.tag)!=0x4001 and (not include_conditional or not (NativeMesh.R.valid_authored_condition(face.tag) or (int(face.op)==0 and NativeMesh.R.valid_source_context_condition(face.tag))))):continue
		var fragment:Dictionary={}
		for f in inventory:
			if int(f.category) in [3,7] and NativeMesh.matches(f,face,ref):fragment=f;break
		if fragment.is_empty():continue
		var valid:=true
		for word in fragment.get("animation",{"words":[face.word]}).words:
			if not material_ok.has(word):material_ok[word]=borrow.validate(source,int(word)) and not borrow.is_marker(int(word))
			if not material_ok[word]:valid=false;break
		if not valid:continue
		var i:=candidates.size()
		parents.append(i)
		candidates.append({"ref":ref,"face":face,"fragment":fragment})
		var prefix:=str(face.tag)+":"
		var keys:Array[String]=[prefix+"record:"+str(ref.record)]
		for pair in [[0,1],[1,3],[3,2],[2,0]]:
			var a:=str(face.vertices[pair[0]]);var b:=str(face.vertices[pair[1]])
			if a!=b:keys.append(prefix+("edge:"+a+"|"+b if a<b else "edge:"+b+"|"+a))
		for key in keys:
			if join_keys.has(key):parents[_scene_root(parents,i)]=_scene_root(parents,int(join_keys[key]))
			else:join_keys[key]=i
	var groups:Dictionary={}
	for i in candidates.size():
		var key:=_scene_root(parents,i)
		if not groups.has(key):groups[key]=[]
		groups[key].append(candidates[i])
	var decoders:Dictionary={int(source.area):decoder}
	# Oversized continuous terrain scenery (e.g. a roof or water surface)
	# is a sequence of bounded, reference-only render chunks, not dropped art.
	# Keep ordinary finished objects whole; do not duplicate boundary faces.
	var batches:Array=[]
	for group:Array in groups.values():
		var span:=NativeMesh.layout(group.map(func(r):return r.face),source)
		if group.size()<=128 and not span.is_empty() and span.size.x<=32 and span.size.y<=32:
			batches.append(group);continue
		if not large_source:continue
		var chunks:Dictionary={}
		for row:Dictionary in group:
			var cell:Vector2i=row.face.cell
			var key:=Vector2i(cell.x/16,cell.y/16)
			if not chunks.has(key):chunks[key]=[]
			chunks[key].append(row)
		for chunk:Array in chunks.values():
			chunk.sort_custom(func(a,b):return int(a.ref.quad)<int(b.ref.quad))
			for i in range(0,chunk.size(),128):
				batches.append(chunk.slice(i,mini(i+128,chunk.size())))
	for group:Array in batches:
		if group.size()>128:continue
		var faces:Array=[]
		for row in group:faces.append(row.face)
		var layout:=NativeMesh.layout(faces,source)
		if layout.is_empty() or layout.size.x>32 or layout.size.y>32 or layout.high.z-layout.low.z>255.0:continue
		var anchor:Vector2i=layout.anchor
		if anchor.x<=0 or anchor.y<=0 or anchor.x>=source.width-1 or anchor.y>=source.height-1:continue
		var ground:float=(NativeMesh.R.corner(source.bundle,source.width,source.height,anchor.x,anchor.y,1)+NativeMesh.R.corner(source.bundle,source.width,source.height,anchor.x,anchor.y,2))*0.5
		var elevation:=float(layout.low.z)-ground
		if elevation< -128 or elevation>127:continue
		var t:=Doc.new_document()
		t.name="AREA%03d Source scene (%d,%d) (%d faces)"%[source.area,anchor.x,anchor.y,group.size()]
		t.width=mini(32,group.size());t.height=ceili(float(group.size())/t.width)
		t.anchor_x=0;t.anchor_y=0;t.elevation=int(elevation) if elevation==floor(elevation) else elevation
		t.collision_width=layout.size.x;t.collision_height=layout.size.y;t.solid=false;t.native_mesh=[]
		var resolved:Array[Dictionary]=[]
		for i in group.size():
			var p:=Doc.ref(source,group[i].fragment,i%int(t.width),i/int(t.width))
			t.pieces.append(p);t.native_mesh.append(group[i].ref)
			resolved.append({"piece":p,"source":source,"fragment":group[i].fragment,"mesh_face":group[i].face})
		var preview:=MeshPreview.render(resolved,decoders,0,112)
		if preview==null:
			preview=MeshPreview.outline(resolved,112)
			if preview==null:continue
			t.name+=" (transparent source)"
		result.append({"kind":"composite","generated":true,"path":"native-scene:AREA%03d/%d"%[source.area,result.size()+1],"name":t.name,"template":t,"thumbnail":preview,"native_kind":"Source scene","record":-1,"source_anchor":anchor,"source_condition":int(group[0].face.tag)})
	return result

## Exact anchored sprites, including repeated source art with different
## positions, are independently selectable reusable source references.
static func source_billboard_rows(source:Dictionary,decoder:RefCounted,include_conditional:bool=false)->Array[Dictionary]:
	var rows:Array[Dictionary]=[]
	var inventory:=preload("res://asset_inventory.gd")
	var records:=preload("res://scene_records.gd")
	var borrow:=preload("res://borrowed_material.gd")
	for r in records.scan(source).records:
		if int(r.op)!=39:continue
		var f:=inventory.source_billboard(source,int(r.offset))
		if f.is_empty() or not borrow.validate(source,int(f.word)) or borrow.is_marker(int(f.word)):continue
		if int(f.condition)!=0x4001 and not include_conditional:continue
		var t:=Doc.new_document();var anchor:Vector2i=f.anchor
		t.name="AREA%03d Source billboard (%d,%d)"%[source.area,anchor.x,anchor.y]
		t.width=1;t.height=1;t.anchor_x=0;t.anchor_y=0;t.billboard=true;t.native_billboard=int(f.record)
		t.pieces=[Doc.ref(source,f,0,0)]
		var preview:Texture2D=decoder.texture_word(int(f.word))
		if not preview:
			# Media is resident and the original static billboard record
			# remains valid even when its current palette is transparent.
			# This neutral outline is only an editor thumbnail.
			preview=transparent_billboard_thumbnail(f.box)
			t.name+=" (transparent source)"
		rows.append({"kind":"composite","generated":true,"path":"native-sprite:AREA%03d/%d"%[source.area,r.offset],"name":t.name,"template":t,"thumbnail":preview,"native_kind":"Source billboard","record":r.offset,"source_anchor":anchor,"source_condition":int(f.condition)})
	return rows

static func transparent_billboard_thumbnail(box:Rect2)->Texture2D:
	var image:=Image.create_empty(64,64,false,Image.FORMAT_RGBA8)
	var scale:=50.0/maxf(box.size.x,box.size.y)
	var size:=Vector2i((box.size*scale).round()).max(Vector2i(3,3))
	var origin:Vector2i=(Vector2i(64,64)-size)/2
	var tint:=Color(0.56,0.69,0.77,0.9)
	for x in size.x:
		image.set_pixelv(origin+Vector2i(x,0),tint)
		image.set_pixelv(origin+Vector2i(x,size.y-1),tint)
	for y in size.y:
		image.set_pixelv(origin+Vector2i(0,y),tint)
		image.set_pixelv(origin+Vector2i(size.x-1,y),tint)
	return ImageTexture.create_from_image(image)
static func source_vegetation_rows(source:Dictionary,decoder:RefCounted)->Array[Dictionary]:
	var rows:Array[Dictionary]=[]
	var inventory:=preload("res://asset_inventory.gd")
	var records:=preload("res://scene_records.gd")
	var borrow:=preload("res://borrowed_material.gd")
	for r in records.scan(source).records:
		if not records.pair_type(int(r.op)):continue
		var f:=inventory.source_vegetation(source,int(r.offset))
		if f.is_empty() or not borrow.validate(source,int(f.preview_word)):continue
		var t:=Doc.new_document();var anchor:Vector2i=f.anchor
		t.name="AREA%03d Source vegetation (%d,%d)"%[source.area,anchor.x,anchor.y]
		t.width=1;t.height=1;t.anchor_x=0;t.anchor_y=0;t.vegetation=true;t.native_vegetation=int(f.record)
		t.pieces=[Doc.ref(source,f,0,0)]
		var uv:Array[Vector2i]=[];uv.assign(f.preview_uv)
		var preview:Texture2D=decoder.texture_word(int(f.preview_word),uv)
		if not preview:continue
		rows.append({"kind":"composite","generated":true,"path":"native-plant:AREA%03d/%d"%[source.area,r.offset],"name":t.name,"template":t,"thumbnail":preview,"native_kind":"Source vegetation","record":r.offset,"source_anchor":anchor})
	return rows

static func source_side_rows(source:Dictionary,decoder:RefCounted)->Array[Dictionary]:
	var rows:Array[Dictionary]=[]
	var inventory:=preload("res://asset_inventory.gd")
	var records:=preload("res://scene_records.gd")
	var borrow:=preload("res://borrowed_material.gd")
	for r in records.scan(source).records:
		if int(r.op)<63 or int(r.op)>74:continue
		var f:=inventory.source_side(source,int(r.offset))
		if f.is_empty():continue
		var resident:=true
		for word in f.words:
			if not borrow.validate(source,int(word)):resident=false;break
		if not resident:continue
		var t:=Doc.new_document();var anchor:Vector2i=f.anchor
		t.name="AREA%03d Source side (%d,%d)"%[source.area,anchor.x,anchor.y]
		t.width=1;t.height=1;t.anchor_x=0;t.anchor_y=0;t.native_side=int(f.record)
		t.pieces=[Doc.ref(source,f,0,0)]
		var preview:Texture2D=decoder.texture_word(int(f.word))
		if not preview:continue
		rows.append({"kind":"composite","generated":true,"path":"native-side:AREA%03d/%d"%[source.area,r.offset],"name":t.name,"template":t,"thumbnail":preview,"native_kind":"Source side","record":r.offset,"source_anchor":anchor})
	return rows
