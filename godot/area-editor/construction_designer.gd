extends Control
const Geometry:=preload("res://construction_geometry.gd")
const Doc:=preload("res://composite_document.gd")
const MeshPreview:=preload("res://native_mesh_preview.gd")
const NativeTiles:=preload("res://native_tiles.gd")
const Style:=preload("res://construction_style.gd")
signal place_requested(template:Dictionary)
signal foundation_requested(template:Dictionary,automatic:bool,height:int,apply:bool,landing:Array[Vector2i])
signal template_saved(path:String)
var media:=""
var folder:=""
var style_folder:=""
var style_list:OptionButton
var style_save_dialog:FileDialog
var style_open_dialog:FileDialog
var selected_swatch:Callable
var materials:Dictionary={}
var field:Dictionary={}
var field_labels:Dictionary={}
var material_rows:Dictionary={}
var material_labels:Dictionary={}
var material_thumbnails:Dictionary={}
var editor_tabs:TabContainer
var form:OptionButton
var masonry_learn_button:Button
var entrance_learn_button:Button
var facade_learn_button:Button
var house_style_learn_button:Button
var preview:TextureRect
var status:Label
var title_field:LineEdit
var solid:CheckButton
var save_dialog:FileDialog
var generated:Dictionary={}
var place_button:Button
var save_button:Button
var foundation_auto:CheckButton
var foundation_height:SpinBox
var foundation_preview_button:Button
var foundation_place_button:Button
var foundation_landing:CheckButton

func _button(parent:Node,label:String,callback:Callable)->Button:
	var b:=Button.new();b.text=label;b.pressed.connect(callback);parent.add_child(b);return b

