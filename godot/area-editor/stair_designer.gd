extends Control
const Builder:=preload("res://stair_builder.gd")
signal apply_requested(settings:Dictionary,materials:Dictionary)
signal preview_requested(settings:Dictionary)
var selected_swatch:Callable
var fields:Dictionary={}
var materials:Dictionary={}
var labels:Dictionary={}
var thumbnails:Dictionary={}
var status:Label
var direction:OptionButton
var style:OptionButton
var borders:CheckButton
var border_mode:OptionButton
var terrace_match:CheckButton
func _ready():
 var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);add_child(box)
 var hint:=Label.new();hint.text="Select the low end of the first course in the map. Build real signed terrain, landings and retaining edges. Multiple flights add wide plazas and optional solid entrance piers; the single-flight border mode does not affect them. Select original raw floor/wall swatches in the main palette; no source geometry is copied.";hint.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(hint)
 var tabs:=TabContainer.new();tabs.size_flags_vertical=Control.SIZE_EXPAND_FILL;box.add_child(tabs)
 var shape:=VBoxContainer.new();shape.name="Flight";tabs.add_child(shape)
 var form:=GridContainer.new();form.columns=2;shape.add_child(form)
 for row in [["width","Flight width",1,8,2],["length","Courses / treads",1,24,3],["landing","Landings depth",0,6,1],["base_height","Low elevation",-128,127,0],["rise","Rise per course",1,8,8],["border_height","Border rise",0,16,0],["flight_count","Courtyard flights (1 = single)",1,4,1],["terrace_margin","Terrace width each side",1,8,3],["terrace_depth","Shared plaza depth",1,12,4],["terrace_apron","Stepped side/rear apron width",0,4,1]]:
  var lbl:=Label.new();lbl.text=row[1];form.add_child(lbl)
  var spin:=SpinBox.new();spin.min_value=row[2];spin.max_value=row[3];spin.value=row[4];form.add_child(spin);fields[row[0]]=spin
 var lbl:=Label.new();lbl.text="Ascent direction";form.add_child(lbl)
 direction=OptionButton.new();for name_ in ["North","East","South","West"]:direction.add_item(name_)
 form.add_child(direction)
 lbl=Label.new();lbl.text="Geometry style";form.add_child(lbl)
 style=OptionButton.new();style.add_item("Continuous stair-art slope");style.add_item("Actual flat treads");form.add_child(style)
 style.item_selected.connect(func(i):fields.rise.max_value=8 if i==0 else 2)
 borders=CheckButton.new();borders.text="Add solid side borders";borders.button_pressed=true;shape.add_child(borders)
 border_mode=OptionButton.new();border_mode.add_item("Follow flight");border_mode.add_item("Level retaining walls");shape.add_child(border_mode)
 terrace_match=CheckButton.new();terrace_match.text="Match native retaining-wall height profiles (terraces)";terrace_match.button_pressed=true;shape.add_child(terrace_match)
 var art:=VBoxContainer.new();art.name="Materials";tabs.add_child(art)
 for row in [["tread","Main tread / stair art"],["tread_first","First course center (optional)"],["left","Left edge (optional)"],["right","Right edge (optional)"],["left_first","First left (optional)"],["right_first","First right (optional)"],["landing","Landing floor"],["border","Border top (optional)"],["wall","Retaining edge / riser"],["wall_east","East retaining wall (optional)"]]:
  var role:String=row[0];var line:=HBoxContainer.new();art.add_child(line)
  var button:=Button.new();button.text=row[1];button.pressed.connect(func():pick(role));line.add_child(button)
  var thumb:=TextureRect.new();thumb.custom_minimum_size=Vector2(36,36);thumb.expand_mode=TextureRect.EXPAND_IGNORE_SIZE;thumb.stretch_mode=TextureRect.STRETCH_KEEP_ASPECT_CENTERED;thumb.texture_filter=CanvasItem.TEXTURE_FILTER_NEAREST;line.add_child(thumb);thumbnails[role]=thumb
  var label:=Label.new();label.text="Not set";label.size_flags_horizontal=Control.SIZE_EXPAND_FILL;label.clip_text=true;line.add_child(label);labels[role]=label
  var clear:=Button.new();clear.text="Clear";clear.pressed.connect(func():materials.erase(role);labels[role].text="Not set";thumbnails[role].texture=null);line.add_child(clear)
 var buttons:=HBoxContainer.new();box.add_child(buttons)
 var button:=Button.new();button.text="Preview footprint";button.pressed.connect(func():preview_requested.emit(settings()));buttons.add_child(button)
 button=Button.new();button.text="Build flights / terraces";button.pressed.connect(func():apply_requested.emit(settings(),materials.duplicate(true)));buttons.add_child(button)
 status=Label.new();status.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;status.text="Choose materials and select the low end of the flight.";box.add_child(status)
func pick(role:String)->void:
 if not selected_swatch.is_valid():return
 var get_:Dictionary=selected_swatch.call()
 if get_.is_empty() or get_.ref.category!=(2 if role in ["wall","wall_east"] else 1):status.text="Choose a Wall link for retaining edges or a Raw terrain swatch for floors.";return
 materials[role]=get_.ref;labels[role].text=get_.label;thumbnails[role].texture=get_.thumbnail
func settings()->Dictionary:
 var s:Dictionary={"direction":direction.selected,"style":style.selected,"borders":int(borders.button_pressed),"border_mode":border_mode.selected,"terrace_match_walls":terrace_match.button_pressed}
 for key in fields:s[key]=int(fields[key].value)
 return s