extends SceneTree

const Codec := preload("res://area_codec.gd")
var failures := 0
func check(ok: bool, message: String) -> void:
	if not ok:
		failures += 1
		printerr(message)

func _initialize() -> void:
	var args := OS.get_cmdline_user_args()
	if args.size()!=2:
		printerr("Expected disc and isolated output directory.")
		quit(2)
		return
	var root := args[0]
	var output := args[1]
	var media := Codec.check_media(root)
	if not media.ok:
		printerr(media.error)
		quit(2)
		return
	var count := 0
	var total_cells := 0
	var max_size := 0
	var min_width := 256
	var max_width := 0
	var min_height := 256
	var max_height := 0
	for area in 200:
		var source := Codec.read_original(root,area)
		check(source.ok,"AREA%03d: %s" % [area,source.get("error","")])
		if not source.ok:
			continue
		count+=1
		total_cells+=source.width*source.height
		max_size=maxi(max_size,source.bundle.size())
		min_width=mini(min_width,source.width)
		max_width=maxi(max_width,source.width)
		min_height=mini(min_height,source.height)
		max_height=maxi(max_height,source.height)
		var doc := Codec.new_document(source)
		var unedited := Codec.materialize(doc,source)
		check(unedited.ok and unedited.bundle==source.bundle,"Unchanged bundle mismatch %d" % area)
		var entry: Dictionary=source.entries[source.map_entry]
		var original:PackedByteArray=source.archive
		var composed:=Codec.compose_archive(doc,source)
		check(composed.ok and composed.archive==original,"In-memory archive composition mismatch %d" % area)
		var recomposed := original.duplicate()
		for i in unedited.bundle.size():
			recomposed[entry.offset+i]=unedited.bundle[i]
		check(recomposed==original,"Unchanged archive mismatch %d" % area)
		if area not in [0,9,23]:
			continue
		var x := int(source.width/2)
		var y := int(source.height/2)
		var old:=Codec.cell(source,x,y)
		var heights: Array=old.corners.duplicate()
		heights[0]=heights[0]+1 if heights[0]<127 else heights[0]-1
		var edited:=Codec.edit_cell(doc,source,x,y,heights)
		check(edited.ok,"Typed edit failed")
		if not edited.ok:
			continue
		var changed:=0
		for i in source.bundle.size():
			if source.bundle[i]!=edited.bundle[i]:
				changed+=1
				check(i==48+(y*source.width+x)*4,"Unexpected materialization byte")
		check(changed==1,"Expected one changed signed height byte")
		var materialized:=Codec.compose_archive(edited.document,source)
		check(materialized.ok and materialized.archive.size()==original.size(),"Edited archive composition failed")
		if materialized.ok:
			var verified:=Codec.parse_archive(materialized.archive)
			check(verified.ok and verified.bundle==edited.bundle,"Edited archive reparses")
			check(materialized.archive.slice(0,entry.offset)==original.slice(0,entry.offset),"Changed non-map prefix")
			check(materialized.archive.slice(entry.offset+entry.size)==original.slice(entry.offset+entry.size),"Changed non-map suffix")
		var path:=output.path_join("AREA%03d.EMI" % area)
		var saved:=Codec.save_document(path,root,edited.document,source)
		check(saved.ok,"Save failed: "+str(saved.get("error","")))
		var reloaded:=Codec.load_document(path,source)
		check(reloaded.ok and reloaded.bundle==edited.bundle,"Reload mismatch")
		var encoded:=FileAccess.get_file_as_string(path)
		check(encoded.length()<512 and not encoded.contains("MATH_TBL"),"Document contains unexpected data")
		check(Codec.save_document(path,root,reloaded.document,source).ok,"Atomic resave failed")
		check(FileAccess.get_file_as_string(path)==encoded,"Serialization is not deterministic")
		var malformed:Dictionary=edited.document.duplicate(true)
		malformed.edits[0].corners[0]=128
		check(not Codec.materialize(malformed,source).ok,"Out-of-range height accepted")
		malformed=edited.document.duplicate(true)
		malformed.source_sha256="wrong"
		check(not Codec.materialize(malformed,source).ok,"Wrong source accepted")
		malformed=edited.document.duplicate(true)
		malformed.edits.append(malformed.edits[0].duplicate())
		check(not Codec.materialize(malformed,source).ok,"Duplicate edit accepted")
		check(not Codec.save_document(root.path_join("AREA%03d.EMI" % area),root,edited.document,source).ok,"Media path accepted")
		check(Codec.read_original(root,area).source_sha256==source.source_sha256,"Source hash changed")
		var opened:=Vector2i(-1,-1)
		for oy in range(1,source.height-1):
			for ox in range(1,source.width-1):
				var native:=Codec.cell(source,ox,oy)
				if native.code==0 and native.tile!=0:
					opened=Vector2i(ox,oy)
					break
			if opened.x>=0: break
		check(opened.x>=0,"No open floor for test")
		if opened.x>=0:
			var blocked:=Codec.set_solid(doc,source,opened.x,opened.y,true)
			check(blocked.ok,"Solid edit failed")
			if blocked.ok:
				var collision_offset:int=source.code+opened.y*source.width+opened.x
				check(blocked.bundle[collision_offset]==0x10,"Wrong collision code")
				var original_again:=Codec.set_solid(blocked.document,source,opened.x,opened.y,false)
				check(original_again.ok and original_again.bundle==source.bundle,"Collision restore mismatch")
				var altered:=0
				for j in source.bundle.size():
					if blocked.bundle[j]!=source.bundle[j]:
						altered+=1
						check(j==collision_offset,"Collision touched unrelated field")
				check(altered==1,"Collision edit was not exactly one byte")
		print("AREA%03d EDIT_ROUNDTRIP size=%d grid=%dx%d patch_bytes=%d" % [area,source.bundle.size(),source.width,source.height,encoded.length()])
	print("AREA_CODEC count=%d cells=%d width=%d..%d height=%d..%d max_bundle=%d failures=%d" % [count,total_cells,min_width,max_width,min_height,max_height,max_size,failures])
	quit(0 if failures==0 and count==200 else 1)
