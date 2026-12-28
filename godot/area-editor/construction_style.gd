extends RefCounted
## Reusable material roles only, independent of a building's procedural shape.
## Original media is fingerprinted by the AREA codec; no source layout or art is stored.
const C:=preload("res://area_codec.gd")
const D:=preload("res://composite_document.gd")
const Inventory:=preload("res://asset_inventory.gd")
const NativeTiles:=preload("res://native_tiles.gd")
const Borrow:=preload("res://borrowed_material.gd")
const FORMAT:="BOF3-CONSTRUCTION-STYLE"
const SUFFIX:=".bof3style.json"
const MAX_BYTES:=65536
const COMMON:=["wall","side","roof"]
const NAMES:=["McNeil cottage (AREA000)","Fabric canopy (AREA053)","Temple stone (AREA042)"]

static func applicable(role:String,form:int)->bool:
	if form==1:return role in COMMON
	if form==2:return role in COMMON or role.begins_with("tent_")
	if form==3:return role in COMMON or role=="trim" or role.begins_with("masonry_")
	return not role.begins_with("tent_") and not role.begins_with("masonry_")

static func create(label:String,form:int,materials:Dictionary,roles:Dictionary)->Dictionary:
	var selected:Dictionary={}
	for role in materials:
		if roles.has(role) and applicable(str(role),form):selected[str(role)]=materials[role].duplicate(true)
	return {"format":FORMAT,"version":1,"serial":C.SERIAL,"name":label.strip_edges().left(100),"form":form,"materials":selected}

static func builtin(index:int,media:String,roles:Dictionary)->Dictionary:
	if index<0 or index>=NAMES.size():return C.fail("Unknown construction style.")
	var area:int=[0,53,42][index];var form:int=[0,2,3][index]
	var source:=C.read_original(media,area)
	if not source.ok:return source
	# Source roles witnessed in the independent cottage, fabric shelter and
	# masonry benchmarks. Only descriptor offsets and categories are reused.
	var entries:Array=[]
	match index:
		0:entries=[["wall",2,0xdd4c],["side",2,0xdd68],["gable",1,0xdcd0],["roof",1,0xe014],["roof_shade",1,0xe00c],["trim",2,0xdd98],["beam",2,0xdd64],["entry_low",2,0xdb40],["entry_high",2,0xdb48],["window",2,0xdc38],["chimney",2,0xdb7c]]
		1:
			entries=[["wall",2,0x7928],["roof",1,0x7924],["tent_back_wall",2,0x7928],["tent_rope",3,0x8130],["tent_rope_right",3,0x8168],["tent_vent_top",1,0x78bc],["tent_vent_front",2,0x78c0],["tent_vent_side",2,0x78c4]]
			for band in [["back",[0x7a58,0x7a5c,0x7a60,0x7a64,0x78bc,0x7a68]],["mid",[0x7a80,0x7a84,0x7a88,0x7a8c,0x7a90,0x7a94]],["front",[0x791c,0x7924,0x792c,0x7934,0x793c,0x7944]]]:
				for i in 6:entries.append(["tent_%s_%d"%[band[0],i+1],1,band[1][i]])
			for i in 6:entries.append(["tent_wall_%d"%(i+1),2,[0x7920,0x7928,0x7930,0x7938,0x7940,0x7948][i]])
		2:
			entries=[["wall",2,56252],["side",2,56256],["roof",1,56740],["masonry_lintel",2,56096],["masonry_cornice",2,56744],["masonry_cornice_top",1,56092],["masonry_hood_left_jamb",2,56784],["masonry_hood_right_jamb",2,56180]]
			for i in 4:entries.append(["masonry_hood_bay_%d"%(i+1),1,[56780,56048,56056,56176][i]])
	var refs:Dictionary={}
	for entry in entries:refs[entry[0]]=D.ref(source,{"category":entry[1],"offset":entry[2]},0,0)
	if index==2:
		var learned:=preload("res://masonry_source.gd").learn(source,56260)
		if not learned.ok:return learned
		refs.merge(learned.materials)
	return validate(create(NAMES[index],form,refs,roles),media,roles)

