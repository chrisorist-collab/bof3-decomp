extends SceneTree
const C=preload("res://area_codec.gd")
const P=preload("res://area_program.gd")
func _initialize():
	var media:=OS.get_cmdline_user_args()[0]
	for id in 200:
		var s:=C.read_original(media,id)
		var info:=P.inspect(s)
		if not info.ok: continue
		for row in info.exits:
			if id==23 or row.key==23 or row.choices.any(func(c):return c.area==23):
				print("LINK ",id," dims=",s.width,"x",s.height," ",row)
				for dy in range(-2,3):
					var cells:Array=[]
					for dx in range(-2,3):
						var c:=C.cell(s,int(row.x)+dx,int(row.y)+dy)
						cells.append([c.get("code",-1),c.get("tile",0),c.get("corners",[])])
					print("  ",dy," ",cells)
		if id==23: print("SOURCE ",s.source_path," dims=",s.width,"x",s.height," setup=",info.setup," callback=",info.callback," records=",info.setup_inventory.records)
	quit()
