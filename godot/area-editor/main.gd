extends Control
const Codec := preload("res://area_codec.gd")
const Grid := preload("res://map_grid.gd")
const Program:=preload("res://area_program.gd")
const Playtest:=preload("res://playtest.gd")
var playtest:=Playtest.new()
var playtest_busy:=false
var native_view:Window
var native_status:Label
var native_screens:Array[TextureRect]=[]
var native_poll_at:=0
var native_location:=""
var native_bytes:Array[PackedByteArray]=[PackedByteArray(),PackedByteArray()]
var media_root:=""
var source:Dictionary={}
var document:Dictionary={}
var path:=""
var dirty:=false
var undo_stack:Array[Dictionary]=[]
var redo_stack:Array[Dictionary]=[]
var areas:ItemList
var grid:Grid
var status:Label
var details:Label
var title_label:Label
var corner_inputs:Array[SpinBox]=[]
var selector:=Vector2i(-1,-1)
var open_media:FileDialog
var open_image:FileDialog
var open_map:FileDialog
var save_map:FileDialog
var unsaved:ConfirmationDialog
var pending:Callable
var apply_button:Button
var solid_button:Button
var brush_radius:SpinBox
var region_mode:OptionButton
var weld_corners:CheckButton
var region_anchor:=Vector2i(-1,-1)
var clipboard_corners:Array=[]
var actor_dialog:Window
var actor_list:ItemList
var actor_status:Label
var actor_inputs:Array[SpinBox]=[]
var actor_rows:Array[Dictionary]=[]
var actor_selected:=-1
var asset_dialog:Window
var asset_area:OptionButton
var asset_list:ItemList
var asset_status:Label
var asset_source:Dictionary={}
var asset_decoder:Grid.NativeTiles

