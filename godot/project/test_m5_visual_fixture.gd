extends SceneTree
## Create independent copies of a generated ONLINE account for matched visual
## snapshots. Uses original source metadata, no owner's save or raw assets.
const Card:=preload("res://online_card.gd")
const Codec:=preload("res://area_codec.gd")
const Program:=preload("res://area_program.gd")
const Manifest:=preload("res://area_manifest.gd")
func out(path:String,bytes:PackedByteArray)->void:
	var f:=FileAccess.open(path,FileAccess.WRITE)
	f.store_buffer(bytes);f.close()
func candidate(source:Dictionary,actor:Dictionary,side:int)->Vector2i:
	var center:=Vector2i(int(actor.x),int(actor.y))
	var chosen:=Vector2i(-1,-1)
	var best:=1000000
	var width:PackedByteArray=[]
	for e in source.entries:
		if e.type==0 and e.address==0x80032000: width=source.archive.slice(e.offset,e.offset+e.size)
	for dy in range(-5,6):
		for dx in range(-5,6):
			var distance:=absi(dx)+absi(dy)
			if distance<2 or distance>6: continue
			if side==0 and dx+dy<1: continue
			if side==1 and dx+dy>-1: continue
			var p:=center+Vector2i(dx,dy)
			if p.x<1 or p.y<1 or p.x>=source.width-1 or p.y>=source.height-1: continue
			var c:=Codec.cell(source,p.x,p.y)
			if not c.ok or c.code!=0 or c.tile==0: continue
			var idx:int=p.y*source.width+p.x
			if width.is_empty(): continue
			var reach:int=(width[idx/2]&15) if idx%2 else width[idx/2]>>4
			if reach==0: reach=-20
			var original:=Codec.cell(source,center.x,center.y)
			var diff:=absi(int(c.corners[0])-int(original.corners[0]))
			var score:=4*distance+2*diff-reach
			if score<best: best=score;chosen=p
	return chosen
func _initialize()->void:
	var a:=OS.get_cmdline_user_args()
	if a.size()!=4: quit(2);return
	var media:=a[0]
	var original_dir:=a[1]
	var root_dir:=a[2]
	var account:=a[3].to_lower().sha256_text()
	var source_path:=original_dir.path_join(account)
	var raw:=FileAccess.get_file_as_bytes(source_path.path_join("current.mcr"))
	var meta:Variant=JSON.parse_string(FileAccess.get_file_as_string(source_path.path_join("account.json")))
	if not meta is Dictionary or not Card.valid(raw) or meta.digest!=Card.digest(raw): quit(3);return
	var result:=Manifest.resolve(root_dir.path_join("mods"),["actor_moves"],media)
	if not result.ok: printerr(result.error);quit(4);return
	var noop:=Manifest.resolve(root_dir.path_join("mods"),["noop"],media)
	if not noop.ok: printerr(noop.error);quit(4);return
	var manifest:Array=[]
	for area in [0,9]:
		var src:=Codec.read_original(media,area)
		var info:=Program.inspect(src)
		var actor:Dictionary={}
		for row in info.setup_inventory.records:
			if row.type==9: actor=row;break
		if actor.is_empty(): quit(5);return
		var offset:=int(actor.source_address)-int(info.setup)
		var flag:=int(info.setup_bytes[offset+8])
		for side in (2 if area==9 else 1):
			var p:=candidate(src,actor,side)
			if p.x<0: printerr("No matching original camera anchor area=",area," side=",side," actor=",actor);quit(6);return
			for mode in (["retail","noop","edited","searched"] if side==0 else ["retail","edited","searched"]):
				var tag:="area%03d-cam%d-%s"%[area,side,mode]
				var run_dir:=root_dir.path_join(tag)
				var dir:=run_dir.path_join("accounts").path_join(account)
				DirAccess.make_dir_recursive_absolute(dir)
				DirAccess.make_dir_recursive_absolute(run_dir.path_join("captures"))
				DirAccess.make_dir_recursive_absolute(run_dir.path_join("cards"))
				var image:=raw.slice(Card.BLOCK,Card.BLOCK+Card.HEADER+Card.DATA)
				var base:=Card.HEADER
				image.encode_u16(base+0x24,area)
				image.encode_u32(base+0x28,p.x*65536)
				image.encode_u32(base+0x2c,p.y*65536)
				var flagbyte:=base+0x6ec+flag/8
				if mode=="searched": image[flagbyte]|=1<<(flag%8)
				else: image[flagbyte]&=255^(1<<(flag%8))
				image.encode_u16(base+0x70,0)
				image.encode_u16(base+0x70,Card.checksum(image,base,Card.DATA))
				var card:=Card.build(image)
				if not Card.valid(card): quit(7);return
				var m:Dictionary=meta.duplicate(true)
				m.digest=Card.digest(card)
				m.world="0".repeat(64) if mode=="retail" else (noop.digest if mode=="noop" else result.digest)
				m.backup_world=m.world
				out(dir.path_join("current.mcr"),card)
				out(dir.path_join("account.json"),JSON.stringify(m).to_utf8_buffer())
				manifest.append({"tag":tag,"area":area,"x":p.x,"y":p.y,"mode":mode,"offset":offset,"old_x":actor.x,"old_y":actor.y})
	out(root_dir.path_join("matrix.json"),JSON.stringify(manifest,"  ").to_utf8_buffer())
	print("M5_VISUAL_FIXTURES ",manifest)
	quit(0)
