extends RefCounted
## Shared validated ONLINE world snapshot. No original media goes over the wire.
const Manifest:=preload("res://area_manifest.gd")
const Codec:=preload("res://area_codec.gd")
const Order:=preload("res://world_order.gd")
const IDs:=preload("res://area_identity.gd")
const RETAIL:="0000000000000000000000000000000000000000000000000000000000000000"

## Ordinary local ONLINE uses the shipped reference-only starter as part of
## the same world, not an isolated server/account store. Explicit mod stacks,
## private test ports and retail-only tests retain their selected behavior.
static func standard_root()->String:
	var source:=ProjectSettings.globalize_path("res://").path_join("../worlds").simplify_path()
	var packaged:=OS.get_executable_path().get_base_dir().path_join("../worlds").simplify_path()
	for candidate:String in [source,packaged]:
		if FileAccess.file_exists(candidate.path_join("starter/AREA200.EMI")):return candidate
	return ""

static func configure_standard_world()->bool:
	if OS.get_environment("BOF3_ONLINE_RETAIL_ONLY")=="1":return false
	var port:=int(OS.get_environment("BOF3_ONLINE_PORT"))
	if port>=1024 and port<=65535 and port!=7000:return false
	if not OS.get_environment("BOF3_ONLINE_MODS").strip_edges().is_empty() or not OS.get_environment("BOF3_ONLINE_ORDER_FILE").strip_edges().is_empty() or not OS.get_environment("BOF3_ONLINE_MODS_ROOT").strip_edges().is_empty():return false
	var root:=standard_root()
	if root.is_empty():return false
	OS.set_environment("BOF3_ONLINE_MODS_ROOT",root)
	OS.set_environment("BOF3_ONLINE_MODS","starter")
	OS.set_environment("BOF3_ONLINE_START_AREA",str(IDs.CUSTOM_STARTER))
	OS.set_environment("BOF3_ONLINE_STARTER_PREVIOUS_ROOT",root.path_join("compatibility"))
	return true

static func server_media()->String:
	var media:=OS.get_environment("BOF3_ONLINE_MEDIA").strip_edges()
	if not media.is_empty():return media
	var root:=standard_root()
	if not root.is_empty():
		var hint:=root.get_base_dir().path_join("starter-media.txt")
		if FileAccess.file_exists(hint):
			media=FileAccess.get_file_as_string(hint).strip_edges()
			if not media.is_empty():return media
	return str(ProjectSettings.get_setting("bof3/playtest/disc_path",""))

# Adding ONLY the independent logical map cannot invalidate retail positions
# or alter the original geometry. Never permit this migration for overrides.
static func retail_compatible(current:Dictionary)->bool:
	var maps:Dictionary=current.get("maps",{})
	return current.get("ok",false) and maps.size()==1 and maps.get(IDs.CUSTOM_STARTER,{}).has("blank_spawn")