func _ready() -> void:
	var outer:=VBoxContainer.new()
	outer.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	outer.add_theme_constant_override("separation",8)
	add_child(outer)
	var toolbar:=HBoxContainer.new()
	outer.add_child(toolbar)
	_button(toolbar,"Media Folder",_choose_media)
	_button(toolbar,"Disc Image",_choose_image)
	_button(toolbar,"Open Override",_choose_open)
	_button(toolbar,"Assets",_show_assets)
	_button(toolbar,"Actors",_show_actors)
	_button(toolbar,"Save",_save)
	_button(toolbar,"Save As",_choose_save)
	_button(toolbar,"Undo",_undo)
	_button(toolbar,"Redo",_redo)
	var viewbar:=HBoxContainer.new()
	outer.add_child(viewbar)
	_button(viewbar,"Art / Height",func():grid.show_art=not grid.show_art;grid.queue_redraw())
	_button(viewbar,"Top / Iso",func():grid.toggle_projection())
	_button(viewbar,"Spawn refs",func():grid.show_spawn_candidates=not grid.show_spawn_candidates;grid.queue_redraw())
	_button(viewbar,"Collision",func():grid.show_collision=not grid.show_collision;grid.queue_redraw())
	_button(viewbar,"Native View",_show_native_view)
	title_label=Label.new()
	title_label.text="AREA Editor | Source audit preview"
	viewbar.add_child(title_label)
	var split:=HSplitContainer.new()
	split.size_flags_vertical=Control.SIZE_EXPAND_FILL
	outer.add_child(split)
	areas=ItemList.new()
	areas.custom_minimum_size.x=165
	areas.item_selected.connect(_select_area)
	split.add_child(areas)
	var work:=HSplitContainer.new()
	split.add_child(work)
	grid=Grid.new()
	grid.custom_minimum_size=Vector2(420,300)
	grid.size_flags_horizontal=Control.SIZE_EXPAND_FILL
	grid.clip_contents=true
	grid.cell_selected.connect(_select_cell)
	work.add_child(grid)
	var inspector_scroll:=ScrollContainer.new()
	inspector_scroll.custom_minimum_size.x=285
	inspector_scroll.horizontal_scroll_mode=ScrollContainer.SCROLL_MODE_DISABLED
	work.add_child(inspector_scroll)
	var inspector:=VBoxContainer.new()
	inspector.size_flags_horizontal=Control.SIZE_EXPAND_FILL
	inspector_scroll.add_child(inspector)
	details=Label.new()
	details.text="Choose original media."
	details.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART
	inspector.add_child(details)
	for i in 4:
		var row:=HBoxContainer.new()
		var label:=Label.new()
		label.text="Corner %d" % (i+1)
		row.add_child(label)
		var input:=SpinBox.new()
		input.min_value=-128
		input.max_value=127
		input.step=1
		input.size_flags_horizontal=Control.SIZE_EXPAND_FILL
		input.editable=false
		row.add_child(input)
		corner_inputs.append(input)
		inspector.add_child(row)
	var brush_row:=HBoxContainer.new()
	var brush_label:=Label.new()
	brush_label.text="Brush radius (cells)"
	brush_row.add_child(brush_label)
	brush_radius=SpinBox.new()
	brush_radius.min_value=0
	brush_radius.max_value=5
	brush_radius.step=1
	brush_radius.size_flags_horizontal=Control.SIZE_EXPAND_FILL
	brush_row.add_child(brush_radius)
	inspector.add_child(brush_row)
	region_mode=OptionButton.new()
	region_mode.add_item("Brush")
	region_mode.add_item("Rectangle")
	region_mode.add_item("Line")
	region_mode.item_selected.connect(func(_index): _update_region())
	brush_radius.value_changed.connect(func(_value): _update_region())
	inspector.add_child(region_mode)
	weld_corners=CheckButton.new()
	weld_corners.text="Weld shared corners"
	weld_corners.button_pressed=true
	inspector.add_child(weld_corners)
	_button(inspector,"Set selection start",_set_region_anchor)
	apply_button=_button(inspector,"Apply corner heights",_apply)
	solid_button=_button(inspector,"Toggle authored solidity",_toggle_solid)
	solid_button.disabled=true
	_button(inspector,"Copy corners",func():
		clipboard_corners.clear()
		for input in corner_inputs: clipboard_corners.append(int(input.value))
		status.text="Corner values copied."
	)
	_button(inspector,"Paste corners",func():
		if clipboard_corners.size()==4 and selector.x>=0:
			for k in 4: corner_inputs[k].value=clipboard_corners[k]
	)
	_button(inspector,"Restore original corners",func():_apply_region(true))
	apply_button.disabled=true
	_button(inspector,"Validate document",_validate_document)
	_button(inspector,"Private ONLINE playtest",_launch_playtest)
	_button(inspector,"Stop private playtest",_stop_playtest)
	var note:=Label.new()
	note.text="Diagnostic geometry view only\nScroll: zoom | Middle drag: pan\nArt: source texture and palette swatches\nHeight: native tile presence / signed height\nBlue: native exit; purple: conditional exit.\nNot an authoritative native scene preview. Private native ONLINE playtest supports height, solidity and selected actor position edits in AREA000/009/023."
	note.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART
	inspector.add_child(note)
	status=Label.new()
	status.text="Select a US disc folder, CUE or BIN to begin."
	outer.add_child(status)
	open_media=_dialog(FileDialog.FILE_MODE_OPEN_DIR,"Select extracted US game media")
	open_media.dir_selected.connect(func(p): _guard(func(): _load_media(p)))
	open_image=_dialog(FileDialog.FILE_MODE_OPEN_FILE,"Select matching US disc image")
	open_image.filters=PackedStringArray(["*.cue, *.bin ; Disc image"])
	open_image.file_selected.connect(func(p): _guard(func(): _load_media(p)))
	open_map=_dialog(FileDialog.FILE_MODE_OPEN_FILE,"Open reference-only AREA override")
	open_map.filters=PackedStringArray(["*.EMI ; AREA override"])
	open_map.file_selected.connect(func(p): _guard(func():_load_override(p)))
	save_map=_dialog(FileDialog.FILE_MODE_SAVE_FILE,"Save reference-only AREA override")
	save_map.filters=PackedStringArray(["*.EMI ; AREA override"])
	save_map.file_selected.connect(_save_to)
	unsaved=ConfirmationDialog.new()
	unsaved.title="Unsaved changes"
	unsaved.dialog_text="Discard unsaved changes?"
	unsaved.confirmed.connect(func(): if pending.is_valid(): pending.call())
	add_child(unsaved)
	get_tree().auto_accept_quit=false
	var args:=OS.get_cmdline_user_args()
	if not args.is_empty():
		_load_media(args[0])

