extends SceneTree
const Codec:=preload("res://area_codec.gd")
const Tiles:=preload("res://native_tiles.gd")
func _initialize()->void:
	var args:=OS.get_cmdline_user_args()
	var failures:=0
	for id in [0,9,23]:
		var source:=Codec.read_original(args[0],id)
		if not source.ok:
			failures+=1
			continue
		var tiles:=Tiles.new(source)
		var seen:Dictionary={}
		for y in int(source.height):
			for x in int(source.width):
				var tile:=int(source.bundle.decode_u16(source.grid+2*(y*source.width+x)))
				if tile!=0 and not seen.has(tile):
					seen[tile]=true
					tiles.swatch(tile)
		print("M5_SWATCHES AREA%03d unique=%d decoded=%d unresolved=%d" % [id,seen.size(),tiles.decoded,tiles.unresolved])
		if tiles.decoded==0 or seen.size()!=tiles.decoded+tiles.unresolved:
			failures+=1
	quit(0 if failures==0 else 1)