func _ready()->void:
	var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);add_child(box)
	var info:=Label.new();info.text="Build new original 3D geometry. Choose a static source swatch in the main palette, then use it for a material below. No native map layout is copied. Select a level painted footprint with ground beneath its eaves.";info.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(info)
	title_field=LineEdit.new();title_field.text="Original cottage";title_field.placeholder_text="Building name";box.add_child(title_field)
	var styles:=HBoxContainer.new();box.add_child(styles)
	style_list=OptionButton.new();style_list.size_flags_horizontal=Control.SIZE_EXPAND_FILL;styles.add_child(style_list)
	_button(styles,"Apply material style",_apply_selected_style)
	_button(styles,"Save style...",_save_style)
	_button(styles,"Open style...",func():style_open_dialog.current_dir=style_folder;style_open_dialog.popup_centered_ratio(0.8))
	style_save_dialog=FileDialog.new();style_save_dialog.access=FileDialog.ACCESS_FILESYSTEM;style_save_dialog.file_mode=FileDialog.FILE_MODE_SAVE_FILE;style_save_dialog.filters=PackedStringArray(["*"+Style.SUFFIX+" ; Construction material style"]);add_child(style_save_dialog);style_save_dialog.file_selected.connect(_save_style_to)
	style_open_dialog=FileDialog.new();style_open_dialog.access=FileDialog.ACCESS_FILESYSTEM;style_open_dialog.file_mode=FileDialog.FILE_MODE_OPEN_FILE;style_open_dialog.filters=style_save_dialog.filters;add_child(style_open_dialog);style_open_dialog.file_selected.connect(_load_style_file)
	refresh_styles()
	var split:=HSplitContainer.new();split.size_flags_vertical=Control.SIZE_EXPAND_FILL;box.add_child(split)
	editor_tabs=TabContainer.new();editor_tabs.custom_minimum_size.x=390;split.add_child(editor_tabs)
	var scroll:=ScrollContainer.new();scroll.name="Shape";scroll.horizontal_scroll_mode=ScrollContainer.SCROLL_MODE_DISABLED;editor_tabs.add_child(scroll)
	var left:=VBoxContainer.new();left.size_flags_horizontal=Control.SIZE_EXPAND_FILL;scroll.add_child(left)
	var grid:=GridContainer.new();grid.columns=2;left.add_child(grid)
	var form_label:=Label.new();form_label.text="Form";grid.add_child(form_label)
	form=OptionButton.new();form.add_item("Cottage");form.add_item("Raised box / planter");form.add_item("Tent / fabric canopy");form.add_item("Masonry pillar / open portal");grid.add_child(form);form.item_selected.connect(func(_v):_form_changed())
	for entry in [["masonry_mode","Masonry form (0=pillar, 1=portal)",0,1,1],["masonry_clear_height","Column / passage clear height",8,64,24],["masonry_open_width","Open passage width (cells)",1,6,2],["masonry_wall_depth","Portal wall depth (cells)",1,3,1],["masonry_lintel_height","Lintel height",2,16,8],["masonry_tiers","Cornice tiers",0,3,2],["masonry_tier_height","Cornice tier height",2,16,12],["masonry_tier_inset","Tier inset (1/64 cell)",0,16,8],["masonry_front_columns","Front columns (0 or 2)",0,2,2],["masonry_column_width","Column shaft width (1/64 cell)",32,64,64],["masonry_plinth_height","Raised plinth height (0=none)",0,8,0],["masonry_cap_height","Capital height (0=none)",0,8,0],["masonry_column_overhang","Plinth/capital eave (1/64 cell)",0,16,0],["masonry_wing_depth","Side wing projection (cells)",0,2,0],["masonry_hood_depth","Sloped entry canopy projection",0,2,0],["masonry_hood_rise","Canopy back rise",2,12,8],["masonry_hood_lip","Canopy front thickness",0,4,0],["masonry_hood_jambs","Canopy support jambs (0/1)",0,1,1],["masonry_column_spread","Spread front columns (cells)",0,2,0],["width","Width (cells)",1,8,5],["depth","Depth (cells)",1,8,4],["box_height","Raised box height",1,16,3],["box_shape","Border shape (0=box 1=L 2=U)",0,2,0],["box_arm","Border thickness (cells)",1,4,1],["eave","Wall height",8,64,24],["pitch","Roof rise",4,32,14],["overhang","Eaves (1/64 cell)",0,32,12],["facing","Rotation (0–3)",0,3,0],["door_width","Door width (1/64 cell)",24,64,48],["door_height","Door height",8,36,20],["window_width","Window width (1/64 cell)",16,64,44],["window_height","Window height",4,24,10],["dormers","Roof dormers",0,2,0],["annex_width","Lean-to width (0 = none)",0,3,0],["annex_depth","Lean-to depth",1,2,1],["gable_door","Single door decal on gable (0/1)",0,1,0],["paired_entrance","Native paired gable entrance (0/1)",0,1,0],["hollow_chimney","Open chimney (0/1)",0,1,0],["profile_gable","Full gable bays (0/1)",0,1,0],["aligned_courses","Align roof courses (0/1)",0,1,0],["front_window_bay","Front window bay (0=auto)",0,8,0],["dormer_width","Dormer width (1/64 cell)",24,64,44],["dormer_depth","Dormer depth (1/64 cell)",16,64,34],["dormer_height","Dormer face height",4,16,6],["dormer_inset","Dormer inset (1/64 cell)",0,48,15],["dormer_flat","Flat dormer cap (0/1)",0,1,0],["dormer_lip","Dormer eaves (1/64 cell)",0,12,4],["native_window_cutouts","Native window cutouts (0/1)",0,1,0],["dormer_opening","Open roof beneath dormers (0/1)",0,1,0],["rear_dormers","Rear dormers",0,2,0],["rear_dormer_x","Single rear dormer X (%)",10,90,70],["dormer_spacing","Dormer spacing (1/64 cell)",0,256,0],["annex_back_pct","Lean-to attachment (%)",55,100,91],["annex_front_pct","Lean-to front height (%)",20,70,48],["chimney_width","Chimney width (1/64 cell)",24,64,32],["chimney_x_pct","Chimney X (%)",0,100,68],["chimney_y_pct","Chimney Y (%)",0,100,50],["chimney_rise","Chimney height above roof",4,20,9],["chimney_band_height","Chimney band height",1,5,2],["chimney_profile","Fit chimney to roof slope (0/1)",0,1,0],["chimney_lip","Chimney lip (1/64 cell)",0,12,4],["chimney_open_pct","Chimney opening % (0=auto)",0,80,0],["chimney_recess","Chimney recess depth",1,12,5],["chimney_open_x","Opening offset X (1/64 cell)",-16,16,0],["chimney_open_y","Opening offset Y (1/64 cell)",-16,16,0],["chimney_cap_cavity","Use cap art inside opening (0/1)",0,1,0],["tent_eave","Tent eave height",0,16,0],["tent_ridge","Tent ridge height",4,64,24],["tent_shoulder","Tent shoulder height",1,48,16],["tent_shoulder_width","Tent shoulder width (cells)",1,3,1],["tent_entry_width","Entrance width (cells, even)",0,6,2],["tent_entry_height","Entrance height",1,48,12],["tent_perimeter","Perimeter collision (0/1)",0,1,1],["tent_rope_enabled","Guy-lines (0/1)",0,1,1],["tent_rope_height","Guy-line attachment height",1,48,14],["tent_stake_height","Stake height",0,8,2],["tent_rope_extension","Guy-line reach (1/64 cell)",16,64,64],["tent_rope_back_lift","Left guy-line depth lift",0,8,4],["tent_rope_right_lift","Right guy-line depth lift",0,8,4],["tent_vent_x","Roof vent bay X (0=none)",0,8,0],["tent_vent_y","Roof vent bay Y",1,8,1],["tent_vent_raise","Roof vent added height",0,12,0],["tent_entry_shade","Entry lining recess (0=none)",0,64,0]]:
		var label:=Label.new();label.text=entry[1];grid.add_child(label);field_labels[entry[0]]=label
		var spin:=SpinBox.new();spin.min_value=entry[2];spin.max_value=entry[3];spin.value=entry[4];spin.step=2 if entry[0]=="masonry_front_columns" else 1;grid.add_child(spin);field[entry[0]]=spin
		spin.value_changed.connect(func(_v):_invalidate())
	masonry_learn_button=_button(left,"Learn column stone from selected native floor cap",_learn_masonry_column)
	solid=CheckButton.new();solid.text="Block building footprint";solid.button_pressed=true;left.add_child(solid)
	solid.toggled.connect(func(_v):_invalidate())
	title_field.text_changed.connect(func(_v):_invalidate())
	var material_scroll:=ScrollContainer.new();material_scroll.name="Materials";material_scroll.horizontal_scroll_mode=ScrollContainer.SCROLL_MODE_DISABLED;editor_tabs.add_child(material_scroll)
	var art:=VBoxContainer.new();art.size_flags_horizontal=Control.SIZE_EXPAND_FILL;material_scroll.add_child(art)
	var role_label:=Label.new();role_label.text="Wall + roof/top required. Pick art in the palette.";role_label.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;art.add_child(role_label)
	entrance_learn_button=_button(art,"Learn paired gable entrance + proportions",_learn_entrance.bind(false,false))
	facade_learn_button=_button(art,"Learn complete four-bay gable facade",_learn_entrance.bind(true,false))
	house_style_learn_button=_button(art,"Learn coherent native house materials",_learn_entrance.bind(true,true))
	var material_entries:Array=[["wall","Wall"],["wall_native","Native plain long wall"],["wall_native_south","Native plain long wall (south-source)"],["wall_native_alt","Native alternating long wall"],["roof_south","South-source roof eave (UV orientation)"],["side","Side wall"],["gable","Gable"],["roof","Roof / box top"],["roof_shade","Roof shade"],["trim","Eave trim"],["beam","Corner beams"],["door","Single door decal (legacy)"],["window","Window"],["chimney","Chimney"],["roof_mid","Roof middle course"],["roof_ridge","Roof upper course"],["ridge_shade","Upper course shade"],["dormer_face","Dormer front"],["dormer_face_alt","Dormer alternate front"],["front_bay","Full facade + dormer (first)"],["front_bay_alt","Full facade + dormer (second)"],["bay_backing","Recessed facade backing"],["dormer_side","Dormer cheeks"],["dormer_backing","Recessed dormer backing"],["dormer_roof","Dormer roof"],["dormer_roof_alt","Dormer alternate roof"],["dormer_rear_roof","Rear dormer roof"],["dormer_rear_side","Rear dormer cheek"],["annex_wall","Lean-to wall"],["annex_side","Lean-to side"],["annex_roof","Lean-to roof"],["chimney_rim","Chimney rim"],["chimney_side","Chimney side (roof profile)"],["chimney_cap","Chimney cap art (cropped rim)"],["chimney_band","Chimney upper band"],["chimney_inner","Chimney recess"],["entry_frame","Gable entrance frame"],["gable_accent","Gable accent"],["gable_bay_low","Gable outer far bay"],["gable_bay_high","Gable outer near bay"],["entry_low","Entrance far full-height bay"],["entry_high","Entrance near full-height bay"],["tent_front","Tent front roof default"],["tent_mid","Tent middle roof default"],["tent_back","Tent rear roof default"],["tent_back_wall","Tent rear cloth"],["tent_rope","Tent guy-line"],["tent_rope_right","Tent right guy-line"],["tent_vent_top","Roof vent cap"],["tent_vent_front","Roof vent front"],["tent_vent_side","Roof vent side"]]
	material_entries.append_array([["masonry_column_south","Pillar south-facing stone"],["masonry_column_east","Pillar east-facing stone"],["masonry_column_top","Pillar top cap"],["masonry_plinth","Pillar plinth stone"],["masonry_plinth_side","Plinth other face"],["masonry_plinth_top","Plinth top"],["masonry_cap","Capital stone"],["masonry_cap_side","Capital other face"],["masonry_cap_top","Capital top"],["masonry_lintel","Lintel / frieze"],["masonry_lintel_side","Lintel side"],["masonry_soffit","Passage ceiling"],["masonry_cornice","Cornice wall"],["masonry_cornice_top","Cornice cap"],["masonry_hood_top","Sloped entry roof"],["masonry_hood_side","Sloped entry cheek"],["masonry_hood_left_jamb","Left entry jamb"],["masonry_hood_right_jamb","Right entry jamb"]])
	for i in range(1,9):material_entries.append(["masonry_hood_bay_%d"%i,"Entry canopy bay %d"%i])
	for band in ["front","mid","back"]:
		for i in range(1,9):material_entries.append(["tent_%s_%d"%[band,i],"Tent %s roof bay %d"%[band,i]])
	for i in range(1,9):material_entries.append(["tent_wall_%d"%i,"Tent front cloth bay %d"%i])
	for entry in material_entries:
		var role:String=entry[0]
		var row:=HBoxContainer.new();art.add_child(row);material_rows[role]=row
		_button(row,entry[1],func():_pick(role))
		var thumb:=TextureRect.new();thumb.custom_minimum_size=Vector2(32,32);thumb.expand_mode=TextureRect.EXPAND_IGNORE_SIZE;thumb.stretch_mode=TextureRect.STRETCH_KEEP_ASPECT_CENTERED;thumb.texture_filter=CanvasItem.TEXTURE_FILTER_NEAREST;row.add_child(thumb);material_thumbnails[role]=thumb
		var label:=Label.new();label.text="Not set";label.clip_text=true;label.size_flags_horizontal=Control.SIZE_EXPAND_FILL;row.add_child(label);material_labels[role]=label
		if role in ["front_bay","front_bay_alt"]:row.tooltip_text="Optional: one full-height art panel instead of separate wall/window/dormer art. Set front dormer width 64, inset 0, and cell-aligned spacing."
		_button(row,"Clear",func():materials.erase(role);material_labels[role].text="Not set";material_thumbnails[role].texture=null;_invalidate())
	preview=TextureRect.new();preview.custom_minimum_size=Vector2(340,340);preview.size_flags_horizontal=Control.SIZE_EXPAND_FILL;preview.size_flags_vertical=Control.SIZE_EXPAND_FILL;preview.expand_mode=TextureRect.EXPAND_IGNORE_SIZE;preview.stretch_mode=TextureRect.STRETCH_KEEP_ASPECT_CENTERED;preview.texture_filter=CanvasItem.TEXTURE_FILTER_NEAREST;split.add_child(preview)
	var buttons:=HBoxContainer.new();box.add_child(buttons)
	_button(buttons,"Preview",_regenerate)
	place_button=_button(buttons,"Place at selected map cell",_place);place_button.disabled=true
	save_button=_button(buttons,"Save reusable object…",_save);save_button.disabled=true
	var foundation_row:=HBoxContainer.new();box.add_child(foundation_row)
	foundation_auto=CheckButton.new();foundation_auto.text="Nearest level";foundation_auto.button_pressed=true;foundation_row.add_child(foundation_auto)
	foundation_height=SpinBox.new();foundation_height.min_value=-128;foundation_height.max_value=127;foundation_height.editable=false;foundation_row.add_child(foundation_height)
	foundation_auto.toggled.connect(func(v):foundation_height.editable=not v)
	foundation_preview_button=_button(foundation_row,"Preview leveled foundation",func():_foundation(false));foundation_preview_button.disabled=true
	foundation_place_button=_button(foundation_row,"Level ground & place",func():_foundation(true));foundation_place_button.disabled=true
	foundation_landing=CheckButton.new();foundation_landing.text="Level gable entrance landing (optional)";box.add_child(foundation_landing)
	foundation_landing.tooltip_text="For a paired or full-height gable entrance, level the open cells immediately outside the door to the same foundation height. This does not create an interior or change collision."
	foundation_row.tooltip_text="Choose a median existing height or explicit signed height; preview the actual footprint and feathered changes. Terrain and building commit together."
	status=Label.new();status.text="Select material swatches and preview. ONLINE activation is deferred.";status.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(status)
	save_dialog=FileDialog.new();save_dialog.access=FileDialog.ACCESS_FILESYSTEM;save_dialog.file_mode=FileDialog.FILE_MODE_SAVE_FILE;save_dialog.filters=PackedStringArray(["*.bof3object.json ; Reference-only composite"]);save_dialog.title="Save original construction template";add_child(save_dialog);save_dialog.file_selected.connect(_save_to)
	_form_changed()

