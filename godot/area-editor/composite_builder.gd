extends Control
signal place_requested(template:Dictionary)
signal template_saved(file:String)
signal template_opened(file:String)
var default_folder:=""
const Doc:=preload("res://composite_document.gd")
const Tiles:=preload("res://native_tiles.gd")
const MeshPreview:=preload("res://native_mesh_preview.gd")
var media:=""
var document:=Doc.new_document()
var selected:Dictionary={}
var selected_texture:Texture2D
var status:Label
var canvas:Control
var mesh_texture:TextureRect
var mesh_preview:Texture2D
var instruction:Label
var preview:TextureRect
var inputs:Dictionary={}
var name_input:LineEdit
var textures:Dictionary={}
var undo:Array[Dictionary]=[]
var redo:Array[Dictionary]=[]
var dirty:=false
var path:=""
var save_dialog:FileDialog
var open_dialog:FileDialog
var syncing:=false
var solid_check:CheckButton

func _ready()->void:
	var outer:=VBoxContainer.new()
	outer.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	add_child(outer)
	var row:=HBoxContainer.new()
	outer.add_child(row)
	for item in [["New",_new],["Open",func():open_dialog.popup_centered_ratio(0.8)],["Save",_save],["Undo",_undo],["Redo",_redo],["Place on map",func():_change("name",name_input.text);place_requested.emit(document.duplicate(true))]]:
		var button:=Button.new()
		button.text=item[0]
		button.pressed.connect(item[1])
		row.add_child(button)
	name_input=LineEdit.new()
	name_input.size_flags_horizontal=Control.SIZE_EXPAND_FILL
	name_input.text_submitted.connect(func(value):_change("name",value))
	row.add_child(name_input)
	var body:=HSplitContainer.new()
	body.size_flags_vertical=Control.SIZE_EXPAND_FILL
	outer.add_child(body)
	canvas=preload("res://composite_canvas.gd").new()
	canvas.custom_minimum_size=Vector2(400,360)
	canvas.size_flags_horizontal=Control.SIZE_EXPAND_FILL
	canvas.texture_filter=CanvasItem.TEXTURE_FILTER_NEAREST
	canvas.clicked.connect(_paint)
	body.add_child(canvas)
	mesh_texture=TextureRect.new()
	mesh_texture.custom_minimum_size=Vector2(400,360)
	mesh_texture.size_flags_horizontal=Control.SIZE_EXPAND_FILL
	mesh_texture.size_flags_vertical=Control.SIZE_EXPAND_FILL
	mesh_texture.expand_mode=TextureRect.EXPAND_IGNORE_SIZE
	mesh_texture.stretch_mode=TextureRect.STRETCH_KEEP_ASPECT_CENTERED
	mesh_texture.texture_filter=CanvasItem.TEXTURE_FILTER_NEAREST
	mesh_texture.hide()
	body.add_child(mesh_texture)
	var inspector:=VBoxContainer.new()
	inspector.custom_minimum_size.x=250
	body.add_child(inspector)
	instruction=Label.new()
	instruction.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART
	inspector.add_child(instruction)
	preview=TextureRect.new()
	preview.custom_minimum_size=Vector2(80,80)
	preview.expand_mode=TextureRect.EXPAND_IGNORE_SIZE
	preview.stretch_mode=TextureRect.STRETCH_KEEP_ASPECT_CENTERED
	preview.texture_filter=CanvasItem.TEXTURE_FILTER_NEAREST
	inspector.add_child(preview)
	for spec in [["width",1,32],["height",1,32],["anchor_x",0,31],["anchor_y",0,31],["elevation",-128,127],["facing",0,3],["collision_width",1,32],["collision_height",1,32]]:
		var line:=HBoxContainer.new()
		var label:=Label.new()
		label.text=str(spec[0]).capitalize()
		label.size_flags_horizontal=Control.SIZE_EXPAND_FILL
		line.add_child(label)
		var spin:=SpinBox.new()
		spin.min_value=spec[1]
		spin.max_value=spec[2]
		spin.step=1
		var key:String=spec[0]
		spin.value_changed.connect(func(value):_change(key,snappedf(value,0.0625) if key=="elevation" and document.has("native_mesh") else int(value)))
		inputs[key]=spin
		line.add_child(spin)
		inspector.add_child(line)
	solid_check=CheckButton.new()
	solid_check.text="Solid footprint"
	solid_check.toggled.connect(func(value):_change("solid",value))
	inspector.add_child(solid_check)
	status=Label.new()
	status.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART
	outer.add_child(status)
	save_dialog=_dialog(FileDialog.FILE_MODE_SAVE_FILE)
	save_dialog.file_selected.connect(_save_to)
	open_dialog=_dialog(FileDialog.FILE_MODE_OPEN_FILE)
	if not default_folder.is_empty():open_dialog.current_dir=default_folder
	open_dialog.file_selected.connect(_load)
	_refresh()

