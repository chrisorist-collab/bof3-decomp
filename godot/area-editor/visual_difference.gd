extends Control
## Read-only matched-camera visual benchmark. Both images use the map editor's
## actual scene renderer; neither source geometry nor pixels are written back.
const Grid:=preload("res://map_grid.gd")
const Codec:=preload("res://area_codec.gd")
const Program:=preload("res://area_program.gd")
const SIZE:=Vector2i(520,420)
const PIN:=Vector2(260,332)
var media:=""
var draft:Dictionary={}
var original:Dictionary={}
var source_id:OptionButton
var controls:Dictionary={}
var yaw:OptionButton
var surroundings:CheckBox
var mode:OptionButton
var views:Array[TextureRect]=[]
var headers:Array[Label]=[]
var status:Label
var capture_button:Button
var viewports:Array[SubViewport]=[]
var grids:Array[Control]=[]
var images:Array[Image]=[]
var stats:Dictionary={}
var capturing:=false
var focus:Dictionary={}
var isolate:CheckButton
var source_regions:LineEdit
var source_extra_scene:LineEdit
var draft_group:OptionButton
var draft_regions:LineEdit
var draft_extra_scene:LineEdit
var exclude_underlays:CheckButton
var scene_only:CheckButton
var terrain_only:CheckButton
var isolated_stats:Dictionary={}