func refresh_styles()->void:
	if style_list==null:return
	var prior:Variant=style_list.get_item_metadata(style_list.selected) if style_list.selected>=0 else null
	style_list.clear()
	for i in Style.NAMES.size():
		style_list.add_item(Style.NAMES[i]);style_list.set_item_metadata(style_list.item_count-1,i)
	for path in Style.local_paths(style_folder):
		style_list.add_item(path.get_file().trim_suffix(Style.SUFFIX));style_list.set_item_metadata(style_list.item_count-1,path)
	for i in style_list.item_count:
		if style_list.get_item_metadata(i)==prior:style_list.select(i);return
	style_list.select(0)

func _apply_selected_style()->void:
	if style_list.selected<0:return
	var value:Variant=style_list.get_item_metadata(style_list.selected)
	var checked:Dictionary=Style.builtin(int(value),media,material_rows) if value is int else Style.read(str(value),media,material_rows)
	_apply_style_result(checked)

func _apply_style_result(checked:Dictionary)->bool:
	if not checked.get("ok",false):status.text=checked.get("error","Invalid style.");return false
	var kit:Dictionary=checked.kit
	# Validation of every source role finished before changing designer state.
	form.select(int(kit.form));_form_changed()
	materials=kit.materials.duplicate(true)
	var full_gable:=int(kit.form)==0 and materials.has_all(["entry_low","entry_high","gable_bay_low","gable_bay_high"])
	field.profile_gable.value=int(full_gable)
	if full_gable and (int(field.depth.value)<4 or int(field.depth.value)%2!=0):field.depth.value=4
	field.paired_entrance.value=int(not full_gable and int(kit.form)==0 and materials.has("entry_low") and materials.has("entry_high"))
	for role in material_rows:
		var info:Dictionary=checked.previews.get(role,{})
		material_labels[role].text=info.get("label","Not set");material_labels[role].tooltip_text=material_labels[role].text
		material_thumbnails[role].texture=info.get("texture")
	preview.texture=null;_invalidate()
	status.text="Applied %s (%d native materials). Adjust shape and dimensions, then preview."%[kit.name,materials.size()]
	return true