func _show_native_view()->void:
	if native_view==null:
		native_view=Window.new()
		native_view.title="Native playtest viewport"
		native_view.size=Vector2i(960,440)
		native_view.close_requested.connect(func():native_view.hide())
		add_child(native_view)
		var box:=VBoxContainer.new()
		box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
		native_view.add_child(box)
		native_status=Label.new()
		native_status.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART
		box.add_child(native_status)
		var screens:=HBoxContainer.new()
		screens.size_flags_vertical=Control.SIZE_EXPAND_FILL
		box.add_child(screens)
		for i in 2:
			var column:=VBoxContainer.new()
			column.size_flags_horizontal=Control.SIZE_EXPAND_FILL
			screens.add_child(column)
			var title:=Label.new()
			title.text="Native player %d"% (i+1)
			column.add_child(title)
			var rect:=TextureRect.new()
			rect.expand_mode=TextureRect.EXPAND_IGNORE_SIZE
			rect.stretch_mode=TextureRect.STRETCH_KEEP_ASPECT_CENTERED
			rect.texture_filter=CanvasItem.TEXTURE_FILTER_NEAREST
			rect.custom_minimum_size=Vector2(320,240)
			rect.size_flags_vertical=Control.SIZE_EXPAND_FILL
			column.add_child(rect)
			native_screens.append(rect)
	native_view.popup_centered()
	_update_native_view()

func _process(_delta:float)->void:
	if native_view==null or not native_view.visible:return
	var now:=Time.get_ticks_msec()
	if now<native_poll_at:return
	native_poll_at=now+250
	_update_native_view()

func _update_native_view()->void:
	if native_view==null:return
	var root_path:=playtest.location
	if root_path!=native_location:
		native_location=root_path
		native_bytes=[PackedByteArray(),PackedByteArray()]
		for screen in native_screens:screen.texture=null
	if root_path.is_empty() or not playtest.active():
		native_status.text="Start Private ONLINE playtest, then log in with the two private test accounts. This view uses real native frames, not the diagnostic map projection."
		return
	var loaded:=0
	var live:=0
	for i in 2:
		var path:=root_path.path_join("client%d-frame.png"%i)
		if not FileAccess.file_exists(path):continue
		var bytes:=FileAccess.get_file_as_bytes(path)
		if bytes.is_empty():continue
		if bytes!=native_bytes[i]:
			var img:=Image.new()
			if img.load_png_from_buffer(bytes)!=OK:continue
			native_screens[i].texture=ImageTexture.create_from_image(img)
			native_bytes[i]=bytes
		loaded+=1
		if Time.get_unix_time_from_system()-FileAccess.get_modified_time(path)<3:live+=1
	native_status.text=("Actual native game frames (%d/2 received, %d live). Move players/camera in game windows. Last valid field frame is held outside the target area. Restart after edits."%[loaded,live])

func _show_actors()->void:
	if source.is_empty():
		status.text="Open an original area first."
		return
	if actor_dialog==null:
		actor_dialog=Window.new()
		actor_dialog.title="Native actor positions"
		actor_dialog.size=Vector2i(780,580)
		actor_dialog.close_requested.connect(func():actor_dialog.hide())
		add_child(actor_dialog)
		var box:=VBoxContainer.new()
		box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
		actor_dialog.add_child(box)
		actor_list=ItemList.new()
		actor_list.size_flags_vertical=Control.SIZE_EXPAND_FILL
		actor_list.item_selected.connect(_select_actor)
		box.add_child(actor_list)
		actor_status=Label.new()
		actor_status.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART
		box.add_child(actor_status)
		var row:=HBoxContainer.new()
		box.add_child(row)
		for axis in ["X","Y"]:
			var label:=Label.new()
			label.text=axis
			row.add_child(label)
			var input:=SpinBox.new()
			input.min_value=1
			input.step=0.5
			input.size_flags_horizontal=Control.SIZE_EXPAND_FILL
			row.add_child(input)
			actor_inputs.append(input)
		_button(box,"Move selected native actor",func():_move_selected_actor(false))
		_button(box,"Restore source position",func():_move_selected_actor(true))
	_reload_actors()
	actor_dialog.popup_centered()

