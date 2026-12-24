extends SceneTree
const Codec:=preload("res://area_codec.gd")
const Manifest:=preload("res://area_manifest.gd")

func _initialize()->void:
	var args:=OS.get_cmdline_user_args()
	var media:=args[0]
	var dir:=args[1]
	var source:=Codec.read_original(media,9)
	if not source.ok:
		quit(2)
		return
	var base:=Codec.new_document(source)
	var cell:=Codec.cell(source,45,25)
	for name in ["woods_one","woods_two"]:
		DirAccess.make_dir_recursive_absolute(dir.path_join(name))
		var corners:Array=cell.corners.duplicate()
		corners[0]=11 if name=="woods_one" else 12
		var result:=Codec.edit_cell(base,source,45,25,corners)
		if not result.ok or not Codec.save_document(dir.path_join(name).path_join("AREA009.EMI"),media,result.document,source).ok:
			quit(2)
			return
	var first:=Manifest.resolve(dir,["woods_one","woods_two"],media)
	var same:=Manifest.resolve(dir,["woods_one","woods_two"],media)
	var reversed:=Manifest.resolve(dir,["woods_two","woods_one"],media)
	var missing:=Manifest.resolve(dir,["missing"],media)
	var bad:=Manifest.resolve(dir,["../woods_one"],media)
	var empty:=Manifest.resolve(dir,[],media)
	var success:bool=first.ok and same.ok and reversed.ok and empty.ok and not missing.ok and not bad.ok
	if success:
		success=first.conflicts.size()==1 and first.manifest.areas[0].package=="woods_one" and reversed.manifest.areas[0].package=="woods_two" and Manifest.compatible(first,same.digest) and not Manifest.compatible(first,reversed.digest) and empty.manifest.areas.is_empty()
	print("M5_MANIFEST ", "PASS" if success else "FAIL")
	quit(0 if success else 1)
