extends RefCounted
## Deterministic ONLINE world identity prototype. Same validated media and effective
## documents give the same digest on independent installations. No network hooks yet.
const Codec:=preload("res://area_codec.gd")
const Blank:=preload("res://blank_area.gd")
const IDs:=preload("res://area_identity.gd")
const VERSION:=1

static func _safe_name(name:Variant)->bool:
	if not name is String or name.length()<1 or name.length()>64 or name=="." or name=="..":
		return false
	for i in name.length():
		var c:int=name.unicode_at(i)
		if not ((c>=48 and c<=57) or (c>=65 and c<=90) or (c>=97 and c<=122) or c in [45,95]):
			return false
	return true

static func resolve(mods_root:String, ordered:Array, media_root:String)->Dictionary:
	if ordered.size()>128:
		return Codec.fail("Too many active mod packages.")
	var checked:=Codec.check_media(media_root)
	if not checked.ok:
		return checked
	var seen:Dictionary={}
	var effective:Dictionary={}
	var conflicts:Array=[]
	var identity:Array=[]
	var maps:Dictionary={}
	var package_root:=DirAccess.open(mods_root)
	if package_root==null and not ordered.is_empty():
		return Codec.fail("Mod directory is unavailable.")
	for name in ordered:
		if not _safe_name(name) or seen.has(name):
			return Codec.fail("Invalid or duplicate mod package name.")
		seen[name]=true
		if package_root.is_link(name):
			return Codec.fail("Mod package cannot be a redirected path.")
		var directory:=mods_root.path_join(name)
		var dir:=DirAccess.open(directory)
		if dir==null:
			return Codec.fail("Missing mod package "+str(name))
		var files:=dir.get_files()
		files.sort()
		var package_count:=0
		var package_areas:Dictionary={}
		for filename in files:
			var upper:=filename.to_upper()
			if not upper.begins_with("AREA") or not upper.ends_with(".EMI"):
				continue
			if upper.length()!=11 or not upper.substr(4,3).is_valid_int() or dir.is_link(filename):
				return Codec.fail("Invalid AREA override filename or redirected document.")
			var id:=int(upper.substr(4,3))
			if not IDs.valid(id) or upper!="AREA%03d.EMI"%id:
				return Codec.fail("Invalid replacement AREA ID.")
			if package_areas.has(id):return Codec.fail("Duplicate replacement AREA in one package.")
			package_areas[id]=true
			var source:=Codec.read_original(media_root,IDs.carrier(id))
			if not source.ok:
				return source
			var loaded:=Codec.load_document(directory.path_join(filename),source)
			if loaded.ok and (int(loaded.document.target_area)!=id or (IDs.registered(id) and not loaded.get("blank_draft",false))):return Codec.fail("AREA filename/logical identity mismatch.")
			if not loaded.ok:
				return Codec.fail(str(name)+"/"+filename+": "+str(loaded.error))
			var digest:=Codec.sha256(JSON.stringify(loaded.document,"",true,true).to_utf8_buffer())
			var row:Dictionary={"area":id,"package":name,"override_sha256":digest,"source_sha256":source.source_sha256}
			if IDs.registered(id):row.base_area=IDs.carrier(id)
			package_count+=1
			if effective.has(id):
				conflicts.append({"area":id,"winner":effective[id].package,"ignored":name})
			else:
				effective[id]=row
				var merged:=Codec.materialize(loaded.document,source)
				if not merged.ok: return merged
				if merged.get("editor_only_rotation",false):return Codec.fail("Native moving geometry in AREA%03d is standalone editor authoring only; runtime validation is deferred."%id)
				if merged.get("editor_only_construction",false):return Codec.fail("Original construction geometry in AREA%03d is standalone authoring only; multiplayer validation is deferred."%id)
				if merged.get("editor_only_actors",false):return Codec.fail("Actor positions in AREA%03d are standalone authoring only; native runtime qualification is deferred."%id)
				if merged.get("editor_only_paint",false):return Codec.fail("Manual terrain art in AREA%03d is standalone authoring only; native runtime qualification is deferred."%id)
				maps[id]={"original":source.bundle,"modified":merged.bundle,"setup":merged.setup,"actors":merged.actors,"exits":merged.exits,"borrowed":merged.borrowed,"borrowed_floors":merged.borrowed_floors}
				if merged.get("blank_draft",false):
					if merged.get("wall_missing",0)>0:return Codec.fail("Authored AREA has %d unpainted native wall edges."%merged.wall_missing)
					if merged.get("relief_unsafe_seams",0)>0:return Codec.fail("Authored AREA has %d unfinished open-floor seams. Weld the edges or mark the steep side solid."%merged.relief_unsafe_seams)
					if loaded.document.has("corner_cells"):maps[id]["blank_relief"]=true
					if loaded.document.get("native_steps",false):maps[id]["blank_native_steps"]=true
					if loaded.document.has("source_width_regions"):maps[id]["blank_source_width_regions"]=loaded.document.source_width_regions
					if not merged.get("source_effect_proofs",[]).is_empty():maps[id]["source_effect_proofs"]=merged.source_effect_proofs
					if not merged.get("source_walk_proofs",[]).is_empty():maps[id]["source_walk_proofs"]=merged.source_walk_proofs
					if loaded.document.spawn.is_empty() or loaded.document.new_exits.is_empty():return Codec.fail("Blank AREA needs an authored spawn and exit before ONLINE activation.")
					if not Codec.exit_destination(merged.bundle,int(loaded.document.spawn.x2)+2,int(loaded.document.spawn.y2)):
						return Codec.fail("Blank AREA spawn needs a second adjacent open position for ONLINE players.")
					for x2 in [int(loaded.document.spawn.x2),int(loaded.document.spawn.x2)+2]:
						if not Blank.reach_zero(merged.width_table,merged.bundle[0],merged.bundle[1],x2,int(loaded.document.spawn.y2)):
							return Codec.fail("Blank AREA spawn needs a native-reachable open position for both players.")
					if int(merged.get("pending_self_gates",0))>0:return Codec.fail("Complete both original self-gate thresholds before ONLINE activation.")
					maps[id]["blank_spawn"]=loaded.document.spawn
					maps[id]["blank_links"]=loaded.document.new_exits
					if loaded.document.has("inbound_links"):maps[id]["inbound_links"]=loaded.document.inbound_links
					if loaded.document.has("zone_settings"):maps[id]["blank_settings"]=loaded.document.zone_settings
					if loaded.document.has("interactions"):maps[id]["blank_interactions"]=loaded.document.interactions
					if loaded.document.has("camera_bounds"):maps[id]["blank_camera"]=loaded.document.camera_bounds
		if package_count==0:
			return Codec.fail("Mod package has no AREA overrides: "+str(name))
	# The native carrier implementation has one authored blank state bank.
	# Legacy AREA009 and AREA200 blanks are individually supported, not simultaneously.
	var blank_count:=0
	for id in maps:blank_count+=int(maps[id].has("blank_spawn"))
	if blank_count>1:return Codec.fail("Choose one authored blank world (legacy AREA009 or custom AREA200).")
	# Resolve precedence first, then validate each destination against the
	# effective map (not merely the original map or a shadowed override).
	var target_maps:Dictionary={}
	var inbound_seen:Dictionary={}
	for id in maps:
		for row:Dictionary in maps[id].get("inbound_links",[]):
			var key:=Vector2i(row.source_area,row.row)
			if maps.has(int(row.source_area)) or inbound_seen.has(key):return Codec.fail("Inbound source must remain the original AREA and have one effective redirect.")
			inbound_seen[key]=true
	for id in maps:
		var destinations:Array=maps[id].exits.duplicate()
		for row:Dictionary in maps[id].get("blank_links",[]):destinations.append_array(Blank.exit_destinations(row))
		for link:Dictionary in destinations:
			var target_id:=int(link.area)
			if maps.has(target_id):target_maps[target_id]=maps[target_id].modified
			elif not target_maps.has(target_id):
				if not IDs.native(target_id):return Codec.fail("Authored exit target is not installed in the effective world.")
				var target:=Codec.read_original(media_root,target_id)
				if not target.ok:return target
				target_maps[target_id]=target.bundle
			var original_ref:Dictionary=link.get("gate",{}).get("source_exit",{})
			var valid:=Codec.exit_destination(target_maps[target_id],int(link.x2),int(link.y2))
			if not original_ref.is_empty():valid=(target_id==id and target_id==Blank.CUSTOM_SLOT or not maps.has(target_id)) and Codec.original_exit_destination(media_root,link,target_maps[target_id],id==Blank.CUSTOM_SLOT and not maps.has(target_id))
			if not valid:
				return Codec.fail("AREA%03d exit %d branch %d points to blocked effective AREA%03d geometry."%[id,link.get("row",link.get("x",-1)),link.get("choice",link.get("y",-1)),target_id])
	var ids:=effective.keys()
	ids.sort()
	for id in ids:
		identity.append(effective[id])
	var manifest:Dictionary={"schema":VERSION,"serial":Codec.SERIAL,"ordered_packages":ordered.duplicate(),"areas":identity}
	var digest:=Codec.sha256(JSON.stringify(manifest,"",true,true).to_utf8_buffer())
	return {"ok":true,"manifest":manifest,"digest":digest,"conflicts":conflicts,"maps":maps}

static func compatible(local:Dictionary,remote_digest:String)->bool:
	return local.get("ok",false) and remote_digest.length()==64 and local.get("digest","")==remote_digest