func _reload_actors()->void:
	actor_list.clear()
	actor_rows.clear()
	actor_selected=-1
	var info:=Program.inspect(source)
	var changes:Dictionary={}
	for edit in document.get("actors",[]): changes[int(edit.offset)]=edit
	for record in info.get("setup_inventory",{}).get("records",[]):
		if not record.has_all(["x","y"]): continue
		var row:Dictionary=record.duplicate(true)
		row["offset"]=int(record.source_address)-int(info.setup)
		row["editable"]=source.area in [0,9,23] and record.type in [1,9]
		var move:Dictionary=changes.get(row.offset,{})
		row["current_x"]=float(move.get("x2",record.x*2))/2.0
		row["current_y"]=float(move.get("y2",record.y*2))/2.0
		actor_rows.append(row)
		actor_list.add_item("%04X | type %X | (%0.1f, %0.1f) | %s%s" % [row.offset,row.type,row.current_x,row.current_y,"editable" if row.editable else "read-only"," | conditional" if not row.conditions.is_empty() else ""])
	actor_status.text="Select a stable source setup record. Only no-route actors and searchable objects in AREA000/009/023 can be relocated. Original conditions, flags and scripts are preserved."
	actor_inputs[0].max_value=source.width-2
	actor_inputs[1].max_value=source.height-2

func _select_actor(index:int)->void:
	actor_selected=index
	var row:Dictionary=actor_rows[index]
	actor_inputs[0].value=row.current_x
	actor_inputs[1].value=row.current_y
	for input in actor_inputs: input.editable=row.editable
	actor_status.text="Record 0x%08X | scene %s | native setup type %X\nOriginal: (%0.1f, %0.1f)\n%s" % [row.source_address,str(row.get("scene_record","table row")),row.type,row.x,row.y,"; ".join(row.conditions) if not row.conditions.is_empty() else "Unconditional setup; actor itself may have native flag-dependent behavior."]

func _move_selected_actor(restore:bool)->void:
	if actor_selected<0 or actor_selected>=actor_rows.size(): return
	var row:Dictionary=actor_rows[actor_selected]
	if not row.editable:
		actor_status.text="This setup type or area is read-only."
		return
	var x2:=int((row.x if restore else actor_inputs[0].value)*2)
	var y2:=int((row.y if restore else actor_inputs[1].value)*2)
	var result:=Codec.move_actor(document,source,row.offset,x2,y2)
	if not result.ok:
		actor_status.text=result.error
		return
	if result.document==document: return
	undo_stack.append(document.duplicate(true))
	redo_stack.clear()
	document=result.document
	dirty=true
	grid.show_spawn_candidates=true
	_show_map()
	var index:=actor_selected
	_reload_actors()
	actor_list.select(index)
	_select_actor(index)
	status.text="Actor position edited by original setup reference; original script and conditions unchanged."


func _show_assets()->void:
	if media_root.is_empty():
		status.text="Select original media first."
		return
	if asset_dialog==null:
		asset_dialog=Window.new()
		asset_dialog.title="Native Art Browser (read-only source references)"
		asset_dialog.size=Vector2i(740,560)
		asset_dialog.close_requested.connect(func():asset_dialog.hide())
		add_child(asset_dialog)
		var box:=VBoxContainer.new()
		box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
		asset_dialog.add_child(box)
		asset_area=OptionButton.new()
		for id in 200: asset_area.add_item("AREA%03d"%id,id)
		asset_area.item_selected.connect(_load_assets)
		box.add_child(asset_area)
		asset_list=ItemList.new()
		asset_list.size_flags_vertical=Control.SIZE_EXPAND_FILL
		asset_list.max_columns=5
		asset_list.fixed_icon_size=Vector2i(48,48)
		asset_list.icon_mode=ItemList.ICON_MODE_TOP
		asset_list.item_selected.connect(_asset_selected)
		box.add_child(asset_list)
		asset_status=Label.new()
		asset_status.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART
		box.add_child(asset_status)
	asset_area.select(int(source.get("area",0)))
	_load_assets(asset_area.selected)
	asset_dialog.popup_centered()

