extends SceneTree
func delta(a:Image,b:Image)->Dictionary:
	if a==null or b==null or a.get_size()!=b.get_size(): return {"count":-1}
	a.convert(Image.FORMAT_RGB8);b.convert(Image.FORMAT_RGB8)
	var aa:=a.get_data();var bb:=b.get_data()
	var count:=0
	var lo:=Vector2i(a.get_width(),a.get_height())
	var hi:=Vector2i(-1,-1)
	for i in a.get_width()*a.get_height():
		var p:=i*3
		if aa[p]==bb[p] and aa[p+1]==bb[p+1] and aa[p+2]==bb[p+2]:continue
		count+=1
		var pos:=Vector2i(i%a.get_width(),i/a.get_width())
		lo=lo.min(pos);hi=hi.max(pos)
	return {"count":count,"min":lo,"max":hi}
func _initialize():
	var root_path:=OS.get_cmdline_user_args()[0]
	for case in ["area000-cam0","area009-cam0","area009-cam1"]:
		var scenarios:=["noop","edited","searched"] if case!="area009-cam1" else ["edited","searched"]
		for mode in scenarios:
			var best:Dictionary={"count":999999}
			var samples:=0
			var exact_pairs:=0
			for i in 6:
				var left:=Image.load_from_file(root_path.path_join(case+"-retail/captures/native-%02d.png"%i))
				for j in 6:
					var right:=Image.load_from_file(root_path.path_join(case+"-"+mode+"/captures/native-%02d.png"%j))
					var d:=delta(left,right)
					if d.count<0:continue
					samples+=1
					if d.count==0:exact_pairs+=1
					if d.count<best.count:
						best=d
						best["retail_frame"]=i
						best["variant_frame"]=j
			print("M5_PIXEL_COMPARE ",case," ",mode," exact_pairs=",exact_pairs," samples=",samples," min_delta=",best)
	quit(0)