func _ready()->void:
	var v:=VBoxContainer.new();v.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);add_child(v)
	var help:=Label.new();help.text="Align the same ground landmark on each map. Both views use the same cell scale and yaw. Difference is diagnostic, not a parity score (surroundings and materials can differ).";help.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;v.add_child(help)
	var options:=HFlowContainer.new();v.add_child(options)
	source_id=OptionButton.new();for i in 200:source_id.add_item("AREA%03d"%i,i)
	options.add_child(source_id);source_id.item_selected.connect(func(_v):_load_original())
	for row in [["sx","Source X",0,249,0,0.25],["sy","Y",0,249,0,0.25],["sz","Base Z",-128,127,0,0.25],["dx","Draft X",0,249,0,0.25],["dy","Y",0,249,0,0.25],["dz","Base Z",-128,127,0,0.25],["scale","Pixels/cell",16,96,48,1]]:
		var label:=Label.new();label.text=row[1];options.add_child(label)
		var spin:=SpinBox.new();spin.min_value=row[2];spin.max_value=row[3];spin.value=row[4];spin.step=row[5];options.add_child(spin);controls[row[0]]=spin;spin.value_changed.connect(func(_v):_stale())
	yaw=OptionButton.new();for i in 4:yaw.add_item("Yaw %d"%(i*90),i)
	options.add_child(yaw);yaw.item_selected.connect(func(_v):_stale())
	surroundings=CheckBox.new();surroundings.text="Plants / billboards";options.add_child(surroundings);surroundings.toggled.connect(func(_v):_stale())
	var isolate_row:=HBoxContainer.new();v.add_child(isolate_row)
	isolate=CheckButton.new();isolate.text="Isolate structure";isolate_row.add_child(isolate);isolate.toggled.connect(func(_v):_stale())
	source_regions=LineEdit.new();source_regions.placeholder_text="Source cells: x,y,w,h; x,y,w,h";source_regions.custom_minimum_size.x=330;isolate_row.add_child(source_regions);source_regions.text_changed.connect(func(_v):_stale())
	source_extra_scene=LineEdit.new();source_extra_scene.placeholder_text="Extra scene cells (optional)";source_extra_scene.custom_minimum_size.x=205;isolate_row.add_child(source_extra_scene);source_extra_scene.text_changed.connect(func(_v):_stale())
	draft_group=OptionButton.new();isolate_row.add_child(draft_group);draft_group.item_selected.connect(func(_v):_stale())
	draft_regions=LineEdit.new();draft_regions.placeholder_text="Draft cells: x,y,w,h";draft_regions.custom_minimum_size.x=210;isolate_row.add_child(draft_regions);draft_regions.text_changed.connect(func(_v):_stale())
	var advanced:=HBoxContainer.new();v.add_child(advanced)
	draft_extra_scene=LineEdit.new();draft_extra_scene.placeholder_text="Draft extra scene cells (optional)";draft_extra_scene.custom_minimum_size.x=260;advanced.add_child(draft_extra_scene);draft_extra_scene.text_changed.connect(func(_v):_stale())
	exclude_underlays=CheckButton.new();exclude_underlays.text="Exclude below-ground underlays (deck/rail comparison)";advanced.add_child(exclude_underlays);exclude_underlays.toggled.connect(func(_v):_stale())
	scene_only=CheckButton.new();scene_only.text="Scene faces only";advanced.add_child(scene_only);scene_only.toggled.connect(func(_v):_stale())
	terrain_only=CheckButton.new();terrain_only.text="Terrain faces only";advanced.add_child(terrain_only);terrain_only.toggled.connect(func(on):if on:scene_only.button_pressed=false;_stale());scene_only.toggled.connect(func(on):if on:terrain_only.button_pressed=false)
	var modes:=HBoxContainer.new();v.add_child(modes)
	mode=OptionButton.new();mode.add_item("Side by side");mode.add_item("Absolute difference");mode.add_item("50% overlay");modes.add_child(mode);mode.item_selected.connect(func(_i):_show_images())
	var anim_label:=Label.new();anim_label.text="Animation tick";modes.add_child(anim_label)
	var tick:=SpinBox.new();tick.min_value=0;tick.max_value=65535;tick.step=1;tick.value=0;modes.add_child(tick);controls["tick"]=tick;tick.value_changed.connect(func(_v):_stale())
	capture_button=Button.new();capture_button.text="Capture aligned views";capture_button.pressed.connect(capture);modes.add_child(capture_button)
	status=Label.new();status.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;status.size_flags_horizontal=Control.SIZE_EXPAND_FILL;modes.add_child(status)
	var focus_row:=HBoxContainer.new();v.add_child(focus_row)
	var focus_label:=Label.new();focus_label.text="Focus rectangle (image pixels):";focus_row.add_child(focus_label)
	for spec in [["x",0,519,0],["y",0,419,0],["w",1,520,520],["h",1,420,420]]:
		var label:=Label.new();label.text=spec[0].to_upper();focus_row.add_child(label)
		var spin:=SpinBox.new();spin.min_value=spec[1];spin.max_value=spec[2];spin.value=spec[3];focus_row.add_child(spin);focus[spec[0]]=spin
	var focus_button:=Button.new();focus_button.text="Apply focus";focus_button.pressed.connect(_show_images);focus_row.add_child(focus_button)
	var reset:=Button.new();reset.text="Whole view";reset.pressed.connect(func():focus.x.value=0;focus.y.value=0;focus.w.value=SIZE.x;focus.h.value=SIZE.y;_show_images());focus_row.add_child(reset)
	var row:=HBoxContainer.new();row.size_flags_vertical=Control.SIZE_EXPAND_FILL;v.add_child(row)
	for i in 2:
		var pane:=VBoxContainer.new();pane.size_flags_horizontal=Control.SIZE_EXPAND_FILL;row.add_child(pane)
		var label:=Label.new();label.text="Original reference" if i==0 else "Current draft";pane.add_child(label);headers.append(label)
		var pic:=TextureRect.new();pic.custom_minimum_size=Vector2(430,360);pic.size_flags_vertical=Control.SIZE_EXPAND_FILL;pic.expand_mode=TextureRect.EXPAND_IGNORE_SIZE;pic.stretch_mode=TextureRect.STRETCH_KEEP_ASPECT_CENTERED;pic.texture_filter=CanvasItem.TEXTURE_FILTER_NEAREST;pane.add_child(pic);views.append(pic)
		var vp:=SubViewport.new();vp.size=SIZE;vp.render_target_update_mode=SubViewport.UPDATE_DISABLED;add_child(vp);viewports.append(vp)
		var grid:=Grid.new();grid.size=Vector2(SIZE);grid.mouse_filter=Control.MOUSE_FILTER_IGNORE;grid.set_process(false);vp.add_child(grid);grids.append(grid)
	status.text="Choose the original and draft landmark coordinates."

