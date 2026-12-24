extends SceneTree
const Card=preload("res://online_card.gd")
const C=preload("res://area_codec.gd")
const P=preload("res://area_program.gd")
const M=preload("res://area_manifest.gd")
func write(path:String,bytes:PackedByteArray):
	var f:=FileAccess.open(path,FileAccess.WRITE);f.store_buffer(bytes);f.close()
func check(ok:bool,what:String):
	if not ok: push_error(what);quit(1);assert(ok,what)
func _initialize():
	var a:=OS.get_cmdline_user_args()
	var media:=a[0];var root_dir:=a[1];var original:=a[2]
	var s:=C.read_original(media,23)
	var p:=P.inspect(s)
	check(s.ok and p.ok and p.setup_bytes.size()==304 and p.setup_inventory.ok,"AREA023 source contract")
	var source22:=C.read_original(media,22)
	var from22:=P.inspect(source22)
	var route:Dictionary={}
	for row in from22.exits:
		if row.key==23:route=row;break
	check(not route.is_empty() and route.mode==0 and route.span==2,"native outbound link")
	var backlink:Dictionary={}
	for row in p.exits:
		if row.key==22:backlink=row;break
	check(not backlink.is_empty(),"native return link")
	var terrain:=C.cell(s,12,11)
	check(terrain.code==0 and terrain.tile!=0,"rendered terrain")
	var corners:Array=terrain.corners.duplicate()
	for i in 4: corners[i]+=2
	var edited:=C.edit_welded_region(C.new_document(s),s,[Vector2i(12,11)],corners)
	check(edited.ok,"welded slope")
	var solid:=C.set_solid(edited.document,s,13,11,true)
	check(solid.ok,"solid")
	var actor:Dictionary={}
	for row in p.setup_inventory.records:
		if row.type==9 and int(row.x)==4 and int(row.y)==12:actor=row;break
	check(not actor.is_empty(),"source searchable")
	var off:=int(actor.source_address)-int(p.setup)
	var moved:=C.move_actor(solid.document,s,off,8,26)
	check(moved.ok,"actor relocation: "+str(moved.get("error","")))
	for mode in ["noop","edited"]:
		var path:=root_dir.path_join("mods").path_join(mode)
		DirAccess.make_dir_recursive_absolute(path)
		check(C.save_document(path.path_join("AREA023.EMI"),media,C.new_document(s) if mode=="noop" else moved.document,s).ok,"save "+mode)
	for mode in ["retail","noop","edited"]:
		var digest:="0".repeat(64)
		if mode!="retail":
			var world:=M.resolve(root_dir.path_join("mods"),[mode],media)
			check(world.ok,"manifest "+mode);digest=world.digest
		for j in 2:
			var name:="Testbattle"+("A" if j==0 else "B")
			var hash:=name.to_lower().sha256_text()
			var source:=original.path_join(hash)
			var raw:=FileAccess.get_file_as_bytes(source.path_join("current.mcr"))
			var meta:Variant=JSON.parse_string(FileAccess.get_file_as_string(source.path_join("account.json")))
			check(meta is Dictionary and Card.valid(raw) and meta.digest==Card.digest(raw),"generated source account")
			for variant in ["route","visual","actor","walk","preview","searched"]:
				var tag:String=mode+"-"+variant
				var dir:=root_dir.path_join(tag).path_join("accounts").path_join(hash)
				DirAccess.make_dir_recursive_absolute(dir)
				var image:=raw.slice(Card.BLOCK,Card.BLOCK+Card.HEADER+Card.DATA)
				var base:=Card.HEADER
				var area:=22 if variant=="route" else (0 if variant=="preview" else 23)
				var x:=int(route.x)+j if variant=="route" else (11 if variant in ["visual","walk"] else (21+j if variant=="preview" else 5))
				var y:=int(route.y)-2 if variant=="route" else (10 if variant=="visual" else (11 if variant=="walk" else (19 if variant=="preview" else 14)))
				check(C.cell(source22 if area==22 else (C.read_original(media,0) if area==0 else s),x,y).code==0,"source open fixture spawn")
				image.encode_u16(base+0x24,area)
				image.encode_u32(base+0x28,x*65536)
				image.encode_u32(base+0x2c,y*65536)
				image[base+0x27]=5
				# Exact native type-9 search bit is read from the original setup record.
				var flag:=int(p.setup_bytes[off+8])
				var sceneflag:=base+0x6ec+flag/8
				if variant=="searched": image[sceneflag]|=1<<(flag%8)
				else: image[sceneflag]&=255^(1<<(flag%8))
				image.encode_u16(base+0x70,0);image.encode_u16(base+0x70,Card.checksum(image,base,Card.DATA))
				var card:=Card.build(image)
				check(Card.valid(card),"valid fixture card")
				var m:Dictionary=meta.duplicate(true)
				m.digest=Card.digest(card);m.world=digest;m.backup_world=digest
				write(dir.path_join("current.mcr"),card)
				write(dir.path_join("account.json"),JSON.stringify(m).to_utf8_buffer())
				for sub in ["cards"+str(j),"captures"+str(j)]:DirAccess.make_dir_recursive_absolute(root_dir.path_join(tag).path_join(sub))
	print("M5_THIRD_FIXTURE_PASS ",route," return=",backlink," terrain=",moved.document.edits.size()," moved offset=",off," search flag=",p.setup_bytes[off+8]," hide=",p.setup_bytes[off+12]&1)
	quit(0)