func _load_style_file(path:String)->void:
	_apply_style_result(Style.read(path,media,material_rows))

func _save_style()->void:
	if style_folder.is_empty():return
	DirAccess.make_dir_recursive_absolute(style_folder)
	style_save_dialog.current_dir=style_folder;style_save_dialog.current_file="Custom construction"+Style.SUFFIX
	style_save_dialog.popup_centered_ratio(0.8)

func _save_style_to(path:String)->void:
	var kit:=Style.create(path.get_file().trim_suffix(Style.SUFFIX),form.selected,materials,material_rows)
	var result:=Style.save(path,kit,media,material_rows)
	if not result.ok:status.text=result.error;return
	refresh_styles()
	status.text="Saved reusable material style; dimensions, geometry and source art are not stored."


func _form_changed()->void:
	var box:=form.selected==1
	var tent:=form.selected==2
	var masonry:=form.selected==3
	if tent and (int(field.width.value)<4 or int(field.width.value)%2!=0):field.width.value=6
	if masonry and int(field.masonry_mode.value)==1 and (int(field.width.value)<4 or (int(field.width.value)-int(field.masonry_open_width.value))%2!=0):field.width.value=6
	var base:=["width","depth","facing"]
	for key in field:
		var shown:bool
		if masonry:shown=key in base or str(key).begins_with("masonry_")
		elif box:shown=key in base or str(key).begins_with("box_")
		elif tent:shown=key in base or str(key).begins_with("tent_")
		else:shown=not str(key).begins_with("box_") and not str(key).begins_with("tent_") and not str(key).begins_with("masonry_")
		field[key].visible=shown;field_labels[key].visible=shown
	for key in material_rows:
		if masonry:material_rows[key].visible=key in ["wall","side","roof","trim"] or str(key).begins_with("masonry_")
		elif box or tent:material_rows[key].visible=key in ["wall","side","roof"] or (tent and str(key).begins_with("tent_"))
		else:material_rows[key].visible=not str(key).begins_with("tent_") and not str(key).begins_with("masonry_")
	masonry_learn_button.visible=masonry
	entrance_learn_button.visible=not (box or tent or masonry)
	facade_learn_button.visible=entrance_learn_button.visible
	house_style_learn_button.visible=entrance_learn_button.visible
	_invalidate()