static func resolve(media:String)->Dictionary:
	var configured:=OS.get_environment("BOF3_ONLINE_MODS").strip_edges()
	var order_file:=OS.get_environment("BOF3_ONLINE_ORDER_FILE").strip_edges()
	if configured.is_empty() and order_file.is_empty():
		return {"ok":true,"digest":RETAIL,"wire":PackedByteArray()}
	if media.is_empty():
		return Codec.fail("Custom world needs matching game media (folder, CUE or BIN).")
	var result:Dictionary
	if not order_file.is_empty():
		result=Order.load_order(order_file,media)
	else:
		var ordered:Array=[]
		for name in configured.split(","):ordered.append(name.strip_edges())
		result=Manifest.resolve(OS.get_environment("BOF3_ONLINE_MODS_ROOT"),ordered,media)
	if not result.ok: return result
	if result.digest==RETAIL:return {"ok":true,"digest":RETAIL,"wire":PackedByteArray()}
	# Native world overrides are restricted to the three qualified replacement slots.
	var wire:=PackedByteArray()
	for id in result.maps:
		if IDs.install_slot(id)<0:
			return Codec.fail("Custom AREA %03d is not an ONLINE replacement slot yet." % id)
		var row:Dictionary=result.maps[id]
		var offset:=wire.size()
		var expanded:bool=row.modified.size()!=row.original.size()
		var blank:bool=row.has("blank_spawn")
		if IDs.registered(id) and not blank:return Codec.fail("A custom logical area requires authored blank geometry.")
		var edited_exits:bool=not row.exits.is_empty() or blank
		var native_links:Array=[]
		if blank:
			for link:Dictionary in row.blank_links:
				for branch:Dictionary in link.get("branches",[]):
					var native_branch:=branch.duplicate()
					native_branch.x=int(link.x)|((int(branch.condition)+1)<<8);native_branch.y=link.y
					if link.has("gate"):native_branch.gate=link.gate
					native_links.append(native_branch)
				native_links.append(link)
		else:native_links=row.exits
		var borrowed:bool=not row.borrowed.is_empty()
		var floors:bool=not row.borrowed_floors.is_empty()
		var has_settings:bool=row.has("blank_settings")
		var has_signs:bool=row.has("blank_interactions")
		var has_camera:bool=row.has("blank_camera")
		var source_width:bool=row.has("blank_source_width_regions")
		var source_effects:bool=row.has("source_effect_proofs")
		var source_walk:bool=row.has("source_walk_proofs")
		var header:=16+4*int(expanded)+4*int(edited_exits)+4*int(borrowed)+4*int(floors)+4*int(has_settings)+4*int(has_signs)+4*int(source_width)+4*int(source_effects)+4*int(source_walk)
		wire.resize(offset+header)
		wire.encode_u32(offset,id)
		wire.encode_u32(offset+4,row.original.size()|(0x80000000 if expanded else 0)|(0x40000000 if edited_exits else 0)|(0x20000000 if borrowed else 0)|(0x10000000 if floors else 0)|(0x08000000 if blank else 0)|(0x04000000 if has_settings else 0)|(0x02000000 if has_signs else 0)|(0x01000000 if has_camera else 0)|(0x00800000 if row.get("blank_relief",false) else 0)|(0x00400000 if row.get("blank_native_steps",false) else 0)|(0x00200000 if source_width else 0)|(0x00100000 if source_effects else 0)|(0x00080000 if source_walk else 0))
		wire.encode_u32(offset+8,row.setup.size())
		wire.encode_u32(offset+12,row.actors.size())
		if expanded:wire.encode_u32(offset+16,row.modified.size())
		if edited_exits:wire.encode_u32(offset+16+4*int(expanded),native_links.size())
		if borrowed:wire.encode_u32(offset+16+4*int(expanded)+4*int(edited_exits),row.borrowed.size())
		if floors:wire.encode_u32(offset+16+4*int(expanded)+4*int(edited_exits)+4*int(borrowed),row.borrowed_floors.size())
		if has_settings:wire.encode_u32(offset+header-4-4*int(has_signs)-4*int(source_width)-4*int(source_effects)-4*int(source_walk),row.blank_settings.zones.size())
		if has_signs:wire.encode_u32(offset+header-4-4*int(source_width)-4*int(source_effects)-4*int(source_walk),row.blank_interactions.size())
		if source_width:wire.encode_u32(offset+header-4-4*int(source_effects)-4*int(source_walk),row.blank_source_width_regions.size())
		if source_effects:wire.encode_u32(offset+header-4-4*int(source_walk),row.source_effect_proofs.size())
		if source_walk:wire.encode_u32(offset+header-4,row.source_walk_proofs.size())
		wire.append_array(row.original)
		wire.append_array(row.modified)
		wire.append_array(row.setup)
		for actor in row.actors:
			var item:=wire.size()
			wire.resize(item+12)
			wire.encode_u32(item,int(actor.offset))
			wire.encode_u32(item+4,int(actor.x2))
			wire.encode_u32(item+8,int(actor.y2))
		if blank:
			var item:=wire.size()
			wire.resize(item+12)
			wire.encode_u32(item,int(row.blank_spawn.x2))
			wire.encode_u32(item+4,int(row.blank_spawn.y2))
			wire.encode_u32(item+8,int(row.blank_spawn.facing))
		for link:Dictionary in native_links:
			var item:=wire.size()
			wire.resize(item+24)
			wire.encode_u32(item,int(link.x if blank else link.row))
			var source_ref:Dictionary=link.get("gate",{}).get("source_exit",{})
			var source_bits:int=0 if source_ref.is_empty() else ((int(source_ref.area)+1)<<11)|(int(source_ref.row)<<19)
			var g:Dictionary=link.get("gate",{})
			var span:int=int(g.get("span",2))
			# Preserve historical span 2/3 codes. Only source-verified extended groups use the other codes.
			var span_code:int=span-2 if span in [2,3] else (2 if span==1 else span-1)
			var gate_bits:int=((span_code&1)<<27)|((span_code&14)<<28)|(1<<28 if g.get("relief",false) else 0)
			wire.encode_u32(item+4,(int(link.y)|(int(g.get("side",0))<<8)|source_bits|gate_bits) if blank else (int(link.choice)&0xffffffff))
			wire.encode_u32(item+8,int(link.area))
			wire.encode_u32(item+12,int(link.x2))
			wire.encode_u32(item+16,int(link.y2))
			wire.encode_u32(item+20,int(link.facing))
		var blend_extensions:=PackedByteArray()
		for ref:Dictionary in row.borrowed:
			var item:=wire.size()
			wire.resize(item+16)
			wire.encode_u32(item,int(ref.id))
			wire.encode_u32(item+4,int(ref.area))
			wire.encode_u32(item+8,Codec.CornerRecipe.wire_offset(int(ref.offset),ref.join) if ref.has("join") else int(ref.offset))
			wire.encode_u32(item+12,Codec.CornerRecipe.wire_category(ref.join) if ref.has("join") else ((0x60000001 if ref.blend.format=="opaque-native-3" else 0x40000001)|(int(ref.blend.turn)<<8)) if ref.has("blend") else int(ref.category)|((int(ref.orientation)+1)<<8) if ref.has("orientation") else int(ref.category))
			if ref.has("blend"):
				var extension:PackedByteArray=load("res://native_blend_wire.gd").extension(media,ref)
				if extension.size()!=(120 if ref.blend.format=="opaque-native-3" else 44):return Codec.fail("Unable to reconstruct the verified custom-only blend mask.")
				blend_extensions.append_array(extension)
		wire.append_array(blend_extensions)
		for floor_ref:Dictionary in row.borrowed_floors:
			var item:=wire.size()
			wire.resize(item+12)
			wire.encode_u32(item,int(floor_ref.x)|(int(floor_ref.get("side",0))<<8))
			wire.encode_u32(item+4,int(floor_ref.y))
			wire.encode_u32(item+8,int(floor_ref.id))
		if has_settings:
			var settings:Dictionary=row.blank_settings
			var item:=wire.size()
			wire.resize(item+8+20*settings.zones.size())
			wire.encode_u32(item,int(settings.rate))
			wire.encode_u32(item+4,int(settings.music_area)&0xffffffff)
			item+=8
			for zone:Dictionary in settings.zones:
				for key in ["x0","y0","x1","y1","rate"]:
					wire.encode_u32(item,int(zone[key]));item+=4
		if has_signs:
			for sign:Dictionary in row.blank_interactions:
				var at:=wire.size()
				var ascii:PackedByteArray=sign.text.to_ascii_buffer()
				wire.resize(at+108)
				wire.encode_u32(at,int(sign.x));wire.encode_u32(at+4,int(sign.y));wire.encode_u32(at+8,ascii.size())
				for i in ascii.size():wire[at+12+i]=ascii[i]
				if sign.has("condition") and int(sign.condition)!=0x4001:wire.encode_u32(at+104,int(sign.condition)+1)
		if has_camera:
			for key in ["x0","y0","x1","y1"]:
				var at:=wire.size();wire.resize(at+4);wire.encode_u32(at,int(row.blank_camera[key]))
		if source_width:
			for region:Dictionary in row.blank_source_width_regions:
				for key in ["area","sx","sy","dx","dy","w","h","z"]:
					var at:=wire.size();wire.resize(at+4);wire.encode_u32(at,int(region[key])&0xffffffff)
		if source_effects:
			for proof:Dictionary in row.source_effect_proofs:
				for key in ["offset","area","source_offset"]:
					var at:=wire.size();wire.resize(at+4);wire.encode_u32(at,int(proof[key]))
		if source_walk:
			for proof:Dictionary in row.source_walk_proofs:
				for key in ["dst","area","src","z"]:
					var at:=wire.size();wire.resize(at+4);wire.encode_u32(at,int(proof[key])&0xffffffff)
	var inbound:Array=[]
	for id in result.maps:
		for r:Dictionary in result.maps[id].get("inbound_links",[]):
			inbound.append([r.source_area,r.row,r.original_target,id,r.x2,r.y2,r.facing])
	if not inbound.is_empty():
		var at:=wire.size();wire.resize(at+8+28*inbound.size())
		wire.encode_u32(at,0xfffffffe);wire.encode_u32(at+4,inbound.size());at+=8
		for r in inbound:
			for value in r:wire.encode_u32(at,int(value));at+=4
	result["wire"]=wire
	return result