func _load_assets(index:int)->void:
	asset_list.clear()
	asset_source=Codec.read_original(media_root,index)
	if not asset_source.ok:
		asset_status.text=asset_source.error
		return
	asset_decoder=Grid.NativeTiles.new(asset_source)
	var seen:Dictionary={}
	var bytes:PackedByteArray=asset_source.bundle
	for y in int(asset_source.height):
		for x in int(asset_source.width):
			var tile:=bytes.decode_u16(asset_source.grid+2*(y*asset_source.width+x))
			if tile!=0 and not seen.has(tile):
				seen[tile]=Vector2i(x,y)
	var ids:=seen.keys()
	ids.sort()
	for tile in ids:
		var texture:=asset_decoder.swatch(int(tile))
		var item:=asset_list.add_item("Tile %04X"%tile,texture)
		asset_list.set_item_metadata(item,{"tile":int(tile),"cell":seen[tile]})
	asset_status.text="AREA%03d: %d referenced cell textures. Source data remains local. Cross-map placement awaits native resource compatibility." % [index,ids.size()]

func _asset_selected(index:int)->void:
	var ref:Dictionary=asset_list.get_item_metadata(index)
	asset_status.text="AREA%03d | Map entry %d | Descriptor %04X | Original cell (%d,%d)\nSHA-256: %s" % [asset_source.area,asset_source.map_entry,ref.tile,ref.cell.x,ref.cell.y,asset_source.source_sha256]
func _button(parent:Node,label:String, action:Callable)->Button:
	var button:=Button.new()
	button.text=label
	button.pressed.connect(action)
	parent.add_child(button)
	return button

func _dialog(mode:FileDialog.FileMode,heading:String)->FileDialog:
	var dialog:=FileDialog.new()
	dialog.access=FileDialog.ACCESS_FILESYSTEM
	dialog.file_mode=mode
	dialog.title=heading
	add_child(dialog)
	return dialog

func _guard(action:Callable)->void:
	if dirty:
		pending=action
		unsaved.popup_centered()
	else:
		action.call()

func _choose_media()->void:
	open_media.popup_centered_ratio(0.8)

func _choose_image()->void:
	open_image.popup_centered_ratio(0.8)

func _choose_open()->void:
	if media_root.is_empty():
		status.text="Select original media first."
		return
	open_map.popup_centered_ratio(0.8)

func _choose_save()->void:
	if source.is_empty():
		return
	save_map.current_file="AREA%03d.EMI" % source.area
	save_map.popup_centered_ratio(0.8)

func _load_media(location:String)->void:
	var result:=Codec.check_media(location)
	if not result.ok:
		status.text=result.error
		return
	media_root=location
	areas.clear()
	var catalog:=Codec.catalog()
	for i in 200:
		var idx:=areas.add_item("AREA%03d" % i)
		areas.set_item_metadata(idx,i)
	source={}
	document={}
	grid.display({})
	path=""
	dirty=false
	status.text="US media verified. Select an AREA archive."
	areas.select(0)
	_open_area(0)

func _select_area(index:int)->void:
	_guard(func():_open_area(int(areas.get_item_metadata(index))))

func _open_area(area:int)->void:
	if actor_dialog!=null: actor_dialog.hide()
	var result:=Codec.read_original(media_root,area)
	if not result.ok:
		status.text=result.error
		return
	source=result
	areas.select(int(source.area))
	document=Codec.new_document(source)
	path=""
	dirty=false
	undo_stack.clear()
	redo_stack.clear()
	_show_map()
	status.text="Original media fingerprint verified. Changes are reference-only."

