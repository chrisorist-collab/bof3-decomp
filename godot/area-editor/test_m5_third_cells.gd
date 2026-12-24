extends SceneTree
const C=preload("res://area_codec.gd")
const P=preload("res://area_program.gd")
func _initialize():
	var media:=OS.get_cmdline_user_args()[0]
	var s:=C.read_original(media,23)
	var width:PackedByteArray=[]
	for e in s.entries:
		if e.type==0 and e.address==0x80032000: width=s.archive.slice(e.offset,e.offset+e.size)
	for y in range(7,17):
		var cells:Array=[]
		for x in range(3,15):
			var c:=C.cell(s,x,y)
			var i:int=y*s.width+x
			cells.append("%d:%d/%d/%d"%[x,c.code, width[i/2]&15 if i%2 else width[i/2]>>4,c.corners[0]])
		print(y, " ", cells)
	var p:=P.inspect(s)
	print("setup len=",p.setup_bytes.size()," digest=",C.sha256(p.setup_bytes))
	quit()