func _dialog(mode:FileDialog.FileMode)->FileDialog:
	var dialog:=FileDialog.new()
	dialog.access=FileDialog.ACCESS_FILESYSTEM
	dialog.file_mode=mode
	dialog.filters=PackedStringArray(["*.bof3object.json ; Reference-only composite"])
	add_child(dialog)
	return dialog

func select_fragment(source:Dictionary,fragment:Dictionary)->void:
	if (document.has("native_mesh") or document.has("authored_mesh")) or (document.has("native_billboard") or document.has("native_vegetation") or document.has("native_side")):
		status.text="Native source geometry remains exact. Use New for a custom panel sheet."
		return
	selected=Doc.ref(source,fragment,0,0)
	var decoder:=Tiles.new(source)
	selected_texture=decoder.texture_word(fragment.word)
	if preview:preview.texture=selected_texture
	if status:status.text="Selected AREA%03d fragment at %04X. Click the canvas to add."%[source.area,fragment.offset]

func _refresh()->void:
	syncing=true
	name_input.text=document.name
	inputs["elevation"].step=0.0625 if document.has("native_mesh") else 1.0
	for key in inputs:inputs[key].value=document[key]
	solid_check.button_pressed=document.get("solid",false)
	syncing=false
	var is_mesh:=document.has("native_mesh") or document.has("authored_mesh")
	var is_source_billboard:=(document.has("native_billboard") or document.has("native_vegetation") or document.has("native_side"))
	instruction.text="3D object; rotate or adjust elevation and solidity. Geometry stays exact. Use Construction Designer to create new building geometry." if is_mesh else "Select a fragment in the main palette, then click the canvas to arrange the pieces. Left click adds, right click erases. Gold square is the anchor."
	for key in ["width","height","anchor_x","anchor_y","collision_width","collision_height"]:
		inputs[key].editable=not is_mesh and not is_source_billboard
	for key in ["elevation","facing"]:inputs[key].editable=not is_source_billboard
	solid_check.disabled=is_source_billboard
	if is_source_billboard:instruction.text="Exact source object: stamp by its physical anchor. Native facing, offset and height are source-derived."
	canvas.visible=not is_mesh
	mesh_texture.visible=is_mesh
	mesh_texture.texture=mesh_preview if is_mesh else null
	canvas.show_document(document,textures)
	if is_mesh:
		status.text="%d original faces | true source geometry | facing 0-3 rotates the object | reference-only%s"%[document.pieces.size()," | Unsaved" if dirty else ""]
		return
	status.text="%d pieces | reference-only design | optional solid footprint%s"%[document.pieces.size()," | Unsaved" if dirty else ""]

func _rebuild_images()->void:
	textures.clear()
	mesh_preview=null
	var result:=Doc.validate(document,media)
	if not result.ok:
		status.text=result.error
		return
	var decoders:Dictionary={}
	if document.has("native_mesh") or document.has("authored_mesh"):
		mesh_preview=MeshPreview.render(result.resolved,decoders,int(document.facing),320)
		return
	for row:Dictionary in result.resolved:
		var area:int=row.piece.area
		if not decoders.has(area):decoders[area]=Tiles.new(row.source)
		var uv:Array[Vector2i]=[]
		if row.fragment.has("preview_uv"):uv.assign(row.fragment.preview_uv)
		textures[Vector2i(row.piece.x,row.piece.y)]=decoders[area].texture_word(int(row.fragment.get("preview_word",row.fragment.word)),uv)