func _show_map()->void:
	var merged:=Codec.materialize(document,source)
	if not merged.ok:
		status.text=merged.error
		return
	var display_source:Dictionary=source.duplicate()
	display_source.bundle=merged.bundle
	display_source.program=Program.inspect(source)
	for edit in document.get("actors",[]):
		for row in display_source.program.get("setup_inventory",{}).get("records",[]):
			if int(row.source_address)-int(display_source.program.setup)==int(edit.offset):
				row.x=float(edit.x2)/2.0
				row.y=float(edit.y2)/2.0
	grid.display(display_source)
	selector=Vector2i(-1,-1)
	region_anchor=Vector2i(-1,-1)
	apply_button.disabled=true
	solid_button.disabled=true
	for input in corner_inputs:
		input.editable=false
	title_label.text="AREA%03d | %dx%d%s" % [source.area,source.width,source.height," *" if dirty else ""]
	details.text="AREA%03d\nMap bundle entry %d\nGrid %d × %d\nEdited cells: %d\nSelect an interior cell." % [source.area,source.map_entry,source.width,source.height,document.edits.size()]
	details.text+="\nMoved native actors: %d"%document.get("actors",[]).size()

func _select_cell(x:int,y:int)->void:
	selector=Vector2i(x,y)
	var cell:=Codec.cell(grid.source,x,y)
	if not cell.ok:
		return
	details.text="Cell (%d, %d)\nTile descriptor: 0x%04X\nCell code: 0x%02X\nFour signed native corner heights" % [x,y,cell.tile,cell.code]
	var program:Dictionary=grid.source.get("program",{})
	for exit_record:Dictionary in program.get("exits",[]):
		var dx:=x-int(exit_record.x)
		var dy:=y-int(exit_record.y)
		var hit:bool=(dx==0 and dy>=0 and dy<exit_record.span) if exit_record.mode else (dy==0 and dx>=0 and dx<exit_record.span)
		if hit:
			if exit_record.key==0xffff:
				details.text+="\nConditional exit #%d" % exit_record.id
				for choice:Dictionary in exit_record.choices:
					details.text+="\nAREA%03d | flag %d:%d" % [choice.area,choice.flag_row,choice.flag_bit]
			else:
				details.text+="\nExit #%d → AREA%03d" % [exit_record.id,exit_record.key]
	if grid.show_spawn_candidates:
		for spawn:Dictionary in program.get("setup_inventory",{}).get("records",[]):
			if spawn.has_all(["x","y"]) and int(spawn.x)==x and int(spawn.y)==y:
				details.text+="\nSetup 0x%08X | type %X" % [spawn.source_address,spawn.type]
				if spawn.has("scene_record"): details.text+=" | scene %04X" % spawn.scene_record
				if spawn.has("def_row"): details.text+=" | row %d" % spawn.def_row
				for condition in spawn.conditions: details.text+="\nCandidate: "+condition
	var interior:bool=x>0 and y>0 and x<source.width-1 and y<source.height-1
	for k in 4:
		corner_inputs[k].value=cell.corners[k]
		corner_inputs[k].editable=interior
	apply_button.disabled=not interior
	var original:=Codec.cell(source,x,y)
	solid_button.disabled=not interior or original.code!=0 or original.tile==0
	_update_region()

func _toggle_solid()->void:
	var current:=Codec.cell(grid.source,selector.x,selector.y)
	if not current.ok: return
	var result:=Codec.set_solid(document,source,selector.x,selector.y,current.code==0)
	if not result.ok:
		status.text=result.error
		return
	undo_stack.append(document.duplicate(true))
	redo_stack.clear()
	document=result.document
	dirty=true
	var pos:=selector
	_show_map()
	grid.selected=pos
	_select_cell(pos.x,pos.y)
	status.text="Authored floor solidity toggled. Validate or start a private ONLINE playtest."
func _set_region_anchor()->void:
	if selector.x<0: return
	region_anchor=selector
	_update_region()
	status.text="Selection start set. Select the opposite endpoint, then apply or restore."

func _update_region()->void:
	if source.is_empty() or selector.x<0:
		grid.region=[]
	else:
		grid.region=Codec.region_cells(region_anchor if region_anchor.x>=0 else selector,selector,region_mode.selected,int(brush_radius.value),source.width,source.height)
	grid.queue_redraw()

func _apply()->void:
	_apply_region(false)