## A visual-only revision may rebind saved positions without altering cards.
## Both manifests must be independently resolved from the same local disc.
static func visual_compatible(previous:Dictionary,current:Dictionary)->bool:
	return position_compatible(previous,current,false)

## Zone rates and fixed source cue references may change without invalidating
## a position. Terrain, collision, callbacks and entry/exit links may not.
static func position_compatible(previous:Dictionary,current:Dictionary,allow_zone_change:bool=false)->bool:
	if not previous.get("ok",false) or not current.get("ok",false) or previous.get("digest","")==current.get("digest",""):
		return false
	var old_maps:Dictionary=previous.get("maps",{})
	var new_maps:Dictionary=current.get("maps",{})
	if old_maps.size()!=1 or new_maps.size()!=1:return false
	var id:=int(old_maps.keys()[0])
	if not id in [9,IDs.CUSTOM_STARTER] or not new_maps.has(id):return false
	return _position_contract(old_maps[id],new_maps[id],allow_zone_change,false)

## Compare only the native position contract. A legacy AREA009 authored map
## can be migrated to logical AREA200 once, with old self-links remapped.
static func _position_contract(old:Dictionary,next:Dictionary,allow_zone_change:bool,legacy_alias:bool)->bool:
	for key in ["original","setup","actors","exits","blank_spawn","blank_links"]:
		if not old.has(key) or not next.has(key):return false
		if key!="blank_links" and old[key]!=next[key]:return false
	var links:Array=old.blank_links.duplicate(true)
	if legacy_alias:
		for row:Dictionary in links:
			if int(row.area)==9:row.area=IDs.CUSTOM_STARTER
			for branch:Dictionary in row.get("branches",[]):
				if int(branch.area)==9:branch.area=IDs.CUSTOM_STARTER
	if links!=next.blank_links or old.get("inbound_links",[])!=next.get("inbound_links",[]):return false
	if not allow_zone_change and (old.get("blank_settings",{})!=next.get("blank_settings",{}) or old.get("blank_interactions",[])!=next.get("blank_interactions",[])):return false
	var original_size:int=old.original.size()
	var old_data:PackedByteArray=old.modified
	var next_data:PackedByteArray=next.modified
	if old_data.size()<original_size or next_data.size()<original_size:return false
	return old_data.slice(0,0x24)==next_data.slice(0,0x24) and old_data.slice(0x26,original_size)==next_data.slice(0x26,original_size)

