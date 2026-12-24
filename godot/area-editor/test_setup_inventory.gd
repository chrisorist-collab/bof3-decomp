extends SceneTree
const Codec:=preload("res://area_codec.gd")
const Program:=preload("res://area_program.gd")
func _initialize()->void:
	var media:=OS.get_cmdline_user_args()[0]
	for area in [0,9,23]:
		var source:=Codec.read_original(media,area)
		var info:=Program.inspect(source)
		print("M5_SETUP_AREA ",area," stream=",info.setup," callback=",info.callback)
		for row in info.setup_inventory.records:
			if row.type in [0,1,8,9] and row.has("x"):
				print("M5_SETUP_RECORD ",row.source_address-info.setup," type=",row.type," x=",row.x," y=",row.y," scene=",row.scene_record," conditions=",row.conditions)
	quit()
