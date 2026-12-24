extends SceneTree
const Codec:=preload("res://area_codec.gd")
const Program:=preload("res://area_program.gd")
func _initialize()->void:
	var root_path:=OS.get_cmdline_user_args()[0]
	var decoded:=0
	var opaque:=0
	var conditional:=0
	var setup_complete:=0
	var setup_opaque:=0
	var candidates:=0
	var fails:=0
	for id in 200:
		var source:=Codec.read_original(root_path,id)
		if not source.ok:
			fails+=1
			continue
		var info:=Program.inspect(source)
		if info.ok:
			decoded+=1
			if info.setup_inventory.ok: setup_complete+=1
			else: setup_opaque+=1
			candidates+=info.setup_inventory.records.size()
			for row in info.exits:
				if row.key==0xffff: conditional+=1
		else: opaque+=1
		if id in [0,9,23]:
			print("AREA%03d program=%s exits=%s callback=%s" % [id,info.ok,info.get("exits",[]).size(),info.get("callback","opaque")])
			if not info.ok: fails+=1
	print("M5_PROGRAM local=%d opaque=%d conditional_links=%d setups=%d unresolved=%d candidates=%d fails=%d" % [decoded,opaque,conditional,setup_complete,setup_opaque,candidates,fails])
	quit(0 if fails==0 and decoded+opaque==200 else 1)
