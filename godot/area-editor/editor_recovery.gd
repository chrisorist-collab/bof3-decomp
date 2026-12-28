extends RefCounted
## Recovery is an ordinary validated reference-only document in an isolated
## subdirectory, not a copied disc archive or an automatically deployed mod.
const C:=preload("res://area_codec.gd")

static func write(doc:Dictionary,source:Dictionary,media:String,location:String,draft_workspace:String,sculpt_relief:Array=[],shade_enabled:bool=true,ground_intent:Array=[])->Dictionary:
	var original:="" if location.is_empty() else ProjectSettings.globalize_path(location).replace("\\","/").simplify_path()
	var workspace:=ProjectSettings.globalize_path(draft_workspace).replace("\\","/").simplify_path() if original.is_empty() else original.get_base_dir().path_join(".bof3-recovery")
	var disc:=ProjectSettings.globalize_path(media).replace("\\","/").simplify_path().trim_suffix("/")
	if workspace.to_lower()==disc.to_lower() or workspace.to_lower().begins_with(disc.to_lower()+"/"):
		return C.fail("Recovery must remain outside original media.")
	var parent:=DirAccess.open(workspace.get_base_dir())
	if parent!=null and parent.is_link(workspace.get_file()):return C.fail("Recovery folder cannot be a redirected path.")
	if DirAccess.make_dir_recursive_absolute(workspace)!=OK:return C.fail("Cannot create the recovery workspace.")
	var backup:=workspace.path_join("AREA%03d.EMI"%int(doc.target_area))
	if int(doc.target_area)==200:
		var side:=preload("res://object_autotile_shade.gd").prepare_sidecar(backup,media,doc,doc,shade_enabled,sculpt_relief,ground_intent)
		if not side.ok:return side
	var checked:=C.save_document(backup,media,doc,source)
	if not checked.ok:return checked
	return {"ok":true,"entry":{"backup":backup,"original":original,"area":int(doc.target_area),"source_sha256":source.source_sha256,"time":int(Time.get_unix_time_from_system())}}

static func fingerprint(doc:Dictionary,location:String)->String:
	return C.sha256((location+"\n"+JSON.stringify(C.canonical(doc),"",true,true)).to_utf8_buffer())