func setup(media_root:String,display:Dictionary,area:int,source_anchor:Vector3,draft_anchor:Vector3,quarter:int)->void:
	media=media_root;draft=display.duplicate(true)
	draft_group.clear()
	for i in draft.get("construction_groups",[]).size():
		var group:Dictionary=draft.construction_groups[i];draft_group.add_item("Draft object %d at %s"%[i+1,str(group.anchor)],i)
	draft_group.add_item("Draft terrain cells",9999);draft_group.select(0)
	source_id.select(clampi(area,0,199));_load_original()
	for k in ["sx","sy","sz","dx","dy","dz"]:
		controls[k].value={"sx":source_anchor.x,"sy":source_anchor.y,"sz":source_anchor.z,"dx":draft_anchor.x,"dy":draft_anchor.y,"dz":draft_anchor.z}[k]
	yaw.select(posmod(quarter,4));images.clear();views[0].texture=null;views[1].texture=null
	status.text="Capture when the reference and draft ground landmarks match."

func _load_original()->void:
	original=Codec.read_original(media,source_id.get_selected_id()) if not media.is_empty() else {}
	if not original.get("ok",false):
		status.text=original.get("error","Original media unavailable.");return
	original.program=Program.inspect(original)
	_stale()

func _stale()->void:
	if status!=null:status.text="Camera or source changed. Capture aligned views again."

func _configure(g:Control,src:Dictionary)->void:
	g.comparison_clean=true;g.isometric=true;g.orbit_quarter=yaw.selected
	g.show_flat_masks=false;g.show_actor_refs=false;g.show_spawn_candidates=false;g.show_camera_bounds=false;g.show_collision=false;g.show_zones=false
	g.show_vegetation=surroundings.button_pressed and not terrain_only.button_pressed;g.show_billboards=surroundings.button_pressed and not terrain_only.button_pressed;g.show_parts=not terrain_only.button_pressed;g.show_walls=true;g.show_art=true
	g.display(src);g.set_process(false);g.preview_tick=int(controls.tick.value)
	# display() may defer its initial fit. Capture applies alignment after
	# that fit, in exactly the same viewport and projection on both sides.

