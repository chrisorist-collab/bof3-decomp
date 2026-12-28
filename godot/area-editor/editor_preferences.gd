extends RefCounted
## Local editor convenience settings only; never part of an AREA override.
var path:String
var config:=ConfigFile.new()
func _init(location:String="")->void:
	path=location if not location.is_empty() else OS.get_environment("BOF3_EDITOR_SETTINGS_PATH")
	if path.is_empty():path="user://editor_preferences.cfg"
	config.load(path)
func last_media()->String:
	return str(config.get_value("media","last_valid",""))
func remember_media(location:String)->void:
	config.set_value("media","last_valid",location)
	_save()
func prefab_library()->String:
	return ProjectSettings.globalize_path(path.get_base_dir().path_join("prefabs"))

func style_library()->String:
	return ProjectSettings.globalize_path(path.get_base_dir().path_join("construction-styles"))

func default_library()->String:
	return ProjectSettings.globalize_path(path.get_base_dir().path_join("composites"))
func folders()->Array[String]:
	var result:Array[String]=[default_library()]
	var value:Variant=config.get_value("composites","folders",[])
	if value is Array:
		for entry in value:
			if entry is String and not entry.is_empty() and not result.has(entry):result.append(entry)
	return result
func files()->Array[String]:
	var result:Array[String]=[]
	var value:Variant=config.get_value("composites","files",[])
	if value is Array:
		for entry in value:
			if entry is String and not entry.is_empty() and not result.has(entry):result.append(entry)
	return result
func remember_folder(folder:String)->void:
	var all:=folders()
	var full:=ProjectSettings.globalize_path(folder).simplify_path()
	if not all.has(full):all.append(full)
	config.set_value("composites","folders",all)
	_save()
func remember_file(file:String)->void:
	var all:=files()
	var full:=ProjectSettings.globalize_path(file).simplify_path()
	if not all.has(full):all.append(full)
	config.set_value("composites","files",all)
	_save()
func _save()->void:
	DirAccess.make_dir_recursive_absolute(ProjectSettings.globalize_path(path.get_base_dir()))
	var full:=ProjectSettings.globalize_path(path)
	var temp:=full+".tmp"
	var err:=config.save(temp)
	if err==OK:err=DirAccess.rename_absolute(temp,full)
	if err!=OK:push_warning("Could not save editor preferences: "+error_string(err))

func autotile_preset(source_sha:String)->Dictionary:
	var value:Variant=config.get_value("autotile",source_sha,{})
	return value if value is Dictionary else {}

func remember_autotile(source_sha:String,ground:int,foreground:int,manual:Dictionary)->void:
	if source_sha.length()!=64:return
	config.set_value("autotile",source_sha,{"ground":ground,"path":foreground,"manual":manual.duplicate(true)})
	_save()

func recent_documents()->Array[String]:
	var rows:Array[String]=[]
	for entry in config.get_value("documents","recent",[]):
		if entry is String and FileAccess.file_exists(entry):
			var full:String=entry.replace("\\","/").simplify_path()
			if not rows.has(full):rows.append(full)
	return rows

func remember_document(location:String)->void:
	var full:=ProjectSettings.globalize_path(location).replace("\\","/").simplify_path()
	var rows:=recent_documents()
	rows.erase(full);rows.push_front(full)
	if rows.size()>12:rows.resize(12)
	config.set_value("documents","recent",rows);_save()

func recovery_workspace()->String:
	return ProjectSettings.globalize_path(path.get_base_dir().path_join("draft-recovery"))

func recovery_entries()->Array[Dictionary]:
	var rows:Array[Dictionary]=[]
	var value:Variant=config.get_value("documents","recovery",[])
	if value is Array:
		for item in value:
			if item is Dictionary and item.get("backup","") is String and FileAccess.file_exists(item.backup):rows.append(item)
	return rows

func remember_recovery(entry:Dictionary)->void:
	var rows:=recovery_entries()
	rows=rows.filter(func(item):return item.backup!=entry.backup)
	rows.push_front(entry.duplicate(true))
	if rows.size()>20:rows.resize(20)
	config.set_value("documents","recovery",rows);_save()

func forget_recovery(location:String)->void:
	var rows:=recovery_entries().filter(func(item):return item.backup!=location)
	config.set_value("documents","recovery",rows);_save()

func mod_stack()->Dictionary:
	var value:Variant=config.get_value("mods","stack",{})
	return value if value is Dictionary else {}

func remember_mod_stack(root:String,order:Array)->void:
	config.set_value("mods","stack",{"root":root,"order":order.duplicate()})
	_save()


func ui_font_size()->int:
	var value:int=int(config.get_value("workspace","font_size",14))
	return clampi(value,12,20)

func remember_ui_font_size(value:int)->void:
	config.set_value("workspace","font_size",clampi(value,12,20))
	_save()

func construction_warning_muted(key:String)->bool:
	return bool(config.get_value("construction_warnings",key,false))
func mute_construction_warning(key:String)->void:
	config.set_value("construction_warnings",key,true)
	_save()
func reset_construction_warnings()->void:
	if config.has_section("construction_warnings"):config.erase_section("construction_warnings")
	_save()

func saved_swatches()->Array[Dictionary]:
	var rows:Array[Dictionary]=[]
	var value:Variant=config.get_value("palette","saved_swatches",[])
	var F:=preload("res://swatch_favorites.gd")
	if value is Array:
		for row in value:
			if row is Dictionary and F.valid(row) and F.find(rows,row)<0:rows.append(row.duplicate(true))
	return rows
func set_saved_swatches(rows:Array[Dictionary])->void:
	config.set_value("palette","saved_swatches",rows.duplicate(true));_save()

func cross_blend_preset()->Dictionary:
	var value:Variant=config.get_value("cross_blend","preset",{})
	return value if value is Dictionary else {}
func remember_cross_blend(choices:Array,enabled:bool,pairs:Array=[])->void:
	config.set_value("cross_blend","preset",{"choices":choices.duplicate(true),"enabled":enabled,"pairs":pairs.duplicate(true)})
	_save()