func _learn_entrance(full_facade:bool=false,whole_style:bool=false)->void:
	if not selected_swatch.is_valid() or form.selected!=0:return
	var swatch:Dictionary=selected_swatch.call()
	if swatch.is_empty() or int(swatch.ref.category)!=2:status.text="Choose a native entrance half from Wall links in the main palette.";return
	var src:=Doc.Codec.read_original(media,int(swatch.ref.area))
	if not src.ok or src.source_sha256!=swatch.ref.source_sha256:status.text="Source wall identity could not be verified.";return
	var match_pair:=preload("res://roof_style_source.gd").learn(src,int(swatch.ref.offset)) if whole_style else preload("res://entrance_source.gd").learn(src,int(swatch.ref.offset),full_facade)
	if not match_pair.ok:status.text=match_pair.error;return
	# Fit current depth to the measured native gable. If its proportions cannot
	# be represented by integral designer controls, try a four-cell depth.
	var depth:=4 if full_facade else maxi(2,int(field.depth.value))
	var slope:int=match_pair.peak-match_pair.low
	var rise:=float(slope*depth)/2.0
	var eave:=float(match_pair.peak)-rise
	if rise!=roundf(rise) or rise<4 or rise>32 or eave<8 or eave>64:
		depth=4;rise=float(slope*depth)/2.0;eave=float(match_pair.peak)-rise
	if rise<4 or rise>32 or eave<8 or eave>64:status.text="Verified gable proportions exceed the current cottage controls.";return
	var decoder:=NativeTiles.new(src)
	if whole_style:
		for old_role in ["roof_south","roof_mid","wall_native","wall_native_south","wall_native_alt"]:
			materials.erase(old_role);material_labels[old_role].text="Not set";material_thumbnails[old_role].texture=null
	field.overhang.value=0;field.aligned_courses.value=1
	for role in match_pair.materials:
		var ref:Dictionary=match_pair.materials[role]
		materials[role]=ref;material_labels[role].text="AREA%03d / %04X"%[src.area,ref.offset]
		material_labels[role].tooltip_text=material_labels[role].text
		material_thumbnails[role].texture=decoder.texture_word(src.bundle.decode_u32(int(ref.offset)),[],0,true)
	materials.erase("door");material_labels.door.text="Not set";material_thumbnails.door.texture=null
	if not full_facade:
		for role in ["gable_bay_low","gable_bay_high"]:
			materials.erase(role);material_labels[role].text="Not set";material_labels[role].tooltip_text="Not set";material_thumbnails[role].texture=null
	field.profile_gable.value=int(full_facade);field.gable_door.value=0;field.paired_entrance.value=int(not full_facade)
	field.depth.value=depth;field.eave.value=eave;field.pitch.value=rise
	_invalidate()
	if whole_style:status.text="Verified coherent facade, four roof courses, %d repeated roof cells and %d plain side bays. Width remains independent."%[match_pair.roof_repeats,match_pair.side_count];return
	status.text="Verified %s-facing native %s: %d/%d-unit wall heights, %d matching observations. Preview the full bays."%["east" if match_pair.east else "south","four-bay facade" if full_facade else "pair",match_pair.low,match_pair.peak,match_pair.count]