func capture()->void:
	if capturing:return
	if DisplayServer.get_name()=="headless":status.text="Visual capture requires the rendered editor.";return
	if not original.get("ok",false) or not draft.get("ok",false):status.text="A valid original and draft are required.";return
	var a:=Vector3(controls.sx.value,controls.sy.value,controls.sz.value);var b:=Vector3(controls.dx.value,controls.dy.value,controls.dz.value)
	if a.x>original.width or a.y>original.height or b.x>draft.width or b.y>draft.height:status.text="A landmark is outside its map.";return
	var cells:Dictionary={};var extra_scene:Dictionary={};var draft_cells:Dictionary={};var draft_extra:Dictionary={}
	if isolate.button_pressed:
		cells=parse_regions(source_regions.text,Vector2i(original.width,original.height))
		if cells.is_empty() or draft_group.item_count==0:status.text="Select valid source cell rectangles and an authored draft group.";return
		if draft_group.get_selected_id()==9999:
			draft_cells=parse_regions(draft_regions.text,Vector2i(draft.width,draft.height))
			if draft_cells.is_empty():status.text="Choose valid draft terrain rectangles.";return
			if not draft_extra_scene.text.strip_edges().is_empty():
				draft_extra=parse_regions(draft_extra_scene.text,Vector2i(draft.width,draft.height))
				if draft_extra.is_empty():status.text="Extra draft scene cells must be valid rectangles.";return
		if not source_extra_scene.text.strip_edges().is_empty():
			extra_scene=parse_regions(source_extra_scene.text,Vector2i(original.width,original.height))
			if extra_scene.is_empty():status.text="Extra scene cells must be valid source rectangles.";return
	capturing=true;capture_button.disabled=true
	_configure(grids[0],original);_configure(grids[1],draft)
	for i in 2:
		viewports[i].transparent_bg=isolate.button_pressed
		grids[i].comparison_isolation=(i+1) if isolate.button_pressed else 0
		grids[i].comparison_cells=cells
		grids[i].comparison_scene_cells=extra_scene
		grids[i].comparison_group=draft_group.selected
		grids[i].comparison_exclude_underlays=exclude_underlays.button_pressed
		grids[i].comparison_scene_only=scene_only.button_pressed
		grids[i].comparison_terrain_only=terrain_only.button_pressed
		if i==1 and isolate.button_pressed and draft_group.get_selected_id()==9999:
			grids[i].comparison_isolation=1;grids[i].comparison_cells=draft_cells;grids[i].comparison_scene_cells=draft_extra
	await get_tree().process_frame;await get_tree().process_frame
	for i in 2:
		var g:Control=grids[i];var p:Vector3=a if i==0 else b
		g.zoom=float(controls.scale.value)/g.cell_size;g.origin=Vector2.ZERO
		g.origin=PIN-g._iso_point(p.x,p.y,p.z);g.construction_render_cache.clear();g.queue_redraw()
		viewports[i].render_target_update_mode=SubViewport.UPDATE_ONCE
	await RenderingServer.frame_post_draw
	images.clear()
	for vp in viewports:images.append(vp.get_texture().get_image())
	stats=difference(images[0],images[1]);isolated_stats=structure_delta(images[0],images[1]) if isolate.button_pressed else {};_show_images()
	capturing=false;capture_button.disabled=false

static func parse_regions(value:String,dims:Vector2i)->Dictionary:
	var cells:Dictionary={}
	for region in value.split(";",false):
		var fields:=region.split(",")
		if fields.size()!=4 or not Array(fields).all(func(v):return str(v).strip_edges().is_valid_int()):return {}
		var r:=Rect2i(int(fields[0]),int(fields[1]),int(fields[2]),int(fields[3]))
		if not r.has_area() or not Rect2i(Vector2i.ZERO,dims).encloses(r):return {}
		for y in range(r.position.y,r.end.y):
			for x in range(r.position.x,r.end.x):cells[Vector2i(x,y)]=true
	return cells

## Compare actual alpha coverage, not a hand-drawn or draft-only mask.
## Color error is measured on the intersection; silhouette mismatch is
## reported independently, so background pixels cannot inflate accuracy.
static func structure_delta(a:Image,b:Image)->Dictionary:
	if a.get_size()!=b.get_size() or a.is_empty():return {}
	var both:=0;var either:=0;var exact:=0;var sum:=0.0
	for y in a.get_height():
		for x in a.get_width():
			var ca:=a.get_pixel(x,y);var cb:=b.get_pixel(x,y)
			if ca.a<0.5 and cb.a<0.5:continue
			either+=1
			if ca.a<0.5 or cb.a<0.5:continue
			both+=1
			var d:=(absf(ca.r-cb.r)+absf(ca.g-cb.g)+absf(ca.b-cb.b))/3.0
			sum+=d
			if d<0.001:exact+=1
	return {"silhouette_iou":float(both)/maxi(1,either),"overlap_rgb":sum/maxi(1,both),"exact_overlap":float(exact)/maxi(1,both),"union_pixels":either,"shared_pixels":both}

