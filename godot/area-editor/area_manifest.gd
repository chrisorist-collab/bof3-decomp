extends RefCounted
## Deterministic ONLINE world identity prototype. Same validated media and effective
## documents give the same digest on independent installations. No network hooks yet.
const Codec:=preload("res://area_codec.gd")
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
		var package_count:=0
		for filename in files:
			var upper:=filename.to_upper()
			if not upper.begins_with("AREA") or not upper.ends_with(".EMI"):
				continue
			if upper.length()!=11 or not upper.substr(4,3).is_valid_int() or dir.is_link(filename):
				return Codec.fail("Invalid AREA override filename or redirected document.")
			var id:=int(upper.substr(4,3))
			if id<0 or id>=200 or upper!="AREA%03d.EMI"%id:
				return Codec.fail("Invalid replacement AREA ID.")
			var source:=Codec.read_original(media_root,id)
			if not source.ok:
				return source
			var loaded:=Codec.load_document(directory.path_join(filename),source)
			if not loaded.ok:
				return Codec.fail(str(name)+"/"+filename+": "+str(loaded.error))
			var digest:=Codec.sha256(JSON.stringify(loaded.document,"",true,true).to_utf8_buffer())
			var row:Dictionary={"area":id,"package":name,"override_sha256":digest,"source_sha256":source.source_sha256}
			package_count+=1
			if effective.has(id):
				conflicts.append({"area":id,"winner":effective[id].package,"ignored":name})
			else:
				effective[id]=row
				var merged:=Codec.materialize(loaded.document,source)
				if not merged.ok: return merged
				maps[id]={"original":source.bundle,"modified":merged.bundle,"setup":merged.setup,"actors":merged.actors}
		if package_count==0:
			return Codec.fail("Mod package has no AREA overrides: "+str(name))
	var ids:=effective.keys()
	ids.sort()
	for id in ids:
		identity.append(effective[id])
	var manifest:Dictionary={"schema":VERSION,"serial":Codec.SERIAL,"ordered_packages":ordered.duplicate(),"areas":identity}
	var digest:=Codec.sha256(JSON.stringify(manifest,"",true,true).to_utf8_buffer())
	return {"ok":true,"manifest":manifest,"digest":digest,"conflicts":conflicts,"maps":maps}

static func compatible(local:Dictionary,remote_digest:String)->bool:
	return local.get("ok",false) and remote_digest.length()==64 and local.get("digest","")==remote_digest
