extends SceneTree
const Codec:=preload("res://area_codec.gd")
func _initialize():
	var args:=OS.get_cmdline_user_args()
	var media:=args[0]
	var root_path:=args[1]
	var source:=Codec.read_original(media,9)
	if not source.ok: quit(1);return
	var doc:=Codec.new_document(source)
	var target:=Vector2i(-1,-1)
	for y in range(30,40):
		for x in range(48,65):
			var c:=Codec.cell(source,x,y)
			if c.code==0 and c.tile!=0:
				target=Vector2i(x,y);break
		if target.x>=0:break
	if target.x<0: quit(2);return
	var cell:=Codec.cell(source,target.x,target.y)
	var corners:Array=cell.corners.duplicate()
	corners[1]=mini(127,int(corners[1])+2)
	var edited:=Codec.edit_cell(doc,source,target.x,target.y,corners)
	var solid:=Codec.set_solid(edited.document,source,target.x,target.y,true)
	var dir:=root_path.path_join("woods_solid")
	DirAccess.make_dir_recursive_absolute(dir)
	if not solid.ok or not Codec.save_document(dir.path_join("AREA009.EMI"),media,solid.document,source).ok:
		quit(3);return
	var fnv:=2166136261
	for byte in solid.bundle: fnv=((fnv^byte)*16777619)&0xffffffff
	print("M5_EXPECTED_MAP FNV=%08x x=%d y=%d code=16 corner1=%d raw_height=%d"%[fnv,target.x,target.y,corners[1],(corners[1]+corners[2])*16])
	quit(0)