static func difference(a:Image,b:Image)->Dictionary:
	if a.get_size()!=b.get_size() or a.is_empty():return {}
	var dims:=a.get_size();var heat:=Image.create_empty(dims.x,dims.y,false,Image.FORMAT_RGB8);var overlay:=Image.create_empty(dims.x,dims.y,false,Image.FORMAT_RGB8)
	var sum:=0.0;var changed:=0
	for y in dims.y:
		for x in dims.x:
			var ca:=a.get_pixel(x,y);var cb:=b.get_pixel(x,y)
			var d:=(absf(ca.r-cb.r)+absf(ca.g-cb.g)+absf(ca.b-cb.b))/3.0
			sum+=d
			if d>0.12:changed+=1
			heat.set_pixel(x,y,Color(clampf(d*2.6,0,1),clampf(d*1.1,0,1),clampf(d*0.30,0,1)))
			overlay.set_pixel(x,y,ca.lerp(cb,0.5))
	return {"heat":heat,"overlay":overlay,"mae":sum/(dims.x*dims.y),"changed_fraction":float(changed)/(dims.x*dims.y)}

static func region_delta(a:Image,b:Image,region:Rect2i)->Dictionary:
	if a.get_size()!=b.get_size() or a.is_empty():return {}
	var r:=region.intersection(Rect2i(Vector2i.ZERO,a.get_size()))
	if not r.has_area():return {}
	var sum:=0.0;var changed:=0
	for y in range(r.position.y,r.end.y):
		for x in range(r.position.x,r.end.x):
			var ca:=a.get_pixel(x,y);var cb:=b.get_pixel(x,y)
			var d:=(absf(ca.r-cb.r)+absf(ca.g-cb.g)+absf(ca.b-cb.b))/3.0
			sum+=d
			if d>0.12:changed+=1
	var n:=r.size.x*r.size.y
	return {"mae":sum/n,"changed_fraction":float(changed)/n,"rect":r}

func _focus_image(image:Image,r:Rect2i)->Image:
	if r==Rect2i(Vector2i.ZERO,SIZE):return image
	var copy:=image.duplicate();var tint:=Color("#66e8ec")
	copy.fill_rect(Rect2i(r.position,Vector2i(r.size.x,1)),tint);copy.fill_rect(Rect2i(Vector2i(r.position.x,r.end.y-1),Vector2i(r.size.x,1)),tint)
	copy.fill_rect(Rect2i(r.position,Vector2i(1,r.size.y)),tint);copy.fill_rect(Rect2i(Vector2i(r.end.x-1,r.position.y),Vector2i(1,r.size.y)),tint)
	return copy

func _show_images()->void:
	if images.size()!=2 or stats.is_empty():return
	var selected_region:=Rect2i(int(focus.x.value),int(focus.y.value),int(focus.w.value),int(focus.h.value)).intersection(Rect2i(Vector2i.ZERO,SIZE))
	var focused:=region_delta(images[0],images[1],selected_region)
	views[0].texture=ImageTexture.create_from_image(_focus_image(images[0],selected_region))
	headers[0].text="Original reference"
	var image:Image=images[1]
	match mode.selected:
		1:image=stats.heat;headers[1].text="Difference (black = equal; warm = different)"
		2:image=stats.overlay;headers[1].text="50% original / draft overlay"
		_:headers[1].text="Current draft"
	views[1].texture=ImageTexture.create_from_image(_focus_image(image,selected_region))
	status.text="Whole-view RGB difference %.1f%% | Focus %.1f%% (%.1f%% pixels above threshold). Diagnostic only."%[stats.mae*100,focused.mae*100,focused.changed_fraction*100]
	if not isolated_stats.is_empty():status.text="Isolated silhouette overlap %.2f%% | Shared-pixel RGB difference %.2f%% | Equal shared pixels %.2f%%. Diagnostic only."%[isolated_stats.silhouette_iou*100,isolated_stats.overlap_rgb*100,isolated_stats.exact_overlap*100]
