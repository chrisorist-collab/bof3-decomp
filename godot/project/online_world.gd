extends RefCounted
## Shared validated ONLINE world snapshot. No original media goes over the wire.
const Manifest:=preload("res://area_manifest.gd")
const Codec:=preload("res://area_codec.gd")
const RETAIL:="0000000000000000000000000000000000000000000000000000000000000000"

static func resolve(media:String)->Dictionary:
	var configured:=OS.get_environment("BOF3_ONLINE_MODS").strip_edges()
	if configured.is_empty():
		return {"ok":true,"digest":RETAIL,"wire":PackedByteArray()}
	var ordered:Array=[]
	for name in configured.split(","):
		ordered.append(name.strip_edges())
	if media.is_empty():
		return Codec.fail("Custom world needs matching game media (folder, CUE or BIN).")
	var result:=Manifest.resolve(OS.get_environment("BOF3_ONLINE_MODS_ROOT"),ordered,media)
	if not result.ok: return result
	# V1 terrain-only runtime currently supports the two existing ONLINE areas.
	var wire:=PackedByteArray()
	for id in result.maps:
		if id not in [0,9,23]:
			return Codec.fail("Custom AREA %03d is not an ONLINE replacement slot yet." % id)
		var row:Dictionary=result.maps[id]
		var offset:=wire.size()
		wire.resize(offset+16)
		wire.encode_u32(offset,id)
		wire.encode_u32(offset+4,row.original.size())
		wire.encode_u32(offset+8,row.setup.size())
		wire.encode_u32(offset+12,row.actors.size())
		wire.append_array(row.original)
		wire.append_array(row.modified)
		wire.append_array(row.setup)
		for actor in row.actors:
			var item:=wire.size()
			wire.resize(item+12)
			wire.encode_u32(item,int(actor.offset))
			wire.encode_u32(item+4,int(actor.x2))
			wire.encode_u32(item+8,int(actor.y2))
	result["wire"]=wire
	return result
