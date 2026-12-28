extends Control
## One registry defines the real Tools menu and the searchable construction
## launcher. Benchmark donors are suggestions, never new eligibility gates.
signal requested(id:String, benchmark:Dictionary, open_tool:bool)
const GROUPS:=["Architecture","Terrain","Paths & access","Water","Scenery"]
var search:LineEdit
var category:OptionButton
var list:ItemList
var count_label:Label
var detail_title:Label
var detail_group:Label
var detail_body:Label
var prep_label:Label
var current_label:Label
var sources:OptionButton
var launch_current:Button
var select_source:Button
var launch_benchmark:Button
var notice:Label
var selected_id:=""
var visible_ids:Array[String]=[]
var media_ready:=false
var custom_ready:=false
var context_text:="No original media loaded."

static func donor(area:int,family:int=-1,wall_offset:int=-1)->Dictionary:
 return {"area":area,"family":family,"wall_offset":wall_offset}

static func _entry(id:String,label:String,group:String,handler:String,window:String,body:String,prep:String,benchmarks:Array,custom:bool=true)->Dictionary:
 return {"id":id,"label":label,"group":group,"handler":handler,"window":window,"body":body,"prep":prep,"benchmarks":benchmarks,"custom":custom,"menu":true}

static func registry()->Array[Dictionary]:
 var rows:Array[Dictionary]=[
  _entry("composite","Composite builder…","Architecture","_show_composite","composite","Assemble source art fragments or place a whole native 3D object.","Select fragments or a verified composite template in the asset palette.",[],false),
  _entry("construction","Construction designer…","Architecture","_show_construction","construction_window","Create cottages, raised boxes, tents and masonry structures with configurable dimensions.","Choose a form and apply a material style, assign individual swatches, or select a native entrance half from Wall links and learn coherent house materials in the Materials tab. Edit dimensions independently.",[]),
  _entry("stairs","Stair / ramp builder…","Paths & access","_show_stairs","stair_window","Build stairs, ramps, landings and terraced courtyards with native retaining faces.","Paint a level open approach, then assign tread, landing and wall materials.",[donor(42),donor(0)]),
  _entry("bridge","Bridge builder…","Paths & access","_show_bridge","bridge_window","Build a native bridge deck with paired rails and water underlay.","Prepare blocked level water and raised open landings at both ends.",[donor(60)]),
  _entry("layered_bridge","Native secondary-height bridge / duct","Paths & access","_show_layered_bridge","bridge_window","Build an open-ground overpass with native secondary height bytes and source-matched timber or industrial fascia.","Paint level open lower ground; select the upper-left deck anchor. Upper traversal requires separate native qualification.",[donor(67),donor(117),donor(118)]),
  _entry("fence","Fence / rail path builder…","Paths & access","_show_fence","fence_window","Draw native terrain-following fences, rails, and path boundaries.","Prepare terrain and draw the path through interior map cells.",[donor(0)]),
  _entry("channel","Water channel / shoreline builder…","Water","_show_water","water_window","Carve animated rivers, winding channels and source-matched banks.","Paint level native ground over the full channel and bank footprint; select its terrain swatch.",[donor(67,0)]),
  _entry("lake","Native polygon lake / island / causeway.","Water","_show_lake","lake_window","Draw an irregular animated lake, optional island and dry walkable causeway.","Paint level native ground first. Draw the outer outline, optional island outline, and causeway anchors.",[donor(67,0)]),
  _entry("reverse_retaining","Native reverse retaining faces.","Terrain","_show_reverse_retaining","reverse_window","Fill exact north/west retaining profiles using original static native scene faces.","Prepare high/low terrain and select the high-side cells.",[donor(172),donor(65),donor(67),donor(82),donor(101),donor(131)]),
  _entry("diagonal","Native diagonal retaining edge / cut.","Terrain","_show_diagonal_retaining","diagonal_window","Build genuine 45-degree retaining walls and triangular caps, or finish a prepared diagonal edge.","Build mode needs level upper terrain; install mode needs a flat low strip and a native-height high edge.",[donor(126),donor(132),donor(133),donor(134)]),
  _entry("shipyard","Native shipyard / tapered hull designer.","Architecture","_show_shipyard","ship_window","Build source-qualified tapered metal hulls, sloping foredecks, closed sides, adjustable raised decks, optional winch, cabin with graded stairway, native deck rails and connected gangway/wharf.","Paint a clear level sea/foundation; select bow and choose deck length. Existing level decks accept independent winches and cabins. AREA101/130 provide dock material roles.",[donor(101),donor(130),donor(131),donor(187)]),
  _entry("moving","Native 3D fixtures / static and moving models.","Scenery","_show_moving_fixtures","moving_window","Place actual native rotating machinery or static angled models as whole fixtures, preserving original pivots, parts and motion. Standalone editor only.","Choose a source and select matching painted relief with room for the whole model; adjust lift and preview. Static models have no animation.",[donor(37),donor(38),donor(45),donor(69),donor(1),donor(66),donor(124),donor(127),donor(143),donor(145),donor(148),donor(198),donor(199)]),
  _entry("cabinet","Native-style drawer / cabinet designer.","Architecture","_show_cabinet","cabinet_window","Generate full 3D drawer banks, cupboards and low crate modules with authentic top/front/side materials, solid collision and quarter-turn rotation.","Select source AREA000 or AREA007 and a clear level floor anchor. Choose shape, width and direction; save as a reusable composite.",[donor(0),donor(7)]),
  _entry("furniture","Native tables / stocked counters.","Architecture","_show_furniture","furniture_window","Construct solid six-unit table and counter supports with native tabletop materials, wall panels, original-reference stock and optional stools.","Select clear painted level ground with one-cell clearance. AREA037 square cloth table, AREA001 wooden bar, AREA027 kitchen counter.",[donor(37),donor(1),donor(27)]),
  _entry("cargo","Native cargo / barrel and sack designer.","Scenery","_show_cargo","cargo_window","Place exact native barrel, sack, tub and cargo sprite references in rectangular, L-shaped or open-aisle patterns with actual collision.","Select clear level ground. AREA101 has barrels, AREA24 sacks and AREA38/41 mixed cargo.",[donor(101),donor(24),donor(38),donor(41),donor(0)]),
  _entry("warehouse","Native timber warehouse designer.","Architecture","_show_warehouse","warehouse_window","Create timber dock warehouses with stepped roof courses, gables and an optional lean-to.","Paint a clear level wharf or ground with one open cell of margin; choose width and lean-to bays.",[donor(101)]),
  _entry("spire","Native spired pedestal / roof designer.","Architecture","_show_spire","spire_window","Place complete crystal-topped 3x3 and 5x5 stepped pedestals with source geometry and collision.","Paint matching native level ground, then click centers with an open perimeter.",[donor(49)]),
  _entry("cascade","Mountain stream / cascade builder…","Water","_show_cascade","cascade_window","Build stepped or sloping animated mountain streams, recessed beds and banks.","Select the native ground surrounding the intended stream; draw a downhill route.",[donor(23,0)]),
  _entry("green_line","Native green industrial linework.","Architecture","_show_green_line","green_line_window","Draw adjustable native single-line runs, elbows, and T-junctions; erase the complete connected route.","Select AREA119 green floor. Align the matching phase, preview line and open ends, then stamp.",[donor(119,0)]),
  _entry("industrial_circuit","Native industrial floor lines.","Architecture","_show_industrial_circuit","industrial_circuit_window","Route native double-line floor markings between raised terminals, with straight lengths and a genuine 45-degree bend.","Select AREA157 dark floor beside a 24-unit raised face. Prepare the far terminal, clear matching floor, align phase and stamp.",[donor(157,1)]),
  _entry("industrial_guide","Native industrial floor guide.","Architecture","_show_industrial_guide","industrial_guide_window","Place complete source-matched directional floor markings with adjustable arrow spacing and correct floor phase.","Paint the native dark industrial floor; select the leftmost guide cell, align the floor, then stamp or remove the marking.",[donor(157,1)]),
  _entry("industrial_planter","Native raised greenhouse planters.","Scenery","_show_industrial_planter","industrial_planter_window","Build independently sized six-unit raised hydroponic beds with native perimeter, repeating plant caps and complete solid sides.","Select AREA118, paint level floor, and choose the rear left corner. Native planter cap is in Construction surfaces.",[donor(118,2)]),
  _entry("industrial_desktop","Native industrial computer banks.","Architecture","_show_industrial_desktop","industrial_desktop_window","Build independently sized raised computer rows, sloping keyboards, source monitor planes and terminal fascia.","Select AREA117, paint level floor, select rear left corner.",[donor(117)]),
  _entry("industrial_rail","Native ribbed industrial bank rail.","Architecture","_show_industrial_rail","industrial_rail_window","Construct a variable-length two-lane rail with native four-unit sloped ends, recessed side consoles and source retaining faces.","Select AREA117 and paint a level lower field; select the first rising rail cell.",[donor(117)]),
  _entry("industrial_terminal","Native industrial control terminals / floor pads.","Architecture","_show_industrial_terminal","industrial_terminal_window","Build native sloped control desks and five-face lever pedestals, or native camera-facing yellow floor pads.","Select AREA119 and paint level floor; choose the first control cell.",[donor(119)]),
  _entry("industrial_bench","Native laboratory workbenches / electrical cabinets.","Architecture","_show_industrial_bench","industrial_bench_window","Build independently arranged six-unit laboratory tables with two native cap styles and exact side fascia, or electrical cabinets with their native cable.","Select AREA119 and paint level floor; choose the first bench cell.",[donor(119)]),
  _entry("industrial_stair","Native industrial staircase / mezzanine.","Paths & access","_show_industrial_stair","industrial_stair_window","Construct a real 24-unit industrial stair with exact native asymmetrical retaining walls and a split-layer lower threshold; optionally create an independent mezzanine.","Select AREA119; paint the lower floor, then choose the first descending tread. The upper deck extends north and west.",[donor(119)]),
  _entry("industrial_pipe","Native industrial pipework / machinery.","Architecture","_show_industrial_pipe","industrial_pipe_window","Build a native hollow upright duct, variable-length riser and tapered run, or an inclined machinery bank with intake pipes.","Choose AREA119, paint level open terrain and select the pipe anchor.",[donor(119)]),
  _entry("machinery_block","Native patterned machinery block.","Architecture","_show_machinery_block","machinery_block_window","Build solid source-derived industrial blocks with matching cap phases, complete four-sided native fascia, and optional stacked tiers. Repair earlier blocks in the same tool.","Select a qualified Pattern swatch, the first interior cell, and even source-supported dimensions on level ground or a matching solid block.",[donor(157,0)]),
  _entry("pattern_inset","Native patterned floor inset.","Architecture","_show_pattern_inset","pattern_inset_window","Stamp or remove a complete phase-aligned native decorative floor panel or organic grass patch as one editable action.","Paint the matching native Pattern swatch; select any tile of the intended 2x2 square with one-cell floor ring.",[donor(157,0),donor(143,0),donor(119,0)]),
  _entry("pattern_border","Native patterned floor and border.","Architecture","_show_pattern_border","pattern_border_window","Build independently sized two-by-two floors with source-matched alternating border strips, corners and optional visual thresholds.","Select a verified Pattern terrain swatch and first interior cell; use even dimensions and an empty or level surface.",[donor(158,0),donor(159,0),donor(160,0),donor(161,0),donor(162,0),donor(163,0),donor(164,0),donor(165,0)]),
  _entry("recessed_band","Recessed native floor band.","Terrain","_show_recessed_band","band_window","Build a native depth-separated horizontal floor band with genuine row artwork, side trim and retaining walls.","Prepare level painted ground; choose a native recessed floor swatch, then set independent length. Access is a separate construction.",[donor(76,10)]),
  _entry("pool","Stone pool / basin builder.","Water","_show_pool","pool_window","Construct recessed native stone-rimmed animated pools and fountains.","Prepare level painted ground with sufficient space around the basin.",[donor(42)]),
  _entry("room","Cutaway room / corridor builder.","Architecture","_show_room","room_window","Create patterned interior floors, cutaway walls and connected open doorways.","Select a clear interior anchor and choose room dimensions and openings.",[donor(160),donor(117),donor(118)]),
  _entry("railway","Mine railway / hillside shelf builder.","Paths & access","_show_railway","railway_window","Create level or raised mine track strips with welded banks and native retaining faces.","Select the native railway terrain swatch; prepare the track route.",[donor(25,2)]),
  _entry("cavern","Cavern / winding tunnel builder.","Terrain","_show_cavern","cavern_window","Excavate winding connected corridors with graded rock banks and dark caps.","Select a native cavern floor and draw the corridor centerline.",[donor(24,0)]),
  _entry("terrace","Native mountain terrace designer.","Terrain","_show_mountain_terrace","terrace_window","Build organic elevated summits, shelves and connected access ramps.","Select native mountain ground, then draw a summit outline and access anchors.",[donor(67,0)]),
  _entry("ladder","Native ladder access / raised landing.","Paths & access","_show_ladder_terrace","ladder_window","Add source-qualified climbable cliff strips and raised landings.","Select compatible native ground; choose a learned climbable strip and landing location.",[donor(99,0)]),
  _entry("hills","Native rolling hill / valley designer.","Terrain","_show_rolling_landscape","landscape_window","Sculpt organic positive and negative terrain contours using measured native profiles.","Paint native level ground and choose feature centers, radii, signed rise, and rotation.",[donor(196,0)]),
  _entry("desert","Native desert scenery / ground detail scatter.","Scenery","_show_desert_dressing","desert_window","Scatter source cactus variants and native ground detail onto compatible terrain.","Select compatible native desert ground; set placement region and counts.",[donor(196,0)]),
  _entry("woodland","Woodland switchback trail builder.","Paths & access","_show_woodland","woodland_window","Build natural winding paths, graded climbs, level turns and native banks.","Paint compatible woodland ground and select native dirt trail material first.",[donor(35,5)]),
  _entry("contact_shade","Native contact ground shade.","Terrain","_show_contact_shade","contact_shade_window","Dress original-authored wall edges with repeated native directional shade transitions. No dynamic shadow or generated pixels.","Choose matching native lawn in Terrain autotiles and an existing solid authored building in the placement dropdown; preview or apply to all.",[donor(0,1),donor(7,1)]),
  _entry("tree_shade","Native shade beneath existing trees.","Scenery","_show_tree_shade","tree_shade_window","Restore verified repeated 3x3 native ground shade around individually placed vegetation, without moving plants.","Choose original lawn matching the intended tree species. Place native vegetation from that donor, then preview shade on selected or all eligible trees. Borrowed vegetation requires Solid plant off.",[donor(35,0),donor(0,1),donor(36,0)]),
  _entry("grove","Woodland grove / understory designer.","Scenery","_show_grove","grove_window","Scatter native trees, shrubs, understory and source-matched ground shadows.","Select the native lawn material; choose counts, spacing and region.",[donor(35,0)]),
  _entry("timber","Timber gallery / raised platform builder.","Architecture","_show_timber","timber_window","Build native timber-lined cavern galleries, raised wooden platforms and access ramps.","Select native wood terrain; prepare the flat/raised route and surrounding ground.",[donor(24,1)]),
  _entry("hedge","Castle hedge / garden path builder.","Scenery","_show_hedge","hedge_window","Lay out native hedges, shaped garden borders and lawn passages.","Paint compatible castle lawn; select the native hedge cap in Construction surfaces, then draw the path.",[donor(26,3)]),
  _entry("enclosure","Castle stone enclosure / gate builder.","Architecture","_show_enclosure","hedge_window","Create native stone garden enclosure walls and open gates.","Paint compatible lawn and select the actual native stone cap swatch.",[donor(26,6)]),
  _entry("platform","Raised stone platform / access ramp.","Paths & access","_show_stone_platform","stone_platform_window","Build raised native stone terraces, retaining walls, ramps and paved or railed variants.","Prepare related level lawn; select the original stone cap terrain material.",[donor(26,6)]),
  _entry("castle","Castle roof / facade builder.","Architecture","_show_castle_roof","castle_roof_window","Construct complete castle wings, gables, dormers and joined roofs.","Prepare level paving; choose the native roof swatch in Construction surfaces, then size the structure.",[donor(26,2)])
 ]
 for spec in [
  ["cottage","Cottage / house","Create a dimensioned cottage with gable roof, windows, doors and optional annex.","Choose a level footprint and assign the native wall, window, door and roof references.",0,0],
  ["planter","Raised box / planter","Create complete raised furniture/planters and L- or U-shaped borders.","Choose a footprint and assign native cap and side textures.",1,0],
  ["tent","Tent / fabric canopy","Assemble a native folded tent with roof, support poles and open sides.","Prepare a level footprint; assign source canopy and support art.",2,53],
  ["masonry","Masonry pillar / open portal","Build columned gateways with genuine clearance and native stacked roof/cornice parts.","Prepare level stone ground and choose source wall, pillar, hood and cap materials.",3,42]
 ]:
  var r:=_entry(spec[0],spec[1],"Architecture","_show_construction","construction_window",spec[2],spec[3],[donor(spec[5])]);r.menu=false;r.form=spec[4];rows.append(r)
 for spec in [
  ["cliff","Cliff terrace brush","Raise solid irregular terrain using observed native wall variants.","Paint source ground first; select a verified Wall link, set height and drag.",23],
  ["cliff_art","Retexture cliff faces","Apply matching native wall art to existing asymmetric retaining faces.","Select the matching native Wall link and drag over existing high-side edges.",24]
 ]:
  var r:=_entry(spec[0],spec[1],"Terrain","","",spec[2],spec[3],[donor(23,-1,0xe128)]);r.menu=false;r.canvas=spec[4];rows.append(r)
 return rows