func _learn_masonry_column()->void:
	if not selected_swatch.is_valid():return
	var swatch:Dictionary=selected_swatch.call()
	if swatch.is_empty() or int(swatch.ref.category)!=1:status.text="Choose a native raw floor cap swatch in the main palette.";return
	var src:=Doc.Codec.read_original(media,int(swatch.ref.area))
	if not src.ok or src.source_sha256!=swatch.ref.source_sha256:status.text="Source cap identity could not be verified.";return
	var style:=preload("res://masonry_source.gd").learn(src,int(swatch.ref.offset))
	if not style.ok:status.text=style.error;return
	var decoder:=NativeTiles.new(src)
	var roles:Dictionary=style.materials
	# Column roles are separate; leave chosen facade materials untouched.
	if not materials.has("wall"):roles.wall=roles.masonry_column_south
	if not materials.has("side"):roles.side=roles.masonry_column_east
	if not materials.has("roof"):roles.roof=roles.masonry_column_top
	for role in roles:
		var ref:Dictionary=roles[role]
		materials[role]=ref;material_labels[role].text="AREA%03d / %04X"%[src.area,ref.offset]
		material_thumbnails[role].texture=decoder.texture_word(src.bundle.decode_u32(int(ref.offset)),[],0,true)
	field.masonry_clear_height.value=style.height;field.masonry_column_width.value=64;field.masonry_plinth_height.value=0;field.masonry_cap_height.value=0;field.masonry_column_overhang.value=0
	_invalidate();status.text="Measured %d-unit native pillar, %d matching freestanding source observations; new geometry and material references only."%[style.height,style.source_count]

