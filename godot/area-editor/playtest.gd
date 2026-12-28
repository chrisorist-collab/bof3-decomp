extends RefCounted
## One-click private native ONLINE playtest. Only authored JSON and separate
## test accounts/saves are written; no original archive or game save is copied.
const Codec:=preload("res://area_codec.gd")
var server_pid:=-1
var clients:Array[int]=[]
var location:=""

static func snapshot(root:String,media:String,doc:Dictionary,source:Dictionary)->Dictionary:
	if source.get("area",-1) not in [0,9,23]:
		return Codec.fail("Native playtest currently supports AREA000, AREA009 and AREA023.")
	var package:=root.path_join("mods/working")
	if DirAccess.make_dir_recursive_absolute(package)!=OK:
		return Codec.fail("Cannot create private playtest workspace.")
	var saved:=Codec.save_document(package.path_join("AREA%03d.EMI"%int(doc.target_area)),media,doc,source)
	if not saved.ok: return saved
	var checked:=preload("res://area_manifest.gd").resolve(root.path_join("mods"),["working"],media)
	if not checked.ok:return checked
	return {"ok":true,"root":root,"package":package}

func active()->bool:
	if server_pid>0 and OS.is_process_running(server_pid): return true
	for pid in clients:
		if OS.is_process_running(pid): return true
	return false

func _spawn(game:String,args:PackedStringArray,environment:Dictionary)->int:
	var previous:Dictionary={}
	for key in environment:
		previous[key]=[OS.has_environment(key),OS.get_environment(key)]
		OS.set_environment(key,str(environment[key]))
	var pid:=OS.create_process(game,args,false)
	for key in previous:
		if previous[key][0]: OS.set_environment(key,previous[key][1])
		else: OS.unset_environment(key)
	return pid

func launch(tree:SceneTree,game:String,root:String,media:String,doc:Dictionary,source:Dictionary,headless_clients:bool=false)->Dictionary:
	if active(): return Codec.fail("Close or stop the existing private playtest first.")
	if not FileAccess.file_exists(game): return Codec.fail("The matching native ONLINE playtest build is missing.")
	var result:=snapshot(root,media,doc,source)
	if not result.ok: return result
	return await _launch_snapshot(tree,game,root,media,"working","",int(doc.target_area),int(doc.target_area) if int(doc.target_area)==Codec.Blank.CUSTOM_SLOT else 0,headless_clients)

func launch_stack(tree:SceneTree,game:String,root:String,media:String,mods_root:String,order:Array,preview_area:int,start_blank:bool,headless_clients:bool=false)->Dictionary:
	if active():return Codec.fail("Close or stop the existing private playtest first.")
	if not FileAccess.file_exists(game):return Codec.fail("Matching native ONLINE playtest build is missing.")
	var result:=preload("res://world_order.gd").export_stack(mods_root,order,media,root.path_join("mods"))
	if not result.ok:return result
	var blank_id:=Codec.Blank.CUSTOM_SLOT if result.maps.get(Codec.Blank.CUSTOM_SLOT,{}).has("blank_spawn") else 9
	if start_blank and not result.maps.get(blank_id,{}).has("blank_spawn"):return Codec.fail("No validated authored blank map is active.")
	return await _launch_snapshot(tree,game,root,media,"",str(result.path),preview_area,blank_id if start_blank else 0,headless_clients)

func _launch_snapshot(tree:SceneTree,game:String,root:String,media:String,package_order:String,order_file:String,preview_area:int,start_area:int,headless_clients:bool)->Dictionary:
	location=root
	var port:=randi_range(30000,49000)
	var env:Dictionary={
		"BOF3_ONLINE_MODS_ROOT":root.path_join("mods"),
		"BOF3_ONLINE_MODS":package_order,
		"BOF3_ONLINE_ORDER_FILE":order_file,
		"BOF3_ONLINE_START_AREA":str(start_area) if start_area in [9,Codec.Blank.CUSTOM_SLOT] else "",
		"BOF3_ONLINE_STARTER_PREVIOUS_ROOT":"",
		"BOF3_ONLINE_MEDIA":media,
		"BOF3_ONLINE_ACCOUNT_DIR":root.path_join("accounts"),
		"BOF3_ONLINE_CERT":root.path_join("accounts/server.crt"),
		"BOF3_ONLINE_DISABLE_RECALL":"1",
		"BOF3_ONLINE_RECENT_FILE":root.path_join("recent.json"),
		"BOF3_ONLINE_PLAYTEST":"1",
		"BOF3_ONLINE_PLAYTEST_AREA":str(preview_area),
		"BOF3_ONLINE_PORT":str(port),
	}
	server_pid=_spawn(game,PackedStringArray(["--headless","--","--online-server"]),env)
	if server_pid<=0: return Codec.fail("Could not start private ONLINE server.")
	var deadline:=Time.get_ticks_msec()+10000
	while Time.get_ticks_msec()<deadline and OS.is_process_running(server_pid) and not FileAccess.file_exists(str(env.BOF3_ONLINE_CERT)):
		await tree.create_timer(0.2).timeout
	await tree.create_timer(1.0).timeout
	if not OS.is_process_running(server_pid) or not FileAccess.file_exists(str(env.BOF3_ONLINE_CERT)):
		stop()
		return Codec.fail("Private server did not start. Try launching again.")
	clients.clear()
	for slot in 2:
		var save_dir:=root.path_join("client%d-saves"%slot)
		DirAccess.make_dir_recursive_absolute(save_dir)
		env["BOF3_SAVE_DIR"]=save_dir
		env["BOF3_M5_EDITOR_VIEW"]=root.path_join("client%d-frame.png"%slot)
		var args:=PackedStringArray(["--",media])
		if headless_clients: args.insert(0,"--headless")
		var pid:=_spawn(game,args,env)
		if pid<=0:
			stop()
			return Codec.fail("Could not start both private clients.")
		clients.append(pid)
	return {"ok":true,"root":root,"port":port}

func stop()->void:
	# Only PIDs created by this private editor playtest are stopped.
	for pid in clients:
		if OS.is_process_running(pid): OS.kill(pid)
	clients.clear()
	if server_pid>0 and OS.is_process_running(server_pid): OS.kill(server_pid)
	server_pid=-1