static func validate(kit:Dictionary,media:String,roles:Dictionary)->Dictionary:
	if kit.size()!=6 or not kit.has_all(["format","version","serial","name","form","materials"]) or kit.format!=FORMAT or kit.version!=1 or kit.serial!=C.SERIAL:return C.fail("Unsupported construction style fields.")
	if not kit.name is String or kit.name.strip_edges().is_empty() or kit.name.length()>100 or not C.integer(kit.form,0,3) or not kit.materials is Dictionary:return C.fail("Invalid construction style name or form.")
	if not kit.materials.has_all(["wall","roof"]) or kit.materials.size()>roles.size():return C.fail("A style requires wall and roof references.")
	var sources:Dictionary={};var catalog:Dictionary={};var decoders:Dictionary={};var previews:Dictionary={}
	for role in kit.materials:
		if not role is String or not roles.has(role) or not applicable(role,int(kit.form)):return C.fail("Unsupported material role for this style: "+str(role))
		var ref:Variant=kit.materials[role]
		if not ref is Dictionary or ref.size()!=6 or not ref.has_all(["area","source_sha256","offset","category","x","y"]) or not C.integer(ref.area,0,199) or not C.integer(ref.offset,48,C.MAX_MAP_BYTES-4) or not C.integer(ref.category,1,3) or not C.integer(ref.x,0,0) or not C.integer(ref.y,0,0) or not ref.source_sha256 is String:return C.fail("Invalid static material reference for "+role)
		var area:=int(ref.area)
		if not sources.has(area):
			var src:=C.read_original(media,area)
			if not src.ok:return src
			sources[area]=src;decoders[area]=NativeTiles.new(src)
			var lookup:Dictionary={}
			for fragment in Inventory.build(src):
				if int(fragment.category) in [1,2,3]:lookup[Vector2i(int(fragment.category),int(fragment.offset))]=fragment
			catalog[area]=lookup
		var source:Dictionary=sources[area]
		if ref.source_sha256!=source.source_sha256:return C.fail("Original media fingerprint mismatch for "+role)
		var fragment:Dictionary=catalog[area].get(Vector2i(int(ref.category),int(ref.offset)),{})
		if fragment.is_empty() or not Borrow.validate(source,int(fragment.word)) or decoders[area].has_cycle(int(fragment.word)):return C.fail("Not a resident static source swatch: "+role)
		var decoder:NativeTiles=decoders[area]
		previews[role]={"label":"AREA%03d / %s"%[area,fragment.name],"texture":decoder.texture_word(int(fragment.word),[],0)}
	return {"ok":true,"kit":kit.duplicate(true),"previews":previews}

static func read(path:String,media:String,roles:Dictionary)->Dictionary:
	var file:=FileAccess.open(path,FileAccess.READ)
	if file==null or file.get_length()>MAX_BYTES:return C.fail("Unable to read bounded construction style.")
	var content:Variant=JSON.parse_string(file.get_as_text())
	if not content is Dictionary:return C.fail("Invalid construction style JSON.")
	return validate(content,media,roles)

static func save(path:String,kit:Dictionary,media:String,roles:Dictionary)->Dictionary:
	var checked:=validate(kit,media,roles)
	if not checked.ok:return checked
	if not path.ends_with(SUFFIX):return C.fail("Use the "+SUFFIX+" extension.")
	var json:=JSON.stringify(checked.kit,"  ",true,true)
	if json.to_utf8_buffer().size()>MAX_BYTES:return C.fail("Construction style too large.")
	var error:=DirAccess.make_dir_recursive_absolute(ProjectSettings.globalize_path(path.get_base_dir()))
	if error!=OK:return C.fail("Could not create construction style folder.")
	var tmp:=path+".tmp";var f:=FileAccess.open(tmp,FileAccess.WRITE)
	if f==null:return C.fail("Unable to write construction style.")
	f.store_string(json);f.close()
	if DirAccess.rename_absolute(tmp,path)!=OK:return C.fail("Unable to install construction style.")
	return checked

static func local_paths(folder:String)->Array[String]:
	var paths:Array[String]=[]
	if folder.is_empty():return paths
	var dir:=DirAccess.open(folder)
	if dir==null:return paths
	for name in dir.get_files():
		if name.ends_with(SUFFIX):paths.append(folder.path_join(name))
	paths.sort()
	return paths