## Retain small reference-only predecessor documents, not build copies.
## Resolve them against the same original disc and compare position contracts.
static func compatible_starter_revisions(root_path:String,current:Dictionary,media:String)->Array[String]:
	var digests:Array[String]=[]
	var directory:=DirAccess.open(root_path)
	if directory==null:return digests
	var candidates:Array[String]=[root_path]
	for name:String in directory.get_directories():
		if candidates.size()>=17:break
		if name.begins_with("revision-") and not directory.is_link(name):candidates.append(root_path.path_join(name))
	for candidate:String in candidates:
		var previous:=Manifest.resolve(candidate,["starter"],media)
		if position_compatible(previous,current,true) and not digests.has(previous.digest):digests.append(previous.digest)
	return digests

## Only independently resolved, single-blank legacy starter manifests that
## share the exact native position contract may migrate account AREA009 -> 200.
static func legacy_starter_revisions(root_path:String,current:Dictionary,media:String)->Array[String]:
	var digests:Array[String]=[]
	var directory:=DirAccess.open(root_path)
	var maps:Dictionary=current.get("maps",{})
	if directory==null or maps.size()!=1 or not maps.get(IDs.CUSTOM_STARTER,{}).has("blank_spawn"):return digests
	var candidates:Array[String]=[root_path]
	for name:String in directory.get_directories():
		if candidates.size()>=17:break
		if name.begins_with("revision-") and not directory.is_link(name):candidates.append(root_path.path_join(name))
	for candidate:String in candidates:
		var previous:=Manifest.resolve(candidate,["starter"],media)
		var old_maps:Dictionary=previous.get("maps",{})
		if previous.get("ok",false) and old_maps.size()==1 and old_maps.get(9,{}).has("blank_spawn") and _position_contract(old_maps[9],maps[IDs.CUSTOM_STARTER],true,true):
			if not digests.has(previous.digest):digests.append(previous.digest)
	return digests
