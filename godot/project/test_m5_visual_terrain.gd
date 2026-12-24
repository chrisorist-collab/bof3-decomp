extends SceneTree
const Card:=preload("res://online_card.gd")
const Codec:=preload("res://area_codec.gd")
const Manifest:=preload("res://area_manifest.gd")
func write(path:String,bytes:PackedByteArray)->void:
	var file:=FileAccess.open(path,FileAccess.WRITE);file.store_buffer(bytes);file.close()
func _initialize():
	var a:=OS.get_cmdline_user_args()
	var media:=a[0]
	var root_path:=a[1]
	var original_dir:=a[2]
	var account:=a[3].to_lower().sha256_text()
	var old:=original_dir.path_join(account)
	var source:=Codec.read_original(media,9)
	var doc:=Codec.new_document(source)
	var chosen:=Vector2i(-1,-1)
	var origin:=Vector2i(15,28)
	# Prefer a visible open floor within a few source cells of the captured pose,
	# never the player's cell or the source actor's cell. Raise its own corners.
	for offset in [Vector2i(2,0),Vector2i(1,1),Vector2i(2,1),Vector2i(0,2),Vector2i(1,2),Vector2i(3,0)]:
		var p:Vector2i=origin+offset
		var c:=Codec.cell(source,p.x,p.y)
		if c.ok and c.code==0 and c.tile!=0 and c.corners.max()<=119:
			chosen=p;break
	if chosen.x<0:printerr("No eligible visible terrain");quit(1);return
	var c:=Codec.cell(source,chosen.x,chosen.y)
	var corners:Array=c.corners.duplicate()
	for i in 4: corners[i]+=8
	var edit:=Codec.edit_welded_region(doc,source,[chosen],corners) if a.size()>4 and a[4]=="weld" else Codec.edit_cell(doc,source,chosen.x,chosen.y,corners)
	if not edit.ok:quit(2);return
	var mod:=root_path.path_join("mods/terrain")
	DirAccess.make_dir_recursive_absolute(mod)
	if not Codec.save_document(mod.path_join("AREA009.EMI"),media,edit.document,source).ok:quit(3);return
	var world:=Manifest.resolve(root_path.path_join("mods"),["terrain"],media)
	if not world.ok:quit(4);return
	var card:=FileAccess.get_file_as_bytes(old.path_join("current.mcr"))
	var meta:Variant=JSON.parse_string(FileAccess.get_file_as_string(old.path_join("account.json")))
	if not meta is Dictionary or not Card.valid(card) or Card.digest(card)!=meta.digest:quit(5);return
	meta.world=world.digest;meta.backup_world=world.digest
	var dest:=root_path.path_join("accounts").path_join(account)
	DirAccess.make_dir_recursive_absolute(dest)
	DirAccess.make_dir_recursive_absolute(root_path.path_join("cards"))
	DirAccess.make_dir_recursive_absolute(root_path.path_join("captures"))
	write(dest.path_join("current.mcr"),card)
	write(dest.path_join("account.json"),JSON.stringify(meta).to_utf8_buffer())
	print("M5_TERRAIN_VISUAL_FIXTURE ",chosen," original=",c.corners," changed=",corners," cells=",edit.document.edits.size()," actor untouched")
	quit(0)