static func menu_entries(owner:Node)->Array:
 var result:Array=[]
 for row in registry():
  if row.menu:result.append([row.label,Callable(owner,row.handler)])
 return result

static func custom_menu_labels()->Array:
 var result:Array=[]
 for row in registry():
  if row.menu and row.custom:result.append(row.label)
 return result

static func find(id:String)->Dictionary:
 for row in registry():
  if row.id==id:return row
 return {}

static func source_label(b:Dictionary)->String:
 var label:="AREA%03d"%int(b.area)
 if b.family>=0:label+=" · Ground %03d"%(int(b.family)+1)
 elif b.wall_offset>=0:label+=" · Wall %04X"%int(b.wall_offset)
 else:label+=" · source palette"
 return label

static func matches(row:Dictionary,query:String,group:String)->bool:
 if group!="All tools" and row.group!=group:return false
 var body:String=(row.label+" "+row.group+" "+row.body+" "+row.prep).to_lower()
 for b in row.benchmarks:body+=" "+source_label(b).to_lower()+" area "+str(b.area)+" "+str(b.area)
 for token in query.to_lower().strip_edges().split(" ",false):
  if not body.contains(token):return false
 return true

func _ready()->void:
 var margin:=MarginContainer.new();margin.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);add_child(margin)
 for side in ["left","right","top","bottom"]:margin.add_theme_constant_override("margin_"+side,14)
 var box:=VBoxContainer.new();box.add_theme_constant_override("separation",10);margin.add_child(box)
 var title:=Label.new();title.text="Construction workbench";title.add_theme_font_size_override("font_size",24);box.add_child(title)
 var subtitle:=Label.new();subtitle.text="Find a builder, see how to prepare the map, and choose a verified native source.";subtitle.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(subtitle)
 var filters:=HBoxContainer.new();filters.add_theme_constant_override("separation",8);box.add_child(filters)
 search=LineEdit.new();search.placeholder_text="Search tools, features or AREA number…";search.clear_button_enabled=true;search.size_flags_horizontal=Control.SIZE_EXPAND_FILL;filters.add_child(search)
 category=OptionButton.new();category.add_item("All tools")
 for g in GROUPS:category.add_item(g)
 filters.add_child(category);count_label=Label.new();filters.add_child(count_label)
 var split:=HSplitContainer.new();split.size_flags_vertical=Control.SIZE_EXPAND_FILL;box.add_child(split)
 list=ItemList.new();list.custom_minimum_size=Vector2(370,350);list.size_flags_horizontal=Control.SIZE_EXPAND_FILL;list.size_flags_vertical=Control.SIZE_EXPAND_FILL;split.add_child(list)
 var detail_scroll:=ScrollContainer.new();detail_scroll.custom_minimum_size.x=440;detail_scroll.size_flags_horizontal=Control.SIZE_EXPAND_FILL;detail_scroll.horizontal_scroll_mode=ScrollContainer.SCROLL_MODE_DISABLED;split.add_child(detail_scroll)
 var panel:=VBoxContainer.new();panel.size_flags_horizontal=Control.SIZE_EXPAND_FILL;panel.add_theme_constant_override("separation",8);detail_scroll.add_child(panel)
 detail_group=Label.new();detail_group.modulate=Color(0.62,0.83,1.0);panel.add_child(detail_group)
 detail_title=Label.new();detail_title.add_theme_font_size_override("font_size",22);detail_title.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;panel.add_child(detail_title)
 detail_body=Label.new();detail_body.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;panel.add_child(detail_body)
 panel.add_child(HSeparator.new())
 var prep_title:=Label.new();prep_title.text="Prepare the map";prep_title.add_theme_font_size_override("font_size",16);panel.add_child(prep_title)
 prep_label=Label.new();prep_label.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;panel.add_child(prep_label)
 panel.add_child(HSeparator.new())
 var source_title:=Label.new();source_title.text="Native source selection";source_title.add_theme_font_size_override("font_size",16);panel.add_child(source_title)
 current_label=Label.new();current_label.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;panel.add_child(current_label)
 launch_current=Button.new();launch_current.text="Open with current palette";panel.add_child(launch_current);launch_current.pressed.connect(func():requested.emit(selected_id,{},true))
 var label:=Label.new();label.text="Verified benchmark sources (optional)";panel.add_child(label)
 sources=OptionButton.new();panel.add_child(sources);sources.item_selected.connect(func(_i):_update_actions())
 var actions:=HBoxContainer.new();panel.add_child(actions)
 select_source=Button.new();select_source.text="Select source only";actions.add_child(select_source);select_source.pressed.connect(func():_use_benchmark(false))
 launch_benchmark=Button.new();launch_benchmark.text="Select source & open";launch_benchmark.size_flags_horizontal=Control.SIZE_EXPAND_FILL;actions.add_child(launch_benchmark);launch_benchmark.pressed.connect(func():_use_benchmark(true))
 notice=Label.new();notice.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;notice.modulate=Color(0.9,0.8,0.58);panel.add_child(notice)
 var footer:=Label.new();footer.text="Selecting a source or opening a tool never edits the map. Builders still validate your chosen source and terrain.";footer.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(footer)
 search.text_changed.connect(func(_text):_filter())
 category.item_selected.connect(func(_index):_filter())
 list.item_selected.connect(_selected)
 list.item_activated.connect(func(i):
  _selected(i)
  if not launch_current.disabled:requested.emit(selected_id,{},true))
 _filter()