func _invalidate()->void:
	generated={};_set_landing_available(false);place_button.disabled=true;save_button.disabled=true;foundation_preview_button.disabled=true;foundation_place_button.disabled=true
	status.text="Settings changed. Preview to compile the building."
func _pick(role:String)->void:
	if not selected_swatch.is_valid():return
	var swatch:Dictionary=selected_swatch.call()
	if swatch.is_empty():status.text="Choose a raw floor, wall link, or static scene quad in the main palette first.";return
	materials[role]=swatch.ref
	material_labels[role].text=swatch.label;material_labels[role].tooltip_text=swatch.label
	material_thumbnails[role].texture=swatch.get("thumbnail")
	_invalidate()
func _settings()->Dictionary:
	var result:Dictionary={"name":title_field.text,"solid":solid.button_pressed,"form":form.selected}
	for key in field:result[key]=int(field[key].value)
	return result
func _regenerate()->void:
	generated=Geometry.build(_settings(),materials)
	if not generated.ok:
		status.text=generated.error;place_button.disabled=true;save_button.disabled=true;return
	var checked:=Doc.validate(generated.template,media)
	if not checked.ok:
		status.text=checked.error;generated={};_set_landing_available(false);place_button.disabled=true;save_button.disabled=true;foundation_preview_button.disabled=true;foundation_place_button.disabled=true;return
	preview.texture=MeshPreview.render(checked.resolved,{},int(generated.template.facing),360)
	place_button.disabled=false;save_button.disabled=false;foundation_preview_button.disabled=false;foundation_place_button.disabled=false
	_set_landing_available(form.selected==0 and (bool(field.paired_entrance.value) or bool(field.profile_gable.value)) and materials.has_all(["entry_low","entry_high"]))
	status.text="%d native-sized authored faces. Separate roof, walls and facade panels; reference-only materials. Preview is not multiplayer qualification."%generated.faces
func _set_landing_available(available:bool)->void:
	if foundation_landing!=null:foundation_landing.disabled=not available

func _foundation(apply:bool)->void:
	if not generated.get("ok",false):return
	var landing:Array[Vector2i]=[]
	if not foundation_landing.disabled and foundation_landing.button_pressed:
		var center:=float(field.depth.value)*0.5
		for y in range(floori(center-1),ceili(center+1)):landing.append(Vector2i(int(field.width.value),y))
	foundation_requested.emit(generated.template.duplicate(true),foundation_auto.button_pressed,int(foundation_height.value),apply,landing)

func _place()->void:
	if generated.get("ok",false):place_requested.emit(generated.template.duplicate(true))
func _save()->void:
	if not generated.get("ok",false):return
	save_dialog.current_dir=folder;save_dialog.current_file="Original construction.bof3object.json";save_dialog.popup_centered_ratio(0.8)
func _save_to(path:String)->void:
	if not generated.get("ok",false):return
	var result:=Doc.save(generated.template,media,path)
	if not result.ok:status.text=result.error;return
	template_saved.emit(path);status.text="Saved reusable original construction object (no game asset data)."
