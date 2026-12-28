extends Window
const Order:=preload("res://world_order.gd")
const Manifest:=preload("res://area_manifest.gd")
signal playtest_requested(mods_root:String,order:Array,preview_area:int,start_blank:bool)
signal open_requested(path:String)
var preferences:RefCounted
var media:=""
var mods_root:=""
var active:Array[String]=[]
var result:Dictionary={}
var available:ItemList
var enabled:ItemList
var root_label:Label
var message:TextEdit
var area_choice:OptionButton
var start_blank:CheckButton
var launch_button:Button
var open_button:Button
var root_dialog:FileDialog
var export_dialog:FileDialog

func _ready()->void:
	title="ONLINE mod stack — first package wins"
	size=Vector2i(820,600)
	min_size=Vector2i(700,500)
	close_requested.connect(hide)
	var box:=VBoxContainer.new()
	box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	add_child(box)
	var header:=HBoxContainer.new();box.add_child(header)
	_button(header,"Choose mods folder",func():root_dialog.popup_centered_ratio(0.8))
	root_label=Label.new();root_label.size_flags_horizontal=Control.SIZE_EXPAND_FILL;root_label.text_overrun_behavior=TextServer.OVERRUN_TRIM_ELLIPSIS;header.add_child(root_label)
	_button(header,"Refresh",_refresh)
	var hint:=Label.new();hint.text="Saved AREA reference packages only. Top priority wins for the same AREA.";box.add_child(hint)
	var lists:=HBoxContainer.new();lists.size_flags_vertical=Control.SIZE_EXPAND_FILL;box.add_child(lists)
	var left:=VBoxContainer.new();left.size_flags_horizontal=Control.SIZE_EXPAND_FILL;lists.add_child(left)
	var l:=Label.new();l.text="Available packages";left.add_child(l)
	available=ItemList.new();available.size_flags_vertical=Control.SIZE_EXPAND_FILL;left.add_child(available)
	available.item_activated.connect(func(_i):_add_selected())
	var buttons:=VBoxContainer.new();lists.add_child(buttons)
	_button(buttons,"Enable →",_add_selected)
	_button(buttons,"← Disable",_remove_selected)
	_button(buttons,"Move up",func():_move(-1))
	_button(buttons,"Move down",func():_move(1))
	var right:=VBoxContainer.new();right.size_flags_horizontal=Control.SIZE_EXPAND_FILL;lists.add_child(right)
	var r:=Label.new();r.text="Enabled — highest first";right.add_child(r)
	enabled=ItemList.new();enabled.size_flags_vertical=Control.SIZE_EXPAND_FILL;right.add_child(enabled)
	enabled.item_activated.connect(func(_i):_remove_selected())
	var actions:=HBoxContainer.new();box.add_child(actions)
	_button(actions,"Validate",_validate)
	_button(actions,"Save world-order.json",_save)
	_button(actions,"Export portable stack",func():export_dialog.popup_centered_ratio(0.8))
	area_choice=OptionButton.new();actions.add_child(area_choice)
	open_button=_button(actions,"Open winner",_open_winner)
	var run:=HBoxContainer.new();box.add_child(run)
	start_blank=CheckButton.new();start_blank.text="Start at authored blank area";run.add_child(start_blank)
	launch_button=_button(run,"Private ONLINE stack playtest",_launch)
	message=TextEdit.new();message.editable=false;message.wrap_mode=TextEdit.LINE_WRAPPING_BOUNDARY;message.custom_minimum_size.y=150;message.size_flags_vertical=Control.SIZE_EXPAND_FILL;box.add_child(message)
	root_dialog=_folder("Select folder containing AREA mod packages");root_dialog.dir_selected.connect(_choose_root)
	export_dialog=_folder("Select new or empty portable export folder");export_dialog.dir_selected.connect(_export)
	_render()

func _button(parent:Node,label:String,action:Callable)->Button:
	var b:=Button.new();b.text=label;b.pressed.connect(action);parent.add_child(b);return b
func _folder(title_text:String)->FileDialog:
	var d:=FileDialog.new();d.title=title_text;d.access=FileDialog.ACCESS_FILESYSTEM;d.file_mode=FileDialog.FILE_MODE_OPEN_DIR;d.use_native_dialog=false;add_child(d);return d

func configure(media_path:String,root_hint:String,prefs:RefCounted)->void:
	media=media_path;preferences=prefs
	var state:Dictionary=prefs.mod_stack()
	mods_root=str(state.get("root",root_hint))
	active.clear()
	for name in state.get("order",[]):
		if name is String and Manifest._safe_name(name):active.append(name)
	if not mods_root.is_empty():root_dialog.current_dir=mods_root;export_dialog.current_dir=mods_root.get_base_dir()
	_refresh()