func set_context(ready:bool,custom:bool,text:String)->void:
 media_ready=ready;custom_ready=custom;context_text=text
 if current_label!=null:current_label.text="Current palette: "+context_text;_update_actions()

func _filter()->void:
 list.clear();visible_ids.clear();var old:=selected_id;var first:=-1;var retain:=-1
 var group:String=category.get_item_text(category.selected)
 for g in GROUPS:
  var rows:=registry().filter(func(row):return row.group==g and matches(row,search.text,group))
  if rows.is_empty():continue
  var header:=list.add_item(g.to_upper());list.set_item_selectable(header,false);list.set_item_custom_fg_color(header,Color(0.59,0.72,0.84))
  for row in rows:
   var i:=list.add_item("  "+str(row.label).trim_suffix(".").trim_suffix(String.chr(0x2026)))
   list.set_item_metadata(i,row.id);list.set_item_tooltip(i,row.body)
   visible_ids.append(row.id)
   if first<0:first=i
   if row.id==old:retain=i
 count_label.text="%d tools"%visible_ids.size()
 if first<0:
  selected_id="";_show_detail({});return
 var index:=retain if retain>=0 else first
 list.select(index);_selected(index)

func select_tool(id:String)->bool:
 for i in list.item_count:
  if list.get_item_metadata(i)==id:list.select(i);_selected(i);list.ensure_current_is_visible();return true
 return false