func _apply_region(restore:bool)->void:
	if selector.x<=0 or selector.y<=0 or selector.x>=source.width-1 or selector.y>=source.height-1: return
	if region_mode.selected!=0 and region_anchor.x<0:
		status.text="Set a selection start before applying a rectangle or line."
		return
	var values:Array=[]
	for input in corner_inputs: values.append(int(input.value))
	var cells:=Codec.region_cells(region_anchor if region_anchor.x>=0 else selector,selector,region_mode.selected,int(brush_radius.value),source.width,source.height)
	var result:=Codec.edit_welded_region(document,source,cells,values,restore) if weld_corners.button_pressed else Codec.edit_region(document,source,cells,values,restore)
	if not result.ok:
		status.text=result.error
		return
	if result.document==document: return
	undo_stack.append(document.duplicate(true))
	redo_stack.clear()
	document=result.document
	dirty=true
	var pos:=selector
	var anchor:=region_anchor
	_show_map()
	region_anchor=anchor
	grid.selected=pos
	_select_cell(pos.x,pos.y)
	status.text=("%d cells restored to source corners." if restore else "%d cells authored in one undo step.") % cells.size()


func _undo()->void:
	if undo_stack.is_empty():
		return
	redo_stack.append(document.duplicate(true))
	document=undo_stack.pop_back()
	dirty=true
	_show_map()

func _redo()->void:
	if redo_stack.is_empty():
		return
	undo_stack.append(document.duplicate(true))
	document=redo_stack.pop_back()
	dirty=true
	_show_map()

func _save()->void:
	if path.is_empty():
		_choose_save()
	else:
		_save_to(path)

func _save_to(destination:String)->void:
	var result:=Codec.save_document(destination,media_root,document,source)
	if not result.ok:
		status.text=result.error
		return
	path=destination
	dirty=false
	_show_map()
	status.text="Saved reference-only override: "+destination.get_file()

func _load_override(location:String)->void:
	if actor_dialog!=null: actor_dialog.hide()
	var file:=FileAccess.open(location,FileAccess.READ)
	if file==null or file.get_length()>4*1024*1024:
		status.text="Invalid file size."
		return
	var parsed:Variant=JSON.parse_string(file.get_as_text())
	if not parsed is Dictionary or not Codec.integer(parsed.get("target_area"),0,199):
		status.text="Not a supported override."
		return
	var original:=Codec.read_original(media_root,int(parsed.target_area))
	if not original.ok:
		status.text=original.error
		return
	var loaded:=Codec.load_document(location,original)
	if not loaded.ok:
		status.text=loaded.error
		return
	source=original
	document=loaded.document
	path=location
	dirty=false
	undo_stack.clear()
	redo_stack.clear()
	areas.select(int(source.area))
	_show_map()
	status.text="Opened and validated reference-only override."

func _validate_document()->void:
	if source.is_empty():
		status.text="Select original media and an area first.";return
	var merged:=Codec.materialize(document,source)
	if not merged.ok:
		status.text=merged.error;return
	status.text="Validated %d edit(s), %d native bytes, original dependency verified. %s" % [document.edits.size(),merged.bundle.size(),"Native ONLINE playtest available." if source.area in [0,9,23] else "This slot is editor-only for now."]

func _launch_playtest()->void:
	if playtest_busy or source.is_empty(): return
	if playtest.active():
		status.text="Private playtest is already running.";return
	if source.area not in [0,9,23]:
		status.text="Native ONLINE playtest currently supports AREA000, AREA009 and AREA023.";return
	var game:=OS.get_executable_path().get_base_dir().path_join("runtime/BOF3-Online-Playtest.exe")
	if not FileAccess.file_exists(game):
		status.text="The matching runtime/BOF3-Online-Playtest.exe is not installed beside the editor.";return
	playtest_busy=true
	status.text="Starting isolated server and two clients..."
	var root_path:=ProjectSettings.globalize_path("user://playtests/"+Crypto.new().generate_random_bytes(12).hex_encode())
	var result:=await playtest.launch(get_tree(),game,root_path,media_root,document.duplicate(true),source)
	playtest_busy=false
	status.text="Private ONLINE server and two clients started. Create two test accounts; both will enter the selected AREA." if result.ok else str(result.error)

func _stop_playtest()->void:
	if playtest_busy:
		status.text="Wait for the private session to finish starting.";return
	playtest.stop()
	status.text="Private playtest stopped. Its test data remains separate."

func _notification(what:int)->void:
	if what==NOTIFICATION_WM_CLOSE_REQUEST:
		_guard(func():playtest.stop();get_tree().quit())
