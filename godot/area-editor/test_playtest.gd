extends SceneTree
const Codec:=preload("res://area_codec.gd")
const Playtest:=preload("res://playtest.gd")
const Program:=preload("res://area_program.gd")
func _initialize():
	call_deferred("run")
func run():
	var args:=OS.get_cmdline_user_args()
	var media:=args[0]
	var game:=args[1]
	var workspace:=args[2]
	var area:=int(args[3]) if args.size()>3 else 9
	var source:=Codec.read_original(media,area)
	if not source.ok:
		push_error(str(source.error));quit(1);return
	var doc:=Codec.new_document(source)
	var pos:=Vector2i(12,11) if area==23 else Vector2i(45,25)
	var cell:=Codec.cell(source,pos.x,pos.y)
	cell.corners[0]=mini(127,int(cell.corners[0])+1)
	var change:=Codec.edit_cell(doc,source,pos.x,pos.y,cell.corners)
	var program:=Program.inspect(source)
	var moved:Dictionary={}
	for actor in program.setup_inventory.records:
		if actor.type!=9: continue
		for dy in range(-2,3):
			for dx in range(-2,3):
				if dx==0 and dy==0: continue
				var x:=int(actor.x)+dx
				var y:=int(actor.y)+dy
				var c:=Codec.cell(source,x,y)
				if c.ok and c.code==0 and c.tile!=0:
					moved=Codec.move_actor(change.document,source,int(actor.source_address)-int(program.setup),x*2,y*2)
					if moved.ok: break
			if moved.get("ok",false): break
		if moved.get("ok",false): break
	if not moved.get("ok",false): quit(1);return
	var launcher:=Playtest.new()
	var result:=await launcher.launch(self,game,workspace,media,moved.document,source,true)
	if not result.ok:
		push_error(str(result.error));launcher.stop();quit(1);return
	await create_timer(5.0).timeout
	var alive:=OS.is_process_running(launcher.server_pid) and launcher.clients.size()==2
	for pid in launcher.clients: alive=alive and OS.is_process_running(pid)
	var files:=FileAccess.file_exists(workspace.path_join("accounts/server.crt")) and FileAccess.file_exists(workspace.path_join("mods/working/AREA%03d.EMI"%area))
	print("M5_GUI_PRIVATE_PROCESSES ",alive," workspace=",files," actor_schema=",moved.document.version)
	launcher.stop()
	quit(0 if alive and files else 1)
