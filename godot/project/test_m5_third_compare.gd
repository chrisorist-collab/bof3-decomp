extends SceneTree
func diff(a:Image,b:Image)->Dictionary:
	var count:=0;var low:=Vector2i(a.get_width(),a.get_height());var high:=Vector2i(-1,-1)
	for y in a.get_height():
		for x in a.get_width():
			if a.get_pixel(x,y)!=b.get_pixel(x,y):
				count+=1;low=low.min(Vector2i(x,y));high=high.max(Vector2i(x,y))
	return {"changed":count,"min":str(low),"max":str(high)}
func _initialize():
	var root_path:=OS.get_cmdline_user_args()[0]
	var fails:=0
	for v in ["visual","actor"]:
		var equal:=0;var min_changed:=999999;var max_changed:=0
		var bbox:Dictionary={}
		for i in 6:
			var a:=Image.load_from_file(root_path.path_join("retail-"+v+"/captures0/native-%02d.png"%i))
			for j in 6:
				var b:=Image.load_from_file(root_path.path_join("noop-"+v+"/captures0/native-%02d.png"%j))
				var e:=Image.load_from_file(root_path.path_join("edited-"+v+"/captures0/native-%02d.png"%j))
				if a.get_data()==b.get_data():equal+=1
				var r:=diff(a,e)
				if r.changed<min_changed:min_changed=r.changed;bbox=r
				max_changed=maxi(max_changed,r.changed)
		print("M5_THIRD_VISUAL ",v," exact=",equal,"/36 edited changed=",min_changed,"..",max_changed," bbox=",bbox)
		if equal!=36 or min_changed==0:fails+=1
	quit(0 if fails==0 else 1)
