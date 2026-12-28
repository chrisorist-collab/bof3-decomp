extends Control
const Codec := preload("res://area_codec.gd")
const Grid := preload("res://map_grid.gd")
const Program:=preload("res://area_program.gd")
const Playtest:=preload("res://playtest.gd")
const Preferences:=preload("res://editor_preferences.gd")
const Recovery:=preload("res://editor_recovery.gd")
const RegionClipboard:=preload("res://region_clipboard.gd")
const Prefab:=preload("res://construction_prefab.gd")
const CompositeLibrary:=preload("res://composite_library.gd")
const Autotile:=preload("res://terrain_autotile.gd")
const Sculpt:=preload("res://terrain_sculpt.gd")
const SmartGround:=preload("res://native_ground_palette.gd")
const Workbench:=preload("res://construction_workbench.gd")
const CrossPairs:=preload("res://cross_blend_pairs.gd")
var preferences:=Preferences.new()
var region_clipboard:Dictionary={}
var region_move:Dictionary={}
var prefab_window:Window
var prefab_list:ItemList
var prefab_name:LineEdit
var prefab_hint:Label
var prefab_search:LineEdit
var prefab_current:Dictionary={}
var prefab_current_path:=""
var prefab_current_modified:=0
var prefab_palette_files:PackedStringArray=[]
var prefab_save_dialog:FileDialog
var prefab_open_dialog:FileDialog
var prefab_place_button:Button
var prefab_preview:Grid
var prefab_preview_key:=""
var prefab_stamp_button:Button
var prefab_align:CheckBox
var prefab_z:SpinBox
var prefab_hover_cell:=Vector2i(-1,-1)
var prefab_hover_timer:Timer
var prefab_hover_result:Dictionary={}
var prefab_orientation:OptionButton
var prefab_fixed_ground:CheckBox
var prefab_oriented:Dictionary={}
var prefab_rotation_error:=""
var reverse_window:Window
var reverse_hint:Label
var reverse_all:CheckBox
var reverse_mode:OptionButton
var reverse_seed:=-1
var reverse_donor:Dictionary={}
var reverse_style:Dictionary={}
var last_recovery:Dictionary={}
var recovery_digest:=""
var recovery_due:=0
var recent_window:Window
var recent_list:ItemList
var recovery_list:ItemList
var composite_library:Array[Dictionary]=[]
var native_composite_library:Array[Dictionary]=[]
var native_mesh_library:Array[Dictionary]=[]
var native_mesh_loaded:=false
var composite_skipped:=0
var composite_folder:FileDialog
var place_selected_button:Button
var composite_builder_button:Button
var composite_folder_button:Button
var playtest:=Playtest.new()
var playtest_busy:=false
var mod_stack_window:Window
var native_view:Window
var native_status:Label
var native_screens:Array[TextureRect]=[]
var native_poll_at:=0
var native_location:=""
var native_bytes:Array[PackedByteArray]=[PackedByteArray(),PackedByteArray()]
var media_root:=""
var source:Dictionary={}
var document:Dictionary={}
var auto_shade_enabled:=OS.get_environment("BOF3_EDITOR_AUTO_SHADE")!="0"
var auto_shade_toggle:CheckButton
var object_shade:=preload("res://object_autotile_shade.gd").new()
var auto_shade_result:Dictionary={}
var sculpt_texture:=preload("res://sculpt_texture.gd").new()
var terrain_intent:=preload("res://native_ground_intent.gd").new()
var sculpt_auto_toggle:CheckButton
var sculpt_coherent_toggle:CheckButton
var native_grade_toggle:CheckButton
var terrain_tool_help:Label
var native_grade_snap:=preload("res://native_grade_snap.gd").new()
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
var scene_choice:OptionButton
var scene_toggle:Button
var original_scene:Array=[]
var original_scene_sha:=""
var brush_radius:SpinBox
var region_mode:OptionButton
var weld_corners:CheckButton
var region_anchor:=Vector2i(-1,-1)
var terrace_dialog:ConfirmationDialog
var terrace_height:SpinBox
var terrace_void:SpinBox
var wall_pick:Dictionary={}
var wall_side:=1
var clipboard_corners:Array=[]
var actor_dialog:Window
var actor_list:ItemList
var actor_status:Label
var actor_inputs:Array[SpinBox]=[]
var actor_rows:Array[Dictionary]=[]
var actor_selected:=-1
var exit_dialog:Window
var exit_list:ItemList
var exit_status:Label
var exit_target:OptionButton
var exit_inputs:Array[SpinBox]=[]
var exit_facing:OptionButton
var exit_preview:Grid
var exit_rows:Array[Dictionary]=[]
var exit_selected:=-1
var exit_apply:Button
var asset_dock:VBoxContainer
var asset_search:LineEdit
var asset_category:OptionButton
var floor_transform:OptionButton
var stroke_orientation:=-1
var asset_inventory:Array[Dictionary]=[]
var minimap:Control
var composite:Window
var composite_builder:Control
var placements_list:OptionButton
var asset_area:OptionButton
var palette_target_identity:=""
var asset_list:ItemList
var fixture_palette:Node
var asset_status:Label
var saved_swatches:MenuButton
var cross_blend_window:Window
var cross_blend_labels:Array[Label]=[]
var cross_blend_choices:Array[Dictionary]=[{},{}]
var cross_blend_status:Label
var cross_blend_region:CheckButton
var cross_blend_live:CheckButton
var cross_blend_live_enabled:=false
var cross_pair_bank:Array[Dictionary]=[]
var cross_pair_select:OptionButton
var cross_pair_toggle:Button
var cross_blend_junctions:Dictionary={}
var cross_blend_junction_doc:Dictionary={}

var remove_swatches:PopupMenu
const SwatchFavorites:=preload("res://swatch_favorites.gd")
var asset_source:Dictionary={}
var asset_decoder:Grid.NativeTiles
var layer_panel:VBoxContainer
var preview_flag:OptionButton
var preview_flag_active:CheckButton
var flag_sync:=false
var tool_selector:OptionButton
var elevation_options:HBoxContainer
var elevation_label:Label
var elevation_value:SpinBox
var fence_window:Window
var fence_path:LineEdit
var fence_capture:CheckButton
var fence_style:OptionButton
var fence_gap_start:SpinBox
var fence_gap_length:SpinBox
var fence_hint:Label
var fence_donor:Dictionary={}
var fence_styles:Array=[]
var cascade_window:Window
var cascade_course:LineEdit
var cascade_grades:OptionButton
var cascade_upper:SpinBox
var cascade_hint:Label
var cascade_donor:Dictionary={}
var cascade_style:Dictionary={}
var cascade_family:=-1
var hedge_window:Window
var hedge_hint:Label
var hedge_path:LineEdit
var hedge_capture:CheckButton
var hedge_width:SpinBox
var hedge_gap_start:SpinBox
var hedge_gap_length:SpinBox
var hedge_donor:Dictionary={}
var hedge_style:Dictionary={}
var hedge_family:int=-1
var hedge_kind:String="hedge"
var stone_platform_window:Window
var stone_platform_hint:Label
var stone_platform_fields:Dictionary={}
var stone_platform_style:Dictionary={}
var stone_platform_donor:Dictionary={}
var stone_platform_family:int=-1
var castle_roof_window:Window
var castle_roof_hint:Label
var castle_roof_length:SpinBox
var castle_roof_pairs:SpinBox
var castle_roof_direction:OptionButton
var castle_roof_bays:SpinBox
var castle_roof_spacing:SpinBox
var castle_roof_east:Dictionary={}
var castle_roof_joined:Dictionary={}
var castle_roof_south_length:SpinBox
var castle_roof_north:Dictionary={}
var castle_roof_style:Dictionary={}
var castle_roof_donor:Dictionary={}
var castle_roof_family:int=-1
var stone_platform_direction:OptionButton
var stone_platform_rails:CheckButton
var stone_platform_paved:CheckButton
var timber_window:Window
var timber_hint:Label
var timber_fields:Dictionary={}
var timber_mode:OptionButton
var timber_side:OptionButton
var timber_height:OptionButton
var timber_donor:Dictionary={}
var timber_family:int=-1
var timber_style:Dictionary={}
var timber_ramp_style:Dictionary={}
var tree_shade_window:Window
var tree_shade_hint:Label
var tree_shade_all:CheckButton
var tree_shade_style:Dictionary={}
var contact_shade_window:Window
var contact_shade_hint:Label
var contact_shade_all:CheckButton
var contact_shade_style:Dictionary={}
var grove_window:Window
var grove_hint:Label
var grove_fields:Dictionary={}
var grove_whole:CheckButton
var grove_solid:CheckButton
var grove_balanced:CheckButton
var grove_style:Dictionary={}
var grove_donor:Dictionary={}
var workbench_window:Window
var workbench:Control
var workbench_button:Button
var spire_window:Window
var spire_hint:Label
var spire_variant:OptionButton
var spire_capture:CheckButton
var spire_list:ItemList
var spire_donor:Dictionary={}
var spire_style:Dictionary={}
var spire_placements:Array=[]
var moving_window:Window
var moving_hint:Label
var moving_choices:OptionButton
var moving_placed:OptionButton
var moving_lift:SpinBox
var moving_turn:OptionButton
var moving_phase:SpinBox
var moving_play:CheckButton
var moving_preview:Control
var moving_timer:Timer
var moving_donor:Dictionary={}
var moving_rows:Array=[]
var cabinet_window:Window
var cabinet_hint:Label
var cabinet_width:SpinBox
var cabinet_form:OptionButton
var cabinet_facing:OptionButton
var cabinet_preserve:CheckButton
var cabinet_save_dialog:FileDialog
var cabinet_donor:Dictionary={}
var cabinet_style:Dictionary={}
var furniture_window:Window
var furniture_hint:Label
var furniture_length:SpinBox
var furniture_stock:CheckButton
var furniture_seats:CheckButton
var furniture_preserve:CheckButton
var furniture_donor:Dictionary={}
var furniture_style:Dictionary={}
var cargo_window:Window
var cargo_hint:Label
var cargo_cols:SpinBox
var cargo_rows:SpinBox
var cargo_spacing:SpinBox
var cargo_pattern:OptionButton
var cargo_role:OptionButton
var cargo_solid:CheckButton
var cargo_preserve:CheckButton
var cargo_donor:Dictionary={}
var cargo_style:Dictionary={}
var warehouse_window:Window
var warehouse_hint:Label
var warehouse_width:SpinBox
var warehouse_lean:SpinBox
var warehouse_donor:Dictionary={}
var warehouse_style:Dictionary={}
var ship_window:Window
var ship_hint:Label
var ship_length:SpinBox
var ship_winch:CheckButton
var ship_winch_length:SpinBox
var ship_winch_facing:OptionButton
var ship_cabin:CheckButton
var ship_cabin_length:SpinBox
var ship_rails:CheckButton
var ship_dock:CheckButton
var ship_gangway_length:SpinBox
var ship_dock_width:SpinBox
var ship_dock_depth:SpinBox
var ship_preview_mode:=0
var ship_donor:Dictionary={}
var ship_style:Dictionary={}
var diagonal_window:Window
var diagonal_hint:Label
var diagonal_mode:OptionButton
var diagonal_length:SpinBox
var diagonal_donor:Dictionary={}
var diagonal_style:Dictionary={}
var lake_window:Window
var lake_hint:Label
var lake_capture:OptionButton
var lake_width:SpinBox
var lake_fields:Dictionary={}
var lake_donor:Dictionary={}
var lake_family:int
var terrace_window:Window
var terrace_hint:Label
var terrace_polygon:LineEdit
var terrace_route:LineEdit
var terrace_capture:OptionButton
var terrace_fields:Dictionary={}
var terrace_donor:Dictionary={}
var terrace_style:Dictionary={}

var ladder_window:Window
var ladder_hint:Label
var ladder_variant:OptionButton
var ladder_mode:OptionButton
var ladder_width:SpinBox
var ladder_donor:Dictionary={}
var ladder_learned:Dictionary={}

var desert_window:Window
var desert_hint:Label
var desert_fields:Dictionary={}
var desert_whole:CheckButton
var desert_slope:CheckButton
var desert_balanced:CheckButton
var desert_donor:Dictionary={}
var desert_style:Dictionary={}

var landscape_window:Window
var landscape_hint:Label
var landscape_fields:Dictionary={}
var landscape_list:ItemList
var landscape_capture:CheckButton
var landscape_features:Array=[]
var landscape_donor:Dictionary={}
var landscape_style:Dictionary={}

var woodland_window:Window
var woodland_path:LineEdit
var woodland_capture:CheckButton
var woodland_radius:SpinBox
var woodland_rise:SpinBox
var woodland_hint:Label
var woodland_donor:Dictionary={}
var woodland_style:Dictionary={}
var woodland_family:int=-1
var cavern_window:Window
var cavern_path:LineEdit
var cavern_capture:CheckButton
var cavern_radius:SpinBox
var cavern_cap:SpinBox
var cavern_hint:Label
var cavern_donor:Dictionary={}
var cavern_style:Dictionary={}
var cavern_family:int=-1
var railway_window:Window
var railway_hint:Label
var railway_fields:Dictionary={}
var railway_mode:OptionButton
var railway_trees:CheckButton
var railway_donor:Dictionary={}
var railway_family:int=-1
var railway_style:Dictionary={}
var room_window:Window
var room_hint:Label
var room_fields:Dictionary={}
var room_opening:OptionButton
var room_industrial_floor:OptionButton
var room_industrial_panels:CheckButton
var room_industrial_elevation:SpinBox
var room_industrial_elevation_row:HBoxContainer
var room_corridor_wall:CheckButton
var room_donor:Dictionary={}
var industrial_circuit_window:Window
var industrial_circuit_hint:Label
var industrial_circuit_style:OptionButton
var industrial_circuit_length:SpinBox
var industrial_circuit_diagonal:SpinBox
var industrial_circuit_donor:Dictionary={}
var green_line_window:Window
var green_line_hint:Label
var green_line_style:OptionButton
var green_line_rotation:OptionButton
var green_line_length:SpinBox
var green_line_depth:SpinBox
var green_line_tee:SpinBox
var green_line_donor:Dictionary={}

var industrial_guide_window:Window
var industrial_guide_hint:Label
var industrial_guide_style:OptionButton
var industrial_guide_amount:SpinBox
var industrial_guide_donor:Dictionary={}
var industrial_pipe_window:Window
var industrial_pipe_hint:Label
var industrial_pipe_kind:OptionButton
var industrial_pipe_length:SpinBox
var industrial_pipe_donor:Dictionary={}
var industrial_planter_window:Window
var industrial_planter_hint:Label
var industrial_planter_dims:Array[SpinBox]=[]
var industrial_planter_complete:CheckButton
var industrial_planter_donor:Dictionary={}
var industrial_desktop_window:Window
var industrial_desktop_hint:Label
var industrial_desktop_style:OptionButton
var industrial_desktop_dims:Array[SpinBox]=[]
var industrial_desktop_complete:CheckButton
var industrial_desktop_reflect:CheckButton
var industrial_desktop_donor:Dictionary={}
var industrial_rail_window:Window
var industrial_rail_hint:Label
var industrial_rail_dims:Array[SpinBox]=[]
var industrial_rail_complete:CheckButton
var industrial_rail_donor:Dictionary={}
var industrial_terminal_window:Window
var industrial_terminal_hint:Label
var industrial_terminal_style:OptionButton
var industrial_terminal_count:SpinBox
var industrial_terminal_gap:SpinBox
var industrial_terminal_complete:CheckButton
var industrial_terminal_donor:Dictionary={}
var industrial_bench_window:Window
var industrial_bench_hint:Label
var industrial_bench_style:OptionButton
var industrial_bench_complete:CheckButton
var industrial_bench_dims:Array[SpinBox]=[]
var industrial_bench_donor:Dictionary={}
var industrial_stair_window:Window
var industrial_stair_hint:Label
var industrial_stair_mode:OptionButton
var industrial_stair_width:SpinBox
var industrial_stair_depth:SpinBox
var industrial_stair_tail:SpinBox
var industrial_stair_donor:Dictionary={}

var industrial_machine_count:SpinBox
var industrial_machine_gap:SpinBox
var industrial_machine_lead:SpinBox
var industrial_machine_rows:VBoxContainer
var machinery_block_window:Window
var machinery_block_hint:Label
var machinery_block_width:OptionButton
var machinery_block_depth:OptionButton
var machinery_block_replace:CheckButton
var machinery_block_stack:CheckButton
var machinery_block_donor:Dictionary={}
var machinery_block_style:Dictionary={}
var machinery_block_family:=-1
var pattern_inset_window:Window
var pattern_inset_hint:Label
var pattern_inset_list:OptionButton
var pattern_inset_donor:Dictionary={}
var pattern_inset_family:=-1
var pattern_inset_rows:Array=[]
var pattern_border_window:Window
var pattern_border_hint:Label
var pattern_border_width:SpinBox
var pattern_border_height:SpinBox
var pattern_border_threshold:OptionButton
var pattern_border_replace:CheckButton
var pattern_border_donor:Dictionary={}
var pattern_border_style:Dictionary={}
var pattern_border_family:=-1
var band_window:Window
var band_hint:Label
var band_length:SpinBox
var band_donor:Dictionary={}
var band_family:=-1
var band_style:Dictionary={}
var pool_window:Window
var pool_hint:Label
var pool_fields:Dictionary={}
var pool_donor:Dictionary={}
var water_window:Window
var water_path:LineEdit
var water_capture:CheckButton
var water_radius:SpinBox
var water_hint:Label
var water_donor:Dictionary={}
var water_family:=-1
var bridge_window:Window
var bridge_length:SpinBox
var bridge_length_label:Label
var bridge_kind:OptionButton
var bridge_facing:OptionButton
var bridge_elbow:Dictionary={}
var bridge_dock_depth:SpinBox
var bridge_dock_margin:SpinBox
var bridge_hint:Label
var bridge_style:Dictionary={}
var bridge_donor:Dictionary={}
var stair_window:Window
var stair_designer:Control
var light_options:HBoxContainer
var light_toggle:CheckButton
var relief_texture_toggle:CheckButton
var relief_approximate_toggle:CheckButton
var stroke_relief_approximate:=false
var stroke_relief_texture:=false
var stroke_natural_detail:=true
var natural_detail_toggle:CheckButton
var light_levels:HBoxContainer
var light_inner:SpinBox
var light_outer:SpinBox
var light_centers:Dictionary={}
var stroke_light:=false
var stroke_light_radius:=0
var stroke_light_inner:=100.0
var stroke_light_outer:=0.0
var elevation_start:=Vector2i(-1,-1)
var elevation_end:=Vector2i(-1,-1)
var ui_scale:OptionButton
var paint_radius:SpinBox
var object_options:HBoxContainer
var object_axis:OptionButton
var object_height:SpinBox
var plant_solid:CheckBox
var stroke_template:Dictionary={}
var stroke_points:Dictionary={}
var paint_known:Dictionary={}
var paint_known_sha:=""
var stroke_tile:=-1
var stroke_donor:Dictionary={}
var stroke_offset:=-1
var stroke_texture:Texture2D
var stroke_cancelled:=false
var autotile:Autotile
var auto_ground:=-1
var auto_path:=-1
var auto_source_sha:=""
var auto_status:Label
var auto_buttons:HBoxContainer
var smart_ground:SmartGround
var smart_family:=-1
var auto_rules:Window
var auto_rule_buttons:Array[Button]=[]
var auto_plan:Dictionary={}
var stroke_preview_key:Array=[]
var blank_dialog:Window
var blank_destination:OptionButton
var blank_x:SpinBox
var blank_y:SpinBox
var blank_facing:SpinBox
var blank_gate_side:OptionButton
var blank_gate_code:OptionButton
var blank_gate_height:SpinBox
var blank_gate_span:SpinBox
var blank_gate_relief:CheckBox
var reference_gate:Dictionary={}
var reference_corners:Dictionary={}
var corner_dialog:ConfirmationDialog
var relief_inputs:Array[SpinBox]=[]
var corner_collision:OptionButton
var corner_steps:CheckBox
var corner_hint:Label
var command_menus:Dictionary={}
var difference_window:Window
var difference_view:Control
var construction_window:Window
var construction_designer:Control
var base_height_dialog:ConfirmationDialog
var base_height_input:SpinBox
var camera_window:Window
var camera_inputs:Array[SpinBox]=[]
var camera_status:Label
var resize_window:Window
var resize_choices:OptionButton
var resize_x:SpinBox
var resize_y:SpinBox
var resize_label:Label
var blank_spawn_button:Button
var blank_exit_button:Button
var blank_remove_exit_button:Button
var zone_window:Window
var zone_default:SpinBox
var zone_music:OptionButton
var zone_list:ItemList
var zone_bounds:Array[SpinBox]=[]
var zone_rate:SpinBox
var zone_status:Label
var sign_window:Window
var sign_list:ItemList
var sign_x:SpinBox
var sign_y:SpinBox
var sign_text:TextEdit
var sign_status:Label
var sign_condition:OptionButton
var sign_flag_row:SpinBox
var sign_flag_bit:SpinBox


# Read-only source reference for rebuilding a selected map by authoring,
# not importing its map bundle or silently copying native geometry.
var blank_actor_dialog:Window
var blank_actor_area:OptionButton
var blank_actor_library:ItemList
var blank_actor_placed:ItemList
var blank_actor_info:Label
var blank_actor_x:SpinBox
var blank_actor_y:SpinBox
var blank_actor_library_rows:Array[Dictionary]=[]
var blank_actor_selected:=-1
var blank_actor_library_selected:=-1
var reference_window:Window
var reference_grid:Grid
var reference_area:OptionButton
var reference_info:Label
var reference_freeze:CheckButton
var reference_tick:SpinBox
var reference_summary:Label
var reference_fidelity_toggle:CheckBox
var reference_fidelity_result:Dictionary={}
const ReferenceFidelity:=preload("res://reference_fidelity.gd")
var reference_source:Dictionary={}
var reference_cell:=Vector2i(-1,-1)
var reference_inventory:Dictionary={}
var reference_pattern_w:SpinBox
var reference_pattern_h:SpinBox
var pattern_source:Dictionary={}
var pattern_offsets:Array[int]=[]
var pattern_size:=Vector2i.ZERO
var pattern_origin:=Vector2i(-1,-1)
var pattern_decoder:Grid.NativeTiles
var stamp_source:Dictionary={}
var stamp_offsets:Dictionary={}
var stamp_size:=Vector2i.ZERO
var stamp_decoder:Grid.NativeTiles
var stamp_textures:Dictionary={}
var relief_stamp_source:Dictionary={}
var relief_stamp_region:=Rect2i()
var relief_stamp_offsets:Array[Vector2i]=[]
var relief_stamp_height:SpinBox
var relief_stamp_collision:CheckBox
var relief_stamp_walls:CheckBox
var relief_stamp_steps:CheckBox
var relief_stamp_width:CheckBox
var walk_stamp_source:Dictionary={}
var walk_stamp_region:=Rect2i()
var walk_stamp_counter:=false
var walk_stamp_offsets:Array[Vector2i]=[]
var boundary_stamp_offsets:Array[Vector2i]=[]
var scene_stamp_catalog:Array[Dictionary]=[]
var scene_stamp_sha:=""
var scene_stamp_entries:Array[Dictionary]=[]
var scene_stamp_checks:Dictionary={}
var scene_stamp_conditions:CheckBox

func _show_visual_difference()->void:
	if media_root.is_empty() or not grid.source.get("ok",false):status.text="Open a draft and select original media first.";return
	if difference_window==null:
		difference_window=Window.new();difference_window.title="Matched camera visual difference";difference_window.size=Vector2i(1180,680);add_child(difference_window)
		difference_window.close_requested.connect(difference_window.hide)
		difference_view=preload("res://visual_difference.gd").new();difference_view.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);difference_window.add_child(difference_view)
	var ref_area:int=int(reference_source.get("area",asset_source.get("area",0)))
	var a:=reference_cell if reference_cell.x>=0 else Vector2i(0,0)
	var b:=selector if selector.x>=0 else Vector2i(0,0)
	var az:=0.0;var bz:=0.0
	if reference_source.get("ok",false) and a.x>=0 and a.y>=0 and a.x<reference_source.width and a.y<reference_source.height:az=float(Codec.cell(reference_source,a.x,a.y).corners[0])
	if b.x>=0 and b.y>=0 and b.x<grid.source.width and b.y<grid.source.height:bz=float(Codec.cell(grid.source,b.x,b.y).corners[0])
	difference_view.setup(media_root,_shade_display_source(),ref_area,Vector3(a.x,a.y,az),Vector3(b.x,b.y,bz),grid.orbit_quarter)
	difference_window.popup_centered()

func _show_reference()->void:
	if media_root.is_empty():status.text="Select original disc media first.";return
	if reference_window==null:
		reference_window=Window.new()
		reference_window.title="Read-only original AREA reference"
		reference_window.size=Vector2i(1120,780)
		reference_window.close_requested.connect(reference_window.hide)
		add_child(reference_window)
		var box:=VBoxContainer.new()
		box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);reference_window.add_child(box)
		var bar:=HFlowContainer.new();box.add_child(bar)
		reference_area=OptionButton.new()
		for id in 200:reference_area.add_item("AREA%03d"%id,id)
		bar.add_child(reference_area)
		reference_area.item_selected.connect(_load_reference_area)
		_button(bar,"Top / Iso",func():reference_grid.toggle_projection())
		_button(bar,"Rotate L",func():reference_grid.rotate_view(-1))
		_button(bar,"Rotate R",func():reference_grid.rotate_view(1))
		_button(bar,"Collision",func():reference_grid.show_collision=not reference_grid.show_collision;reference_grid.queue_redraw())
		_button(bar,"Flat masks",func():reference_grid.show_flat_masks=not reference_grid.show_flat_masks;reference_grid.queue_redraw())
		_button(bar,"Fit",func():reference_grid.fit_map())
		reference_freeze=CheckButton.new();reference_freeze.text="Freeze animation";bar.add_child(reference_freeze)
		reference_tick=SpinBox.new();reference_tick.min_value=0;reference_tick.max_value=65535;reference_tick.step=1;reference_tick.editable=false;reference_tick.tooltip_text="Native frame tick for deterministic source animation inspection.";bar.add_child(reference_tick)
		reference_freeze.toggled.connect(func(_on):_set_reference_clock())
		reference_tick.value_changed.connect(func(_tick):_set_reference_clock())
		_button(bar,"Compare draft",_compare_reference)
		_button(bar,"Visual difference",_show_visual_difference)
		_button(bar,"Pick exact floor",_pick_reference_floor)
		_button(bar,"South wall",func():_pick_reference_wall(1))
		_button(bar,"East wall",func():_pick_reference_wall(2))
		_button(bar,"Pick gate",_pick_reference_gate)
		_button(bar,"Restore gates in selection",_restore_source_gates)
		_button(bar,"Restore verified gates (partial)",_restore_verified_source_gates)
		var inbound_row:=HFlowContainer.new();box.add_child(inbound_row)
		_button(inbound_row,"Link selected original exit into this custom map",func():_reference_inbound(false))
		_button(inbound_row,"Remove selected inbound link",func():_reference_inbound(true))
		_button(inbound_row,"Pick terrain corners",_pick_reference_corners)
		var pattern_row:=HFlowContainer.new();box.add_child(pattern_row)
		var pl:=Label.new();pl.text="Terrain pattern / stamp (source anchor):";pattern_row.add_child(pl)
		reference_pattern_w=SpinBox.new();reference_pattern_w.min_value=1;reference_pattern_w.max_value=Codec.Blank.CUSTOM_MAX_AXIS;reference_pattern_w.value=2;pattern_row.add_child(reference_pattern_w)
		reference_pattern_h=SpinBox.new();reference_pattern_h.min_value=1;reference_pattern_h.max_value=Codec.Blank.CUSTOM_MAX_AXIS;reference_pattern_h.value=2;pattern_row.add_child(reference_pattern_h)
		_button(pattern_row,"Pick repeating pattern",_pick_reference_pattern)
		_button(pattern_row,"Pick masked terrain stamp",_pick_reference_stamp)
		var relief_row:=HFlowContainer.new();box.add_child(relief_row)
		_button(relief_row,"Pick relief / walls stamp",_pick_reference_relief_stamp)
		var height_text:=Label.new();height_text.text="Height offset";relief_row.add_child(height_text)
		relief_stamp_height=SpinBox.new();relief_stamp_height.min_value=-255;relief_stamp_height.max_value=255;relief_row.add_child(relief_stamp_height)
		relief_stamp_collision=CheckBox.new();relief_stamp_collision.text="Source open / solid";relief_stamp_collision.button_pressed=true;relief_row.add_child(relief_stamp_collision)
		relief_stamp_walls=CheckBox.new();relief_stamp_walls.text="Source wall art";relief_stamp_walls.button_pressed=true;relief_row.add_child(relief_stamp_walls)
		_button(relief_row,"Pick return rim",_pick_return_rim)
		var steps_row:=HFlowContainer.new();box.add_child(steps_row)
		relief_stamp_steps=CheckBox.new();relief_stamp_steps.text="Native steps / steep relief (custom maps)";relief_stamp_steps.tooltip_text="Open axis edges through 8 units; steep edge crossings are blocked by the native reach table. Solid corners use the signed height range.";steps_row.add_child(relief_stamp_steps)
		relief_stamp_width=CheckBox.new();relief_stamp_width.text="Keep original width restrictions";relief_stamp_width.tooltip_text="References the source's native walkable footprint restrictions. Modified geometry no longer inherits its source cell restriction.";steps_row.add_child(relief_stamp_width)
		_button(steps_row,"Clear source widths",_clear_source_widths)
		var walk_row:=HFlowContainer.new();box.add_child(walk_row)
		_button(walk_row,"Pick source traversal stamp",_pick_source_walk)
		_button(walk_row,"Pick source counter stamp",func():_pick_source_walk(true))
		_button(walk_row,"Remove selected traversal",_remove_source_walk)
		var scene_row:=HFlowContainer.new();box.add_child(scene_row)
		_button(scene_row,"Pick scenery stamp",_pick_reference_scene_stamp)
		scene_stamp_conditions=CheckBox.new();scene_stamp_conditions.text="Include source flag conditions";scene_stamp_conditions.tooltip_text="Keep native conditional scenery visibility instead of replacing flags with Always.";scene_row.add_child(scene_stamp_conditions)
		var effects_row:=HFlowContainer.new();box.add_child(effects_row)
		_button(effects_row,"Pick shading / shadows",_pick_reference_effect_stamp)
		_button(effects_row,"Pick smoke / plumes",func():_pick_reference_effect_stamp(true))
		_button(effects_row,"Remove draft effects",_remove_source_effects)
		for entry in [["Source scene","Meshes / animated"],["Source billboard","Billboards"],["Source vegetation","Plants"],["Source side","Sides"]]:
			var toggle:=CheckBox.new();toggle.text=entry[1];toggle.button_pressed=true;scene_stamp_checks[entry[0]]=toggle;scene_row.add_child(toggle)
		_button(pattern_row,"Reset phase",func():pattern_origin=Vector2i(-1,-1);reference_info.text="Pattern phase reset. Start next stroke at the desired anchor.")
		reference_grid=Grid.new();reference_grid.clip_contents=true
		reference_grid.custom_minimum_size=Vector2(340,230)
		reference_grid.size_flags_vertical=Control.SIZE_EXPAND_FILL
		reference_grid.cell_selected.connect(_select_reference_cell)
		box.add_child(reference_grid)
		reference_info=Label.new();reference_info.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(reference_info)
		reference_summary=Label.new();reference_summary.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(reference_summary)
		reference_fidelity_toggle=CheckBox.new();reference_fidelity_toggle.text="Highlight collision differences (orange: cell code; blue: width class)";box.add_child(reference_fidelity_toggle)
		reference_fidelity_toggle.toggled.connect(func(_on:bool):_refresh_reference_fidelity_marks())
		_load_reference_area(int(source.get("area",0)))
	reference_window.popup_centered()

func _load_reference_area(id:int)->void:
	reference_source=Codec.read_original(media_root,id)
	if not reference_source.ok:reference_info.text=reference_source.error;return
	reference_source.program=Program.inspect(reference_source)
	reference_inventory=Codec.Paint.inventory(reference_source)
	reference_area.select(id);reference_cell=Vector2i(-1,-1)
	reference_fidelity_result={}
	reference_grid.fidelity_marks={}
	reference_grid.display(reference_source)
	_set_reference_clock()
	reference_grid.call_deferred("fit_map")
	reference_info.text="AREA%03d | %dx%d | source-only comparison. Click a cell to inspect and pick a floor; paint on your draft separately."%[id,reference_source.width,reference_source.height]
	_compare_reference()

func _set_reference_clock()->void:
	if reference_grid==null:return
	reference_tick.editable=reference_freeze.button_pressed
	reference_grid.set_process(not reference_freeze.button_pressed)
	if reference_freeze.button_pressed:
		reference_grid.preview_tick=int(reference_tick.value)
		reference_grid.queue_redraw()
func _select_reference_cell(x:int,y:int)->void:
	reference_cell=Vector2i(x,y)
	var c:=Codec.cell(reference_source,x,y)
	if not c.ok:return
	var kinds:Array=[]
	for r:Dictionary in reference_grid.scene_by_cell.get(reference_cell,[]):kinds.append(int(r.get("op",-1)))
	var off:int=reference_source.tiles+4*int(c.tile)
	var supported:=false
	if int(c.tile)>0:
		if reference_source.area==source.get("area",-1) and int(document.get("target_area",-1))!=200:supported=bool(int(reference_inventory.get(int(c.tile),0))&1)
		elif not source.is_empty():supported=Codec.blank_floor_anchor(source,reference_source,off,int(document.get("target_area",-1))==200)>=0
	reference_info.text="AREA%03d cell %d,%d | Tile %04X | Collision %02X | Corners %s | Scene records %s | %s"%[reference_source.area,x,y,c.tile,c.code,str(c.corners),str(kinds),"Exact floor available" if supported else "No qualified exact floor brush"]
	var lift:=Codec.height_lift(reference_source,x,y)
	if lift!=0:reference_info.text+=" | Secondary height %+d"%lift
	var raw:=ReferenceFidelity.original_width(reference_source)
	var a:=ReferenceFidelity.value(reference_source,raw,reference_cell)
	var b:=ReferenceFidelity.value(grid.source,grid.source.get("editor_width_table",PackedByteArray()),reference_cell)
	if not a.is_empty():reference_info.text+=" | Source width class %s"%(_width_class_name(int(a.width)))
	if not b.is_empty():reference_info.text+=" | Draft collision %02X, width class %s"%[b.code,_width_class_name(int(b.width))]
	for r:Dictionary in reference_grid.scene_by_cell.get(reference_cell,[]):
		if int(r.op)==34:reference_info.text+=" | "+preload("res://native_rotation.gd").describe(reference_source,r)

func _pick_reference_floor()->void:
	if reference_cell.x<0:return
	var c:=Codec.cell(reference_source,reference_cell.x,reference_cell.y)
	if not c.ok or c.tile==0:reference_info.text="Choose a rendered source floor.";return
	var off:int=reference_source.tiles+4*int(c.tile)
	var supported:=false
	if reference_source.area==source.get("area",-1) and int(document.get("target_area",-1))!=200:supported=bool(int(reference_inventory.get(int(c.tile),0))&1)
	else:supported=Codec.blank_floor_anchor(source,reference_source,off,int(document.get("target_area",-1))==200)>=0
	if not supported:reference_info.text+=" | Cannot currently paint this descriptor; retain as an explicit authoring gap.";return
	asset_area.select(reference_source.area)
	asset_search.text=""
	asset_category.select(1)
	if asset_source.get("area",-1)!=reference_source.area:_load_assets(reference_source.area)
	else:_filter_assets()
	for i in asset_list.item_count:
		var ref:Dictionary=asset_list.get_item_metadata(i)
		if ref.get("category",0)==1 and int(ref.offset)==off:
			asset_list.select(i);_asset_selected(i);tool_selector.select(1);_set_canvas_tool(1)
			reference_info.text+=" | Exact floor picked. Draw onto the draft."
			return

func _pick_reference_pattern()->void:
	if reference_cell.x<0 or source.is_empty() or int(document.get("version",0))<7:
		reference_info.text="Select a reference anchor and an authored blank draft.";return
	var size:=Vector2i(int(reference_pattern_w.value),int(reference_pattern_h.value))
	if size.x>8 or size.y>8:reference_info.text="Repeating pattern is limited to 8x8; use a masked terrain stamp for larger regions.";return
	var offsets:Array[int]=[]
	for y in size.y:
		for x in size.x:
			var c:=Codec.cell(reference_source,reference_cell.x+x,reference_cell.y+y)
			if not c.ok or c.tile==0:reference_info.text="Pattern must contain rendered floors only.";return
			var off:int=reference_source.tiles+4*int(c.tile)
			var supported:=bool(int(reference_inventory.get(c.tile,0))&1) if reference_source.area==source.area and int(document.get("target_area",-1))!=200 else Codec.blank_floor_anchor(source,reference_source,off,int(document.get("target_area",-1))==200)>=0
			if not supported:reference_info.text="A pattern floor is not currently supported.";return
			offsets.append(off)
	pattern_source=reference_source.duplicate();pattern_size=size;pattern_offsets=offsets;pattern_decoder=Grid.NativeTiles.new(pattern_source);pattern_origin=Vector2i(-1,-1)
	reference_grid.region=[]
	for y in size.y:
		for x in size.x:reference_grid.region.append(reference_cell+Vector2i(x,y))
	reference_grid.queue_redraw()
	tool_selector.select(17);_set_canvas_tool(17)
	reference_info.text="Picked %dx%d source floor pattern from AREA%03d. Paint on draft; phase stays anchored to first stroke. Reset phase to realign."%[size.x,size.y,pattern_source.area]

func _pick_reference_stamp()->void:
	if reference_cell.x<0 or source.is_empty() or int(document.get("version",0))<7:
		reference_info.text="Choose an original top-left cell and open a blank draft first.";return
	var size:=Vector2i(int(reference_pattern_w.value),int(reference_pattern_h.value))
	if size.x*size.y>Codec.Blank.CUSTOM_MAX_CELLS:reference_info.text="Select at most 9,600 source cells.";return
	var patch:Dictionary={}
	var cache:Dictionary={}
	for y in size.y:
		for x in size.x:
			var pos:=reference_cell+Vector2i(x,y)
			var c:=Codec.cell(reference_source,pos.x,pos.y)
			if not c.ok:reference_info.text="Stamp rectangle extends beyond the original map.";return
			if not c.tile:continue
			var offset:int=reference_source.tiles+4*int(c.tile)
			if not cache.has(offset):
				cache[offset]=bool(int(reference_inventory.get(int(c.tile),0))&1) if reference_source.area==source.area and int(document.get("target_area",-1))!=200 else Codec.blank_floor_anchor(source,reference_source,offset,int(document.get("target_area",-1))==200)>=0
			if not cache[offset]:reference_info.text="Source stamp includes unsupported floor art; choose a smaller region.";return
			patch[Vector2i(x,y)]=offset
	if patch.is_empty():reference_info.text="Stamp has no rendered terrain.";return
	stamp_source=reference_source.duplicate();stamp_offsets=patch;stamp_size=size
	stamp_decoder=Grid.NativeTiles.new(stamp_source);stamp_textures.clear()
	reference_grid.region.clear()
	for y in size.y:
		for x in size.x:reference_grid.region.append(reference_cell+Vector2i(x,y))
	reference_grid.queue_redraw()
	tool_selector.select(18);_set_canvas_tool(18)
	reference_info.text="Picked %dx%d terrain stamp: %d referenced materials/cells, %d transparent holes. Click a draft anchor; terrain height, collision, objects and exits stay independent."%[size.x,size.y,patch.size(),size.x*size.y-patch.size()]

func _stamp_hover(pos:Vector2i)->void:
	if grid.tool_mode in [3,7,8,9,10]:_object_hover(pos);return
	if grid.tool_mode==25:_prefab_hover(pos);return
	if grid.tool_mode==22:_source_walk_hover(pos);return
	if grid.tool_mode==21:_scene_stamp_hover(pos);return
	if grid.tool_mode==20:_boundary_stamp_hover(pos);return
	if grid.tool_mode==19:_relief_stamp_hover(pos);return
	if grid.tool_mode!=18:return
	grid.paint_preview.clear();grid.floor_preview.clear();grid.paint_invalid.clear()
	if pos.x<0 or stamp_offsets.is_empty():grid.queue_redraw();return
	var size:=Codec.Blank.dimensions(document,source)
	var invalid:=false
	for delta:Vector2i in stamp_offsets:
		var target:=pos+delta
		if target.x<1 or target.y<1 or target.x>=size.x-1 or target.y>=size.y-1:
			invalid=true;continue
		var offset:int=stamp_offsets[delta]
		if not stamp_textures.has(offset):stamp_textures[offset]=stamp_decoder.floor_texture_word(stamp_source.bundle.decode_u32(offset))
		grid.floor_preview[target]=stamp_textures[offset];grid.paint_preview[target]=1
	if invalid and pos.x>=0 and pos.y>=0 and pos.x<size.x and pos.y<size.y:grid.paint_invalid[pos]=true
	grid.queue_redraw()

func _apply_reference_stamp(pos:Vector2i)->void:
	if stamp_offsets.is_empty() or int(document.get("version",0))<7:status.text="Pick a masked terrain stamp in Reference.";return
	var patch:Dictionary={}
	for delta:Vector2i in stamp_offsets:patch[pos+delta]=stamp_offsets[delta]
	var result:=Codec.paint_reference_patch(document,source,stamp_source,patch)
	if not result.ok:status.text=result.error;return
	if result.changed>0:_accept_blank(result)
	status.text="%d cells stamped from AREA%03d. Transparent holes and authored relief preserved; one undo."%[result.changed,stamp_source.area]


func _pick_reference_relief_stamp()->void:
	if reference_cell.x<0 or source.is_empty() or int(document.get("version",0))<7:
		reference_info.text="Open an authored blank draft and choose an original top-left cell.";return
	var region:=Rect2i(reference_cell,Vector2i(int(reference_pattern_w.value),int(reference_pattern_h.value)))
	var mask:=Codec.reference_relief_mask(reference_source,region)
	if not mask.ok:reference_info.text=mask.error;return
	relief_stamp_source=reference_source.duplicate()
	relief_stamp_region=region
	relief_stamp_offsets.assign(mask.offsets)
	reference_grid.region.clear()
	for delta:Vector2i in relief_stamp_offsets:reference_grid.region.append(region.position+delta)
	reference_grid.queue_redraw()
	tool_selector.select(19);_set_canvas_tool(19)
	reference_info.text="Picked %d terrain / neighboring void cells. Stamp onto matching floor footprint. Optional collision maps special native codes to blocked, never to scripts."%relief_stamp_offsets.size()

func _relief_stamp_hover(pos:Vector2i)->void:
	grid.object_preview.clear();grid.paint_invalid.clear()
	if pos.x<0 or relief_stamp_offsets.is_empty():grid.queue_redraw();return
	var size:=Codec.Blank.dimensions(document,source)
	var painted:Dictionary={}
	for row in document.blank_cells:painted[Vector2i(row.x,row.y)]=true
	var invalid:=false
	for delta:Vector2i in relief_stamp_offsets:
		var dest:=pos+delta
		if dest.x<1 or dest.y<1 or dest.x>=size.x-1 or dest.y>=size.y-1:invalid=true;continue
		var orig:=relief_stamp_region.position+delta
		var c:=Codec.cell(relief_stamp_source,orig.x,orig.y)
		if painted.has(dest)!=(int(c.tile)>0):grid.paint_invalid[dest]=true
		else:grid.object_preview[dest]=true
	if invalid and pos.x>=0 and pos.y>=0 and pos.x<size.x and pos.y<size.y:grid.paint_invalid[pos]=true
	grid.queue_redraw()

func _apply_reference_relief(pos:Vector2i)->void:
	if relief_stamp_offsets.is_empty() or int(document.get("version",0))<7:status.text="Pick source relief in Reference first.";return
	var result:=Codec.stamp_reference_relief(document,source,relief_stamp_source,relief_stamp_region,pos,int(relief_stamp_height.value),relief_stamp_collision.button_pressed,relief_stamp_walls.button_pressed,relief_stamp_steps.button_pressed,relief_stamp_width.button_pressed)
	if not result.ok:status.text=result.error;return
	_accept_blank(result)
	status.text="%d corner cells and %d source walls stamped. Special native classes remain blocked; one undo."%[result.cells,result.walls]


func _clear_source_widths()->void:
	if not document.has("source_width_regions"):status.text="No source width restrictions to clear.";return
	var candidate:=document.duplicate(true);candidate.erase("source_width_regions")
	var merged:=Codec.materialize(candidate,source)
	if not merged.ok:status.text=merged.error;return
	_accept_blank({"ok":true,"document":candidate,"bundle":merged.bundle})
	status.text="Original width references removed; native geometry collision retained. One undo."

func _pick_return_rim()->void:
	if reference_cell.x<0 or int(document.get("version",0))<7:reference_info.text="Open a blank draft and select a source rectangle first.";return
	var size:=Vector2i(int(reference_pattern_w.value),int(reference_pattern_h.value))
	var offsets:Array[Vector2i]=[]
	for y in size.y:
		for x in size.x:
			var d:=Vector2i(x,y);var p:=reference_cell+d
			var c:=Codec.cell(reference_source,p.x,p.y)
			if not c.ok:reference_info.text="Return-rim selection extends beyond source map.";return
			if c.tile and int(c.code)==0xa6:offsets.append(d)
	if offsets.is_empty():reference_info.text="No original A6 return-rim cells in this rectangle.";return
	boundary_stamp_offsets=offsets;reference_grid.region.clear()
	for d in offsets:reference_grid.region.append(reference_cell+d)
	reference_grid.queue_redraw()
	tool_selector.select(20);_set_canvas_tool(20)
	reference_info.text="Picked %d source return-rim cells. Choose a draft anchor, then an explicit ONLINE destination. Original scenario return logic is not copied."%offsets.size()

func _boundary_stamp_hover(pos:Vector2i)->void:
	grid.object_preview.clear();grid.paint_invalid.clear()
	if pos.x<0:grid.queue_redraw();return
	var size:=Codec.Blank.dimensions(document,source)
	for d:Vector2i in boundary_stamp_offsets:
		var p:=pos+d
		if p.x<1 or p.y<1 or p.x>=size.x-1 or p.y>=size.y-1:continue
		var c:=Codec.cell(grid.source,p.x,p.y)
		if c.ok and c.tile:grid.object_preview[p]=true
		else:grid.paint_invalid[p]=true
	grid.queue_redraw()

func _place_boundary_selection(pos:Vector2i)->void:
	if boundary_stamp_offsets.is_empty():status.text="Pick original return-rim cells in Reference.";return
	var size:=Codec.Blank.dimensions(document,source);var points:Array[Vector2i]=[]
	for d:Vector2i in boundary_stamp_offsets:
		var p:=pos+d
		if p.x<1 or p.y<1 or p.x>=size.x-1 or p.y>=size.y-1:status.text="Boundary selection crosses native interior border.";return
		points.append(p)
	grid.region=points;selector=points[0];grid.selected=selector
	grid.queue_redraw();_show_blank_exit()
	status.text="Selected %d boundary cells. Apply boundary exits to assign reachable cells to one explicit destination."%points.size()

func _apply_boundary_exit()->void:
	var id:=blank_destination.get_selected_id()
	var x2:=int(blank_x.value*2);var y2:=int(blank_y.value*2)
	if id!=int(document.target_area):
		if not Codec.Blank.IDs.native(id):status.text="Choose the current authored area or a retail destination.";return
		var target:=Codec.read_original(media_root,id)
		if not target.ok or not Codec.exit_destination(target.bundle,x2,y2):status.text="Destination must be an open original floor.";return
	var cells:Array[Vector2i]=grid.region.duplicate()
	if cells.is_empty() and selector.x>=1:cells.append(selector)
	var result:=Codec.Blank.define_boundary_exits(document,source,cells,id,x2,y2,int(blank_facing.value))
	if not result.ok:status.text=result.error;return
	var merged:=Codec.materialize(result.document,source)
	if not merged.ok:status.text=merged.error;return
	if id==int(document.target_area):
		var size:=Codec.Blank.dimensions(result.document,source)
		if not Codec.exit_destination(merged.bundle,x2,y2) or not Codec.Blank.reach_zero(merged.width_table,size.x,size.y,x2,y2):status.text="Boundary destination must remain safely reachable after applying links.";return
	_accept_blank(result)
	blank_dialog.hide()
	status.text="%d reachable boundary exits; %d skipped / protected cells unchanged. One undo."%[result.created,result.skipped]


func _pick_reference_scene_stamp()->void:
	if reference_cell.x<0 or int(document.get("version",0))<7:reference_info.text="Open a blank draft and select the source top-left corner.";return
	var region:=Rect2i(reference_cell,Vector2i(int(reference_pattern_w.value),int(reference_pattern_h.value)))
	if region.position.x<1 or region.position.y<1 or region.end.x>int(reference_source.width)-1 or region.end.y>int(reference_source.height)-1:reference_info.text="Scenery region must stay inside the original native border.";return
	var stamp_key:=str(reference_source.source_sha256)+":"+str(scene_stamp_conditions.button_pressed)
	if scene_stamp_sha!=stamp_key:
		var decoder:=Grid.NativeTiles.new(reference_source)
		var inventory:=preload("res://asset_inventory.gd").build(reference_source)
		scene_stamp_catalog=CompositeLibrary.scene_rows(reference_source,inventory,decoder,true,scene_stamp_conditions.button_pressed)
		scene_stamp_catalog.append_array(CompositeLibrary.source_billboard_rows(reference_source,decoder,scene_stamp_conditions.button_pressed))
		scene_stamp_catalog.append_array(CompositeLibrary.source_vegetation_rows(reference_source,decoder))
		scene_stamp_catalog.append_array(CompositeLibrary.source_side_rows(reference_source,decoder))
		scene_stamp_sha=stamp_key
	var picked:Array[Dictionary]=[]
	for row in scene_stamp_catalog:
		if not scene_stamp_checks[row.native_kind].button_pressed or not region.has_point(row.source_anchor):continue
		picked.append({"offset":row.source_anchor-region.position,"template":row.template,"condition":int(row.get("source_condition",0x4001))})
	var rotating_gap:=0
	if scene_stamp_checks["Source scene"].button_pressed:
		for r:Dictionary in reference_grid.scene.records:
			if r.op==34 and region.has_point(Vector2i(r.x,r.y)):rotating_gap+=1
	var rotating_note:=" %d native rotating record(s) are preview-only in scenery stamps; use the Native fixtures tool for verified models (editor only)."%rotating_gap if rotating_gap else ""
	if picked.is_empty():reference_info.text="No qualified scenery anchors selected; enlarge the rectangle or enable the scenery types."+rotating_note;return
	if picked.size()>Codec.Blank.max_objects(document):reference_info.text="Selection exceeds the authored-object budget; pick a smaller scenery region.";return
	scene_stamp_entries=picked
	reference_grid.region.clear()
	for entry in picked:
		var p:Vector2i=region.position+entry.offset
		if not reference_grid.region.has(p):reference_grid.region.append(p)
	reference_grid.queue_redraw()
	tool_selector.select(21);_set_canvas_tool(21)
	reference_info.text="Picked %d supported whole scenery objects by anchor. Objects spanning the selection remain whole. Click a matching draft anchor; no source scripts, NPCs, terrain or native exits are copied."%picked.size()+rotating_note

func _pick_source_walk(counter_only:bool=false)->void:
	if int(document.get("target_area",-1))!=200 or not document.get("native_steps",false):reference_info.text="Source traversal needs custom native-step relief.";return
	var region:=Rect2i(reference_cell,Vector2i(int(reference_pattern_w.value),int(reference_pattern_h.value)))
	var picked:=Codec.source_walk_selection(reference_source,region,counter_only)
	if not picked.ok:reference_info.text=picked.error;return
	walk_stamp_source=reference_source.duplicate();walk_stamp_region=region;walk_stamp_offsets.assign(picked.offsets);walk_stamp_counter=counter_only
	reference_grid.region.clear()
	for delta in walk_stamp_offsets:reference_grid.region.append(region.position+delta)
	reference_grid.queue_redraw()
	tool_selector.select(22);_set_canvas_tool(22)
	reference_info.text=("Picked %d blocked counter cells. Stamp onto matching relief. Author text on the far side to talk across a counter." if counter_only else "Picked %d original split-layer, slope, threshold, ladder and controlled descent cells. Stamp onto matching relief. No native scripts or encounters copied.")%walk_stamp_offsets.size()

func _source_walk_hover(pos:Vector2i)->void:
	grid.object_preview.clear();grid.paint_invalid.clear()
	if pos.x<0 or walk_stamp_offsets.is_empty():grid.queue_redraw();return
	var size:=Codec.Blank.dimensions(document,source)
	for delta in walk_stamp_offsets:
		var p:=pos+delta
		if p.x<1 or p.y<1 or p.x>=size.x-1 or p.y>=size.y-1:continue
		grid.object_preview[p]=true
	grid.queue_redraw()

func _apply_source_walk(pos:Vector2i)->void:
	if walk_stamp_offsets.is_empty():status.text="Pick original traversal cells from Reference.";return
	var result:=Codec.stamp_source_walk(document,source,walk_stamp_source,walk_stamp_region,pos,int(relief_stamp_height.value),walk_stamp_counter)
	if not result.ok:status.text=result.error;return
	_accept_blank(result)
	status.text=("Restored %d blocked native counter cells in one undoable edit." if walk_stamp_counter else "Restored %d source traversal cells in one undoable edit.")%result.changed

func _remove_source_walk()->void:
	if selector.x<1 or not document.has("source_walk_cells"):status.text="Select a draft traversal cell.";return
	var rows:Array=document.source_walk_cells.filter(func(r):return Vector2i(r.x,r.y)==selector)
	if rows.is_empty():status.text="No source traversal at the selected cell.";return
	_accept_blank(Codec.Blank.set_solid(document,source,selector.x,selector.y,true))

func _pick_reference_effect_stamp(plumes:bool=false)->void:
	if reference_cell.x<1 or reference_cell.y<1 or int(document.get("target_area",-1))!=200:reference_info.text="Open a custom ONLINE draft and choose the source effect rectangle.";return
	var region:=Rect2i(reference_cell,Vector2i(int(reference_pattern_w.value),int(reference_pattern_h.value)))
	if region.end.x>int(reference_source.width)-1 or region.end.y>int(reference_source.height)-1:reference_info.text="Effect region must stay inside the source border.";return
	var library:=preload("res://scene_effects.gd")
	var picked:Array[Dictionary]=[]
	for row in library.catalog(reference_source):
		if region.has_point(row.cell) and ((row.kind=="plume")==plumes):picked.append({"offset":row.cell-region.position,"effect":{"area":row.area,"source_sha256":row.source_sha256,"offset":row.offset}})
	if picked.is_empty() or picked.size()>library.MAX_EFFECTS:reference_info.text="No qualified source shade or shadow selection; adjust the region.";return
	scene_stamp_entries=picked
	reference_grid.region.clear()
	for entry in picked:
		var p:Vector2i=region.position+entry.offset
		if not reference_grid.region.has(p):reference_grid.region.append(p)
	reference_grid.queue_redraw()
	tool_selector.select(21);_set_canvas_tool(21)
	reference_info.text="Picked %d source visual effects. Click a matching draft anchor. No native scenario code or copied assets."%picked.size()

func _remove_source_effects()->void:
	if selector.x<1 or not document.has("source_effect_refs"):reference_info.text="Select a draft effect anchor first.";return
	var candidate:=document.duplicate(true)
	var remove_indices:Array=[]
	for i in candidate.source_effect_refs.size():
		var ref:Dictionary=candidate.source_effect_refs[i]
		if Vector2i(ref.x,ref.y)==selector:remove_indices.append(i)
	for row in preload("res://moving_fixture_builder.gd").placed(document,media_root):
		if row.indices.any(func(i):return i in remove_indices):
			for i in row.indices:
				if not i in remove_indices:remove_indices.append(i)
	remove_indices.sort();remove_indices.reverse()
	for i in remove_indices:candidate.source_effect_refs.remove_at(i)
	if candidate.source_effect_refs.is_empty():candidate.erase("source_effect_refs")
	if candidate==document:reference_info.text="No source effects at the selected draft anchor.";return
	_accept_blank({"ok":true,"document":Codec.canonical(candidate)})
	reference_info.text=status.text

func _scene_stamp_hover(pos:Vector2i)->void:
	grid.object_preview.clear();grid.paint_invalid.clear()
	if pos.x<0:grid.queue_redraw();return
	var size:=Codec.Blank.dimensions(document,source)
	for entry in scene_stamp_entries:
		var p:Vector2i=pos+entry.offset
		if p.x<1 or p.y<1 or p.x>=size.x-1 or p.y>=size.y-1:continue
		grid.object_preview[p]=true
	grid.queue_redraw()

func _apply_reference_scene_stamp(pos:Vector2i)->void:
	var result:=Codec.place_reference_scene_group(document,source,scene_stamp_entries,pos)
	if not result.ok:status.text=result.error;return
	if result.changed>0:_accept_blank(result)
	status.text="%d source scenery objects/effects added, %d exact duplicates skipped. One undo."%[result.changed,result.skipped]


func _pattern_offset(cell:Vector2i)->int:
	var delta:=cell-pattern_origin
	return pattern_offsets[posmod(delta.y,pattern_size.y)*pattern_size.x+posmod(delta.x,pattern_size.x)]

func _commit_pattern(points:Array[Vector2i])->Dictionary:
	var groups:Dictionary={}
	var size:=Codec.Blank.dimensions(document,source)
	for c in points:
		if c.x<1 or c.y<1 or c.x>=size.x-1 or c.y>=size.y-1:continue
		var off:=_pattern_offset(c)
		if not groups.has(off):groups[off]=[]
		groups[off].append(c)
	var candidate:=document
	var changed:=0
	for off in groups:
		var cells:Array[Vector2i]=[];cells.assign(groups[off])
		var result:=Codec.paint_tiles(candidate,source,cells,int((off-source.tiles)/4)) if pattern_source.area==source.area and int(document.get("target_area",-1))!=200 else Codec.paint_borrowed_tiles(candidate,source,cells,pattern_source,off)
		if not result.ok:return result
		changed+=result.changed;candidate=result.document
	return {"ok":true,"document":candidate,"changed":changed,"skipped":0}

func _reference_metrics()->Dictionary:
	if reference_source.is_empty() or grid.source.is_empty():return {}
	var result:Dictionary={"source_cells":0,"painted_matches":0,"floor_matches":0,"collision_matches":0,"height_matches":0,"unqualified_floor_cells":0,"border_source":0,"border_painted":0,"border_floor_matches":0}
	var refs:Dictionary={}
	for row:Dictionary in document.get("borrowed_tiles",[]):refs[Vector2i(row.x,row.y)]=row
	var cache:Dictionary={}
	for y in int(reference_source.height):
		for x in int(reference_source.width):
			var original:=Codec.cell(reference_source,x,y)
			if original.tile==0:continue
			result.source_cells+=1
			var border:=x==0 or y==0 or x==int(reference_source.width)-1 or y==int(reference_source.height)-1
			if border:result.border_source+=1
			var offset:int=reference_source.tiles+4*int(original.tile)
			if not cache.has(offset):
				cache[offset]=bool(int(reference_inventory.get(int(original.tile),0))&1) if source.get("area",-1)==reference_source.area and int(document.get("target_area",-1))!=200 else Codec.blank_floor_anchor(source,reference_source,offset,int(document.get("target_area",-1))==200)>=0
			if not cache[offset]:result.unqualified_floor_cells+=1
			var draft:=Codec.cell(grid.source,x,y)
			if not draft.ok or draft.tile==0:continue
			result.painted_matches+=1
			if border:result.border_painted+=1
			if draft.code==original.code:result.collision_matches+=1
			if draft.corners==original.corners:result.height_matches+=1
			var ref:Dictionary=refs.get(Vector2i(x,y),{})
			if (ref.get("area",-1)==reference_source.area and ref.get("offset",-1)==offset) or (source.area==reference_source.area and draft.tile==original.tile and ref.is_empty()):
				result.floor_matches+=1
				if border:result.border_floor_matches+=1
	return result

func _compare_reference()->void:
	var m:=_reference_metrics()
	if m.is_empty():return
	reference_summary.text="Matching coordinates: interior footprint %d/%d, exact interior floor references %d | stored boundary tiles %d/%d | height matches %d | unsupported floor brush cells %d. Scene/actors/exit behavior require independent checks."%[m.painted_matches-m.border_painted,m.source_cells-m.border_source,m.floor_matches-m.border_floor_matches,m.border_painted,m.border_source,m.height_matches,m.unqualified_floor_cells]
	reference_fidelity_result=ReferenceFidelity.compare(reference_source,grid.source)
	var f:=reference_fidelity_result
	if not f.is_empty():
		reference_summary.text+="\nCell-code matches %d/%d | width classes %s | differing cells: %d border, %d interior with tile, %d interior void%s. Read-only comparison; not a multiplayer qualification."%[f.code_same,f.cells,"%d/%d"%[f.width_same,f.cells] if f.width_known else "not compiled",f.border_differences,f.tile_differences,f.void_differences," (overlap only; different map sizes)" if not f.same_extent else ""]
	_refresh_reference_fidelity_marks()

func _width_class_name(n:int)->String:
	return "%X"%n if n>=0 else "unavailable"

func _refresh_reference_fidelity_marks()->void:
	if reference_grid==null or reference_fidelity_toggle==null:return
	reference_grid.fidelity_marks=reference_fidelity_result.get("marks",{}) if reference_fidelity_toggle.button_pressed else {}
	reference_grid.queue_redraw()

func _ready() -> void:
	theme=Theme.new()
	theme.default_font_size=preferences.ui_font_size()
	var outer:=VBoxContainer.new()
	outer.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	outer.add_theme_constant_override("separation",5)
	add_child(outer)
	var toolbar:=HBoxContainer.new()
	toolbar.name="CommandBar"
	outer.add_child(toolbar)
	_build_command_menus(toolbar)
	title_label=Label.new()
	title_label.text="AREA Editor | Source audit preview"
	title_label.size_flags_horizontal=Control.SIZE_EXPAND_FILL
	title_label.horizontal_alignment=HORIZONTAL_ALIGNMENT_RIGHT
	title_label.clip_text=true
	toolbar.add_child(title_label)
	ui_scale=OptionButton.new()
	for font_size in [12,14,16,18,20]:
		ui_scale.add_item("UI %dpx"%font_size,font_size)
	ui_scale.select(ui_scale.get_item_index(preferences.ui_font_size()))
	ui_scale.item_selected.connect(func(i):
		var font_size:=ui_scale.get_item_id(i)
		theme.default_font_size=font_size
		preferences.remember_ui_font_size(font_size))
	toolbar.add_child(ui_scale)
	var tools_bar:=HBoxContainer.new()
	outer.add_child(tools_bar)
	var tool_label:=Label.new()
	tool_label.text="Canvas tool:"
	tools_bar.add_child(tool_label)
	tool_selector=OptionButton.new()
	for label in ["Inspect / select","Paint terrain","Restore terrain art","Stamp composite","Remove composite","Autotile path","Autotile ground","Paint wall","Paint decoration","Paint billboard","Paint vegetation","Smart terrain","Raise terrain","Lower terrain","Level terrain","Draw ramp","Raise mountain (solid)","Reference floor pattern","Masked reference stamp","Reference relief stamp","Reference return rim","Reference scenery stamp","Reference traversal stamp","Cliff terrace (native walls)","Retexture cliff faces","Stamp construction prefab"]:tool_selector.add_item(label)
	tool_selector.item_selected.connect(_set_canvas_tool)
	tools_bar.add_child(tool_selector)
	workbench_button=_button(tools_bar,"Build tools…",_show_workbench)
	workbench_button.tooltip_text="Find native construction builders and verified source palettes"
	var radius_label:=Label.new()
	radius_label.text="Paint radius:"
	tools_bar.add_child(radius_label)
	paint_radius=SpinBox.new()
	paint_radius.min_value=0
	paint_radius.max_value=5
	paint_radius.step=1
	paint_radius.custom_minimum_size.x=75
	tools_bar.add_child(paint_radius)
	object_options=HBoxContainer.new()
	tools_bar.add_child(object_options)
	var axis_label:=Label.new()
	axis_label.text="Axis:"
	object_options.add_child(axis_label)
	object_axis=OptionButton.new()
	object_axis.add_item("X")
	object_axis.add_item("Y")
	object_options.add_child(object_axis)
	var height_label:=Label.new()
	height_label.text="Panels:"
	object_options.add_child(height_label)
	object_height=SpinBox.new()
	object_height.min_value=1
	object_height.max_value=3
	object_height.step=1
	object_options.add_child(object_height)
	plant_solid=CheckBox.new();plant_solid.text="Solid plant";object_options.add_child(plant_solid)
	plant_solid.hide()
	auto_shade_toggle=CheckButton.new();auto_shade_toggle.text="Object shade";auto_shade_toggle.button_pressed=auto_shade_enabled;auto_shade_toggle.tooltip_text="Automatically autotile native ground shade around supported trees and actual wall edges; removing or moving them restores base art.";tools_bar.add_child(auto_shade_toggle)
	auto_shade_toggle.toggled.connect(_toggle_auto_shade)
	object_options.hide()
	elevation_options=HBoxContainer.new()
	elevation_label=Label.new();elevation_label.text="Height step:"
	elevation_options.add_child(elevation_label)
	elevation_value=SpinBox.new();elevation_value.min_value=1;elevation_value.max_value=8;elevation_value.value=1
	elevation_value.custom_minimum_size.x=75
	elevation_options.add_child(elevation_value)
	sculpt_auto_toggle=CheckButton.new();sculpt_auto_toggle.text="Native slope textures";sculpt_auto_toggle.button_pressed=true;sculpt_auto_toggle.tooltip_text="Choose matching original material art automatically when sculpting. Leveling restores the original authored material.";elevation_options.add_child(sculpt_auto_toggle)
	sculpt_coherent_toggle=CheckButton.new();sculpt_coherent_toggle.text="Coherent blend";sculpt_coherent_toggle.tooltip_text="Permit verified nearby native slope profiles and cliff rim contacts when exact profiles are unavailable.";elevation_options.add_child(sculpt_coherent_toggle)
	native_grade_toggle=CheckButton.new();native_grade_toggle.text="Native grades";native_grade_toggle.tooltip_text="Fit a newly raised welded mountain to original signed terrain profiles with small height adjustments; preserves summit, collision and unchanged edges.";elevation_options.add_child(native_grade_toggle)
	sculpt_auto_toggle.toggled.connect(func(on):sculpt_coherent_toggle.disabled=not on)
	tools_bar.add_child(elevation_options)
	elevation_options.hide()
	light_options=HBoxContainer.new();tools_bar.add_child(light_options);light_options.hide()
	natural_detail_toggle=CheckButton.new();natural_detail_toggle.text="Native details";natural_detail_toggle.button_pressed=true;natural_detail_toggle.tooltip_text="Use source-observed standalone and connected ground details and natural boundary texture variation at native-like spacing, never random unrelated art. Turn off to paint new ground without adding details; existing art is retained.";light_options.add_child(natural_detail_toggle)
	light_toggle=CheckButton.new();light_toggle.text="Source lighting";light_toggle.tooltip_text="Relight painted terrain using only source-observed compatible material shades, no generated art.";light_options.add_child(light_toggle)
	relief_texture_toggle=CheckButton.new();relief_texture_toggle.text="Source relief";relief_texture_toggle.tooltip_text="Retexture related terrain using source-observed signed slope and collision profiles.";light_options.add_child(relief_texture_toggle)
	relief_approximate_toggle=CheckButton.new();relief_approximate_toggle.text="Coherent slope blend";relief_approximate_toggle.tooltip_text="Use observed native cliff-rim contacts and compatible signed slope art to make a continuous grass/rock surface. May use source-guided profile approximations; elevations and collision never change. Off: exact native profiles only.";relief_approximate_toggle.button_pressed=true;light_options.add_child(relief_approximate_toggle);relief_approximate_toggle.hide()
	relief_texture_toggle.toggled.connect(func(on):
		relief_approximate_toggle.visible=on
		if on:light_toggle.button_pressed=false;status.text="Source relief: choose a related painted base material, then drag over existing sculpted hills and slopes.")
	light_levels=HBoxContainer.new();light_options.add_child(light_levels);light_levels.hide()
	for desc in ["Center %","Edge %"]:
		var label:=Label.new();label.text=desc;light_levels.add_child(label)
		var spin:=SpinBox.new();spin.min_value=0;spin.max_value=100;spin.step=5;spin.value=100 if desc=="Center %" else 0
		spin.custom_minimum_size.x=65;light_levels.add_child(spin)
		if desc=="Center %":light_inner=spin
		else:light_outer=spin
	light_toggle.toggled.connect(func(on):if on:relief_texture_toggle.button_pressed=false)
	light_toggle.toggled.connect(_update_light_options)
	relief_texture_toggle.toggled.connect(_update_light_options)
	terrain_tool_help=Label.new()
	terrain_tool_help.text="Double-click asset to choose tool. Drag to paint."
	terrain_tool_help.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART
	terrain_tool_help.size_flags_horizontal=Control.SIZE_EXPAND_FILL
	tools_bar.add_child(terrain_tool_help)
	_button(tools_bar,"Reference",_show_reference)
	_button(tools_bar,"Fit",func():grid.fit_map())
	var split:=HSplitContainer.new()
	split.size_flags_vertical=Control.SIZE_EXPAND_FILL
	outer.add_child(split)
	areas=ItemList.new()
	areas.custom_minimum_size.x=165
	areas.item_selected.connect(_select_area)
	var left:=VBoxContainer.new()
	left.custom_minimum_size.x=245
	split.add_child(left)
	minimap=preload("res://minimap.gd").new()
	minimap.custom_minimum_size=Vector2(210,115)
	minimap.navigate.connect(func(cell):grid.center_on(cell))
	left.add_child(minimap)
	var left_tabs:=TabContainer.new()
	left_tabs.size_flags_vertical=Control.SIZE_EXPAND_FILL
	left.add_child(left_tabs)
	var browser:=VBoxContainer.new()
	browser.name="Areas / Layers"
	left_tabs.add_child(browser)
	var layer_title:=Label.new()
	layer_title.text="Scene layers"
	browser.add_child(layer_title)
	layer_panel=VBoxContainer.new()
	browser.add_child(layer_panel)
	var area_title:=Label.new()
	area_title.text="Original areas"
	browser.add_child(area_title)
	areas.size_flags_vertical=Control.SIZE_EXPAND_FILL
	browser.add_child(areas)
	var work:=HSplitContainer.new()
	split.add_child(work)
	grid=Grid.new()
	grid.custom_minimum_size=Vector2(380,300)
	grid.size_flags_horizontal=Control.SIZE_EXPAND_FILL
	grid.clip_contents=true
	grid.isometric=true
	grid.origin=Vector2(270,25)
	grid.cell_selected.connect(_select_cell)
	grid.stroke_started.connect(_begin_paint_stroke)
	grid.stroke_cell.connect(_paint_stroke_cell)
	grid.stroke_updated.connect(_update_autotile_preview)
	grid.stroke_finished.connect(_finish_paint_stroke)
	grid.canvas_action.connect(_canvas_action)
	grid.canvas_hover.connect(_stamp_hover)
	grid.mouse_exited.connect(grid.clear_placement_ghost)
	grid.mouse_exited.connect(func():_stamp_hover(Vector2i(-1,-1)))
	grid.cell_selected.connect(func(_x,_y):left_tabs.current_tab=1)
	work.add_child(grid)
	for layer in [["Walls","show_walls"],["Parts / roofs","show_parts"],["Flat masks","show_flat_masks"],["Vegetation","show_vegetation"],["Billboards","show_billboards"],["Spawn refs","show_spawn_candidates"],["Actor refs","show_actor_refs"],["Collision","show_collision"]]:
		var toggle:=CheckButton.new()
		toggle.text=layer[0]
		toggle.button_pressed=bool(grid.get(layer[1]))
		toggle.set_meta("grid_property",layer[1])
		var property:String=layer[1]
		toggle.toggled.connect(func(enabled):grid.set(property,enabled);grid.queue_redraw())
		layer_panel.add_child(toggle)
	var flag_row:=HBoxContainer.new()
	layer_panel.add_child(flag_row)
	preview_flag=OptionButton.new()
	preview_flag.size_flags_horizontal=Control.SIZE_EXPAND_FILL
	preview_flag.item_selected.connect(func(_index):_sync_flag_toggle())
	flag_row.add_child(preview_flag)
	preview_flag_active=CheckButton.new()
	preview_flag_active.text="Set"
	preview_flag_active.toggled.connect(func(enabled):
		if flag_sync or preview_flag.disabled:return
		grid.preview_flags[preview_flag.get_selected_id()]=enabled
		grid.refresh_setup_preview()
		if actor_dialog!=null and actor_dialog.visible:_reload_actors()
		if exit_dialog!=null and exit_dialog.visible:_reload_exits()
	)
	flag_row.add_child(preview_flag_active)
	_button(layer_panel,"Clear preview flags",func():
		grid.preview_flags.clear();_sync_flag_toggle();grid.refresh_setup_preview()
		if actor_dialog!=null and actor_dialog.visible:_reload_actors()
		if exit_dialog!=null and exit_dialog.visible:_reload_exits())
	_button(layer_panel,"Setup / NPC preview...",_show_setup_preview)
	var inspector_scroll:=ScrollContainer.new()
	inspector_scroll.custom_minimum_size.x=240
	inspector_scroll.horizontal_scroll_mode=ScrollContainer.SCROLL_MODE_DISABLED
	inspector_scroll.name="Properties"
	left_tabs.add_child(inspector_scroll)
	var inspector:=VBoxContainer.new()
	inspector.size_flags_horizontal=Control.SIZE_EXPAND_FILL
	inspector_scroll.add_child(inspector)
	details=Label.new()
	details.text="Choose original media."
	details.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART
	inspector.add_child(details)
	scene_choice=OptionButton.new()
	scene_choice.size_flags_horizontal=Control.SIZE_EXPAND_FILL
	scene_choice.clip_text=true
	scene_choice.item_selected.connect(func(_i):_sync_scene_visibility())
	inspector.add_child(scene_choice)
	scene_toggle=_button(inspector,"Hide original scene object",_toggle_scene_visibility)
	scene_toggle.disabled=true
	scene_choice.disabled=true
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
	blank_spawn_button=_button(inspector,"Set blank spawn",_set_blank_spawn)
	blank_exit_button=_button(inspector,"Set blank exit",_show_blank_exit)
	blank_remove_exit_button=_button(inspector,"Remove blank exit",_remove_blank_exit)
	for button in [blank_spawn_button,blank_exit_button,blank_remove_exit_button]:button.hide()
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
	asset_dock=VBoxContainer.new()
	asset_dock.custom_minimum_size.x=245
	work.add_child(asset_dock)
	_build_asset_dock()
	var note:=Label.new()
	note.text="Orthographic scene preview (static source geometry)\nScroll: zoom | Middle drag: pan\nArt: source textures, wall links and supported scene records\nHeight: native tile presence / signed height\nBlue: native exit; purple: conditional exit; gold: edited exit.\nFlags default to clear; runtime effects and NPC rendering are not yet complete. Native View is authoritative. Private native ONLINE playtest supports terrain, static cross-area composites, selected actor positions and existing exit destinations in AREA000/009/023."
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
	unsaved.dialog_text="Discard unsaved changes? A recovery copy is retained."
	unsaved.confirmed.connect(func():
		_write_recovery(true)
		if pending.is_valid():pending.call()
	)
	add_child(unsaved)
	get_tree().auto_accept_quit=false
	var args:=OS.get_cmdline_user_args()
	if not args.is_empty():
		_load_media(args[0])
	else:
		var remembered:=preferences.last_media()
		if not remembered.is_empty():
			_load_media(remembered)
			if media_root.is_empty():status.text="Last disc unavailable. Choose Media Folder or Disc Image again."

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
	var now:=Time.get_ticks_msec()
	if now>=recovery_due:
		recovery_due=now+15000
		if dirty and not document.is_empty():_write_recovery()
	if native_view==null or not native_view.visible:return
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

func _show_exits()->void:
	if document.get("version",0)>=7:
		_show_blank_exit();return
	if source.is_empty():
		status.text="Open an original area first."
		return
	if exit_dialog==null:
		exit_dialog=Window.new()
		exit_dialog.title="Native exit destination editor"
		exit_dialog.size=Vector2i(1120,660)
		exit_dialog.close_requested.connect(exit_dialog.hide)
		add_child(exit_dialog)
		var box:=VBoxContainer.new()
		box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
		exit_dialog.add_child(box)
		var split:=HSplitContainer.new()
		split.size_flags_vertical=Control.SIZE_EXPAND_FILL
		box.add_child(split)
		exit_list=ItemList.new()
		exit_list.custom_minimum_size.x=420
		exit_list.max_text_lines=2
		exit_list.size_flags_vertical=Control.SIZE_EXPAND_FILL
		exit_list.item_selected.connect(_select_exit)
		split.add_child(exit_list)
		var right:=VBoxContainer.new()
		right.size_flags_horizontal=Control.SIZE_EXPAND_FILL
		split.add_child(right)
		var preview_bar:=HBoxContainer.new()
		right.add_child(preview_bar)
		var lab:=Label.new();lab.text="Destination preview";preview_bar.add_child(lab)
		_button(preview_bar,"Top / Iso",func():exit_preview.toggle_projection())
		_button(preview_bar,"Rotate L",func():exit_preview.rotate_view(-1))
		_button(preview_bar,"Rotate R",func():exit_preview.rotate_view(1))
		_button(preview_bar,"Fit",func():exit_preview.fit_map())
		exit_preview=Grid.new()
		exit_preview.custom_minimum_size=Vector2(470,320)
		exit_preview.size_flags_vertical=Control.SIZE_EXPAND_FILL
		exit_preview.cell_selected.connect(func(x,y):
			if exit_target.selected>=0:
				exit_inputs[0].value=x
				exit_inputs[1].value=y
		)
		right.add_child(exit_preview)
		exit_status=Label.new()
		exit_status.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART
		box.add_child(exit_status)
		var row:=HBoxContainer.new();box.add_child(row)
		var dest_lab:=Label.new();dest_lab.text="Target area";row.add_child(dest_lab)
		exit_target=OptionButton.new()
		for area in [0,9,23]:exit_target.add_item("AREA%03d"%area,area)
		exit_target.item_selected.connect(func(_index):_load_exit_preview())
		row.add_child(exit_target)
		for axis in ["X","Y"]:
			var label:=Label.new();label.text=axis;row.add_child(label)
			var input:=SpinBox.new();input.min_value=1;input.max_value=254.5;input.step=0.5
			input.custom_minimum_size.x=100;row.add_child(input);exit_inputs.append(input)
		var face_label:=Label.new();face_label.text="Facing";row.add_child(face_label)
		exit_facing=OptionButton.new()
		for direction in ["Up-left","Up","Up-right","Right","Down-right","Down","Down-left","Left"]:exit_facing.add_item(direction)
		row.add_child(exit_facing)
		exit_apply=_button(row,"Apply destination",func():_edit_selected_exit(false))
		_button(row,"Restore source",func():_edit_selected_exit(true))
	_reload_exits()
	exit_dialog.popup_centered()
	if selector.x>=0:
		for i in exit_rows.size():
			if exit_rows[i].cells.has(selector):exit_list.select(i);_select_exit(i);break

func _reload_exits()->void:
	if exit_list==null:return
	var previous:=Vector2i(-1,-2)
	if exit_selected>=0 and exit_selected<exit_rows.size():previous=Vector2i(exit_rows[exit_selected].row,exit_rows[exit_selected].choice)
	exit_list.clear()
	exit_rows.clear()
	exit_selected=-1
	var changes:Dictionary={}
	for edit in document.get("exits",[]):changes[Vector2i(edit.row,edit.choice)]=edit
	for original:Dictionary in Codec.exit_rows(source):
		var row:=original.duplicate(true)
		row["editable"]=source.area in [0,9,23] and int(row.entry_type)<=7
		var edited:Dictionary=changes.get(Vector2i(row.row,row.choice),{})
		row["current_area"]=edited.get("area",row.area)
		row["current_x2"]=edited.get("x2",row.x2)
		row["current_y2"]=edited.get("y2",row.y2)
		row["current_facing"]=edited.get("facing",row.facing)
		exit_rows.append(row)
		var branch:="E%02d"%row.row if row.choice<0 else ("E%02d fallback"%row.row if row.condition.begins_with("Fallback") else "E%02d branch %d"%[row.row,row.choice])
		var marker:=" *" if not edited.is_empty() else ""
		if row.choice>=0 and row.row<grid.source.get("program",{}).get("exits",[]).size():
			var selected_choice:=grid.preview_exit(grid.source.program.exits[row.row])
			marker+=" [selected]" if selected_choice==row.choice else (" [unknown]" if selected_choice==-1 else " [inactive]")
		var item:=exit_list.add_item("%s%s | %s → %03d (%0.1f,%0.1f)"%[branch,marker,str(row.cells[0]) if not row.cells.is_empty() else "?",row.current_area,float(row.current_x2)/2.0,float(row.current_y2)/2.0])
		exit_list.set_item_tooltip(item,"%s | Original trigger %s | AREA%03d"%( [row.condition,str(row.cells),row.area]))
		if Vector2i(row.row,row.choice)==previous:exit_selected=exit_rows.size()-1
	exit_apply.disabled=true
	exit_status.text="Choose a native exit or flag branch. Set its destination using an original area preview; click a rendered open floor or enter half-cell coordinates. Trigger cells, flag ordering and scripts remain original."
	if exit_selected<0 and not exit_rows.is_empty():exit_selected=0
	if exit_selected>=0:exit_list.select(exit_selected);_select_exit(exit_selected)

func _select_exit(index:int)->void:
	exit_selected=index
	var row:=exit_rows[index]
	exit_target.select(exit_target.get_item_index(row.current_area))
	exit_facing.select(int(row.current_facing)&7)
	exit_apply.disabled=not row.editable
	exit_status.text="Source row at 0x%08X | %s | Original AREA%03d (%0.1f,%0.1f), facing %d. %s"%[row.address,row.condition,row.area,float(row.x2)/2.0,float(row.y2)/2.0,row.facing,"Editable: destination only." if row.editable else "Read-only: slot or special native entry mode."]
	if exit_target.selected<0:exit_status.text+=" Select a qualified replacement destination AREA000/009/023 to redirect."
	_load_exit_preview()
	exit_inputs[0].value=float(row.current_x2)/2.0
	exit_inputs[1].value=float(row.current_y2)/2.0
	exit_preview.selected=Vector2i(floori(exit_inputs[0].value),floori(exit_inputs[1].value))
	exit_preview.queue_redraw()

func _load_exit_preview()->void:
	if exit_selected<0:return
	var id:=exit_target.get_selected_id() if exit_target.selected>=0 else int(exit_rows[exit_selected].current_area)
	var target:=Codec.read_original(media_root,id)
	if not target.ok:exit_status.text=target.error;return
	if id==source.area:target.bundle=grid.source.bundle
	target.program=Program.inspect(target)
	exit_preview.display(target)
	for i in 2:exit_inputs[i].max_value=(target.width if i==0 else target.height)-2
	exit_preview.call_deferred("fit_map")

func _edit_selected_exit(restore:bool)->void:
	if exit_selected<0 or exit_selected>=exit_rows.size():return
	var row:=exit_rows[exit_selected]
	if not row.editable:exit_status.text="This native trigger is read-only.";return
	if not restore and exit_target.selected<0:exit_status.text="Select a qualified destination area.";return
	var result:=Codec.edit_exit(document,source,row.row,row.choice,exit_target.get_selected_id() if exit_target.selected>=0 else row.area,int(round(exit_inputs[0].value*2)),int(round(exit_inputs[1].value*2)),exit_facing.selected,restore)
	if not result.ok:exit_status.text=result.error;return
	if result.document==document:return
	undo_stack.append(_history_state());redo_stack.clear()
	document=result.document;dirty=true;_show_map()
	exit_status.text="Original link restored." if restore else "Destination changed (%s). Original trigger and flag selection preserved. Save and restart private ONLINE playtest."%row.condition

func _show_actors()->void:
	if document.get("version",0)>=7:
		_show_blank_actors();return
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

func _show_blank_actors()->void:
	if int(document.get("target_area",-1))!=Codec.Blank.CUSTOM_SLOT:status.text="Open a custom AREA200 draft first.";return
	if blank_actor_dialog==null:
		blank_actor_dialog=Window.new();blank_actor_dialog.title="Source actor references — standalone authoring";blank_actor_dialog.size=Vector2i(1040,690);blank_actor_dialog.close_requested.connect(blank_actor_dialog.hide);add_child(blank_actor_dialog)
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);blank_actor_dialog.add_child(box)
		var bar:=HBoxContainer.new();box.add_child(bar);var label:=Label.new();label.text="Original source AREA";bar.add_child(label)
		blank_actor_area=OptionButton.new();for id in 200:blank_actor_area.add_item("AREA%03d"%id,id)
		bar.add_child(blank_actor_area);blank_actor_area.item_selected.connect(_load_blank_actor_source)
		var split:=HSplitContainer.new();split.size_flags_vertical=Control.SIZE_EXPAND_FILL;box.add_child(split)
		var left:=VBoxContainer.new();left.size_flags_horizontal=Control.SIZE_EXPAND_FILL;split.add_child(left);label=Label.new();label.text="Source actor records (initial native art where verified)";left.add_child(label)
		blank_actor_library=ItemList.new();blank_actor_library.custom_minimum_size=Vector2(420,200);blank_actor_library.size_flags_vertical=Control.SIZE_EXPAND_FILL;left.add_child(blank_actor_library);blank_actor_library.item_selected.connect(_select_blank_actor_source)
		var right:=VBoxContainer.new();right.size_flags_horizontal=Control.SIZE_EXPAND_FILL;split.add_child(right);label=Label.new();label.text="Authored actor references";right.add_child(label)
		blank_actor_placed=ItemList.new();blank_actor_placed.custom_minimum_size=Vector2(360,200);blank_actor_placed.size_flags_vertical=Control.SIZE_EXPAND_FILL;right.add_child(blank_actor_placed);blank_actor_placed.item_selected.connect(_select_blank_actor_placement)
		blank_actor_info=Label.new();blank_actor_info.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(blank_actor_info)
		var tools:=HFlowContainer.new();box.add_child(tools);label=Label.new();label.text="Draft X";tools.add_child(label);blank_actor_x=SpinBox.new();blank_actor_x.min_value=1;blank_actor_x.step=0.5;blank_actor_x.custom_minimum_size.x=90;tools.add_child(blank_actor_x)
		label=Label.new();label.text="Y";tools.add_child(label);blank_actor_y=SpinBox.new();blank_actor_y.min_value=1;blank_actor_y.step=0.5;blank_actor_y.custom_minimum_size.x=90;tools.add_child(blank_actor_y)
		_button(tools,"Use selected map cell",_blank_actor_use_cell);_button(tools,"Place source reference",func():_apply_blank_actor(false));_button(tools,"Move selected reference",func():_apply_blank_actor(true));_button(tools,"Remove selected reference",_remove_blank_actor)
		_load_blank_actor_source(0)
	_refresh_blank_actor_placements();_blank_actor_use_cell();blank_actor_dialog.popup_centered()

func _load_blank_actor_source(id:int)->void:
	blank_actor_library.clear();blank_actor_library_rows.clear();blank_actor_library_selected=-1
	var donor:=Codec.read_original(media_root,id);if not donor.ok:blank_actor_info.text=donor.error;return
	var info:=Program.inspect(donor);if not info.get("ok",false) or not info.get("setup_inventory",{}).get("ok",false):blank_actor_info.text="Unresolved source setup stream; read-only.";return
	for r:Dictionary in info.setup_inventory.records:
		if int(r.type) not in [1,9] or not r.has_all(["x","y","source_address"]):continue
		var row:=r.duplicate(true);row.area=id;row.offset=int(r.source_address)-int(info.setup);row.source_sha256=donor.source_sha256;blank_actor_library_rows.append(row)
		var frame:=grid.actor_frame_preview(row,true)
		blank_actor_library.add_item("%04X | type %X | scene %X | (%0.1f,%0.1f)"%[row.offset,row.type,row.get("scene_record",0),row.x,row.y],frame.get("texture",null))
	blank_actor_info.text="%d source records. Pick one and an open draft position. Verified initial source sprites preview graphically; other records retain explicit markers. Original scripts and conditions remain referenced, not executed."%blank_actor_library_rows.size()

func _select_blank_actor_source(index:int)->void:
	blank_actor_library_selected=index;var r:Dictionary=blank_actor_library_rows[index]
	var frame:=grid.actor_frame_preview(r,true)
	blank_actor_info.text="AREA%03d record %04X | type %X | source facing %X | %s. %s. Standalone reference only; runtime activation deferred."%[r.area,r.offset,r.type,r.get("facing",0),"; ".join(r.conditions) if not r.conditions.is_empty() else "Unconditional source setup","Verified initial source sprite" if frame.ok else "Marker: "+str(frame.reason)]

func _refresh_blank_actor_placements()->void:
	if blank_actor_dialog==null:return
	blank_actor_placed.clear();blank_actor_selected=-1
	if int(document.get("version",0))<7 or int(document.get("target_area",-1))!=Codec.Blank.CUSTOM_SLOT:blank_actor_dialog.hide();return
	var dims:=Codec.Blank.dimensions(document,source);blank_actor_x.max_value=dims.x-2;blank_actor_y.max_value=dims.y-2
	for r:Dictionary in grid.source.get("editor_actor_refs",[]):
		var frame:=grid.actor_frame_preview(r,true)
		blank_actor_placed.add_item("AREA%03d:%04X | (%0.1f,%0.1f) | type %X"%[r.area,r.offset,float(r.x2)/2,float(r.y2)/2,r.type],frame.get("texture",null))

func _select_blank_actor_placement(index:int)->void:
	blank_actor_selected=index;var r:Dictionary=grid.source.editor_actor_refs[index];blank_actor_x.value=float(r.x2)/2;blank_actor_y.value=float(r.y2)/2
	var frame:=grid.actor_frame_preview(r,true)
	blank_actor_info.text="Placed AREA%03d:%04X | %s. %s; authoring reference, not a live NPC."%[r.area,r.offset,"; ".join(r.conditions) if not r.conditions.is_empty() else "Unconditional source setup","Verified initial source sprite" if frame.ok else "Marker: "+str(frame.reason)]

func _blank_actor_use_cell()->void:
	if selector.x>0 and selector.y>0:blank_actor_x.value=selector.x;blank_actor_y.value=selector.y

func _apply_blank_actor(move:bool)->void:
	var index:=blank_actor_selected if move else blank_actor_library_selected
	var rows:Array=grid.source.get("editor_actor_refs",[]) if move else blank_actor_library_rows
	if index<0 or index>=rows.size():blank_actor_info.text="Select an actor reference first.";return
	var row:Dictionary=rows[index];var result:=Codec.edit_blank_actor_ref(document,source,int(row.area),int(row.offset),int(blank_actor_x.value*2),int(blank_actor_y.value*2),index if move else -1)
	_accept_blank_actor_edit(result,"Moved reference" if move else "Placed reference")

func _remove_blank_actor()->void:
	_accept_blank_actor_edit(Codec.remove_blank_actor_ref(document,source,blank_actor_selected),"Removed reference")

func _accept_blank_actor_edit(result:Dictionary,message:String)->void:
	if not result.ok:blank_actor_info.text=result.error;return
	if result.document==document:return
	undo_stack.append(_history_state());redo_stack.clear();document=result.document;dirty=true;_show_map()
	blank_actor_info.text=message+". Reference metadata only; native runtime activation deferred."
	status.text=blank_actor_info.text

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
		row["editable"]=info.get("ok",false) and info.get("setup_inventory",{}).get("ok",false) and not info.get("preview_bytes",PackedByteArray()).is_empty() and record.type in [1,9]
		var move:Dictionary=changes.get(row.offset,{})
		row["current_x"]=float(move.get("x2",record.x*2))/2.0
		row["current_y"]=float(move.get("y2",record.y*2))/2.0
		actor_rows.append(row)
		var state:=grid.setup_status(row)
		var preview:="candidate" if state==1 else ("inactive" if state==0 else "unknown")
		var frame:=grid.actor_frame_preview(row)
		actor_list.add_item("%04X | type %X | (%0.1f, %0.1f) | %s | %s" % [row.offset,row.type,row.current_x,row.current_y,"editable" if row.editable else "read-only",preview],frame.get("texture",null))
	actor_status.text="Select a stable source setup record. Source-proven no-route actors and searchable objects can be relocated; original conditions, flags and scripts are preserved."+(" Native runtime qualification is deferred for this area." if int(source.area) not in [0,9,23] else "")
	actor_inputs[0].max_value=source.width-2
	actor_inputs[1].max_value=source.height-2

func _select_actor(index:int)->void:
	actor_selected=index
	var row:Dictionary=actor_rows[index]
	actor_inputs[0].value=row.current_x
	actor_inputs[1].value=row.current_y
	for input in actor_inputs: input.editable=row.editable
	actor_status.text="Record 0x%08X | scene %s | native setup type %X\nOriginal: (%0.1f, %0.1f)\n%s" % [row.source_address,str(row.get("scene_record","table row")),row.type,row.x,row.y,"; ".join(row.conditions) if not row.conditions.is_empty() else "Unconditional setup; actor itself may have native flag-dependent behavior."]
	var frame:=grid.actor_frame_preview(row)
	actor_status.text+="\n"+("Verified initial source sprite (static)" if frame.ok else "Marker: "+str(frame.reason))
	if int(source.area) not in [0,9,23]:actor_status.text+="\nStandalone authoring only; native runtime qualification is deferred."

func _move_selected_actor(restore:bool)->void:
	if actor_selected<0 or actor_selected>=actor_rows.size(): return
	var row:Dictionary=actor_rows[actor_selected]
	if not row.editable:
		actor_status.text="This setup type or unresolved setup stream is read-only."
		return
	var x2:=int((row.x if restore else actor_inputs[0].value)*2)
	var y2:=int((row.y if restore else actor_inputs[1].value)*2)
	var result:=Codec.move_actor(document,source,row.offset,x2,y2)
	if not result.ok:
		actor_status.text=result.error
		return
	if result.document==document: return
	undo_stack.append(_history_state())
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


func _build_asset_dock()->void:
	var label:=Label.new()
	label.text="Asset palette"
	asset_dock.add_child(label)
	asset_area=OptionButton.new()
	for id in 200:asset_area.add_item("AREA%03d"%id,id)
	asset_area.item_selected.connect(_load_assets)
	asset_dock.add_child(asset_area)
	asset_search=LineEdit.new()
	asset_search.placeholder_text="Search assets / composites / prefabs"
	asset_search.text_changed.connect(func(_text):_filter_assets())
	asset_dock.add_child(asset_search)
	asset_category=OptionButton.new()
	for name in ["All assets","Raw terrain (advanced)","Wall links","Scene quads","Billboards","Composites","Native vegetation","Animated scene quads","Composite sheets (2D)","Terrain autotiles","Whole native objects (3D)","Native 3D fixtures (all areas)","Construction prefabs","Construction surfaces"]:asset_category.add_item(name)
	asset_category.item_selected.connect(func(_index):_filter_assets())
	asset_category.select(9)
	asset_dock.add_child(asset_category)
	saved_swatches=MenuButton.new();saved_swatches.text="Saved swatches"
	saved_swatches.tooltip_text="Pin source-bound materials or whole native objects and return to them from any AREA."
	asset_dock.add_child(saved_swatches)
	var popup:=saved_swatches.get_popup()
	remove_swatches=PopupMenu.new();remove_swatches.name="RemoveSavedSwatch";popup.add_child(remove_swatches)
	popup.about_to_popup.connect(_refresh_saved_swatches)
	popup.id_pressed.connect(_saved_swatch_command)
	remove_swatches.id_pressed.connect(_remove_saved_swatch)
	floor_transform=OptionButton.new()
	for transform_label in ["Original orientation","Rotate 90°","Rotate 180°","Rotate 270°","Mirror horizontal","Mirror anti-diagonal","Mirror vertical","Mirror diagonal"]:floor_transform.add_item(transform_label)
	floor_transform.tooltip_text="Raw terrain only: derive a missing tile from verified local disc art. Custom AREA200 only."
	floor_transform.visible=false
	floor_transform.item_selected.connect(func(_index):_floor_transform_preview())
	asset_dock.add_child(floor_transform)
	asset_list=ItemList.new()
	asset_list.size_flags_vertical=Control.SIZE_EXPAND_FILL
	asset_list.max_columns=4
	asset_list.fixed_icon_size=Vector2i(48,48)
	asset_list.fixed_column_width=96
	asset_list.max_text_lines=2
	asset_list.icon_mode=ItemList.ICON_MODE_TOP
	asset_list.item_selected.connect(_asset_selected)
	asset_list.item_activated.connect(_asset_activated)
	asset_list.tooltip_text="Double-click an asset to activate its matching canvas tool, then click or drag on the map."
	asset_dock.add_child(asset_list)
	fixture_palette=preload("res://fixture_palette.gd").new();add_child(fixture_palette);fixture_palette.thumbnail_ready.connect(_fixture_thumbnail_ready)
	asset_status=Label.new()
	asset_status.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART
	asset_status.text="Load original media to browse."
	asset_dock.add_child(asset_status)
	auto_buttons=HBoxContainer.new()
	asset_dock.add_child(auto_buttons)
	_button(auto_buttons,"Set ground",func():_set_autotile_anchor(false))
	_button(auto_buttons,"Set path",func():_set_autotile_anchor(true))
	_button(auto_buttons,"Rules",_show_autotile_rules)
	auto_status=Label.new()
	auto_status.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART
	auto_status.text="Autotile: choose a ground and path swatch."
	asset_dock.add_child(auto_status)
	var object_buttons:=HBoxContainer.new()
	asset_dock.add_child(object_buttons)
	composite_builder_button=_button(object_buttons,"Composite builder",_show_composite)
	place_selected_button=_button(object_buttons,"Place selected",_place_saved_composite)
	place_selected_button.disabled=true
	var library_buttons:=HBoxContainer.new()
	asset_dock.add_child(library_buttons)
	composite_folder_button=_button(library_buttons,"Library folder",_choose_composite_folder)
	_button(library_buttons,"Refresh",_refresh_asset_libraries)
	composite_folder=_dialog(FileDialog.FILE_MODE_OPEN_DIR,"Add existing composite library folder")
	composite_folder.dir_selected.connect(func(folder):preferences.remember_folder(folder);_refresh_composite_library())
	placements_list=OptionButton.new()
	placements_list.add_item("No placed composites")
	placements_list.disabled=true
	asset_dock.add_child(placements_list)
	var buttons:=HBoxContainer.new()
	asset_dock.add_child(buttons)
	_button(buttons,"Move here",func():_edit_placement(false))
	_button(buttons,"Remove",func():_edit_placement(true))
	_button(asset_dock,"Visibility condition...",_edit_placement_condition)

# Favorites contain source identity only, not the sampled image or a copy of
# any map. Switching palettes uses the same activation path as double-click.
func _current_swatch_bookmark()->Dictionary:
	return SwatchFavorites.from_row(asset_source,_selected_asset(),asset_category.selected)
func _refresh_saved_swatches()->void:
	var popup:=saved_swatches.get_popup();popup.clear();remove_swatches.clear()
	var rows:=preferences.saved_swatches();var selected:=_current_swatch_bookmark()
	var current:=SwatchFavorites.find(rows,selected)
	popup.add_item("Pin selected swatch" if current<0 else "Unpin selected swatch",0)
	popup.set_item_disabled(0,selected.is_empty())
	popup.add_submenu_item("Remove a saved swatch",remove_swatches.name,1)
	popup.set_item_disabled(1,rows.is_empty())
	popup.add_separator()
	if rows.is_empty():
		popup.add_item("No saved swatches yet",2);popup.set_item_disabled(popup.item_count-1,true)
	for i in rows.size():
		var label:="AREA%03d | %s"%[int(rows[i].area),str(rows[i].label)]
		popup.add_item(label,i+10);remove_swatches.add_item(label,i+10)
func _saved_swatch_command(id:int)->void:
	if id==0:
		var ref:=_current_swatch_bookmark()
		if ref.is_empty():return
		var rows:=preferences.saved_swatches();var at:=SwatchFavorites.find(rows,ref)
		if at<0:
			rows.append(ref);status.text="Saved source swatch: "+ref.label
		else:
			rows.remove_at(at);status.text="Removed saved swatch: "+ref.label
		preferences.set_saved_swatches(rows);return
	if id<10:return
	var rows:=preferences.saved_swatches()
	if id-10>=rows.size():return
	_activate_saved_swatch(rows[id-10])
func _remove_saved_swatch(id:int)->void:
	var rows:=preferences.saved_swatches()
	if id<10 or id-10>=rows.size():return
	var removed:Dictionary=rows[id-10];rows.remove_at(id-10);preferences.set_saved_swatches(rows)
	status.text="Removed saved swatch: "+removed.label
func _activate_saved_swatch(bookmark:Dictionary)->bool:
	if not SwatchFavorites.valid(bookmark) or media_root.is_empty():return false
	var area:int=bookmark.area
	var donor:Dictionary=asset_source if int(asset_source.get("area",-1))==area else Codec.read_original(media_root,area)
	if not donor.get("ok",false) or donor.get("source_sha256","")!=bookmark.sha:
		status.text="Saved swatch source differs or is missing. Choose compatible original media.";return false
	asset_search.text="";asset_area.select(area);asset_category.select(int(bookmark.palette))
	if int(asset_source.get("area",-1))!=area:_load_assets(area)
	else:_filter_assets()
	for i in asset_list.item_count:
		var candidate:=SwatchFavorites.from_row(asset_source,asset_list.get_item_metadata(i),asset_category.selected)
		if SwatchFavorites.same(bookmark,candidate):
			asset_list.select(i);asset_list.ensure_current_is_visible();_asset_activated(i)
			return true
	status.text="Saved swatch is no longer available in its verified native palette.";return false

func _show_cross_blend()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Cross-AREA terrain blend is for custom AREA200 only.";return
	if cross_blend_window==null:
		cross_blend_window=Window.new();cross_blend_window.title="Opaque cross-AREA terrain blend";cross_blend_window.size=Vector2i(700,500);cross_blend_window.min_size=Vector2i(650,450);add_child(cross_blend_window)
		cross_blend_window.close_requested.connect(func():cross_blend_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);cross_blend_window.add_child(box)
		var help:=Label.new();help.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;help.text="Select each Terrain autotile in the asset palette, then capture it below. Save pairs to reuse them together during live painting. Unsaved current choices also work. At shared material junctions, an existing valid recipe wins; otherwise earlier enabled pairs have priority. The first material forms the blended outside edge; the second remains the foreground. The source-derived opaque shapes keep your existing geometry and source art. These reference-only recipes are supported by the custom ONLINE renderer only; original AREAs are unchanged.";box.add_child(help)
		for i in 2:
			var row:=HBoxContainer.new();box.add_child(row)
			var who:=i
			_button(row,"Capture background" if i==0 else "Capture foreground",func():_capture_cross_blend(who))
			var label:=Label.new();label.text="Not selected";label.size_flags_horizontal=Control.SIZE_EXPAND_FILL;label.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;row.add_child(label);cross_blend_labels.append(label)
		cross_blend_region=CheckButton.new();cross_blend_region.text="Use selected map region if present";cross_blend_region.button_pressed=true;box.add_child(cross_blend_region)
		cross_blend_live=CheckButton.new();cross_blend_live.text="Live blend while painting or erasing";cross_blend_live.button_pressed=cross_blend_live_enabled;box.add_child(cross_blend_live)
		cross_blend_live.toggled.connect(_toggle_cross_blend_live)
		var bank_row:=HBoxContainer.new();box.add_child(bank_row)
		cross_pair_select=OptionButton.new();cross_pair_select.size_flags_horizontal=Control.SIZE_EXPAND_FILL;bank_row.add_child(cross_pair_select)
		cross_pair_select.item_selected.connect(func(i):_cross_pair_selection_changed(i))
		_button(bank_row,"Save current pair",_save_cross_pair)
		var bank_buttons:=HBoxContainer.new();box.add_child(bank_buttons)
		_button(bank_buttons,"Load selected",_load_cross_pair)
		cross_pair_toggle=_button(bank_buttons,"Enable/disable",_toggle_saved_cross_pair)
		_button(bank_buttons,"Higher priority",_raise_cross_pair)
		_button(bank_buttons,"Remove pair",_remove_cross_pair)

		var buttons:=HBoxContainer.new();box.add_child(buttons)
		_button(buttons,"Apply or refresh blend",_apply_cross_blend)
		_button(buttons,"Clear blend recipes",_clear_cross_blend)
		cross_blend_status=Label.new();cross_blend_status.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(cross_blend_status)
	for i in 2:cross_blend_labels[i].text="Not selected" if cross_blend_choices[i].is_empty() else "AREA%03d | %s"%[cross_blend_choices[i].area,cross_blend_choices[i].label]
	cross_blend_live.set_pressed_no_signal(cross_blend_live_enabled)
	_refresh_cross_pair_bank()
	cross_blend_window.popup_centered(Vector2i(700,500))
func _capture_cross_blend(which:int)->void:
	var choice:Dictionary=load("res://cross_area_blend.gd").material_choice(asset_source,_selected_asset())
	if choice.is_empty():cross_blend_status.text="Select a verified ordinary Terrain autotile first.";return
	cross_blend_choices[which]=choice;cross_blend_labels[which].text="AREA%03d | %s"%[choice.area,choice.label];cross_blend_status.text="Captured source material by original fingerprint."
	if _active_cross_pairs().is_empty():
		cross_blend_live_enabled=false;cross_blend_live.set_pressed_no_signal(false)
	preferences.remember_cross_blend(cross_blend_choices,cross_blend_live_enabled,cross_pair_bank)

func _cross_blend_pair_ready()->bool:
	return not cross_blend_choices[0].is_empty() and not cross_blend_choices[1].is_empty() and int(cross_blend_choices[0].area)!=int(cross_blend_choices[1].area)

func _toggle_cross_blend_live(enabled:bool)->void:
	cross_blend_live_enabled=enabled and not _active_cross_pairs().is_empty()
	cross_blend_live.set_pressed_no_signal(cross_blend_live_enabled)
	cross_blend_status.text="Live blending: ordinary brush strokes reflow all enabled pairs in one undo." if cross_blend_live_enabled else ("Capture two different native terrain sources first." if enabled else "Live blending disabled; existing recipes retained.")
	preferences.remember_cross_blend(cross_blend_choices,cross_blend_live_enabled,cross_pair_bank)

func _active_cross_pairs()->Array:
	var result:Array=[];var current_key:=CrossPairs.key(cross_blend_choices) if _cross_blend_pair_ready() else ""
	var registered:=false
	for entry:Dictionary in cross_pair_bank:
		if CrossPairs.key(entry.choices)==current_key:registered=true
		if bool(entry.enabled):result.append(entry.choices)
	if not registered and not current_key.is_empty():result.append(cross_blend_choices)
	return result

func _refresh_cross_pair_bank(select:int=-1)->void:
	if not is_instance_valid(cross_pair_select):return
	var previous:=cross_pair_select.selected
	cross_pair_select.clear()
	for i in cross_pair_bank.size():
		var row:Dictionary=cross_pair_bank[i];var a:Dictionary=row.choices[0];var b:Dictionary=row.choices[1]
		cross_pair_select.add_item("%s %02d | AREA%03d %s → AREA%03d %s"%["ON" if row.enabled else "OFF",i+1,a.area,a.label,b.area,b.label],i)
	if not cross_pair_bank.is_empty():cross_pair_select.select(clampi(previous if select<0 else select,0,cross_pair_bank.size()-1))
	_cross_pair_selection_changed(cross_pair_select.selected)

func _cross_pair_selection_changed(i:int)->void:
	if is_instance_valid(cross_pair_toggle):
		cross_pair_toggle.text="Disable selected" if i>=0 and i<cross_pair_bank.size() and cross_pair_bank[i].enabled else "Enable selected"
		cross_pair_toggle.disabled=i<0 or i>=cross_pair_bank.size()

func _save_cross_pair()->void:
	if not _cross_blend_pair_ready():cross_blend_status.text="Capture two different native materials first.";return
	var k:=CrossPairs.key(cross_blend_choices)
	for i in cross_pair_bank.size():
		if CrossPairs.key(cross_pair_bank[i].choices)==k:_refresh_cross_pair_bank(i);cross_blend_status.text="Already saved.";return
	cross_pair_bank.append({"choices":cross_blend_choices.duplicate(true),"enabled":true})
	_refresh_cross_pair_bank(cross_pair_bank.size()-1)
	preferences.remember_cross_blend(cross_blend_choices,cross_blend_live_enabled,cross_pair_bank)
	cross_blend_status.text="Saved and enabled source pair. List order sets priority for new junctions."

func _load_cross_pair()->void:
	var i:=cross_pair_select.selected
	if i<0 or i>=cross_pair_bank.size():return
	cross_blend_choices.assign(cross_pair_bank[i].choices.duplicate(true))
	for j in 2:cross_blend_labels[j].text="AREA%03d | %s"%[cross_blend_choices[j].area,cross_blend_choices[j].label]
	preferences.remember_cross_blend(cross_blend_choices,cross_blend_live_enabled,cross_pair_bank)
	cross_blend_status.text="Loaded saved pair; enabled list unchanged."

func _toggle_saved_cross_pair()->void:
	var i:=cross_pair_select.selected
	if i<0 or i>=cross_pair_bank.size():return
	cross_pair_bank[i].enabled=not bool(cross_pair_bank[i].enabled)
	_refresh_cross_pair_bank(i)
	if _active_cross_pairs().is_empty():cross_blend_live_enabled=false;cross_blend_live.set_pressed_no_signal(false)
	preferences.remember_cross_blend(cross_blend_choices,cross_blend_live_enabled,cross_pair_bank)
	cross_blend_status.text="Pair updated; existing painted recipes retained."

func _raise_cross_pair()->void:
	var i:=cross_pair_select.selected
	if i<=0 or i>=cross_pair_bank.size():return
	var row:Dictionary=cross_pair_bank.pop_at(i);cross_pair_bank.insert(i-1,row)
	_refresh_cross_pair_bank(i-1);preferences.remember_cross_blend(cross_blend_choices,cross_blend_live_enabled,cross_pair_bank)
	cross_blend_status.text="Priority updated for new transitions."

func _remove_cross_pair()->void:
	var i:=cross_pair_select.selected
	if i<0 or i>=cross_pair_bank.size():return
	if CrossPairs.key(cross_pair_bank[i].choices)==CrossPairs.key(cross_blend_choices):
		cross_blend_choices=[{},{}]
		for label:Label in cross_blend_labels:label.text="Not selected"
	cross_pair_bank.remove_at(i);_refresh_cross_pair_bank()
	if _active_cross_pairs().is_empty():cross_blend_live_enabled=false;cross_blend_live.set_pressed_no_signal(false)
	preferences.remember_cross_blend(cross_blend_choices,cross_blend_live_enabled,cross_pair_bank)
	cross_blend_status.text="Saved pair removed. Painted recipes were not removed."

func _restore_cross_blend_preset()->void:
	cross_blend_choices=[{},{}];cross_blend_live_enabled=false;cross_pair_bank.clear()
	cross_blend_junctions.clear();cross_blend_junction_doc={}
	var preset:=preferences.cross_blend_preset()
	var choices:Variant=preset.get("choices",[])
	if choices is Array and choices.size()==2:
		for i in 2:
			if CrossPairs.valid_choice(media_root,choices[i]):cross_blend_choices[i]=choices[i].duplicate(true)
	var bank:Variant=preset.get("pairs",[])
	if bank is Array:
		var seen:Dictionary={}
		for row in bank:
			if not row is Dictionary or not CrossPairs.valid_pair(media_root,row.get("choices",[])):continue
			var k:=CrossPairs.key(row.choices)
			if seen.has(k):continue
			seen[k]=true;cross_pair_bank.append({"choices":row.choices.duplicate(true),"enabled":bool(row.get("enabled",false))})
	cross_blend_live_enabled=bool(preset.get("enabled",false)) and not _active_cross_pairs().is_empty()
	_refresh_cross_pair_bank()

func _live_cross_blend(result:Dictionary)->Dictionary:
	if not cross_blend_live_enabled or not result.ok or int(document.get("target_area",-1))!=200:return result
	var pairs:=_active_cross_pairs()
	if pairs.is_empty():return result
	var adjusted:=CrossPairs.reflow(document,result.document,source,pairs)
	if not adjusted.ok:
		result.live_blend_notice=" Live blend skipped: "+str(adjusted.error)
		return result
	if adjusted.changed:
		result.document=adjusted.document;result.bundle=adjusted.bundle
		result.live_blend_notice=" %d cross-AREA fringe references updated."%int(adjusted.get("ref_changes",0))
	if cross_blend_junction_doc!=document:cross_blend_junctions.clear()
	for p in adjusted.get("checked_region",{}):cross_blend_junctions.erase(p)
	cross_blend_junctions.merge(adjusted.get("junctions",{}),true);cross_blend_junction_doc=result.document
	if not cross_blend_junctions.is_empty():
		var positions:Array=cross_blend_junctions.keys()
		result.live_blend_notice=result.get("live_blend_notice","")+" %d shared-material junction(s); review highlighted construction issues."%positions.size()
	if result.document==document:result.changed=0
	return result

func _cross_blend_selection()->Array:
	return grid.region.duplicate() if cross_blend_region.button_pressed else []
func _apply_cross_blend()->void:
	var result:Dictionary=load("res://cross_area_blend.gd").plan(document,source,cross_blend_choices[0],cross_blend_choices[1],_cross_blend_selection())
	if not result.ok:cross_blend_status.text=result.error;return
	_accept_blank(result)
	cross_blend_status.text="%d blended fringe cells; %d unsupported enclosed or unavailable edges retained. %s Custom ONLINE only."%[result.blended,result.skipped,"One undo." if result.changed else "No change."]
	status.text=cross_blend_status.text
func _clear_cross_blend()->void:
	var result:Dictionary=load("res://cross_area_blend.gd").clear(document,source,_cross_blend_selection())
	if not result.ok:cross_blend_status.text=result.error;return
	_accept_blank(result);cross_blend_status.text="Restored %d original background references."%result.changed;status.text=cross_blend_status.text

func _show_assets()->void:
	if media_root.is_empty():
		status.text="Select original media first."
		return
	asset_dock.show()
	asset_area.select(int(source.get("area",0)))
	_load_assets(asset_area.selected)

func _load_assets(index:int)->void:
	asset_list.clear()
	asset_inventory.clear()
	native_composite_library.clear()
	native_mesh_library.clear()
	native_mesh_loaded=false
	smart_ground=null
	asset_source=Codec.read_original(media_root,index)
	if not asset_source.ok:
		asset_status.text=asset_source.error
		if workbench_window!=null and workbench_window.visible:_workbench_context()
		return
	asset_decoder=Grid.NativeTiles.new(asset_source)
	asset_inventory=preload("res://asset_inventory.gd").build(asset_source)
	native_composite_library=CompositeLibrary.native_rows(asset_source,asset_inventory,asset_decoder)
	asset_status.text="AREA%03d: %d fragments | %d native composites | %d saved."%[index,asset_inventory.size(),native_composite_library.size(),composite_library.size()]
	_filter_assets()

func _filter_assets()->void:
	asset_list.clear()
	if workbench_window!=null and workbench_window.visible:_workbench_context()
	place_selected_button.disabled=true;place_selected_button.text="Place selected"
	if media_root.is_empty():return
	var query:=asset_search.text.strip_edges().to_lower()
	var category:=asset_category.selected
	floor_transform.visible=category==1
	floor_transform.select(0)
	asset_area.disabled=category in [11,12]
	composite_builder_button.visible=category!=12;composite_folder_button.visible=category!=12
	if category==12:place_selected_button.disabled=false;place_selected_button.text="Prefab library"
	asset_list.fixed_icon_size=Vector2i(64,64) if category==11 else Vector2i(48,48)
	asset_list.fixed_column_width=0 if category==12 else 96
	asset_list.max_columns=1 if category==12 else 2 if category==11 else 4
	asset_list.icon_mode=ItemList.ICON_MODE_LEFT if category==12 else ItemList.ICON_MODE_TOP
	fixture_palette.request([])
	if category==12:
		auto_buttons.hide();auto_status.hide()
		if grid.tool_mode in [1,2,3,4,5,6,7,8,9,10,11]:tool_selector.select(0);_set_canvas_tool(0)
		_filter_prefab_palette(query)
		return
	if category==11:
		auto_buttons.hide();auto_status.hide()
		if grid.tool_mode in [1,2,3,4,5,6,7,8,9,10,11]:tool_selector.select(0);_set_canvas_tool(0)
		_filter_fixture_palette(query,-1)
		return
	auto_buttons.visible=category not in [9,13]
	auto_status.visible=category not in [9,13]
	if category in [9,13]:
		if asset_decoder==null or not asset_source.get("ok",false):return
		if smart_ground==null:
			smart_ground=SmartGround.new(asset_source,asset_decoder)
			smart_ground.ground_intent=terrain_intent
		for original_ref:Dictionary in smart_ground.palette:
			var ref:Dictionary=original_ref.duplicate()
			var role:String=ref.get("fixture_role","")
			if category==9 and not role.is_empty():continue
			if category==13 and role!="structural":continue
			var label:String=ref.get("short_name",ref.name)
			var phase_icon:Texture2D=smart_ground.native_detail.palette_preview(smart_ground,int(ref.family))
			if phase_icon!=null:
				ref.name+=" (pattern)"
				var pattern:Dictionary=smart_ground.native_detail.learn(smart_ground,int(ref.family))
				label=("%s %03d")%["Weave" if int(pattern.get("phase_count",2))==2 else "Pattern",int(ref.family)+1]
				ref.thumbnail=phase_icon
				ref.source_role=ref.get("source_role","walkable ground")+"; verified two-by-two native floor pattern"
			if not query.is_empty() and not (ref.name+" AREA%03d"%ref.area).to_lower().contains(query):continue
			var i:=asset_list.add_item(label,ref.thumbnail)
			asset_list.set_item_metadata(i,ref)
			asset_list.set_item_tooltip(i,"%s | AREA%03d\n%d native variants; %d transition patterns\n%s\nClick a material, then paint. Neighboring tile corners auto-blend."%[ref.name,ref.area,ref.variants.size() if ref.variants is Array else int(ref.variants),ref.transitions.size() if ref.transitions is Array else int(ref.transitions),ref.get("source_role","unclassified")])
		asset_status.text=("AREA%03d: %d smart ground materials. Select a swatch to paint." if category==9 else "AREA%03d: %d source-proven construction surface materials.")%[asset_source.area,asset_list.item_count]
		return
	if asset_decoder!=null and category not in [5,8,9,10]:
		var rows:Array=preload("res://vegetation_collision.gd").palette(asset_source,asset_inventory) if category==6 and int(document.get("target_area",-1))==200 else asset_inventory
		for ref:Dictionary in rows:
			if category>0 and ref.category!=category:continue
			if not query.is_empty() and not ref.name.to_lower().contains(query):continue
			var uv:Array[Vector2i]=[]
			if ref.has("preview_uv"):uv.assign(ref.preview_uv)
			var texture:=asset_decoder.texture_word(int(ref.get("preview_word",ref.word)),uv,-1,int(ref.category) in [1,2])
			var invisible_floor:bool=not texture and int(ref.category)==1
			if invisible_floor:texture=asset_decoder.floor_texture_word(int(ref.word))
			if not texture:continue
			var item:=asset_list.add_item(ref.name+(" (transparent)" if invisible_floor else ""),texture)
			asset_list.set_item_metadata(item,ref)
	if category in [0,5]:
		for ref:Dictionary in composite_library:
			var text_label:String=ref.name
			if not query.is_empty() and not (text_label.to_lower()+" "+str(ref.path).get_file().to_lower()).contains(query):continue
			var index:=asset_list.add_item(text_label,ref.thumbnail)
			asset_list.set_item_metadata(index,ref)
			asset_list.set_item_tooltip(index,"Composite: "+text_label+"\n"+ref.path.get_file())

	if category in [0,8]:
		for ref:Dictionary in native_composite_library:
			if not query.is_empty() and not ref.name.to_lower().contains(query):continue
			var label:String=ref.name.trim_prefix("AREA%03d "%asset_source.area).split(" (")[0]
			var index:=asset_list.add_item(label,ref.thumbnail)
			asset_list.set_item_metadata(index,ref)
			asset_list.set_item_tooltip(index,"%s | %d pieces\nSource-derived sheet, leftmost origin. Edit or place as a standard composite panel."%[ref.name,ref.template.pieces.size()])

	if category in [0,10] and asset_source.get("ok",false):
		if not native_mesh_loaded:
			native_mesh_library=CompositeLibrary.mesh_rows(asset_source,asset_inventory,asset_decoder)
			native_mesh_loaded=true
		for ref:Dictionary in native_mesh_library:
			if not query.is_empty() and not ref.name.to_lower().contains(query):continue
			var label:String=ref.name.trim_prefix("AREA%03d "%asset_source.area)
			var index:=asset_list.add_item(label,ref.thumbnail)
			asset_list.set_item_metadata(index,ref)
			asset_list.set_item_tooltip(index,"%s | %d original faces\nFull native geometry, with verified depth and source collision footprint."%[ref.name,ref.template.pieces.size()])
		if category==10:asset_status.text="AREA%03d: %d complete 3D geometry objects."%[asset_source.area,native_mesh_library.size()]
	if category==0 and asset_source.get("ok",false):_filter_fixture_palette(query,int(asset_source.area))
	if category==0:_filter_prefab_palette(query)

# The list is names/paths only, not decoded native art. Read and verify just
# the selected construction, while search edits reuse this small index.
func _scan_prefab_palette()->void:
	prefab_palette_files.clear()
	var folder:=preferences.prefab_library()
	var dir:=DirAccess.open(folder)
	if dir==null:return
	for file in dir.get_files():
		if file.to_lower().ends_with(Prefab.EXTENSION) and not dir.is_link(file):prefab_palette_files.append(folder.path_join(file))
	prefab_palette_files.sort()

func _filter_prefab_palette(query:String)->void:
	var count:=0
	for file:String in prefab_palette_files:
		var name:=file.get_file().trim_suffix(Prefab.EXTENSION)
		if not query.is_empty() and not (name+" prefab construction").to_lower().contains(query):continue
		var i:=asset_list.add_item(name)
		asset_list.set_item_metadata(i,{"kind":"prefab","name":name,"path":file})
		asset_list.set_item_tooltip(i,"Saved construction prefab: "+name+"\nClick to load the actual textured stamp. Use Prefab options for rotation and elevation.")
		count+=1
	if asset_category.selected==12:asset_status.text="%d saved construction prefabs. Select one to stamp; Prefab options adjusts placement."%count if count else "No matching saved construction prefabs. Capture and save a region from Edit > Construction prefabs."

func _filter_fixture_palette(query:String,area:int)->void:
	var results:Array=[]
	for ref in fixture_palette.rows(area):
		if not fixture_palette.matches(ref,query):continue
		var i:=asset_list.add_item(fixture_palette.short_label(ref) if area<0 else ref.name,fixture_palette.icon(ref))
		asset_list.set_item_metadata(i,ref)
		asset_list.set_item_tooltip(i,"%s | %d faces | %d record(s)\n%s\nDouble-click to configure, then choose a map anchor."%[ref.name,ref.parts,ref.members,"Static angled geometry" if ref.period==1 else "%d-tick native rotation"%ref.period])
		results.append(ref)
	fixture_palette.request(results)
	if area<0:asset_status.text="%d native fixture groups from all eligible AREAs. Search area, static, rotating or model name."%results.size()

func _fixture_thumbnail_ready(key:String,texture:Texture2D)->void:
	for i in asset_list.item_count:
		var ref:Dictionary=asset_list.get_item_metadata(i)
		if ref.get("kind","")=="native_fixture" and fixture_palette.key(ref)==key:asset_list.set_item_icon(i,texture)

func _choose_composite_folder()->void:
	composite_folder.current_dir=preferences.folders()[-1]
	composite_folder.popup_centered_ratio(0.8)

func _refresh_asset_libraries()->void:
	if asset_category.selected!=12:_refresh_composite_library();return
	var selected_path:String=_selected_asset().get("path","")
	prefab_current_modified=0
	_scan_prefab_palette();_filter_assets()
	if grid.tool_mode==25 and not prefab_current_path.is_empty() and not FileAccess.file_exists(prefab_current_path):
		tool_selector.select(0);_set_canvas_tool(0)
	for index in asset_list.item_count:
		if not selected_path.is_empty() and asset_list.get_item_metadata(index).get("path","")==selected_path:
			asset_list.select(index);_asset_selected(index);return

func _refresh_composite_library()->void:
	if media_root.is_empty():return
	var selected:=asset_list.get_selected_items()
	var selected_path:=""
	if not selected.is_empty():selected_path=str(asset_list.get_item_metadata(selected[0]).get("path",""))
	DirAccess.make_dir_recursive_absolute(preferences.default_library())
	_scan_prefab_palette()
	var result:=CompositeLibrary.scan(preferences,media_root)
	composite_library.assign(result.rows)
	composite_skipped=result.skipped
	_filter_assets()
	for index in asset_list.item_count:
		if not selected_path.is_empty() and asset_list.get_item_metadata(index).get("path","")==selected_path:
			asset_list.select(index)
			_asset_selected(index)
			return
	if asset_category.selected in [9,10,12,13]:return
	asset_status.text="%d local fragments | %d native composites | %d saved%s"%[asset_inventory.size(),native_composite_library.size(),composite_library.size()," | %d invalid/unavailable skipped"%composite_skipped if composite_skipped else ""]

func _composite_saved(file:String)->void:
	preferences.remember_file(file)
	_refresh_composite_library()

func _composite_opened(file:String)->void:
	preferences.remember_file(file)
	if not composite_library.any(func(row):return str(row.path).to_lower()==file.to_lower()):
		_refresh_composite_library()

func _update_light_options(_enabled:bool=false)->void:
	natural_detail_toggle.visible=not light_toggle.button_pressed and not relief_texture_toggle.button_pressed
	var active:=grid.tool_mode==11 and light_toggle.button_pressed
	light_levels.visible=active
	paint_radius.max_value=12 if active else 5
	if active and paint_radius.value==0:paint_radius.value=6
	if active:status.text="Source lighting: choose a painted material, set center/edge brightness, then drag a light or shadow pool with a two-cell feather."

func _set_canvas_tool(index:int)->void:
	if grid.stroke_active:grid._finish_stroke()
	if grid.tool_mode in [18,19,20,21,22,25] and index!=grid.tool_mode:
		grid.paint_preview.clear();grid.floor_preview.clear();grid.paint_invalid.clear();grid.object_preview.clear();grid.queue_redraw()
	if index!=25 and prefab_hover_timer!=null:prefab_hover_timer.stop();prefab_hover_cell=Vector2i(-1,-1);prefab_hover_result.clear()
	grid.clear_placement_ghost()
	grid.tool_mode=index
	object_options.visible=index in [7,8,10]
	light_options.visible=index==11;_update_light_options()
	elevation_options.visible=index in [12,13,14,15,16,23]
	sculpt_auto_toggle.visible=index in [12,13,14,15,16];sculpt_coherent_toggle.visible=sculpt_auto_toggle.visible;native_grade_toggle.visible=index==16
	if terrain_tool_help!=null:terrain_tool_help.text="Drag to sculpt." if index in [12,13,14,15,16] else "Double-click asset to choose tool. Drag to paint."
	if elevation_options.visible:
		var absolute:=index in [14,15,23]
		elevation_label.text="End height:" if index==15 else ("Height:" if absolute else "Step:")
		elevation_value.min_value=-128 if absolute else 1
		elevation_value.max_value=127 if absolute else 255
		elevation_value.value=24 if index==23 else 4 if index==15 else (0 if index==14 else (8 if index==16 else 1))
		if index in [16,23] and paint_radius.value==0:paint_radius.value=2
	plant_solid.visible=index==10
	object_axis.disabled=index==10
	object_height.editable=index==7
	paint_radius.editable=index!=7
	var messages:=["Select a cell to inspect its properties.","Choose a terrain tile from any compatible AREA, then click and drag.","Click or drag to restore original tile art.","Choose a saved composite, then click a map cell to stamp.","Click a composite anchor to remove the object.","Set ground and path swatches, then drag to blend a path.","Drag to autotile the selected ground back into a path.","Select a Wall link, set axis and height, then drag a solid wall.","Select a scene quad or saved composite to paint decorations.","Select a Billboard swatch from any compatible AREA and drag to place native-facing sprites.","Select a Native vegetation swatch and drag to place whole trees/ferns. Solid plant uses verified original root/storage collision in custom AREA200."]
	messages.append_array(["Choose a terrain autotile material and drag.","Raise welded terrain; neighboring cells feather to a walkable slope.","Lower welded terrain; neighboring cells feather automatically.","Set a plateau height and blend neighboring slopes.","Drag from the ramp start to the end; set the end height.","Raise solid mountain sides; painted cells become nonwalkable, surrounding open terrain feathers."])
	status.text=messages[index] if index<messages.size() else "Pick a repeating floor pattern in Reference, then drag to paint." if index==17 else "Pick a masked source terrain stamp in Reference, then click the destination anchor." if index==18 else "Pick a relief / walls stamp in Reference, then click matching terrain." if index==19 else "Pick a source return rim and click draft anchor to assign explicit transport." if index==20 else "Pick supported source scenery in Reference, then click a destination anchor." if index==21 else "Pick source traversal in Reference, then click matching signed relief." if index==22 else "Select a source Wall link, set absolute cliff height, then drag on painted terrain. Matching native wall variants are chosen automatically." if index==23 else "Select a native Wall link and drag over high-side cells of existing walls. No elevation or collision changes."
	if index==23:_cliff_drops_hint()
	if index==25:status.text="Choose Construction prefabs in the asset palette (or Edit), then click its upper-left destination. Green is verified; amber is advisory/checking; red is an encoding or placement error."

func _cliff_drops_hint()->void:
	var ref:=_selected_asset()
	if ref.get("category",0)!=2 or not asset_source.get("ok",false):return
	var builder:=preload("res://cliff_builder.gd")
	var rules:=builder.learn(asset_source,int(ref.offset))
	if not rules.ok:status.text=rules.error;return
	var drops:=builder.uniform_drops(rules)
	if drops.is_empty():status.text="This wall style has no uniform drop in both directions; select another native Wall link.";return
	var base:=0
	if selector.x>=1 and grid.source.get("ok",false):
		var c:=Codec.cell(grid.source,selector.x,selector.y)
		if c.ok:base=c.corners.max()
	elevation_value.value=clampi(base+drops[0],-128,127)
	status.text="Observed uniform drops: %s. Set absolute target height relative to surrounding terrain, then drag."%str(drops)

func _selected_asset()->Dictionary:
	var selected_items:=asset_list.get_selected_items()
	return {} if selected_items.is_empty() else asset_list.get_item_metadata(selected_items[0])

func _selected_native_tile()->int:
	var ref:=_selected_asset()
	if ref.get("category",0)!=1 or asset_source.get("source_sha256","")!=source.get("source_sha256",""):return -1
	return int((int(ref.offset)-int(source.tiles))/4)

func _set_autotile_anchor(foreground:bool)->void:
	var tile:=_selected_native_tile()
	if tile<1:
		status.text="Choose a Terrain tiles swatch from the current AREA."
		return
	if foreground:auto_path=tile
	else:auto_ground=tile
	if auto_ground>0 and auto_path>0:
		autotile=Autotile.new(source,asset_decoder)
		if not autotile.learn(auto_ground,auto_path):
			status.text=autotile.error
		else:
			tool_selector.select(5)
			_set_canvas_tool(5)
			status.text="%d/16 native transition masks found. Review Rules; drag a path."%autotile.coverage
			preferences.remember_autotile(auto_source_sha,auto_ground,auto_path,autotile.manual)
	_update_autotile_rules()

func _update_autotile_rules()->void:
	stroke_preview_key.clear()
	if auto_status==null:return
	var ground_text:="unset" if auto_ground<0 else "%04X"%auto_ground
	var path_text:="unset" if auto_path<0 else "%04X"%auto_path
	var count:int=autotile.coverage if autotile else 0
	auto_status.text="Autotile: ground %s | path %s | %d/16 masks"%[ground_text,path_text,count]
	if auto_rules==null:return
	for i in 16:
		var b:=auto_rule_buttons[i]
		var label:=""
		for k in 4:
			label+="+" if i&(1<<k) else "."
			if k==1:label+="/"
		var candidates:Array=autotile.choices[i] if autotile else []
		b.text="%s   %X\n%s"%[label,i,"%d variants"%candidates.size() if not candidates.is_empty() else "Missing"]
		b.icon=null
		if not candidates.is_empty():b.icon=autotile.decoder.swatch(candidates[0].tile)

func _show_autotile_rules()->void:
	if auto_rules==null:
		auto_rules=Window.new()
		auto_rules.title="Native autotile transition rules"
		auto_rules.size=Vector2i(560,410)
		auto_rules.close_requested.connect(auto_rules.hide)
		add_child(auto_rules)
		var layout:=VBoxContainer.new()
		layout.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
		auto_rules.add_child(layout)
		var info:=Label.new()
		info.text="Four corners: + is path, . is ground. Native swatches are suggested from their colors. To correct a rule, select a terrain tile in the main palette and click its mask here."
		info.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART
		layout.add_child(info)
		var list:=GridContainer.new()
		list.columns=4
		layout.add_child(list)
		for i in 16:
			var b:=Button.new()
			b.custom_minimum_size=Vector2(130,76)
			b.icon_alignment=HORIZONTAL_ALIGNMENT_CENTER
			b.vertical_icon_alignment=VERTICAL_ALIGNMENT_TOP
			b.expand_icon=true
			b.add_theme_constant_override("icon_max_width",40)
			b.pressed.connect(_assign_autotile_rule.bind(i))
			list.add_child(b)
			auto_rule_buttons.append(b)
	_update_autotile_rules()
	auto_rules.popup_centered()

func _assign_autotile_rule(mask:int)->void:
	var tile:=_selected_native_tile()
	if autotile==null or autotile.coverage==0 or tile<1:
		status.text="Set the two autotile swatches first, then select a native tile."
		return
	if not autotile.assign(mask,tile):
		status.text="That tile cannot be assigned to this mask."
		return
	_update_autotile_rules()
	status.text="Assigned native tile %04X to transition %X."%[tile,mask]
	preferences.remember_autotile(auto_source_sha,auto_ground,auto_path,autotile.manual)

var ghost_key:Array=[]
var ghost_anchor:=Vector2i(32,32)
var ghost_data:Dictionary={}

func _selected_object_template(mode:int)->Dictionary:
	var template:Dictionary={}
	if mode==3:
		var composite_ref:=_selected_asset()
		return {"ok":true,"template":composite_ref.template.duplicate(true)} if composite_ref.get("kind","")=="composite" else {"ok":false,"error":"Select a saved composite."}
	var ref:=_selected_asset()
	var foreign_plant:bool=mode==10 and asset_source.get("source_sha256","")!=source.get("source_sha256","")
	if foreign_plant and (int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7):
		return {"ok":false,"error":"Borrowed whole native vegetation requires a custom AREA200 draft."}
	var D:=preload("res://composite_document.gd")
	if mode==8 and ref.get("kind","")=="composite":
		template=ref.template.duplicate(true)
	elif not asset_source.get("ok",false) or int(ref.get("category",0)) not in ([2] if mode==7 else ([4] if mode==9 else ([6] if mode==10 else [3,7]))):
		return {"ok":false,"error":"Select a Wall links swatch." if mode==7 else ("Select a Billboards swatch." if mode==9 else ("Select a Native vegetation swatch." if mode==10 else "Select a Scene quads/Animated scene quads swatch or saved composite."))}
	else:
		template=D.new_document()
		template.name="Wall brush" if mode==7 else ("Native billboard" if mode==9 else ("Native vegetation" if mode==10 else "Decoration brush"))
		template.width=1
		template.height=int(object_height.value) if mode==7 else 1
		template.anchor_x=0
		template.anchor_y=int(template.height)-1
		template.facing=0 if mode in [9,10] else object_axis.selected
		if mode==9:template.billboard=true
		if mode==10:
			template.vegetation=true
			if foreign_plant:template.native_vegetation=int(ref.offset)
			if int(document.get("target_area",-1))==200 and int(document.get("version",0))>=7 and plant_solid.button_pressed:
				var proof:=preload("res://vegetation_collision.gd").proof(asset_source,int(ref.offset))
				if not proof.ok:return proof
				template.native_vegetation=int(ref.offset);template.collision_width=int(proof.width)
		template.solid=mode==7 or (mode==10 and plant_solid.button_pressed)
		for y in int(template.height):
			template.pieces.append(D.ref(asset_source,ref,0,y))
	return {"ok":true,"template":template}

func _object_hover(pos:Vector2i)->void:
	if pos.x<0 or not source.get("ok",false) or int(document.get("target_area",-1))!=200:
		grid.clear_placement_ghost();return
	var ref:=_selected_asset()
	# Item metadata is immutable between palette activations. Compare the
	# actual selection and options rather than serializing every face on
	# every mouse event; a selection change invalidates the ghost below.
	var key:Array=[grid.tool_mode,ref,asset_source.get("source_sha256",""),source.source_sha256,object_height.value,object_axis.selected,plant_solid.button_pressed]
	if ghost_key!=key:
		ghost_key=key;ghost_data={}
		var selected:=_selected_object_template(grid.tool_mode)
		if selected.ok:
			var tile:=0
			for id in paint_known:
				if int(paint_known[id])&1:tile=int(id);break
			if tile>0:
				var template:Dictionary=selected.template
				# Most palette objects need only a few cells of synthetic backing.
				# Authored mesh overhangs get two spare cells in every direction;
				# source-bound native mesh and side records retain the old envelope.
				var margin:=maxi(4,maxi(int(template.collision_width),int(template.collision_height))+2)
				if template.has("native_mesh") or template.has("native_side") or template.has("native_billboard"):margin=32
				elif not template.has("authored_mesh"):margin=maxi(margin,maxi(int(template.anchor_x),int(template.width)-1-int(template.anchor_x))+2)
				margin=mini(margin,32)
				for radius:int in ([margin,32] if margin<32 else [32]):
					var draft:=Codec.Blank.new_document(source,200)
					var axis:=radius*2+2
					var anchor:=Vector2i(radius,radius)
					draft.dimensions={"width":axis,"height":axis}
					draft.artistic_override=true
					for y in range(1,axis-1):
						for x in range(1,axis-1):draft.blank_cells.append({"x":x,"y":y,"tile":tile,"solid":false})
					draft.composites=[{"x":anchor.x,"y":anchor.y,"template":template}]
					var merged:=Codec.materialize(draft,source)
					if not merged.ok:continue
					ghost_anchor=anchor
					ghost_data=Codec.Blank.layout(draft,source)
					ghost_data.bundle=merged.bundle
					ghost_data.original_bundle=source.bundle
					ghost_data.construction_groups=merged.get("construction_groups",[])
					ghost_data.borrowed=merged.borrowed
					ghost_data.borrowed_floors=merged.borrowed_floors
					ghost_data.blank_draft=true
					ghost_data.program={"exits":[],"setup_inventory":{"records":[]}}
					grid.show_placement_ghost(ghost_data,ghost_anchor,pos)
					return
	if ghost_data.is_empty():grid.clear_placement_ghost()
	else:grid.show_placement_ghost(ghost_data if not is_instance_valid(grid.placement_ghost) or grid.placement_ghost_elevation!=null else {},ghost_anchor,pos)

# Advisory design checks. Native storage and dependency errors remain errors.
func _construction_marks(doc:Dictionary,bytes:PackedByteArray)->Dictionary:
	var marks:Dictionary={}
	if int(doc.get("target_area",-1))!=200:return marks
	var layout:=Codec.Blank.layout(doc,source)
	var w:int=layout.width
	var h:int=layout.height
	for row in doc.blank_cells:
		var p:=Vector2i(row.x,row.y)
		var i:=p.y*w+p.x
		var corners:Array=[]
		for k in 4:corners.append(bytes.decode_s8(48+i*4+k))
		if not bool(row.solid) and not Codec.Blank.native_open_edges(corners):marks[p]="Steep walkable terrain"
		if bytes[layout.code+i]==0:
			for d:Vector2i in [Vector2i.RIGHT,Vector2i.DOWN]:
				var q:=p+d
				var j:int=q.y*w+q.x
				if q.x>=w-1 or q.y>=h-1 or not bytes.decode_u16(layout.grid+2*j) or bytes[layout.code+j]!=0:continue
				var indices:=[1,3] if d.x else [2,3]
				if absi(int(corners[indices[0]])-bytes.decode_s8(48+4*j))>8 or absi(int(corners[indices[1]])-bytes.decode_s8(48+4*j+(2 if d.x else 1)))>8:
					marks[p]="Large walkable terrain seam";marks[q]="Large walkable terrain seam"
	if not doc.spawn.is_empty() and not Codec.exit_destination(bytes,int(doc.spawn.x2),int(doc.spawn.y2)):
		marks[Vector2i(int(doc.spawn.x2)/2,int(doc.spawn.y2)/2)]="Blocked spawn"
	var occupied:Dictionary={}
	for placement in doc.get("composites",[]):
		var anchor:=Vector2i(placement.x,placement.y)
		var t:Dictionary=placement.template
		var footprint:Array=[Vector2i.ZERO]
		if t.has("authored_mesh"):
			footprint=preload("res://composite_native.gd").authored_cells(t)
		elif t.get("vegetation",false):footprint=[Vector2i.ZERO,Vector2i.RIGHT]
		var foundation:int=bytes.decode_s8(48+4*(anchor.y*w+anchor.x)+1)
		for delta:Vector2i in footprint:
			var p:=anchor+preload("res://native_mesh.gd").rotate_xy(delta,int(t.facing))
			if p.x<1 or p.y<1 or p.x>=w-1 or p.y>=h-1:continue
			if occupied.has(p):marks[p]="Overlapping objects or structures"
			if t.has("authored_mesh") and not t.has("authored_surface"):
				for k in 4:
					if bytes.decode_s8(48+4*(p.y*w+p.x)+k)!=foundation:marks[p]="Uneven construction foundation"
			occupied[p]=true
	return marks

var construction_warning_dialog:ConfirmationDialog
func _construction_warning(key:String,message:String,accept:Callable,alternative:Callable=Callable())->void:
	if preferences.construction_warning_muted(key):accept.call();return
	if is_instance_valid(construction_warning_dialog) and construction_warning_dialog.visible:return
	var dialog:=ConfirmationDialog.new()
	construction_warning_dialog=dialog
	dialog.title="Construction advisory"
	dialog.dialog_text=message+"\n\nYour design can be kept. This may affect appearance or walkability."
	dialog.ok_button_text="Keep my design"
	var mute:=CheckBox.new()
	mute.text="Don't show this warning again"
	dialog.add_child(mute)
	add_child(dialog)
	dialog.confirmed.connect(func():
		if mute.button_pressed:preferences.mute_construction_warning(key)
		dialog.hide();accept.call()
		dialog.queue_free())
	if alternative.is_valid():
		dialog.add_button("Use recommended terrain",true,"recommended")
		dialog.custom_action.connect(func(action:StringName):
			if action=="recommended":dialog.hide();alternative.call();dialog.queue_free())
	dialog.canceled.connect(func():dialog.hide();dialog.queue_free())
	dialog.popup_centered(Vector2i(590,170))

func _accept_advisory(result:Dictionary,reason:String="",alternative:Callable=Callable(),warning_key:String="")->void:
	if not result.ok:status.text=result.error;return
	var validated:=Codec.materialize(result.document,source)
	if not validated.ok and int(result.document.get("target_area",-1))==200:
		var free:Dictionary=result.document.duplicate(true);free.artistic_override=true
		var retry:=Codec.materialize(free,source)
		if retry.ok:
			reason=validated.error if reason.is_empty() else reason
			result.document=free;validated=retry
	if not validated.ok:status.text=validated.error;return
	var marks:=_construction_marks(result.document,validated.bundle)
	var previous:=grid.construction_issue_marks
	var novel:Array=[]
	for p in marks:
		if previous.get(p,"")!=marks[p] and not novel.has(marks[p]):novel.append(marks[p])
	var message:=reason if not reason.is_empty() else ", ".join(novel)
	var original:=document
	var action:=func():
		if document!=original:status.text="Map changed; repeat the construction action.";return
		_accept_blank(result)
	status.text=message if not message.is_empty() else status.text
	if message.is_empty():_accept_blank(result,validated)
	else:_construction_warning("design:"+message if warning_key.is_empty() else warning_key,message,action,alternative)

func _begin_paint_stroke()->void:
	stroke_preview_key.clear()
	stroke_points.clear()
	light_centers.clear();stroke_light=false
	stroke_cancelled=false
	stroke_tile=-1
	stroke_donor={}
	stroke_offset=-1
	stroke_orientation=-1
	stroke_texture=null
	auto_plan={}
	smart_family=-1
	stroke_template={}
	elevation_start=Vector2i(-1,-1)
	elevation_end=Vector2i(-1,-1)
	if document.get("version",0)>=7 and grid.tool_mode not in [1,2,5,6,7,8,9,10,11,12,13,14,15,16,17,23,24]:
		status.text="Blank canvas: paint or erase terrain, then inspect cells to set collision and links."
		stroke_cancelled=true
		return
	if grid.tool_mode==17:
		if pattern_offsets.is_empty() or int(document.get("version",0))<7:
			status.text="Pick a source floor pattern in Reference first.";stroke_cancelled=true
		return
	if grid.tool_mode in [5,6] and (autotile==null or autotile.coverage==0):
		status.text="Set ground and path swatches before using autotile."
		stroke_cancelled=true
		return
	if source.get("area",-1) not in [0,9,23] and grid.tool_mode not in [1,2]:
		status.text="This automated tool requires an audited replacement slot. Raw terrain can paint original maps."
		stroke_cancelled=true
		return
	if grid.tool_mode==11:
		var material:=_selected_asset()
		if material.get("kind","")!="ground_material" or smart_ground==null:
			status.text="Select a material from Terrain autotiles."
			stroke_cancelled=true
		else:
			smart_family=int(material.family)
			stroke_light=light_toggle.button_pressed
			stroke_natural_detail=natural_detail_toggle.button_pressed
			stroke_relief_texture=relief_texture_toggle.button_pressed
			stroke_relief_approximate=relief_approximate_toggle.button_pressed
			if stroke_relief_texture:
				var rules:=smart_ground.relief_style(smart_family)
				if not rules.ok:status.text=rules.error;stroke_cancelled=true
			if stroke_light:
				if smart_ground.shade_members(smart_family).size()<2:status.text="No verified linked native lighting shades for this material.";stroke_cancelled=true
				stroke_light_radius=int(paint_radius.value);stroke_light_inner=light_inner.value;stroke_light_outer=light_outer.value
		return
	if grid.tool_mode in [23,24]:
		var ref:=_selected_asset()
		if ref.get("category",0)!=2 or not asset_source.get("ok",false):status.text="Select a native Wall links swatch before painting cliffs.";stroke_cancelled=true;return
		stroke_donor=asset_source;stroke_offset=int(ref.offset);return
	if grid.tool_mode in [12,13,14,15,16]:return
	if grid.tool_mode in [7,8,9,10]:
		var selected:=_selected_object_template(grid.tool_mode)
		if not selected.ok:status.text=selected.error;stroke_cancelled=true;return
		stroke_template=selected.template
		return
	if grid.tool_mode==1:
		var ref:=_selected_asset()
		if ref.get("category",0)!=1 or not asset_source.get("ok",false):
			status.text="Select a Terrain tile in the asset palette first."
			stroke_cancelled=true
			return
		if floor_transform.visible and floor_transform.selected>0:
			if int(document.get("target_area",-1))!=200:
				status.text="UV transforms require custom AREA200.";stroke_cancelled=true;return
			stroke_orientation=asset_decoder.floor_orientation(int(ref.word),floor_transform.selected)
			if stroke_orientation<0:
				status.text="No native UV transform for this tile.";stroke_cancelled=true;return
		if stroke_orientation>=0 or asset_source.source_sha256!=source.source_sha256 or (int(document.get("target_area",-1))==200 and not (int(Codec.Paint.inventory(source).get(int((int(ref.offset)-int(source.tiles))/4),0))&1)):
			if document.get("version",0)>=7:
				stroke_tile=Codec.blank_floor_anchor(source,asset_source,int(ref.offset),int(document.get("target_area",-1))==200)
				if stroke_tile<0:
					status.text="No native floor-only ordering class for this donor tile."
					stroke_cancelled=true
					return
			if not Codec.Borrow.validate(asset_source,int(ref.word),true):
				status.text="This donor tile does not have a resident original texture page and palette."
				stroke_cancelled=true
				return
			stroke_donor=asset_source
			stroke_offset=int(ref.offset)
			var word:int=int(ref.word) if stroke_orientation<0 else (int(ref.word)&~0x70000)|(stroke_orientation<<16)
			stroke_texture=asset_decoder.floor_texture_word(word)
		else:
			stroke_tile=int((int(ref.offset)-int(source.tiles))/4)

func _paint_stroke_cell(pos:Vector2i)->void:
	if stroke_cancelled:return
	if grid.tool_mode==11 and stroke_light:light_centers[pos]=true
	if grid.tool_mode==17 and pattern_origin.x<0:pattern_origin=pos
	if grid.tool_mode in [12,13,14,15,16,23,24]:
		if elevation_start.x<0:elevation_start=pos
		elevation_end=pos
	for cell:Vector2i in Codec.region_cells(pos,pos,0,0 if grid.tool_mode==7 else (stroke_light_radius+2 if stroke_light else int(paint_radius.value)),grid.source.width,grid.source.height):
		if stroke_points.has(cell):continue
		stroke_points[cell]=true
		if grid.tool_mode==17:
			var off:=_pattern_offset(cell)
			grid.floor_preview[cell]=pattern_decoder.floor_texture_word(pattern_source.bundle.decode_u32(off))
			grid.paint_preview[cell]=1
			continue
		if grid.tool_mode in [12,13,14,15,16,23,24]:
			var i:=cell.y*int(grid.source.width)+cell.x
			if grid.source.bundle.decode_u16(grid.source.grid+2*i)==0:grid.paint_invalid[cell]=true
			else:grid.object_preview[cell]=true
			continue
		if grid.tool_mode in [7,8,9,10]:
			var i:=cell.y*int(grid.source.width)+cell.x
			var data:PackedByteArray=grid.source.bundle
			if cell.x<1 or cell.y<1 or cell.x>=grid.source.width-1 or cell.y>=grid.source.height-1 or data.decode_u16(grid.source.grid+2*i)==0 or (int(document.get("target_area",-1))!=200 and stroke_template.get("solid",false) and data[grid.source.code+i]!=0):
				grid.paint_invalid[cell]=true
			else:grid.object_preview[cell]=true
			continue
		if grid.tool_mode in [5,6,11]:continue
		if document.get("version",0)>=7:
			if grid.tool_mode==2:grid.paint_preview[cell]=0
			elif int(paint_known.get(stroke_tile,0))&1:
				grid.paint_preview[cell]=stroke_tile
				if not stroke_donor.is_empty():grid.floor_preview[cell]=stroke_texture
			continue
		if grid.tool_mode in [5,6,11]:continue
		if not stroke_donor.is_empty():
			var original_tile:int=source.bundle.decode_u16(source.grid+2*(cell.y*source.width+cell.x))
			if cell.x>0 and cell.y>0 and cell.x<source.width-1 and cell.y<source.height-1 and original_tile!=0:
				grid.floor_preview[cell]=stroke_texture
				grid.paint_preview[cell]=original_tile
			continue
		var tile:int=source.bundle.decode_u16(source.grid+2*(cell.y*source.width+cell.x)) if grid.tool_mode==2 else stroke_tile
		if Codec.Paint.compatible(source,grid.source.bundle,cell.x,cell.y,tile,paint_known):
			grid.paint_preview[cell]=tile
		elif grid.tool_mode==1 and cell.x>0 and cell.y>0 and cell.x<source.width-1 and cell.y<source.height-1 and source.bundle.decode_u16(source.grid+2*(cell.y*source.width+cell.x))!=0:
			grid.paint_preview[cell]=source.bundle.decode_u16(source.grid+2*(cell.y*source.width+cell.x))
			grid.floor_preview[cell]=asset_decoder.floor_texture_word(int(_selected_asset().word))

func _autotile_excluded()->Dictionary:
	var out:Dictionary={}
	if document.get("version",0)>=7:
		for row in document.get("borrowed_tiles",[]):out[Vector2i(row.x,row.y)]=true
	return out

func _update_autotile_preview()->void:
	if stroke_cancelled:return
	if grid.tool_mode in [5,6,11]:
		# Stroke cells and light centers only grow until release. Repeated
		# mouse events (including backtracking through the painted region)
		# cannot change a plan when both sets and the captured tool are unchanged.
		# A document refresh or new stroke invalidates this state.
		var key:Array=[grid.tool_mode,stroke_points.size(),light_centers.size(),smart_ground,autotile,smart_family,stroke_light,stroke_light_radius,stroke_light_inner,stroke_light_outer,stroke_natural_detail,stroke_relief_texture,stroke_relief_approximate]
		if stroke_preview_key==key:return
		stroke_preview_key=key
		grid.queue_redraw()
	if grid.tool_mode==17:
		status.text="%d cells selected for reference pattern."%stroke_points.size();return
	if grid.tool_mode in [12,13,14,15,16,23,24]:
		status.text="%d terrain cells selected. Release to sculpt terrain."%stroke_points.size()
		return
	if grid.tool_mode==11:
		auto_plan=smart_ground.plan_light_pool(source,document,grid.source.bundle,stroke_points,light_centers,smart_family,stroke_light_radius,stroke_light_inner,stroke_light_outer) if stroke_light else smart_ground.plan_relief(source,document,grid.source.bundle,stroke_points,smart_family,stroke_relief_approximate) if stroke_relief_texture else smart_ground.plan(source,document,grid.source.bundle,stroke_points,smart_family,stroke_natural_detail)
		grid.paint_preview=auto_plan.preview_tiles if auto_plan.ok else {}
		grid.floor_preview.clear()
		if auto_plan.get("foreign",false):
			for p:Vector2i in auto_plan.patch:grid.floor_preview[p]=smart_ground.preview_swatch(auto_plan,p)
		grid.paint_invalid=auto_plan.get("missing",{}).duplicate();grid.paint_invalid.merge(auto_plan.get("rejected_core",{}))
		status.text=("%d source-lit cells | %s"%[auto_plan.patch.size(),auto_plan.warning] if stroke_light else "%d relief-textured cells | %s"%[auto_plan.patch.size(),auto_plan.warning] if stroke_relief_texture else "%d blended terrain cells | %d missing transitions"%[auto_plan.patch.size(),grid.paint_invalid.size()]) if auto_plan.ok else auto_plan.error
		return
	if grid.tool_mode in [5,6]:
		auto_plan=autotile.plan(grid.source.bundle,stroke_points,grid.tool_mode==6,document.get("version",0)>=7,_autotile_excluded())
		grid.paint_preview=auto_plan.patch if auto_plan.ok else {}
		grid.paint_invalid=auto_plan.get("missing",{})
		status.text="%d blended cells | %d unrelated cells skipped"%[auto_plan.patch.size(),auto_plan.skipped] if auto_plan.ok else auto_plan.error

func _finish_paint_stroke()->void:
	if stroke_cancelled or stroke_points.is_empty():return
	var points:Array[Vector2i]=[]
	points.assign(stroke_points.keys())
	stroke_points.clear()
	var result:Dictionary
	var rejected_core:Dictionary={}
	var object_brush:=grid.tool_mode in [7,8,9,10]
	var elevation_brush:=grid.tool_mode in [12,13,14,15,16]
	if grid.tool_mode==17:
		result=_commit_pattern(points)
	elif grid.tool_mode==24:
		result=preload("res://cliff_builder.gd").retexture(document,source,points,stroke_donor,stroke_offset)
	elif grid.tool_mode==23:
		result=preload("res://cliff_builder.gd").apply(document,source,points,int(elevation_value.value),stroke_donor,stroke_offset)
	elif elevation_brush:
		var ordinary:=document.duplicate(true)
		ordinary.erase("artistic_override")
		result=Sculpt.apply(ordinary,source,points,grid.tool_mode-12,int(elevation_value.value),elevation_start,elevation_end)
		if int(document.get("target_area",-1))==200 and (not result.ok or int(result.get("constrained",0))>0 or int(result.get("skipped",0))>0):
			var free:=document.duplicate(true)
			free.artistic_override=true
			var exact:=Sculpt.apply(free,source,points,grid.tool_mode-12,int(elevation_value.value),elevation_start,elevation_end)
			if exact.ok and exact.changed==0 and exact.constrained>0:
				status.text="Native height storage boundary reached (-128 to +127).";return
			if exact.ok and exact.changed>0:
				if sculpt_auto_toggle.button_pressed:
					var textured:=sculpt_texture.apply(document,exact,source,sculpt_coherent_toggle.button_pressed)
					if textured.ok:exact=textured
				var recommended:=result
				if recommended.ok and sculpt_auto_toggle.button_pressed:recommended=sculpt_texture.apply(document,recommended,source,sculpt_coherent_toggle.button_pressed)
				var alternative:=func():_accept_blank(recommended)
				_accept_advisory(exact,"Requested terrain exceeds recommended slope or foundation limits. Keep the requested sculpt instead?"+(" Heights reaching the native signed storage boundary are limited to -128 or +127." if exact.constrained>0 else ""),alternative if recommended.ok else Callable())
				return
		if grid.tool_mode==16 and native_grade_toggle.button_pressed:result=native_grade_snap.apply(document,result,source,sculpt_texture)
		if sculpt_auto_toggle.button_pressed:result=sculpt_texture.apply(document,result,source,sculpt_coherent_toggle.button_pressed)
	elif object_brush:
		result=Codec.place_composite_stroke(document,source,stroke_template,points,false)
		if int(document.get("target_area",-1))==200:
			var reason:=""
			if not result.ok:
				reason=result.error
				var free:=document.duplicate(true);free.artistic_override=true
				result=Codec.place_composite_stroke(free,source,stroke_template,points,false)
			_accept_advisory(result,reason)
			return
	elif grid.tool_mode==11:
		var stroke:Dictionary={}
		for point:Vector2i in points:stroke[point]=true
		var plan:=smart_ground.plan_light_pool(source,document,grid.source.bundle,stroke,light_centers,smart_family,stroke_light_radius,stroke_light_inner,stroke_light_outer) if stroke_light else smart_ground.plan_relief(source,document,grid.source.bundle,stroke,smart_family,stroke_relief_approximate) if stroke_relief_texture else smart_ground.plan(source,document,grid.source.bundle,stroke,smart_family,stroke_natural_detail)
		result=smart_ground.commit(source,document,plan)
		if result.ok and not stroke_light and not stroke_relief_texture:
			rejected_core=plan.get("rejected_core",{}).duplicate()
			for p in plan.get("patch",{}):rejected_core.erase(p)
		if result.ok:
			result.warning=plan.get("warning","")
			if not plan.get("transformed_refs",{}).is_empty():
				var joined:int=plan.transformed_refs.values().filter(func(r):return r.has("join")).size()
				if joined:result.warning+=" %d source-derived inner corners; custom areas only."%joined
				var varied_uv:int=plan.get("organic_edges",{}).keys().filter(func(p):return plan.transformed_refs.has(p)).size()
				if plan.transformed_refs.size()>joined+varied_uv:result.warning+=" %d native orientation references recovered."%(plan.transformed_refs.size()-joined-varied_uv)
			if not plan.get("organic_edges",{}).is_empty():result.warning+=" %d natural boundary variations."%plan.organic_edges.size()
			if not plan.get("soil_details",{}).is_empty():result.warning+=" %d native speckled soil fringe details."%plan.soil_details.size()
			if not plan.get("field_details",{}).is_empty():result.warning+=" %d native meadow interior details."%plan.field_details.size()
			if not plan.get("restored_field",{}).is_empty():result.warning+=" %d meadow details restored at new boundaries."%plan.restored_field.size()
			if not plan.get("natural_details",{}).is_empty():result.warning+=" %d native ground details."%plan.natural_details.size()
			if not plan.get("detail_restored",{}).is_empty():result.warning+=" %d details restored to base at material boundaries."%plan.detail_restored.size()
	elif grid.tool_mode in [5,6]:
		var stroke:Dictionary={}
		for point:Vector2i in points:stroke[point]=true
		var plan_result:=autotile.plan(grid.source.bundle,stroke,grid.tool_mode==6,document.get("version",0)>=7,_autotile_excluded())
		result=autotile.commit(document,plan_result)
		if result.ok:result.skipped=plan_result.skipped
	elif not stroke_donor.is_empty():result=Codec.paint_borrowed_tiles(document,source,points,stroke_donor,stroke_offset,stroke_orientation)
	elif grid.tool_mode==1 and int(document.get("version",0))<7:result=Codec.paint_exact_original(document,source,points,stroke_tile)
	else:result=Codec.paint_tiles(document,source,points,stroke_tile,grid.tool_mode==2)
	if result.ok and int(result.get("changed",0))>0 and grid.tool_mode in [1,2,5,6,11,17]:
		result=preload("res://pattern_inset_builder.gd").reconcile_paint(document,source,result,int(smart_ground.source.area) if grid.tool_mode==11 and not stroke_light and not stroke_relief_texture else -1,smart_family)
		result=preload("res://industrial_guide_builder.gd").reconcile_paint(document,source,result)
		result=preload("res://industrial_circuit_builder.gd").reconcile_paint(document,source,result)
		result=preload("res://industrial_green_line_builder.gd").reconcile_paint(document,source,result,int(smart_ground.source.area) if grid.tool_mode==11 and not stroke_light and not stroke_relief_texture else -1,smart_family)
		result=preload("res://industrial_bench_builder.gd").reconcile_paint(document,source,result,int(smart_ground.source.area) if grid.tool_mode==11 and not stroke_light and not stroke_relief_texture else -1,smart_family)
	if result.ok and not rejected_core.is_empty() and int(document.get("target_area",-1))==200:
		var forced:Array[Vector2i]=[];forced.assign(rejected_core.keys())
		var picked:int=smart_ground.materials[smart_family].tile
		var exact:=Codec.paint_borrowed_tiles(result.document,source,forced,asset_source,int(asset_source.tiles)+4*picked)
		if exact.ok and exact.document!=result.document:
			var recommended:=result
			_accept_advisory(exact,"The selected native material has no recommended tile for %d requested cell(s). Paint its exact swatch anyway?"%forced.size(),func():_accept_blank(recommended),"paint:unsupported-smart-surface")
			return
		elif not exact.ok:result.warning=str(result.get("warning",""))+" Exact swatch could not be encoded: "+str(exact.error)
	if result.ok and int(result.get("manual_visual_count",0))>0 and result.changed>0:
		_accept_advisory(result,"This tile has a different native wall or ordering chain. Keep its exact visible art without changing the wall chain? This edit is standalone-only.",Callable(),"paint:original-wall-chain")
		return
	if result.ok and grid.tool_mode in [1,2,5,6,11,17] and not (grid.tool_mode==11 and (stroke_light or stroke_relief_texture)):
		result=_live_cross_blend(result)
	if not result.ok:
		status.text=result.error
		return
	if result.changed>0:
		undo_stack.append(_history_state())
		redo_stack.clear()
		document=result.document
		dirty=true
		_show_map()
	if grid.tool_mode==17:
		status.text="%d cells painted with repeating reference pattern. One undo."%result.changed
	elif grid.tool_mode==24:
		status.text="%d existing cliff faces updated, %d native variants; elevations and collision unchanged. One undo."%[result.changed,result.source_variants]
	elif grid.tool_mode==23:
		status.text="%d cliff cells, %d textured edges from %d native variants; %d skipped. One undo."%[result.changed,result.edges,result.source_variants,result.skipped]
	elif elevation_brush:
		status.text="%d terrain cells sculpted (%d feathered); %d constrained vertices, %d skipped. One undo."%[result.changed,result.feathered,result.constrained,result.skipped]
		if result.has("relief_exact"):status.text+=" Native relief: %d exact, %d approximate, %d base restorations, %d unsupported."%[result.relief_exact,result.relief_approximate,result.relief_restored,result.relief_missing]
		if result.has("native_grade_notice"):status.text+=" "+str(result.native_grade_notice)
		if int(result.get("native_grade_vertices",0))>0:status.text+=" %d vertices fitted to native grades."%result.native_grade_vertices
		if int(result.get("relief_rotated",0))>0:status.text+=" %d rotated native profiles."%result.relief_rotated
		if int(result.get("relief_virtual",0))>0:status.text+=" %d missing native UV orientations derived."%result.relief_virtual
		if int(result.get("relief_detail_removed",0))>0:status.text+=" %d flat-ground details removed from relief."%result.relief_detail_removed
	elif grid.tool_mode==11:
		status.text=("%d cells relit from native shade references. %s"%[result.changed,result.get("warning","")]) if stroke_light else "%d cells retextured from native relief. %s"%[result.changed,result.get("warning","")] if stroke_relief_texture else "%d cells autotiled. %s"%[result.changed,result.get("warning","")]
	elif object_brush:
		status.text="%d objects placed%s. Whole stroke is one undo."%[result.changed,"; %d existing anchors skipped"%result.skipped if result.skipped else ""]
	else:
		status.text="%d terrain cells painted/restored%s."%[result.changed,"; %d incompatible skipped"%result.skipped if result.skipped else ""]

	if result.has("live_blend_notice"):status.text+=str(result.live_blend_notice)

func _canvas_action(pos:Vector2i)->void:
	if grid.tool_mode==25:
		_stamp_prefab_at(pos)
	elif grid.tool_mode==22:
		_apply_source_walk(pos)
	elif grid.tool_mode==21:
		_apply_reference_scene_stamp(pos)
	elif grid.tool_mode==20:
		_place_boundary_selection(pos)
	elif grid.tool_mode==19:
		_apply_reference_relief(pos)
	elif grid.tool_mode==18:
		_apply_reference_stamp(pos)
	elif grid.tool_mode==3:
		selector=pos
		var selected_asset:=_selected_asset()
		if selected_asset.get("kind","")!="composite":
			status.text="Choose a saved composite in the palette first."
			return
		_place_composite(selected_asset.template.duplicate(true))
	elif grid.tool_mode==4:
		var objects:Array=document.get("composites",[])
		for index in range(objects.size()-1,-1,-1):
			var placement:Dictionary=objects[index]
			if int(placement.x)==pos.x and int(placement.y)==pos.y:
				placements_list.select(index)
				_edit_placement(true)
				return
		status.text="No authored composite anchored at that cell."

func _place_saved_composite()->void:
	var selected:=asset_list.get_selected_items()
	if selected.is_empty():
		if asset_category.selected==12:_show_prefabs()
		return
	var ref:Dictionary=asset_list.get_item_metadata(selected[0])
	if ref.get("kind","")=="native_fixture":_show_moving_fixtures(ref);return
	if ref.get("kind","")=="prefab":_show_prefabs();return
	if ref.get("kind","")!="composite":return
	_place_composite(ref.template.duplicate(true))

# Activation selects a brush; it must not place anything at a stale map cursor.
func _asset_activated(index:int)->void:
	if index<0 or index>=asset_list.item_count:return
	asset_list.select(index)
	var ref:Dictionary=asset_list.get_item_metadata(index)
	if ref.get("kind","")=="prefab":
		if grid.tool_mode!=25 or prefab_current_path!=str(ref.path) or prefab_current_modified!=FileAccess.get_modified_time(str(ref.path)) or _active_prefab().is_empty():_asset_selected(index)
		return
	_asset_selected(index)
	if ref.get("kind","")=="native_fixture":_show_moving_fixtures(ref);return
	var mode:int=-1
	match ref.get("kind",""):
		"ground_material":mode=11
		"composite":mode=3
		_:mode=int({1:1,2:7,3:8,4:9,6:10,7:8}.get(int(ref.get("category",0)),-1))
	if mode<0:return
	tool_selector.select(mode)
	_set_canvas_tool(mode)

func _floor_transform_preview()->void:
	var ref:=_selected_asset()
	if not floor_transform.visible or ref.get("category",0)!=1 or asset_decoder==null:return
	for i in floor_transform.item_count:
		var orient:int=asset_decoder.floor_orientation(int(ref.word),i)
		if orient<0:continue
		var word:int=(int(ref.word)&~0x70000)|(orient<<16)
		floor_transform.set_item_icon(i,asset_decoder.floor_texture_word(word))
	status.text="Raw terrain: %s. Drag on a custom AREA200 draft."%floor_transform.get_item_text(floor_transform.selected)

func _asset_selected(index:int)->void:
	ghost_key.clear();ghost_data={}
	grid.clear_placement_ghost()
	var ref:Dictionary=asset_list.get_item_metadata(index)
	floor_transform.visible=int(ref.get("category",0))==1
	if floor_transform.visible:_floor_transform_preview()
	if workbench_window!=null and workbench_window.visible:_workbench_context()
	place_selected_button.disabled=ref.get("kind","") not in ["composite","native_fixture","prefab"]
	place_selected_button.text="Configure fixture" if ref.get("kind","")=="native_fixture" else "Prefab options" if ref.get("kind","")=="prefab" else "Place selected"
	if ref.get("kind","")=="prefab":
		_select_palette_prefab(ref)
		return
	if ref.get("kind","")=="native_fixture":
		asset_status.text="%s | %d faces, %d source record(s)\n%s. Double-click to configure and select a destination."%[ref.name,ref.parts,ref.members,"Static geometry" if ref.period==1 else "%d-tick cycle"%ref.period]
		asset_status.tooltip_text="Full source SHA-256: "+str(ref.source_sha256)
		return
	if ref.get("kind","")=="ground_material":
		var shades:Array=smart_ground.shade_members(int(ref.family)) if smart_ground!=null else []
		asset_status.text="%s | AREA%03d | Native smart terrain: %s. %s SHA-256 %s... Click or drag to paint and blend."%[ref.name,ref.area,ref.get("source_role","unclassified"),("%d linked native lighting shades."%shades.size()) if shades.size()>1 else "No verified additional lighting shades.",str(asset_source.source_sha256).left(12)]
		asset_status.tooltip_text="Full source SHA-256: "+str(asset_source.source_sha256)
		tool_selector.select(11)
		_set_canvas_tool(11)
		return
	if ref.get("kind","")=="composite":
		asset_status.text="%s | %d %s | %dx%d\n%s"%[ref.name,ref.template.pieces.size(),"native faces" if (ref.template.has("native_mesh") or ref.template.has("authored_mesh")) else "pieces",ref.template.width,ref.template.height,ref.path.get_file()]
		if not (composite_builder!=null and composite.visible):tool_selector.select(3);_set_canvas_tool(3)
		return
	asset_status.text="AREA%03d | %s | Cell (%d,%d)\nOffset %04X | SHA-256 %s..." % [asset_source.area,ref.name,ref.cell.x,ref.cell.y,ref.offset,str(asset_source.source_sha256).left(12)]
	asset_status.tooltip_text="Full source SHA-256: "+str(asset_source.source_sha256)
	if not (composite_builder!=null and composite.visible) and int(ref.get("category",0)) in [1,3,4,6,7]:
		var mode:int={1:1,3:8,4:9,6:10,7:8}[int(ref.category)]
		tool_selector.select(mode);_set_canvas_tool(mode)
	if ref.get("category",0)==6:
		asset_status.text+="\nWhole native plant: use Paint vegetation."
		return
	if composite_builder!=null and composite.visible:composite_builder.select_fragment(asset_source,ref)
func _construction_selected_swatch()->Dictionary:
	var ref:=_selected_asset()
	if ref.get("category",0) not in [1,2,3] or not asset_source.get("ok",false):return {}
	return {"ref":preload("res://composite_document.gd").ref(asset_source,ref,0,0),"label":"AREA%03d / %s"%[asset_source.area,ref.name],"thumbnail":asset_decoder.texture_word(int(ref.word),[],0)}

func _show_fence()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	fence_donor=asset_source
	var learned:=preload("res://fence_builder.gd").learn(fence_donor)
	if not learned.ok:status.text=learned.error;return
	fence_styles=learned.styles
	if fence_window==null:
		fence_window=Window.new();fence_window.title="Native fence / rail path builder";fence_window.size=Vector2i(630,300);add_child(fence_window)
		fence_window.close_requested.connect(func():grid.fence_preview.clear();grid.queue_redraw();fence_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);fence_window.add_child(box)
		fence_hint=Label.new();fence_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(fence_hint)
		fence_style=OptionButton.new();box.add_child(fence_style)
		var path_label:=Label.new();path_label.text="Absolute grid corners (x,y; x,y; ...). Click cells and add corners, or edit directly.";box.add_child(path_label)
		fence_path=LineEdit.new();fence_path.placeholder_text="7,8; 15,8; 15,14; 7,14; 7,8";box.add_child(fence_path)
		fence_capture=CheckButton.new();fence_capture.text="Click map cells to add corners automatically";box.add_child(fence_capture)
		var buttons:=HBoxContainer.new();box.add_child(buttons)
		var add:=Button.new();add.text="Add selected corner";buttons.add_child(add);add.pressed.connect(_fence_add_corner)
		var close:=Button.new();close.text="Close loop";buttons.add_child(close);close.pressed.connect(_fence_close_loop)
		var rect:=Button.new();rect.text="4×4 rectangle at selection";buttons.add_child(rect);rect.pressed.connect(_fence_rectangle)
		var clear:=Button.new();clear.text="Clear";buttons.add_child(clear);clear.pressed.connect(func():fence_path.clear();grid.fence_preview.clear();grid.queue_redraw())
		var gapline:=HBoxContainer.new();box.add_child(gapline)
		var gaplabel:=Label.new();gaplabel.text="Gate gap: start segment (0-based)";gapline.add_child(gaplabel)
		fence_gap_start=SpinBox.new();fence_gap_start.max_value=127;gapline.add_child(fence_gap_start)
		var lengthlabel:=Label.new();lengthlabel.text="Length";gapline.add_child(lengthlabel)
		fence_gap_length=SpinBox.new();fence_gap_length.max_value=127;gapline.add_child(fence_gap_length)
		var preview:=Button.new();preview.text="Preview fence and gate gap";box.add_child(preview);preview.pressed.connect(_preview_fence)
		var build:=Button.new();build.text="Build terrain-following fence (visual only)";box.add_child(build);build.pressed.connect(_apply_fence)
	fence_style.clear()
	for row in fence_styles:
		var label:="Native style %d |"%[int(row.family)+1]
		for axis in [0,1]:
			if row.axes.has(axis):label+=" %s: %d source edges (%d slopes)"%["X" if axis==0 else "Y",row.axes[axis].count,row.axes[axis].slopes]
		var axis:int=0 if row.axes.has(0) else 1
		var thumb:Texture2D=asset_decoder.texture_word(int(row.axes[axis].ref.word),[],0) if asset_decoder else null
		if thumb:fence_style.add_icon_item(thumb,label,int(row.family))
		else:fence_style.add_item(label,int(row.family))
	fence_capture.button_pressed=false
	fence_hint.text="AREA%03d native side art; gate gaps are omitted geometry. Ground, collision and traversal remain unchanged."%fence_donor.area
	tool_selector.select(0);_set_canvas_tool(0)
	fence_window.popup_centered()

func _fence_add_corner()->void:
	if selector.x<1:return
	var entry:="%d,%d"%[selector.x,selector.y]
	if not fence_path.text.is_empty() and fence_path.text.split(";")[-1].strip_edges()==entry:return
	fence_path.text=(fence_path.text+"; " if not fence_path.text.is_empty() else "")+entry

func _fence_close_loop()->void:
	var parsed:=preload("res://fence_builder.gd").parse_path(fence_path.text)
	if not parsed.ok:fence_hint.text=parsed.error;return
	var p:Vector2i=parsed.points[0]
	fence_path.text+="; %d,%d"%[p.x,p.y]

func _fence_rectangle()->void:
	if selector.x<1:return
	var p:=selector
	fence_path.text="%d,%d; %d,%d; %d,%d; %d,%d; %d,%d"%[p.x,p.y,p.x+4,p.y,p.x+4,p.y+4,p.x,p.y+4,p.x,p.y]

func _preview_fence()->void:
	var builder:=preload("res://fence_builder.gd");var parsed:=builder.parse_path(fence_path.text)
	grid.fence_preview.clear()
	if not parsed.ok:fence_hint.text=parsed.error;grid.queue_redraw();return
	var route:=builder.plan(parsed.points,int(fence_gap_start.value),int(fence_gap_length.value))
	if not route.ok:fence_hint.text=route.error;grid.queue_redraw();return
	var style:Dictionary=fence_styles[fence_style.selected]
	var dims:=Codec.Blank.dimensions(document,source)
	for row in route.edges:
		var edge:Vector3i=row.edge
		if edge.x<1 or edge.y<1 or edge.x>=dims.x-1 or edge.y>=dims.y-1:continue
		row.unsupported=not style.axes.has(edge.z);grid.fence_preview.append(row)
	grid.queue_redraw();fence_hint.text="%d fence segments; %d omitted gate cells. Green rails, yellow gate, red unsupported axes."%[route.count,route.gap]

func _apply_fence()->void:
	var builder:=preload("res://fence_builder.gd");var parsed:=builder.parse_path(fence_path.text)
	if not parsed.ok:fence_hint.text=parsed.error;return
	var result:=_attempt_construction(func(draft:Dictionary):return builder.apply(draft,source,parsed.points,fence_donor,fence_style.get_selected_id(),int(fence_gap_start.value),int(fence_gap_length.value)))
	if not result.ok:fence_hint.text=result.error;return
	_accept_blank(result);grid.fence_preview.clear();grid.queue_redraw()
	status.text="%d fence segments (%d sloped), %d gate gaps; %d existing edges skipped. One undo; terrain/collision unchanged."%[result.segments,result.slopes,result.gap,result.skipped]
	fence_window.hide()

func _show_cascade()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open a custom AREA200 draft first.";return
	var art:=_selected_asset()
	if art.get("kind","")!="ground_material":status.text="Choose the native ground swatch painted on the intended mountainside.";return
	cascade_donor=asset_source;cascade_family=int(art.family);cascade_style=preload("res://water_source.gd").learn_cascades(cascade_donor)
	if not cascade_style.ok:status.text=cascade_style.error;return
	if cascade_window==null:
		cascade_window=Window.new();cascade_window.title="Native mountain stream / cascade builder";cascade_window.size=Vector2i(680,360);add_child(cascade_window)
		cascade_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();cascade_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);cascade_window.add_child(box)
		cascade_hint=Label.new();cascade_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(cascade_hint)
		var line:=HBoxContainer.new();box.add_child(line)
		var label:=Label.new();label.text="Upper water height";line.add_child(label)
		cascade_upper=SpinBox.new();cascade_upper.min_value=-128;cascade_upper.max_value=127;line.add_child(cascade_upper)
		cascade_grades=OptionButton.new();cascade_grades.size_flags_horizontal=Control.SIZE_EXPAND_FILL;box.add_child(cascade_grades)
		var add:=Button.new();add.text="Append source-qualified segment";box.add_child(add);add.pressed.connect(_cascade_add_segment)
		cascade_course=LineEdit.new();cascade_course.placeholder_text="Length:drop; length:drop; ...";box.add_child(cascade_course)
		var clear:=Button.new();clear.text="Clear segments";box.add_child(clear);clear.pressed.connect(func():cascade_course.text="";grid.object_preview.clear();grid.queue_redraw())
		var preview:=Button.new();preview.text="Preview full sculpted terrain envelope";box.add_child(preview);preview.pressed.connect(_preview_cascade)
		var build:=Button.new();build.text="Build mountain stream";box.add_child(build);build.pressed.connect(_apply_cascade)
	cascade_grades.clear()
	for k in [1,2]:
		if cascade_style.flat.planes.has(Vector2i(k,2)):
			cascade_grades.add_item("%d-cell level pool"%k);cascade_grades.set_item_metadata(cascade_grades.item_count-1,Vector2i(k,0))
	for row in cascade_style.list:
		cascade_grades.add_item("%d-cell descent, drop %d native units"%[row.length,row.drop]);cascade_grades.set_item_metadata(cascade_grades.item_count-1,Vector2i(row.length,row.drop))
	var first:Dictionary=cascade_style.list[0]
	var level_length:=2 if cascade_style.flat.planes.has(Vector2i(2,2)) else 1
	cascade_course.text="%d:0; %d:%d; %d:0"%[level_length,first.length,first.drop,level_length]
	var land:=0
	if selector.x>=1:
		var c:=Codec.cell(grid.source,selector.x,selector.y)
		if c.ok:land=int(c.corners[0])
	cascade_upper.value=land+int(first.drop)
	cascade_hint.text="AREA%03d: %d observed east-descending native water quads. Select the northwestern water cell; the 2-cell stream flows east. Blue = water, green = source-textured tapered bank and terrain apron. Paint level related source ground first."%[cascade_donor.area,cascade_style.observations]
	tool_selector.select(0);_set_canvas_tool(0);cascade_window.popup_centered()

func _cascade_add_segment()->void:
	if cascade_grades.selected<0:return
	var item:Vector2i=cascade_grades.get_item_metadata(cascade_grades.selected)
	cascade_course.text+=("; " if not cascade_course.text.is_empty() else "")+"%d:%d"%[item.x,item.y]

func _preview_cascade()->void:
	grid.object_preview.clear()
	var course:=preload("res://cascade_builder.gd").parse(cascade_course.text)
	if not course.ok:cascade_hint.text=course.error;grid.queue_redraw();return
	var c:=Codec.cell(grid.source,selector.x,selector.y)
	if not c.ok:cascade_hint.text="Choose the first northwestern water cell.";grid.queue_redraw();return
	var plan:=preload("res://cascade_builder.gd").plan(cascade_style,selector,course.segments,int(cascade_upper.value),int(c.corners[0]))
	if not plan.ok:cascade_hint.text=plan.error;grid.queue_redraw();return
	var dims:=Codec.Blank.dimensions(document,source)
	var clipped:=0
	for p:Vector2i in plan.patch:
		if p.x>=1 and p.y>=1 and p.x<dims.x-1 and p.y<dims.y-1:grid.object_preview[p]=Color(0.2,0.5,1,0.55) if plan.wet.has(p) else Color(0.2,0.8,0.6,0.25)
		else:clipped+=1
	grid.queue_redraw();cascade_hint.text="%d water cells, %d terrain cells, %d-cell feathered apron, upper %d → lower %d."%[plan.wet.size(),plan.dry.size(),plan.apron,plan.upper,plan.lower]
	if clipped>0:cascade_hint.text+=" %d cells outside border: move the anchor or shorten the stream."%clipped

func _apply_cascade()->void:
	var course:=preload("res://cascade_builder.gd").parse(cascade_course.text)
	if not course.ok:cascade_hint.text=course.error;return
	var result:=_attempt_construction(func(draft:Dictionary):return preload("res://cascade_builder.gd").apply(draft,source,cascade_donor,cascade_family,selector,course.segments,int(cascade_upper.value)))
	if not result.ok:cascade_hint.text=result.error;return
	_accept_blank(result);grid.object_preview.clear();grid.queue_redraw()
	status.text="%d native stream planes (%d slopes), %d water cells, %d bank/apron cells; %d exact + %d approximate textures; %d unsupported. One undo."%[result.planes,result.slopes,result.cells,result.banks,result.bank_exact,result.bank_approximate,result.bank_missing]
	cascade_window.hide()

func _show_enclosure()->void:
	_show_hedge("stone")
func _show_hedge(kind:String="hedge")->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	var art:=_selected_asset()
	if art.get("kind","")!="ground_material":status.text="Select a native hedge or stone cap swatch in Terrain autotiles.";return
	hedge_kind=kind;hedge_donor=asset_source;hedge_family=int(art.family);hedge_style=preload("res://hedge_source.gd").learn(hedge_donor,hedge_family,kind)
	if not hedge_style.ok:status.text=hedge_style.error;return
	if hedge_window==null:
		hedge_window=Window.new();hedge_window.title="Native castle hedge / garden path builder";hedge_window.size=Vector2i(675,390);add_child(hedge_window)
		hedge_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();hedge_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);hedge_window.add_child(box)
		hedge_hint=Label.new();hedge_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(hedge_hint)
		hedge_path=LineEdit.new();hedge_path.placeholder_text="x,y; x,y; ... cardinal wall center cells";box.add_child(hedge_path)
		hedge_capture=CheckButton.new();hedge_capture.text="Click map cells to draw the wall path";box.add_child(hedge_capture)
		var buttons:=HBoxContainer.new();box.add_child(buttons)
		var add:=Button.new();add.text="Add selected cell";buttons.add_child(add);add.pressed.connect(_hedge_add_point)
		var close:=Button.new();close.text="Close loop";buttons.add_child(close);close.pressed.connect(_hedge_close_loop)
		var reset:=Button.new();reset.text="Clear";buttons.add_child(reset);reset.pressed.connect(func():hedge_path.clear();grid.object_preview.clear();grid.queue_redraw())
		var form:=GridContainer.new();form.columns=2;box.add_child(form)
		var label:=Label.new();label.text="Wall width (cells)";form.add_child(label)
		hedge_width=SpinBox.new();hedge_width.min_value=1;hedge_width.max_value=4;hedge_width.value=2;form.add_child(hedge_width)
		label=Label.new();label.text="Gate start (0-based center cell index)";form.add_child(label)
		hedge_gap_start=SpinBox.new();hedge_gap_start.max_value=179;form.add_child(hedge_gap_start)
		label=Label.new();label.text="Gate width along path (0 = no gate)";form.add_child(label)
		hedge_gap_length=SpinBox.new();hedge_gap_length.max_value=32;form.add_child(hedge_gap_length)
		var preview:=Button.new();preview.text="Preview solid wall and real open gate";box.add_child(preview);preview.pressed.connect(_preview_hedge)
		var build:=Button.new();build.text="Build solid wall and shade nearby lawn";box.add_child(build);build.pressed.connect(_apply_hedge)
	hedge_window.title="Native castle stone enclosure / gate builder" if kind=="stone" else "Native castle hedge / garden path builder"
	hedge_capture.button_pressed=false
	hedge_hint.text="AREA%03d: %d native wall cells, %d-unit solid height, %d original lawn/shadow patterns. Prepare related lawn (Ground %03d), draw straight segments or connect to an existing matching wall, then preview. The gate stays physically open."%[hedge_donor.area,hedge_style.hedges,hedge_style.height,hedge_style.shade_patterns.size(),hedge_style.lawn+1]
	tool_selector.select(0);_set_canvas_tool(0);hedge_window.popup_centered()

func _hedge_add_point()->void:
	if selector.x<1:return
	var entry:="%d,%d"%[selector.x,selector.y]
	if not hedge_path.text.is_empty() and hedge_path.text.split(";")[-1].strip_edges()==entry:return
	hedge_path.text+=("; " if not hedge_path.text.is_empty() else "")+entry

func _hedge_close_loop()->void:
	var parsed:=preload("res://fence_builder.gd").parse_path(hedge_path.text)
	if not parsed.ok:hedge_hint.text=parsed.error;return
	var p:Vector2i=parsed.points[0]
	if parsed.points[-1]!=p:hedge_path.text+="; %d,%d"%[p.x,p.y]

func _preview_hedge()->void:
	grid.object_preview.clear()
	var route:=preload("res://fence_builder.gd").parse_path(hedge_path.text)
	if not route.ok:hedge_hint.text=route.error;grid.queue_redraw();return
	var plan:=preload("res://hedge_builder.gd").footprint(route.points,int(hedge_width.value),int(hedge_gap_start.value),int(hedge_gap_length.value))
	if not plan.ok:hedge_hint.text=plan.error;grid.queue_redraw();return
	for p in plan.cells:grid.object_preview[p]=true
	grid.queue_redraw();hedge_hint.text="%d solid wall cells; %d actual omitted gate cells. Corners and lawn shadows resolve from native source roles."%[plan.cells.size(),plan.gap.size()]

func _apply_hedge()->void:
	var route:=preload("res://fence_builder.gd").parse_path(hedge_path.text)
	if not route.ok:hedge_hint.text=route.error;return
	var result:=_attempt_construction(func(draft:Dictionary):return preload("res://hedge_builder.gd").apply(draft,source,hedge_donor,hedge_family,route.points,int(hedge_width.value),int(hedge_gap_start.value),int(hedge_gap_length.value),hedge_kind))
	if not result.ok:hedge_hint.text=result.error;return
	_accept_blank(result);grid.object_preview.clear();grid.queue_redraw()
	status.text="%d new wall cells, %d joins, %d exact-profile faces; cap masks %d exact/%d nearby, lawn %d exact/%d nearby, %d retained. One undo."%[result.added,result.joined,result.faces,result.cap_exact,result.cap_nearby,result.shade_exact,result.shade_nearby,result.unrelated_retained]
	hedge_window.hide()
func _show_castle_roof()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	var art:=_selected_asset()
	if art.get("kind","")!="ground_material":status.text="Select the native roof terrain swatch in Terrain autotiles.";return
	castle_roof_donor=asset_source;castle_roof_family=int(art.family)
	castle_roof_north=preload("res://castle_roof_source.gd").learn(castle_roof_donor,castle_roof_family)
	castle_roof_east=preload("res://castle_roof_source.gd").learn_east(castle_roof_donor,castle_roof_family)
	castle_roof_joined=preload("res://castle_roof_source.gd").learn_joined(castle_roof_donor,castle_roof_family)
	castle_roof_style=castle_roof_north if castle_roof_north.ok else castle_roof_east
	if not castle_roof_style.ok:status.text=castle_roof_style.error;return
	if castle_roof_window==null:
		castle_roof_window=Window.new();castle_roof_window.title="Native castle roof / facade";castle_roof_window.size=Vector2i(675,400);add_child(castle_roof_window)
		castle_roof_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();castle_roof_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);castle_roof_window.add_child(box)
		castle_roof_hint=Label.new();castle_roof_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(castle_roof_hint)
		var form:=GridContainer.new();form.columns=2;box.add_child(form)
		var label:=Label.new();label.text="Wing length (cells)";form.add_child(label)
		castle_roof_length=SpinBox.new();castle_roof_length.min_value=3;castle_roof_length.max_value=40;castle_roof_length.value=9;form.add_child(castle_roof_length)
		label=Label.new();label.text="Repeated center roof course pairs";form.add_child(label)
		castle_roof_pairs=SpinBox.new();castle_roof_pairs.min_value=1;castle_roof_pairs.max_value=6;castle_roof_pairs.value=3;form.add_child(castle_roof_pairs)
		label=Label.new();label.text="Native roof orientation";form.add_child(label)
		castle_roof_direction=OptionButton.new();castle_roof_direction.add_item("North-south wide roof");castle_roof_direction.add_item("East-west gable");castle_roof_direction.add_item("Joined L-shaped wings");form.add_child(castle_roof_direction);castle_roof_direction.item_selected.connect(_castle_roof_orientation)
		label=Label.new();label.text="East-west paired dormers";form.add_child(label)
		castle_roof_bays=SpinBox.new();castle_roof_bays.min_value=0;castle_roof_bays.max_value=10;castle_roof_bays.value=1;form.add_child(castle_roof_bays)
		label=Label.new();label.text="Dormer interval (cells)";form.add_child(label)
		castle_roof_spacing=SpinBox.new();castle_roof_spacing.min_value=3;castle_roof_spacing.max_value=20;castle_roof_spacing.value=4;form.add_child(castle_roof_spacing)
		label=Label.new();label.text="Joined narrow south courses";form.add_child(label)
		castle_roof_south_length=SpinBox.new();castle_roof_south_length.min_value=2;castle_roof_south_length.max_value=40;castle_roof_south_length.value=8;form.add_child(castle_roof_south_length)
		var preview:=Button.new();preview.text="Preview native solid roof";box.add_child(preview);preview.pressed.connect(_preview_castle_roof)
		var build:=Button.new();build.text="Build at selected cell";box.add_child(build);build.pressed.connect(_apply_castle_roof)
	castle_roof_direction.set_item_disabled(0,not castle_roof_north.ok);castle_roof_direction.set_item_disabled(1,not castle_roof_east.ok);castle_roof_direction.set_item_disabled(2,not castle_roof_joined.ok)
	castle_roof_direction.select(0 if castle_roof_north.ok else 1);_castle_roof_orientation(castle_roof_direction.selected)
	tool_selector.select(0);_set_canvas_tool(0);castle_roof_window.popup_centered()
func _castle_roof_orientation(index:int)->void:
	castle_roof_style=castle_roof_joined if index==2 else (castle_roof_east if index==1 else castle_roof_north)
	if not castle_roof_style.ok:castle_roof_hint.text=castle_roof_style.error;return
	castle_roof_pairs.editable=index!=1;castle_roof_bays.editable=index!=0;castle_roof_spacing.editable=index!=0;castle_roof_south_length.editable=index==2
	var mode:="native diagonal junction, independent east length and narrow south courses, widened south gable" if index==2 else ("fixed six-cell cross-section, native paired dormers and east gable" if index==1 else "repeatable center courses, transparent backing and south/east facade")
	castle_roof_hint.text="AREA%03d: %d native body variants, %d-unit maximum height, %s. Start on level native paving Ground %03d."%[castle_roof_donor.area,castle_roof_style.variants.size(),castle_roof_style.max_height,mode,castle_roof_style.ground+1]
	grid.object_preview.clear();grid.queue_redraw()
func _preview_castle_roof()->void:
	grid.object_preview.clear()
	var plan:=preload("res://castle_roof_builder.gd").footprint(selector,int(castle_roof_length.value),int(castle_roof_pairs.value),castle_roof_style,int(castle_roof_bays.value),int(castle_roof_spacing.value),int(castle_roof_south_length.value))
	if not plan.ok:castle_roof_hint.text=plan.error;grid.queue_redraw();return
	for p in plan.cells:grid.object_preview[p]=true
	grid.queue_redraw();castle_roof_hint.text="%d x %d castle wing; %d solid native roof cells. Opposite sides retain native terrain visibility."%[plan.width,plan.length,plan.cells.size()]
func _apply_castle_roof()->void:
	var result:=_attempt_construction(func(draft:Dictionary):return preload("res://castle_roof_builder.gd").apply(draft,source,castle_roof_donor,castle_roof_family,selector,int(castle_roof_length.value),int(castle_roof_pairs.value),castle_roof_direction.selected,int(castle_roof_bays.value),int(castle_roof_spacing.value),int(castle_roof_south_length.value)))
	if not result.ok:castle_roof_hint.text=result.error;return
	_accept_blank(result);grid.object_preview.clear();grid.queue_redraw()
	status.text="%d solid roof cells; %d south and %d east exact native facade faces, %d intentionally transparent backing cells. One undo."%[result.plan.cells.size(),result.south_faces,result.east_faces,result.hidden]
	castle_roof_window.hide()
func _show_stone_platform()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	var art:=_selected_asset()
	if art.get("kind","")!="ground_material":status.text="Select the native stone cap swatch in Terrain autotiles.";return
	stone_platform_donor=asset_source;stone_platform_family=int(art.family)
	stone_platform_style=preload("res://stone_platform_source.gd").learn(stone_platform_donor,stone_platform_family)
	if not stone_platform_style.ok:status.text=stone_platform_style.error;return
	if stone_platform_window==null:
		stone_platform_window=Window.new();stone_platform_window.title="Raised stone platform / access ramp";stone_platform_window.size=Vector2i(675,340);add_child(stone_platform_window)
		stone_platform_window.close_requested.connect(func():grid.object_preview.clear();grid.fence_preview.clear();grid.queue_redraw();stone_platform_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);stone_platform_window.add_child(box)
		stone_platform_hint=Label.new();stone_platform_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(stone_platform_hint)
		var form:=GridContainer.new();form.columns=2;box.add_child(form)
		for row in [["width","Platform width",3,24,7],["depth","Platform depth",3,24,6],["access","Centered access width",1,6,2]]:
			var label:=Label.new();label.text=row[1];form.add_child(label)
			var spin:=SpinBox.new();spin.min_value=row[2];spin.max_value=row[3];spin.value=row[4];form.add_child(spin);stone_platform_fields[row[0]]=spin
		var direction_label:=Label.new();direction_label.text="Ramp direction";form.add_child(direction_label)
		stone_platform_direction=OptionButton.new();form.add_child(stone_platform_direction);stone_platform_direction.item_selected.connect(func(_index):_stone_platform_paving_state())
		stone_platform_rails=CheckButton.new();stone_platform_rails.text="Native perimeter railing (visual, collision not added)";box.add_child(stone_platform_rails)
		stone_platform_paved=CheckButton.new();stone_platform_paved.text="Native paved terrace (matches access ramp)";box.add_child(stone_platform_paved)
		var preview:=Button.new();preview.text="Preview platform and ramp";box.add_child(preview);preview.pressed.connect(_preview_stone_platform)
		var build:=Button.new();build.text="Build at selected cell";box.add_child(build);build.pressed.connect(_apply_stone_platform)
	stone_platform_direction.clear();stone_platform_direction.add_item("East descending",0)
	if stone_platform_style.ramps.has(1):stone_platform_direction.add_item("North descending",1)
	stone_platform_direction.select(0);_stone_platform_paving_state()
	stone_platform_hint.text="AREA%03d: %d-unit native deck height with exact access grades. Select upper-left cell on level related lawn Ground %03d. Ramp is ordinary open terrain; rails are visual only, native jump-down ledges deferred."%[stone_platform_donor.area,stone_platform_style.height,stone_platform_style.wall.lawn+1]
	tool_selector.select(0);_set_canvas_tool(0);stone_platform_window.popup_centered()
func _stone_platform_paving_state()->void:
	if stone_platform_paved==null:return
	var direction:=stone_platform_direction.get_selected_id()
	var available:bool=stone_platform_style.get("paved_roles",{}).has(direction)
	stone_platform_paved.disabled=not available
	if not available:stone_platform_paved.button_pressed=false
func _preview_stone_platform()->void:
	grid.object_preview.clear();grid.fence_preview.clear()
	var plan:=preload("res://stone_platform_builder.gd").footprint(selector,int(stone_platform_fields.width.value),int(stone_platform_fields.depth.value),int(stone_platform_fields.access.value),stone_platform_style,stone_platform_direction.get_selected_id())
	if not plan.ok:stone_platform_hint.text=plan.error;grid.queue_redraw();return
	for p in plan.cells:grid.object_preview[p]=true
	if stone_platform_rails.button_pressed:
		var route:=preload("res://stone_platform_builder.gd").rail_plan(selector,int(stone_platform_fields.width.value),int(stone_platform_fields.depth.value),plan)
		if route.ok:grid.fence_preview=route.edges
	grid.queue_redraw();stone_platform_hint.text="%d raised open %s deck cells and %d open graded ramp cells."%[plan.deck.size(),"paved" if stone_platform_paved.button_pressed else "stone",plan.ramp.size()]
func _apply_stone_platform()->void:
	var result:=_attempt_construction(func(draft:Dictionary):return preload("res://stone_platform_builder.gd").apply(draft,source,stone_platform_donor,stone_platform_family,selector,int(stone_platform_fields.width.value),int(stone_platform_fields.depth.value),int(stone_platform_fields.access.value),stone_platform_direction.get_selected_id(),stone_platform_rails.button_pressed,stone_platform_paved.button_pressed))
	if not result.ok:stone_platform_hint.text=result.error;return
	_accept_blank(result);grid.object_preview.clear();grid.fence_preview.clear();grid.queue_redraw()
	status.text="%d open deck cells, %d ramp cells, %d exact fascia faces (%d slope)."%[result.plan.deck.size(),result.plan.ramp.size(),result.faces,result.slope_faces]
	if not result.rails.is_empty():status.text+=" %d visual rails / %d records; access open."%[result.rails.segments,result.rails.records]
	status.text+=" One undo."
	stone_platform_window.hide()
func _show_timber()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	var art:=_selected_asset()
	if art.get("kind","")!="ground_material":status.text="Select the native wood swatch in Terrain autotiles.";return
	timber_donor=asset_source;timber_family=int(art.family);timber_style=preload("res://timber_source.gd").learn(timber_donor,timber_family)
	if not timber_style.ok:status.text=timber_style.error;return
	timber_ramp_style=preload("res://timber_ramp_source.gd").learn(timber_donor,timber_family)
	if timber_window==null:
		timber_window=Window.new();timber_window.title="Native timber gallery / raised platform";timber_window.size=Vector2i(700,375);add_child(timber_window)
		timber_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();timber_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);timber_window.add_child(box)
		timber_hint=Label.new();timber_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(timber_hint)
		var form:=GridContainer.new();form.columns=2;box.add_child(form)
		var label:=Label.new();label.text="Construction mode";form.add_child(label)
		timber_mode=OptionButton.new();timber_mode.add_item("Line existing cavern bank");timber_mode.add_item("Build raised open timber deck");timber_mode.add_item("Connect upper deck with native timber access ramp");form.add_child(timber_mode)
		for row in [["length","Wall length / deck depth",2,40,8],["width","Deck width",2,20,6]]:
			label=Label.new();label.text=row[1];form.add_child(label)
			var spin:=SpinBox.new();spin.min_value=row[2];spin.max_value=row[3];spin.value=row[4];form.add_child(spin);timber_fields[row[0]]=spin
		label=Label.new();label.text="Lining face direction";form.add_child(label)
		timber_side=OptionButton.new();timber_side.add_item("South-facing (north bank)",1);timber_side.add_item("East-facing (west bank)",2);form.add_child(timber_side)
		label=Label.new();label.text="Deck rise";form.add_child(label)
		timber_height=OptionButton.new();form.add_child(timber_height)
		var preview:=Button.new();preview.text="Preview timber gallery / deck";box.add_child(preview);preview.pressed.connect(_preview_timber)
		var build:=Button.new();build.text="Build at selected cell";box.add_child(build);build.pressed.connect(_apply_timber)
		timber_mode.item_selected.connect(func(_index):_timber_mode_changed())
	timber_height.clear()
	var heights:Array=timber_style.decks.keys();heights.sort()
	for h in heights:timber_height.add_item("%d native units"%h,h)
	timber_height.select(0);timber_mode.set_item_disabled(2,not timber_ramp_style.ok)
	if timber_mode.selected==2 and not timber_ramp_style.ok:timber_mode.select(0)
	_timber_mode_changed()
	timber_hint.text="AREA%03d: %d open timber-floor samples; measured %d-unit retaining faces. For a lining, select the first open floor cell directly beside a straight north/west cavern bank. Deck: select top-left level ground. Access ramp: select the first of two open cells on the south edge of a four-cell-wide upper landing."%[timber_donor.area,timber_style.flat_count,timber_style.height]
	tool_selector.select(0);_set_canvas_tool(0);timber_window.popup_centered()

func _timber_mode_changed()->void:
	var deck:=timber_mode.selected==1;var ramp:=timber_mode.selected==2
	timber_fields.length.editable=not ramp;timber_fields.width.editable=deck;timber_side.disabled=deck or ramp;timber_height.disabled=not deck

func _timber_shape()->Dictionary:
	return {"mode":timber_mode.selected,"length":int(timber_fields.length.value),"width":int(timber_fields.width.value),"side":timber_side.get_selected_id(),"height":timber_height.get_selected_id()}

func _preview_timber()->void:
	grid.object_preview.clear()
	var plan:=preload("res://timber_ramp_builder.gd").footprint(selector,timber_ramp_style) if timber_mode.selected==2 else preload("res://timber_builder.gd").footprint(selector,_timber_shape())
	if not plan.ok:timber_hint.text=plan.error;grid.queue_redraw();return
	for p in plan.cells:grid.object_preview[p]=true
	grid.queue_redraw()
	if timber_mode.selected==2:timber_hint.text="%d source-grade ramp cells, %d solid side flanks, %d lower landing cells. The upper and lower open connections must already be prepared."%[plan.slope.size(),plan.flanks.size(),plan.foot.size()]
	else:timber_hint.text="%d retaining panels, %d backing cells, %d open deck cells."%[plan.fronts.size(),plan.backs.size(),plan.deck.size()]

func _apply_timber()->void:
	var result:=_attempt_construction(func(draft:Dictionary):return preload("res://timber_ramp_builder.gd").apply(draft,source,timber_donor,timber_family,selector) if timber_mode.selected==2 else preload("res://timber_builder.gd").apply(draft,source,timber_donor,timber_family,selector,_timber_shape()))
	if not result.ok:timber_hint.text=result.error;return
	_accept_blank(result);grid.object_preview.clear();grid.queue_redraw()
	if timber_mode.selected==2:status.text="%d welded %d-unit ramp cells, %d flank cells and %d exact source-profile faces. Lower and upper landings connected; one undo."%[result.slope_cells,result.grade,result.flank_cells,result.faces]
	else:status.text="%d native timber panels, %d floor trim cells, %d deck cells, %d source-profile faces (%d end faces). One undo."%[result.panels,result.foot_trim,result.deck,result.faces,result.terminations]
	timber_window.hide()
func _show_cavern()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	var art:=_selected_asset()
	if art.get("kind","")!="ground_material":status.text="Select a native cavern floor in Terrain autotiles.";return
	cavern_donor=asset_source;cavern_family=int(art.family);cavern_style=preload("res://cavern_source.gd").learn(cavern_donor,cavern_family)
	if not cavern_style.ok:status.text=cavern_style.error;return
	if cavern_window==null:
		cavern_window=Window.new();cavern_window.title="Native cavern / winding tunnel builder";cavern_window.size=Vector2i(650,330);add_child(cavern_window)
		cavern_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();cavern_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);cavern_window.add_child(box)
		cavern_hint=Label.new();cavern_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(cavern_hint)
		cavern_path=LineEdit.new();cavern_path.placeholder_text="x,y; x,y; ... corridor centerline";box.add_child(cavern_path)
		cavern_capture=CheckButton.new();cavern_capture.text="Click map cells to draw a winding corridor";box.add_child(cavern_capture)
		var form:=GridContainer.new();form.columns=2;box.add_child(form)
		var label:=Label.new();label.text="Open corridor radius (cells)";form.add_child(label)
		cavern_radius=SpinBox.new();cavern_radius.min_value=1;cavern_radius.max_value=6;cavern_radius.value=2;form.add_child(cavern_radius)
		label=Label.new();label.text="Dark outer cap (cells)";form.add_child(label)
		cavern_cap=SpinBox.new();cavern_cap.min_value=1;cavern_cap.max_value=3;cavern_cap.value=2;form.add_child(cavern_cap)
		var reset:=Button.new();reset.text="Clear path";box.add_child(reset);reset.pressed.connect(func():cavern_path.clear();grid.object_preview.clear();grid.queue_redraw())
		var preview:=Button.new();preview.text="Preview cavern footprint";box.add_child(preview);preview.pressed.connect(_preview_cavern)
		var build:=Button.new();build.text="Excavate native cavern";box.add_child(build);build.pressed.connect(_apply_cavern)
	cavern_capture.button_pressed=false
	cavern_hint.text="AREA%03d: %d observed floor, rock and cap cells; welded %d + %d grades. Draw an independent winding corridor on blank or level terrain. Floor is walkable; rock and dark cap are solid. Unobserved corner profiles use explicitly reported source-guided nearby art."%[cavern_donor.area,cavern_style.observations,cavern_style.inner,cavern_style.outer]
	tool_selector.select(0);_set_canvas_tool(0);cavern_window.popup_centered()

func _cavern_add_point()->void:
	if selector.x<1:return
	var entry:="%d,%d"%[selector.x,selector.y]
	if not cavern_path.text.is_empty() and cavern_path.text.split(";")[-1].strip_edges()==entry:return
	cavern_path.text+=("; " if not cavern_path.text.is_empty() else "")+entry

func _preview_cavern()->void:
	grid.object_preview.clear()
	var route:=preload("res://fence_builder.gd").parse_path(cavern_path.text)
	if not route.ok:cavern_hint.text=route.error;grid.queue_redraw();return
	var plan:=preload("res://cavern_builder.gd").footprint(route.points,int(cavern_radius.value),int(cavern_cap.value),cavern_style,int(document.get("void_height",document.get("base_height",0))))
	if not plan.ok:cavern_hint.text=plan.error;grid.queue_redraw();return
	for p in plan.cells:grid.object_preview[p]=true
	grid.queue_redraw();cavern_hint.text="%d open floor cells, %d blocked rock/cap cells; native floor elevation %d."%[plan.floor.size(),plan.cells.size()-plan.floor.size(),plan.floor_z]

func _apply_cavern()->void:
	var route:=preload("res://fence_builder.gd").parse_path(cavern_path.text)
	if not route.ok:cavern_hint.text=route.error;return
	var result:=_attempt_construction(func(draft:Dictionary):return preload("res://cavern_builder.gd").apply(draft,source,cavern_donor,cavern_family,route.points,int(cavern_radius.value),int(cavern_cap.value)))
	if not result.ok:cavern_hint.text=result.error;return
	_accept_blank(result);grid.object_preview.clear();grid.queue_redraw()
	status.text="%d open cells, %d exact native rock profiles, %d source-guided nearby profiles, %d native art variants. One undo."%[result.walk,result.exact,result.approximate,result.variants]
	cavern_window.hide()
func _show_tree_shade()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	var art:=_selected_asset()
	if art.get("kind","")!="ground_material":status.text="Select the actual lawn family in Terrain autotiles.";return
	tree_shade_style=preload("res://tree_shade.gd").learn(asset_source,int(art.family),smart_ground)
	if not tree_shade_style.ok:status.text=tree_shade_style.error;return
	if tree_shade_window==null:
		tree_shade_window=Window.new();tree_shade_window.title="Native shade beneath existing trees";tree_shade_window.size=Vector2i(620,360);add_child(tree_shade_window)
		tree_shade_window.close_requested.connect(func():_clear_contact_shade();tree_shade_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);tree_shade_window.add_child(box)
		tree_shade_hint=Label.new();tree_shade_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(tree_shade_hint)
		tree_shade_all=CheckButton.new();tree_shade_all.text="All existing qualifying trees (otherwise selected placement)";box.add_child(tree_shade_all)
		_button(box,"Preview native tree shade",_preview_tree_shade)
		_button(box,"Apply shade (one undo)",_apply_tree_shade)
		var cleanup:=Label.new();cleanup.text="After moving or removing a tree, select its former anchor and repaint only a complete orphan shade motif with surrounding clean lawn.";cleanup.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(cleanup)
		_button(box,"Preview repaint at selected former tree cell",_preview_orphan_tree_shade)
		_button(box,"Repaint orphan shade (one undo)",_apply_orphan_tree_shade)
	tree_shade_hint.text="%d repeated original 3x3 motifs across %d exact tree variants. Use the selected original lawn and individually placed matching Native vegetation. Flat unedited lawn only; paths, slopes and incompatible plants are skipped. Art is baked, not dynamic."%[tree_shade_style.observations,tree_shade_style.variants.size()]
	tool_selector.select(0);_set_canvas_tool(0);tree_shade_window.popup_centered()

func _orphan_tree_shade_plan()->Dictionary:
	return preload("res://tree_shade.gd").orphan_plan(document,source,tree_shade_style,selector)

func _preview_orphan_tree_shade()->void:
	_clear_contact_shade()
	var result:=_orphan_tree_shade_plan()
	if not result.ok:tree_shade_hint.text=result.error;return
	var g=tree_shade_style.ground
	grid.paint_preview=result.preview_tiles
	for p in result.patch:grid.floor_preview[p]=g.preview_swatch(result,p)
	grid.queue_redraw()
	tree_shade_hint.text="Preview: repaint nine former shade cells using %d verified surrounding lawn variants. Other cells unchanged."%result.variants

func _apply_orphan_tree_shade()->void:
	var result:=_orphan_tree_shade_plan()
	if not result.ok:_clear_contact_shade();tree_shade_hint.text=result.error;return
	var commit:Dictionary=tree_shade_style.ground.commit(source,document,result)
	if not commit.ok:tree_shade_hint.text=commit.error;return
	_accept_blank(commit);_clear_contact_shade();tree_shade_window.hide()
	status.text="Repainted nine orphan shade cells using surrounding native lawn. One undo."
func _tree_shade_plan()->Dictionary:
	var indices:Array[int]=[]
	if tree_shade_all.button_pressed:
		for i in document.composites.size():indices.append(i)
	elif not placements_list.disabled:indices.append(placements_list.get_selected_id())
	return preload("res://tree_shade.gd").plan(document,source,tree_shade_style,indices)

func _tree_shade_summary(result:Dictionary)->String:
	return "%d matching trees, %d shade cells; %d incompatible, %d protected, %d sloped/boundary, %d already matched."%[result.trees,result.patch.size(),result.incompatible,result.protected,result.relief,result.already]

func _preview_tree_shade()->void:
	_clear_contact_shade()
	var result:=_tree_shade_plan()
	if not result.ok:tree_shade_hint.text=result.error;return
	var g=tree_shade_style.ground
	grid.paint_preview=result.preview_tiles
	for p in result.patch:grid.floor_preview[p]=g.preview_swatch(result,p)
	grid.queue_redraw();tree_shade_hint.text="Preview: "+_tree_shade_summary(result)

func _apply_tree_shade()->void:
	var result:=_tree_shade_plan()
	if not result.ok:tree_shade_hint.text=result.error;return
	if result.patch.is_empty():_clear_contact_shade();tree_shade_hint.text=_tree_shade_summary(result)+" No ground changed.";return
	var commit:Dictionary=tree_shade_style.ground.commit(source,document,result)
	if not commit.ok:tree_shade_hint.text=commit.error;return
	_accept_blank(commit);_clear_contact_shade();tree_shade_window.hide()
	status.text="Applied native tree shade: "+_tree_shade_summary(result)+" One undo."

func _clear_contact_shade()->void:
	grid.paint_preview.clear();grid.floor_preview.clear();grid.object_preview.clear();grid.queue_redraw()

func _show_contact_shade()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	var art:=_selected_asset()
	if art.get("kind","")!="ground_material":status.text="Select a native lawn or ground material in Terrain autotiles.";return
	contact_shade_style=preload("res://contact_shade.gd").learn(asset_source,int(art.family),smart_ground)
	if not contact_shade_style.ok:status.text=contact_shade_style.error;return
	if contact_shade_window==null:
		contact_shade_window=Window.new();contact_shade_window.title="Native contact ground shade";contact_shade_window.size=Vector2i(570,240);add_child(contact_shade_window)
		contact_shade_window.close_requested.connect(func():_clear_contact_shade();contact_shade_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);contact_shade_window.add_child(box)
		contact_shade_hint=Label.new();contact_shade_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(contact_shade_hint)
		contact_shade_all=CheckButton.new();contact_shade_all.text="All qualifying authored buildings (otherwise selected placement)";box.add_child(contact_shade_all)
		_button(box,"Preview source contact shade",_preview_contact_shade)
		_button(box,"Apply contact shade (one undo)",_apply_contact_shade)
	contact_shade_hint.text="%d repeated native ground-edge observations, %d oriented edge/corner patterns. Choose a solid authored building from the placements list, or process all. Only untouched matching ground is considered. Baked native artwork, not a dynamic shadow."%[contact_shade_style.observations,contact_shade_style.patterns.size()]
	tool_selector.select(0);_set_canvas_tool(0);contact_shade_window.popup_centered()

func _contact_shade_plan()->Dictionary:
	var indices:Array[int]=[]
	if contact_shade_all.button_pressed:
		for i in document.composites.size():indices.append(i)
	elif not placements_list.disabled:indices.append(placements_list.get_selected_id())
	return preload("res://contact_shade.gd").plan(document,source,contact_shade_style,indices)

func _preview_contact_shade()->void:
	_clear_contact_shade()
	var result:=_contact_shade_plan()
	if not result.ok:contact_shade_hint.text=result.error;return
	var g=contact_shade_style.ground
	grid.paint_preview=result.preview_tiles
	for p in result.patch:grid.floor_preview[p]=g.preview_swatch(result,p)
	grid.queue_redraw();contact_shade_hint.text="Preview: %d source shade cells around %d structures; %d unqualified or protected cells left alone."%[result.patch.size(),result.structures,result.skipped]

func _apply_contact_shade()->void:
	var result:=_contact_shade_plan()
	if not result.ok:contact_shade_hint.text=result.error;return
	if result.patch.is_empty():_clear_contact_shade();contact_shade_hint.text="No additional qualifying shade cells; existing terrain is unchanged.";return
	var commit:Dictionary=contact_shade_style.ground.commit(source,document,result)
	if not commit.ok:contact_shade_hint.text=commit.error;return
	_accept_blank(commit);_clear_contact_shade();contact_shade_window.hide()
	status.text="Applied %d verified source terrain contact shade cells. Heights, collision and unrelated ground remain unchanged; one undo."%result.patch.size()

func _show_grove()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	var art:=_selected_asset()
	if art.get("kind","")!="ground_material":status.text="Select the native lawn in Terrain autotiles.";return
	grove_donor=asset_source;grove_style=preload("res://grove_source.gd").learn(grove_donor,int(art.family))
	if not grove_style.ok:status.text=grove_style.error;return
	if grove_window==null:
		grove_window=Window.new();grove_window.title="Native woodland grove / understory designer";grove_window.size=Vector2i(580,440);add_child(grove_window)
		grove_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();grove_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);grove_window.add_child(box)
		grove_hint=Label.new();grove_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(grove_hint)
		var form:=GridContainer.new();form.columns=2;box.add_child(form)
		for row in [["trees","Tree count",0,128,24],["understory","Small plant count",0,128,12],["spacing","Minimum tree spacing",3,16,5],["seed","Placement seed",0,999999,53],["width","Region width",3,250,24],["height","Region height",3,250,24]]:
			var label:=Label.new();label.text=row[1];form.add_child(label)
			var spin:=SpinBox.new();spin.min_value=row[2];spin.max_value=row[3];spin.value=row[4];form.add_child(spin);grove_fields[row[0]]=spin
		grove_whole=CheckButton.new();grove_whole.text="Entire map (otherwise selected cell is region top-left)";grove_whole.button_pressed=true;box.add_child(grove_whole)
		grove_solid=CheckButton.new();grove_solid.text="Solid tree trunks (ordinary blocked cells)";grove_solid.button_pressed=true;box.add_child(grove_solid)
		grove_balanced=CheckButton.new();grove_balanced.text="Even mix of verified plant variants";box.add_child(grove_balanced)
		var preview:=Button.new();preview.text="Preview grove placement";box.add_child(preview);preview.pressed.connect(_preview_grove)
		var build:=Button.new();build.text="Plant native grove";box.add_child(build);build.pressed.connect(_apply_grove)
	if grove_style.understory.is_empty():grove_fields.understory.value=0
	grove_hint.text="AREA%03d: %d identical source shade motifs, %d tree variants and %d small plants. Select existing flat native lawn. The brush keeps paths, slopes, spawns and structures untouched."%[grove_donor.area,grove_style.witnesses,grove_style.trees.size(),grove_style.understory.size()]
	tool_selector.select(0);_set_canvas_tool(0);grove_window.popup_centered()

func _grove_shape()->Dictionary:
	var shape:Dictionary={"solid":grove_solid.button_pressed,"balanced":grove_balanced.button_pressed}
	for key in ["trees","understory","spacing","seed"]:shape[key]=int(grove_fields[key].value)
	if not grove_whole.button_pressed:shape.bounds=Rect2i(selector,Vector2i(int(grove_fields.width.value),int(grove_fields.height.value)))
	return shape

func _preview_grove()->void:
	grid.object_preview.clear()
	var result:=preload("res://grove_builder.gd").plan(document,source,grove_donor,grove_style,_grove_shape())
	if not result.ok:grove_hint.text=result.error;grid.queue_redraw();return
	for p in result.caps:grid.object_preview[p]=Color(0.16,0.55,0.27,0.35)
	for p in result.trees:grid.object_preview[p]=Color(0.1,0.9,0.3,0.75)
	for p in result.understory:grid.object_preview[p]=Color(0.9,0.8,0.25,0.75)
	grid.queue_redraw();grove_hint.text="Preview: %d/%d trees, %d/%d small plants; %d eligible shade footprints."%[result.trees.size(),result.requested[0],result.understory.size(),result.requested[1],result.candidates]

func _apply_grove()->void:
	var result:=_attempt_construction(func(draft:Dictionary):return preload("res://grove_builder.gd").apply(draft,source,grove_donor,grove_style,_grove_shape()))
	if not result.ok:grove_hint.text=result.error;return
	_accept_blank(result);grid.object_preview.clear();grid.queue_redraw()
	status.text="Planted %d/%d trees with %d native shade cells and %d/%d small plants; one undo."%[result.trees,result.plan.requested[0],result.shade,result.understory,result.plan.requested[1]]
	grove_window.hide()

func _show_ladder_terrace()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	var art:=_selected_asset()
	if art.get("kind","")!="ground_material":status.text="Select native terrace ground in Terrain autotiles.";return
	ladder_donor=asset_source;ladder_learned=preload("res://ladder_terrace_builder.gd").learn(ladder_donor,int(art.family))
	if not ladder_learned.ok:status.text=ladder_learned.error;return
	if ladder_window==null:
		ladder_window=Window.new();ladder_window.title="Native ladder access / raised landing";ladder_window.size=Vector2i(630,280);add_child(ladder_window)
		ladder_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();ladder_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);ladder_window.add_child(box)
		ladder_hint=Label.new();ladder_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(ladder_hint)
		ladder_variant=OptionButton.new();box.add_child(ladder_variant)
		ladder_mode=OptionButton.new();ladder_mode.add_item("Build raised landing (selected cell = top-left)");ladder_mode.add_item("Install on existing east edge (selected cell = first ladder tile)");box.add_child(ladder_mode)
		var form:=HBoxContainer.new();box.add_child(form)
		var label:=Label.new();label.text="Raised landing width";form.add_child(label)
		ladder_width=SpinBox.new();ladder_width.min_value=3;ladder_width.max_value=20;ladder_width.value=5;form.add_child(ladder_width)
		ladder_mode.item_selected.connect(func(i):ladder_width.editable=i==0;grid.object_preview.clear();grid.queue_redraw())
		ladder_variant.item_selected.connect(func(_i):grid.object_preview.clear();grid.queue_redraw())
		var preview:=Button.new();preview.text="Preview ladder and landing";box.add_child(preview);preview.pressed.connect(_preview_ladder)
		var build:=Button.new();build.text="Build native ladder access";box.add_child(build);build.pressed.connect(_apply_ladder)
	ladder_variant.clear()
	for s in ladder_learned.styles:ladder_variant.add_item("%d-unit east drop | %d native ladder cells | source (%d,%d)%s"%[s.drop,s.length,s.origin.x,s.origin.y," | existing edge only" if s.south.is_empty() else ""])
	ladder_variant.select(0);ladder_mode.select(0);ladder_width.editable=true
	ladder_hint.text="AREA%03d: %d observed flat east-facing ladder runs. Select a source-qualified drop and landing width. The exact native B3 cells and reach restrictions are preserved; no invented slope or ladder codes."%[ladder_donor.area,ladder_learned.styles.size()]
	tool_selector.select(0);_set_canvas_tool(0);ladder_window.popup_centered()

func _ladder_style()->Dictionary:
	if ladder_variant.selected<0:return {}
	return ladder_learned.styles[ladder_variant.selected]

func _preview_ladder()->void:
	grid.object_preview.clear()
	var style:=_ladder_style()
	if style.is_empty():ladder_hint.text="Select a source ladder style.";grid.queue_redraw();return
	var plan:=preload("res://ladder_terrace_builder.gd").footprint(selector,int(ladder_width.value),style,ladder_mode.selected==1)
	if not plan.ok:ladder_hint.text=plan.error;grid.queue_redraw();return
	for p in plan.landings:grid.object_preview[p]=Color(0.25,0.7,0.9,0.35)
	for p in plan.cells:grid.object_preview[p]=Color(0.2,0.8,0.45,0.48)
	for p in plan.ladder:grid.object_preview[p]=Color(1.0,0.75,0.15,0.8)
	grid.queue_redraw();ladder_hint.text="%d-unit native east drop, %d exact ladder cells, %d affected upper cells."%[style.drop,style.length,plan.cells.size()]

func _apply_ladder()->void:
	var result:=_attempt_construction(func(draft:Dictionary):return preload("res://ladder_terrace_builder.gd").apply(draft,source,ladder_donor,ladder_learned,_ladder_style(),selector,int(ladder_width.value),ladder_mode.selected==1))
	if not result.ok:ladder_hint.text=result.error;return
	_accept_blank(result);grid.object_preview.clear();grid.queue_redraw()
	status.text="%d native B3 ladder cells, upper %d / lower %d, source traversal proof. One undo."%[result.changed,result.high,result.low]
	ladder_window.hide()


func _show_desert_dressing()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	var art:=_selected_asset()
	if art.get("kind","")!="ground_material":status.text="Select the native outdoor ground in Terrain autotiles.";return
	desert_donor=asset_source;desert_style=preload("res://desert_dressing_builder.gd").learn(desert_donor,int(art.family))
	if not desert_style.ok:status.text=desert_style.error;return
	if desert_window==null:
		desert_window=Window.new();desert_window.title="Native desert scenery / ground detail scatter";desert_window.size=Vector2i(610,430);add_child(desert_window)
		desert_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();desert_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);desert_window.add_child(box)
		desert_hint=Label.new();desert_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(desert_hint)
		var form:=GridContainer.new();form.columns=2;box.add_child(form)
		for row in [["objects","Standing object count",0,128,24],["details","Open ground detail count",0,128,40],["spacing","Minimum object spacing",3,16,4],["seed","Placement seed",0,999999,37],["width","Region width",3,250,24],["height","Region height",3,250,24]]:
			var label:=Label.new();label.text=row[1];form.add_child(label)
			var spin:=SpinBox.new();spin.min_value=row[2];spin.max_value=row[3];spin.value=row[4];form.add_child(spin);desert_fields[row[0]]=spin
		desert_whole=CheckButton.new();desert_whole.text="Entire map (otherwise selected cell is region top-left)";desert_whole.button_pressed=true;box.add_child(desert_whole)
		desert_slope=CheckButton.new();desert_slope.text="Prefer native-matched slopes";desert_slope.button_pressed=true;box.add_child(desert_slope)
		desert_balanced=CheckButton.new();desert_balanced.text="Favor an even mix of verified standing prop variants";desert_balanced.button_pressed=true;box.add_child(desert_balanced)
		var preview:=Button.new();preview.text="Preview source-qualified positions";box.add_child(preview);preview.pressed.connect(_preview_desert)
		var build:=Button.new();build.text="Scatter native scenery";box.add_child(build);build.pressed.connect(_apply_desert)
	if desert_style.billboards.is_empty():desert_fields.objects.value=0
	if desert_style.details.is_empty():desert_fields.details.value=0
	desert_hint.text="AREA%03d: %d standing variants, %d exact object profiles, %d open detail profiles. Source-matched props preserve existing slopes and block only their physical anchors. Ground details stay open."%[desert_donor.area,desert_style.variants.size(),desert_style.billboards.size(),desert_style.details.size()]
	tool_selector.select(0);_set_canvas_tool(0);desert_window.popup_centered()

func _desert_shape()->Dictionary:
	var shape:Dictionary={"prefer_slopes":desert_slope.button_pressed,"balanced":desert_balanced.button_pressed}
	for key in ["objects","details","spacing","seed"]:shape[key]=int(desert_fields[key].value)
	if not desert_whole.button_pressed:shape.bounds=Rect2i(selector,Vector2i(int(desert_fields.width.value),int(desert_fields.height.value)))
	return shape

func _preview_desert()->void:
	grid.object_preview.clear()
	var result:=preload("res://desert_dressing_builder.gd").plan(document,source,desert_donor,desert_style,_desert_shape())
	if not result.ok:desert_hint.text=result.error;grid.queue_redraw();return
	for p in result.objects:grid.object_preview[p]=Color(0.25,0.85,0.32,0.72)
	for p in result.details:grid.object_preview[p]=Color(0.95,0.79,0.22,0.68)
	grid.queue_redraw();desert_hint.text="%d/%d props (%d on slopes), %d/%d open details (%d on slopes); %d candidate cells."%[result.objects.size(),result.requested[0],result.sloped_objects,result.details.size(),result.requested[1],result.sloped_details,result.candidates]

func _apply_desert()->void:
	var result:=_attempt_construction(func(draft:Dictionary):return preload("res://desert_dressing_builder.gd").apply(draft,source,desert_donor,desert_style,_desert_shape()))
	if not result.ok:desert_hint.text=result.error;return
	_accept_blank(result);grid.object_preview.clear();grid.queue_redraw()
	status.text="Placed %d/%d native props and %d/%d open details; terrain heights preserved. One undo."%[result.objects,result.plan.requested[0],result.details,result.plan.requested[1]]
	desert_window.hide()


func _workbench_context()->void:
	if workbench==null:return
	var label:="No original media selected"
	if asset_source.get("ok",false):
		label="AREA%03d"%int(asset_source.area)
		var ref:=_selected_asset()
		if not ref.is_empty():label+=" · "+str(ref.get("name","Selected asset"))
		else:label+=" · no swatch selected"
	var custom:bool=int(document.get("target_area",-1))==200 and int(document.get("version",0))>=7
	workbench.set_context(not media_root.is_empty(),custom,label)

func _show_workbench()->void:
	if workbench_window==null:
		workbench_window=Window.new();workbench_window.title="BOF3 Construction Workbench";workbench_window.size=Vector2i(1000,700);workbench_window.min_size=Vector2i(860,520);add_child(workbench_window)
		workbench_window.close_requested.connect(workbench_window.hide)
		workbench=Workbench.new();workbench_window.add_child(workbench);workbench.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
		workbench.requested.connect(_workbench_requested)
	_workbench_context();workbench_window.popup_centered()

func _workbench_select_source(b:Dictionary)->bool:
	if media_root.is_empty():workbench.report("Load original media first.");return false
	var area:int=b.area
	if area<0 or area>=asset_area.item_count:workbench.report("The benchmark AREA is not available.");return false
	asset_dock.show()
	asset_search.text=""
	asset_category.select(2 if int(b.wall_offset)>=0 else 9)
	asset_area.select(area);_load_assets(area)
	if not asset_source.get("ok",false) or int(asset_source.get("area",-1))!=area:workbench.report("Could not load benchmark AREA%03d."%area);return false
	if int(b.family)>=0 or int(b.wall_offset)>=0:
		if int(b.family)>=0 and smart_ground!=null and smart_ground.fixture_roles.get(int(b.family),{}).get("role","")=="structural":
			asset_category.select(13);_filter_assets()
		for i in asset_list.item_count:
			var ref:Dictionary=asset_list.get_item_metadata(i)
			var match_ref:bool=(ref.get("kind","")=="ground_material" and int(ref.get("family",-1))==int(b.family)) if int(b.family)>=0 else (int(ref.get("category",0))==2 and int(ref.get("offset",-1))==int(b.wall_offset))
			if match_ref:
				asset_list.select(i);asset_list.ensure_current_is_visible();_asset_selected(i);_workbench_context();return true
		_workbench_context();workbench.report("The verified benchmark swatch was not found in this disc's palette. Choose another source manually.");return false
	_workbench_context();return true

func _workbench_requested(id:String,b:Dictionary,open_tool:bool)->void:
	var row:=Workbench.find(id)
	if row.is_empty():return
	if not b.is_empty() and not _workbench_select_source(b):return
	if not open_tool:
		workbench.report("Selected "+Workbench.source_label(b)+". Prepare the map using the palette, then open the builder.");return
	if media_root.is_empty():workbench.report("Load original media first.");return
	if row.custom and (int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7):workbench.report("Open an authored custom AREA200 draft first.");return
	if row.has("canvas"):
		tool_selector.select(int(row.canvas));_set_canvas_tool(int(row.canvas));workbench_window.hide();return
	# The same handler as Tools; no independent material eligibility rule.
	var previous:Variant=get(str(row.window))
	if previous is Window and previous.visible:previous.hide()
	Callable(self,row.handler).call()
	var opened:Variant=get(str(row.window))
	if opened is Window and opened.visible:
		if row.has("form"):
			construction_designer.form.select(int(row.form));construction_designer._form_changed()
		workbench_window.hide()
	else:workbench.report(status.text)



func _show_spire()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	spire_donor=asset_source;spire_style=preload("res://spire_builder.gd").learn(spire_donor)
	if not spire_style.ok:status.text=spire_style.error;return
	if spire_window==null:
		spire_window=Window.new();spire_window.title="Native spired pedestal / roof designer";spire_window.size=Vector2i(660,390);add_child(spire_window)
		spire_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();spire_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);spire_window.add_child(box)
		spire_hint=Label.new();spire_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(spire_hint)
		spire_variant=OptionButton.new();box.add_child(spire_variant)
		spire_capture=CheckButton.new();spire_capture.text="Click map to add a spire center";box.add_child(spire_capture)
		var row:=HBoxContainer.new();box.add_child(row)
		for pair in [["Add selected cell",_spire_add],["Remove selected",_spire_remove],["Clear all",_spire_clear]]:
			var b:=Button.new();b.text=pair[0];row.add_child(b);b.pressed.connect(pair[1])
		spire_list=ItemList.new();spire_list.size_flags_vertical=Control.SIZE_EXPAND_FILL;box.add_child(spire_list)
		var preview:=Button.new();preview.text="Preview full foundations and open perimeters";box.add_child(preview);preview.pressed.connect(_preview_spire)
		var build:=Button.new();build.text="Build the spired structures";box.add_child(build);build.pressed.connect(_apply_spire)
	spire_placements.clear();spire_list.clear();spire_variant.clear()
	for key:Vector2i in spire_style.styles:
		spire_variant.add_item("%dx%d native foundation | %d rise | %d witnesses"%[key.x*2+1,key.x*2+1,key.y,spire_style.styles[key].size()])
		spire_variant.set_item_metadata(spire_variant.item_count-1,key)
	spire_variant.select(0);spire_capture.button_pressed=false
	spire_hint.text="AREA%03d: %d repeated spire records, %d verified foundation variants. Paint matching level source ground; place centers with an open native margin. Each spire includes the real eight-face roof assembly."%[spire_donor.area,spire_style.observations,spire_style.styles.size()]
	tool_selector.select(0);_set_canvas_tool(0);spire_window.popup_centered()

func _spire_add()->void:
	if selector.x<1 or spire_variant.selected<0:return
	var key:Vector2i=spire_variant.get_selected_metadata()
	if spire_placements.any(func(e):return e.at==selector):return
	spire_placements.append({"at":selector,"style":key})
	spire_list.add_item("(%d,%d) | %dx%d foundation"%[selector.x,selector.y,key.x*2+1,key.x*2+1]);spire_list.select(spire_list.item_count-1)
	_preview_spire()

func _spire_remove()->void:
	var selected:=spire_list.get_selected_items()
	if selected.is_empty():return
	spire_placements.remove_at(selected[0]);spire_list.remove_item(selected[0]);_preview_spire()

func _spire_clear()->void:
	spire_placements.clear();spire_list.clear();grid.object_preview.clear();grid.queue_redraw()

func _preview_spire()->void:
	grid.object_preview.clear()
	var l:=Codec.Blank.layout(document,source);var plan:=preload("res://spire_builder.gd").footprint(Vector2i(l.width,l.height),spire_style,spire_placements)
	if not plan.ok:spire_hint.text=plan.error;grid.queue_redraw();return
	for p in plan.stone:grid.object_preview[p]=Color(0.8,0.59,0.22,0.55)
	for p in plan.ring:grid.object_preview[p]=Color(0.2,0.78,0.42,0.45)
	for e in spire_placements:grid.object_preview[e.at]=Color(0.94,0.49,0.13,0.8)
	grid.queue_redraw();spire_hint.text="%d native spires, %d blocked foundation cells, %d open native perimeter cells."%[plan.placements.size(),plan.stone.size(),plan.ring.size()]

func _apply_spire()->void:
	var result:=_attempt_construction(func(draft:Dictionary):return preload("res://spire_builder.gd").apply(draft,source,spire_donor,spire_style,spire_placements))
	if not result.ok:spire_hint.text=result.error;return
	spire_window.hide();_accept_blank(result);grid.object_preview.clear();grid.queue_redraw()
	status.text="%d complete spires, %d solid foundation cells, %d source retaining faces, %d exact roof faces. One undo."%[result.plan.placements.size(),result.foundation,result.walls,result.faces]



func _reverse_points()->Array[Vector2i]:
	var points:Array[Vector2i]=[]
	if reverse_all!=null and reverse_all.button_pressed:
		for y in range(1,int(grid.source.height)-1):
			for x in range(1,int(grid.source.width)-1):points.append(Vector2i(x,y))
	elif not grid.region.is_empty():points.assign(grid.region)
	elif selector.x>=0:points.append(selector)
	return points

func _show_reverse_retaining()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	reverse_donor=asset_source
	var swatch:=_selected_asset()
	reverse_seed=int(swatch.offset) if int(swatch.get("category",0))==2 else -1
	if reverse_window==null:
		reverse_window=Window.new();reverse_window.title="Native reverse retaining faces";reverse_window.size=Vector2i(720,245);add_child(reverse_window)
		reverse_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();reverse_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);reverse_window.add_child(box)
		var help:=Label.new();help.text="Fill north/west descending edges with opaque rotated source wall links or exact original scene faces. Choose the source AREA or Wall link swatch and select high cells. Exact profiles only; collision is unchanged.";help.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(help)
		reverse_mode=OptionButton.new();reverse_mode.add_item("Complete walls (opaque rotated native links)");reverse_mode.add_item("Exact original reverse scene faces (may be transparent)");box.add_child(reverse_mode);reverse_mode.item_selected.connect(func(_i):_learn_reverse_retaining())
		reverse_all=CheckBox.new();reverse_all.text="Find matching edges across the whole custom map";box.add_child(reverse_all);reverse_all.toggled.connect(func(_v):_preview_reverse_retaining())
		var buttons:=HBoxContainer.new();box.add_child(buttons)
		_button(buttons,"Preview selected high cells",_preview_reverse_retaining);_button(buttons,"Install matching faces",_apply_reverse_retaining)
		reverse_hint=Label.new();reverse_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(reverse_hint)
	tool_selector.select(0);_set_canvas_tool(0);reverse_window.popup_centered();_learn_reverse_retaining()

func _learn_reverse_retaining()->void:
	var b:=preload("res://reverse_retaining_builder.gd")
	reverse_style=b.learn_links(reverse_donor,reverse_seed) if reverse_mode.selected==0 else b.learn(reverse_donor)
	if not reverse_style.ok:
		reverse_hint.text=reverse_style.error;status.text=reverse_style.error;grid.object_preview.clear();grid.queue_redraw();return
	_preview_reverse_retaining()

func _preview_reverse_retaining()->void:
	grid.object_preview.clear()
	if not reverse_style.get("ok",false):grid.queue_redraw();return
	var b:=preload("res://reverse_retaining_builder.gd");var matches:=0;var unsupported:=0
	if reverse_style.get("ok",false):
		for p in _reverse_points():
			for west in [false,true]:
				var e:=b.edge(grid.source,p,west)
				if e.is_empty():continue
				if reverse_style.shapes.has(e.shape):
					matches+=1;grid.object_preview[p]=Color(0.12,0.88,0.55,0.36)
				else:
					unsupported+=1
					if not grid.object_preview.has(p):grid.object_preview[p]=Color(0.95,0.65,0.1,0.35)
	reverse_hint.text="AREA%03d: %d native source faces, %d matching selected edges, %d unmatched profiles. Green = source profile; amber = unsupported."%[int(reverse_donor.area),reverse_style.witnesses.size(),matches,unsupported]
	grid.queue_redraw()

func _apply_reverse_retaining()->void:
	var r:=_attempt_construction(func(draft:Dictionary):return preload("res://reverse_retaining_builder.gd").apply(draft,source,_reverse_points(),reverse_donor,reverse_style))
	if not r.ok:reverse_hint.text=r.error;status.text=r.error;return
	reverse_window.hide();_accept_blank(r);grid.object_preview.clear();grid.queue_redraw()
	status.text="%d exact source reverse faces installed; %d already covered, %d unsupported profiles left unchanged. One undo."%[r.changed,r.skipped,r.unsupported.size()]

func _show_moving_fixtures(ref:Dictionary={})->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	var donor:=asset_source if ref.is_empty() else Codec.read_original(media_root,int(ref.area))
	if not ref.is_empty() and (not donor.get("ok",false) or donor.source_sha256!=ref.source_sha256):status.text="Native fixture source fingerprint changed. Reload media.";return
	var rows:=preload("res://moving_fixture_builder.gd").all_models(donor)
	var chosen:=0
	if not ref.is_empty():
		chosen=-1
		for i in rows.size():
			if int(rows[i].offset)==int(ref.offset):chosen=i;break
		if chosen<0:status.text="Native fixture record is no longer available.";return
	if rows.is_empty():status.text="Choose a source AREA containing native moving or static angled fixtures from the Construction Workbench.";return
	moving_donor=donor;moving_rows=rows
	if moving_window==null:
		moving_window=Window.new();moving_window.title="Native 3D fixtures / static or moving (editor only)";moving_window.size=Vector2i(680,650);add_child(moving_window)
		moving_window.close_requested.connect(func():moving_timer.stop();grid.object_preview.clear();grid.queue_redraw();moving_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);moving_window.add_child(box)
		moving_hint=Label.new();moving_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(moving_hint)
		moving_choices=OptionButton.new();box.add_child(moving_choices);moving_choices.item_selected.connect(func(_i):_moving_select())
		moving_preview=preload("res://moving_fixture_preview.gd").new();moving_preview.custom_minimum_size=Vector2(620,240);moving_preview.size_flags_vertical=Control.SIZE_EXPAND_FILL;box.add_child(moving_preview)
		var controls:=HBoxContainer.new();box.add_child(controls)
		var l:=Label.new();l.text="Phase tick";controls.add_child(l);moving_phase=SpinBox.new();moving_phase.min_value=0;moving_phase.max_value=64;moving_phase.step=1;controls.add_child(moving_phase)
		moving_phase.value_changed.connect(func(v):moving_preview.set_phase(int(v)))
		moving_play=CheckButton.new();moving_play.text="Play isolated original";controls.add_child(moving_play)
		moving_timer=Timer.new();moving_timer.wait_time=1.0/30.0;add_child(moving_timer)
		moving_timer.timeout.connect(func():if moving_window.visible:moving_phase.value=posmod(int(moving_phase.value)+1,int(moving_phase.max_value)))
		moving_play.toggled.connect(func(v):
			if v:moving_timer.start()
			else:moving_timer.stop())
		var row:=HBoxContainer.new();box.add_child(row)
		var l2:=Label.new();l2.text="Vertical adjustment";row.add_child(l2);moving_lift=SpinBox.new();moving_lift.min_value=-64;moving_lift.max_value=64;moving_lift.value=0;row.add_child(moving_lift);moving_lift.value_changed.connect(func(_v):_preview_moving_footprint())
		var orientation:=Label.new();orientation.text="Orientation";row.add_child(orientation);moving_turn=OptionButton.new();row.add_child(moving_turn)
		for turn in 4:moving_turn.add_item("%d deg"%(turn*90))
		moving_turn.item_selected.connect(func(_i):_moving_select())
		var validate:=Button.new();validate.text="Validate complete fixture at anchor";box.add_child(validate);validate.pressed.connect(_preview_moving_fixture)
		var build:=Button.new();build.text="Place native fixture (editor-only)";box.add_child(build);build.pressed.connect(_apply_moving_fixture)
		var label:=Label.new();label.text="Placed native fixtures in this draft";box.add_child(label)
		moving_placed=OptionButton.new();box.add_child(moving_placed);moving_placed.item_selected.connect(func(i):
			var e:Variant=moving_placed.get_item_metadata(i)
			if e is Dictionary:_select_existing_fixture(e))
		var buttons:=HBoxContainer.new();box.add_child(buttons)
		var mv:=Button.new();mv.text="Move selected here / adjust height or orientation";buttons.add_child(mv);mv.pressed.connect(_move_moving_fixture)
		var rm:=Button.new();rm.text="Remove selected fixture";buttons.add_child(rm);rm.pressed.connect(_remove_moving_fixture)
	_fill_moving_choices(chosen)
	moving_play.button_pressed=false;moving_timer.stop();moving_lift.value=0;moving_turn.select(0);_refresh_moving_placed()
	tool_selector.select(0);_set_canvas_tool(0);moving_window.popup_centered();_moving_select()

func _fill_moving_choices(chosen:int)->void:
	moving_choices.clear()
	for row in moving_rows:moving_choices.add_item("%d faces | %s | source (%d,%d) | record %d"%[row.parts,"STATIC" if row.period==1 else "%d-tick cycle"%row.period,row.cell.x,row.cell.y,row.offset])
	moving_choices.select(chosen)

func _select_existing_fixture(ref:Dictionary)->void:
	var donor:=Codec.read_original(media_root,int(ref.area))
	if not donor.ok:return
	var rows:=preload("res://moving_fixture_builder.gd").all_models(donor)
	for i in rows.size():
		if int(rows[i].offset)!=int(ref.offset):continue
		moving_donor=donor;moving_rows=rows;_fill_moving_choices(i)
		moving_lift.value=ref.lift;moving_turn.select(int(ref.turn));_moving_select();return

func _moving_select()->void:
	if moving_choices.selected<0 or moving_choices.selected>=moving_rows.size():return
	var row:Dictionary=moving_rows[moving_choices.selected]
	moving_phase.max_value=row.period;moving_phase.value=0;moving_phase.editable=row.period>1;moving_play.disabled=row.period==1
	if row.period==1:moving_play.button_pressed=false;moving_timer.stop()
	moving_preview.configure(moving_donor,row,moving_turn.selected)
	moving_preview.call_deferred("_center_fixture",row);moving_preview.queue_redraw()
	_preview_moving_footprint()

func _refresh_moving_placed()->void:
	moving_placed.clear()
	for row in preload("res://moving_fixture_builder.gd").placed(document,media_root):
		moving_placed.add_item("AREA%03d #%d at (%d,%d), lift %+d, %d deg"%[row.area,row.offset,row.at.x,row.at.y,row.lift,row.turn*90])
		moving_placed.set_item_metadata(moving_placed.item_count-1,row)
	if moving_placed.item_count==0:moving_placed.add_item("No native fixtures placed");moving_placed.disabled=true
	else:moving_placed.disabled=false;moving_placed.select(0)

func _preview_moving_footprint()->void:
	grid.object_preview.clear()
	if moving_choices.selected<0 or moving_choices.selected>=moving_rows.size():grid.queue_redraw();return
	var raw:Dictionary=moving_rows[moving_choices.selected];var turn:=moving_turn.selected
	var effects:=preload("res://scene_effects.gd");var rotation:=preload("res://native_rotation.gd")
	var row:=effects.oriented(raw,turn);var lo:Vector3=row.low+Vector3(selector.x,selector.y,0);var hi:Vector3=row.high+Vector3(selector.x,selector.y,0)
	var base:=Codec.cell(grid.source,selector.x,selector.y);var clear:bool=base.ok and bool(base.tile)
	if clear:
		for original in raw.get("members",[raw]):
			var member:=effects.oriented(original,turn)
			var pos:Vector2i=selector+rotation.rotate_xy(member.cell-row.cell,turn)
			var support:=Codec.cell(grid.source,pos.x,pos.y)
			if not support.ok or not support.tile or int(support.corners[0])-int(base.corners[0])!=int(member.base)-int(row.base):clear=false;break
			for k in 4:
				if int(support.corners[k])-int(support.corners[0])!=int(member.relief[k]):clear=false;break
	for y in range(floori(lo.y),ceili(hi.y)):
		for x in range(floori(lo.x),ceili(hi.x)):
			if x>=1 and y>=1 and x<int(grid.source.width)-1 and y<int(grid.source.height)-1:grid.object_preview[Vector2i(x,y)]=Color(0.18,0.83,0.7,0.4) if clear else Color(0.9,0.2,0.1,0.5)
	moving_hint.text="AREA%03d: %d real 3D faces, %s, %d deg. Match oriented support relief %s. Editor only; no collision is synthesized."%[row.area,row.parts,"static model (%d records)"%row.get("members",[row]).size() if row.period==1 else "%d-tick native cycle"%row.period,turn*90,str(row.relief)]
	grid.queue_redraw()

func _moving_result()->Dictionary:
	if moving_choices.selected<0 or moving_choices.selected>=moving_rows.size():return Codec.fail("Select a source moving fixture.")
	return preload("res://moving_fixture_builder.gd").apply(document,source,moving_donor,int(moving_rows[moving_choices.selected].offset),selector,int(moving_lift.value),moving_turn.selected)

func _preview_moving_fixture()->void:
	_preview_moving_footprint();var r:=_moving_result()
	moving_hint.text="Valid complete native geometry; original condition, rates and local vertices retained. Editor-only placement." if r.ok else r.error

func _apply_moving_fixture()->void:
	var r:=_moving_result()
	if not r.ok:moving_hint.text=r.error;return
	_accept_blank(r);grid.object_preview.clear();grid.queue_redraw();_refresh_moving_placed()
	moving_hint.text="Native fixture placed with exact original geometry and motion (if any). One undo."

func _selected_moving_index()->int:
	if moving_placed.disabled or moving_placed.selected<0:return -1
	var wanted:Variant=moving_placed.get_item_metadata(moving_placed.selected)
	if not wanted is Dictionary:return -1
	for row in preload("res://moving_fixture_builder.gd").placed(document,media_root):
		if row.area==wanted.area and row.offset==wanted.offset and row.at==wanted.at and row.lift==wanted.lift and row.turn==wanted.turn:return int(row.index)
	_refresh_moving_placed();moving_hint.text="The draft changed. Select the moving fixture again."
	return -1


func _move_moving_fixture()->void:
	var index:=_selected_moving_index()
	if index<0:return
	var r:=preload("res://moving_fixture_builder.gd").move(document,source,index,selector,int(moving_lift.value),moving_turn.selected)
	if not r.ok:moving_hint.text=r.error;return
	_accept_blank(r);grid.object_preview.clear();grid.queue_redraw();_refresh_moving_placed();moving_hint.text="Moved complete native fixture. One undo."

func _remove_moving_fixture()->void:
	var index:=_selected_moving_index()
	if index<0:return
	var r:=preload("res://moving_fixture_builder.gd").remove(document,source,index)
	if not r.ok:moving_hint.text=r.error;return
	_accept_blank(r);grid.object_preview.clear();grid.queue_redraw();_refresh_moving_placed();moving_hint.text="Removed complete selected native fixture. One undo."

func _show_cabinet()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	cabinet_donor=asset_source;cabinet_style=preload("res://cabinet_builder.gd").learn(cabinet_donor)
	if not cabinet_style.ok:status.text=cabinet_style.error;return
	if cabinet_window==null:
		cabinet_window=Window.new();cabinet_window.title="Native-style drawer / cabinet designer";cabinet_window.size=Vector2i(610,385);add_child(cabinet_window)
		cabinet_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();cabinet_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);cabinet_window.add_child(box)
		cabinet_hint=Label.new();cabinet_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(cabinet_hint)
		var row:=HBoxContainer.new();box.add_child(row)
		var l:=Label.new();l.text="Bays";row.add_child(l);cabinet_width=SpinBox.new();cabinet_width.min_value=1;cabinet_width.max_value=10;cabinet_width.value=2;row.add_child(cabinet_width)
		cabinet_form=OptionButton.new()
		for form in preload("res://cabinet_builder.gd").FORMS:cabinet_form.add_item(form)
		box.add_child(cabinet_form)
		cabinet_facing=OptionButton.new()
		for name in ["0° — south front","90° — west front","180° — north front","270° — east front"]:cabinet_facing.add_item(name)
		box.add_child(cabinet_facing)
		cabinet_preserve=CheckButton.new();cabinet_preserve.text="Preserve existing native walking routes";cabinet_preserve.button_pressed=true;box.add_child(cabinet_preserve)
		cabinet_width.value_changed.connect(func(_v):_preview_cabinet_footprint())
		cabinet_form.item_selected.connect(func(_v):_preview_cabinet_footprint())
		cabinet_facing.item_selected.connect(func(_v):_preview_cabinet_footprint())
		var preview:=Button.new();preview.text="Validate storage at selected cell";box.add_child(preview);preview.pressed.connect(_preview_cabinet)
		var build:=Button.new();build.text="Build storage";box.add_child(build);build.pressed.connect(_apply_cabinet)
		var save:=Button.new();save.text="Save as reusable 3D composite";box.add_child(save);save.pressed.connect(_save_cabinet)
		cabinet_save_dialog=FileDialog.new();cabinet_save_dialog.title="Save independently authored storage composite";cabinet_save_dialog.file_mode=FileDialog.FILE_MODE_SAVE_FILE;cabinet_save_dialog.access=FileDialog.ACCESS_FILESYSTEM;cabinet_save_dialog.filters=PackedStringArray(["*.bof3object.json ; BOF3 composite reference"]);add_child(cabinet_save_dialog)
		cabinet_save_dialog.file_selected.connect(_save_cabinet_to)
	tool_selector.select(0);_set_canvas_tool(0);cabinet_window.popup_centered();_preview_cabinet_footprint()

func _cabinet_result()->Dictionary:
	return preload("res://cabinet_builder.gd").apply(document,source,cabinet_donor,selector,int(cabinet_width.value),cabinet_form.selected,cabinet_facing.selected,cabinet_preserve.button_pressed)

func _cabinet_object()->Dictionary:
	return preload("res://cabinet_builder.gd").build(cabinet_style,int(cabinet_width.value),cabinet_form.selected,cabinet_facing.selected)

func _preview_cabinet_footprint()->void:
	grid.object_preview.clear()
	var b:=_cabinet_object()
	if not b.ok:cabinet_hint.text=b.error;grid.queue_redraw();return
	var base:=Codec.cell(grid.source,selector.x,selector.y);var z:int=base.corners[0] if base.ok else 0
	for pt in preload("res://cabinet_builder.gd").cells(selector,int(cabinet_width.value),cabinet_facing.selected):
		var c:=Codec.cell(grid.source,pt.x,pt.y);var clear:bool=c.ok and bool(c.tile) and int(c.code)==0 and c.corners==[z,z,z,z]
		grid.object_preview[pt]=Color(0.9,0.6,0.24,0.65) if clear else Color(0.95,0.2,0.1,0.65)
	cabinet_hint.text="%s: %d independently generated 3D faces, %d solid bays. Drawer/cupboard height 20; crate height 12. Select a level anchor."%[b.template.name,b.faces.size(),b.plan.width]
	grid.queue_redraw()

func _preview_cabinet()->void:
	_preview_cabinet_footprint()
	var r:=_cabinet_result()
	cabinet_hint.text="Valid %d complete 3D faces and %d connected solid bays."%[r.faces.size(),r.cells.size()] if r.ok else r.error
	if not r.ok:
		for pt in grid.object_preview:grid.object_preview[pt]=Color(0.95,0.2,0.1,0.65)
	grid.queue_redraw()

func _apply_cabinet()->void:
	var r:=_cabinet_result()
	if not r.ok:cabinet_hint.text=r.error;return
	cabinet_window.hide();_accept_blank(r);grid.object_preview.clear();grid.queue_redraw()
	status.text="Built %s using %d independent faces and %d solid cells. One undo."%[r.template.name,r.faces.size(),r.cells.size()]

func _save_cabinet()->void:
	var b:=_cabinet_object()
	if not b.ok:cabinet_hint.text=b.error;return
	cabinet_save_dialog.current_dir=preferences.default_library();cabinet_save_dialog.current_file="Native storage "+str(b.plan.width)+" bays.bof3object.json";cabinet_save_dialog.popup_centered_ratio(0.7)

func _save_cabinet_to(path:String)->void:
	var b:=_cabinet_object()
	if not b.ok:cabinet_hint.text=b.error;return
	var r:=preload("res://composite_document.gd").save(b.template,media_root,path)
	if not r.ok:cabinet_hint.text=r.error;return
	_composite_saved(path);cabinet_hint.text="Saved reusable complete 3D storage object. No source assets embedded."

func _show_furniture()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	furniture_donor=asset_source;furniture_style=preload("res://furniture_builder.gd").learn(furniture_donor)
	if not furniture_style.ok:status.text=furniture_style.error;return
	if furniture_window==null:
		furniture_window=Window.new();furniture_window.title="Native tables / stocked counters";furniture_window.size=Vector2i(590,330);add_child(furniture_window)
		furniture_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();furniture_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);furniture_window.add_child(box)
		furniture_hint=Label.new();furniture_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(furniture_hint)
		var row:=HBoxContainer.new();box.add_child(row)
		var l:=Label.new();l.text="Length (cells)";row.add_child(l)
		furniture_length=SpinBox.new();furniture_length.min_value=2;furniture_length.max_value=10;row.add_child(furniture_length)
		furniture_stock=CheckButton.new();furniture_stock.text="Place verified native bottles / tableware / ingredients";furniture_stock.button_pressed=true;box.add_child(furniture_stock)
		furniture_seats=CheckButton.new();furniture_seats.text="Add original-reference stools (native open collision)";furniture_seats.button_pressed=true;box.add_child(furniture_seats)
		furniture_preserve=CheckButton.new();furniture_preserve.text="Preserve native walking routes";furniture_preserve.button_pressed=true;box.add_child(furniture_preserve)
		furniture_length.value_changed.connect(func(_v):_preview_furniture_footprint())
		furniture_stock.toggled.connect(func(_v):_preview_furniture_footprint())
		furniture_seats.toggled.connect(func(_v):_preview_furniture_footprint())
		var preview:=Button.new();preview.text="Validate furniture at selected cell";box.add_child(preview);preview.pressed.connect(_preview_furniture)
		var build:=Button.new();build.text="Build furniture";box.add_child(build);build.pressed.connect(_apply_furniture)
	furniture_length.set_block_signals(true);furniture_length.min_value=2 if furniture_style.axis==0 else 3;furniture_length.value=2 if furniture_style.axis==0 else 5;furniture_length.editable=furniture_style.axis!=0;furniture_length.set_block_signals(false)
	furniture_seats.disabled=furniture_style.seats.is_empty()
	furniture_hint.text="AREA%03d: %s. Select the north-west corner of a clear level floor with one cell of clearance."%[furniture_donor.area,furniture_style.name]
	tool_selector.select(0);_set_canvas_tool(0);furniture_window.popup_centered();_preview_furniture_footprint()

func _furniture_plan()->Dictionary:
	return preload("res://furniture_builder.gd").plan(selector,int(furniture_length.value),furniture_style,furniture_stock.button_pressed,furniture_seats.button_pressed)

func _furniture_result()->Dictionary:
	return preload("res://furniture_builder.gd").apply(document,source,furniture_donor,selector,int(furniture_length.value),furniture_stock.button_pressed,furniture_seats.button_pressed,furniture_preserve.button_pressed)

func _preview_furniture_footprint()->void:
	grid.object_preview.clear()
	var p:=_furniture_plan()
	if not p.ok:furniture_hint.text=p.error;grid.queue_redraw();return
	var base:=Codec.cell(grid.source,selector.x,selector.y);var z:int=base.corners[0] if base.ok else 0
	for pt in p.cells:
		var c:=Codec.cell(grid.source,pt.x,pt.y);var clear:bool=c.ok and bool(c.tile) and int(c.code)==0 and c.corners==[z,z,z,z]
		grid.object_preview[pt]=Color(0.88,0.62,0.2,0.65) if clear else Color(0.95,0.2,0.1,0.65)
	for pt in p.seats:grid.object_preview[pt]=Color(0.2,0.8,0.6,0.5)
	furniture_hint.text="%s: %d solid raised tabletop cells, %d prop/stool placements. Validate or Build checks the clearance and routes."%[furniture_style.name,p.cells.size(),p.props.size()]
	grid.queue_redraw()

func _preview_furniture()->void:
	_preview_furniture_footprint()
	var p:=_furniture_plan()
	if not p.ok:return
	var r:=_furniture_result()
	for pt in p.cells:grid.object_preview[pt]=Color(0.8,0.65,0.2,0.65) if r.ok else Color(0.95,0.2,0.1,0.65)
	furniture_hint.text="Valid %d tabletop cells, %d native side panels, %d new back panels and %d actual native props."%[r.solid_cells,r.native_links,r.reverse_faces,r.props] if r.ok else r.error
	grid.queue_redraw()

func _apply_furniture()->void:
	var r:=_furniture_result()
	if not r.ok:furniture_hint.text=r.error;return
	furniture_window.hide();_accept_blank(r);grid.object_preview.clear();grid.queue_redraw()
	status.text="Built %s: %d native-height tabletop cells, %d props. One undo."%[r.style.name,r.solid_cells,r.props]

func _show_cargo()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	cargo_donor=asset_source
	cargo_style=preload("res://cargo_builder.gd").learn(cargo_donor)
	if not cargo_style.ok:status.text=cargo_style.error;return
	if cargo_window==null:
		cargo_window=Window.new();cargo_window.title="Native cargo / barrel and sack designer";cargo_window.size=Vector2i(640,410);add_child(cargo_window)
		cargo_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();cargo_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);cargo_window.add_child(box)
		cargo_hint=Label.new();cargo_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(cargo_hint)
		var row:=HBoxContainer.new();box.add_child(row)
		var l:=Label.new();l.text="Columns";row.add_child(l);cargo_cols=SpinBox.new();cargo_cols.min_value=1;cargo_cols.max_value=12;cargo_cols.value=4;row.add_child(cargo_cols)
		var l2:=Label.new();l2.text="Rows";row.add_child(l2);cargo_rows=SpinBox.new();cargo_rows.min_value=1;cargo_rows.max_value=8;cargo_rows.value=2;row.add_child(cargo_rows)
		var l3:=Label.new();l3.text="Spacing";row.add_child(l3);cargo_spacing=SpinBox.new();cargo_spacing.min_value=1;cargo_spacing.max_value=3;cargo_spacing.value=1;row.add_child(cargo_spacing)
		cargo_pattern=OptionButton.new()
		for label in ["Rectangular cargo group","L-shaped cargo group","Two-column open aisle"]:cargo_pattern.add_item(label)
		box.add_child(cargo_pattern)
		cargo_role=OptionButton.new();box.add_child(cargo_role)
		cargo_solid=CheckButton.new();cargo_solid.text="Solid cargo footprint (ordinary blocked cells)";cargo_solid.button_pressed=true;box.add_child(cargo_solid)
		cargo_preserve=CheckButton.new();cargo_preserve.text="Preserve existing native walking routes";cargo_preserve.button_pressed=true;box.add_child(cargo_preserve)
		for option in [cargo_cols,cargo_rows,cargo_spacing]:option.value_changed.connect(func(_v):_preview_cargo_footprint())
		cargo_pattern.item_selected.connect(func(_i):_preview_cargo_footprint())
		var preview:=Button.new();preview.text="Validate cargo layout at selected cell";box.add_child(preview);preview.pressed.connect(_preview_cargo)
		var build:=Button.new();build.text="Place cargo group";box.add_child(build);build.pressed.connect(_apply_cargo)
	cargo_role.clear();cargo_role.add_item("Mix verified native cargo variants")
	for row in cargo_style.styles:cargo_role.add_item("%s  (%d original witnesses)"%[row.name,row.count])
	cargo_role.select(1 if cargo_style.styles.size()==1 else 0)
	cargo_hint.text="AREA%03d: %d source-qualified cargo variants. Select the north-west cell of clear level ground; choose group pattern and dimensions."%[cargo_donor.area,cargo_style.styles.size()]
	tool_selector.select(0);_set_canvas_tool(0);cargo_window.popup_centered()

func _cargo_plan()->Dictionary:
	return preload("res://cargo_builder.gd").plan(selector,int(cargo_cols.value),int(cargo_rows.value),int(cargo_spacing.value),cargo_pattern.selected)

func _cargo_result()->Dictionary:
	return preload("res://cargo_builder.gd").apply(document,source,cargo_donor,selector,int(cargo_cols.value),int(cargo_rows.value),int(cargo_spacing.value),cargo_pattern.selected,cargo_role.selected-1,cargo_solid.button_pressed,cargo_preserve.button_pressed)

func _preview_cargo_footprint()->void:
	grid.object_preview.clear()
	var p:=_cargo_plan()
	if not p.ok:cargo_hint.text=p.error;grid.queue_redraw();return
	var base:=Codec.cell(grid.source,selector.x,selector.y);var z:int=base.corners[0] if base.ok else 0
	for pt in p.cells:
		var c:=Codec.cell(grid.source,pt.x,pt.y);var clear:bool=c.ok and bool(c.tile) and int(c.code)==0 and c.corners==[z,z,z,z]
		grid.object_preview[pt]=Color(0.9,0.62,0.2,0.65) if clear else Color(0.9,0.2,0.1,0.65)
	for pt in p.clear:grid.object_preview[pt]=Color(0.15,0.85,0.45,0.5)
	cargo_hint.text="%d tentative cargo positions, %d reserved open positions. Validate or Place checks native materials and paths."%[p.cells.size(),p.clear.size()]
	grid.queue_redraw()

func _preview_cargo()->void:
	_preview_cargo_footprint()
	var p:=_cargo_plan()
	if not p.ok:return
	var result:=_cargo_result()
	for pt in p.cells:grid.object_preview[pt]=Color(0.9,0.6,0.2,0.65) if result.ok else Color(0.95,0.2,0.1,0.65)
	cargo_hint.text="Valid %d exact native cargo props; %d solid anchors, %d reserved aisle positions."%[result.placed.size(),result.solid,result.clear] if result.ok else result.error
	grid.queue_redraw()

func _apply_cargo()->void:
	var result:=_cargo_result()
	if not result.ok:cargo_hint.text=result.error;return
	cargo_window.hide();_accept_blank(result);grid.object_preview.clear();grid.queue_redraw()
	status.text="Placed %d source-referenced cargo sprites; %d solid cells. One undo."%[result.placed.size(),result.solid]

func _show_warehouse()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	warehouse_donor=asset_source
	warehouse_style=preload("res://warehouse_builder.gd").learn(warehouse_donor)
	if not warehouse_style.ok:status.text=warehouse_style.error;return
	if warehouse_window==null:
		warehouse_window=Window.new();warehouse_window.title="Native timber warehouse designer";warehouse_window.size=Vector2i(600,280);add_child(warehouse_window)
		warehouse_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();warehouse_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);warehouse_window.add_child(box)
		warehouse_hint=Label.new();warehouse_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(warehouse_hint)
		var row:=HBoxContainer.new();box.add_child(row)
		var label:=Label.new();label.text="Axial bays (4 = native)";row.add_child(label)
		warehouse_width=SpinBox.new();warehouse_width.min_value=3;warehouse_width.max_value=8;warehouse_width.value=4;row.add_child(warehouse_width)
		var label2:=Label.new();label2.text="Lean-to bays (0 = none)";row.add_child(label2)
		warehouse_lean=SpinBox.new();warehouse_lean.min_value=0;warehouse_lean.max_value=7;warehouse_lean.value=2;row.add_child(warehouse_lean)
		warehouse_width.value_changed.connect(func(_v):warehouse_lean.max_value=warehouse_width.value-1;_preview_warehouse_footprint())
		warehouse_lean.value_changed.connect(func(_v):_preview_warehouse_footprint())
		var preview:=Button.new();preview.text="Preview warehouse at selected north-west cell";box.add_child(preview);preview.pressed.connect(_preview_warehouse)
		var build:=Button.new();build.text="Build solid native-style warehouse";box.add_child(build);build.pressed.connect(_apply_warehouse)
	warehouse_lean.max_value=warehouse_width.value-1
	warehouse_hint.text="AREA%03d: five stepped roof courses, wood gables and optional extended lean-to. Select a clear level wharf or ground footprint with an open margin."%int(warehouse_donor.area)
	tool_selector.select(0);_set_canvas_tool(0);warehouse_window.popup_centered()

func _preview_warehouse_footprint()->void:
	grid.object_preview.clear()
	var p:=preload("res://warehouse_builder.gd").plan(selector,int(warehouse_width.value),int(warehouse_lean.value),warehouse_style)
	if not p.ok:warehouse_hint.text=p.error;grid.queue_redraw();return
	var base:=Codec.cell(grid.source,selector.x,selector.y)
	var height:int=base.corners[0] if base.ok else 0
	for pt in p.cells:
		var cell:=Codec.cell(grid.source,pt.x,pt.y)
		var clear:bool=cell.ok and bool(cell.tile) and int(cell.code)==0 and cell.corners==[height,height,height,height]
		grid.object_preview[pt]=Color(0.9,0.6,0.2,0.6) if clear else Color(0.95,0.2,0.1,0.6)
	warehouse_hint.text="%d roof cells in tentative footprint; Preview or Build checks source roles and protected geometry."%p.cells.size()
	grid.queue_redraw()

func _preview_warehouse()->void:
	grid.object_preview.clear()
	var b:=preload("res://warehouse_builder.gd")
	var p:=b.plan(selector,int(warehouse_width.value),int(warehouse_lean.value),warehouse_style)
	if not p.ok:warehouse_hint.text=p.error;grid.queue_redraw();return
	var result:=b.apply(document,source,warehouse_donor,selector,int(warehouse_width.value),int(warehouse_lean.value))
	for pt in p.cells:grid.object_preview[pt]=Color(0.9,0.6,0.2,0.65) if result.ok else Color(0.95,0.2,0.1,0.6)
	warehouse_hint.text="Valid %d solid roof cells; %d positive native wall links, %d new reverse faces; warehouse footprint blocks traversal."%[result.solid_cells,result.native_links,result.reverse_faces] if result.ok else result.error
	grid.queue_redraw()

func _apply_warehouse()->void:
	var result:=_attempt_construction(func(draft:Dictionary):return preload("res://warehouse_builder.gd").apply(draft,source,warehouse_donor,selector,int(warehouse_width.value),int(warehouse_lean.value)))
	if not result.ok:warehouse_hint.text=result.error;return
	warehouse_window.hide();_accept_blank(result);grid.object_preview.clear();grid.queue_redraw()
	status.text="Built %d solid warehouse cells, %d native wall links and %d reverse faces. One undo."%[result.solid_cells,result.native_links,result.reverse_faces]

func _show_shipyard()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	ship_donor=asset_source
	ship_style=preload("res://ship_source.gd").learn(ship_donor)
	if not ship_style.ok:status.text=ship_style.error;return
	if ship_window==null:
		ship_window=Window.new();ship_window.title="Native shipyard / tapered hull designer";ship_window.size=Vector2i(720,790);add_child(ship_window)
		ship_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();ship_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);ship_window.add_child(box)
		ship_hint=Label.new();ship_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(ship_hint)
		var row:=HBoxContainer.new();box.add_child(row);var label:=Label.new();label.text="Main deck length (cells)";row.add_child(label)
		ship_length=SpinBox.new();ship_length.min_value=4;ship_length.max_value=24;ship_length.value=12;row.add_child(ship_length);ship_length.value_changed.connect(func(_v):_preview_shipyard())
		ship_winch=CheckButton.new();ship_winch.text="Install native-size bow winch";box.add_child(ship_winch);ship_winch.toggled.connect(func(_v):_preview_shipyard())
		ship_cabin=CheckButton.new();ship_cabin.text="Install deck cabin and raised stairwalk";box.add_child(ship_cabin);ship_cabin.toggled.connect(func(_v):_preview_shipyard())
		var cabin_row:=HBoxContainer.new();box.add_child(cabin_row)
		var cabin_label:=Label.new();cabin_label.text="Cabin length (6 = native)";cabin_row.add_child(cabin_label)
		ship_cabin_length=SpinBox.new();ship_cabin_length.min_value=6;ship_cabin_length.max_value=9;ship_cabin_length.value=6;cabin_row.add_child(ship_cabin_length)
		ship_rails=CheckButton.new();ship_rails.text="Install native deck rails (open boarding approach)";box.add_child(ship_rails);ship_rails.toggled.connect(func(_v):_preview_shipyard())
		ship_dock=CheckButton.new();ship_dock.text="Install connected two-cell gangway and wooden wharf";box.add_child(ship_dock);ship_dock.toggled.connect(func(_v):_preview_shipyard())
		var dock_row:=HBoxContainer.new();box.add_child(dock_row)
		var g_label:=Label.new();g_label.text="Gangway";dock_row.add_child(g_label)
		ship_gangway_length=SpinBox.new();ship_gangway_length.min_value=2;ship_gangway_length.max_value=8;ship_gangway_length.value=4;dock_row.add_child(ship_gangway_length)
		var w_label:=Label.new();w_label.text="Wharf width";dock_row.add_child(w_label)
		ship_dock_width=SpinBox.new();ship_dock_width.min_value=4;ship_dock_width.max_value=16;ship_dock_width.value=6;dock_row.add_child(ship_dock_width)
		var d_label:=Label.new();d_label.text="Depth";dock_row.add_child(d_label)
		ship_dock_depth=SpinBox.new();ship_dock_depth.min_value=2;ship_dock_depth.max_value=12;ship_dock_depth.value=3;dock_row.add_child(ship_dock_depth)
		var preview:=Button.new();preview.text="Preview vessel at selected bow";box.add_child(preview);preview.pressed.connect(_preview_shipyard)
		var build:=Button.new();build.text="Build independent vessel";box.add_child(build);build.pressed.connect(_apply_shipyard)
		var divider:=HSeparator.new();box.add_child(divider)
		var title:=Label.new();title.text="Independent deck machinery";box.add_child(title)
		var options:=HBoxContainer.new();box.add_child(options)
		var axle:=Label.new();axle.text="Axial length (2 = native)";options.add_child(axle)
		ship_winch_length=SpinBox.new();ship_winch_length.min_value=1;ship_winch_length.max_value=3;ship_winch_length.value=2;options.add_child(ship_winch_length)
		ship_winch_facing=OptionButton.new()
		for name in ["North–south","East–west (turn 1)","North–south (turn 2)","East–west (turn 3)"]:ship_winch_facing.add_item(name)
		options.add_child(ship_winch_facing)
		var preview_winch:=Button.new();preview_winch.text="Preview winch at selected deck cell";box.add_child(preview_winch);preview_winch.pressed.connect(_preview_ship_winch)
		var place_winch:=Button.new();place_winch.text="Place independent winch";box.add_child(place_winch);place_winch.pressed.connect(_apply_ship_winch)
		var preview_cabin:=Button.new();preview_cabin.text="Preview cabin at selected north-west deck cell";box.add_child(preview_cabin);preview_cabin.pressed.connect(_preview_ship_cabin)
		var place_cabin:=Button.new();place_cabin.text="Place independent cabin and stairwalk";box.add_child(place_cabin);place_cabin.pressed.connect(_apply_ship_cabin)
		var preview_dock:=Button.new();preview_dock.text="Preview connected dock from selected bow";box.add_child(preview_dock);preview_dock.pressed.connect(_preview_ship_dock)
		var place_dock:=Button.new();place_dock.text="Build connected dock from selected bow";box.add_child(place_dock);place_dock.pressed.connect(_apply_ship_dock)
		var place_rails:=Button.new();place_rails.text="Install rails on selected completed hull";box.add_child(place_rails);place_rails.pressed.connect(_apply_ship_rails)
	ship_preview_mode=0
	ship_hint.text="AREA%03d: verified five-cell wide metal hull style. Select the bow tip on clear level ground. The deck rises 12 units above the sea. Green = open deck; gold = solid prow and sides; blue = blocked sea apron."%int(ship_donor.area)
	tool_selector.select(0);_set_canvas_tool(0);ship_window.popup_centered()

func _preview_shipyard()->void:
	ship_preview_mode=0
	grid.object_preview.clear()
	var l:=Codec.Blank.layout(document,source)
	var p:=preload("res://ship_builder.gd").plan(Vector2i(l.width,l.height),selector,int(ship_length.value),ship_style.styles[0])
	if not p.ok:ship_hint.text=p.error;grid.queue_redraw();return
	for pt in p.water:grid.object_preview[pt]=Color(0.16,0.56,0.9,0.4)
	var opened:=0
	for pt in p.hull:
		var solid:bool=p.hull[pt].solid==1;opened+=int(not solid)
		grid.object_preview[pt]=Color(0.9,0.61,0.2,0.55) if solid else Color(0.15,0.9,0.35,0.5)
	if ship_winch.button_pressed:
		for pt in preload("res://ship_winch.gd").footprint(selector+Vector2i(3,-2),2,0):grid.object_preview[pt]=Color(0.9,0.35,0.18,0.65)
		opened-=3
	if ship_cabin.button_pressed:
		var length:=int(ship_cabin_length.value)
		var valid:=int(ship_length.value)>=length+4
		for pt in preload("res://ship_cabin_builder.gd").footprint(selector+Vector2i(8,-2),length):
			grid.object_preview[pt]=Color(0.85,0.36,0.15,0.65) if valid and pt.y<selector.y else Color(0.2,0.65,0.95,0.65) if valid else Color(0.95,0.15,0.15,0.7)
		if not valid:ship_hint.text="Lengthen the main deck to fit the cabin.";grid.queue_redraw();return
		opened-=length*2
	if ship_rails.button_pressed:
		for edge in preload("res://ship_dock_builder.gd").rail_edges(selector,int(ship_length.value)):grid.object_preview[Vector2i(edge.x,edge.y)]=Color(0.8,0.55,0.2,0.65)
	if ship_dock.button_pressed:
		var dock:=preload("res://ship_dock_builder.gd").dock_plan(selector,int(ship_gangway_length.value),int(ship_dock_width.value),int(ship_dock_depth.value))
		if not dock.ok:ship_hint.text=dock.error;grid.queue_redraw();return
		for pt in dock.cells:grid.object_preview[pt]=Color(0.2,0.9,0.4,0.65)
		for pt in dock.entry:grid.object_preview[pt]=Color(0.2,0.9,0.4,0.65)
	ship_hint.text="%d hull cells (%d open deck); %d blocked sea cells. Source-derived taper, newly closed reverse hull and adjustable body. Requires level, clear painted ground."%[p.hull.size(),opened,p.water.size()]
	grid.queue_redraw()

func _apply_shipyard()->void:
	var result:=_attempt_construction(func(draft:Dictionary):return preload("res://ship_builder.gd").apply(draft,source,ship_donor,selector,int(ship_length.value)))
	if not result.ok:ship_hint.text=result.error;return
	if ship_winch.button_pressed:
		var installed:=preload("res://ship_winch.gd").apply(result.document,source,ship_donor,selector+Vector2i(3,-2),2,0)
		if not installed.ok:ship_hint.text=installed.error;return
		result.document=installed.document;result.deck_cells-=3;result.mesh_faces+=10
	if ship_cabin.button_pressed:
		var cabin:=preload("res://ship_cabin_builder.gd").apply(result.document,source,ship_donor,selector+Vector2i(8,-2),int(ship_cabin_length.value))
		if not cabin.ok:ship_hint.text=cabin.error;return
		result.document=cabin.document;result.deck_cells-=cabin.solid_cells;result.mesh_faces+=cabin.closure_faces
	if ship_dock.button_pressed:
		var dock:=preload("res://ship_dock_builder.gd").dock(result.document,source,ship_donor,selector,int(ship_gangway_length.value),int(ship_dock_width.value),int(ship_dock_depth.value))
		if not dock.ok:ship_hint.text=dock.error;return
		result.document=dock.document;result.deck_cells+=2;result.mesh_faces+=dock.reverse_faces
	if ship_rails.button_pressed:
		var rails:=preload("res://ship_dock_builder.gd").rails(result.document,source,ship_donor,selector,int(ship_length.value))
		if not rails.ok:ship_hint.text=rails.error;return
		result.document=rails.document;result.mesh_faces+=rails.edges.size()
	ship_window.hide();_accept_blank(result);grid.object_preview.clear();grid.queue_redraw()
	status.text="%d native-style hull cells, %d open deck cells, %d generated scene faces. One undo; native gameplay deferred."%[result.hull_cells,result.deck_cells,result.mesh_faces]


func _preview_ship_winch()->void:
	ship_preview_mode=1
	grid.object_preview.clear()
	var b:=preload("res://ship_winch.gd")
	var r:=b.apply(document,source,ship_donor,selector,int(ship_winch_length.value),ship_winch_facing.selected)
	for pt in b.footprint(selector,int(ship_winch_length.value),ship_winch_facing.selected):grid.object_preview[pt]=Color(0.18,0.9,0.45,0.6) if r.ok else Color(0.95,0.22,0.16,0.6)
	ship_hint.text="Valid winch footprint. Seven measured original material/geometry roles at native length; three authored reverse closure faces." if r.ok and r.native_size else "Valid scaled winch variant; original material references." if r.ok else r.error
	grid.queue_redraw()

func _apply_ship_winch()->void:
	var result:=_attempt_construction(func(draft:Dictionary):return preload("res://ship_winch.gd").apply(draft,source,ship_donor,selector,int(ship_winch_length.value),ship_winch_facing.selected))
	if not result.ok:ship_hint.text=result.error;return
	ship_window.hide();_accept_blank(result);grid.object_preview.clear();grid.queue_redraw()
	status.text="Native-style closed rope winch placed with %d solid deck cells. One undo."%result.footprint.size()

func _preview_ship_cabin()->void:
	ship_preview_mode=2
	grid.object_preview.clear()
	var b:=preload("res://ship_cabin_builder.gd")
	var result:=b.apply(document,source,ship_donor,selector,int(ship_cabin_length.value))
	for pt in b.footprint(selector,int(ship_cabin_length.value)):grid.object_preview[pt]=Color(0.18,0.9,0.45,0.6) if result.ok else Color(0.95,0.22,0.16,0.6)
	ship_hint.text="Valid native-style cabin: solid roof, chimney, window panels and real open raised stairwalk." if result.ok else result.error
	grid.queue_redraw()

func _apply_ship_cabin()->void:
	var result:=_attempt_construction(func(draft:Dictionary):return preload("res://ship_cabin_builder.gd").apply(draft,source,ship_donor,selector,int(ship_cabin_length.value)))
	if not result.ok:ship_hint.text=result.error;return
	ship_window.hide();_accept_blank(result);grid.object_preview.clear();grid.queue_redraw()
	status.text="Cabin built: %d solid roof cells, %d open stairwalk cells, %d native wall links. One undo."%[result.solid_cells,result.walk_cells,result.source_links]

func _preview_ship_dock()->void:
	ship_preview_mode=3
	grid.object_preview.clear()
	var b:=preload("res://ship_dock_builder.gd")
	var p:=b.dock_plan(selector,int(ship_gangway_length.value),int(ship_dock_width.value),int(ship_dock_depth.value))
	if not p.ok:ship_hint.text=p.error;grid.queue_redraw();return
	var result:=b.dock(document,source,ship_donor,selector,int(ship_gangway_length.value),int(ship_dock_width.value),int(ship_dock_depth.value))
	for pt in p.cells:grid.object_preview[pt]=Color(0.2,0.9,0.4,0.65) if result.ok else Color(0.9,0.2,0.15,0.65)
	for pt in p.entry:grid.object_preview[pt]=Color(0.2,0.9,0.4,0.65) if result.ok else Color(0.9,0.2,0.15,0.65)
	ship_hint.text="Valid open boarding path and %d raised dock cells."%p.cells.size() if result.ok else result.error
	grid.queue_redraw()

func _apply_ship_dock()->void:
	var result:=preload("res://ship_dock_builder.gd").dock(document,source,ship_donor,selector,int(ship_gangway_length.value),int(ship_dock_width.value),int(ship_dock_depth.value))
	if not result.ok:ship_hint.text=result.error;return
	ship_window.hide();_accept_blank(result);grid.object_preview.clear();grid.queue_redraw()
	status.text="Connected dock installed: %d walkable raised cells, two-cell boarding opening."%result.plan.cells.size()

func _apply_ship_rails()->void:
	var result:=preload("res://ship_dock_builder.gd").rails(document,source,ship_donor,selector,int(ship_length.value))
	if not result.ok:ship_hint.text=result.error;return
	ship_window.hide();_accept_blank(result);grid.object_preview.clear();grid.queue_redraw()
	status.text="Installed %d source-qualified deck rail sections."%result.edges.size()

func _show_diagonal_retaining()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	diagonal_donor=asset_source
	diagonal_style=preload("res://diagonal_retaining_builder.gd").learn(diagonal_donor)
	if not diagonal_style.ok:status.text=diagonal_style.error;return
	if diagonal_window==null:
		diagonal_window=Window.new();diagonal_window.title="Native diagonal retaining edge / cut";diagonal_window.size=Vector2i(630,280);add_child(diagonal_window)
		diagonal_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();diagonal_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);diagonal_window.add_child(box)
		diagonal_hint=Label.new();diagonal_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(diagonal_hint)
		diagonal_mode=OptionButton.new();diagonal_mode.add_item("Build recess to west and south map borders");diagonal_mode.add_item("Install on prepared diagonal edge");box.add_child(diagonal_mode);diagonal_mode.item_selected.connect(func(_i):_preview_diagonal())
		var row:=HBoxContainer.new();box.add_child(row);var label:=Label.new();label.text="Length (cells, southeast diagonal)";row.add_child(label)
		diagonal_length=SpinBox.new();diagonal_length.min_value=1;diagonal_length.max_value=64;diagonal_length.value=6;row.add_child(diagonal_length);diagonal_length.value_changed.connect(func(_v):_preview_diagonal())
		var preview:=Button.new();preview.text="Preview selected diagonal";box.add_child(preview);preview.pressed.connect(_preview_diagonal)
		var build:=Button.new();build.text="Apply native diagonal faces";box.add_child(build);build.pressed.connect(_apply_diagonal)
	diagonal_mode.set_item_disabled(0,diagonal_style.straight.is_empty());diagonal_mode.select(1 if diagonal_style.straight.is_empty() else 0)
	diagonal_hint.text="AREA%03d: %d connected source sections with %d-unit drop, real triangular top caps. Select the first lower cell. Build mode cuts to the west/south borders; install mode joins existing flat high/low land."%[diagonal_donor.area,diagonal_style.observations,diagonal_style.rise]
	tool_selector.select(0);_set_canvas_tool(0);diagonal_window.popup_centered()

func _preview_diagonal()->void:
	grid.object_preview.clear()
	var b:=preload("res://diagonal_retaining_builder.gd")
	var points:=b.footprint(selector,int(diagonal_length.value))
	if diagonal_mode.selected==0:
		var layout:=Codec.Blank.layout(document,source)
		var plan:=b.cut_plan(Vector2i(layout.width,layout.height),selector,int(diagonal_length.value))
		if not plan.ok:diagonal_hint.text=plan.error;grid.queue_redraw();return
		for p in plan.low:grid.object_preview[p]=Color(0.18,0.72,0.9,0.42)
		for p in plan.upper:grid.object_preview[p]=Color(0.8,0.6,0.2,0.5)
		diagonal_hint.text="%d lowered cells, %d raised edge blockers, %d exact diagonal caps. This cut reaches the west/south map borders."%[plan.low.size(),plan.upper.size(),points.size()]
	else:diagonal_hint.text="%d exact native wall/cap pairs, requiring %d-unit height separation."%[points.size(),diagonal_style.rise]
	for p in points:grid.object_preview[p]=Color(1.0,0.5,0.16,0.7)
	grid.queue_redraw()

func _apply_diagonal()->void:
	var b:=preload("res://diagonal_retaining_builder.gd")
	var result:=_attempt_construction(func(draft:Dictionary):return b.build_cut(draft,source,diagonal_donor,selector,int(diagonal_length.value)) if diagonal_mode.selected==0 else b.apply(draft,source,diagonal_donor,selector,int(diagonal_length.value)))
	if not result.ok:diagonal_hint.text=result.error;return
	diagonal_window.hide();_accept_blank(result);grid.object_preview.clear();grid.queue_redraw()
	status.text="%d native diagonal edges, %d true source-referenced faces, %d-unit drop. One undo."%[result.cells,result.faces,result.rise]



func _show_lake()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	var art:=_selected_asset()
	if art.get("kind","")!="ground_material":status.text="Select matching native ground in Terrain autotiles.";return
	lake_donor=asset_source;lake_family=int(art.family)
	var style:=preload("res://water_source.gd").learn(lake_donor)
	if not style.ok:status.text=style.error;return
	if lake_window==null:
		lake_window=Window.new();lake_window.title="Native polygon lake / island / causeway";lake_window.size=Vector2i(690,350);add_child(lake_window)
		lake_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();lake_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);lake_window.add_child(box)
		lake_hint=Label.new();lake_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(lake_hint)
		for entry in [["outer","Outer lake polygon: x,y; x,y; ..."],["island","Optional island polygon: x,y; x,y; ..."],["causeway","Optional dry causeway: outside anchor; island anchor"]]:
			var field:=LineEdit.new();field.placeholder_text=entry[1];box.add_child(field);lake_fields[entry[0]]=field
		lake_capture=OptionButton.new()
		for label in ["No map capture","Click lake outline","Click island outline","Click two causeway anchors"]:lake_capture.add_item(label)
		box.add_child(lake_capture)
		var row:=HBoxContainer.new();box.add_child(row);var label:=Label.new();label.text="Causeway half-width (1–3 cells; total 3–7)";row.add_child(label)
		lake_width=SpinBox.new();lake_width.min_value=1;lake_width.max_value=3;lake_width.value=2;row.add_child(lake_width)
		var clear:=Button.new();clear.text="Clear outlines";box.add_child(clear);clear.pressed.connect(func():
			for field in lake_fields.values():field.clear()
			grid.object_preview.clear();grid.queue_redraw())
		var preview:=Button.new();preview.text="Preview water, banks and dry route";box.add_child(preview);preview.pressed.connect(_preview_lake)
		var build:=Button.new();build.text="Build animated native lake";box.add_child(build);build.pressed.connect(_apply_lake)
	lake_capture.select(0);lake_hint.text="AREA%03d: %d observed animated surfaces, depth %d, bank rise %d. Paint matching level ground, then draw a lake polygon; island and causeway are optional."%[lake_donor.area,style.observations,style.depth,style.bank_rise]
	tool_selector.select(0);_set_canvas_tool(0);lake_window.popup_centered()

func _lake_add_point()->void:
	if selector.x<1:return
	var key:String=["","outer","island","causeway"][lake_capture.selected]
	var field:LineEdit=lake_fields[key];var entry:="%d,%d"%[selector.x,selector.y]
	if not field.text.is_empty() and field.text.split(";")[-1].strip_edges()==entry:return
	if key=="causeway" and field.text.split(";",false).size()>=2:field.clear()
	field.text+=("; " if not field.text.is_empty() else "")+entry

func _lake_plan(apply:bool)->Dictionary:
	var lists:Dictionary={}
	for key in ["outer","island","causeway"]:
		var field:LineEdit=lake_fields[key];var points:Array[Vector2i]=[]
		if not field.text.strip_edges().is_empty():
			var parsed:=preload("res://fence_builder.gd").parse_path(field.text)
			if not parsed.ok:return parsed
			points.assign(parsed.points)
		lists[key]=points
	var b:=preload("res://lake_builder.gd")
	if apply:return b.apply(document,source,lake_donor,lake_family,lists.outer,lists.island,lists.causeway,int(lake_width.value))
	var layout:=Codec.Blank.layout(document,source)
	return b.footprint(Vector2i(layout.width,layout.height),lists.outer,lists.island,lists.causeway,int(lake_width.value))

func _preview_lake()->void:
	grid.object_preview.clear()
	var plan:=_lake_plan(false)
	if not plan.ok:lake_hint.text=plan.error;grid.queue_redraw();return
	for p in plan.wet:grid.object_preview[p]=Color(0.12,0.65,0.95,0.6)
	for p in plan.bank:grid.object_preview[p]=Color(0.82,0.54,0.2,0.45)
	for p in plan.core:grid.object_preview[p]=Color(0.2,0.9,0.3,0.5)
	grid.queue_redraw();lake_hint.text="%d water cells, %d banks, %d dry core cells. %s"%[plan.wet.size(),plan.bank.size(),plan.core.size(),"Connected causeway." if not plan.causeway.is_empty() else ("Island isolated." if not plan.island_core.is_empty() else "No island.")]

func _apply_lake()->void:
	var result:=_lake_plan(true)
	if not result.ok:lake_hint.text=result.error;return
	lake_capture.select(0);_accept_blank(result);grid.object_preview.clear();grid.queue_redraw()
	status.text="%d water cells, %d animated surfaces, %d exact / %d source-guided bank profiles. One undo."%[result.cells,result.planes,result.bank_exact,result.bank_approximate]
	lake_window.hide()



func _show_mountain_terrace()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	var art:=_selected_asset()
	if art.get("kind","")!="ground_material":status.text="Select native mountain grass in Terrain autotiles.";return
	terrace_donor=asset_source;terrace_style=preload("res://mountain_terrace_builder.gd").learn(terrace_donor,int(art.family))
	if not terrace_style.ok:status.text=terrace_style.error;return
	if terrace_window==null:
		terrace_window=Window.new();terrace_window.title="Native irregular mountain terrace designer";terrace_window.size=Vector2i(680,410);add_child(terrace_window)
		terrace_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();terrace_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);terrace_window.add_child(box)
		terrace_hint=Label.new();terrace_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(terrace_hint)
		terrace_polygon=LineEdit.new();terrace_polygon.placeholder_text="Summit polygon: x,y; x,y; ...";box.add_child(terrace_polygon)
		terrace_route=LineEdit.new();terrace_route.placeholder_text="Access: lower start; middle landing start; summit end";box.add_child(terrace_route)
		terrace_capture=OptionButton.new();terrace_capture.add_item("No map capture");terrace_capture.add_item("Click summit outline corners");terrace_capture.add_item("Click three cardinal access anchors");box.add_child(terrace_capture)
		var form:=GridContainer.new();form.columns=2;box.add_child(form)
		for row in [["rise","Summit rise (native units)",8,112,24],["shelf","Shelf rise (native units)",4,104,8],["width","Middle shelf width (cells)",2,8,3],["radius","Open access radius (cells)",1,3,1],["landing","Level middle landing length (cells)",2,8,3]]:
			var label:=Label.new();label.text=row[1];form.add_child(label)
			var spin:=SpinBox.new();spin.min_value=row[2];spin.max_value=row[3];spin.value=row[4];form.add_child(spin);terrace_fields[row[0]]=spin
		var reset:=Button.new();reset.text="Clear polygon and route";box.add_child(reset);reset.pressed.connect(func():terrace_polygon.clear();terrace_route.clear();grid.object_preview.clear();grid.queue_redraw())
		var preview:=Button.new();preview.text="Preview summit, shelf and access";box.add_child(preview);preview.pressed.connect(_preview_terrace)
		var build:=Button.new();build.text="Build connected native terrace";box.add_child(build);build.pressed.connect(_apply_mountain_terrace)
	for key in ["rise","shelf"]:terrace_fields[key].step=terrace_style.outer
	terrace_capture.select(0)
	terrace_hint.text="AREA%03d: %d observed relief profiles; %d-unit open and %d-unit solid grades. Draw summit outline, then lower start, middle landing start and summit end in a straight cardinal line."%[terrace_donor.area,terrace_style.profiles.size(),terrace_style.step,terrace_style.outer]
	tool_selector.select(0);_set_canvas_tool(0);terrace_window.popup_centered()

func _terrace_add_point()->void:
	if selector.x<1:return
	var field:LineEdit=terrace_polygon if terrace_capture.selected==1 else terrace_route
	var entry:="%d,%d"%[selector.x,selector.y]
	if not field.text.is_empty() and field.text.split(";")[-1].strip_edges()==entry:return
	if terrace_capture.selected==2 and field.text.split(";",false).size()>=3:field.clear()
	field.text+=("; " if not field.text.is_empty() else "")+entry

func _terrace_plan(apply:bool)->Dictionary:
	var polygon:=preload("res://fence_builder.gd").parse_path(terrace_polygon.text)
	if not polygon.ok:return polygon
	var route:=preload("res://fence_builder.gd").parse_path(terrace_route.text)
	if not route.ok:return route
	var f:=terrace_fields
	if apply:return preload("res://mountain_terrace_builder.gd").apply(document,source,terrace_donor,terrace_style,polygon.points,route.points,int(f.radius.value),int(f.rise.value),int(f.shelf.value),int(f.width.value),int(f.landing.value))
	return preload("res://mountain_terrace_builder.gd").footprint(polygon.points,route.points,int(f.radius.value),int(f.rise.value),int(f.shelf.value),int(f.width.value),int(f.landing.value),terrace_style,int(document.get("void_height",document.get("base_height",0))))

func _preview_terrace()->void:
	grid.object_preview.clear()
	var plan:=_terrace_plan(false)
	if not plan.ok:terrace_hint.text=plan.error;grid.queue_redraw();return
	for p in plan.cells:grid.object_preview[p]=Color(0.15,0.8,0.95,0.65) if plan.ramp.has(p) else (Color(0.2,0.8,0.6,0.5) if plan.floor.has(p) else Color(0.82,0.54,0.2,0.38))
	grid.queue_redraw();terrace_hint.text="%d connected open cells including %d summit and %d shelf cells; %d solid bank cells."%[plan.floor.size(),plan.summit,plan.shelf,plan.cells.size()-plan.floor.size()]

func _apply_mountain_terrace()->void:
	var result:=_terrace_plan(true)
	if not result.ok:terrace_hint.text=result.error;return
	_accept_blank(result);grid.object_preview.clear();grid.queue_redraw()
	status.text="%d connected open cells, %d exact native profiles, %d source-guided bank art profiles. One undo."%[result.plan.floor.size(),result.exact,result.approximate]
	terrace_window.hide()


func _show_rolling_landscape()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	var art:=_selected_asset()
	if art.get("kind","")!="ground_material":status.text="Select native outdoor terrain in Terrain autotiles.";return
	landscape_donor=asset_source;landscape_style=preload("res://rolling_landscape_builder.gd").learn(landscape_donor,int(art.family))
	if not landscape_style.ok:status.text=landscape_style.error;return
	if landscape_window==null:
		landscape_window=Window.new();landscape_window.title="Native rolling hill / valley designer";landscape_window.size=Vector2i(660,540);add_child(landscape_window)
		landscape_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();landscape_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);landscape_window.add_child(box)
		landscape_hint=Label.new();landscape_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(landscape_hint)
		landscape_capture=CheckButton.new();landscape_capture.text="Click map to select feature center";landscape_capture.button_pressed=true;box.add_child(landscape_capture)
		var form:=GridContainer.new();form.columns=2;box.add_child(form)
		for row in [["x","Center X",2,249,16],["y","Center Y",2,249,16],["rx","Ellipse X radius",3,60,12],["ry","Ellipse Y radius",3,60,12],["rise","Signed rise / depth", -64,64,8],["angle","Rotation (degrees)",-180,180,0]]:
			var label:=Label.new();label.text=row[1];form.add_child(label)
			var spin:=SpinBox.new();spin.min_value=row[2];spin.max_value=row[3];spin.value=row[4];form.add_child(spin);landscape_fields[row[0]]=spin
		var actions:=HBoxContainer.new();box.add_child(actions)
		for pair in [["Add feature",_landscape_add],["Update selected",_landscape_update],["Remove selected",_landscape_remove],["Clear",_landscape_clear]]:
			var b:=Button.new();b.text=pair[0];actions.add_child(b);b.pressed.connect(pair[1])
		landscape_list=ItemList.new();landscape_list.size_flags_vertical=Control.SIZE_EXPAND_FILL;box.add_child(landscape_list);landscape_list.item_selected.connect(_landscape_select)
		var preview:=Button.new();preview.text="Preview signed contours";box.add_child(preview);preview.pressed.connect(_preview_landscape)
		var build:=Button.new();build.text="Build completely open terrain";box.add_child(build);build.pressed.connect(_apply_landscape)
	landscape_features.clear();landscape_list.clear()
	landscape_capture.button_pressed=true
	landscape_fields.x.value=maxi(2,selector.x);landscape_fields.y.value=maxi(2,selector.y)
	landscape_hint.text="AREA%03d: %d observed pure-material open profiles. Add positive hills and negative basins; their smooth contours blend without blocked cells. Blue = lower, green = higher. All slope profiles must exist in the native source."%[landscape_donor.area,landscape_style.profiles.size()]
	tool_selector.select(0);_set_canvas_tool(0);landscape_window.popup_centered()

func _landscape_feature()->Dictionary:
	var f:=landscape_fields
	return {"center":Vector2i(int(f.x.value),int(f.y.value)),"radius":Vector2i(int(f.rx.value),int(f.ry.value)),"rise":int(f.rise.value),"angle":int(f.angle.value)}

func _landscape_refresh(selection:int=-1)->void:
	landscape_list.clear()
	for f in landscape_features:landscape_list.add_item("%s at %s | radius %s | rise %d | rotation %d°"%["Hill" if f.rise>0 else "Valley",f.center,f.radius,f.rise,f.angle])
	if selection>=0 and selection<landscape_list.item_count:landscape_list.select(selection)
	grid.object_preview.clear();grid.queue_redraw()

func _landscape_add()->void:
	if landscape_features.size()>=24:landscape_hint.text="Up to 24 features per stroke.";return
	var f:=_landscape_feature()
	if f.rise==0:landscape_hint.text="Use a nonzero signed rise or depth.";return
	landscape_features.append(f);_landscape_refresh(landscape_features.size()-1)

func _landscape_update()->void:
	var selected:=landscape_list.get_selected_items()
	if selected.is_empty():return
	var f:=_landscape_feature()
	if f.rise==0:landscape_hint.text="Use a nonzero signed rise or depth.";return
	landscape_features[selected[0]]=f;_landscape_refresh(selected[0])

func _landscape_remove()->void:
	var selected:=landscape_list.get_selected_items()
	if selected.is_empty():return
	landscape_features.remove_at(selected[0]);_landscape_refresh()

func _landscape_clear()->void:
	landscape_features.clear();_landscape_refresh()

func _landscape_select(index:int)->void:
	var f:Dictionary=landscape_features[index]
	landscape_fields.x.value=f.center.x;landscape_fields.y.value=f.center.y
	landscape_fields.rx.value=f.radius.x;landscape_fields.ry.value=f.radius.y
	landscape_fields.rise.value=f.rise;landscape_fields.angle.value=f.angle

func _preview_landscape()->void:
	grid.object_preview.clear()
	var base:int=document.get("void_height",document.get("base_height",0))
	var dims:=Vector2i(grid.source.width,grid.source.height)
	var plan:=preload("res://rolling_landscape_builder.gd").footprint(landscape_features,landscape_style,base,dims)
	if not plan.ok:landscape_hint.text=plan.error;grid.queue_redraw();return
	for p in plan.cells:
		var h:Array=plan.patch[p].corners;var z:float=(h[0]+h[1]+h[2]+h[3])/4.0-base
		var alpha:=0.22+0.48*minf(absf(z)/maxf(1.0,maxf(absf(plan.min-base),absf(plan.max-base))),1.0)
		grid.object_preview[p]=Color(0.18,0.45,0.95,alpha) if z<0 else Color(0.2,0.85,0.36,alpha)
	grid.queue_redraw();landscape_hint.text="%d open cells | height %d to %d | exact profiles | %d small vertex adjustments."%[plan.cells.size(),plan.min,plan.max,plan.corrected]

func _apply_landscape()->void:
	var result:=_attempt_construction(func(draft:Dictionary):return preload("res://rolling_landscape_builder.gd").apply(draft,source,landscape_donor,landscape_style,landscape_features))
	if not result.ok:landscape_hint.text=result.error;return
	_accept_blank(result);grid.object_preview.clear();grid.queue_redraw()
	status.text="%d fully open exact native slope cells, height %d to %d. One undo."%[result.exact,result.plan.min,result.plan.max]
	landscape_window.hide()


func _show_woodland()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	var art:=_selected_asset()
	if art.get("kind","")!="ground_material":status.text="Select a native woodland floor in Terrain autotiles.";return
	woodland_donor=asset_source;woodland_family=int(art.family);woodland_style=preload("res://woodland_source.gd").learn(woodland_donor,woodland_family)
	if not woodland_style.ok:status.text=woodland_style.error;return
	if woodland_window==null:
		woodland_window=Window.new();woodland_window.title="Native woodland / switchback trail builder";woodland_window.size=Vector2i(650,330);add_child(woodland_window)
		woodland_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();woodland_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);woodland_window.add_child(box)
		woodland_hint=Label.new();woodland_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(woodland_hint)
		woodland_path=LineEdit.new();woodland_path.placeholder_text="x,y; x,y; ... trail centerline";box.add_child(woodland_path)
		woodland_capture=CheckButton.new();woodland_capture.text="Click map cells to draw a winding trail";box.add_child(woodland_capture)
		var form:=GridContainer.new();form.columns=2;box.add_child(form)
		var label:=Label.new();label.text="Open trail radius (cells)";form.add_child(label)
		woodland_radius=SpinBox.new();woodland_radius.min_value=1;woodland_radius.max_value=3;woodland_radius.value=1;form.add_child(woodland_radius)
		label=Label.new();label.text="Total signed rise (native units)";form.add_child(label)
		woodland_rise=SpinBox.new();woodland_rise.min_value=-128;woodland_rise.max_value=128;woodland_rise.step=2;woodland_rise.value=24;form.add_child(woodland_rise)
		var reset:=Button.new();reset.text="Clear path";box.add_child(reset);reset.pressed.connect(func():woodland_path.clear();grid.object_preview.clear();grid.queue_redraw())
		var preview:=Button.new();preview.text="Preview woodland footprint";box.add_child(preview);preview.pressed.connect(_preview_woodland)
		var build:=Button.new();build.text="Build native switchback";box.add_child(build);build.pressed.connect(_apply_woodland)
	woodland_capture.button_pressed=false
	woodland_rise.step=woodland_style.step
	woodland_hint.text="AREA%03d: %d observed trail and earth cells; native %d-unit trail and %d-unit bank grades. Draw cardinal segments with level turning landings on blank or level terrain. Open trail; solid welded banks."%[woodland_donor.area,woodland_style.observations,woodland_style.step,woodland_style.outer]
	tool_selector.select(0);_set_canvas_tool(0);woodland_window.popup_centered()

func _woodland_add_point()->void:
	if selector.x<1:return
	var entry:="%d,%d"%[selector.x,selector.y]
	if not woodland_path.text.is_empty() and woodland_path.text.split(";")[-1].strip_edges()==entry:return
	woodland_path.text+=("; " if not woodland_path.text.is_empty() else "")+entry

func _preview_woodland()->void:
	grid.object_preview.clear()
	var route:=preload("res://fence_builder.gd").parse_path(woodland_path.text)
	if not route.ok:woodland_hint.text=route.error;grid.queue_redraw();return
	var plan:=preload("res://woodland_builder.gd").footprint(route.points,int(woodland_radius.value),int(woodland_rise.value),woodland_style,int(document.get("void_height",document.get("base_height",0))))
	if not plan.ok:woodland_hint.text=plan.error;grid.queue_redraw();return
	for p in plan.cells:grid.object_preview[p]=Color(0.2,0.8,0.6,0.5) if plan.floor.has(p) else Color(0.82,0.54,0.2,0.38)
	grid.queue_redraw();woodland_hint.text="%d open trail cells, %d solid bank cells; end elevation %d."%[plan.floor.size(),plan.cells.size()-plan.floor.size(),plan.end]

func _apply_woodland()->void:
	var route:=preload("res://fence_builder.gd").parse_path(woodland_path.text)
	if not route.ok:woodland_hint.text=route.error;return
	var result:=_attempt_construction(func(draft:Dictionary):return preload("res://woodland_builder.gd").apply(draft,source,woodland_donor,woodland_family,route.points,int(woodland_radius.value),int(woodland_rise.value)))
	if not result.ok:woodland_hint.text=result.error;return
	_accept_blank(result);grid.object_preview.clear();grid.queue_redraw()
	status.text="%d open cells, %d exact native bank profiles, %d source-guided nearby profiles, %d native art variants. One undo."%[result.walk,result.exact,result.approximate,result.variants]
	woodland_window.hide()
func _show_railway()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	var art:=_selected_asset()
	if art.get("kind","")!="ground_material":status.text="Select a native railway material in Terrain autotiles.";return
	railway_donor=asset_source;railway_family=int(art.family);railway_style=preload("res://railway_source.gd").learn(railway_donor,railway_family)
	if not railway_style.ok:status.text=railway_style.error;return
	if railway_window==null:
		railway_window=Window.new();railway_window.title="Native mine railway / hillside shelf builder";railway_window.size=Vector2i(600,350);add_child(railway_window)
		railway_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();railway_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);railway_window.add_child(box)
		railway_hint=Label.new();railway_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(railway_hint)
		var form:=GridContainer.new();form.columns=2;box.add_child(form)
		for row in [["length","North/south track length",4,96,24,2],["high_pad","Upper shoulder cells",1,6,3,1],["low_pad","Lower apron cells",1,6,4,1]]:
			var label:=Label.new();label.text=row[1];form.add_child(label)
			var spin:=SpinBox.new();spin.min_value=row[2];spin.max_value=row[3];spin.step=row[5];spin.value=row[4];form.add_child(spin);railway_fields[row[0]]=spin
		var label:=Label.new();label.text="Construction style";form.add_child(label)
		railway_mode=OptionButton.new();railway_mode.add_item("Paint prepared level track");railway_mode.add_item("Build native hillside shelf");form.add_child(railway_mode)
		railway_trees=CheckButton.new();railway_trees.text="Plant native lower-apron trees and shadows (shelf only)";box.add_child(railway_trees)
		var preview:=Button.new();preview.text="Preview railway footprint";box.add_child(preview);preview.pressed.connect(_preview_railway)
		var build:=Button.new();build.text="Build rail line at selected cell";box.add_child(build);build.pressed.connect(_apply_railway)
	railway_mode.set_item_disabled(1,not railway_style.get("shelf",false))
	railway_mode.select(1 if railway_style.get("shelf",false) else 0)
	railway_fields.high_pad.max_value=6 if railway_style.get("wide_high",false) else 1
	railway_fields.low_pad.max_value=6 if railway_style.get("wide_low",false) else 1
	railway_trees.button_pressed=not railway_style.get("trees",{}).is_empty()
	railway_trees.disabled=railway_style.get("trees",{}).is_empty()
	railway_hint.text="AREA%03d: %d observed two-cell level north/south rows, %d alternating courses. Select the first west rail cell. Source shelf uses observed height profiles and blocked terrain; turns, rail slopes and minecart scripts are not inferred."%[railway_donor.area,railway_style.observations,railway_style.alternating_rows]
	tool_selector.select(0);_set_canvas_tool(0);railway_window.popup_centered()

func _railway_shape()->Dictionary:
	var shape:Dictionary={"mode":railway_mode.selected,"tree_line":railway_trees.button_pressed}
	for key in railway_fields:shape[key]=int(railway_fields[key].value)
	return shape

func _preview_railway()->void:
	grid.object_preview.clear()
	var plan:=preload("res://railway_builder.gd").footprint(selector,railway_style,_railway_shape())
	if not plan.ok:railway_hint.text=plan.error;grid.queue_redraw();return
	for p in plan.cells:grid.object_preview[p]=true
	grid.queue_redraw();railway_hint.text="%d rail cells and %d native-profile hillside cells."%[plan.rails.size(),plan.cells.size()-plan.rails.size()]

func _apply_railway()->void:
	var result:=_attempt_construction(func(draft:Dictionary):return preload("res://railway_builder.gd").apply(draft,source,railway_donor,railway_family,selector,_railway_shape()))
	if not result.ok:railway_hint.text=result.error;return
	_accept_blank(result);grid.object_preview.clear();grid.queue_redraw()
	status.text="%d railway cells, %d bank cells, %d source wall faces, %d native trees. One undo."%[result.rails,result.banks,result.walls,result.trees]
	railway_window.hide()

func _show_room()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	room_donor=asset_source
	var style:=preload("res://room_source.gd").learn(room_donor)
	if not style.ok:status.text=style.error;return
	if room_window==null:
		room_window=Window.new();room_window.title="Native cutaway room / corridor builder";room_window.size=Vector2i(560,410);add_child(room_window)
		room_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();room_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);room_window.add_child(box)
		room_hint=Label.new();room_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(room_hint)
		var form:=GridContainer.new();form.columns=2;box.add_child(form)
		for row in [["width","Room width",6,30,12,2],["height","Room depth",6,30,10,2],["door_width","Open passage width",2,6,2,2],["corridor","Corridor length",0,12,4,1]]:
			var label:=Label.new();label.text=row[1];form.add_child(label)
			var spin:=SpinBox.new();spin.min_value=row[2];spin.max_value=row[3];spin.step=row[5];spin.value=row[4];form.add_child(spin);room_fields[row[0]]=spin
		var label:=Label.new();label.text="Open connection";form.add_child(label)
		room_opening=OptionButton.new();for name_ in ["None","North (wall gap)","East (cutaway)","South (cutaway)","West (wall gap)"]:room_opening.add_item(name_)
		form.add_child(room_opening)
		room_corridor_wall=CheckButton.new();room_corridor_wall.text="Add native-style corridor back wall";room_corridor_wall.button_pressed=true;box.add_child(room_corridor_wall)
		room_industrial_floor=OptionButton.new();room_industrial_floor.add_item("Native green metal floor",0);room_industrial_floor.add_item("Native dark metal floor",5);box.add_child(room_industrial_floor)
		room_industrial_panels=CheckButton.new();room_industrial_panels.text="Add intact native industrial wall panels";box.add_child(room_industrial_panels)
		room_industrial_elevation_row=HBoxContainer.new();box.add_child(room_industrial_elevation_row)
		var zlabel:=Label.new();zlabel.text="Floor elevation";room_industrial_elevation_row.add_child(zlabel)
		room_industrial_elevation=SpinBox.new();room_industrial_elevation.min_value=-128;room_industrial_elevation.max_value=103;room_industrial_elevation.step=1;room_industrial_elevation_row.add_child(room_industrial_elevation)
		var preview:=Button.new();preview.text="Preview walls and floors";box.add_child(preview);preview.pressed.connect(_preview_room)
		var build:=Button.new();build.text="Build room at selected cell";box.add_child(build);build.pressed.connect(_apply_room)
	room_industrial_floor.visible=style.get("industrial",false);room_industrial_panels.visible=style.get("industrial",false);room_industrial_elevation_row.visible=style.get("industrial",false)
	room_fields.door_width.step=1 if style.get("industrial",false) else 2
	if not style.get("industrial",false) and int(room_fields.door_width.value)%2:room_fields.door_width.value=2
	room_industrial_floor.set_item_disabled(1,not style.get("phases",{}).has(5));room_industrial_floor.select(0)
	room_hint.text="AREA%03d: repeating 2x2 floor motif, %d-unit raised cutaway walls, default floor elevation %d. Select the north-west open floor cell on empty canvas. Open connections are genuine geometry gaps, not copied game triggers."%[room_donor.area,style.wall_height,style.floor_z]
	tool_selector.select(0);_set_canvas_tool(0);room_window.popup_centered()

func _room_shape()->Dictionary:
	var shape:Dictionary={"opening":room_opening.selected,"corridor_wall":room_corridor_wall.button_pressed}
	for key in room_fields:shape[key]=int(room_fields[key].value)
	if room_industrial_floor.visible:shape.industrial_floor=room_industrial_floor.get_selected_id();shape.industrial_panels=room_industrial_panels.button_pressed;shape.industrial_elevation=int(room_industrial_elevation.value)
	return shape

func _preview_room()->void:
	grid.object_preview.clear()
	var plan:=preload("res://room_builder.gd").footprint(selector,_room_shape())
	if not plan.ok:room_hint.text=plan.error;grid.queue_redraw();return
	for p in plan.floor:grid.object_preview[p]=true
	for p in plan.walls:grid.object_preview[p]=true
	grid.queue_redraw();room_hint.text="%d open floor cells, %d raised wall cells, %d open corridor cells."%[plan.floor.size(),plan.walls.size(),plan.corridor.size()]

func _apply_room()->void:
	var built:=_attempt_construction(func(draft:Dictionary):return preload("res://room_builder.gd").apply(draft,source,room_donor,selector,_room_shape()))
	if not built.ok:room_hint.text=built.error;return
	_accept_blank(built);grid.object_preview.clear();grid.queue_redraw()
	status.text="%d open floor cells, %d raised cutaway wall cells, %d wall faces, %d corridor cells. One undo."%[built.floor_cells,built.wall_cells,built.wall_edges,built.corridor_cells]
	room_window.hide()

func _show_green_line()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	var art:=_selected_asset()
	if art.get("kind","")!="ground_material" or smart_ground==null:status.text="Choose the native green industrial floor.";return
	var learned:Dictionary=preload("res://industrial_green_line_source.gd").learn(smart_ground,int(art.family))
	if not learned.ok:status.text=learned.error;return
	green_line_donor=asset_source
	if green_line_window==null:
		green_line_window=Window.new();green_line_window.title="Native green industrial linework";green_line_window.size=Vector2i(620,420);add_child(green_line_window)
		green_line_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();green_line_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);green_line_window.add_child(box)
		green_line_hint=Label.new();green_line_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(green_line_hint)
		green_line_style=OptionButton.new()
		for name in ["South run (floor phase A)","South run (floor phase B)","East run","East/south elbow","Elbow and north T-junction"]:green_line_style.add_item(name)
		box.add_child(green_line_style)
		green_line_rotation=OptionButton.new()
		for name in ["Direction: native (0°)","Direction: 90° clockwise","Direction: 180°","Direction: 270° clockwise"]:green_line_rotation.add_item(name)
		box.add_child(green_line_rotation)
		var form:=GridContainer.new();form.columns=2;box.add_child(form)
		for name in ["Straight / eastward run length","Branch depth","T distance from elbow (odd)"]:
			var label:=Label.new();label.text=name;form.add_child(label)
			var spin:=SpinBox.new();spin.min_value=1;spin.max_value=254;spin.value=8 if green_line_length==null else 5 if green_line_depth==null else 3;form.add_child(spin)
			if green_line_length==null:green_line_length=spin;spin.min_value=2
			elif green_line_depth==null:green_line_depth=spin
			else:green_line_tee=spin;spin.min_value=3;spin.step=2
		green_line_style.item_selected.connect(func(i):green_line_depth.editable=i>=3;green_line_tee.editable=i==4)
		green_line_depth.editable=false;green_line_tee.editable=false
		for row in [["Preview route and open ends",0],["Align existing native floor",1],["Stamp complete route",2],["Erase connected route at selected cell",3]]:
			var b:=Button.new();b.text=row[0];box.add_child(b);var op:int=row[1];b.pressed.connect(func():_green_line_action(op))
	green_line_hint.text="Select the first cell (elbow for branched routes), choose a quarter-turn, and align the matching green floor if needed. Native lines meet walls or floor edges; open ends are permitted with a warning. Erase from any connected piece."
	tool_selector.select(0);_set_canvas_tool(0);green_line_window.popup_centered()

func _green_line_action(op:int)->void:
	grid.object_preview.clear()
	var style:=green_line_style.selected;var length:=int(green_line_length.value);var depth:=int(green_line_depth.value);var tee:=int(green_line_tee.value);var turn:=green_line_rotation.selected
	if op==0:
		var plan:Dictionary=preload("res://industrial_green_line_source.gd").plan(style,length,depth,tee,turn)
		if not plan.ok:green_line_hint.text=plan.error;grid.queue_redraw();return
		var size:=Codec.Blank.dimensions(document,source);var bounds:=Rect2i(Vector2i.ONE,size-Vector2i(2,2))
		for q:Vector2i in plan.path:
			if not bounds.has_point(selector+q):green_line_hint.text="Route falls outside the editable map.";grid.queue_redraw();return
		for q:Vector2i in plan.path:grid.object_preview[selector+q]=Color(0.2,0.8,0.6,0.5)
		for q:Vector2i in plan.contacts:grid.object_preview[selector+q]=Color(1.0,0.56,0.12,0.65)
		green_line_hint.text="%d line cells. Orange marks open contacts; no map changes."%plan.path.size();grid.queue_redraw();return
	var mode:=op-1
	var r:=_attempt_construction(func(draft:Dictionary):return preload("res://industrial_green_line_builder.gd").apply(draft,source,green_line_donor,selector,style,length,depth,tee,mode,turn))
	if not r.ok:green_line_hint.text=r.error;grid.queue_redraw();return
	_accept_blank(r);grid.queue_redraw()
	green_line_hint.text="Native floor phase aligned." if mode==0 else "Green floor marking stamped." if mode==1 else "Connected floor marking removed; original phase restored."
	if not r.has("design_advisory"):status.text=green_line_hint.text
	if mode!=0:green_line_window.hide()

func _show_industrial_circuit()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	var art:=_selected_asset()
	if art.get("kind","")!="ground_material" or smart_ground==null:status.text="Choose the native dark industrial terrain swatch.";return
	var learned:Dictionary=preload("res://industrial_circuit_source.gd").learn(smart_ground,int(art.family))
	if not learned.ok:status.text=learned.error;return
	industrial_circuit_donor=asset_source
	if industrial_circuit_window==null:
		industrial_circuit_window=Window.new();industrial_circuit_window.title="Native industrial floor lines";industrial_circuit_window.size=Vector2i(620,390);add_child(industrial_circuit_window)
		industrial_circuit_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();industrial_circuit_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);industrial_circuit_window.add_child(box)
		industrial_circuit_hint=Label.new();industrial_circuit_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(industrial_circuit_hint)
		industrial_circuit_style=OptionButton.new();industrial_circuit_style.add_item("Straight east");industrial_circuit_style.add_item("Straight south");industrial_circuit_style.add_item("East then southeast (45-degree bend)");box.add_child(industrial_circuit_style)
		var l:=Label.new();l.text="Straight run length (even cells)";box.add_child(l)
		industrial_circuit_length=SpinBox.new();industrial_circuit_length.min_value=2;industrial_circuit_length.max_value=16;industrial_circuit_length.step=2;industrial_circuit_length.value=4;box.add_child(industrial_circuit_length)
		var d:=Label.new();d.text="Diagonal run length (odd cells, bend only)";box.add_child(d)
		industrial_circuit_diagonal=SpinBox.new();industrial_circuit_diagonal.min_value=3;industrial_circuit_diagonal.max_value=9;industrial_circuit_diagonal.step=2;industrial_circuit_diagonal.value=5;industrial_circuit_diagonal.editable=false;box.add_child(industrial_circuit_diagonal)
		industrial_circuit_style.item_selected.connect(func(i):industrial_circuit_diagonal.editable=i==2)
		for row in [["Preview route / terminal placement",5],["Preview align / verify terminals",0],["Align existing floor",1],["Preview complete line",2],["Stamp complete line",3],["Remove line / restore floor",4]]:
			var b:=Button.new();b.text=row[0];box.add_child(b);var op:int=row[1];b.pressed.connect(func():_industrial_circuit_action(op))
	industrial_circuit_hint.text="Select the upper-left cell of the line, immediately beside the starting raised terminal. Both ends meet a 24-unit raised wall; adjacent dark floor stays clear and level. Align if needed, then stamp. Use the same dimensions to remove."
	tool_selector.select(0);_set_canvas_tool(0);industrial_circuit_window.popup_centered()

func _industrial_circuit_action(op:int)->void:
	grid.object_preview.clear()
	if op==5:
		var plan:Dictionary=preload("res://industrial_circuit_source.gd").plan(industrial_circuit_style.selected,int(industrial_circuit_length.value),int(industrial_circuit_diagonal.value))
		if not plan.ok:industrial_circuit_hint.text=plan.error;grid.queue_redraw();return
		var size:=Codec.Blank.dimensions(document,source)
		var bounds:=Rect2i(Vector2i.ONE,size-Vector2i(2,2))
		for q:Vector2i in plan.path.keys()+plan.contacts.keys():
			if not bounds.has_point(selector+q):industrial_circuit_hint.text="Route or terminal falls outside the map.";grid.queue_redraw();return
		for q:Vector2i in plan.path:grid.object_preview[selector+q]=Color(0.2,0.8,0.6,0.35)
		var sites:Array[String]=[]
		for q:Vector2i in plan.contacts:
			grid.object_preview[selector+q]=Color(1.0,0.56,0.12,0.65);sites.append(str(selector+q))
		grid.queue_redraw();industrial_circuit_hint.text="Green: native line. Orange: build raised terminal faces here. %s. Planning only; no terrain changed."%", ".join(sites);return
	var mode:=0 if op in [0,1] else 2 if op==4 else 1
	var result:Dictionary=_attempt_construction(func(draft:Dictionary):return preload("res://industrial_circuit_builder.gd").apply(draft,source,industrial_circuit_donor,selector,industrial_circuit_style.selected,int(industrial_circuit_length.value),int(industrial_circuit_diagonal.value),mode))
	if not result.ok:industrial_circuit_hint.text=result.error;grid.queue_redraw();return
	if op in [0,2]:
		for p in result.cells:grid.object_preview[p]=true
		grid.queue_redraw();industrial_circuit_hint.text="%d floor cells; both two-cell terminals verified. Preview only."%result.cells.size();return
	_accept_blank(result);grid.queue_redraw()
	industrial_circuit_hint.text="Native floor phase aligned. Now stamp the line." if mode==0 else "Native floor line removed; phase restored." if mode==2 else "Native floor line stamped; walls, relief, collision preserved."
	status.text=industrial_circuit_hint.text
	if mode!=0:industrial_circuit_window.hide()

func _show_industrial_guide()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	var art:=_selected_asset()
	if art.get("kind","")!="ground_material" or smart_ground==null:status.text="Choose the native dark industrial terrain swatch.";return
	var learned:Dictionary=preload("res://industrial_guide_source.gd").learn(smart_ground,int(art.family))
	if not learned.ok:status.text=learned.error;return
	industrial_guide_donor=asset_source
	if industrial_guide_window==null:
		industrial_guide_window=Window.new();industrial_guide_window.title="Native industrial floor guide";industrial_guide_window.size=Vector2i(600,350);add_child(industrial_guide_window)
		industrial_guide_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();industrial_guide_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);industrial_guide_window.add_child(box)
		industrial_guide_hint=Label.new();industrial_guide_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(industrial_guide_hint)
		industrial_guide_style=OptionButton.new();industrial_guide_style.add_item("Downward arrow with closed guide ends");industrial_guide_style.add_item("Upward repeated arrows");box.add_child(industrial_guide_style)
		var amount_label:=Label.new();amount_label.text="Dash spacing / repeated arrows";box.add_child(amount_label)
		industrial_guide_amount=SpinBox.new();industrial_guide_amount.min_value=1;industrial_guide_amount.max_value=4;industrial_guide_amount.value=2;box.add_child(industrial_guide_amount)
		industrial_guide_style.item_selected.connect(func(i):industrial_guide_amount.max_value=4 if i==0 else 2)
		for row in [["Preview alignment footprint",0],["Align existing floor (keeps collision)",1],["Preview complete guide",2],["Stamp guide",3],["Remove guide / restore aligned floor",4]]:
			var b:=Button.new();b.text=row[0];box.add_child(b);var op:int=row[1];b.pressed.connect(func():_industrial_guide_action(op))
	industrial_guide_hint.text="Select the leftmost guide cell on open AREA157 dark industrial floor. Align the one-cell surround first if needed, then stamp. Removal uses the same anchor, style and spacing. Decorative markings only; no native triggers."
	tool_selector.select(0);_set_canvas_tool(0);industrial_guide_window.popup_centered()

func _industrial_guide_action(op:int)->void:
	grid.object_preview.clear()
	var mode:=0 if op in [0,1] else 2 if op==4 else 1
	var result:Dictionary=_attempt_construction(func(draft:Dictionary):return preload("res://industrial_guide_builder.gd").apply(draft,source,industrial_guide_donor,selector,industrial_guide_style.selected,int(industrial_guide_amount.value),mode))
	if not result.ok:industrial_guide_hint.text=result.error;grid.queue_redraw();return
	if op in [0,2]:
		for p in result.cells:grid.object_preview[p]=true
		grid.queue_redraw();industrial_guide_hint.text="%d floor cells; geometry and collision preserved. Preview only."%result.cells.size();return
	_accept_blank(result);grid.queue_redraw()
	industrial_guide_hint.text="Native floor phase aligned. Now stamp the guide." if mode==0 else "Native guide removed; phase restored." if mode==2 else "Native guide stamped; no change to collision."
	status.text=industrial_guide_hint.text
	if mode!=0:industrial_guide_window.hide()

func _show_industrial_planter()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	industrial_planter_donor=asset_source
	var learned:=preload("res://industrial_planter_builder.gd").learn(industrial_planter_donor)
	if not learned.ok:status.text=learned.error;return
	if industrial_planter_window==null:
		industrial_planter_window=Window.new();industrial_planter_window.title="Native raised greenhouse planters";industrial_planter_window.size=Vector2i(630,365);add_child(industrial_planter_window)
		industrial_planter_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();industrial_planter_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);industrial_planter_window.add_child(box)
		industrial_planter_hint=Label.new();industrial_planter_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(industrial_planter_hint)
		var form:=GridContainer.new();form.columns=2;box.add_child(form)
		for spec in [["Interior column pairs (width = 2 + 2 × pairs)",1,126,1],["Bed depth (cells)",3,254,3],["Columns of planters",1,254,2],["Rows of planters",1,254,2],["Spacing between planters",0,254,3]]:
			var label:=Label.new();label.text=spec[0];form.add_child(label)
			var spin:=SpinBox.new();spin.min_value=spec[1];spin.max_value=spec[2];spin.value=spec[3];form.add_child(spin);industrial_planter_dims.append(spin)
		industrial_planter_complete=CheckButton.new();industrial_planter_complete.text="Complete north/west sides using rotated original fascia";industrial_planter_complete.button_pressed=true;box.add_child(industrial_planter_complete)
		var preview:=Button.new();preview.text="Preview greenhouse footprints";box.add_child(preview);preview.pressed.connect(_preview_industrial_planter)
		var build:=Button.new();build.text="Build at selected cell";box.add_child(build);build.pressed.connect(_apply_industrial_planter)
	industrial_planter_hint.text="AREA118 | Six-unit raised beds with authentic source perimeter pieces, foliage cap and solid collision. Paint level floor and select the rear left corner. Larger beds repeat the native interior artwork."
	tool_selector.select(0);_set_canvas_tool(0);industrial_planter_window.popup_centered()

func _preview_industrial_planter()->void:
	grid.object_preview.clear()
	if not preload("res://industrial_planter_builder.gd").fits(selector,int(industrial_planter_dims[0].value),int(industrial_planter_dims[1].value),int(industrial_planter_dims[2].value),int(industrial_planter_dims[3].value),int(industrial_planter_dims[4].value),Codec.Blank.dimensions(document,source)):
		industrial_planter_hint.text="Planter footprint extends beyond the map.";grid.queue_redraw();return
	var cells:=preload("res://industrial_planter_builder.gd").footprint(selector,int(industrial_planter_dims[0].value),int(industrial_planter_dims[1].value),int(industrial_planter_dims[2].value),int(industrial_planter_dims[3].value),int(industrial_planter_dims[4].value))
	var dims:=Codec.Blank.dimensions(document,source);var bounds:=Rect2i(Vector2i.ONE,dims-Vector2i(3,3))
	for p:Vector2i in cells:
		if not bounds.has_point(p):industrial_planter_hint.text="Planter footprint extends beyond the map.";grid.queue_redraw();return
	for p in cells:grid.object_preview[p]=true
	industrial_planter_hint.text="%d raised planter cells. Preview only."%cells.size();grid.queue_redraw()

func _apply_industrial_planter()->void:
	var made:=_attempt_construction(func(draft:Dictionary):return preload("res://industrial_planter_builder.gd").apply(draft,source,industrial_planter_donor,selector,int(industrial_planter_dims[0].value),int(industrial_planter_dims[1].value),int(industrial_planter_dims[2].value),int(industrial_planter_dims[3].value),int(industrial_planter_dims[4].value),industrial_planter_complete.button_pressed))
	if not made.ok:industrial_planter_hint.text=made.error;return
	_accept_blank(made);grid.object_preview.clear();grid.queue_redraw()
	if not made.has("design_advisory"):status.text="%d raised planters; %d native cap cells, %d native sides and %d completed rear faces."%[made.beds,made.cells,made.faces,made.reverse_faces]
	industrial_planter_window.hide()

func _show_industrial_desktop()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	industrial_desktop_donor=asset_source
	var learned:=preload("res://industrial_desktop_builder.gd").learn(industrial_desktop_donor)
	if not learned.ok:status.text=learned.error;return
	if industrial_desktop_window==null:
		industrial_desktop_window=Window.new();industrial_desktop_window.title="Native industrial computer banks";industrial_desktop_window.size=Vector2i(680,365);add_child(industrial_desktop_window)
		industrial_desktop_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();industrial_desktop_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);industrial_desktop_window.add_child(box)
		industrial_desktop_hint=Label.new();industrial_desktop_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(industrial_desktop_hint)
		industrial_desktop_style=OptionButton.new()
		for text in ["Screen with sloped keyboard","Raised computer tower","Alternate screens and towers"]:industrial_desktop_style.add_item(text)
		industrial_desktop_style.select(2);box.add_child(industrial_desktop_style)
		var form:=GridContainer.new();form.columns=2;box.add_child(form)
		for spec in [["Stations per bank",1,254,3],["Parallel banks",1,254,2],["Clear gap between banks",0,254,3]]:
			var label:=Label.new();label.text=spec[0];form.add_child(label)
			var spin:=SpinBox.new();spin.min_value=spec[1];spin.max_value=spec[2];spin.value=spec[3];form.add_child(spin);industrial_desktop_dims.append(spin)
		industrial_desktop_complete=CheckButton.new();industrial_desktop_complete.text="Complete north/west faces using matching source art";industrial_desktop_complete.button_pressed=true;box.add_child(industrial_desktop_complete)
		industrial_desktop_reflect=CheckButton.new();industrial_desktop_reflect.text="Fill missing monitor wedge (standalone custom geometry)";industrial_desktop_reflect.button_pressed=true;box.add_child(industrial_desktop_reflect)
		industrial_desktop_complete.toggled.connect(func(enabled):industrial_desktop_reflect.disabled=not enabled)
		var preview:=Button.new();preview.text="Preview multilevel desk banks";box.add_child(preview);preview.pressed.connect(_preview_industrial_desktop)
		var build:=Button.new();build.text="Build at selected cell";box.add_child(build);build.pressed.connect(_apply_industrial_desktop)
	industrial_desktop_hint.text="AREA117 | Two-cell-wide raised furniture with native monitor planes, sloped keyboards, tower cabinets and middle/end fascia. Paint level floor; choose the first rear corner. Decorative, no retail interaction. Disable the custom wedge for native-only export."
	tool_selector.select(0);_set_canvas_tool(0);industrial_desktop_window.popup_centered()

func _preview_industrial_desktop()->void:
	grid.object_preview.clear()
	var cells:=preload("res://industrial_desktop_builder.gd").footprint(selector,industrial_desktop_style.selected,int(industrial_desktop_dims[0].value),int(industrial_desktop_dims[1].value),int(industrial_desktop_dims[2].value))
	var dims:=Codec.Blank.dimensions(document,source);var bounds:=Rect2i(Vector2i.ONE,dims-Vector2i(3,3))
	for p:Vector2i in cells:
		if not bounds.has_point(p):industrial_desktop_hint.text="Computer bank footprint extends beyond the map.";grid.queue_redraw();return
	for p in cells:grid.object_preview[p]=true
	industrial_desktop_hint.text="%d computer desk cells. Preview only."%cells.size();grid.queue_redraw()

func _apply_industrial_desktop()->void:
	var made:=_attempt_construction(func(draft:Dictionary):return preload("res://industrial_desktop_builder.gd").apply(draft,source,industrial_desktop_donor,selector,industrial_desktop_style.selected,int(industrial_desktop_dims[0].value),int(industrial_desktop_dims[1].value),int(industrial_desktop_dims[2].value),industrial_desktop_complete.button_pressed,industrial_desktop_reflect.button_pressed))
	if not made.ok:industrial_desktop_hint.text=made.error;return
	_accept_blank(made);grid.object_preview.clear();grid.queue_redraw()
	if not made.has("design_advisory"):status.text="%d computer banks; %d authored terrain cells, %d original screens and %d side faces (%d unmatched rear edges)."%[made.banks,made.cells,made.screens,made.faces,made.unsupported.size()]
	industrial_desktop_window.hide()

func _show_industrial_rail()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	industrial_rail_donor=asset_source
	var learned:=preload("res://industrial_rail_builder.gd").learn(industrial_rail_donor)
	if not learned.ok:status.text=learned.error;return
	if industrial_rail_window==null:
		industrial_rail_window=Window.new();industrial_rail_window.title="Native ribbed industrial bank rail";industrial_rail_window.size=Vector2i(610,330);add_child(industrial_rail_window)
		industrial_rail_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();industrial_rail_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);industrial_rail_window.add_child(box)
		industrial_rail_hint=Label.new();industrial_rail_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(industrial_rail_hint)
		var form:=GridContainer.new();form.columns=2;box.add_child(form)
		for spec in [["Upper apron rail length",2,254,6],["Recessed console length",2,254,6],["West bank width",1,254,4],["East upper apron width",2,254,6]]:
			var label:=Label.new();label.text=spec[0];form.add_child(label)
			var spin:=SpinBox.new();spin.min_value=spec[1];spin.max_value=spec[2];spin.value=spec[3];form.add_child(spin);industrial_rail_dims.append(spin)
		industrial_rail_complete=CheckButton.new();industrial_rail_complete.text="Complete reverse-facing walls where native art matches";industrial_rail_complete.button_pressed=true;box.add_child(industrial_rail_complete)
		var preview:=Button.new();preview.text="Preview rail, bank and console";box.add_child(preview);preview.pressed.connect(_preview_industrial_rail)
		var build:=Button.new();build.text="Build at first rising rail cell";box.add_child(build);build.pressed.connect(_apply_industrial_rail)
	industrial_rail_hint.text="AREA117 | Two ribbed native rail lanes with rising and falling four-unit ends on a 16-unit raised bank; recessed inclined consoles and source retaining artwork. Paint the lower field and select the first rising rail cell."
	tool_selector.select(0);_set_canvas_tool(0);industrial_rail_window.popup_centered()

func _preview_industrial_rail()->void:
	grid.object_preview.clear()
	var cells:=preload("res://industrial_rail_builder.gd").footprint(selector,int(industrial_rail_dims[0].value),int(industrial_rail_dims[1].value),int(industrial_rail_dims[2].value),int(industrial_rail_dims[3].value))
	var dims:=Codec.Blank.dimensions(document,source);var bounds:=Rect2i(Vector2i(2,2),dims-Vector2i(4,4))
	for p:Vector2i in cells:
		if not bounds.has_point(p):industrial_rail_hint.text="Rail bank extends beyond the map.";grid.queue_redraw();return
	for p in cells:grid.object_preview[p]=true
	industrial_rail_hint.text="%d bank, ribbed rail and console cells. Preview only."%cells.size();grid.queue_redraw()

func _apply_industrial_rail()->void:
	var made:=_attempt_construction(func(draft:Dictionary):return preload("res://industrial_rail_builder.gd").apply(draft,source,industrial_rail_donor,selector,int(industrial_rail_dims[0].value),int(industrial_rail_dims[1].value),int(industrial_rail_dims[2].value),int(industrial_rail_dims[3].value),industrial_rail_complete.button_pressed))
	if not made.ok:industrial_rail_hint.text=made.error;return
	_accept_blank(made);grid.object_preview.clear();grid.queue_redraw()
	if not made.has("design_advisory"):status.text="%d native rail and bank cells; %d source traversal references; %d retaining faces (%d unsupported reverse profiles)."%[made.cells,made.walks,made.faces+made.reverse,made.unsupported]
	industrial_rail_window.hide()

func _show_industrial_terminal()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	industrial_terminal_donor=asset_source
	var learned:=preload("res://industrial_terminal_builder.gd").learn(industrial_terminal_donor)
	if not learned.ok:status.text=learned.error;return
	if industrial_terminal_window==null:
		industrial_terminal_window=Window.new();industrial_terminal_window.title="Native industrial controls";industrial_terminal_window.size=Vector2i(620,290);add_child(industrial_terminal_window)
		industrial_terminal_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();industrial_terminal_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);industrial_terminal_window.add_child(box)
		industrial_terminal_hint=Label.new();industrial_terminal_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(industrial_terminal_hint)
		industrial_terminal_style=OptionButton.new()
		for label in ["Lever pedestal, first handle position","Lever pedestal, second handle position","Double control desk","Yellow floor pad (native billboard)"]:industrial_terminal_style.add_item(label)
		box.add_child(industrial_terminal_style)
		industrial_terminal_complete=CheckButton.new();industrial_terminal_complete.text="Complete rear fascia for rotation";industrial_terminal_complete.button_pressed=true;box.add_child(industrial_terminal_complete)
		var form:=GridContainer.new();form.columns=2;box.add_child(form)
		for spec in [["Count",1,90,3],["Clear cells between controls",0,100,2]]:
			var label:=Label.new();label.text=spec[0];form.add_child(label);var spin:=SpinBox.new();spin.min_value=spec[1];spin.max_value=spec[2];spin.value=spec[3];form.add_child(spin)
			if industrial_terminal_count==null:industrial_terminal_count=spin
			else:industrial_terminal_gap=spin
		var preview:=Button.new();preview.text="Preview control layout";box.add_child(preview);preview.pressed.connect(_preview_industrial_terminal)
		var build:=Button.new();build.text="Build controls at selected cell";box.add_child(build);build.pressed.connect(_apply_industrial_terminal)
	industrial_terminal_hint.text="AREA119 | Native sloped control desks, genuine five-face lever with two fixed visual states, and native yellow floor-pad billboard. Decorative only: no retail scripted actions."
	tool_selector.select(0);_set_canvas_tool(0);industrial_terminal_window.popup_centered()
func _preview_industrial_terminal()->void:
	grid.object_preview.clear()
	var cells:=preload("res://industrial_terminal_builder.gd").footprint(selector,industrial_terminal_style.selected,int(industrial_terminal_count.value),int(industrial_terminal_gap.value))
	var dims:=Codec.Blank.dimensions(document,source);var bounds:=Rect2i(Vector2i.ONE,dims-Vector2i(2,2))
	for p:Vector2i in cells:
		if not bounds.has_point(p):industrial_terminal_hint.text="Control footprint extends beyond the map.";grid.queue_redraw();return
	for p in cells:grid.object_preview[p]=true
	industrial_terminal_hint.text="%d control and pad cells. Preview only."%cells.size();grid.queue_redraw()
func _apply_industrial_terminal()->void:
	var made:=_attempt_construction(func(draft:Dictionary):return preload("res://industrial_terminal_builder.gd").apply(draft,source,industrial_terminal_donor,selector,industrial_terminal_style.selected,int(industrial_terminal_count.value),int(industrial_terminal_gap.value),industrial_terminal_complete.button_pressed))
	if not made.ok:industrial_terminal_hint.text=made.error;return
	_accept_blank(made);grid.object_preview.clear();grid.queue_redraw()
	if not made.has("design_advisory"):status.text="%d native industrial controls, %d terrain fascia faces."%[made.count,made.faces]
	industrial_terminal_window.hide()

func _show_industrial_bench()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	industrial_bench_donor=asset_source
	var learned:=preload("res://industrial_bench_builder.gd").learn(industrial_bench_donor)
	if not learned.ok:status.text=learned.error;return
	if industrial_bench_window==null:
		industrial_bench_window=Window.new();industrial_bench_window.title="Native laboratory and electrical fixtures";industrial_bench_window.size=Vector2i(610,375);add_child(industrial_bench_window)
		industrial_bench_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();industrial_bench_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);industrial_bench_window.add_child(box)
		industrial_bench_hint=Label.new();industrial_bench_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(industrial_bench_hint)
		industrial_bench_style=OptionButton.new()
		for label in ["Paperwork table","Instrument table","Alternate both styles","Electrical cabinet with cable"]:industrial_bench_style.add_item(label)
		industrial_bench_style.select(2);box.add_child(industrial_bench_style)
		industrial_bench_complete=CheckButton.new();industrial_bench_complete.text="Complete north/west fascia for rotation";industrial_bench_complete.button_pressed=true;box.add_child(industrial_bench_complete)
		var form:=GridContainer.new();form.columns=2;box.add_child(form)
		for spec in [["Columns",1,120,3],["Rows",1,60,1],["Clear columns",0,100,3],["Clear rows",0,100,3]]:
			var label:=Label.new();label.text=spec[0];form.add_child(label)
			var spin:=SpinBox.new();spin.min_value=spec[1];spin.max_value=spec[2];spin.value=spec[3];form.add_child(spin);industrial_bench_dims.append(spin)
		var preview:=Button.new();preview.text="Preview laboratory layout";box.add_child(preview);preview.pressed.connect(_preview_industrial_bench)
		var build:=Button.new();build.text="Build workbenches at selected cell";box.add_child(build);build.pressed.connect(_apply_industrial_bench)
		var repair:=Button.new();repair.text="Complete rear fascia of selected existing fixture";box.add_child(repair);repair.pressed.connect(_repair_industrial_bench)
	industrial_bench_hint.text="AREA119 | Two complete 2 by 4 native tabletop styles, six-unit solid relief with native side fascia. Choose level painted floor; repeated banks are independently arranged. Electrical cabinet includes its walkable native cable. No overhead duct or retail scripts are imported."
	tool_selector.select(0);_set_canvas_tool(0);industrial_bench_window.popup_centered()

func _preview_industrial_bench()->void:
	grid.object_preview.clear()
	var cells:=preload("res://industrial_bench_builder.gd").footprint(selector,int(industrial_bench_dims[0].value),int(industrial_bench_dims[1].value),int(industrial_bench_dims[2].value),int(industrial_bench_dims[3].value),industrial_bench_style.selected)
	var dims:=Codec.Blank.dimensions(document,source);var bounds:=Rect2i(Vector2i.ONE,dims-Vector2i(2,2))
	for p:Vector2i in cells:
		if not bounds.has_point(p):industrial_bench_hint.text="Workbench footprint extends beyond the map.";grid.queue_redraw();return
	for p:Vector2i in cells:grid.object_preview[p]=true
	industrial_bench_hint.text="%d furniture and cable cells. Preview only."%cells.size();grid.queue_redraw()

func _apply_industrial_bench()->void:
	var built:=_attempt_construction(func(draft:Dictionary):return preload("res://industrial_bench_builder.gd").apply(draft,source,industrial_bench_donor,selector,industrial_bench_style.selected,int(industrial_bench_dims[0].value),int(industrial_bench_dims[1].value),int(industrial_bench_dims[2].value),int(industrial_bench_dims[3].value),industrial_bench_complete.button_pressed))
	if not built.ok:industrial_bench_hint.text=built.error;return
	_accept_blank(built);grid.object_preview.clear();grid.queue_redraw()
	if not built.has("design_advisory"):status.text="%d native fixtures, %d authored cells and %d exact side faces."%[built.benches,built.cells,int(built.faces)+int(built.get("reverse_faces",0))]
	industrial_bench_window.hide()

func _repair_industrial_bench()->void:
	var built:=preload("res://industrial_bench_builder.gd").repair(document,source,industrial_bench_donor,selector)
	if not built.ok:industrial_bench_hint.text=built.error;return
	_accept_blank(built);grid.object_preview.clear();grid.queue_redraw()
	status.text="%d native rear fascia faces completed for rotation."%built.faces
	industrial_bench_window.hide()

func _show_industrial_stair()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	industrial_stair_donor=asset_source
	var learned:=preload("res://industrial_stair_builder.gd").learn(industrial_stair_donor)
	if not learned.ok:status.text=learned.error;return
	if industrial_stair_window==null:
		industrial_stair_window=Window.new();industrial_stair_window.title="Native industrial staircase / mezzanine";industrial_stair_window.size=Vector2i(620,300);add_child(industrial_stair_window)
		industrial_stair_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();industrial_stair_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);industrial_stair_window.add_child(box)
		industrial_stair_hint=Label.new();industrial_stair_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(industrial_stair_hint)
		industrial_stair_mode=OptionButton.new();industrial_stair_mode.add_item("Build raised mezzanine and staircase");industrial_stair_mode.add_item("Install staircase into prepared high and low floors");box.add_child(industrial_stair_mode)
		var form:=GridContainer.new();form.columns=2;box.add_child(form)
		for name in ["Mezzanine width","Upper landing depth","Side-bank length"]:
			var label:=Label.new();label.text=name;form.add_child(label)
			var spin:=SpinBox.new();spin.max_value=254;form.add_child(spin)
			if industrial_stair_width==null:industrial_stair_width=spin;spin.min_value=3;spin.value=8
			elif industrial_stair_depth==null:industrial_stair_depth=spin;spin.min_value=1;spin.value=7
			else:industrial_stair_tail=spin;spin.min_value=6;spin.value=6
		industrial_stair_mode.item_selected.connect(func(i):form.visible=i==0)
		var preview:=Button.new();preview.text="Preview staircase and mezzanine footprint";box.add_child(preview);preview.pressed.connect(_preview_industrial_stair)
		var build:=Button.new();build.text="Build at selected first descending tread";box.add_child(build);build.pressed.connect(_apply_industrial_stair)
	industrial_stair_hint.text="AREA119 | Three native eight-unit descending courses, exact asymmetric side faces and two original split-layer foot cells. Select the first descending tread. The upper floor extends north and west; the lower floor extends east and south."
	tool_selector.select(0);_set_canvas_tool(0);industrial_stair_window.popup_centered()

func _preview_industrial_stair()->void:
	grid.object_preview.clear()
	var cells:=preload("res://industrial_stair_builder.gd").footprint(selector,industrial_stair_mode.selected==0,int(industrial_stair_width.value),int(industrial_stair_depth.value),int(industrial_stair_tail.value))
	var dims:=Codec.Blank.dimensions(document,source);var bounds:=Rect2i(Vector2i.ONE,dims-Vector2i(2,2))
	for p:Vector2i in cells:
		if not bounds.has_point(p):industrial_stair_hint.text="Stair footprint extends beyond the map.";grid.queue_redraw();return
	for p:Vector2i in cells:
		var q:=p-selector
		grid.object_preview[p]=Color(0.2,0.8,0.6,0.5) if q.x in [0,1] and q.y>=0 and q.y<=2 else Color(0.3,0.6,0.95,0.35)
	industrial_stair_hint.text="%d affected floor cells. Green: genuine native stair courses. Blue: landing and upper bank. Preview only."%cells.size();grid.queue_redraw()

func _apply_industrial_stair()->void:
	var built:=_attempt_construction(func(draft:Dictionary):return preload("res://industrial_stair_builder.gd").apply(draft,source,industrial_stair_donor,selector,industrial_stair_mode.selected==0,int(industrial_stair_width.value),int(industrial_stair_depth.value),int(industrial_stair_tail.value)))
	if not built.ok:industrial_stair_hint.text=built.error;return
	_accept_blank(built);grid.object_preview.clear();grid.queue_redraw()
	if not built.has("design_advisory"):status.text="Native metal staircase installed: %d wall faces; %d original threshold cells."%[int(built.faces)+int(built.reverse_faces),int(built.walks)]
	industrial_stair_window.hide()

func _show_industrial_pipe()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	industrial_pipe_donor=asset_source
	var style:=preload("res://industrial_pipe_builder.gd").learn(industrial_pipe_donor)
	if not style.ok:status.text=style.error;return
	if industrial_pipe_window==null:
		industrial_pipe_window=Window.new();industrial_pipe_window.title="Native industrial pipework and machinery";industrial_pipe_window.size=Vector2i(530,340);add_child(industrial_pipe_window)
		industrial_pipe_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();industrial_pipe_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);industrial_pipe_window.add_child(box)
		industrial_pipe_hint=Label.new();industrial_pipe_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(industrial_pipe_hint)
		industrial_pipe_kind=OptionButton.new();industrial_pipe_kind.add_item("Hollow 32-unit upright");industrial_pipe_kind.add_item("32-unit riser with eastward 8-unit run and taper");industrial_pipe_kind.add_item("Inclined machinery bank with optional intake pipes");box.add_child(industrial_pipe_kind)
		var row:=HBoxContainer.new();box.add_child(row);var label:=Label.new();label.text="Flat pipe run cells";row.add_child(label)
		industrial_pipe_length=SpinBox.new();industrial_pipe_length.min_value=3;industrial_pipe_length.max_value=246;industrial_pipe_length.value=4;row.add_child(industrial_pipe_length)
		industrial_machine_rows=VBoxContainer.new();box.add_child(industrial_machine_rows)
		for spec in [["Machine count",1,82,2],["Clear rows between machines",0,50,1],["Intake run cells",0,240,3]]:
			var r:=HBoxContainer.new();industrial_machine_rows.add_child(r);var l:=Label.new();l.text=spec[0];r.add_child(l);var spin:=SpinBox.new();spin.min_value=spec[1];spin.max_value=spec[2];spin.value=spec[3];r.add_child(spin)
			if spec[0]=="Machine count":industrial_machine_count=spin
			elif spec[0].begins_with("Clear"):industrial_machine_gap=spin
			else:industrial_machine_lead=spin
		industrial_pipe_kind.item_selected.connect(func(i):industrial_machine_rows.visible=i==2;row.visible=i==1)
		industrial_machine_rows.hide();row.hide()
		var preview:=Button.new();preview.text="Preview pipe / machine footprint";box.add_child(preview);preview.pressed.connect(_preview_industrial_pipe)
		var build:=Button.new();build.text="Build pipework at selected cell";box.add_child(build);build.pressed.connect(_apply_industrial_pipe)
	industrial_pipe_hint.text="AREA119 | Native hollow upright, stepped metal pipe, or inclined machine bank with intake leads. True solid terrain collision. Choose level painted floor and anchor."
	industrial_pipe_kind.set_item_disabled(2,not preload("res://industrial_machine_builder.gd").learn(industrial_pipe_donor).ok)
	tool_selector.select(0);_set_canvas_tool(0);industrial_pipe_window.popup_centered()

func _preview_industrial_pipe()->void:
	grid.object_preview.clear()
	var points:Array[Vector2i]=preload("res://industrial_machine_builder.gd").footprint(selector,int(industrial_machine_count.value),int(industrial_machine_gap.value),int(industrial_machine_lead.value)) if industrial_pipe_kind.selected==2 else preload("res://industrial_pipe_builder.gd").footprint(selector,industrial_pipe_kind.selected,int(industrial_pipe_length.value))
	for p in points:grid.object_preview[p]=true
	grid.queue_redraw()

func _apply_industrial_pipe()->void:
	var built:=_attempt_construction(func(draft:Dictionary):
		if industrial_pipe_kind.selected==2:return preload("res://industrial_machine_builder.gd").apply(draft,source,industrial_pipe_donor,selector,int(industrial_machine_count.value),int(industrial_machine_gap.value),int(industrial_machine_lead.value))
		return preload("res://industrial_pipe_builder.gd").apply(draft,source,industrial_pipe_donor,selector,industrial_pipe_kind.selected,int(industrial_pipe_length.value)))
	if not built.ok:industrial_pipe_hint.text=built.error;return
	_accept_blank(built);grid.object_preview.clear();grid.queue_redraw()
	status.text="%d solid pipe cells and %d native side faces. One undo."%[built.cells,built.faces]
	industrial_pipe_window.hide()

func _show_machinery_block()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	var art:=_selected_asset()
	if art.get("kind","")!="ground_material" or smart_ground==null:status.text="Choose a verified native Pattern swatch.";return
	machinery_block_donor=asset_source;machinery_block_family=int(art.family)
	machinery_block_style=preload("res://machinery_block_source.gd").learn(smart_ground,machinery_block_family)
	if not machinery_block_style.ok:status.text=machinery_block_style.error;return
	if machinery_block_window==null:
		machinery_block_window=Window.new();machinery_block_window.title="Native patterned machinery block";machinery_block_window.size=Vector2i(620,330);add_child(machinery_block_window)
		machinery_block_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();machinery_block_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);machinery_block_window.add_child(box)
		machinery_block_hint=Label.new();machinery_block_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(machinery_block_hint)
		var form:=GridContainer.new();form.columns=2;box.add_child(form)
		for name in ["Core width (cells)","Core depth (cells)"]:
			var label:=Label.new();label.text=name;form.add_child(label)
			var opt:=OptionButton.new();form.add_child(opt)
			if name.begins_with("Core width"):machinery_block_width=opt
			else:machinery_block_depth=opt
		machinery_block_replace=CheckButton.new();machinery_block_replace.text="Replace ordinary open ground within footprint";box.add_child(machinery_block_replace)
		machinery_block_stack=CheckButton.new();machinery_block_stack.text="Stack a tier on matching solid patterned block";box.add_child(machinery_block_stack)
		machinery_block_stack.toggled.connect(func(on):
			machinery_block_replace.disabled=on
			if on:machinery_block_replace.button_pressed=false)
		var preview:=Button.new();preview.text="Preview solid block and level margin";box.add_child(preview);preview.pressed.connect(_preview_machinery_block)
		var build:=Button.new();build.text="Build native machinery block";box.add_child(build);build.pressed.connect(_apply_machinery_block)
		var repair:=Button.new();repair.text="Complete reverse sides of existing block";box.add_child(repair);repair.pressed.connect(_repair_machinery_block)
	for pair in [[machinery_block_width,machinery_block_style.widths,12],[machinery_block_depth,machinery_block_style.depths,8]]:
		var opt:OptionButton=pair[0];opt.clear()
		for value:int in pair[1]:
			opt.add_item(str(value));opt.set_item_metadata(opt.item_count-1,value)
			if int(value)==int(pair[2]):opt.select(opt.item_count-1)
	machinery_block_replace.button_pressed=false;machinery_block_stack.button_pressed=false;machinery_block_stack.disabled=int(machinery_block_style.stack_witnesses)<2
	machinery_block_hint.text="AREA%03d | %d native blocks | %d-unit solid rise. Choose the first interior cell. Border and one-cell margin must fit. Optional stack snaps to the lower floor's complete phase. All four sides are completed. For an existing block, select its first interior cell and dimensions, then Complete reverse sides."%[machinery_block_donor.area,machinery_block_style.components,machinery_block_style.rise]
	tool_selector.select(0);_set_canvas_tool(0);machinery_block_window.popup_centered()

func _machinery_block_result()->Dictionary:
	var w:int=machinery_block_width.get_item_metadata(machinery_block_width.selected);var h:int=machinery_block_depth.get_item_metadata(machinery_block_depth.selected)
	return preload("res://machinery_block_builder.gd").apply(document,source,machinery_block_donor,selector,Vector2i(w,h),machinery_block_family,machinery_block_replace.button_pressed,machinery_block_stack.button_pressed)

func _preview_machinery_block()->void:
	grid.object_preview.clear()
	var result:=_machinery_block_result()
	if not result.ok:machinery_block_hint.text=result.error;grid.queue_redraw();return
	for p in result.plan.parts:grid.object_preview[p]=true
	grid.queue_redraw();machinery_block_hint.text="%d solid cells, %d positive + %d reverse fascia faces; elevation %d to %d. No changes made."%[result.solid_cells,result.faces,result.reverse_faces,result.base,result.top]

func _apply_machinery_block()->void:
	var result:=_machinery_block_result()
	if not result.ok:machinery_block_hint.text=result.error;return
	_accept_blank(result);grid.object_preview.clear();grid.queue_redraw()
	status.text="%d solid machinery cells at height %d, %d complete fascia faces. One undo."%[result.solid_cells,result.top,result.faces+result.reverse_faces]
	machinery_block_window.hide()


func _repair_machinery_block()->void:
	grid.object_preview.clear()
	var w:int=machinery_block_width.get_item_metadata(machinery_block_width.selected);var h:int=machinery_block_depth.get_item_metadata(machinery_block_depth.selected)
	var result:Dictionary=preload("res://machinery_block_builder.gd").repair(document,source,machinery_block_donor,selector,Vector2i(w,h),machinery_block_family)
	if not result.ok:machinery_block_hint.text=result.error;grid.queue_redraw();return
	if result.added>0:_accept_blank(result)
	status.text="%d reverse fascia faces, %d added; original machine terrain preserved."%[result.reverse_faces,result.added]
	grid.queue_redraw();machinery_block_window.hide()

func _show_pattern_inset()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	var art:=_selected_asset()
	if art.get("kind","")!="ground_material" or smart_ground==null:status.text="Choose a native Pattern terrain swatch.";return
	pattern_inset_donor=asset_source;pattern_inset_family=int(art.family)
	pattern_inset_rows=smart_ground.native_detail.learn(smart_ground,pattern_inset_family).get("manual_insets",[])
	if pattern_inset_rows.is_empty():status.text="This source pattern has no qualified complete floor inset.";return
	if pattern_inset_window==null:
		pattern_inset_window=Window.new();pattern_inset_window.title="Native patterned floor inset";pattern_inset_window.size=Vector2i(570,280);add_child(pattern_inset_window)
		pattern_inset_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();pattern_inset_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);pattern_inset_window.add_child(box)
		pattern_inset_hint=Label.new();pattern_inset_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(pattern_inset_hint)
		pattern_inset_list=OptionButton.new();box.add_child(pattern_inset_list)
		var preview:=Button.new();preview.text="Preview phase-aligned inset";box.add_child(preview);preview.pressed.connect(_preview_pattern_inset)
		var build:=Button.new();build.text="Stamp complete inset";box.add_child(build);build.pressed.connect(func():_apply_pattern_inset(false))
		var erase:=Button.new();erase.text="Remove complete inset and restore pattern";box.add_child(erase);erase.pressed.connect(func():_apply_pattern_inset(true))
	pattern_inset_list.clear()
	for m:Dictionary in pattern_inset_rows:
		var texture:Texture2D=preload("res://pattern_inset_source.gd").preview(smart_ground,m)
		pattern_inset_list.add_icon_item(texture,"%s | %d native witnesses"%[m.name,m.witnesses])
	pattern_inset_list.select(0)
	pattern_inset_hint.text="Select the desired north-west floor position. The tool snaps to its native two-by-two floor phase. Leave a one-cell matching ring. Select any stamped piece to remove the full inset. No native gameplay trigger is imported."
	tool_selector.select(0);_set_canvas_tool(0);pattern_inset_window.popup_centered()

func _pattern_inset_result(erase:bool)->Dictionary:
	return preload("res://pattern_inset_builder.gd").apply(document,source,pattern_inset_donor,selector,pattern_inset_family,pattern_inset_list.selected,erase)

func _preview_pattern_inset()->void:
	grid.object_preview.clear()
	var result:=_pattern_inset_result(false)
	if not result.ok:pattern_inset_hint.text=result.error;grid.queue_redraw();return
	for p in result.cells:grid.object_preview[p]=true
	grid.queue_redraw();pattern_inset_hint.text="%d phase-aligned floor tiles. Preview does not change geometry, collision, or the document."%result.cells.size()

func _apply_pattern_inset(erase:bool)->void:
	var result:=_attempt_construction(func(draft:Dictionary):return preload("res://pattern_inset_builder.gd").apply(draft,source,pattern_inset_donor,selector,pattern_inset_family,pattern_inset_list.selected,erase))
	if not result.ok:pattern_inset_hint.text=result.error;return
	_accept_blank(result);grid.object_preview.clear();grid.queue_redraw()
	status.text="Native complete inset removed; exact pattern restored." if erase else "Native complete inset placed; floor geometry and collision preserved."
	pattern_inset_window.hide()


func _show_pattern_border()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	var art:=_selected_asset()
	if art.get("kind","")!="ground_material" or smart_ground==null:status.text="Choose a verified Pattern swatch in Terrain autotiles.";return
	pattern_border_donor=asset_source;pattern_border_family=int(art.family)
	pattern_border_style=preload("res://pattern_border_source.gd").learn(smart_ground,pattern_border_family)
	if not pattern_border_style.ok:status.text=pattern_border_style.error;return
	if pattern_border_window==null:
		pattern_border_window=Window.new();pattern_border_window.title="Native patterned floor and border";pattern_border_window.size=Vector2i(610,340);add_child(pattern_border_window)
		pattern_border_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();pattern_border_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);pattern_border_window.add_child(box)
		pattern_border_hint=Label.new();pattern_border_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(pattern_border_hint)
		var form:=GridContainer.new();form.columns=2;box.add_child(form)
		for field_name in ["Interior width (cells)","Interior height (cells)"]:
			var label:=Label.new();label.text=field_name;form.add_child(label)
			var spin:=SpinBox.new();spin.min_value=4;spin.max_value=48;spin.step=2;spin.value=12 if field_name.begins_with("Interior width") else 8;form.add_child(spin)
			if field_name.begins_with("Interior width"):pattern_border_width=spin
			else:pattern_border_height=spin
		var threshold_label:=Label.new();threshold_label.text="Optional native threshold art";form.add_child(threshold_label)
		pattern_border_threshold=OptionButton.new();form.add_child(pattern_border_threshold)
		pattern_border_replace=CheckButton.new();pattern_border_replace.text="Replace ordinary level ground within footprint";box.add_child(pattern_border_replace)
		var preview:=Button.new();preview.text="Preview floor and border";box.add_child(preview);preview.pressed.connect(_preview_pattern_border)
		var build:=Button.new();build.text="Build patterned floor at selected cell";box.add_child(build);build.pressed.connect(_apply_pattern_border)
	pattern_border_threshold.clear();pattern_border_threshold.add_item("None");pattern_border_threshold.set_item_metadata(0,"")
	for side:String in ["N","E","S","W"]:
		if not pattern_border_style.thresholds.has(side):continue
		var label:String={"N":"North","E":"East","S":"South","W":"West"}[side]
		pattern_border_threshold.add_item(label+" (visual only)");pattern_border_threshold.set_item_metadata(pattern_border_threshold.item_count-1,side)
	pattern_border_threshold.select(0);pattern_border_replace.button_pressed=false
	pattern_border_hint.text="AREA%03d | %d independently observed native rooms. Select the first interior tile (north-west); one extra tile of trim surrounds it. Even dimensions, level ground or empty space. Threshold art does not create a travel link or walls."%[pattern_border_donor.area,pattern_border_style.components.size()]
	tool_selector.select(0);_set_canvas_tool(0);pattern_border_window.popup_centered()

func _pattern_border_result()->Dictionary:
	return preload("res://pattern_border_builder.gd").apply(document,source,pattern_border_donor,selector,Vector2i(int(pattern_border_width.value),int(pattern_border_height.value)),pattern_border_family,str(pattern_border_threshold.get_item_metadata(pattern_border_threshold.selected)),pattern_border_replace.button_pressed)

func _preview_pattern_border()->void:
	grid.object_preview.clear()
	var result:=_pattern_border_result()
	if not result.ok:pattern_border_hint.text=result.error;grid.queue_redraw();return
	for p in result.plan.cells:grid.object_preview[p]=true
	grid.queue_redraw();pattern_border_hint.text="%d open floor tiles, including %d matching native border cells and %d visual threshold cells. No changes made yet."%[result.cells,result.border_cells,result.threshold_cells]

func _apply_pattern_border()->void:
	var result:=_pattern_border_result()
	if not result.ok:pattern_border_hint.text=result.error;return
	_accept_blank(result);grid.object_preview.clear();grid.queue_redraw()
	status.text="%d patterned floor and border tiles, %d threshold cells. Geometry preserved; one undo."%[result.cells,result.threshold_cells]
	pattern_border_window.hide()


func _show_recessed_band()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	var art:=_selected_asset()
	if art.get("kind","")!="ground_material" or smart_ground==null:status.text="Choose the native recessed floor swatch in Terrain autotiles.";return
	band_donor=asset_source;band_family=int(art.family)
	band_style=preload("res://recessed_band_source.gd").learn(smart_ground,band_family)
	if not band_style.ok:status.text=band_style.error;return
	if band_window==null:
		band_window=Window.new();band_window.title="Recessed native floor band";band_window.size=Vector2i(610,300);add_child(band_window)
		band_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();band_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);band_window.add_child(box)
		band_hint=Label.new();band_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(band_hint)
		var form:=GridContainer.new();form.columns=2;box.add_child(form)
		var label:=Label.new();label.text="Core length (cells)";form.add_child(label)
		band_length=SpinBox.new();band_length.min_value=4;band_length.max_value=48;band_length.value=12;form.add_child(band_length)
		var preview:=Button.new();preview.text="Preview recessed band and margin";box.add_child(preview);preview.pressed.connect(_preview_recessed_band)
		var build:=Button.new();build.text="Build recessed floor at selected cell";box.add_child(build);build.pressed.connect(_apply_recessed_band)
	band_hint.text="AREA%03d | %d native floor courses | %d-unit recess. Choose the top-left trim cell on level painted ground. Adjustable horizontal length, original row art and retaining edges. Native access gates or ramps are not generated."%[band_donor.area,band_style.native_rows,band_style.depth]
	tool_selector.select(0);_set_canvas_tool(0);band_window.popup_centered()

func _preview_recessed_band()->void:
	grid.object_preview.clear()
	var plan:=preload("res://recessed_band_builder.gd").footprint(selector,int(band_length.value),band_style)
	if not plan.ok:band_hint.text=plan.error;grid.queue_redraw();return
	for p in plan.all:grid.object_preview[p]=true
	grid.queue_redraw();band_hint.text="%d recessed floor cells including native side trim, with a one-cell level margin. Preview does not modify the map."%plan.cells.size()

func _apply_recessed_band()->void:
	var result:=_attempt_construction(func(draft:Dictionary):return preload("res://recessed_band_builder.gd").apply(draft,source,band_donor,selector,int(band_length.value),band_family))
	if not result.ok:band_hint.text=result.error;return
	_accept_blank(result);grid.object_preview.clear();grid.queue_redraw()
	status.text="%d recessed native floor cells, %d source retaining walls, depth %d. One undo."%[result.cells,result.walls,result.land-result.bed]
	band_window.hide()


func _show_pool()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	pool_donor=asset_source
	var style:=preload("res://pool_source.gd").learn(pool_donor)
	if not style.ok:status.text=style.error;return
	if pool_window==null:
		pool_window=Window.new();pool_window.title="Native stone pool / basin builder";pool_window.size=Vector2i(560,350);add_child(pool_window)
		pool_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();pool_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);pool_window.add_child(box)
		pool_hint=Label.new();pool_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(pool_hint)
		var form:=GridContainer.new();form.columns=2;box.add_child(form)
		for row in [["width","Water width",2,16,8],["height","Water depth (cells)",2,16,6],["neck","Narrow north section (0=rectangle)",0,14,0],["inset","Narrow section inset per side",0,6,0]]:
			var label:=Label.new();label.text=row[1];form.add_child(label)
			var spin:=SpinBox.new();spin.min_value=row[2];spin.max_value=row[3];spin.step=2;spin.value=row[4];form.add_child(spin);pool_fields[row[0]]=spin
		var preview:=Button.new();preview.text="Preview basin and complete stone rim";box.add_child(preview);preview.pressed.connect(_preview_pool)
		var build:=Button.new();build.text="Build pool at selected cell";box.add_child(build);build.pressed.connect(_apply_pool)
	pool_hint.text="AREA%03d: %d observed animated planes, bed %d below plaza, stone rim %d above. Select top-left inside the widest water section. Use level open painted ground; water and rim are blocked for editor-only preview."%[pool_donor.area,style.observations,style.depth,style.rim_rise]
	tool_selector.select(0);_set_canvas_tool(0);pool_window.popup_centered()

func _pool_shape()->Dictionary:
	var shape:Dictionary={}
	for key in pool_fields:shape[key]=int(pool_fields[key].value)
	return shape

func _preview_pool()->void:
	grid.object_preview.clear()
	var plan:=preload("res://pool_builder.gd").footprint(selector,_pool_shape())
	if not plan.ok:pool_hint.text=plan.error;grid.queue_redraw();return
	for p in plan.wet:grid.object_preview[p]=true
	for p in plan.rim:grid.object_preview[p]=true
	grid.queue_redraw();pool_hint.text="%d water cells, %d rim cells, %d source-qualified planes. Select Build to apply."%[plan.wet.size(),plan.rim.size(),plan.planes.size()]

func _apply_pool()->void:
	var built:=preload("res://pool_builder.gd").apply(document,source,pool_donor,selector,_pool_shape())
	if not built.ok:pool_hint.text=built.error;return
	_accept_blank(built);grid.object_preview.clear();grid.queue_redraw()
	status.text="%d recessed pool cells, %d stone rim cells, %d animated planes and %d source-profile walls. One undo."%[built.cells,built.rim_cells,built.planes,built.walls]
	pool_window.hide()

func _show_water()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	var art:=_selected_asset()
	if art.get("kind","")!="ground_material":status.text="Select the native ground swatch painted around the intended water channel.";return
	water_donor=asset_source;water_family=int(art.family)
	var style:=preload("res://water_source.gd").learn(water_donor)
	if not style.ok:status.text=style.error;return
	if water_window==null:
		water_window=Window.new();water_window.title="Native water channel / shoreline builder";water_window.size=Vector2i(580,280);add_child(water_window)
		water_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();water_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);water_window.add_child(box)
		water_hint=Label.new();water_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(water_hint)
		water_path=LineEdit.new();water_path.placeholder_text="x,y; x,y; ... channel centerline";box.add_child(water_path)
		water_capture=CheckButton.new();water_capture.text="Click map cells to draw channel centerline";box.add_child(water_capture)
		var line:=HBoxContainer.new();box.add_child(line)
		var label:=Label.new();label.text="Water radius (cells)";line.add_child(label)
		water_radius=SpinBox.new();water_radius.min_value=1;water_radius.max_value=4;water_radius.value=2;line.add_child(water_radius)
		var reset:=Button.new();reset.text="Clear path";line.add_child(reset);reset.pressed.connect(func():water_path.text="";grid.object_preview.clear();grid.queue_redraw())
		var preview:=Button.new();preview.text="Preview water footprint";box.add_child(preview);preview.pressed.connect(_preview_water)
		var build:=Button.new();build.text="Carve channel and banks";box.add_child(build);build.pressed.connect(_apply_water)
	water_capture.button_pressed=false
	water_hint.text="AREA%03d: %d original animated water planes; depth %d, bank rise %d. Draw straight or diagonal centerline on level painted related ground. Water and banks are blocked in this editor preview."%[water_donor.area,style.observations,style.depth,style.bank_rise]
	tool_selector.select(0);_set_canvas_tool(0);water_window.popup_centered()

func _water_add_point()->void:
	if selector.x<1:return
	var entry:="%d,%d"%[selector.x,selector.y]
	if not water_path.text.is_empty() and water_path.text.split(";")[-1].strip_edges()==entry:return
	water_path.text+=("; " if not water_path.text.is_empty() else "")+entry

func _preview_water()->void:
	grid.object_preview.clear()
	var route:=preload("res://fence_builder.gd").parse_path(water_path.text)
	if not route.ok:water_hint.text=route.error;grid.queue_redraw();return
	var result:=preload("res://water_builder.gd").footprint(route.points,int(water_radius.value))
	if not result.ok:water_hint.text=result.error;grid.queue_redraw();return
	var dims:=Codec.Blank.dimensions(document,source)
	for p:Vector2i in result.wet:
		if p.x>=1 and p.y>=1 and p.x<dims.x-1 and p.y<dims.y-1:grid.object_preview[p]=true
	grid.queue_redraw();water_hint.text="%d proposed water cells and %d sloped bank cells. Build validates terrain and protected footprints."%[result.wet.size(),result.bank.size()]

func _apply_water()->void:
	var route:=preload("res://fence_builder.gd").parse_path(water_path.text)
	if not route.ok:water_hint.text=route.error;return
	var result:=_attempt_construction(func(draft:Dictionary):return preload("res://water_builder.gd").apply(draft,source,water_donor,water_family,route.points,int(water_radius.value)))
	if not result.ok:water_hint.text=result.error;return
	_accept_blank(result);grid.object_preview.clear();grid.queue_redraw()
	status.text="%d water cells, %d bank cells, %d native animated planes. Banks: %d exact steep, %d approximate, %d unsupported. One undo."%[result.cells,result.banks,result.planes,result.bank_exact,result.bank_approximate,result.bank_missing]
	water_window.hide()

func _show_layered_bridge()->void:
	_show_bridge(true)

func _show_bridge(layered:bool=false)->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	var builder:=preload("res://bridge_builder.gd")
	bridge_donor=asset_source;bridge_style=preload("res://layered_bridge_builder.gd").learn(bridge_donor) if layered else builder.learn(bridge_donor)
	if not bridge_style.ok:status.text=bridge_style.error;return
	if bridge_window==null:
		bridge_window=Window.new();bridge_window.title="Native bridge span builder";bridge_window.size=Vector2i(540,290);add_child(bridge_window)
		bridge_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();bridge_window.hide())
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);bridge_window.add_child(box)
		bridge_hint=Label.new();bridge_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(bridge_hint)
		var line:=HBoxContainer.new();box.add_child(line)
		bridge_length_label=Label.new();bridge_length_label.text="Span length (cells)";line.add_child(bridge_length_label)
		bridge_length=SpinBox.new();bridge_length.min_value=2;bridge_length.max_value=24;bridge_length.value=8;line.add_child(bridge_length)
		var form_line:=HBoxContainer.new();box.add_child(form_line)
		bridge_kind=OptionButton.new();bridge_kind.add_item("Straight span");bridge_kind.add_item("North-east elbow");bridge_kind.add_item("Graded east approach");form_line.add_child(bridge_kind)
		bridge_facing=OptionButton.new()
		for angle in ["0 deg","90 deg","180 deg","270 deg"]:bridge_facing.add_item(angle)
		form_line.add_child(bridge_facing)
		bridge_kind.item_selected.connect(func(_index):_bridge_form_changed())
		bridge_facing.item_selected.connect(func(_index):_preview_bridge())
		var dock_line:=HBoxContainer.new();box.add_child(dock_line)
		var dock_label:=Label.new();dock_label.text="Optional dock underlay: depth";dock_line.add_child(dock_label)
		bridge_dock_depth=SpinBox.new();bridge_dock_depth.max_value=8;dock_line.add_child(bridge_dock_depth)
		var margin_label:=Label.new();margin_label.text="Side margin";dock_line.add_child(margin_label)
		bridge_dock_margin=SpinBox.new();bridge_dock_margin.max_value=4;dock_line.add_child(bridge_dock_margin)
		var preview:=Button.new();preview.text="Preview span";box.add_child(preview);preview.pressed.connect(_preview_bridge)
		var build:=Button.new();build.text="Build bridge between landings";box.add_child(build);build.pressed.connect(_apply_bridge)
	bridge_window.title="Native secondary-height bridge / duct" if layered else "Native bridge span builder"
	bridge_elbow=preload("res://industrial_elbow_source.gd").learn(bridge_donor) if bridge_style.get("industrial",false) else {}
	bridge_kind.visible=bridge_elbow.get("ok",false);bridge_kind.set_item_disabled(2,not preload("res://industrial_ramp_builder.gd").learn(bridge_donor).get("ok",false) if bridge_kind.visible else true);bridge_kind.select(0);bridge_facing.visible=false;bridge_facing.select(0)
	bridge_length_label.text="Span length (cells)"
	bridge_dock_depth.editable=not layered;bridge_dock_margin.editable=not layered
	bridge_length.min_value=1 if layered else 2
	bridge_length.max_value=mini(32,128/(int(bridge_style.width)+1)) if layered else mini(24,128/int(bridge_style.width))
	if layered:
		bridge_hint.text="AREA%03d: %d repeated %s bays, %d-unit secondary height. Select the first lower-ground cell. The open ground remains below the source-textured deck; upper-level traversal requires separate runtime qualification."%[bridge_style.area,bridge_style.observations,"industrial" if bridge_style.get("industrial",false) else "timber",bridge_style.rise]
		bridge_window.popup_centered();return
	bridge_hint.text="AREA%03d style: %d surveyed source rows; width %d, rise %d, axis %s. Pick the first low water cell at the left/north edge. Prepare two level raised landings with open center cells."%[bridge_style.area,bridge_style.observations,bridge_style.width,bridge_style.rise,"Y" if bridge_style.forward.y else "X"]
	bridge_window.popup_centered()

func _bridge_form_changed()->void:
	var elbow:bool=bridge_kind.visible and bridge_kind.selected==1
	var approach:bool=bridge_kind.visible and bridge_kind.selected==2
	bridge_facing.visible=elbow
	bridge_length_label.text="Grade courses (6 units)" if approach else ("Straight lead cells" if elbow else "Span length (cells)")
	bridge_length.min_value=0 if elbow else 1
	bridge_length.max_value=5 if approach else (26 if elbow else mini(32,128/(int(bridge_style.width)+1)))
	if approach:bridge_length.value=3
	if elbow:bridge_hint.text="Native north-east duct elbow with an adjustable straight lead. Choose rotation; the preview marks the actual L-shaped secondary floor. Select the first lower-ground cell."
	elif approach:bridge_hint.text="Native graded east approach. Select the first cell east of the three-lane upper duct outlet. Each six-unit course has native fitted fascia; upper traversal remains unqualified."
	else:bridge_hint.text="Straight native industrial span. Select the first lower-ground cell; upper traversal remains unqualified."
	_preview_bridge()

func _preview_bridge()->void:
	var builder:=preload("res://bridge_builder.gd")
	var dims:=Codec.Blank.dimensions(document,source);grid.object_preview.clear()
	var cells:Array[Vector2i]=preload("res://industrial_ramp_builder.gd").footprint(selector,int(bridge_length.value)) if bridge_kind.visible and bridge_kind.selected==2 else (preload("res://industrial_elbow_builder.gd").footprint(selector,int(bridge_length.value),bridge_facing.selected) if bridge_kind.visible and bridge_kind.selected==1 else builder.footprint(selector,bridge_style,int(bridge_length.value)))
	for p:Vector2i in cells:
		if p.x>=1 and p.y>=1 and p.x<dims.x-1 and p.y<dims.y-1:grid.object_preview[p]=true
	grid.queue_redraw()

func _apply_bridge()->void:
	if bridge_kind.visible and bridge_kind.selected==2:
		var approach:=_attempt_construction(func(draft:Dictionary):return preload("res://industrial_ramp_builder.gd").apply(draft,source,bridge_donor,selector,int(bridge_length.value)))
		if not approach.ok:bridge_hint.text=approach.error;return
		_accept_blank(approach);grid.object_preview.clear();grid.queue_redraw();bridge_window.hide()
		status.text="%d industrial approach cells, height %d to %d."%[approach.cells,approach.top,approach.bottom];return
	if bridge_style.get("layered",false):
		var span:=_attempt_construction(func(draft:Dictionary):return preload("res://industrial_elbow_builder.gd").apply(draft,source,selector,bridge_donor,int(bridge_length.value),bridge_facing.selected) if bridge_kind.visible and bridge_kind.selected==1 else preload("res://layered_bridge_builder.gd").apply(draft,source,selector,bridge_donor,int(bridge_length.value)))
		if not span.ok:bridge_hint.text=span.error;return
		_accept_blank(span);grid.object_preview.clear();grid.queue_redraw();bridge_window.hide()
		status.text="%d secondary-height cells and %d deck/support faces. Lower collision preserved; upper traversal remains unqualified."%[span.cells,span.faces]
		return
	var result:=_attempt_construction(func(draft:Dictionary):return preload("res://bridge_builder.gd").apply(draft,source,selector,bridge_donor,int(bridge_length.value),int(bridge_dock_depth.value),int(bridge_dock_margin.value)))
	if not result.ok:bridge_hint.text=result.error;return
	_accept_blank(result)
	grid.object_preview.clear();grid.queue_redraw()
	status.text="%d deck cells, %d terrain-following rails, %d water underlay faces. One undo."%[result.cells,result.rails,result.underlay]
	bridge_window.hide()

func _show_stairs()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:status.text="Open an authored custom AREA200 draft first.";return
	if stair_window==null:
		stair_window=Window.new();stair_window.title="Native terrain stairs / terraced courtyard";stair_window.size=Vector2i(620,590);add_child(stair_window)
		stair_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();stair_window.hide())
		stair_designer=preload("res://stair_designer.gd").new();stair_designer.selected_swatch=_construction_selected_swatch;stair_window.add_child(stair_designer)
		stair_designer.preview_requested.connect(func(config):
			grid.object_preview.clear()
			var dims:=Codec.Blank.dimensions(document,source)
			for p:Vector2i in preload("res://stair_builder.gd").footprint(selector,config):
				if p.x>=1 and p.y>=1 and p.x<dims.x-1 and p.y<dims.y-1:grid.object_preview[p]=true
			grid.queue_redraw();stair_designer.status.text="Footprint preview on map. Check orientation and select Build."
		)
		stair_designer.apply_requested.connect(func(config,materials):
			var built:=preload("res://stair_builder.gd").apply(document,source,selector,config,materials)
			if not built.ok:stair_designer.status.text=built.error;return
			_accept_blank(built);grid.object_preview.clear();grid.queue_redraw()
			status.text="%d native terrain cells authored, rise %d, %d automatic wall edges. One undo."%[built.cells,built.rise,built.edges]
			if int(config.get("flight_count",1))>1:status.text+=" %d exact native wall profiles; %d selected-art fallbacks."%[built.exact_edges,built.fallback_edges]
			stair_window.hide()
		)
	stair_designer.fields.base_height.value=0
	if selector.x>=1:
		var c:=Codec.cell(grid.source,selector.x,selector.y)
		if c.ok:stair_designer.fields.base_height.value=c.corners.min()
	stair_window.popup_centered()

func _show_construction()->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7:
		status.text="Open a blank custom AREA200 draft first.";return
	if construction_window==null:
		construction_window=Window.new();construction_window.title="Original architecture / construction designer"
		construction_window.size=Vector2i(850,740);add_child(construction_window)
		construction_window.close_requested.connect(func():grid.object_preview.clear();grid.queue_redraw();construction_window.hide())
		construction_designer=preload("res://construction_designer.gd").new()
		construction_designer.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
		construction_designer.selected_swatch=_construction_selected_swatch
		construction_designer.place_requested.connect(func(template):
			var prior:=document.duplicate(true)
			_place_composite(template)
			if document!=prior:construction_window.hide()
			else:
				construction_designer.status.text=status.text
				if "Level the construction footprint" in status.text:construction_designer.status.text+=" Use Preview leveled foundation, then Level ground & place."
		)
		construction_designer.foundation_requested.connect(_foundation_construction)
		construction_designer.template_saved.connect(_composite_saved)
		construction_window.add_child(construction_designer)
	construction_designer.media=media_root
	construction_designer.folder=preferences.default_library()
	construction_designer.style_folder=preferences.style_library()
	construction_designer.refresh_styles()
	construction_window.popup_centered()

func _foundation_construction(template:Dictionary,automatic:bool,level:int,apply:bool,landing:Array[Vector2i]=[])->void:
	grid.object_preview.clear()
	var result:=preload("res://construction_foundation.gd").plan(document,source,template,selector,automatic,level,landing)
	if not result.ok:
		construction_designer.status.text=result.error;status.text=result.error;grid.queue_redraw();return
	if not apply:
		for p in result.changed:grid.object_preview[p]=Color(0.94,0.71,0.18,0.52)
		for p in result.foundation:grid.object_preview[p]=Color(0.2,0.9,0.38,0.56)
		for p in result.landing:grid.object_preview[p]=Color(0.28,0.62,1.0,0.65)
		grid.queue_redraw()
		construction_designer.status.text="Level %d: %d foundation cells, %d changed ground cells (%d feathered). Green foundation, amber graded surroundings%s."%[result.level,result.foundation.size(),result.changed.size(),result.feathered,", blue level entrance landing" if not result.landing.is_empty() else ""]
		status.text=construction_designer.status.text
		return
	undo_stack.append(_history_state());redo_stack.clear();document=result.document;dirty=true
	construction_window.hide();_show_map()
	status.text="Construction placed at signed level %d; %d terrain cells graded (%d feathered). One undo."%[result.level,result.changed.size(),result.feathered]

func _apply_palette_wall(side:int)->void:
	var ref:=_selected_asset()
	if ref.get("category",0)!=2 or not asset_source.get("ok",false):
		status.text="Choose a Wall links swatch in the asset palette.";return
	wall_pick={"source":asset_source,"offset":int(ref.offset)};wall_side=side
	_paint_selected_wall()

func _show_composite()->void:
	if media_root.is_empty():
		status.text="Load original media first."
		return
	var chosen:=_selected_asset()
	if chosen.get("kind","")=="native_fixture":_show_moving_fixtures(chosen);return
	if composite==null:
		composite=Window.new()
		composite.title="Composite object builder (reference-only templates)"
		composite.size=Vector2i(860,640)
		composite.close_requested.connect(func():composite.hide())
		add_child(composite)
		composite_builder=preload("res://composite_builder.gd").new()
		composite_builder.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
		composite_builder.place_requested.connect(_place_composite)
		composite_builder.template_saved.connect(_composite_saved)
		composite_builder.template_opened.connect(_composite_opened)
		composite_builder.default_folder=preferences.default_library()
		composite.add_child(composite_builder)
	composite_builder.media=media_root
	var selected:=asset_list.get_selected_items()
	if not selected.is_empty():
		var ref:Dictionary=asset_list.get_item_metadata(selected[0])
		if ref.get("kind","")=="composite":
			if ref.get("generated",false):composite_builder.load_catalog(ref.template)
			elif composite_builder.path!=ref.path:composite_builder._load(ref.path)
		elif ref.get("kind","")!="ground_material":composite_builder.select_fragment(asset_source,ref)
	composite.popup_centered()

func _place_composite(template:Dictionary)->void:
	if selector.x<0:
		status.text="Select an interior map cell first."
		if composite_builder!=null and composite.visible:composite_builder.status.text=status.text
		return
	var result:=Codec.place_composite(document,source,template,selector.x,selector.y)
	if int(document.get("target_area",-1))==200:
		var reason:=""
		if not result.ok:
			reason=result.error
			var free:=document.duplicate(true);free.artistic_override=true
			result=Codec.place_composite(free,source,template,selector.x,selector.y)
		_accept_advisory(result,reason)
		if composite!=null:composite.hide()
		return
	if not result.ok:
		status.text=result.error
		if composite_builder!=null and composite.visible:composite_builder.status.text=result.error
		return
	undo_stack.append(_history_state())
	redo_stack.clear()
	document=result.document
	dirty=true
	if composite!=null:composite.hide()
	_show_map()
	status.text="Original 3D construction placed. Multiplayer qualification deferred." if template.has("authored_mesh") else "Whole native 3D composite placed. Private ONLINE playtest to validate." if template.has("native_mesh") else "Composite sheet placed as native vertical panels. Private ONLINE playtest to validate."

func _refresh_preview_flags()->void:
	var old:=preview_flag.get_selected_id()
	preview_flag.clear()
	var tags:Dictionary={}
	var bytes:PackedByteArray=grid.source.bundle
	for record:Dictionary in grid.scene.get("records",[]):
		if record.op not in [0,16,33,34,39]:continue
		var tag:=bytes.decode_u16(record.offset)
		if tag<0x4000:tags[tag&0x1fff]=true
	for sign:Dictionary in document.get("interactions",[]):
		var tag:=int(sign.get("condition",0x4001))
		if tag<0x4000:tags[tag&0x1fff]=true
	var parsed:Dictionary=grid.setup_parsed
	if parsed.get("ok",false):
		var rows:Array=parsed.rows.duplicate()
		if int(grid.setup_context.scenario)>=0:rows.append(int(grid.setup_context.scenario))
		for row in rows:
			if int(row)>=0 and int(row)<20:
				for bit in parsed.scene_bits:tags[(int(row)<<8)|int(bit)]=true
	for link:Dictionary in grid.source.get("program",{}).get("exits",[]):
		for choice:Dictionary in link.get("choices",[]):
			if not choice.fallback and int(choice.flag_row)<20 and int(choice.flag_bit)<64:tags[(int(choice.flag_row)<<8)|int(choice.flag_bit)]=true
	var keys:=tags.keys()
	keys.sort()
	for tag in keys:preview_flag.add_item("Flag %02X:%02X"%[tag>>8,tag&255],tag)
	preview_flag.disabled=keys.is_empty()
	if keys.is_empty():preview_flag.add_item("No scene flags")
	elif tags.has(old):preview_flag.select(keys.find(old))
	_sync_flag_toggle()

func _show_setup_preview()->void:
	var dialog:=ConfirmationDialog.new();dialog.title="Native setup preview (not a real save)"
	var box:=VBoxContainer.new();dialog.add_child(box)
	var note:=Label.new()
	note.text="Green: setup dispatch candidate. Gray: inactive. Orange: unknown.\nLater scripts can change actors. -1 means unspecified; scene flags not selected are clear."
	box.add_child(note)
	var inputs:Dictionary={}
	for entry in [["scenario","Scenario ID",19],["step","Scenario step",255],["cell","Entry cell type",255],["scenario_flag","Scenario flag bit 0",1],["leader","Leader ID",6]]:
		var spin:=SpinBox.new();spin.min_value=-1;spin.max_value=entry[2];spin.prefix=entry[1]+" ";spin.value=int(grid.setup_context.get(entry[0],-1))
		box.add_child(spin);inputs[entry[0]]=spin
	var searches:=LineEdit.new();searches.placeholder_text="Searched flag IDs, comma-separated"
	searches.text=",".join(grid.setup_context.get("searches",{}).keys().map(func(x):return str(x)))
	box.add_child(searches)
	var events:=LineEdit.new();events.placeholder_text="Event flag IDs, comma-separated"
	events.text=",".join(grid.setup_context.get("events",{}).keys().map(func(x):return str(x)))
	box.add_child(events)
	var clear_events:=CheckButton.new();clear_events.text="Unlisted event flags are clear";clear_events.button_pressed=bool(grid.setup_context.get("clear_events",false));box.add_child(clear_events)
	add_child(dialog)
	dialog.confirmed.connect(func():
		var search_bits:Dictionary={};var event_bits:Dictionary={}
		for pair in [[searches,search_bits],[events,event_bits]]:
			for bit in pair[0].text.split(",",false):
				var v:String=bit.strip_edges()
				if not v.is_valid_int() or int(v)<0 or int(v)>255:
					status.text="Preview flag IDs must be 0-255.";dialog.queue_free();return
				pair[1][int(v)]=true
		for key in inputs:grid.setup_context[key]=int(inputs[key].value)
		grid.setup_context.searches=search_bits;grid.setup_context.events=event_bits;grid.setup_context.clear_events=clear_events.button_pressed
		grid.show_spawn_candidates=true;grid.refresh_setup_preview();_refresh_preview_flags()
		if actor_dialog!=null and actor_dialog.visible:_reload_actors()
		if exit_dialog!=null and exit_dialog.visible:_reload_exits()
		status.text="Setup preview context updated without changing any save."
		dialog.queue_free())
	dialog.canceled.connect(dialog.queue_free);dialog.popup_centered()

func _sync_flag_toggle()->void:
	flag_sync=true
	preview_flag_active.disabled=preview_flag.disabled
	preview_flag_active.button_pressed=bool(grid.preview_flags.get(preview_flag.get_selected_id(),false)) if not preview_flag.disabled else false
	flag_sync=false

func _update_placements()->void:
	var current:=placements_list.selected
	placements_list.clear()
	var objects:Array=document.get("composites",[])
	for index in objects.size():
		var placement:Dictionary=objects[index]
		placements_list.add_item("%s (%d,%d)%s"%[placement.template.name,placement.x,placement.y," [conditional]" if int(placement.get("condition",0x4001))!=0x4001 else ""],index)
	placements_list.disabled=objects.is_empty()
	if objects.is_empty():placements_list.add_item("No placed composites")
	else:placements_list.select(clampi(current,0,objects.size()-1))

func _edit_placement_condition()->void:
	if placements_list.disabled:return
	var index:=placements_list.get_selected_id()
	var placement:Dictionary=document.composites[index]
	var tag:=int(placement.get("condition",0x4001))
	var dialog:=ConfirmationDialog.new()
	dialog.title="Native scene visibility"
	var panel:=VBoxContainer.new()
	dialog.add_child(panel)
	var hint:=Label.new()
	hint.text="Per-player visual condition; never changes collision or save flags."
	panel.add_child(hint)
	var options:=OptionButton.new()
	for name in ["Always visible","Never visible","When native flag is set","When native flag is clear"]:options.add_item(name)
	panel.add_child(options)
	options.select(0 if tag==0x4001 else (1 if tag==0x4000 else (2 if tag<0x2000 else 3)))
	var row:=SpinBox.new()
	row.max_value=19;row.prefix="Scenario row ";row.value=(tag>>8)&31 if tag<0x4000 else 0
	panel.add_child(row)
	var bit:=SpinBox.new()
	bit.max_value=63;bit.prefix="Flag bit ";bit.value=tag&255 if tag<0x4000 else 0
	panel.add_child(bit)
	add_child(dialog)
	dialog.confirmed.connect(func():
		var selected:=options.selected
		var value:=0x4001 if selected==0 else (0x4000 if selected==1 else ((int(row.value)<<8)|int(bit.value)|(0x2000 if selected==3 else 0)))
		var result:=Codec.set_composite_condition(document,source,index,value)
		if result.ok:
			undo_stack.append(_history_state());redo_stack.clear()
			document=result.document;dirty=true;_show_map()
			status.text="Visibility condition saved. Toggle the scene flag in the preview."
		else:status.text=result.error
		dialog.queue_free())
	dialog.canceled.connect(dialog.queue_free)
	dialog.popup_centered()

func _edit_placement(remove:bool)->void:
	if placements_list.disabled:return
	if not remove and selector.x<0:
		status.text="Select a destination cell."
		return
	var result:=Codec.edit_composite(document,source,placements_list.get_selected_id(),selector.x,selector.y,remove)
	if not result.ok:
		status.text=result.error
		return
	undo_stack.append(_history_state())
	redo_stack.clear()
	document=result.document
	dirty=true
	_show_map()
	status.text="Composite removed." if remove else "Composite moved."

# Reuse original command handlers; preserve context-only command restrictions.
func _command_menu(parent:HBoxContainer,label:String,entries:Array)->PopupMenu:
	var button:=MenuButton.new()
	button.text=label
	button.switch_on_hover=true
	parent.add_child(button)
	var popup:=button.get_popup()
	command_menus[label]=popup
	for entry in entries:
		if entry.is_empty():
			popup.add_separator()
			continue
		if entry[0]=="Highlight construction issues":popup.add_check_item(entry[0],popup.item_count)
		else:popup.add_item(entry[0],popup.item_count)
		popup.set_item_metadata(popup.item_count-1,entry[1])
	popup.id_pressed.connect(func(id:int):
		var index:=popup.get_item_index(id)
		if index<0 or popup.is_item_disabled(index):return
		var action:Callable=popup.get_item_metadata(index)
		action.call()
		if popup.get_item_text(index)=="Highlight construction issues":popup.set_item_checked(index,grid.show_construction_issues)
	)
	return popup

func _build_command_menus(parent:HBoxContainer)->void:
	_command_menu(parent,"File",[
		["New Blank",func():_guard(_new_blank)],["Open Override…",_choose_open],["Recent…",_show_recent],[],
		["Save",_save],["Save As…",_choose_save],[],
		["Media Folder…",_choose_media],["Disc Image…",_choose_image],["Mod stack…",_show_mod_stack],[],
		["Exit",func():_guard(func():playtest.stop();get_tree().quit())]
	])
	_command_menu(parent,"Edit",[
		["Undo",_undo],["Redo",_redo],[],["Copy region",_copy_region],["Cut region",_cut_region],["Paste region",_paste_region],["Move region",_move_region],["Cancel move",_cancel_region_move],["Delete region",_delete_region],[],["Construction prefabs",_show_prefabs]
	])
	_command_menu(parent,"View",[
		["Art / Height",func():grid.show_art=not grid.show_art;grid.queue_redraw()],
		["Top / Iso",func():grid.toggle_projection()],
		["Rotate Left",func():grid.rotate_view(-1)],["Rotate Right",func():grid.rotate_view(1)],
		["Fit map",func():grid.fit_map()],["Fit canvas",func():grid.fit_map(true)],[],
		["Spawn refs",func():_toggle_grid_layer("show_spawn_candidates")],
		["Collision",func():_toggle_grid_layer("show_collision")],
		["Zones",func():_toggle_grid_layer("show_zones")],
		["Flat masks",func():_toggle_grid_layer("show_flat_masks")],["Highlight construction issues",func():_toggle_grid_layer("show_construction_issues")],["Reset construction warnings",func():preferences.reset_construction_warnings()],[],
		["Original AREA reference…",_show_reference],["Visual difference",_show_visual_difference],["Native View…",_show_native_view]
	])
	var tool_entries:Array=[
		["Assets",_show_assets],["Terrain autotiles",func():_show_assets();asset_category.select(9);_filter_assets()],
		["Cross-AREA terrain blend.",_show_cross_blend],["Construction workbench.",_show_workbench],[]
	]
	tool_entries.append_array(Workbench.menu_entries(self))
	tool_entries.append_array([
		[],
		["Actors…",_show_actors],["Exits…",_show_exits],["Zones / BGM…",_show_zone_settings],["Signs…",_show_signs],[],
		["Corner relief…",_show_corner_relief],["Resize…",_show_resize],["Camera…",_show_camera],
		["Base height…",_show_base_height],["Terrace…",_show_terrace],["Apply reference wall",_paint_selected_wall],["Apply palette wall art (south)",func():_apply_palette_wall(1)],["Apply palette wall art (east)",func():_apply_palette_wall(2)],[],
		["Validate document",_validate_document],["Private ONLINE playtest…",_launch_playtest],["Stop private playtest",_stop_playtest]
	])
	_command_menu(parent,"Tools",tool_entries)
	_set_blank_commands_enabled(false)

func _set_blank_commands_enabled(enabled:bool)->void:
	var menu:PopupMenu=command_menus["Tools"]
	var custom_labels:=Workbench.custom_menu_labels()
	custom_labels.append_array(["Resize…","Camera…","Base height…","Apply palette wall art (south)","Apply palette wall art (east)"])
	for i in menu.item_count:
		if menu.get_item_text(i) in custom_labels:menu.set_item_disabled(i,not enabled)
	if workbench!=null and workbench_window.visible:_workbench_context()

func _toggle_grid_layer(property:String)->void:
	var enabled:bool=not bool(grid.get(property))
	grid.set(property,enabled)
	grid.queue_redraw()
	for child in layer_panel.get_children():
		if child is CheckButton and child.get_meta("grid_property","")==property:
			child.set_pressed_no_signal(enabled)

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
	save_map.current_file="AREA%03d.EMI" % (Codec.Blank.CUSTOM_SLOT if int(document.get("version",0))>=7 and int(document.target_area)==Codec.Blank.SLOT else int(document.target_area))
	save_map.popup_centered_ratio(0.8)

func _load_media(location:String)->void:
	var result:=Codec.check_media(location)
	if not result.ok:
		status.text=result.error
		return
	media_root=location
	_restore_cross_blend_preset()
	if is_instance_valid(cross_blend_window):cross_blend_window.hide()
	prefab_current_path="";prefab_current_modified=0;prefab_preview_key=""
	prefab_current={};prefab_oriented={}
	if grid.tool_mode==25:tool_selector.select(0);_set_canvas_tool(0)
	fixture_palette.reset(location)
	preferences.remember_media(location)
	asset_source={}
	asset_decoder=null
	asset_inventory.clear()
	composite_library.clear()
	native_composite_library.clear()
	native_mesh_library.clear()
	native_mesh_loaded=false
	smart_ground=null
	if DirAccess.dir_exists_absolute(location):open_media.current_dir=location
	else:open_image.current_dir=location.get_base_dir()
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
	_refresh_composite_library()
	_fit_media_after_layout(location)

func _fit_media_after_layout(location:String)->void:
	await get_tree().process_frame
	await get_tree().process_frame
	if media_root==location and not source.is_empty():grid.fit_map()

func _select_area(index:int)->void:
	_guard(func():_open_area(int(areas.get_item_metadata(index))))

func _open_area(area:int)->void:
	if actor_dialog!=null: actor_dialog.hide()
	if exit_dialog!=null:exit_dialog.hide()
	var result:=Codec.read_original(media_root,area)
	if not result.ok:
		status.text=result.error
		return
	region_move.clear();sculpt_texture.clear();terrain_intent.clear();source=result
	last_recovery={};recovery_digest=""
	areas.select(int(source.area))
	document=Codec.new_document(source)
	path=""
	dirty=false
	undo_stack.clear()
	redo_stack.clear()
	_show_map()
	status.text="Original media fingerprint verified. Changes are reference-only."

func _new_blank()->void:
	if media_root.is_empty():
		status.text="Select original media first.";return
	_open_area(Codec.Blank.SLOT)
	if source.get("area",-1)!=Codec.Blank.SLOT:return
	document=Codec.Blank.new_document(source,Codec.Blank.CUSTOM_SLOT)
	auto_shade_enabled=OS.get_environment("BOF3_EDITOR_AUTO_SHADE")!="0"
	dirty=true
	path=""
	grid.isometric=false
	grid.show_collision=false
	grid.show_spawn_candidates=true
	asset_category.select(9)
	asset_search.text=""
	asset_area.select(source.area)
	if int(asset_source.get("area",-1))!=int(source.area):_load_assets(source.area)
	else:_filter_assets()
	tool_selector.select(11)
	_set_canvas_tool(11)
	_show_map()
	grid.fit_map()
	status.text="Custom AREA200 draft (AREA009 art dependency). Select a terrain material, then set spawn and exit."

## Source picking copies just editable coordinates and semantic collision,
## never an AREA payload or an automatically executable source program.
func _pick_reference_corners()->void:
	if reference_cell.x<1 or reference_cell.y<1:return
	var c:=Codec.cell(reference_source,reference_cell.x,reference_cell.y)
	if not c.ok:return
	reference_corners={"corners":c.corners.duplicate(),"solid":0 if int(c.code)==0 and int(c.tile)>0 else 1,"source_code":int(c.code),"area":reference_source.area}
	reference_info.text="Picked corners %s, source code %02X. Choose draft cells and use Corner relief; special source codes are kept blocked until their behavior is authored."%[str(c.corners),c.code]

func _show_corner_relief()->void:
	if int(document.get("version",0))<7:return
	if selector.x<1 and grid.region.is_empty():status.text="Select one cell or a region first.";return
	if corner_dialog==null:
		corner_dialog=ConfirmationDialog.new()
		corner_dialog.title="Independent corner relief"
		add_child(corner_dialog)
		var box:=VBoxContainer.new();corner_dialog.add_child(box)
		corner_hint=Label.new();corner_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;corner_hint.custom_minimum_size.x=370;box.add_child(corner_hint)
		var form:=GridContainer.new();form.columns=2;box.add_child(form)
		for label in ["NW","NE","SW","SE"]:
			var l:=Label.new();l.text=label;form.add_child(l)
			var spin:=SpinBox.new();spin.min_value=-128;spin.max_value=127;spin.step=1;form.add_child(spin);relief_inputs.append(spin)
		corner_collision=OptionButton.new()
		for label in ["Preserve collision","Open rendered floor","Solid / blocked"]:corner_collision.add_item(label)
		box.add_child(corner_collision)
		corner_steps=CheckBox.new();corner_steps.text="Enable native steps / steep relief";box.add_child(corner_steps)
		_button(box,"Use picked source corners",_use_picked_corners)
		_button(box,"Restore default corners",func():_apply_corner_relief(true);corner_dialog.hide())
		corner_dialog.confirmed.connect(func():_apply_corner_relief(false))
	var p:Vector2i=selector if grid.region.is_empty() else grid.region[0]
	var c:=Codec.cell(grid.source,p.x,p.y)
	if c.ok:
		for k in 4:relief_inputs[k].value=int(c.corners[k])
	corner_collision.select(0)
	corner_steps.button_pressed=bool(document.get("native_steps",false));corner_steps.disabled=int(document.target_area)!=200 or corner_steps.button_pressed
	corner_hint.text="Welded relief: open rise up to 4, blocked rise up to 16. With native steps (custom only): open axis edges through 8 (diagonal span may be larger), signed solid corners, and steep crossings blocked by native reach."
	corner_dialog.popup_centered(Vector2i(475,340))

func _use_picked_corners()->void:
	if reference_corners.is_empty():corner_hint.text="Pick terrain corners from the original Reference viewport first.";return
	for k in 4:relief_inputs[k].value=int(reference_corners.corners[k])
	corner_collision.select(int(reference_corners.solid)+1)
	corner_hint.text="AREA%03d source corners, native code %02X. Apply to the selected draft cells."%[reference_corners.area,reference_corners.source_code]

func _apply_corner_relief(restore:bool=false)->void:
	var points:Array[Vector2i]=[]
	for p in grid.region:points.append(p)
	if points.is_empty() and selector.x>=1:points.append(selector)
	var values:Array[int]=[]
	for spin in relief_inputs:values.append(int(spin.value))
	var result:=Codec.Blank.set_cell_relief(document,source,points,values,corner_collision.selected-1,restore,corner_steps.button_pressed)
	var reason:=""
	if not result.ok and int(document.get("target_area",-1))==200:
		reason=result.error
		var free:=document.duplicate(true);free.artistic_override=true
		result=Codec.Blank.set_cell_relief(free,source,points,values,corner_collision.selected-1,restore,corner_steps.button_pressed)
	if int(document.get("target_area",-1))==200:_accept_advisory(result,reason)
	else:_accept_blank(result)

func _show_terrace()->void:
	if int(document.get("version",0))<7:return
	if terrace_dialog==null:
		terrace_dialog=ConfirmationDialog.new()
		terrace_dialog.title="Solid terrace and void plane"
		add_child(terrace_dialog)
		var box:=VBoxContainer.new();terrace_dialog.add_child(box)
		var hint:=Label.new();hint.text="Select solid painted cells before applying. Base height removes a terrace. Void height controls unpainted ground.";hint.custom_minimum_size.x=330;hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(hint)
		for title in ["Selected terrace height","Void height"]:
			var label:=Label.new();label.text=title;box.add_child(label)
			var spin:=SpinBox.new();spin.min_value=-128;spin.max_value=127;box.add_child(spin)
			if terrace_height==null:terrace_height=spin
			else:terrace_void=spin
		terrace_dialog.confirmed.connect(_apply_terrace)
	terrace_height.value=int(document.get("base_height",0))
	terrace_void.value=int(document.get("void_height",document.get("base_height",0)))
	terrace_dialog.popup_centered(Vector2i(440,240))

func _apply_terrace()->void:
	var cells:Array[Vector2i]=[]
	for p in grid.region:cells.append(p)
	if cells.is_empty() and selector.x>=1:cells.append(selector)
	_accept_blank(Codec.Blank.set_terraces(document,source,cells,int(terrace_height.value),int(terrace_void.value)))

func _pick_reference_wall(side:int)->void:
	if reference_cell.x<1 or reference_cell.y<1:return
	var c:=Codec.cell(reference_source,reference_cell.x,reference_cell.y)
	var off:=Codec.Records.wall_offset(reference_source,reference_cell.x,reference_cell.y,side==2)
	if not c.ok or off<0 or not Codec.Borrow.validate(reference_source,reference_source.bundle.decode_u32(off),true):reference_info.text="No verified resident wall at this side.";return
	wall_pick={"source":reference_source.duplicate(),"offset":off};wall_side=side
	reference_info.text="Native wall picked. Select draft cells and use Apply wall."

func _paint_selected_wall()->void:
	if int(document.get("version",0))<7 or wall_pick.is_empty():status.text="Pick a native wall from Reference first.";return
	var points:Array[Vector2i]=[]
	var region:Array=grid.region if not grid.region.is_empty() else [selector]
	for p:Vector2i in region:
		var c:=Codec.cell(grid.source,p.x,p.y)
		if c.ok and c.tile and Codec.Records.edge(grid.source.bundle,grid.source.width,grid.source.height,p.x,p.y,wall_side==2):points.append(p)
	if points.is_empty():status.text="Selection has no descending edge on the picked side.";return
	_accept_blank(Codec.paint_wall_edges(document,source,points,wall_side,wall_pick.source,wall_pick.offset))

func _show_base_height()->void:
	if int(document.get("version",0))<7:return
	if base_height_dialog==null:
		base_height_dialog=ConfirmationDialog.new()
		base_height_dialog.title="Translate authored base height"
		add_child(base_height_dialog)
		var box:=VBoxContainer.new();base_height_dialog.add_child(box)
		var label:=Label.new();label.text="Move the complete authored height plane. Existing relief remains relative.";label.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;label.custom_minimum_size.x=300;box.add_child(label)
		base_height_input=SpinBox.new();base_height_input.min_value=-128;base_height_input.max_value=127;base_height_input.step=1;box.add_child(base_height_input)
		base_height_dialog.confirmed.connect(_apply_base_height)
	base_height_input.value=int(document.get("base_height",0))
	base_height_dialog.popup_centered(Vector2i(440,160))

func _apply_base_height()->void:
	_accept_blank(Codec.Blank.set_base_height(document,source,int(base_height_input.value)))

func _show_camera()->void:
	if document.get("version",0)<7:return
	if camera_window==null:
		camera_window=Window.new();camera_window.title="Native camera center limits"
		camera_window.size=Vector2i(560,255)
		camera_window.close_requested.connect(camera_window.hide)
		add_child(camera_window)
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);camera_window.add_child(box)
		var hint:=Label.new();hint.text="Limit the native field camera center, not player movement. Keep the playable route visible. Fixed camera: set min and max equal."
		hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(hint)
		var fields:=HBoxContainer.new();box.add_child(fields)
		for name in ["Min X","Min Y","Max X","Max Y"]:
			var label:=Label.new();label.text=name;fields.add_child(label)
			var value:=SpinBox.new();value.min_value=1;value.step=1;value.custom_minimum_size.x=66;fields.add_child(value);camera_inputs.append(value)
		var actions:=HBoxContainer.new();box.add_child(actions)
		_button(actions,"Use selection",_camera_selection)
		_button(actions,"Apply bounds",func():_apply_camera(false))
		_button(actions,"Restore follow",func():_apply_camera(true))
		var overlay:=CheckButton.new();overlay.text="Show limits in editor";overlay.button_pressed=true;box.add_child(overlay)
		overlay.toggled.connect(func(on):grid.show_camera_bounds=on;grid.queue_redraw())
		camera_status=Label.new();camera_status.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(camera_status)
	_refresh_camera()
	grid.show_camera_bounds=true;grid.queue_redraw()
	camera_window.popup_centered()

func _refresh_camera()->void:
	if camera_window==null:return
	var size:=Codec.Blank.dimensions(document,source)
	var bounds:Dictionary=document.get("camera_bounds",{"x0":1,"y0":1,"x1":size.x-2,"y1":size.y-2})
	for i in 4:
		camera_inputs[i].max_value=(size.x if i%2==0 else size.y)-2
		camera_inputs[i].value=int(bounds[["x0","y0","x1","y1"][i]])
	camera_status.text="Authored bounds enabled." if document.has("camera_bounds") else "Original native follow camera."

func _camera_selection()->void:
	if selector.x<1:return
	var a:=region_anchor if region_anchor.x>=1 else selector
	var lo:=selector.min(a);var hi:=selector.max(a)
	for i in 4:camera_inputs[i].value=[lo.x,lo.y,hi.x,hi.y][i]

func _apply_camera(restore:bool)->void:
	var bounds:Dictionary={}
	for i in 4:bounds[["x0","y0","x1","y1"][i]]=int(camera_inputs[i].value)
	var result:=Codec.Blank.set_camera(document,source,bounds,restore)
	_accept_blank(result)
	if result.ok:_refresh_camera()
	else:camera_status.text=result.error

func _show_resize()->void:
	if document.get("version",0)<7:return
	if resize_window==null:
		resize_window=Window.new()
		resize_window.title="Resize native blank AREA"
		resize_window.size=Vector2i(470,255)
		resize_window.close_requested.connect(resize_window.hide)
		add_child(resize_window)
		var box:=VBoxContainer.new()
		box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
		resize_window.add_child(box)
		var hint:=Label.new()
		hint.text="Custom AREA200: 16–250 cells per axis, up to 9600 total. Legacy AREA009 retains its original capacity. Content stays at its coordinates."
		hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART
		box.add_child(hint)
		resize_choices=OptionButton.new()
		for size:Vector2i in Codec.Blank.SHAPES:resize_choices.add_item("%d x %d"%[size.x,size.y])
		box.add_child(resize_choices)
		resize_choices.add_item("Custom size")
		var fields:=HBoxContainer.new();box.add_child(fields)
		for axis in ["Width","Height"]:
			var label:=Label.new();label.text=axis;fields.add_child(label)
			var spin:=SpinBox.new();spin.min_value=Codec.Blank.CUSTOM_MIN_AXIS;spin.max_value=Codec.Blank.CUSTOM_MAX_AXIS;spin.step=1;fields.add_child(spin)
			if axis=="Width":resize_x=spin
			else:resize_y=spin
			spin.value_changed.connect(func(_v):_resize_count())
		resize_label=Label.new();box.add_child(resize_label)
		resize_choices.item_selected.connect(func(i):
			if i<Codec.Blank.SHAPES.size():
				var shape:Vector2i=Codec.Blank.SHAPES[i]
				resize_x.value=shape.x;resize_y.value=shape.y
			_resize_count())
		_button(box,"Apply",_apply_resize)
		_button(box,"Cancel",resize_window.hide)
	var size:=Codec.Blank.dimensions(document,source)
	resize_x.min_value=Codec.Blank.min_axis(document);resize_y.min_value=Codec.Blank.min_axis(document);resize_x.max_value=Codec.Blank.max_axis(document);resize_y.max_value=Codec.Blank.max_axis(document)
	resize_x.value=size.x;resize_y.value=size.y
	_resize_count()
	resize_window.popup_centered()

func _resize_count()->void:
	if resize_label==null or resize_y==null:return
	var size:=Vector2i(int(resize_x.value),int(resize_y.value))
	var preset:=Codec.Blank.SHAPES.find(size)
	resize_choices.select(preset if preset>=0 else Codec.Blank.SHAPES.size())
	var limit:=Codec.Blank.max_cells(document,source)
	resize_label.text="%d / %d native cells%s"%[size.x*size.y,limit," - over budget" if size.x*size.y>limit else ""]

func _apply_resize()->void:
	var size:=Vector2i(int(resize_x.value),int(resize_y.value))
	var result:=Codec.Blank.resize(document,source,size)
	_accept_blank(result)
	if result.ok and Codec.Blank.dimensions(document,source)==size:
		resize_window.hide()
		grid.fit_map(true)
		status.text="Native grid resized to %d x %d."%[size.x,size.y]

func _attempt_construction(operation:Callable)->Dictionary:
	var result:Dictionary=operation.call(document)
	if result.ok or int(document.get("target_area",-1))!=200:return result
	var reason:String=result.error
	var lowered:=reason.to_lower()
	if not ["overlap","intersect","protect","footprint","foundation","occupied","open floor","level"].any(func(term):return term in lowered):return result
	var free:=document.duplicate(true);free.artistic_override=true;free.design_override=true
	var retried:Dictionary=operation.call(free)
	if retried.ok:
		retried.document.erase("design_override")
		retried.design_advisory=reason
		return retried
	return result

func _accept_blank(result:Dictionary,prevalidated:Dictionary={})->void:
	if not result.ok:status.text=result.error;return
	if result.has("design_advisory"):
		var decision:=result.duplicate(false);var reason:String=decision.design_advisory;decision.erase("design_advisory")
		_accept_advisory(decision,reason);return
	var validated:=prevalidated if not prevalidated.is_empty() else Codec.materialize(result.document,source)
	if not validated.ok:status.text=validated.error;return
	var has_transfer:bool=result.has("terrain_transfer")
	var next_intent:Dictionary={}
	if has_transfer:
		var move:Dictionary=result.terrain_transfer
		next_intent=terrain_intent.transfer_records(result.document,source,validated.bundle,move.clip,move.anchor,move.get("removed",[]))
	if result.get("clear_region_move",false):region_move.clear()
	if result.document==document and (not has_transfer or next_intent==terrain_intent.state):return
	var pos:=selector
	undo_stack.append(_history_state())
	redo_stack.clear()
	document=result.document
	if has_transfer:terrain_intent.remember(document,next_intent)
	dirty=true
	_show_map(validated)
	if pos.x>=0:
		grid.selected=pos
		_select_cell(pos.x,pos.y)
	status.text="Blank draft updated. Save to preserve your design."

func _set_blank_spawn()->void:
	if document.get("version",0)<7 or selector.x<1:return
	_accept_blank(Codec.Blank.define_spawn(document,source,selector.x*2,selector.y*2,0))

## Pick a real source doorway's direction and native action, independently
## of destination and authoring coordinates. No source geometry is imported.
func _source_gate_reference(row:Dictionary)->Dictionary:
	if int(row.span)<1 or int(row.span)>9 or int(row.mode) not in [0,1]:return {}
	var dest:int=int(row.key);var x2:=int(row.get("entry_x",0))/128;var y2:=int(row.get("entry_y",0))/128;var facing:=int(row.facing)
	var branches:Array=[]
	if dest==0xffff:
		var choices:Array=row.get("choices",[])
		if choices.size()<2 or choices.size()>9:return {}
		for c:Dictionary in choices:
			if not Codec.Blank.IDs.native(int(c.area)) or int(c.entry_x)%128 or int(c.entry_y)%128 or not Codec.Blank.source_exit_facing(c.facing):return {}
			if c.fallback:
				dest=int(c.area);x2=int(c.entry_x)/128;y2=int(c.entry_y)/128;facing=int(c.facing)
			else:
				if int(c.flag_row)>=20 or int(c.flag_bit)>=64:return {}
				var tag:=(int(c.flag_row)<<8)|int(c.flag_bit)
				branches.append({"condition":tag,"area":int(c.area),"x2":int(c.entry_x)/128,"y2":int(c.entry_y)/128,"facing":int(c.facing)})
	if not Codec.Blank.IDs.native(dest) or not Codec.Blank.source_exit_facing(facing):return {}
	var p:=Vector2i(row.x,row.y)
	var step:=Vector2i.DOWN if int(row.mode)==1 else Vector2i.RIGHT
	var cells:Array[Vector2i]=[]
	for i in int(row.span):cells.append(p+i*step)
	var first:=Codec.cell(reference_source,p.x,p.y)
	if not first.ok or first.code not in [0xa1,0xa2,0xa3]:return {}
	var relief:=false
	for q in cells:
		var c:=Codec.cell(reference_source,q.x,q.y)
		if not c.ok or c.code!=first.code:return {}
		relief=relief or c.corners!=first.corners or c.corners.min()!=c.corners.max()
	for side in [1,2,3,4]:
		var delta:=Codec.Blank.gate_delta(side)
		if (delta.x*step.x+delta.y*step.y)!=0:continue
		var approaches:=true
		for q in cells:
			var a:=Codec.cell(reference_source,q.x+delta.x,q.y+delta.y)
			if not a.ok or a.code!=0xc0:approaches=false;break
		if approaches:
			return {"side":side,"span":int(row.span),"relief":relief,"code":first.code,"z":first.corners[0],"destination":dest,"x2":x2,"y2":y2,"facing":facing,"branches":branches,"source_exit":{"area":reference_source.area,"row":row.id,"source_sha256":reference_source.source_sha256}}
	return {}

func _pick_reference_gate()->void:
	reference_gate={}
	if reference_cell.x<1 or reference_cell.y<1:return
	var info:=Program.inspect(reference_source)
	if not info.ok:reference_info.text="Source exit program unavailable.";return
	for row in info.get("exits",[]):
		var p:=Vector2i(row.x,row.y)
		var step:=Vector2i.DOWN if int(row.mode)==1 else Vector2i.RIGHT
		for i in int(row.span):
			if reference_cell!=p+i*step:continue
			reference_gate=_source_gate_reference(row)
			if reference_gate.is_empty():break
			if not reference_gate.get("branches",[]).is_empty():
				reference_info.text="Conditional native gate picked. Select the full gate and approaches, then Restore gates in selection to retain every original branch.";return
			reference_info.text="Native %d-cell gate picked: %02X height %d. Original destination AREA%03d (%s, %s). Select draft anchor, then Set exit and Apply grouped gate."%[row.span,reference_gate.code,reference_gate.z,row.key,str(reference_gate.x2),str(reference_gate.y2)]
			return
	reference_info.text="Selected original cell is not a qualified directional gate."

# Restore only exact, fully selected native doorways at their original coordinates.
# Source self-links point back into the authored logical map, not retail.
func _restore_source_gates()->void:
	if int(document.get("target_area",-1))!=Codec.Blank.CUSTOM_SLOT or int(document.get("version",0))<7 or reference_cell.x<1 or reference_cell.y<1:
		reference_info.text="Select a source region and open a custom ONLINE draft.";return
	var info:=Program.inspect(reference_source)
	if not info.ok:reference_info.text="Source exit program unavailable.";return
	var region:=Rect2i(reference_cell,Vector2i(int(reference_pattern_w.value),int(reference_pattern_h.value)))
	var candidate:=document.duplicate(true)
	var count:=0
	for row in info.get("exits",[]):
		var anchor:=Vector2i(row.x,row.y)
		if not region.has_point(anchor):continue
		var g:=_source_gate_reference(row)
		if g.is_empty():
			reference_info.text="No changes: unsupported source exit %d."%row.id;return
		var delta:=Codec.Blank.gate_delta(int(g.side))
		var step:=Vector2i(abs(delta.y),abs(delta.x))
		var target:=Codec.Blank.CUSTOM_SLOT if int(g.destination)==int(reference_source.area) else int(g.destination)
		var branches:Array=g.branches.duplicate(true)
		for branch:Dictionary in branches:
			if int(branch.area)==int(reference_source.area):branch.area=Codec.Blank.CUSTOM_SLOT
		for i in int(g.span):
			var p:=anchor+i*step
			if not region.has_point(p) or not region.has_point(p+delta):
				reference_info.text="No changes: select the entire gate and approach for source row %d."%row.id;return
			for old in candidate.new_exits:
				if Vector2i(old.x,old.y) not in [p,p+delta]:continue
				if Vector2i(old.x,old.y)==p and old.get("gate",{}).get("source_exit",{})==g.source_exit and int(old.area)==target and int(old.x2)==int(g.x2) and int(old.y2)==int(g.y2) and int(old.facing)==int(g.facing) and old.get("branches",[])==branches:continue
				reference_info.text="No changes: existing exit conflicts with source row %d."%row.id;return
		var result:=Codec.Blank.define_gate(candidate,source,anchor,int(g.side),int(g.z),int(g.code),target,int(g.x2),int(g.y2),int(g.facing),g.source_exit,int(g.span),bool(g.relief),branches)
		if not result.ok:reference_info.text="No changes: source row %d: %s"%[row.id,result.error];return
		candidate=result.document
		count+=1
	if count==0:reference_info.text="No original gates in the selection.";return
	var checked:=Codec.materialize(candidate,source)
	if not checked.ok:reference_info.text="No changes: "+checked.error;return
	if candidate==document:reference_info.text="All %d selected original gates already restored."%count;return
	_accept_blank({"ok":true,"document":candidate})
	if document==candidate:reference_info.text="Restored %d source gates in one undoable edit. Pending self arrivals: %d."%[count,int(checked.get("pending_self_gates",0))]
	else:reference_info.text="No changes: "+status.text

## Partial restoration is an explicit alternative to the existing atomic
## full-region action. A failed original row never changes the candidate.
## The report is diagnostic and must not imply full native gate parity.
var source_gate_report:Dictionary={}

func _restore_verified_source_gates()->void:
	source_gate_report={"selected":0,"restored":0,"skipped":[],"pending_self":0,"unsafe_seams":0}
	reference_info.tooltip_text=""
	if int(document.get("target_area",-1))!=Codec.Blank.CUSTOM_SLOT or int(document.get("version",0))<7 or reference_cell.x<1 or reference_cell.y<1:
		reference_info.text="Select a source region and open a custom ONLINE draft.";return
	var info:=Program.inspect(reference_source)
	if not info.ok:reference_info.text="Source exit program unavailable.";return
	var region:=Rect2i(reference_cell,Vector2i(int(reference_pattern_w.value),int(reference_pattern_h.value)))
	var candidate:=document.duplicate(true)
	for row in info.get("exits",[]):
		var anchor:=Vector2i(row.x,row.y)
		if not region.has_point(anchor):continue
		source_gate_report.selected+=1
		var result:=_try_verified_source_gate(candidate,row,region)
		if not result.ok:
			source_gate_report.skipped.append({"row":int(row.id),"x":int(row.x),"y":int(row.y),"destination":int(row.key),"reason":str(result.error)})
			continue
		candidate=result.document
		source_gate_report.restored+=1
	var checked:=Codec.materialize(candidate,source)
	if not checked.ok:reference_info.text="No changes: "+checked.error;return
	source_gate_report.pending_self=int(checked.get("pending_self_gates",0))
	source_gate_report.unsafe_seams=int(checked.get("relief_unsafe_seams",0))
	if candidate!=document:
		_accept_blank({"ok":true,"document":candidate})
		if document!=candidate:reference_info.text="No changes: "+status.text;return
	var reasons:=PackedStringArray()
	for row in source_gate_report.skipped:reasons.append("Row %d at (%d,%d): %s"%[row.row,row.x,row.y,row.reason])
	reference_info.text="Verified %d/%d selected source gates; %d unresolved. Pending self arrivals: %d. Open seams: %d."%[source_gate_report.restored,source_gate_report.selected,source_gate_report.skipped.size(),source_gate_report.pending_self,source_gate_report.unsafe_seams]
	reference_info.tooltip_text="
".join(reasons)
	if not reasons.is_empty():reference_info.text+=" Hover for unresolved rows. Not full source gate parity."

func _try_verified_source_gate(candidate:Dictionary,row:Dictionary,region:Rect2i)->Dictionary:
	var anchor:=Vector2i(row.x,row.y)
	var g:=_source_gate_reference(row)
	if g.is_empty():return Codec.fail("Unsupported original gate shape or trigger.")
	var delta:=Codec.Blank.gate_delta(int(g.side))
	var step:=Vector2i(abs(delta.y),abs(delta.x))
	var target:=Codec.Blank.CUSTOM_SLOT if int(g.destination)==int(reference_source.area) else int(g.destination)
	var branches:Array=g.branches.duplicate(true)
	for branch:Dictionary in branches:
		if int(branch.area)==int(reference_source.area):branch.area=Codec.Blank.CUSTOM_SLOT
	for i in int(g.span):
		var p:=anchor+i*step
		if not region.has_point(p) or not region.has_point(p+delta):return Codec.fail("Select the full original gate and approach.")
		for old in candidate.new_exits:
			if Vector2i(old.x,old.y) not in [p,p+delta]:continue
			if Vector2i(old.x,old.y)==p and old.get("gate",{}).get("source_exit",{})==g.source_exit and int(old.area)==target and int(old.x2)==int(g.x2) and int(old.y2)==int(g.y2) and int(old.facing)==int(g.facing) and old.get("branches",[])==branches:continue
			return Codec.fail("An existing authored exit conflicts.")
	if not _source_self_arrivals_qualified(g,anchor,target,branches):
		return Codec.fail("Original self arrival has no qualified native reach along its original entry; preserve the row as unresolved.")
	var made:=Codec.Blank.define_gate(candidate,source,anchor,int(g.side),int(g.z),int(g.code),target,int(g.x2),int(g.y2),int(g.facing),g.source_exit,int(g.span),bool(g.relief),branches)
	if not made.ok:return made
	var checked:=Codec.materialize(made.document,source)
	if not checked.ok:return checked
	return {"ok":true,"document":made.document}
func _reference_inbound(remove:bool)->void:
	if int(document.get("target_area",-1))!=200 or int(document.get("version",0))<7 or reference_cell.x<1:
		reference_info.text="Open a custom ONLINE draft and select an original exit.";return
	var program:=Program.inspect(reference_source)
	if not program.ok:return
	for row in program.get("exits",[]):
		if int(row.span)!=2 or not Codec.Blank.IDs.native(int(row.key)):continue
		var p:=Vector2i(row.x,row.y)
		var step:=Vector2i.DOWN if int(row.mode)==1 else Vector2i.RIGHT
		if reference_cell not in [p,p+step]:continue
		var candidate:=document.duplicate(true)
		var rows:Array=candidate.get("inbound_links",[])
		rows=rows.filter(func(r):return not (int(r.source_area)==int(reference_source.area) and int(r.row)==int(row.id)))
		if not remove:
			rows.append({"source_area":reference_source.area,"row":row.id,"source_sha256":reference_source.source_sha256,"original_target":row.key,"x2":int(row.entry_x)/128,"y2":int(row.entry_y)/128,"facing":row.facing})
		if rows.is_empty():candidate.erase("inbound_links")
		else:candidate.inbound_links=rows
		var checked:=Codec.materialize(candidate,source)
		if not checked.ok:reference_info.text=checked.error;return
		_accept_blank({"ok":true,"document":Codec.Blank.canonical(candidate)})
		reference_info.text="Inbound links: %d. Original AREA%03d row %d %s (ONLINE only)."%[rows.size(),reference_source.area,row.id,"removed" if remove else "linked to this draft"]
		return
	reference_info.text="Select an unconditional original span-two doorway."

func _show_blank_exit()->void:
	if document.get("version",0)<7:return
	if selector.x<1:
		status.text="Inspect an authored open cell before setting an exit.";return
	if blank_dialog==null:
		blank_dialog=Window.new()
		blank_dialog.title="Authored exit destination"
		blank_dialog.size=Vector2i(410,270)
		blank_dialog.close_requested.connect(blank_dialog.hide)
		add_child(blank_dialog)
		var box:=VBoxContainer.new()
		box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
		blank_dialog.add_child(box)
		var description:=Label.new()
		description.text="Destination coordinates (half-cell steps)."
		box.add_child(description)
		blank_destination=OptionButton.new()
		for area in range(Codec.Blank.CUSTOM_SLOT+1):blank_destination.add_item("AREA%03d"%area,area)
		box.add_child(blank_destination)
		for label in ["Destination X","Destination Y","Facing (0–7)"]:
			var row:=HBoxContainer.new()
			box.add_child(row)
			var name_label:=Label.new()
			name_label.text=label
			row.add_child(name_label)
			var spin:=SpinBox.new()
			spin.min_value=0 if label.begins_with("Facing") else 1
			spin.max_value=7 if label.begins_with("Facing") else 254
			spin.step=1 if label.begins_with("Facing") else 0.5
			spin.size_flags_horizontal=Control.SIZE_EXPAND_FILL
			row.add_child(spin)
			if label=="Destination X":blank_x=spin
			elif label=="Destination Y":blank_y=spin
			else:blank_facing=spin
		_button(box,"Apply fallback destination",_apply_blank_exit)
		_button(box,"Apply boundary exits (reachable only)",_apply_boundary_exit)
		_button(box,"Edit conditional alternatives...",_show_blank_branches)
		var gate_row:=HBoxContainer.new();box.add_child(gate_row)
		blank_gate_side=OptionButton.new()
		for name in ["Approach left","Approach right","Approach up","Approach down"]:blank_gate_side.add_item(name)
		gate_row.add_child(blank_gate_side)
		blank_gate_code=OptionButton.new();blank_gate_code.add_item("A1 doorway",0xa1);blank_gate_code.add_item("A2 directional doorway (original reference)",0xa2);blank_gate_code.add_item("A3 doorway",0xa3);gate_row.add_child(blank_gate_code)
		blank_gate_height=SpinBox.new();blank_gate_height.min_value=-128;blank_gate_height.max_value=127;blank_gate_height.prefix="Height ";gate_row.add_child(blank_gate_height)
		blank_gate_span=SpinBox.new();blank_gate_span.min_value=1;blank_gate_span.max_value=9;blank_gate_span.prefix="Span ";gate_row.add_child(blank_gate_span)
		blank_gate_relief=CheckBox.new();blank_gate_relief.text="Keep exact picked corner relief";box.add_child(blank_gate_relief)
		_button(box,"Use picked original destination",_use_picked_gate_destination)
		_button(box,"Link picked original self-gate to this custom AREA",_use_picked_self_gate_destination)
		_button(box,"Apply grouped gate",_apply_blank_gate)
		_button(box,"Cancel",blank_dialog.hide)
		blank_dialog.size=Vector2i(650,520)
	blank_gate_height.value=int(document.get("base_height",0))
	blank_gate_span.value=2;blank_gate_relief.button_pressed=false
	if not reference_gate.is_empty():
		blank_gate_side.select(int(reference_gate.side)-1)
		blank_gate_code.select(blank_gate_code.get_item_index(int(reference_gate.code)))
		blank_gate_height.value=int(reference_gate.z)
		blank_gate_span.value=int(reference_gate.get("span",2));blank_gate_relief.button_pressed=bool(reference_gate.get("relief",false))
		var idx:=blank_destination.get_item_index(int(reference_gate.destination))
		if idx>=0:
			blank_destination.select(idx);blank_x.value=float(reference_gate.x2)/2;blank_y.value=float(reference_gate.y2)/2;blank_facing.value=int(reference_gate.facing)
	for row in document.new_exits:
		if int(row.x)==selector.x and int(row.y)==selector.y:
			blank_destination.select(blank_destination.get_item_index(int(row.area)))
			blank_x.value=float(row.x2)/2
			blank_y.value=float(row.y2)/2
			blank_facing.value=row.facing
			if row.has("gate"):
				blank_gate_side.select(int(row.gate.side)-1)
				blank_gate_code.select(blank_gate_code.get_item_index(int(row.gate.code)))
				blank_gate_height.value=int(row.gate.z)
				blank_gate_span.value=int(row.gate.get("span",2));blank_gate_relief.button_pressed=bool(row.gate.get("relief",false))
			break
	blank_dialog.popup_centered()

func _use_picked_gate_destination()->void:
	if reference_gate.is_empty():status.text="Pick an original gate in the Reference workspace first.";return
	var idx:=blank_destination.get_item_index(int(reference_gate.destination))
	if idx<0:status.text="Original gate does not have a directly supported destination.";return
	blank_destination.select(idx);blank_x.value=float(reference_gate.x2)/2;blank_y.value=float(reference_gate.y2)/2;blank_facing.value=int(reference_gate.facing)

func _use_picked_self_gate_destination()->void:
	if reference_gate.is_empty() or int(reference_gate.destination)!=int(reference_gate.source_exit.area) or int(document.target_area)!=Codec.Blank.CUSTOM_SLOT:
		status.text="Pick a native self-link and open a custom ONLINE draft.";return
	blank_destination.select(blank_destination.get_item_index(Codec.Blank.CUSTOM_SLOT))
	blank_x.value=float(reference_gate.x2)/2;blank_y.value=float(reference_gate.y2)/2;blank_facing.value=int(reference_gate.facing)
	blank_gate_side.select(int(reference_gate.side)-1);blank_gate_code.select(blank_gate_code.get_item_index(int(reference_gate.code)))
	blank_gate_span.value=int(reference_gate.span);blank_gate_height.value=int(reference_gate.z);blank_gate_relief.button_pressed=bool(reference_gate.relief)

func _apply_blank_gate()->void:
	var side:=blank_gate_side.selected+1
	var anchor:=selector
	# Editing either member updates the actual anchor of the existing pair.
	for row in document.new_exits:
		if Vector2i(row.x,row.y)!=selector or not row.has("gate"):continue
		anchor=Codec.Blank.gate_group(document.new_exits,row)[0]
	var destination:={"area":blank_destination.get_selected_id(),"x2":int(blank_x.value*2),"y2":int(blank_y.value*2),"facing":int(blank_facing.value)}
	var provenance:Dictionary={}
	var branches:Array=[]
	if not reference_gate.is_empty() and (int(reference_gate.destination)==destination.area or (destination.area==Codec.Blank.CUSTOM_SLOT and int(reference_gate.destination)==int(reference_gate.source_exit.area))) and int(reference_gate.x2)==destination.x2 and int(reference_gate.y2)==destination.y2 and int(reference_gate.facing)==destination.facing:provenance=reference_gate.source_exit
	for row in document.new_exits:
		if Vector2i(row.x,row.y)==anchor and Codec.Blank.same_destination(row,destination) and row.get("gate",{}).has("source_exit"):
			provenance=row.gate.source_exit;branches=row.get("branches",[]).duplicate(true)
	if not provenance.is_empty() and reference_gate.get("source_exit",{})==provenance and not reference_gate.get("branches",[]).is_empty():
		branches=reference_gate.branches.duplicate(true)
		for branch:Dictionary in branches:
			if int(branch.area)==int(provenance.area):branch.area=Codec.Blank.CUSTOM_SLOT
	var result:=Codec.Blank.define_gate(document,source,anchor,side,int(blank_gate_height.value),blank_gate_code.get_selected_id(),destination.area,destination.x2,destination.y2,destination.facing,provenance,int(blank_gate_span.value),blank_gate_relief.button_pressed,branches)
	_accept_blank(result)
	if result.ok and Codec.materialize(result.document,source).ok:blank_dialog.hide()

func _apply_blank_exit()->void:
	var id:=blank_destination.get_selected_id()
	var x2:=int(blank_x.value*2)
	var y2:=int(blank_y.value*2)
	if id!=int(document.target_area):
		if not Codec.Blank.IDs.native(id):status.text="Choose the current authored area or a retail destination.";return
		var target:=Codec.read_original(media_root,id)
		if not target.ok or not Codec.exit_destination(target.bundle,x2,y2):
			status.text="Destination must be an open original floor.";return
	var result:=Codec.Blank.define_exit(document,source,selector.x,selector.y,id,x2,y2,int(blank_facing.value))
	_accept_blank(result)
	if result.ok:blank_dialog.hide()

func _show_blank_branches()->void:
	var anchor:=selector
	var branches:Array=[]
	var found:=false
	for row in document.new_exits:
		if int(row.x)==anchor.x and int(row.y)==anchor.y:
			branches=row.get("branches",[]).duplicate(true);found=true;break
	if not found:status.text="Apply the fallback exit first.";return
	var dialog:=ConfirmationDialog.new()
	dialog.title="Conditional exit alternatives (first matching wins)"
	var box:=VBoxContainer.new();dialog.add_child(box)
	var hint:=Label.new();hint.text="Up to eight native scene flag alternatives; the ordinary destination is the fallback."
	box.add_child(hint)
	var list:=ItemList.new();list.custom_minimum_size=Vector2(550,140);box.add_child(list)
	var flag_row:=SpinBox.new();flag_row.prefix="Scenario row ";flag_row.max_value=19;box.add_child(flag_row)
	var bit:=SpinBox.new();bit.prefix="Flag bit ";bit.max_value=63;box.add_child(bit)
	var invert:=CheckButton.new();invert.text="Match when flag is clear";box.add_child(invert)
	var destination:=OptionButton.new()
	for area in [0,9,23,Codec.Blank.CUSTOM_SLOT]:destination.add_item("AREA%03d"%area,area)
	box.add_child(destination)
	var x:=SpinBox.new();x.prefix="Destination X ";x.min_value=1;x.max_value=254;x.step=0.5;box.add_child(x)
	var y:=SpinBox.new();y.prefix="Destination Y ";y.min_value=1;y.max_value=254;y.step=0.5;box.add_child(y)
	var facing:=SpinBox.new();facing.prefix="Facing ";facing.max_value=7;box.add_child(facing)
	var refresh:=func():
		list.clear()
		for branch:Dictionary in branches:
			var tag:=int(branch.condition)
			list.add_item("Flag %02X:%02X %s -> AREA%03d (%0.1f,%0.1f)"%[(tag>>8)&31,tag&255,"clear" if tag&0x2000 else "set",branch.area,float(branch.x2)/2,float(branch.y2)/2])
	list.item_selected.connect(func(index):
		var branch:Dictionary=branches[index];var tag:=int(branch.condition)
		flag_row.value=(tag>>8)&31;bit.value=tag&255;invert.button_pressed=bool(tag&0x2000)
		destination.select(destination.get_item_index(int(branch.area)));x.value=float(branch.x2)/2;y.value=float(branch.y2)/2;facing.value=int(branch.facing))
	var controls:=HBoxContainer.new();box.add_child(controls)
	var entry:=func()->Dictionary:
		return {"condition":(int(flag_row.value)<<8)|int(bit.value)|(0x2000 if invert.button_pressed else 0),"area":destination.get_selected_id(),"x2":int(x.value*2),"y2":int(y.value*2),"facing":int(facing.value)}
	_button(controls,"Add",func():
		if branches.size()<8:branches.append(entry.call());refresh.call())
	_button(controls,"Replace",func():
		if not list.get_selected_items().is_empty():branches[list.get_selected_items()[0]]=entry.call();refresh.call())
	_button(controls,"Remove",func():
		if not list.get_selected_items().is_empty():branches.remove_at(list.get_selected_items()[0]);refresh.call())
	for delta in [-1,1]:
		_button(controls,"Up" if delta<0 else "Down",func():
			var selected_items:=list.get_selected_items()
			if selected_items.is_empty():return
			var i:=int(selected_items[0]);var j:int=i+int(delta)
			if j>=0 and j<branches.size():
				var old:Dictionary=branches[i];branches[i]=branches[j];branches[j]=old;refresh.call();list.select(j))
	refresh.call();add_child(dialog)
	dialog.confirmed.connect(func():
		var result:=Codec.Blank.set_exit_branches(document,source,anchor.x,anchor.y,branches)
		if result.ok:
			var checked:=Codec.materialize(result.document,source)
			if not checked.ok:status.text=checked.error;dialog.queue_free();return
		_accept_blank(result)
		dialog.queue_free();blank_dialog.hide())
	dialog.canceled.connect(dialog.queue_free);dialog.popup_centered()

func _remove_blank_exit()->void:
	if document.get("version",0)<7 or selector.x<1:return
	_accept_blank(Codec.Blank.define_exit(document,source,selector.x,selector.y,0,2,2,0,true))

func _toggle_auto_shade(value:bool)->void:
	auto_shade_enabled=value
	if auto_shade_toggle!=null:auto_shade_toggle.set_pressed_no_signal(value)
	if int(document.get("target_area",-1))!=200 or source.is_empty():return
	dirty=true;_show_map()
	status.text="Automatic object shade: %d source-derived cells; underlying terrain unchanged."%int(auto_shade_result.get("changed",0)) if value else "Automatic object shade disabled; original authored ground shown."

func _shade_display_source()->Dictionary:
	var display:Dictionary=grid.source.duplicate()
	if auto_shade_enabled and auto_shade_result.get("ok",false) and int(auto_shade_result.get("changed",0))>0:
		var compiled:Dictionary=auto_shade_result.compiled
		display.bundle=compiled.bundle;display.borrowed=compiled.borrowed;display.borrowed_floors=compiled.borrowed_floors;display.construction_groups=compiled.get("construction_groups",[])
	return display
func _show_map(prevalidated:Dictionary={})->void:
	if is_instance_valid(diagnostics_window):diagnostics_window.mark_stale()
	grid.diagnostic_issue_marks.clear()
	grid.clear_placement_ghost()
	stroke_preview_key.clear()
	sculpt_texture.sync(document)
	if prefab_hover_timer!=null:prefab_hover_timer.stop();prefab_hover_cell=Vector2i(-1,-1);prefab_hover_result.clear()
	if paint_known_sha!=source.get("source_sha256",""):
		paint_known=Codec.Paint.inventory(source)
		paint_known_sha=source.get("source_sha256","")
	if auto_source_sha!=source.get("source_sha256",""):
		auto_source_sha=source.get("source_sha256","")
		autotile=null
		auto_ground=-1
		auto_path=-1
		if auto_rules:auto_rules.hide()
		var preset:=preferences.autotile_preset(auto_source_sha)
		if not preset.is_empty() and preset.get("ground",-1) is int and preset.get("path",-1) is int:
			var restored:=Autotile.new(source,Grid.NativeTiles.new(source))
			if restored.learn(preset.ground,preset.path):
				autotile=restored
				auto_ground=preset.ground
				auto_path=preset.path
				var manual:Variant=preset.get("manual",{})
				if manual is Dictionary:
					for tile in manual:
						if tile is int and manual[tile] is int:autotile.assign(manual[tile],tile)
		_update_autotile_rules()
	var merged:=prevalidated if not prevalidated.is_empty() else Codec.materialize(document,source)
	if not merged.ok:
		status.text=merged.error
		return
	terrain_intent.sync(document,source,merged.bundle)
	if original_scene_sha!=source.source_sha256:
		original_scene_sha=source.source_sha256
		original_scene=preload("res://scene_records.gd").scan(source).records
	scene_choice.clear()
	scene_choice.disabled=true
	scene_toggle.disabled=true
	var display_source:Dictionary=source.duplicate()
	display_source.bundle=merged.bundle
	# The exact compiled table is retained only as transient editor state, never serialized.
	display_source.editor_width_table=merged.get("width_table",ReferenceFidelity.original_width(source) if merged.bundle==source.bundle else PackedByteArray())
	display_source.original_bundle=source.bundle
	display_source.construction_groups=merged.get("construction_groups",[])
	display_source.borrowed=merged.borrowed
	display_source.borrowed_floors=merged.borrowed_floors
	var is_blank:bool=merged.get("blank_draft",false)
	_set_blank_commands_enabled(is_blank)
	if is_blank:
		var authored:=Codec.Blank.layout(document,source)
		for key in ["width","height","code","grid","tiles","reverse_wall_preview"]:display_source[key]=authored[key]
	display_source.blank_draft=is_blank
	display_source.program=Program.inspect(source) if not is_blank else {"exits":[],"setup_inventory":{"records":[]}}
	if is_blank:
		display_source.blank_spawn=document.spawn
		display_source.editor_actor_refs=merged.get("editor_actor_refs",[])
		display_source.blank_settings=document.get("zone_settings",{})
		display_source.blank_interactions=document.get("interactions",[])
		display_source.camera_bounds=document.get("camera_bounds",{})
		for link in document.new_exits:
			var choices:Array=[]
			for branch in link.get("branches",[]):
				var tag:=int(branch.condition)
				choices.append({"id":choices.size(),"fallback":false,"condition":tag,"flag_row":(tag>>8)&31,"flag_bit":tag&255,"area":branch.area,"entry_x":int(branch.x2)*128,"entry_y":int(branch.y2)*128,"facing":branch.facing})
			if not choices.is_empty():choices.append({"id":choices.size(),"fallback":true,"area":link.area,"entry_x":int(link.x2)*128,"entry_y":int(link.y2)*128,"facing":link.facing})
			display_source.program.exits.append({"id":-1,"x":link.x,"y":link.y,"mode":0,"span":1,"key":link.area if choices.is_empty() else 0xffff,"choices":choices,"entry_x":int(link.x2)*128,"entry_y":int(link.y2)*128,"facing":link.facing,"edited":true})
	for button in [blank_spawn_button,blank_exit_button,blank_remove_exit_button]:button.visible=is_blank
	for edit:Dictionary in document.get("exits",[]):
		for row:Dictionary in display_source.program.get("exits",[]):
			if int(row.id)!=int(edit.row):continue
			row.edited=true
			if int(edit.choice)<0:
				row.key=int(edit.area)
				row.entry_x=int(edit.x2)*128
				row.entry_y=int(edit.y2)*128
				row.facing=int(edit.facing)
			else:
				for choice:Dictionary in row.choices:
					if int(choice.id)!=int(edit.choice):continue
					choice.area=int(edit.area);choice.entry_x=int(edit.x2)*128;choice.entry_y=int(edit.y2)*128;choice.facing=int(edit.facing)
	for edit in document.get("actors",[]):
		for row in display_source.program.get("setup_inventory",{}).get("records",[]):
			if int(row.source_address)-int(display_source.program.setup)==int(edit.offset):
				row.x=float(edit.x2)/2.0
				row.y=float(edit.y2)/2.0
	grid.display(display_source)
	grid.construction_issue_marks=_construction_marks(document,merged.bundle)
	if cross_blend_junction_doc==document:grid.construction_issue_marks.merge(cross_blend_junctions,false)
	grid.queue_redraw()
	if auto_shade_toggle!=null:
		auto_shade_toggle.visible=is_blank and int(document.get("target_area",-1))==200
		auto_shade_toggle.set_pressed_no_signal(auto_shade_enabled)
	auto_shade_result=object_shade.derive(document,source,merged) if auto_shade_enabled and is_blank else {}
	grid.auto_shade_textures=auto_shade_result.get("textures",{}).duplicate()
	if auto_shade_toggle!=null and auto_shade_toggle.visible:
		auto_shade_toggle.tooltip_text="Automatic native source shade: %d cells. Move/delete or repaint to restore the exact base ground."%int(auto_shade_result.get("changed",0)) if auto_shade_result.get("ok",true) else str(auto_shade_result.get("error","Automatic shade unavailable."))
	grid.queue_redraw()
	_refresh_blank_actor_placements()
	if reference_window!=null:
		reference_fidelity_result={}
		_refresh_reference_fidelity_marks()
		reference_summary.text="Draft changed. Compare draft to refresh the read-only comparison."
	_refresh_preview_flags()
	minimap.display(display_source)
	_update_placements()
	if exit_dialog!=null and exit_dialog.visible:_reload_exits()
	if zone_window!=null and zone_window.visible:
		if is_blank:_refresh_zone_settings()
		else:zone_window.hide()
	if camera_window!=null and camera_window.visible:
		if is_blank:_refresh_camera()
		else:camera_window.hide()
	if sign_window!=null and sign_window.visible:
		if is_blank:_refresh_signs()
		else:sign_window.hide()
	var target_identity:=str(source.source_sha256)+":"+str(media_root)
	if asset_dock!=null and (palette_target_identity!=target_identity or not asset_source.get("ok",false)):
		palette_target_identity=target_identity
		asset_area.select(source.area)
		_load_assets(source.area)
	selector=Vector2i(-1,-1)
	region_anchor=Vector2i(-1,-1)
	apply_button.disabled=true
	solid_button.disabled=true
	for input in corner_inputs:
		input.editable=false
	title_label.text="AREA%03d | %dx%d%s%s" % [int(document.target_area),display_source.width,display_source.height," | BLANK AREA" if is_blank else ""," *" if dirty else ""]
	details.text="AREA%03d\nMap bundle entry %d\nGrid %d x %d\nEdited cells: %d\nSelect an interior cell." % [source.area,source.map_entry,display_source.width,display_source.height,document.edits.size()]
	if is_blank:
		details.text="Authored map | AREA009 media dependency only\n%d authored cells | %d authored exits | %d props\nSpawn: %s\nNative playtest pending."%[document.blank_cells.size(),document.new_exits.size(),document.composites.size(),"unset" if document.spawn.is_empty() else str(Vector2(document.spawn.x2,document.spawn.y2)/2)]
		return
	details.text+="\nMoved native actors: %d\nBorrowed floor cells: %d"%[document.get("actors",[]).size(),document.get("borrowed_tiles",[]).size()]

func _select_cell(x:int,y:int)->void:
	selector=Vector2i(x,y)
	if reverse_window!=null and reverse_window.visible:_preview_reverse_retaining()
	if spire_window!=null and spire_window.visible and spire_capture.button_pressed:_spire_add()
	if diagonal_window!=null and diagonal_window.visible:_preview_diagonal()
	if moving_window!=null and moving_window.visible:_preview_moving_footprint()
	if cabinet_window!=null and cabinet_window.visible:_preview_cabinet_footprint()
	if furniture_window!=null and furniture_window.visible:_preview_furniture_footprint()
	if cargo_window!=null and cargo_window.visible:_preview_cargo_footprint()
	if warehouse_window!=null and warehouse_window.visible:_preview_warehouse_footprint()
	if ship_window!=null and ship_window.visible:
		match ship_preview_mode:
			1:_preview_ship_winch()
			2:_preview_ship_cabin()
			3:_preview_ship_dock()
			_:_preview_shipyard()
	if lake_window!=null and lake_window.visible and lake_capture.selected!=0:
		_lake_add_point()
	if hedge_window!=null and hedge_window.visible and hedge_capture.button_pressed:
		_hedge_add_point()
		if hedge_path.text.contains(";"):_preview_hedge()
	if landscape_window!=null and landscape_window.visible and landscape_capture.button_pressed:
		landscape_fields.x.value=x;landscape_fields.y.value=y
	if terrace_window!=null and terrace_window.visible and terrace_capture.selected!=0:
		_terrace_add_point()
	if woodland_window!=null and woodland_window.visible and woodland_capture.button_pressed:
		_woodland_add_point()
		if woodland_path.text.contains(";"):_preview_woodland()
	if cavern_window!=null and cavern_window.visible and cavern_capture.button_pressed:
		_cavern_add_point()
		if cavern_path.text.contains(";"):_preview_cavern()
	if water_window!=null and water_window.visible and water_capture.button_pressed:
		_water_add_point()
		if water_path.text.contains(";"):_preview_water()
	if fence_window!=null and fence_window.visible and fence_capture.button_pressed:
		_fence_add_corner()
		if fence_path.text.contains(";"):_preview_fence()
	_inspect_selected_cell(x,y)

func _inspect_selected_cell(x:int,y:int)->void:
	var cell:=Codec.cell(grid.source,x,y)
	if not cell.ok:
		return
	details.text="Cell (%d, %d)\nTile descriptor: 0x%04X\nCell code: 0x%02X\nFour signed native corner heights" % [x,y,cell.tile,cell.code]
	var lift:=Codec.height_lift(grid.source,x,y)
	if lift!=0:details.text+="\nSecondary native height %+d (upper corners %s)"%[lift,str(cell.corners.map(func(z):return z+lift))]
	if cell.code==0x30:details.text+="\nCounter: blocked floor, interaction across counter."
	for row:Dictionary in document.get("borrowed_tiles",[]):
		if int(row.x)==x and int(row.y)==y:
			details.text+="\nBorrowed AREA%03d | descriptor %04X\nOriginal geometry / collision retained."%[row.area,row.offset]
			if row.has("join"):details.text+="\nSource-derived inner corner | second descriptor %04X | turn %d°\nCustom ONLINE floor only; both textures resolve from your disc."%[row.join[0],int(row.join[3])*90]
			break
	var program:Dictionary=grid.source.get("program",{})
	for exit_record:Dictionary in program.get("exits",[]):
		var dx:=x-int(exit_record.x)
		var dy:=y-int(exit_record.y)
		var hit:bool=(dx==0 and dy>=0 and dy<exit_record.span) if exit_record.mode else (dy==0 and dx>=0 and dx<exit_record.span)
		if hit:
			if exit_record.key==0xffff:
				details.text+="\nConditional exit #%d" % exit_record.id
				for choice:Dictionary in exit_record.choices:
					details.text+="\nAREA%03d (%0.1f,%0.1f) | %s" % [choice.area,float(int(choice.entry_x)>>7)/2.0,float(int(choice.entry_y)>>7)/2.0,"fallback" if choice.fallback else "flag %d:%d"%[choice.flag_row,choice.flag_bit]]
			else:
				details.text+="\nExit #%d -> AREA%03d (%0.1f,%0.1f)%s" % [exit_record.id,exit_record.key,float(int(exit_record.entry_x)>>7)/2.0,float(int(exit_record.entry_y)>>7)/2.0," | edited" if exit_record.get("edited",false) else ""]
	if grid.show_spawn_candidates:
		for spawn:Dictionary in program.get("setup_inventory",{}).get("records",[]):
			if spawn.has_all(["x","y"]) and int(spawn.x)==x and int(spawn.y)==y:
				details.text+="\nSetup 0x%08X | type %X" % [spawn.source_address,spawn.type]
				if spawn.has("scene_record"): details.text+=" | scene %04X" % spawn.scene_record
				if spawn.has("def_row"): details.text+=" | row %d" % spawn.def_row
				for condition in spawn.conditions: details.text+="\nCandidate: "+condition
	_refresh_scene_visibility(x,y)
	var interior:bool=x>0 and y>0 and x<grid.source.width-1 and y<grid.source.height-1
	for k in 4:
		corner_inputs[k].value=cell.corners[k]
		corner_inputs[k].editable=interior
	apply_button.disabled=not interior
	var original:=Codec.cell(source,x,y) if document.get("version",0)<7 else cell
	solid_button.disabled=not interior or original.code!=0 or original.tile==0
	if document.get("version",0)>=7:
		for input in corner_inputs:input.editable=interior and cell.tile!=0
		apply_button.disabled=not interior or cell.tile==0
		solid_button.disabled=not interior or cell.tile==0 or (cell.code&0xf0)==0xa0
		blank_spawn_button.disabled=not interior or cell.code!=0 or cell.tile==0
		blank_exit_button.disabled=not interior or (cell.code not in [0,0xc0,0xa1,0xa2,0xa3]) or cell.tile==0
		blank_remove_exit_button.disabled=(cell.code&0xf0)!=0xa0
	_update_region()
	if not region_move.is_empty():
		var offset:Vector2i=Vector2i(x,y)-region_move.origin
		grid.region.clear()
		var in_bounds:=true
		for p:Vector2i in region_move.selection:
			var target:=p+offset
			if target.x<1 or target.y<1 or target.x>=int(grid.source.width)-1 or target.y>=int(grid.source.height)-1:in_bounds=false;continue
			grid.region.append(target)
		status.text="Destination preview: Ctrl+V to move the entire selection; Esc cancels." if in_bounds else "Move destination crosses the map border. Select another anchor or press Esc."
		grid.queue_redraw()

func _refresh_scene_visibility(x:int,y:int)->void:
	scene_choice.clear()
	if int(document.get("version",0))<7 and source.area in [0,9,23]:
		for row:Dictionary in original_scene:
			if row.x!=x or row.y!=y or row.op not in [0,16,39]:continue
			var condition:int=source.bundle.decode_u16(row.offset)
			if condition==0x4000:continue
			var hidden:bool=document.get("scene_hidden",[]).has(row.offset)
			var kind:String={0:"Static part",16:"Animated part",39:"Billboard"}[row.op]
			scene_choice.add_item("%s %04X | %04X%s"%[kind,row.offset,condition," (hidden)" if hidden else ""])
			scene_choice.set_item_metadata(scene_choice.item_count-1,row.offset)
	scene_choice.disabled=scene_choice.item_count==0
	if not scene_choice.disabled:scene_choice.select(0)
	_sync_scene_visibility()

func _sync_scene_visibility()->void:
	scene_toggle.disabled=scene_choice.disabled or scene_choice.selected<0
	if scene_toggle.disabled:
		scene_toggle.text="Hide original scene object";return
	var offset:int=scene_choice.get_selected_metadata()
	scene_toggle.text="Restore original scene object" if document.get("scene_hidden",[]).has(offset) else "Hide original scene object"

func _toggle_scene_visibility()->void:
	if scene_toggle.disabled:return
	var offset:int=scene_choice.get_selected_metadata()
	var hide:bool=not document.get("scene_hidden",[]).has(offset)
	var result:=Codec.set_scene_hidden(document,source,offset,hide)
	if not result.ok:status.text=result.error;return
	var pos:=selector
	undo_stack.append(_history_state());redo_stack.clear()
	document=result.document;dirty=true
	_show_map();grid.selected=pos;_select_cell(pos.x,pos.y)
	for i in scene_choice.item_count:
		if int(scene_choice.get_item_metadata(i))==offset:scene_choice.select(i);break
	_sync_scene_visibility()
	status.text="Original draw record hidden; collision and scripts unchanged." if hide else "Original native visibility condition restored."

func _toggle_solid()->void:
	var current:=Codec.cell(grid.source,selector.x,selector.y)
	if not current.ok: return
	var result:=Codec.set_solid(document,source,selector.x,selector.y,current.code not in [0x10,0x30] if document.get("version",0)>=7 else current.code==0)
	if not result.ok:
		status.text=result.error
		return
	undo_stack.append(_history_state())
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
		grid.region=Codec.region_cells(region_anchor if region_anchor.x>=0 else selector,selector,region_mode.selected,int(brush_radius.value),grid.source.width,grid.source.height)
	grid.queue_redraw()

func _apply()->void:
	_apply_region(false)

func _apply_region(restore:bool)->void:
	if selector.x<=0 or selector.y<=0 or selector.x>=grid.source.width-1 or selector.y>=grid.source.height-1: return
	if region_mode.selected!=0 and region_anchor.x<0:
		status.text="Set a selection start before applying a rectangle or line."
		return
	var values:Array=[]
	for input in corner_inputs: values.append(int(input.value))
	var cells:=Codec.region_cells(region_anchor if region_anchor.x>=0 else selector,selector,region_mode.selected,int(brush_radius.value),grid.source.width,grid.source.height)
	var result:=Codec.edit_welded_region(document,source,cells,values,restore) if weld_corners.button_pressed else Codec.edit_region(document,source,cells,values,restore)
	if not result.ok:
		status.text=result.error
		return
	if result.document==document: return
	undo_stack.append(_history_state())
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


func _history_state()->Dictionary:
	return {"document":document.duplicate(true),"terrain_intent":terrain_intent.history_records(document)}

func _restore_history(entry:Dictionary)->void:
	document=entry.document
	terrain_intent.remember(document,entry.terrain_intent.duplicate(true))

func _undo()->void:
	region_move.clear()
	if undo_stack.is_empty():
		return
	redo_stack.append(_history_state())
	_restore_history(undo_stack.pop_back())
	dirty=true
	_show_map()

func _redo()->void:
	region_move.clear()
	if redo_stack.is_empty():
		return
	undo_stack.append(_history_state())
	_restore_history(redo_stack.pop_back())
	dirty=true
	_show_map()

func _save()->void:
	if path.is_empty():
		_choose_save()
	else:
		_save_to(path)

func _save_to(destination:String)->void:
	var to_save:Dictionary=document
	var migrating:=int(document.get("version",0))>=7 and int(document.target_area)==Codec.Blank.SLOT and destination.get_file().to_upper()=="AREA%03d.EMI"%Codec.Blank.CUSTOM_SLOT
	if migrating:
		var migrated:=Codec.Blank.migrate_to_custom(document,source)
		if not migrated.ok:status.text=migrated.error;return
		to_save=migrated.document
	var baked:Dictionary=to_save
	if auto_shade_enabled and int(to_save.get("target_area",-1))==200:
		var compiled:=Codec.materialize(to_save,source)
		if not compiled.ok:status.text=compiled.error;return
		var shade:=object_shade.derive(to_save,source,compiled)
		if not shade.ok:status.text=shade.error;return
		baked=shade.document
	var paired:=object_shade.prepare_sidecar(destination,media_root,to_save,baked,auto_shade_enabled,sculpt_texture.export_rows(),terrain_intent.export_rows())
	if not paired.ok:status.text=paired.error;return
	var result:=Codec.save_document(destination,media_root,baked,source)
	if not result.ok:
		status.text=result.error
		return
	if migrating:
		document=to_save;undo_stack.clear();redo_stack.clear()
	path=ProjectSettings.globalize_path(destination).replace("\\","/").simplify_path()
	dirty=false
	preferences.remember_document(destination)
	if not last_recovery.is_empty():
		preferences.forget_recovery(last_recovery.backup)
		last_recovery={}
	recovery_digest=""
	_show_map()
	status.text="Saved reference-only override: "+destination.get_file()

func _load_override(location:String,remember:bool=true)->bool:
	if actor_dialog!=null: actor_dialog.hide()
	if exit_dialog!=null:exit_dialog.hide()
	var file:=FileAccess.open(location,FileAccess.READ)
	if file==null or file.get_length()>4*1024*1024:
		status.text="Invalid file size."
		return false
	var parsed:Variant=JSON.parse_string(file.get_as_text())
	if not parsed is Dictionary or not Codec.integer(parsed.get("target_area"),0,Codec.Blank.CUSTOM_SLOT) or not Codec.Blank.IDs.valid(int(parsed.target_area)):
		status.text="Not a supported override."
		return false
	var original:=Codec.read_original(media_root,Codec.Blank.IDs.carrier(int(parsed.target_area)))
	if not original.ok:
		status.text=original.error
		return false
	var loaded:=Codec.load_document(location,original)
	if not loaded.ok:
		status.text=loaded.error
		return false
	region_move.clear();source=original
	var restored:=object_shade.load_base(location,loaded.document,source)
	document=restored.document if restored.ok else loaded.document
	sculpt_texture.restore(document,restored.get("sculpt_relief",[]))
	terrain_intent.restore(document,source,restored.get("ground_intent",[]))
	auto_shade_enabled=OS.get_environment("BOF3_EDITOR_AUTO_SHADE")!="0" and bool(restored.get("enabled",true))
	path=ProjectSettings.globalize_path(location).replace("\\","/").simplify_path()
	dirty=false
	last_recovery={};recovery_digest=""
	if remember:preferences.remember_document(location)
	undo_stack.clear()
	redo_stack.clear()
	areas.select(int(source.area))
	_show_map()
	status.text="Opened and validated reference-only override." if restored.ok else str(restored.error)
	return true

var diagnostics_window:Window
func _validate_document()->void:
	if source.is_empty():status.text="Select original media and an area first.";return
	if not is_instance_valid(diagnostics_window):
		diagnostics_window=preload("res://map_diagnostics_window.gd").new()
		add_child(diagnostics_window)
		diagnostics_window.refresh_requested.connect(_validate_document)
		diagnostics_window.navigate_requested.connect(_diagnostics_navigate)
		diagnostics_window.highlight_requested.connect(_diagnostics_highlight)
	var merged:=Codec.materialize(document,source)
	var marks:=_construction_marks(document,merged.bundle) if merged.ok else {}
	if merged.ok and cross_blend_live_enabled:
		cross_blend_junctions=CrossPairs.audit(document,source,merged,_active_cross_pairs());cross_blend_junction_doc=document
		marks.merge(cross_blend_junctions,false);grid.construction_issue_marks=marks;grid.queue_redraw()
	var report:=preload("res://map_diagnostics.gd").collect(document,source,merged,marks)
	diagnostics_window.set_report(report)
	status.text=report.summary
	diagnostics_window.popup_centered()

func _diagnostics_navigate(p:Vector2i)->void:
	if not Codec.cell(grid.source,p.x,p.y).ok:return
	# Do not dispatch a builder's capture signal or commit a canvas stroke.
	diagnostics_window.hide()
	selector=p;grid.selected=p
	_inspect_selected_cell(p.x,p.y)
	grid.center_on(Vector2(p)+Vector2(0.5,0.5))

func _diagnostics_highlight(cells:Dictionary,enabled:bool)->void:
	grid.diagnostic_issue_marks=cells
	if enabled:grid.show_construction_issues=true
	grid.queue_redraw()

func _show_mod_stack()->void:
	if media_root.is_empty():status.text="Choose original media first.";return
	if mod_stack_window==null:
		mod_stack_window=preload("res://mod_stack.gd").new()
		add_child(mod_stack_window)
		mod_stack_window.playtest_requested.connect(_launch_mod_stack)
		mod_stack_window.open_requested.connect(func(path:String):_guard(func():_load_override(path)))
	var hint:=ProjectSettings.globalize_path("user://mods")
	DirAccess.make_dir_recursive_absolute(hint)
	mod_stack_window.configure(media_root,hint,preferences)
	mod_stack_window.popup_centered()

func _launch_mod_stack(mods_root:String,order:Array,preview_area:int,start_blank:bool)->void:
	if playtest_busy or playtest.active():status.text="Stop the existing private playtest first.";return
	var game:=OS.get_executable_path().get_base_dir().path_join("runtime/BOF3-Online-Playtest.exe")
	if not FileAccess.file_exists(game):status.text="The matching native ONLINE runtime is not installed beside the editor.";return
	playtest_busy=true
	status.text="Starting private mod-stack server and two native clients..."
	var root_path:=ProjectSettings.globalize_path("user://playtests/"+Crypto.new().generate_random_bytes(12).hex_encode())
	var result:=await playtest.launch_stack(get_tree(),game,root_path,media_root,mods_root,order,preview_area,start_blank)
	playtest_busy=false
	status.text="Private mod-stack playtest ready. Create two isolated test accounts." if result.ok else str(result.error)
	if result.ok:mod_stack_window.hide()

func _launch_playtest()->void:
	if document.get("version",0)>=7 and (document.spawn.is_empty() or document.new_exits.is_empty()):status.text="Set an authored spawn and at least one exit before ONLINE playtest.";return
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
	var result:=await playtest.launch(get_tree(),game,root_path,media_root,(auto_shade_result.document if auto_shade_enabled and auto_shade_result.get("ok",false) else document).duplicate(true),source)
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

func _show_zone_settings()->void:
	if document.get("version",0)<7:
		status.text="Encounter/BGM settings currently apply to authored blank areas only."
		return
	if zone_window==null:
		zone_window=Window.new()
		zone_window.title="Native encounter zones and field BGM references"
		zone_window.size=Vector2i(760,550)
		zone_window.close_requested.connect(func():zone_window.hide())
		add_child(zone_window)
		var box:=VBoxContainer.new()
		box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
		zone_window.add_child(box)
		var help:=Label.new()
		help.text="Rates: 0 = safe; 1 = rare; 2 = native Cedar Woods; 6 = frequent. Music uses only an original disc area cue."
		help.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(help)
		var defaults:=HBoxContainer.new();box.add_child(defaults)
		var label:=Label.new();label.text="Default encounter rate";defaults.add_child(label)
		zone_default=SpinBox.new();zone_default.min_value=0;zone_default.max_value=6;defaults.add_child(zone_default)
		label=Label.new();label.text="Field cue";defaults.add_child(label)
		zone_music=OptionButton.new()
		zone_music.add_item("Inherit original",0)
		for id in [1,9,10,23]:zone_music.add_item("AREA%03d original"%id,id)
		defaults.add_child(zone_music)
		_button(defaults,"Apply defaults",func():_apply_zone_settings(0))
		zone_list=ItemList.new();zone_list.size_flags_vertical=Control.SIZE_EXPAND_FILL;box.add_child(zone_list)
		zone_list.item_selected.connect(_select_zone)
		var ranges:=HBoxContainer.new();box.add_child(ranges)
		for key in ["Min X","Min Y","Max X","Max Y"]:
			label=Label.new();label.text=key;ranges.add_child(label)
			var field:=SpinBox.new();field.min_value=1;field.max_value=88 if key.ends_with("X") else 48
			field.custom_minimum_size.x=62;ranges.add_child(field);zone_bounds.append(field)
		label=Label.new();label.text="Rate";ranges.add_child(label)
		zone_rate=SpinBox.new();zone_rate.min_value=0;zone_rate.max_value=6;ranges.add_child(zone_rate)
		var actions:=HBoxContainer.new();box.add_child(actions)
		_button(actions,"Use selection",_zone_use_selection)
		_button(actions,"Add rectangle",func():_apply_zone_settings(1))
		_button(actions,"Replace selected",func():_apply_zone_settings(2))
		_button(actions,"Remove selected",func():_apply_zone_settings(3))
		_button(actions,"Restore native",func():_apply_zone_settings(4))
		zone_status=Label.new();zone_status.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(zone_status)
	_refresh_zone_settings()
	_zone_use_selection()
	grid.show_zones=true;grid.queue_redraw()
	zone_window.popup_centered()

func _refresh_zone_settings()->void:
	for i in 4:zone_bounds[i].max_value=(grid.source.width if i%2==0 else grid.source.height)-2
	var config:Dictionary=document.get("zone_settings",Codec.Blank.default_settings())
	zone_default.value=int(config.rate)
	var id:=0 if int(config.music_area)<0 else int(config.music_area)
	zone_music.select(zone_music.get_item_index(id))
	zone_list.clear()
	for z:Dictionary in config.zones:
		zone_list.add_item("(%d,%d) to (%d,%d)  |  %s"%[z.x0,z.y0,z.x1,z.y1,"Safe (no encounters)" if int(z.rate)==0 else "Encounter rate %d"%int(z.rate)])
	zone_status.text="Rectangles override the default cadence; original native enemy formations remain in use."

func _select_zone(index:int)->void:
	var zones:Array=document.get("zone_settings",{}).get("zones",[])
	if index<0 or index>=zones.size():return
	var z:Dictionary=zones[index]
	for i in 4:zone_bounds[i].value=int(z[["x0","y0","x1","y1"][i]])
	zone_rate.value=int(z.rate)

func _zone_use_selection()->void:
	if selector.x<1 or selector.y<1:return
	var low:=selector;var high:=selector
	for pos:Vector2i in grid.region:low=low.min(pos);high=high.max(pos)
	for i in 4:zone_bounds[i].value=[low.x,low.y,high.x,high.y][i]

func _apply_zone_settings(action:int)->void:
	if document.get("version",0)<7:return
	var config:Dictionary=document.get("zone_settings",Codec.Blank.default_settings()).duplicate(true)
	config.rate=int(zone_default.value);config.music_area=-1 if zone_music.get_selected_id()==0 else zone_music.get_selected_id()
	var selected:=zone_list.get_selected_items()
	var index:=-1 if selected.is_empty() else int(selected[0])
	if action in [2,3] and index<0:zone_status.text="Select a rectangle first.";return
	if action in [1,2]:
		var z:Dictionary={}
		for i in 4:z[["x0","y0","x1","y1"][i]]=int(zone_bounds[i].value)
		z.rate=int(zone_rate.value)
		if action==1:config.zones.append(z)
		else:config.zones[index]=z
	elif action==3:config.zones.remove_at(index)
	var result:=Codec.Blank.set_settings(document,source,config,action==4)
	if not result.ok:zone_status.text=result.error;return
	var checked:=Codec.materialize(result.document,source)
	if not checked.ok:zone_status.text=checked.error;return
	if document==result.document:return
	undo_stack.append(_history_state());redo_stack.clear()
	document=result.document;dirty=true;_show_map()
	zone_status.text="Native settings updated. Save and restart the private ONLINE playtest."

func _write_recovery(force:bool=false)->void:
	if not dirty or document.is_empty() or not source.get("ok",false):return
	var digest:=Recovery.fingerprint(document,path)
	if digest==recovery_digest and not force:return
	var result:=Recovery.write(document,source,media_root,path,preferences.recovery_workspace(),sculpt_texture.export_rows(),auto_shade_enabled,terrain_intent.export_rows())
	if not result.ok:
		if force:status.text=result.error
		return
	last_recovery=result.entry
	preferences.remember_recovery(last_recovery)
	recovery_digest=digest

func _show_recent()->void:
	if media_root.is_empty():status.text="Select original media first.";return
	if recent_window==null:
		recent_window=Window.new()
		recent_window.title="Recent AREA documents and recovery"
		recent_window.size=Vector2i(850,520)
		recent_window.close_requested.connect(func():recent_window.hide())
		add_child(recent_window)
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);recent_window.add_child(box)
		var label:=Label.new();label.text="Recently opened or saved documents";box.add_child(label)
		recent_list=ItemList.new();recent_list.size_flags_vertical=Control.SIZE_EXPAND_FILL;box.add_child(recent_list)
		_button(box,"Open selected recent document",_open_recent_document)
		label=Label.new();label.text="Recoverable unsaved drafts";box.add_child(label)
		recovery_list=ItemList.new();recovery_list.size_flags_vertical=Control.SIZE_EXPAND_FILL;box.add_child(recovery_list)
		_button(box,"Recover selected draft",_open_recovery_document)
		label=Label.new();label.text="Recovery opens a validated unsaved copy. It never overwrites the original automatically.";box.add_child(label)
	_refresh_recent()
	recent_window.popup_centered()

func _refresh_recent()->void:
	recent_list.clear();recovery_list.clear()
	for location:String in preferences.recent_documents():
		var i:=recent_list.add_item(location)
		recent_list.set_item_metadata(i,location)
	for entry:Dictionary in preferences.recovery_entries():
		var label:String=entry.get("original","")
		if label.is_empty():label="Unsaved AREA%03d"%int(entry.area)
		var i:=recovery_list.add_item(label+"  |  "+Time.get_datetime_string_from_unix_time(int(entry.time)))
		recovery_list.set_item_metadata(i,entry)

func _open_recent_document()->void:
	var selected:=recent_list.get_selected_items()
	if selected.is_empty():return
	var location:String=recent_list.get_item_metadata(selected[0])
	recent_window.hide();_guard(func():_load_override(location))

func _open_recovery_document()->void:
	var selected:=recovery_list.get_selected_items()
	if selected.is_empty():return
	var entry:Dictionary=recovery_list.get_item_metadata(selected[0])
	recent_window.hide();_guard(func():_recover_entry(entry))

func _recover_entry(entry:Dictionary)->bool:
	if not _load_override(str(entry.backup),false):return false
	# The backup was fingerprint-validated against current source media.
	# Keep the recovered state dirty and retain the intended authoring path,
	# never replace the original except on the editor's explicit Save action.
	path=str(entry.get("original",""))
	dirty=true;last_recovery=entry.duplicate(true)
	recovery_digest=Recovery.fingerprint(document,path)
	_show_map()
	status.text="Recovered unsaved draft. Save or Save As to keep the edits."
	return true

func _unhandled_key_input(event:InputEvent)->void:
	if not event is InputEventKey or not event.pressed or event.echo:return
	if event.keycode==KEY_ESCAPE and not region_move.is_empty():_cancel_region_move();get_viewport().set_input_as_handled();return
	if not event.ctrl_pressed:return
	match event.keycode:
		KEY_S:
			if event.shift_pressed:_choose_save()
			else:_save()
		KEY_O:_choose_open()
		KEY_C:_copy_region()
		KEY_X:_cut_region()
		KEY_V:_paste_region()
		KEY_Z:
			if event.shift_pressed:_redo()
			else:_undo()
		KEY_Y:_redo()
		_:return
	get_viewport().set_input_as_handled()

func _prefab_source()->Dictionary:
	if source.get("ok",false) and int(source.area)==9:return source
	return Codec.read_original(media_root,9) if not media_root.is_empty() else {}

func _ensure_prefabs()->void:
	if prefab_window==null:
		prefab_window=Window.new();prefab_window.visible=false;prefab_window.title="Reusable construction prefabs";prefab_window.size=Vector2i(850,475);add_child(prefab_window)
		DirAccess.make_dir_recursive_absolute(preferences.prefab_library())
		prefab_window.close_requested.connect(prefab_window.hide)
		var margin:=MarginContainer.new();margin.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);prefab_window.add_child(margin)
		for side in ["left","right","top","bottom"]:margin.add_theme_constant_override("margin_"+side,12)
		var box:=VBoxContainer.new();box.add_theme_constant_override("separation",8);margin.add_child(box)
		var help:=Label.new();help.text="Save a complete construction region, including floor art, elevation, retaining walls, collision and whole objects. Select a surrounding margin; spawn, actors, exits and scripts are never copied.";help.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(help)
		var controls:=HBoxContainer.new();box.add_child(controls)
		prefab_name=LineEdit.new();prefab_name.placeholder_text="Prefab name";prefab_name.text="New construction";prefab_name.size_flags_horizontal=Control.SIZE_EXPAND_FILL;controls.add_child(prefab_name)
		_button(controls,"Capture selected rectangle",_capture_prefab)
		_button(controls,"Save prefab",_choose_prefab_save)
		var search_row:=HBoxContainer.new();box.add_child(search_row)
		prefab_search=LineEdit.new();prefab_search.placeholder_text="Search saved prefabs";prefab_search.clear_button_enabled=true;prefab_search.size_flags_horizontal=Control.SIZE_EXPAND_FILL;search_row.add_child(prefab_search);prefab_search.text_changed.connect(func(_v):_refresh_prefabs())
		_button(search_row,"Refresh",_refresh_prefabs);_button(search_row,"Open prefab file",_choose_prefab_open)
		var split:=HSplitContainer.new();split.size_flags_vertical=Control.SIZE_EXPAND_FILL;box.add_child(split)
		prefab_list=ItemList.new();prefab_list.custom_minimum_size.x=250;prefab_list.size_flags_horizontal=Control.SIZE_EXPAND_FILL;split.add_child(prefab_list)
		prefab_preview=Grid.new();prefab_preview.custom_minimum_size=Vector2(420,250);prefab_preview.size_flags_horizontal=Control.SIZE_EXPAND_FILL;prefab_preview.mouse_filter=Control.MOUSE_FILTER_IGNORE;prefab_preview.clip_contents=true;prefab_preview.isometric=true;prefab_preview.comparison_clean=true;prefab_preview.show_collision=false;prefab_preview.show_spawn_candidates=false;prefab_preview.set_process(false);split.add_child(prefab_preview)
		prefab_list.item_activated.connect(func(_i):_load_selected_prefab())
		var actions:=HBoxContainer.new();box.add_child(actions)
		_button(actions,"Load selected prefab",_load_selected_prefab)
		prefab_place_button=_button(actions,"Place at selected map cell",_place_prefab)
		prefab_stamp_button=_button(actions,"Activate canvas stamp",_activate_prefab_stamp)
		var elevation:=HBoxContainer.new();box.add_child(elevation)
		prefab_align=CheckBox.new();prefab_align.text="Match anchor terrain height";prefab_align.tooltip_text="Align the captured upper-left cell corner to the destination corner.";elevation.add_child(prefab_align)
		var zlabel:=Label.new();zlabel.text="Additional signed elevation:";elevation.add_child(zlabel)
		prefab_z=SpinBox.new();prefab_z.min_value=-255;prefab_z.max_value=255;prefab_z.step=1;elevation.add_child(prefab_z)
		var rotation:=HBoxContainer.new();box.add_child(rotation)
		var rlabel:=Label.new();rlabel.text="Placement rotation:";rotation.add_child(rlabel)
		prefab_orientation=OptionButton.new()
		for angle in ["0°","90° clockwise","180°","270° clockwise"]:prefab_orientation.add_item(angle)
		rotation.add_child(prefab_orientation)
		prefab_fixed_ground=CheckBox.new();prefab_fixed_ground.text="Keep ground texture direction";prefab_fixed_ground.tooltip_text="Explicit world-aligned floor art; geometry still rotates. Disable to require exact rotated native UVs.";rotation.add_child(prefab_fixed_ground)
		prefab_orientation.item_selected.connect(func(_i):_reorient_prefab());prefab_fixed_ground.toggled.connect(func(_v):_reorient_prefab())
		prefab_hover_timer=Timer.new();prefab_hover_timer.one_shot=true;prefab_hover_timer.wait_time=0.22;add_child(prefab_hover_timer);prefab_hover_timer.timeout.connect(_verify_prefab_hover)
		grid.mouse_exited.connect(func():if grid.tool_mode==25:_prefab_hover(Vector2i(-1,-1)))
		prefab_hint=Label.new();prefab_hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(prefab_hint)
		prefab_save_dialog=_dialog(FileDialog.FILE_MODE_SAVE_FILE,"Save reference-only construction prefab")
		prefab_save_dialog.filters=PackedStringArray(["*.bof3prefab.json ; Construction prefab"]);prefab_save_dialog.file_selected.connect(_save_prefab_to)
		prefab_open_dialog=_dialog(FileDialog.FILE_MODE_OPEN_FILE,"Load reference-only construction prefab")
		prefab_open_dialog.filters=PackedStringArray(["*.bof3prefab.json ; Construction prefab"]);prefab_open_dialog.file_selected.connect(_load_prefab_from)
func _show_prefabs()->void:
	_ensure_prefabs()
	_refresh_prefabs();_reorient_prefab();prefab_window.popup_centered()

func _select_palette_prefab(ref:Dictionary)->void:
	_ensure_prefabs()
	var file:String=ref.path
	if prefab_current_path!=file or prefab_current_modified!=FileAccess.get_modified_time(file) or prefab_current.is_empty():
		if not _load_prefab_from(file,true):
			if grid.tool_mode==25:tool_selector.select(0);_set_canvas_tool(0)
			place_selected_button.disabled=true
			asset_status.text=prefab_hint.text;status.text=prefab_hint.text
			return
	if _active_prefab().is_empty() or prefab_preview_key.is_empty():
		if grid.tool_mode==25:tool_selector.select(0);_set_canvas_tool(0)
		asset_status.text=prefab_hint.text;status.text=prefab_hint.text
		return
	_activate_prefab_stamp()
	asset_status.text=prefab_hint.text+"\nClick the map to place; Prefab options adjusts rotation and elevation."
	asset_status.tooltip_text=ref.path

func _refresh_prefabs()->void:
	if prefab_list==null:return
	prefab_list.clear()
	_scan_prefab_palette()
	var query:=prefab_search.text.strip_edges().to_lower()
	for file:String in prefab_palette_files:
		var label:=file.get_file().trim_suffix(Prefab.EXTENSION)
		if not query.is_empty() and not label.to_lower().contains(query):continue
		var index:=prefab_list.add_item(label)
		prefab_list.set_item_metadata(index,file)

func _active_prefab()->Dictionary:
	return prefab_oriented if not prefab_oriented.is_empty() else prefab_current if prefab_rotation_error.is_empty() else {}

func _reorient_prefab()->void:
	if grid.tool_mode==25:grid.clear_placement_ghost()
	prefab_oriented.clear();prefab_rotation_error=""
	if not prefab_current.is_empty() and prefab_orientation.selected>0:
		var r:=Prefab.rotated(prefab_current,_prefab_source(),prefab_orientation.selected,prefab_fixed_ground.button_pressed)
		if r.ok:prefab_oriented=r.prefab
		else:prefab_rotation_error=str(r.error)
	prefab_hover_cell=Vector2i(-1,-1);prefab_hover_result.clear()
	_prefab_summary()

func _prefab_summary()->void:
	if prefab_current.is_empty():
		prefab_hint.text="Capture a rectangle in a custom map or load a saved prefab.";prefab_place_button.disabled=true;prefab_stamp_button.disabled=true;return
	if not prefab_rotation_error.is_empty():
		prefab_hint.text=prefab_rotation_error;prefab_place_button.disabled=true;prefab_stamp_button.disabled=true
		prefab_preview.source={};prefab_preview.queue_redraw();prefab_preview_key="";return
	var active:=_active_prefab();var d:Dictionary=active.document
	var reverse_count:=Prefab.reverse_count(d)
	var fixtures:=preload("res://moving_fixture_builder.gd").placed(d,_prefab_source().media_root)
	prefab_hint.text="%s | %d x %d | %d floors, %d retaining faces, %d complete objects, %d native fixtures. Select the upper-left destination cell."%[active.name,active.width,active.height,d.blank_cells.size(),d.get("wall_tiles",[]).size()+reverse_count,d.composites.size()-reverse_count,fixtures.size()]
	prefab_place_button.disabled=false;prefab_stamp_button.disabled=false
	_refresh_prefab_preview()

func _refresh_prefab_preview()->void:
	var s:=_prefab_source()
	if not s.get("ok",false):return
	var active:=_active_prefab()
	if active.is_empty():return
	var key:=str(s.source_sha256)+":"+Codec.sha256(JSON.stringify(active.document,"",true,true).to_utf8_buffer())
	if key==prefab_preview_key:return
	var checked:=Prefab.validate(active,s)
	if not checked.ok:prefab_preview_key="";prefab_hint.text=checked.error;prefab_place_button.disabled=true;prefab_stamp_button.disabled=true;return
	var merged:Dictionary=checked.materialized;var display:=Codec.Blank.layout(active.document,s)
	display.bundle=merged.bundle;display.original_bundle=s.bundle;display.borrowed=merged.borrowed;display.borrowed_floors=merged.borrowed_floors;display.construction_groups=merged.get("construction_groups",[]);display.blank_draft=true
	prefab_preview.display(display);prefab_preview.set_process(prefab_preview.contains_animation or prefab_preview.contains_palette_cycle);prefab_preview.call_deferred("fit_map");prefab_preview_key=key

func _capture_prefab()->void:
	if selector.x<0:prefab_hint.text="Select a construction rectangle in the custom map.";return
	var points:Array[Vector2i]=grid.region.duplicate()
	if points.is_empty():points.append(selector)
	var r:=Prefab.capture(document,source,points,prefab_name.text,terrain_intent.state)
	if not r.ok:prefab_hint.text=r.error;return
	prefab_current=r.prefab;prefab_current_path="";prefab_current_modified=0;prefab_orientation.select(0);_reorient_prefab()

func _choose_prefab_save()->void:
	if prefab_current.is_empty():prefab_hint.text="Capture or load a prefab first.";return
	var folder:=preferences.prefab_library();DirAccess.make_dir_recursive_absolute(folder)
	prefab_save_dialog.current_dir=folder
	prefab_save_dialog.current_file=prefab_name.text.strip_edges().validate_filename()+Prefab.EXTENSION
	prefab_save_dialog.popup_centered_ratio(0.7)

func _save_prefab_to(file:String)->void:
	if prefab_current.is_empty():return
	var d:=prefab_current.duplicate(true);d.name=prefab_name.text.strip_edges()
	var r:=Prefab.save_file(d,_prefab_source(),file)
	if not r.ok:prefab_hint.text=r.error;return
	prefab_current=d;prefab_current_path=file;prefab_current_modified=FileAccess.get_modified_time(file)
	_refresh_prefabs();_reorient_prefab();prefab_hint.text+=" Saved."
	if asset_category.selected in [0,12]:_filter_assets()

func _choose_prefab_open()->void:
	prefab_open_dialog.current_dir=preferences.prefab_library()
	prefab_open_dialog.popup_centered_ratio(0.7)

func _load_selected_prefab()->void:
	var selected:=prefab_list.get_selected_items()
	if not selected.is_empty():_load_prefab_from(str(prefab_list.get_item_metadata(selected[0])))

func _load_prefab_from(file:String,keep_orientation:bool=false)->bool:
	var s:=_prefab_source()
	if not s.get("ok",false):prefab_hint.text="Choose original media first to verify the prefab.";return false
	var r:=Prefab.load_file(file,s)
	if not r.ok:prefab_hint.text=r.error;return false
	prefab_current=r.prefab;prefab_current_path=file;prefab_current_modified=FileAccess.get_modified_time(file)
	prefab_name.text=prefab_current.name
	if not keep_orientation:prefab_orientation.select(0)
	_reorient_prefab()
	return true

func _prefab_offset(pos:Vector2i)->int:
	var offset:=int(prefab_z.value) if prefab_z!=null else 0
	if prefab_align!=null and prefab_align.button_pressed and prefab_preview.source.get("ok",false):
		var a:=Codec.cell(prefab_preview.source,1,1)
		var b:=Codec.cell(grid.source,pos.x,pos.y)
		if a.ok and b.ok:offset+=int(b.corners[0])-int(a.corners[0])
	return offset

func _activate_prefab_stamp()->void:
	if _active_prefab().is_empty():return
	prefab_hover_timer.stop()
	prefab_hover_cell=Vector2i(-1,-1);prefab_hover_result.clear()
	grid.object_preview.clear();grid.paint_invalid.clear();grid.queue_redraw()
	prefab_window.hide();tool_selector.select(25);_set_canvas_tool(25)

func _prefab_preview_color(pos:Vector2i,color:Color)->void:
	grid.object_preview.clear();grid.paint_invalid.clear()
	if pos.x>=0 and not _active_prefab().is_empty():
		var dims:=Vector2i(int(grid.source.width),int(grid.source.height))
		for y in range(pos.y,mini(dims.y,pos.y+int(_active_prefab().height))):
			for x in range(pos.x,mini(dims.x,pos.x+int(_active_prefab().width))):
				grid.object_preview[Vector2i(x,y)]=color
	grid.queue_redraw()

func _prefab_hover(pos:Vector2i)->void:
	if _active_prefab().is_empty() or prefab_hover_timer==null:return
	if pos==prefab_hover_cell:return
	prefab_hover_cell=pos;prefab_hover_result.clear();prefab_hover_timer.stop()
	_prefab_preview_color(pos,Color(0.95,0.65,0.1,0.32))
	if pos.x<0:grid.clear_placement_ghost();return
	# The library view already compiled and verified this exact oriented
	# construction. Reuse its real render data; mouse motion only moves it.
	if not prefab_preview_key.is_empty() and prefab_preview.source.get("ok",false):
		grid.show_placement_ghost(prefab_preview.source,Vector2i.ONE,pos,_prefab_offset(pos),prefab_preview_key)
	else:grid.clear_placement_ghost()
	var dims:=Codec.Blank.dimensions(document,source)
	if pos.x<1 or pos.y<1 or pos.x+int(_active_prefab().width)>dims.x-1 or pos.y+int(_active_prefab().height)>dims.y-1:
		_prefab_preview_color(pos,Color(0.95,0.15,0.15,0.43));status.text="Prefab would cross the native map border.";return
	status.text="Checking %s footprint at %s."%[_active_prefab().name,str(pos)]
	prefab_hover_timer.start()

func _verify_prefab_hover()->void:
	if grid.tool_mode!=25 or prefab_hover_cell.x<0 or _active_prefab().is_empty():return
	var pos:=prefab_hover_cell
	prefab_hover_result=Prefab.paste(document,source,_active_prefab(),pos,_prefab_offset(pos))
	var advisory:bool=not prefab_hover_result.ok and ["overlap","protect","intersect","foundation","occupied"].any(func(word):return word in str(prefab_hover_result.error).to_lower())
	_prefab_preview_color(pos,Color(0.12,0.88,0.55,0.36) if prefab_hover_result.ok else Color(0.95,0.65,0.1,0.40) if advisory else Color(0.95,0.15,0.15,0.43))
	status.text="Ready: %s, elevation offset %+d. Click to place."%[_active_prefab().name,_prefab_offset(pos)] if prefab_hover_result.ok else ("Advisory: click to review. "+str(prefab_hover_result.error) if advisory else str(prefab_hover_result.error))

func _stamp_prefab_at(pos:Vector2i)->void:
	if _active_prefab().is_empty() or pos.x<0:status.text="Load a prefab and select the destination anchor.";return
	if prefab_hover_timer!=null:prefab_hover_timer.stop()
	var r:=Prefab.paste(document,source,_active_prefab(),pos,_prefab_offset(pos))
	if not r.ok and int(document.get("target_area",-1))==200:
		var reason:String=r.error
		var free:=document.duplicate(true);free.artistic_override=true;free.design_override=true
		var alternative:=Prefab.paste(free,source,_active_prefab(),pos,_prefab_offset(pos))
		if alternative.ok:
			alternative.document.erase("design_override")
			selector=pos;_accept_advisory(alternative,reason);return
	if not r.ok:
		prefab_hint.text=r.error;status.text=r.error
		if grid.tool_mode==25:_prefab_preview_color(pos,Color(0.95,0.15,0.15,0.43))
		return
	selector=pos;_accept_blank(r)
	var reverse_count:int=r.get("reverse_walls",0)
	prefab_hint.text="Placed %d floors, %d retaining faces and %d whole objects in one undo step."%[r.floors,r.walls+reverse_count,r.objects-reverse_count]
	status.text=prefab_hint.text
	prefab_hover_cell=Vector2i(-1,-1);prefab_hover_result.clear()
	grid.object_preview.clear();grid.queue_redraw()

func _place_prefab()->void:
	_stamp_prefab_at(selector)
func _region_points()->Array[Vector2i]:
	var points:Array[Vector2i]=grid.region.duplicate()
	if points.is_empty() and selector.x>=0:points.append(selector)
	return points

func _copy_region()->void:
	if not region_move.is_empty():status.text="Place or cancel the pending move before editing another region.";return
	var points:=_region_points()
	if points.is_empty():return
	var result:=RegionClipboard.capture(document,source,points)
	if not result.ok:status.text=result.error;return
	var low:=points[0]
	for p:Vector2i in points:low=low.min(p)
	result.terrain_intent=terrain_intent.capture_region(document,source,result,low)
	region_move.clear();region_clipboard=result
	status.text="Copied %d floors, %d objects, %d retaining faces, %d effect records and %d traversal/width refs. Select a blank-map paste anchor."%[result.cells.size(),result.props.size(),result.get("walls",0),result.get("effects",0),int(result.get("walk",0))+int(result.get("width",0))]

func _cancel_region_move()->void:
	if region_move.is_empty():return
	region_move.clear();_update_region();grid.queue_redraw();status.text="Region move cancelled. No map data changed."

func _move_region()->void:
	if not region_move.is_empty():status.text="Place or cancel the pending move before editing another region.";return
	var points:=_region_points()
	if points.is_empty():status.text="Select the construction to move.";return
	var result:=RegionClipboard.Construction.extract(document,source,points)
	if not result.ok:status.text=result.error;return
	tool_selector.select(0);_set_canvas_tool(0)
	region_move={"selection":points.duplicate(),"origin":result.anchor,"document":document.duplicate(true),"path":path,"sha":source.source_sha256,"terrain_intent":terrain_intent.capture_region(document,source,result.clip,result.anchor)}
	status.text="Move ready: select the new upper-left anchor, then use Paste region (Ctrl+V). Esc cancels. Nothing removed yet."

func _remove_region(cut:bool)->void:
	if not region_move.is_empty():status.text="Place or cancel the pending move before editing another region.";return
	var points:=_region_points()
	if points.is_empty():status.text="Select a region first.";return
	var result:=RegionClipboard.Construction.extract(document,source,points)
	if not result.ok:status.text=result.error;return
	region_move.clear()
	if cut:
		region_clipboard=result.clip
		region_clipboard.terrain_intent=terrain_intent.capture_region(document,source,result.clip,result.anchor)
		tool_selector.select(0);_set_canvas_tool(0)
	undo_stack.append(_history_state());redo_stack.clear()
	document=result.document;dirty=true;_show_map()
	status.text="%s %d floors, %d objects, %d retaining faces, %d effect records. One undo."%["Cut" if cut else "Deleted",result.cells,result.props,result.walls,result.effects]
	if cut:status.text+=" Select a paste anchor (Ctrl+V)."
	if not str(result.warning).is_empty():status.text+=" "+result.warning

func _cut_region()->void:
	_remove_region(true)

func _delete_region()->void:
	_remove_region(false)

func _paste_region()->void:
	if selector.x<0:status.text="Select the new upper-left paste anchor.";return
	var moving:=not region_move.is_empty()
	if moving and (region_move.document!=document or region_move.path!=path or region_move.sha!=source.source_sha256):
		region_move.clear();status.text="Move cancelled because the draft changed. Select the region again.";return
	var result:=_attempt_construction(func(draft:Dictionary):return RegionClipboard.Construction.move_region(draft,source,region_move.selection,selector) if moving else RegionClipboard.paste(draft,source,region_clipboard,selector))
	if not result.ok:status.text=result.error;return
	var carrier:Dictionary=region_move if moving else region_clipboard
	var selection:Dictionary=carrier.get("terrain_intent",{})
	if not selection.is_empty():
		result.terrain_transfer={"clip":selection,"anchor":selector,"removed":region_move.get("selection",[]) if moving else []}
	result.clear_region_move=moving
	if result.has("design_advisory"):
		var reason:String=result.design_advisory;result.erase("design_advisory")
		_accept_advisory(result,reason);return
	var history_count:int=undo_stack.size()
	_accept_blank(result)
	if undo_stack.size()==history_count:status.text="Clipboard placement is already present.";return
	status.text="%s %d floors, %d objects, %d retaining faces and %d effect records. One undo; world navigation unchanged."%["Moved" if moving else "Pasted",result.cells,result.props,result.get("walls",0),result.get("effects",0)]
	if not str(result.get("warning","")).is_empty():status.text+=" "+result.warning

func _show_signs()->void:
	if document.get("version",0)<7:
		status.text="Authored native signs are supported on blank custom maps."
		return
	if sign_window==null:
		sign_window=Window.new();sign_window.title="Authored native signs"
		sign_window.size=Vector2i(700,520)
		sign_window.close_requested.connect(func():sign_window.hide())
		add_child(sign_window)
		var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);sign_window.add_child(box)
		var hint:=Label.new();hint.text="Choose a painted cell, optionally place a visual object there, and write up to three 30-character lines. Face the cell and press Confirm in ONLINE play."
		hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(hint)
		sign_list=ItemList.new();sign_list.size_flags_vertical=Control.SIZE_EXPAND_FILL;box.add_child(sign_list)
		sign_list.item_selected.connect(_select_sign)
		var row:=HBoxContainer.new();box.add_child(row)
		var label:=Label.new();label.text="Cell X";row.add_child(label)
		sign_x=SpinBox.new();sign_x.min_value=1;sign_x.max_value=88;row.add_child(sign_x)
		label=Label.new();label.text="Cell Y";row.add_child(label)
		sign_y=SpinBox.new();sign_y.min_value=1;sign_y.max_value=48;row.add_child(sign_y)
		_button(row,"Use selected cell",_sign_use_selection)
		sign_text=TextEdit.new();sign_text.custom_minimum_size.y=100;sign_text.placeholder_text="Welcome to Starter Grove!";box.add_child(sign_text)
		var conditions:=HBoxContainer.new();box.add_child(conditions)
		sign_condition=OptionButton.new()
		for name in ["Always active","Never active","Flag set","Flag clear"]:sign_condition.add_item(name)
		conditions.add_child(sign_condition)
		sign_flag_row=SpinBox.new();sign_flag_row.max_value=19;sign_flag_row.prefix="Row ";conditions.add_child(sign_flag_row)
		sign_flag_bit=SpinBox.new();sign_flag_bit.max_value=63;sign_flag_bit.prefix="Bit ";conditions.add_child(sign_flag_bit)
		var actions:=HBoxContainer.new();box.add_child(actions)
		_button(actions,"Add / update cell",func():_apply_sign(0))
		_button(actions,"Replace selected",func():_apply_sign(1))
		_button(actions,"Remove selected",func():_apply_sign(2))
		sign_status=Label.new();sign_status.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(sign_status)
	_refresh_signs();_sign_use_selection();sign_window.popup_centered()

func _refresh_signs()->void:
	sign_x.max_value=grid.source.width-2;sign_y.max_value=grid.source.height-2
	sign_list.clear()
	for entry:Dictionary in document.get("interactions",[]):
		sign_list.add_item("(%d,%d) | %s%s"%[entry.x,entry.y,entry.text.split("\n")[0]," [conditional]" if int(entry.get("condition",0x4001))!=0x4001 else ""])
	sign_status.text="Signs are local native UI text only; no original game scripts or rewards."

func _sign_use_selection()->void:
	if selector.x>=1 and selector.y>=1:
		sign_x.value=selector.x;sign_y.value=selector.y

func _select_sign(index:int)->void:
	var rows:Array=document.get("interactions",[])
	if index<0 or index>=rows.size():return
	sign_x.value=int(rows[index].x);sign_y.value=int(rows[index].y);sign_text.text=rows[index].text
	var tag:=int(rows[index].get("condition",0x4001))
	sign_condition.select(0 if tag==0x4001 else (1 if tag==0x4000 else (2 if tag<0x2000 else 3)))
	sign_flag_row.value=(tag>>8)&31 if tag<0x4000 else 0
	sign_flag_bit.value=tag&255 if tag<0x4000 else 0

func _apply_sign(action:int)->void:
	var rows:Array=document.get("interactions",[]).duplicate(true)
	var selected:=sign_list.get_selected_items()
	var index:=-1 if selected.is_empty() else int(selected[0])
	if action in [1,2] and index<0:sign_status.text="Select a sign first.";return
	if action==2:rows.remove_at(index)
	else:
		var entry:Dictionary={"x":int(sign_x.value),"y":int(sign_y.value),"text":sign_text.text}
		if sign_condition.selected!=0:
			entry.condition=0x4000 if sign_condition.selected==1 else ((int(sign_flag_row.value)<<8)|int(sign_flag_bit.value)|(0x2000 if sign_condition.selected==3 else 0))
		if action==1:rows[index]=entry
		else:
			rows=rows.filter(func(z):return int(z.x)!=entry.x or int(z.y)!=entry.y)
			rows.append(entry)
	var result:=Codec.Blank.set_interactions(document,source,rows)
	if not result.ok:sign_status.text=result.error;return
	var compiled:=Codec.materialize(result.document,source)
	if not compiled.ok:sign_status.text=compiled.error;return
	if result.document==document:return
	undo_stack.append(_history_state());redo_stack.clear()
	document=result.document;dirty=true;_show_map()
	sign_status.text="Sign updated. Save and restart private native playtest."

## Partial source restore leaves a self-link with an intrinsically
## unqualified original arrival unresolved. No width expansion or new path.
func _source_self_arrivals_qualified(g:Dictionary,anchor:Vector2i,target:int,branches:Array)->bool:
	var gate:Dictionary={"side":g.side,"z":g.z,"code":g.code,"source_exit":g.source_exit}
	if int(g.span)!=2:gate.span=int(g.span)
	if g.relief:gate.relief=true
	var root_link:Dictionary={"x":anchor.x,"y":anchor.y,"area":target,"x2":g.x2,"y2":g.y2,"facing":g.facing,"gate":gate}
	if not branches.is_empty():root_link.branches=branches
	var src:=reference_source
	var width:=PackedByteArray()
	for e in src.entries:
		if int(e.type)==0 and int(e.address)==0x80032000:width=src.archive.slice(e.offset,e.offset+e.size)
	for link in Codec.Blank.exit_destinations(root_link):
		if int(link.area)!=Codec.Blank.CUSTOM_SLOT:continue
		if width.size()<(int(src.width)*int(src.height)+1)/2:return false
		if not Codec.source_gate_row(src.media_root,link).ok or not Codec.original_exit_destination(src.media_root,link,src.bundle):return false
		var open:=Codec.exit_destination(src.bundle,int(link.x2),int(link.y2))
		var facing:int=int(link.facing)&7
		var outward:=Vector2i(link.x2,link.y2)
		if not open:outward+=2*[Vector2i.UP,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.LEFT][facing/2]
		if not Codec.source_gate_arrival_reach(src.bundle,width,src.width,src.height,outward,facing,not open):return false
	return true
