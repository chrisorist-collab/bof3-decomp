extends RefCounted
## Portable saved mod priority. Contains package names and a verified semantic
## world digest only, never original assets, machine-specific paths or saves.
const C:=preload("res://area_codec.gd")
const M:=preload("res://area_manifest.gd")
const IDs:=preload("res://area_identity.gd")
const FORMAT:="BOF3-WORLD-ORDER"
const RETAIL:="0000000000000000000000000000000000000000000000000000000000000000"
const FILE:="world-order.json"

static func resolve(root:String,order:Array,media:String)->Dictionary:
	if order.is_empty():
		var media_check:=C.check_media(media)
		if not media_check.ok:return media_check
		return {"ok":true,"digest":RETAIL,"conflicts":[],"maps":{},"manifest":{"ordered_packages":[],"areas":[]}}
	var result:=M.resolve(root,order,media)
	if not result.ok:return result
	for id in result.maps:
		if IDs.install_slot(id)<0:return C.fail("AREA%03d is not a qualified native ONLINE replacement slot."%id)
	return result

static func file_document(order:Array,digest:String)->Dictionary:
	return {"format":FORMAT,"version":1,"serial":C.SERIAL,"ordered_packages":order.duplicate(),"world_digest":digest}

static func load_order(path:String,media:String)->Dictionary:
	var f:=FileAccess.open(path,FileAccess.READ)
	if f==null or f.get_length()>65536:return C.fail("World order is missing, unreadable or too large.")
	var doc:Variant=JSON.parse_string(f.get_as_text())
	if not doc is Dictionary or doc.size()!=5 or not doc.has_all(["format","version","serial","ordered_packages","world_digest"]) or doc.format!=FORMAT or not C.integer(doc.version,1,1) or doc.serial!=C.SERIAL or not doc.ordered_packages is Array or not doc.world_digest is String or doc.world_digest.length()!=64:
		return C.fail("Invalid portable world order.")
	var compiled:=resolve(path.get_base_dir(),doc.ordered_packages,media)
	if not compiled.ok:return compiled
	if compiled.digest!=doc.world_digest:return C.fail("World-order manifest mismatch. Validate and export the updated mod order.")
	compiled.order=doc.ordered_packages
	return compiled

static func _outside_media(path:String,media:String)->bool:
	var dest:=ProjectSettings.globalize_path(path).replace("\\","/").simplify_path().to_lower().trim_suffix("/")
	var original:=ProjectSettings.globalize_path(media).replace("\\","/").simplify_path().to_lower().trim_suffix("/")
	return dest!=original and not dest.begins_with(original+"/")

static func save_order(root:String,order:Array,media:String)->Dictionary:
	if not _outside_media(root,media):return C.fail("Use a mod folder separate from the original media.")
	var result:=resolve(root,order,media)
	if not result.ok:return result
	var file:=root.path_join(FILE)
	var folder:=DirAccess.open(root)
	if folder==null or folder.is_link(FILE):return C.fail("World-order destination is unavailable or redirected.")
	if FileAccess.file_exists(file):
		var existing:Variant=JSON.parse_string(FileAccess.get_file_as_string(file))
		if not existing is Dictionary or existing.get("format")!=FORMAT:return C.fail("Refusing to overwrite a different file named world-order.json.")
	var temp:=file+".tmp."+str(Time.get_ticks_usec())
	var f:=FileAccess.open(temp,FileAccess.WRITE)
	if f==null:return C.fail("Cannot write portable world order.")
	f.store_string(JSON.stringify(file_document(order,result.digest),"  ")+"\n")
	f.flush();f.close()
	if DirAccess.rename_absolute(temp,file)!=OK:
		DirAccess.remove_absolute(temp)
		return C.fail("Cannot replace portable world order.")
	result.path=file
	return result

## A new or empty destination receives only independently resolved AREA
## reference documents and the portable order. Ignore all other source files,
## including local caches, generated previews and unrelated game assets.
static func export_stack(root:String,order:Array,media:String,dest:String)->Dictionary:
	if not _outside_media(dest,media):return C.fail("Use a destination separate from the original media.")
	var source_full:=ProjectSettings.globalize_path(root).replace("\\","/").simplify_path().to_lower().trim_suffix("/")
	var dest_full:=ProjectSettings.globalize_path(dest).replace("\\","/").simplify_path().to_lower().trim_suffix("/")
	if source_full==dest_full or source_full.begins_with(dest_full+"/"):return C.fail("Choose a separate export folder.")
	var resolved:=resolve(root,order,media)
	if not resolved.ok:return resolved
	var existing:=DirAccess.open(dest)
	if existing!=null and (not existing.get_files().is_empty() or not existing.get_directories().is_empty()):return C.fail("Export into a new or empty folder.")
	var parent:=DirAccess.open(dest.get_base_dir())
	if parent!=null and parent.is_link(dest.get_file()):return C.fail("Export folder cannot be redirected.")
	if DirAccess.make_dir_recursive_absolute(dest)!=OK:return C.fail("Cannot create export folder.")
	for name:String in order:
		var package:=root.path_join(name)
		var folder:=DirAccess.open(package)
		if folder==null:return C.fail("Package changed during export.")
		var out:=dest.path_join(name)
		if DirAccess.make_dir_recursive_absolute(out)!=OK:return C.fail("Cannot create exported package.")
		for filename:String in folder.get_files():
			var upper:=filename.to_upper()
			if not upper.begins_with("AREA") or not upper.ends_with(".EMI"):continue
			if folder.is_link(filename):return C.fail("Package contains a redirected AREA document.")
			if upper.length()!=11 or not upper.substr(4,3).is_valid_int():return C.fail("Package changed during export.")
			var id:=int(upper.substr(4,3))
			if not IDs.valid(id) or upper!="AREA%03d.EMI"%id:return C.fail("Invalid exported AREA identity.")
			var original:=C.read_original(media,IDs.carrier(id))
			if not original.ok:return original
			var doc:=C.load_document(package.path_join(filename),original)
			if not doc.ok:return doc
			var saved:=C.save_document(out.path_join(upper),media,doc.document,original)
			if not saved.ok:return saved
	var saved:=save_order(dest,order,media)
	if not saved.ok:return saved
	if saved.digest!=resolved.digest:return C.fail("Source package changed during export. Re-export into a new folder.")
	return {"ok":true,"path":saved.path,"digest":saved.digest,"maps":saved.maps}
