extends SceneTree
const Codec:=preload("res://area_codec.gd")
const Program:=preload("res://area_program.gd")
const Manifest:=preload("res://area_manifest.gd")
var fails:=0
func check(ok:bool,label:String)->void:
	if not ok:
		fails+=1
		printerr("M5_ACTOR_FAIL "+label)
func destination(source:Dictionary,row:Dictionary)->Vector2i:
	for distance in range(1,9):
		for dy in range(-distance,distance+1):
			for dx in range(-distance,distance+1):
				if absi(dx)+absi(dy)!=distance: continue
				var p:=Vector2i(int(row.x)+dx,int(row.y)+dy)
				if p.x<=0 or p.y<=0 or p.x>=source.width-1 or p.y>=source.height-1: continue
				var c:=Codec.cell(source,p.x,p.y)
				if c.code==0 and c.tile!=0: return p
	return Vector2i(-1,-1)
func _initialize()->void:
	var args:=OS.get_cmdline_user_args()
	var root:=args[1]
	var folder:=root.path_join("actor_moves")
	DirAccess.make_dir_recursive_absolute(folder)
	for id in [0,9,23]:
		var source:=Codec.read_original(args[0],id)
		var info:=Program.inspect(source)
		check(info.setup_bytes.size()==(2180 if id==0 else (328 if id==9 else 304)),"full original setup stream")
		var doc:=Codec.new_document(source)
		var row:Dictionary={}
		for candidate in info.setup_inventory.records:
			if candidate.type==9:
				row=candidate
				break
		check(not row.is_empty(),"search actor found")
		if row.is_empty(): continue
		var pos:=destination(source,row)
		check(pos.x>0,"destination")
		var offset:=int(row.source_address)-int(info.setup)
		var result:=Codec.move_actor(doc,source,offset,pos.x*2,pos.y*2)
		check(result.ok,"move valid "+str(result.get("error","")))
		if not result.ok: continue
		check(result.document.version==2 and result.document.actors.size()==1 and result.bundle==source.bundle,"only setup position metadata changed")
		var invalid:Dictionary=result.document.duplicate(true)
		invalid.actors[0].offset=offset+1
		check(not Codec.materialize(invalid,source).ok,"interior non-record offset rejected")
		invalid=result.document.duplicate(true)
		invalid.actors[0].x2=0
		check(not Codec.materialize(invalid,source).ok,"edge coordinate rejected")
		invalid=result.document.duplicate(true)
		invalid.actors.append(invalid.actors[0].duplicate())
		check(not Codec.materialize(invalid,source).ok,"duplicate actor edit rejected")
		var save:=folder.path_join("AREA%03d.EMI"%id)
		check(Codec.save_document(save,args[0],result.document,source).ok,"save")
		var loaded:=Codec.load_document(save,source)
		check(loaded.ok and loaded.document==result.document and FileAccess.get_file_as_string(save).length()<512,"reference-only reload")
		var restored:=Codec.move_actor(result.document,source,offset,int(row.x*2),int(row.y*2))
		check(restored.ok and restored.document.get("actors",[]).is_empty() and restored.document.version==1,"source position restored")
		print("M5_ACTOR_FIXTURE area=",id," offset=",offset," old_x2=",int(row.x*2)," old_y2=",int(row.y*2)," new_x2=",pos.x*2," new_y2=",pos.y*2)
		if id==0:
			for conditional in info.setup_inventory.records:
				if conditional.type!=1 or conditional.conditions.is_empty(): continue
				var target:=destination(source,conditional)
				var moved:=Codec.move_actor(result.document,source,int(conditional.source_address)-int(info.setup),target.x*2,target.y*2)
				check(moved.ok and moved.document.actors.size()==2,"conditional identity supported")
				break
	var manifest:=Manifest.resolve(root,["actor_moves"],args[0])
	check(manifest.ok and manifest.maps[0].actors.size()==1 and manifest.maps[9].actors.size()==1 and manifest.maps[23].actors.size()==1,"manifest actor payload")
	print("M5_ACTOR_CODEC failures=",fails)
	quit(0 if fails==0 else 1)