func _package_names()->Array[String]:
	var names:Array[String]=[]
	var dir:=DirAccess.open(mods_root)
	if dir==null:return names
	for name in dir.get_directories():
		if not Manifest._safe_name(name) or dir.is_link(name):continue
		var child:=DirAccess.open(mods_root.path_join(name))
		if child==null:continue
		for file in child.get_files():
			if file.to_upper().begins_with("AREA") and file.to_upper().ends_with(".EMI"):
				names.append(name);break
	names.sort()
	return names

func _choose_root(path:String)->void:
	mods_root=path;active.clear()
	var names:=_package_names()
	var file:=mods_root.path_join(Order.FILE)
	if FileAccess.file_exists(file):
		var f:=FileAccess.open(file,FileAccess.READ)
		if f!=null and f.get_length()<=65536:
			var saved:Variant=JSON.parse_string(f.get_as_text())
			if saved is Dictionary and saved.get("format") == Order.FORMAT and saved.get("ordered_packages") is Array:
				for name in saved.ordered_packages:
					if name in names and not active.has(name):active.append(name)
	_refresh()

func _refresh()->void:
	var names:=_package_names()
	for i in range(active.size()-1,-1,-1):
		if not names.has(active[i]):active.remove_at(i)
	_render()

func _render(selection:int=-1)->void:
	root_label.text=mods_root if not mods_root.is_empty() else "Choose a mods folder."
	root_label.tooltip_text=mods_root
	available.clear();enabled.clear()
	for name in _package_names():
		if not active.has(name):available.add_item(name)
	for i in active.size():enabled.add_item("%d. %s"%[i+1,active[i]])
	if selection>=0 and selection<active.size():enabled.select(selection)
	if preferences!=null:preferences.remember_mod_stack(mods_root,active)
	result={}
	area_choice.clear();start_blank.button_pressed=false;start_blank.disabled=true
	open_button.disabled=true;launch_button.disabled=true
	message.text="Choose packages and Validate. Empty order is ordinary retail ONLINE. Private playtest uses a copied reference-only snapshot."

func _add_selected()->void:
	var selected:=available.get_selected_items()
	if selected.is_empty():return
	active.append(available.get_item_text(selected[0]))
	_render(active.size()-1)

func _remove_selected()->void:
	var selected:=enabled.get_selected_items()
	if selected.is_empty():return
	var index:=int(selected[0]);active.remove_at(index)
	_render(mini(index,active.size()-1))

func _move(delta:int)->void:
	var selected:=enabled.get_selected_items()
	if selected.is_empty():return
	var i:=int(selected[0]);var j:=i+delta
	if j<0 or j>=active.size():return
	var name:=active[i];active[i]=active[j];active[j]=name
	_render(j)

func _validate()->bool:
	if media.is_empty() or mods_root.is_empty():message.text="Choose original media and a mods folder first.";return false
	result=Order.resolve(mods_root,active,media)
	area_choice.clear();open_button.disabled=true;launch_button.disabled=true
	if not result.ok:message.text="Invalid stack: "+str(result.error);start_blank.disabled=true;return false
	var lines:Array[String]=["World digest: "+str(result.digest),"Effective AREA overrides: %d"%result.maps.size()]
	for row:Dictionary in result.manifest.areas:
		area_choice.add_item("AREA%03d — %s"%[row.area,row.package],int(row.area))
		area_choice.set_item_metadata(area_choice.item_count-1,mods_root.path_join(row.package).path_join("AREA%03d.EMI"%row.area))
		lines.append("AREA%03d ← %s"%[row.area,row.package])
	for conflict:Dictionary in result.conflicts:
		lines.append("AREA%03d: %s wins; %s shadowed."%[conflict.area,conflict.winner,conflict.ignored])
	if area_choice.item_count==0:area_choice.add_item("Retail AREA000",0)
	area_choice.select(0)
	start_blank.disabled=not result.maps.get(200,{}).has("blank_spawn") and not result.maps.get(9,{}).has("blank_spawn")
	start_blank.button_pressed=not start_blank.disabled
	open_button.disabled=result.maps.is_empty()
	launch_button.disabled=false
	message.text="\n".join(lines)
	return true

func _save()->void:
	if not _validate():return
	var saved:=Order.save_order(mods_root,active,media)
	message.text+="\n"+("Saved portable world-order.json." if saved.ok else str(saved.error))

func _export(dest:String)->void:
	if not _validate():return
	var copied:=Order.export_stack(mods_root,active,media,dest)
	message.text+="\n"+("Exported reference-only package and order: "+str(copied.path) if copied.ok else str(copied.error))

func _open_winner()->void:
	if area_choice.selected<0 or open_button.disabled:return
	var path:Variant=area_choice.get_selected_metadata()
	if path is String:open_requested.emit(path)

func _launch()->void:
	var chosen_area:=area_choice.get_selected_id()
	var blank:=start_blank.button_pressed
	if not _validate():return
	playtest_requested.emit(mods_root,active.duplicate(),chosen_area,blank and not start_blank.disabled)