func _selected(index:int)->void:
 var id:Variant=list.get_item_metadata(index)
 if not id is String or id.is_empty():return
 selected_id=id;_show_detail(find(selected_id))

func _show_detail(row:Dictionary)->void:
 detail_group.text=row.get("group","")
 detail_title.text=str(row.get("label","No matching tools")).trim_suffix(".").trim_suffix(String.chr(0x2026))
 detail_body.text=row.get("body","Try another search or category.")
 prep_label.text=row.get("prep","")
 current_label.text="Current palette: "+context_text
 sources.clear()
 for b in row.get("benchmarks",[]):
  sources.add_item(source_label(b));sources.set_item_metadata(sources.item_count-1,b)
 if sources.item_count==0:sources.add_item("Uses your own selected palette");sources.set_item_metadata(0,{})
 sources.select(0)
 _update_actions()

func _update_actions()->void:
 var row:=find(selected_id)
 var permitted:bool=media_ready and not row.is_empty() and (not row.custom or custom_ready)
 var has_source:bool=not row.is_empty() and not row.benchmarks.is_empty()
 sources.disabled=not has_source or not media_ready
 select_source.disabled=not has_source or not media_ready
 launch_current.disabled=not permitted
 launch_benchmark.disabled=not permitted or not has_source
 if row.is_empty():notice.text="No matching tools."
 elif not media_ready:notice.text="Load original disc contents to activate a tool."
 elif row.custom and not custom_ready:notice.text="Open a custom AREA200 draft before using this builder. You can still browse or choose a source."
 else:notice.text="Benchmark sources are suggestions. Any source accepted by the actual builder remains available."

func _use_benchmark(open_tool:bool)->void:
 var b:Variant=sources.get_selected_metadata()
 if b is Dictionary and not b.is_empty():requested.emit(selected_id,b,open_tool)

func report(message:String)->void:
 notice.text=message