func _commit(candidate:Dictionary)->void:
	if candidate==document:return
	undo.append(document.duplicate(true))
	redo.clear()
	document=candidate
	dirty=true
	_rebuild_images()
	_refresh()

func _paint(x:int,y:int,erase:bool)->void:
	if (document.has("native_mesh") or document.has("authored_mesh")) or (document.has("native_billboard") or document.has("native_vegetation") or document.has("native_side")):
		status.text="Source objects retain verified original geometry. Use New for a custom panel sheet."
		return
	if selected.is_empty() and not erase:
		status.text="Select a native fragment from the main palette first."
		return
	var piece:=selected.duplicate(true) if not erase else {}
	if not erase:
		piece.x=x
		piece.y=y
	_commit(Doc.set_piece(document,x,y,piece))

func _change(key:String,value:Variant)->void:
	if syncing:return
	if (document.has("native_billboard") or document.has("native_vegetation") or document.has("native_side")) and key!="name":return
	if (document.has("native_mesh") or document.has("authored_mesh")) and key in ["width","height","anchor_x","anchor_y","collision_width","collision_height"]:return
	var candidate:=document.duplicate(true)
	candidate[key]=value
	if key in ["width","height"]:
		if candidate.pieces.any(func(piece):return piece.x>=candidate.width or piece.y>=candidate.height):
			_refresh()
			status.text="Remove pieces outside the new canvas before resizing."
			return
		candidate.anchor_x=mini(candidate.anchor_x,candidate.width-1)
		candidate.anchor_y=mini(candidate.anchor_y,candidate.height-1)
	if candidate.anchor_x>=candidate.width or candidate.anchor_y>=candidate.height:
		_refresh()
		return
	_commit(candidate)

func _new()->void:
	if dirty:
		status.text="Save the current composite before starting a new one."
		return
	document=Doc.new_document()
	mesh_preview=null
	path=""
	textures.clear()
	undo.clear()
	redo.clear()
	_refresh()

func _undo()->void:
	if undo.is_empty():return
	redo.append(document.duplicate(true))
	document=undo.pop_back()
	dirty=true
	_rebuild_images()
	_refresh()
func _redo()->void:
	if redo.is_empty():return
	undo.append(document.duplicate(true))
	document=redo.pop_back()
	dirty=true
	_rebuild_images()
	_refresh()
func _load(file:String)->void:
	if dirty:
		status.text="Save the current composite before opening another."
		return
	var result:=Doc.load_document(file,media)
	if not result.ok:
		status.text=result.error
		return
	document=result.document
	path=file
	undo.clear()
	redo.clear()
	_rebuild_images()
	_refresh()
	template_opened.emit(file)
func load_catalog(template:Dictionary)->void:
	if dirty:
		status.text="Save the current composite before opening another."
		return
	var result:=Doc.validate(template,media)
	if not result.ok:
		status.text=result.error
		return
	document=template.duplicate(true)
	path=""
	undo.clear()
	redo.clear()
	_rebuild_images()
	_refresh()
	status.text+=" | Native catalog copy; Save creates a new personal template."

func _save()->void:
	if not path.is_empty():_save_to(path)
	else:
		if not default_folder.is_empty():
			DirAccess.make_dir_recursive_absolute(default_folder)
			save_dialog.current_dir=default_folder
		var filename:=name_input.text.strip_edges().validate_filename()
		save_dialog.current_file=(filename if not filename.is_empty() else "Composite")+".bof3object.json"
		save_dialog.popup_centered_ratio(0.8)
func _save_to(file:String)->void:
	_change("name",name_input.text)
	var result:=Doc.save(document,media,file)
	if not result.ok:
		status.text=result.error
		return
	path=file
	dirty=false
	_refresh()
	template_saved.emit(file)
