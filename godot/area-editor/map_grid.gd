extends Control
## Editable orthographic scene overview; native playtest remains authoritative.
signal cell_selected(x: int,y: int)
signal stroke_started
signal stroke_cell(cell:Vector2i)
signal stroke_updated
signal stroke_finished
signal canvas_action(cell:Vector2i)
signal canvas_hover(cell:Vector2i)
var tool_mode:=0
var stroke_active:=false
var stroke_last:=Vector2i(-1,-1)
var paint_preview:Dictionary={}
var floor_preview:Dictionary={}
var borrowed_floor_textures:Dictionary={}
var auto_shade_textures:Dictionary={}
var paint_invalid:Dictionary={}
var fidelity_marks:Dictionary={}
var object_preview:Dictionary={}
var construction_issue_marks:Dictionary={}
var diagnostic_issue_marks:Dictionary={}
var show_construction_issues:=false
var placement_ghost_only:=false
var placement_ghost:Control
var placement_ghost_cell:=Vector2i(-1,-1)
var placement_ghost_anchor:=Vector2i.ZERO
var placement_ghost_elevation:Variant=null
var placement_ghost_key:=""

func clear_placement_ghost()->void:
	placement_ghost_cell=Vector2i(-1,-1)
	if is_instance_valid(placement_ghost):placement_ghost.hide()

func show_placement_ghost(data:Dictionary,anchor:Vector2i,cell:Vector2i,elevation:Variant=null,key:String="")->void:
	if not is_instance_valid(placement_ghost):
		placement_ghost=get_script().new()
		placement_ghost.placement_ghost_only=true
		placement_ghost.mouse_filter=Control.MOUSE_FILTER_IGNORE
		placement_ghost.modulate=Color(1,1,1,0.8)
		placement_ghost.comparison_clean=true
		placement_ghost.comparison_scene_only=true
		placement_ghost.show_camera_bounds=false
		placement_ghost.show_walls=false
		placement_ghost.isometric=true
		add_child(placement_ghost)
		placement_ghost.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	# A prefab's floor and entire scene are ghosted together. Its authored
	# corner heights remain intact; only the placement offset is projected.
	placement_ghost.comparison_scene_only=elevation==null
	placement_ghost.show_walls=elevation!=null
	if not data.is_empty() and (key.is_empty() or placement_ghost_key!=key):
		placement_ghost.display(data)
	placement_ghost_key=key
	placement_ghost_elevation=elevation
	placement_ghost_anchor=anchor
	placement_ghost_cell=cell
	placement_ghost.show()
	_sync_placement_ghost()

func _sync_placement_ghost()->void:
	if not is_instance_valid(placement_ghost) or not placement_ghost.visible:return
	var p:=placement_ghost_cell
	if p.x<0 or p.y<0 or p.x>=int(source.get("width",0)) or p.y>=int(source.get("height",0)):
		clear_placement_ghost();return
	var bytes:PackedByteArray=source.bundle
	var i:int=4*(p.y*int(source.width)+p.x)+48
	var z:float=(bytes.decode_s8(i+1)+bytes.decode_s8(i+2))*0.5 if placement_ghost_elevation==null else float(placement_ghost_elevation)
	var point:Vector2=_iso_point(p.x+0.5,p.y+0.5,z) if isometric else origin+(Vector2(p)+Vector2(0.5,0.5))*cell_size*zoom
	placement_ghost.zoom=zoom
	placement_ghost.cell_size=cell_size
	placement_ghost.orbit_quarter=orbit_quarter
	placement_ghost.isometric=isometric or placement_ghost_elevation==null
	var offset:Vector2=placement_ghost._iso_point(placement_ghost_anchor.x+0.5,placement_ghost_anchor.y+0.5,0)-placement_ghost.origin
	if not placement_ghost.isometric:offset=(Vector2(placement_ghost_anchor)+Vector2(0.5,0.5))*cell_size*zoom
	placement_ghost.origin=point-offset
	placement_ghost.queue_redraw()

func _draw_construction_issues()->void:
	if not show_construction_issues or comparison_clean:return
	var marks:=construction_issue_marks.duplicate()
	marks.merge(diagnostic_issue_marks,true)
	for p:Vector2i in marks:
		if p.x<0 or p.y<0 or p.x>=int(source.get("width",0)) or p.y>=int(source.get("height",0)):continue
		if isometric:
			var quad:=_iso_quad(p.x,p.y,source.bundle)
			draw_colored_polygon(quad,Color(1,0.35,0.1,0.32))
			quad.append(quad[0]);draw_polyline(quad,Color(1,0.65,0.1,0.95),2)
		else:
			var step:=cell_size*zoom
			var rect:=Rect2(origin+Vector2(p)*step,Vector2(step,step))
			draw_rect(rect,Color(1,0.35,0.1,0.32))
			draw_rect(rect,Color(1,0.65,0.1,0.95),false,2)


const Codec := preload("res://area_codec.gd")
var source: Dictionary={}
const NativeTiles:=preload("res://native_tiles.gd")
var tiles:NativeTiles
var borrowed_textures:Dictionary={}
var borrowed_uv_sources:Dictionary={}
var borrowed_wall_markers:Dictionary={}
var suppressed_wall_cells:Dictionary={}
var borrowed_image_cache:Dictionary={}
var borrowed_decoder_cache:Dictionary={}
var borrowed_cycles:Dictionary={}
var borrowed_floor_markers:Dictionary={}
const Borrow:=preload("res://borrowed_material.gd")
const SceneRecords:=preload("res://scene_records.gd")
const SetupPreview:=preload("res://setup_preview.gd")
var setup_context:Dictionary={"scenario":-1,"step":-1,"cell":-1,"scenario_flag":-1,"leader":-1,"events":{},"searches":{},"clear_scene":true,"clear_events":false,"clear_searches":true}
var setup_parsed:Dictionary={}
var setup_candidates:Dictionary={}
func refresh_setup_preview()->void:
	construction_render_cache.clear()
	var program:Dictionary=source.get("program",{})
	setup_parsed=SetupPreview.new().parse(program.get("preview_bytes",PackedByteArray()))
	var context:=setup_context.duplicate()
	context.area=int(source.get("area",-1));context.flags=preview_flags
	setup_candidates=SetupPreview.evaluate(setup_parsed,context)
	queue_redraw()
func setup_status(record:Dictionary)->int:
	if not setup_parsed.get("ok",false):return -1
	return int(setup_candidates.get(int(record.source_address)-int(source.program.setup),0))
func preview_exit(row:Dictionary)->int:
	var context:=setup_context.duplicate();context.flags=preview_flags
	return SetupPreview.exit_choice(row,context)

var scene:Dictionary={}
var scene_by_cell:Dictionary={}
var construction_records:Dictionary={}
var reverse_wall_records:Dictionary={}
var enclosed_wall_cells:Dictionary={}
var construction_render_cache:Dictionary={}
var prism_cache:Dictionary={}
var construction_sort_groups:Array=[]
var underlay_records:Dictionary={}
var underlay_groups:Dictionary={}
const ConstructionRaster:=preload("res://construction_raster.gd")
var contains_animation:=false
var contains_palette_cycle:=false
var preview_tick:=0
func _process(_delta:float)->void:
	if not isometric or not (contains_palette_cycle or (contains_animation and show_parts)) or not is_visible_in_tree():return
	var tick:=int(Time.get_ticks_msec()*30/1000)
	if tick/2!=preview_tick/2:
		preview_tick=tick
		queue_redraw()
var comparison_clean:=false
var comparison_exclude_underlays:=false
var comparison_scene_only:=false
var comparison_terrain_only:=false
var fence_preview:Array=[]
var comparison_isolation:=0 # 1 = selected source cells; 2 = one construction group
var comparison_cells:Dictionary={}
var comparison_scene_cells:Dictionary={}
var comparison_group:=-1
var show_walls:=true
var show_parts:=true
var show_vegetation:=true
var show_billboards:=true
var preview_flags:Dictionary={}
var show_art:=true
var isometric:=false
var orbit_quarter:=0
var ordered_cells:Array[Vector2i]=[]
var ordered_key:=Vector3i(-1,-1,-1)
var show_spawn_candidates:=false
var show_actor_refs:=true
var show_flat_masks:=true
var show_collision:=false
var show_zones:=false
var show_camera_bounds:=true
var selected:=Vector2i(-1,-1)
var region:Array[Vector2i]=[]
var zoom:=1.0
var origin:=Vector2(12,12)
var cell_size:=8.0
func display(value: Dictionary) -> void:
	if value.get("ok",false) and (tiles==null or tiles.source.get("source_sha256")!=value.get("source_sha256")):
		tiles=NativeTiles.new(value)
	var first:bool=source.get("source_sha256","")!=value.get("source_sha256","")
	source=value
	reverse_wall_records.clear();enclosed_wall_cells.clear()
	construction_records.clear();construction_render_cache.clear();prism_cache.clear();construction_sort_groups.clear();underlay_records.clear();underlay_groups.clear();fence_preview.clear()
	refresh_setup_preview()
	borrowed_textures.clear()
	borrowed_uv_sources.clear()
	borrowed_wall_markers.clear()
	suppressed_wall_cells.clear()
	borrowed_floor_textures.clear()
	auto_shade_textures.clear()
	borrowed_cycles.clear()
	borrowed_floor_markers.clear()
	contains_palette_cycle=tiles!=null and not tiles.palette_cycles.is_empty()
	if borrowed_decoder_cache.size()>8:borrowed_decoder_cache.clear()
	var by_id:Dictionary={}
	var markers_by_id:Dictionary={}
	var suppressed_ids:Dictionary={}
	if borrowed_image_cache.size()>2048:borrowed_image_cache.clear()
	var decoders:Dictionary={}
	for ref:Dictionary in value.get("borrowed",[]):
		if int(ref.category)==11:suppressed_ids[int(ref.id)]=true;continue
		var key:=str(ref.source_sha256)+":"+str(ref.word)+":"+str(ref.category==1)+(":"+Codec.CornerRecipe.key(int(ref.offset),ref.join) if ref.has("join") else "")
		if ref.has("blend"):key+=":"+JSON.stringify(ref.blend,"",true)
		if not decoders.has(ref.area):
			if not borrowed_decoder_cache.has(ref.source_sha256):
				var donor:=Codec.read_original(value.media_root,ref.area)
				if not donor.ok or donor.source_sha256!=ref.source_sha256:continue
				borrowed_decoder_cache[ref.source_sha256]=NativeTiles.new(donor)
			decoders[ref.area]=borrowed_decoder_cache[ref.source_sha256]
		var decoder:NativeTiles=decoders[ref.area]
		if not borrowed_image_cache.has(key):
			if ref.has("blend"):
				var blend:Image=load("res://cross_area_blend.gd").image(value.media_root,ref)
				if blend==null:continue
				borrowed_image_cache[key]=ImageTexture.create_from_image(blend)
			elif ref.has("join"):
				var joined:=Codec.CornerRecipe.image(decoder.source,decoder,int(ref.offset),ref.join)
				if joined==null:continue
				borrowed_image_cache[key]=ImageTexture.create_from_image(joined)
			else:borrowed_image_cache[key]=decoder.floor_texture_word(ref.word) if int(ref.category)==1 else decoder.texture_word(ref.word,[],-1,int(ref.category)==2)
		var marker:=Borrow.marker(ref.id,ref.word)
		borrowed_textures[marker]=borrowed_image_cache[key]
		if int(ref.category) in [6,10]:borrowed_uv_sources[marker]={"decoder":decoder,"word":ref.word}
		if decoder.has_cycle(ref.word):
			borrowed_cycles[marker]={"decoder":decoder,"word":ref.word,"floor":int(ref.category)==1}
			contains_palette_cycle=true
		by_id[int(ref.id)]=borrowed_image_cache[key]
		markers_by_id[int(ref.id)]=marker
	for floor_ref:Dictionary in value.get("borrowed_floors",[]):
		if suppressed_ids.has(int(floor_ref.id)):
			suppressed_wall_cells[Vector3i(floor_ref.x,floor_ref.y,floor_ref.side)]=true;continue
		if by_id.has(int(floor_ref.id)):
			var cell:=Vector2i(floor_ref.x,floor_ref.y)
			if floor_ref.has("side"):
				borrowed_wall_markers[Vector3i(cell.x,cell.y,floor_ref.side)]=markers_by_id[int(floor_ref.id)]
				continue
			borrowed_floor_textures[cell]=by_id[int(floor_ref.id)]
			borrowed_floor_markers[cell]=markers_by_id[int(floor_ref.id)]
	texture_filter=CanvasItem.TEXTURE_FILTER_NEAREST
	if value.get("ok",false):
		scene=SceneRecords.scan(value)
		scene_by_cell.clear()
		contains_animation=false
		for record:Dictionary in scene.records:
			if record.op in [15,16] or (record.op==34 and record.end-record.offset>=36 and value.bundle.decode_u32(record.offset+8)!=0):contains_animation=true
			if _is_ground_underlay(record):underlay_records[int(record.offset)]=true
			var key:=Vector2i(record.x,record.y)
			if not scene_by_cell.has(key):scene_by_cell[key]=[]
			scene_by_cell[key].append(record)
		if value.get("reverse_wall_preview",false):_classify_reverse_walls()
		var record_by_offset:Dictionary={}
		for record in scene.records:record_by_offset[int(record.offset)]=record
		for group in value.get("construction_groups",[]):
			var records:Array=[];var center:=Vector2.ZERO
			for idx in group.records.size():
				var offset:int=group.records[idx]
				if record_by_offset.has(offset):
					var record:Dictionary=record_by_offset[offset].duplicate()
					if group.has("uv_rects"):record.uv_rect=group.uv_rects[idx]
					if group.has("alpha_modes"):record.alpha_mode=group.alpha_modes[idx]
					if group.has("outward_cull"):record.outward_cull=group.outward_cull[idx]
					records.append(record);center+=Vector2(record.x,record.y)
					if not group.get("native_rows",false):construction_records[int(offset)]=true
			if records.is_empty():continue
			center/=records.size()
			if records.all(func(r):return underlay_records.has(int(r.offset))):underlay_groups[construction_sort_groups.size()]=true
			construction_sort_groups.append({"records":records,"x":roundi(center.x),"y":roundi(center.y),"native_rows":group.get("native_rows",false)})
	region.clear()
	paint_preview.clear()
	floor_preview.clear()
	paint_invalid.clear()
	object_preview.clear()
	stroke_active=false
	stroke_last=Vector2i(-1,-1)
	selected=Vector2i(-1,-1)
	if first and not placement_ghost_only:call_deferred("fit_map")
	queue_redraw()
func toggle_projection()->void:
	isometric=not isometric
	fit_map()

## Four native-equivalent yaw quadrants. Map coordinates and authored
## data never rotate; only projection, painter ordering and picking do.
func rotate_view(delta:int)->void:
	if not source.get("ok",false) or stroke_active:return
	if not isometric:
		isometric=true
		orbit_quarter=posmod(orbit_quarter+delta,4)
		fit_map()
		return
	var anchor:=selected if selected.x>=0 else _pick_iso(size*0.5)
	var pivot:=Vector2(anchor)+Vector2(0.5,0.5) if anchor.x>=0 else Vector2(source.width,source.height)*0.5
	var old:=_iso_point(pivot.x,pivot.y,0)
	orbit_quarter=posmod(orbit_quarter+delta,4)
	origin+=old-_iso_point(pivot.x,pivot.y,0)
	queue_redraw()

func _rotated(x:float,y:float)->Vector2:
	match orbit_quarter:
		1:return Vector2(y,-x)
		2:return Vector2(-x,-y)
		3:return Vector2(-y,x)
	return Vector2(x,y)

func _depth_less(a:Vector2i,b:Vector2i)->bool:
	var x:=_rotated(a.x,a.y);var y:=_rotated(b.x,b.y)
	var d:=x.x+x.y;var e:=y.x+y.y
	return d<e or (d==e and x.x<y.x)

## Native Area_CellDrawLayer walks successive records at a cell in byte
## order. An unstable depth sort must not reorder records sharing that
## cell (notably a static brazier followed by its crossed animated flame).
func _scene_event_less(a:Dictionary,b:Dictionary)->bool:
	var pa:=Vector2i(a.x,a.y);var pb:=Vector2i(b.x,b.y)
	if pa!=pb:return _depth_less(pa,pb)
	var ao:int=a.get("offset",2147483647);var bo:int=b.get("offset",2147483647)
	if ao!=bo:return ao<bo
	return int(a.get("construction_group",-1))<int(b.get("construction_group",-1))
func _ordered_cells()->Array[Vector2i]:
	var key:=Vector3i(int(source.width),int(source.height),orbit_quarter)
	if key!=ordered_key:
		ordered_key=key;ordered_cells.clear()
		for y in key.y:
			for x in key.x:ordered_cells.append(Vector2i(x,y))
		ordered_cells.sort_custom(_depth_less)
	return ordered_cells

func _native_camera_angle()->int:
	return (0x200+orbit_quarter*0x400)&0xfff

func center_on(cell:Vector2)->void:
	var point:=_iso_point(cell.x,cell.y,0) if isometric else origin+cell*cell_size*zoom
	origin+=size*0.5-point
	queue_redraw()

func fit_map(include_canvas:bool=false)->void:
	if not source.get("ok",false) or size.x<40 or size.y<40:return
	zoom=1.0
	origin=Vector2.ZERO
	var bounds:=Rect2()
	var first:=true
	var bytes:PackedByteArray=source.bundle
	var any_floor:=false
	for i in int(source.width)*int(source.height):
		if bytes.decode_u16(source.grid+2*i)!=0:
			any_floor=true;break
	for y in int(source.height):
		for x in int(source.width):
			if not include_canvas and any_floor and bytes.decode_u16(source.grid+2*(y*source.width+x))==0:continue
			var points:=_iso_quad(x,y,bytes) if isometric else PackedVector2Array([Vector2(x,y)*cell_size,Vector2(x+1,y+1)*cell_size])
			for point in points:
				if first:
					bounds=Rect2(point,Vector2.ZERO)
					first=false
				else:bounds=bounds.expand(point)
	if first:return
	zoom=clampf(minf((size.x-40)/maxf(bounds.size.x,1),(size.y-70)/maxf(bounds.size.y,1)),0.15,5.0)
	origin=size*0.5-bounds.get_center()*zoom+Vector2(0,15)
	queue_redraw()

func _iso_point(x:float,y:float,h:float)->Vector2:
	var step:=cell_size*zoom
	# Native grid cell pitch=128, corner height step=16; editor orthographic projection.
	var rotated:=_rotated(x,y)
	return origin+Vector2((rotated.x-rotated.y)*step*0.7,(rotated.x+rotated.y)*step*0.36-h*step*0.125)

func _iso_quad(x:int,y:int,bytes:PackedByteArray)->PackedVector2Array:
	var i:int=y*source.width+x
	var a:=float(bytes.decode_s8(48+i*4))
	var b:=float(bytes.decode_s8(49+i*4))
	var c:=float(bytes.decode_s8(50+i*4))
	var d:=float(bytes.decode_s8(51+i*4))
	return PackedVector2Array([_iso_point(x,y,a),_iso_point(x+1,y,b),_iso_point(x+1,y+1,d),_iso_point(x,y+1,c)])

const ActorFrame:=preload("res://native_actor_frame.gd")
var actor_frame_sources:Dictionary={}
var actor_frame_media:=""
func _actor_frame_model(area:int,sha:String=""):
	var media:String=source.get("media_root","")
	if actor_frame_media!=media:actor_frame_media=media;actor_frame_sources.clear()
	var key:=str(area)+":"+sha
	if actor_frame_sources.has(key):return actor_frame_sources[key]
	var donor:Dictionary=source if int(source.get("area",-1))==area and not source.get("blank_draft",false) else Codec.read_original(media,area)
	if not donor.get("ok",false) or (not sha.is_empty() and donor.source_sha256!=sha):return null
	if actor_frame_sources.size()>=6:actor_frame_sources.erase(actor_frame_sources.keys()[0])
	var model:=ActorFrame.new(donor,tiles if donor==source else null,donor.get("program",{}))
	actor_frame_sources[key]=model
	return model
func actor_frame_preview(row:Dictionary,custom:bool=false)->Dictionary:
	var area:int=row.get("area",source.get("area",-1)) if custom else int(source.get("area",-1))
	var model=_actor_frame_model(area,str(row.get("source_sha256","")) if custom else str(source.get("source_sha256","")))
	if model==null:return ActorFrame.fail("source actor media unavailable")
	var record:Dictionary=row
	if custom:
		record={}
		if not row.has("offset"):return ActorFrame.fail("source record identity missing")
		for candidate:Dictionary in model.program.get("setup_inventory",{}).get("records",[]):
			if int(candidate.source_address)-int(model.program.setup)==int(row.offset):record=candidate;break
		if record.is_empty():return ActorFrame.fail("source record not found")
	var result:Dictionary=model.resolve(record,setup_context)
	if result.ok and not result.has("texture"):result.texture=ImageTexture.create_from_image(result.image)
	return result
func _actor_world_position(px:float,py:float)->Vector3:
	var x:=clampi(floori(px),0,int(source.width)-1);var y:=clampi(floori(py),0,int(source.height)-1)
	# Native grid coordinates are center-based. The source frame is a
	# billboard; sample the actual authored terrain underneath the anchor.
	var b:PackedByteArray=source.bundle
	var at:=48+4*(y*int(source.width)+x)
	var z:=float(b.decode_s8(at))
	var dx:=px-x;var dy:=py-y
	if dx!=0.0 or dy!=0.0:
		z=lerpf(lerpf(z,float(b.decode_s8(at+1)),dx),lerpf(float(b.decode_s8(at+2)),float(b.decode_s8(at+3)),dx),dy)
	return Vector3(px+0.5,py+0.5,z)
func actor_preview_events()->Array:
	var result:Array=[]
	if comparison_clean or not isometric or not show_actor_refs or not show_art:return result
	var custom:bool=source.get("blank_draft",false)
	var records:Array=source.get("editor_actor_refs",[]) if custom else source.get("program",{}).get("setup_inventory",{}).get("records",[])
	for row:Dictionary in records:
		if not custom and (not row.has_all(["x","y"]) or setup_status(row)!=1):continue
		var px:float=float(row.x2)/2.0 if custom else float(row.x)
		var py:float=float(row.y2)/2.0 if custom else float(row.y)
		if px<0 or py<0 or px>=source.width or py>=source.height:continue
		var frame:=actor_frame_preview(row,custom)
		if not frame.ok:continue
		var at:=_actor_world_position(px,py);var rot:=_rotated(at.x,at.y);var base:=_rotated(floori(px),floori(py))
		result.append({"actor_frame":frame,"x":int(px),"y":int(py),"row":maxi(ceili(rot.x+rot.y),int(base.x+base.y)+1),"actor_at":at,"ref":row,"custom":custom})
	return result
func _draw_actor_event(event:Dictionary)->void:
	var frame:Dictionary=event.actor_frame;var at:Vector3=event.actor_at
	# Same world scale as the native field billboard path:
	# RotTransPers returns SZ3>>2, scale 1125/z with field H=1000.
	var scale:=cell_size*zoom*4.5/128.0
	var box:Rect2i=frame.bounds
	var rect:=Rect2(_iso_point(at.x,at.y,at.z)+Vector2(box.position)*scale,Vector2(box.size)*scale)
	if rect.intersects(Rect2(Vector2.ZERO,size)):draw_texture_rect(frame.texture,rect,false)
func _draw_spawns()->void:
	if comparison_clean:return
	if source.get("blank_draft",false):
		var spawn:Dictionary=source.get("blank_spawn",{})
		if not spawn.is_empty():
			var point:=Vector2(float(spawn.x2)/2+0.5,float(spawn.y2)/2+0.5)
			var pos:=_iso_point(point.x,point.y,0) if isometric else origin+point*cell_size*zoom
			draw_circle(pos,6.0,Color("#8fea95"))
			draw_circle(pos,7.5,Color("#141923"),false,1.5)
		for ref:Dictionary in (source.get("editor_actor_refs",[]) if show_actor_refs else []):
			if isometric and show_art and actor_frame_preview(ref,true).ok:continue
			var point:=Vector2(float(ref.x2)/2+0.5,float(ref.y2)/2+0.5);var x:=int(ref.x2)/2;var y:=int(ref.y2)/2;var h:=float(source.bundle.decode_s8(48+4*(y*source.width+x)))
			var pos:=_iso_point(point.x,point.y,h) if isometric else origin+point*cell_size*zoom
			draw_circle(pos,8.0,Color("#1e2638"));draw_circle(pos,8.0,Color("#e7bb72"),false,2.0);draw_string(ThemeDB.fallback_font,pos+Vector2(-4,5),"A",HORIZONTAL_ALIGNMENT_LEFT,-1,13,Color("#e7bb72"))
		return
	if not show_spawn_candidates: return
	var program:Dictionary=source.get("program",{})
	var inventory:Dictionary=program.get("setup_inventory",{})
	var step:=cell_size*zoom
	for record:Dictionary in inventory.get("records",[]):
		if not record.has_all(["x","y"]): continue
		var x:=int(record.x)
		var y:=int(record.y)
		if x<0 or y<0 or x>=source.width or y>=source.height: continue
		var pos:=origin+Vector2(record.x+0.5,record.y+0.5)*step
		if isometric:
			var h:=float(source.bundle.decode_s8(48+4*(y*source.width+x)))
			pos=_iso_point(record.x+0.5,record.y+0.5,h)
		var state:=setup_status(record)
		if isometric and show_actor_refs and show_art and state==1 and actor_frame_preview(record).ok:continue
		var color:=Color("#91eb98") if state==1 else (Color("#8390a3") if state==0 else Color("#e09b68"))
		if state==0:draw_circle(pos,3.5,color,false,1.5)
		else:draw_circle(pos,3.5,color)
		draw_circle(pos,4.5,Color("#141923"),false,1.0)
func _draw_exits()->void:
	if comparison_clean:return
	var program:Dictionary=source.get("program",{})
	var step:=cell_size*zoom
	for exit_record:Dictionary in program.get("exits",[]):
		var color:=Color("#f2ce77") if exit_record.get("edited",false) else (Color("#c88bef") if exit_record.key==0xffff else Color("#60d9ed"))
		if int(exit_record.key)==0xffff:color=Color("#e09b68") if preview_exit(exit_record)==-1 else Color("#c88bef")
		for i in int(exit_record.span):
			var x:=int(exit_record.x)+(i if exit_record.mode==0 else 0)
			var y:=int(exit_record.y)+(i if exit_record.mode!=0 else 0)
			if x<0 or y<0 or x>=source.width or y>=source.height: continue
			if isometric:
				var quad:=_iso_quad(x,y,source.bundle)
				quad.append(quad[0])
				draw_polyline(quad,color,1.5)
			else:
				draw_rect(Rect2(origin+Vector2(x,y)*step,Vector2.ONE*step),color,false,1.5)

func _scene_texture(word:int,uv:Array[Vector2i]=[],allow_zero:bool=false)->Texture2D:
	if not show_art:return null
	if not uv.is_empty() and borrowed_uv_sources.has(word):
		var ref:Dictionary=borrowed_uv_sources[word]
		return ref.decoder.texture_word(ref.word,uv,preview_tick)
	if borrowed_cycles.has(word):
		var ref:Dictionary=borrowed_cycles[word]
		var decoder:NativeTiles=ref.decoder
		return decoder.floor_texture_word(ref.word,preview_tick) if ref.floor else decoder.texture_word(ref.word,[],preview_tick,ref.word==0)
	if borrowed_textures.has(word):return borrowed_textures[word]
	return tiles.texture_word(word,uv,preview_tick,allow_zero) if tiles else null

func _draw_world_quad(vertices:Array,word:int,uv:Array[Vector2i]=[],allow_zero:bool=false)->void:
	var q:=PackedVector2Array()
	for v:Vector3 in vertices:q.append(_iso_point(v.x,v.y,v.z))
	_draw_projected_quad(q,word,uv,allow_zero)

func _draw_projected_quad(q:PackedVector2Array,word:int,uv:Array[Vector2i]=[],allow_zero:bool=false)->void:
	if q.size()!=4:return
	var bounds:=Rect2(q[0],Vector2.ZERO)
	for point in q:bounds=bounds.expand(point)
	if not bounds.intersects(Rect2(Vector2.ZERO,size)):return
	var tex:Texture2D=_scene_texture(word,uv,allow_zero)
	if not tex and show_art:return
	var coords:=[Vector2.ZERO,Vector2(1,0),Vector2(0,1),Vector2.ONE]
	# Native FT4 split, robust for projected degenerate/crossed faces.
	for tri in [[0,1,2],[1,3,2]]:
		var a:Vector2=q[tri[0]]
		var b:Vector2=q[tri[1]]
		var c:Vector2=q[tri[2]]
		if absf((b-a).cross(c-a))<0.01:continue
		draw_polygon(PackedVector2Array([a,b,c]),PackedColorArray([Color.WHITE if tex else Color("#6f8092")]),PackedVector2Array([coords[tri[0]],coords[tri[1]],coords[tri[2]]]),tex)

## Only opt-in complete custom walls receive view-facing culling. The
## original retail renderer and ordinary scene artwork remain unchanged.
func _classify_reverse_walls()->void:
	var builder:=preload("res://reverse_retaining_builder.gd")
	var wall_ids:Dictionary={}
	for material in source.get("borrowed",[]):
		if int(material.category)==2:wall_ids[int(material.id)]=true
	var queue:Array[Vector2i]=[]
	# Explicitly outward-authored vertical walls can bound a sloping or
	# diagonal cap, not only an exact axis-aligned native retaining edge.
	# Locate the physical high terrain just inward of each top edge.
	var outward_offsets:Dictionary={}
	for group in source.get("construction_groups",[]):
		for i in group.get("outward_cull",[]).size():
			if group.outward_cull[i]:outward_offsets[int(group.records[i])]=true
	for r in scene.records:
		if not outward_offsets.has(int(r.offset)) or int(r.op)!=0:continue
		for face in SceneRecords.quads(source,r):
			var v:Array=face.vertices
			var a:Vector3=v[0];var b:Vector3=v[1]
			var delta:=Vector2(b.x-a.x,b.y-a.y)
			var inward:=Vector2(delta.y,-delta.x).normalized()
			for t in [0.125,0.375,0.625,0.875]:
				var top:=a.lerp(b,t)
				for span in [0.125,0.375,0.625,0.875]:
					var p:=Vector2i(Vector2(top.x,top.y)+inward*span)
					if p.x<1 or p.y<1 or p.x>=int(source.width)-1 or p.y>=int(source.height)-1 or enclosed_wall_cells.has(p):continue
					var c:=Codec.cell(source,p.x,p.y)
					if not c.ok or not c.tile or c.corners.min()<=maxf(v[2].z,v[3].z) or c.corners.min()>top.z+1 or c.corners.max()<top.z-1:continue
					enclosed_wall_cells[p]=true;queue.append(p)
	for r in scene.records:
		if int(r.op)!=0:continue
		var faces:=SceneRecords.quads(source,r)
		if faces.size()!=1:continue
		var q:Dictionary=faces[0];var word:int=q.word
		if not Borrow.is_marker(word) or not wall_ids.has(word&Borrow.ID_MASK):continue
		var lo:=Vector3(INF,INF,INF);var hi:=Vector3(-INF,-INF,-INF)
		for v:Vector3 in q.vertices:lo=lo.min(v);hi=hi.max(v)
		var west:bool=lo.x==hi.x and hi.y-lo.y==1
		if not west and not (lo.y==hi.y and hi.x-lo.x==1):continue
		if lo.x!=floor(lo.x) or lo.y!=floor(lo.y):continue
		var p:=Vector2i(lo.x,lo.y);var e:=builder.edge(source,p,west)
		if e.is_empty() or builder.sig(q.vertices)!=builder.sig(e.vertices):continue
		reverse_wall_records[int(r.offset)]=west
		if not enclosed_wall_cells.has(p):enclosed_wall_cells[p]=true;queue.append(p)
	# Trace the same-height connected high-side surface so its opposing
	# positive native links do not show through the terrace from behind.
	var at:=0
	while at<queue.size():
		var p:=queue[at];at+=1
		var here:=Codec.cell(source,p.x,p.y)
		if not here.ok or not here.tile:continue
		for delta in [Vector2i.RIGHT,Vector2i.DOWN,Vector2i.LEFT,Vector2i.UP]:
			var n:Vector2i=p+delta
			if enclosed_wall_cells.has(n) or n.x<1 or n.y<1 or n.x>=int(source.width)-1 or n.y>=int(source.height)-1:continue
			var there:=Codec.cell(source,n.x,n.y)
			if there.tile and there.corners==here.corners:enclosed_wall_cells[n]=true;queue.append(n)

func _draw_wall(x:int,y:int,east:bool)->void:
	# Enclosure backface selection assumes the reverse scene face is
	# drawn. Terrain-only isolation deliberately omits those scene faces,
	# so preserve the original positive terrain links for comparison.
	if enclosed_wall_cells.has(Vector2i(x,y)) and not comparison_scene_only and not comparison_terrain_only and orbit_quarter not in ([0,3] if east else [0,1]):return
	if suppressed_wall_cells.has(Vector3i(x,y,2 if east else 1)):return
	var bytes:PackedByteArray=source.bundle
	var w:int=source.width
	var h:int=source.height
	if not SceneRecords.edge(bytes,w,h,x,y,east):return
	var word:int=borrowed_wall_markers.get(Vector3i(x,y,2 if east else 1),SceneRecords.wall_word(source,x,y,east))
	# A newly authored edge has no original descriptor. Do not steal adjacent words.
	if word==0 and SceneRecords.wall_offset(source,x,y,east)<0:return
	var vertices:Array[Vector3]=[]
	if east:
		vertices=[Vector3(x+1,y+1,SceneRecords.corner(bytes,w,h,x,y,3)),Vector3(x+1,y,SceneRecords.corner(bytes,w,h,x,y,1)),Vector3(x+1,y+1,SceneRecords.corner(bytes,w,h,x+1,y,2)),Vector3(x+1,y,SceneRecords.corner(bytes,w,h,x+1,y,0))]
	else:
		vertices=[Vector3(x,y+1,SceneRecords.corner(bytes,w,h,x,y,2)),Vector3(x+1,y+1,SceneRecords.corner(bytes,w,h,x,y,3)),Vector3(x,y+1,SceneRecords.corner(bytes,w,h,x,y+1,0)),Vector3(x+1,y+1,SceneRecords.corner(bytes,w,h,x,y+1,1))]
	_draw_world_quad(vertices,word,[],word==0)

func _draw_color_quad(vertices:Array[Vector3],colors:Array[Color])->void:
	var q:=PackedVector2Array()
	for v in vertices:q.append(_iso_point(v.x,v.y,v.z))
	if q.size()!=4 or colors.size()!=4:return
	for tri in [[0,1,2],[1,3,2]]:
		var a:Vector2=q[tri[0]];var b:Vector2=q[tri[1]];var c:Vector2=q[tri[2]]
		if absf((b-a).cross(c-a))<0.01:continue
		draw_polygon(PackedVector2Array([a,b,c]),PackedColorArray([colors[tri[0]],colors[tri[1]],colors[tri[2]]]))

func _draw_plume_preview(r:Dictionary)->void:
	if not show_parts:return
	var b:PackedByteArray=source.bundle
	var x:=int(r.x);var y:=int(r.y)
	if x<2 or y<1 or x>=int(source.width)-1 or y>=int(source.height)-1:return
	var decoder:NativeTiles=tiles
	if b[r.offset+2]==2:
		var marker:=b.decode_u32(r.offset+4)
		if not borrowed_uv_sources.has(marker):return
		decoder=borrowed_uv_sources[marker].decoder
	if not decoder:return
	var phase:=preview_tick&7
	var swing:=absi(16-((preview_tick&0x1fff)>>8))
	var ground:=SceneRecords.corner(b,source.width,source.height,x-1,y,0)
	var tex_uv:=[Vector2.ZERO,Vector2(1,0),Vector2(0,1),Vector2.ONE]
	for i in 8:
		var jitter:=(preview_tick/2+i*3+x-1+y)&3
		var spread:=float(phase*4+32*(i+1)+jitter)/128.0
		var sway:=float((phase+8*i)*swing/10)/128.0
		var z:=ground+float(phase)/2.0+4.0*i
		var cx:=float(x-1)+sway;var cy:=float(y)-sway
		var q:=[_iso_point(cx-spread,cy-spread,z),_iso_point(cx+spread,cy-spread,z),_iso_point(cx-spread,cy+spread,z),_iso_point(cx+spread,cy+spread,z)]
		var word:=0xba009124|((((7-i)*8+(7-phase))/4)<<19)
		var tex:Texture2D=decoder.texture_word(word,[],preview_tick) if show_art else null
		if not tex and show_art:continue
		for tri in [[0,1,2],[1,3,2]]:
			var a:Vector2=q[tri[0]];var c:Vector2=q[tri[1]];var d:Vector2=q[tri[2]]
			if absf((c-a).cross(d-a))<0.01:continue
			draw_polygon(PackedVector2Array([a,c,d]),PackedColorArray([Color(1,1,1,0.5) if tex else Color(0.7,0.8,0.9,0.3)]),PackedVector2Array([tex_uv[tri[0]],tex_uv[tri[1]],tex_uv[tri[2]]]),tex)

func _draw_source_effect(r:Dictionary)->bool:
	if int(r.op)==15:
		if not comparison_clean:_draw_plume_preview(r)
		return true
	var effects:=preload("res://scene_effects.gd")
	var mask:=effects.flat_mask(int(r.op))
	var bytes:PackedByteArray=source.bundle
	var w:=int(source.width);var h:=int(source.height);var x:=int(r.x);var y:=int(r.y)
	if mask:
		if not show_parts or not show_flat_masks:return true
		var word:=0
		if bytes[r.offset+2]==2:word=bytes.decode_u16(r.offset+4)
		else:
			var values:=effects.inactive_colors(source)
			if not values.ok:return true
			word=int(values.colors[mask>>3])
		var color:=effects.rgb555(word)
		var colors:Array[Color]=[color,color,color,color]
		if mask&1:draw_colored_polygon(_iso_quad(x,y,bytes),color)
		if (mask&2) and show_walls and SceneRecords.edge(bytes,w,h,x,y,false):
			var south:Array[Vector3]=[Vector3(x,y+1,SceneRecords.corner(bytes,w,h,x,y,2)),Vector3(x+1,y+1,SceneRecords.corner(bytes,w,h,x,y,3)),Vector3(x,y+1,SceneRecords.corner(bytes,w,h,x,y+1,0)),Vector3(x+1,y+1,SceneRecords.corner(bytes,w,h,x,y+1,1))]
			_draw_color_quad(south,colors)
		if (mask&4) and show_walls and SceneRecords.edge(bytes,w,h,x,y,true):
			var east:Array[Vector3]=[Vector3(x+1,y+1,SceneRecords.corner(bytes,w,h,x,y,3)),Vector3(x+1,y,SceneRecords.corner(bytes,w,h,x,y,1)),Vector3(x+1,y+1,SceneRecords.corner(bytes,w,h,x+1,y,2)),Vector3(x+1,y,SceneRecords.corner(bytes,w,h,x+1,y,0))]
			_draw_color_quad(east,colors)
		return true
	if int(r.op)!=33:return false
	if not show_parts:return true
	# Preview interpolates native vertex RGB; the live GPU is authoritative
	# for PSX semi-transparency and draw mode interactions.
	for p in range(int(r.offset)+4,int(r.end),32):
		if p+32>int(r.end):break
		var vertices:Array[Vector3]=[];var colors:Array[Color]=[]
		var alpha:=0.5 if bytes[p+19]&0x80 else 1.0
		for j in 4:
			vertices.append(SceneRecords.vertex(bytes,p+4*j,float(x)+0.5,float(y)+0.5))
			var c:=p+16+4*j
			colors.append(Color(float(bytes[c+2])/255.0,float(bytes[c+1])/255.0,float(bytes[c])/255.0,alpha))
		_draw_color_quad(vertices,colors)
	return true


func _draw_rotating_record(r:Dictionary)->void:
	var rot:=preload("res://native_rotation.gd");var data:=rot.decode(source,r)
	if data.is_empty():return
	_draw_rotating_data(data)

func _draw_rotating_data(data:Dictionary)->void:
	var rot:=preload("res://native_rotation.gd")
	var pivot:Vector3=data.origin;var screen:=_iso_point(pivot.x,pivot.y,pivot.z);var step:=cell_size*zoom
	# Project fixed-point model offsets at the pivot rather than adding
	# them to large map coordinates first. Moving the same rotor no longer
	# introduces single-pixel rounding artifacts at distant source anchors.
	for part in data.parts:
		var q:=PackedVector2Array()
		for v in rot.local_vertices(data,part,preview_tick):
			var at:=_rotated(v.x,v.y)
			q.append(screen+Vector2((at.x-at.y)*step*0.7,(at.x+at.y)*step*0.36-v.z*step*0.125))
		_draw_projected_quad(q,int(part.word))

func _draw_record(r:Dictionary)->void:
	if reverse_wall_records.has(int(r.offset)):
		if not show_walls:return
		var west:bool=reverse_wall_records[int(r.offset)]
		if not comparison_scene_only and orbit_quarter not in ([1,2] if west else [2,3]):return
		for q in SceneRecords.quads(source,r,preview_tick):_draw_world_quad(q.vertices,q.word)
		return
	if _draw_source_effect(r):return
	var b:PackedByteArray=source.bundle
	if SceneRecords.pair_type(r.op):
		if not show_vegetation:return
	elif r.op==39:
		if not show_billboards or SceneRecords.condition(b.decode_u16(r.offset),preview_flags,_native_camera_angle())!=1:return
		var sprite:=SceneRecords.sprite(source,r)
		if sprite.is_empty():return
		var pos:Vector3=sprite.position
		var rect:Rect2=sprite.box
		# Native RotTransPers returns SZ3 >> 2. The sprite uses 1125/z,
		# while field geometry sets H=1000. Relative world scale is 4.5.
		var scale:=cell_size*zoom*4.5/128.0
		rect=Rect2(_iso_point(pos.x,pos.y,pos.z)+rect.position*scale,rect.size*scale).abs()
		if not rect.intersects(Rect2(Vector2.ZERO,size)):return
		var tex:Texture2D=_scene_texture(sprite.word)
		if tex:draw_texture_rect(tex,rect,false)
		elif not show_art:draw_rect(rect,Color("#9a806e"),false)
		return
	elif r.op in [4,52] or (r.op>=63 and r.op<=74):
		if not show_walls:return
	elif r.op==34:
		if not show_parts or SceneRecords.condition(b.decode_u16(r.offset),preview_flags,_native_camera_angle())!=1:return
		_draw_rotating_record(r);return
	elif r.op in [0,16]:
		if not show_parts or SceneRecords.condition(b.decode_u16(r.offset),preview_flags,_native_camera_angle())!=1:return
	else:return
	for q:Dictionary in SceneRecords.quads(source,r,preview_tick):
		var uv:Array[Vector2i]=[]
		if q.has("uv"):uv.assign(q.uv)
		_draw_world_quad(q.vertices,q.word,uv)

func _floor_texture(pos:Vector2i,tile:int,iso:bool)->Texture2D:
	if not show_art or not tiles or tile==0:return null
	if floor_preview.has(pos):return floor_preview[pos]
	if not paint_preview.has(pos) and auto_shade_textures.has(pos):return auto_shade_textures[pos]
	if not paint_preview.has(pos) and borrowed_floor_textures.has(pos):
		return _scene_texture(borrowed_floor_markers[pos]) if iso and borrowed_floor_markers.has(pos) else borrowed_floor_textures[pos]
	if source.tiles+tile*4+4>source.bundle.size():return null
	var word:int=source.bundle.decode_u32(source.tiles+tile*4)
	if iso:return tiles.floor_texture_word(word,preview_tick)
	var swatch:=tiles.swatch(tile)
	return swatch if swatch else tiles.floor_texture_word(word)

## A single fully opaque rectangular prism has no interpenetrating faces.
## Draw the visible cap and two sides with exactly the native terrain
## polygon sampling path, instead of introducing a second raster sampler.
func _prism_faces(group:Dictionary)->Dictionary:
	if group.records.size()!=5:return {}
	var quads:Array=[];var lo:=Vector3(INF,INF,INF);var hi:=Vector3(-INF,-INF,-INF)
	for record:Dictionary in group.records:
		if record.get("uv_rect",[0,0,256,256])!=[0,0,256,256] or int(record.get("alpha_mode",0))!=0:return {}
		var qs:=SceneRecords.quads(source,record)
		if qs.size()!=1:return {}
		var q:Dictionary=qs[0]
		var texture:Texture2D=_scene_texture(q.word)
		if texture==null or borrowed_cycles.has(int(q.word)) or texture.get_image().detect_alpha()!=Image.ALPHA_NONE:return {}
		q["tag"]=source.bundle.decode_u16(record.offset)
		for p:Vector3 in q.vertices:lo=lo.min(p);hi=hi.max(p)
		quads.append(q)
	if lo.x>=hi.x or lo.y>=hi.y or lo.z>=hi.z:return {}
	var expected:Dictionary={
		"top":[Vector3(lo.x,lo.y,hi.z),Vector3(hi.x,lo.y,hi.z),Vector3(lo.x,hi.y,hi.z),Vector3(hi.x,hi.y,hi.z)],
		"north":[Vector3(lo.x,lo.y,hi.z),Vector3(hi.x,lo.y,hi.z),Vector3(lo.x,lo.y,lo.z),Vector3(hi.x,lo.y,lo.z)],
		"south":[Vector3(lo.x,hi.y,hi.z),Vector3(hi.x,hi.y,hi.z),Vector3(lo.x,hi.y,lo.z),Vector3(hi.x,hi.y,lo.z)],
		"west":[Vector3(lo.x,hi.y,hi.z),Vector3(lo.x,lo.y,hi.z),Vector3(lo.x,hi.y,lo.z),Vector3(lo.x,lo.y,lo.z)],
		"east":[Vector3(hi.x,hi.y,hi.z),Vector3(hi.x,lo.y,hi.z),Vector3(hi.x,hi.y,lo.z),Vector3(hi.x,lo.y,lo.z)]}
	var faces:Dictionary={}
	for q:Dictionary in quads:
		var match_key:=""
		for side in expected:
			var ok:=true
			for i in 4:
				if q.vertices[i]!=expected[side][i]:ok=false;break
			if ok:match_key=side;break
		if match_key.is_empty() or faces.has(match_key):return {}
		faces[match_key]=q
	if faces.size()!=5:return {}
	return faces

func _draw_prism(index:int,group:Dictionary)->bool:
	if not show_art:return false
	if not prism_cache.has(index):prism_cache[index]=_prism_faces(group)
	var faces:Dictionary=prism_cache[index]
	if faces.is_empty():return false
	var top:Dictionary=faces.top
	if SceneRecords.condition(top.tag,preview_flags,_native_camera_angle())==1:
		var q:=PackedVector2Array()
		for j in [0,1,3,2]:
			var p:Vector3=top.vertices[j]
			q.append(_iso_point(p.x,p.y,p.z))
		var uv:=PackedVector2Array([Vector2.ZERO,Vector2.RIGHT,Vector2.ONE,Vector2.DOWN])
		draw_polygon(q,PackedColorArray([Color.WHITE,Color.WHITE,Color.WHITE,Color.WHITE]),uv,_scene_texture(top.word))
	var prism_visible:Array=[["south","east"],["south","west"],["north","west"],["north","east"]][orbit_quarter]
	for side in prism_visible:
		var face:Dictionary=faces[side]
		if SceneRecords.condition(face.tag,preview_flags,_native_camera_angle())==1:_draw_world_quad(face.vertices,face.word)
	return true

## A native diagonal retaining face meets its triangular cap only along
## one shared edge, without interpenetrating geometry. Reuse the original FT4
## path for both faces, avoiding an extra CPU raster sampling pass.
func _draw_diagonal_pair(group:Dictionary)->bool:
	if group.records.size()!=2:return false
	var quads:Array=[]
	for rec in group.records:
		if rec.get("uv_rect",[0,0,256,256])!=[0,0,256,256] or int(rec.get("alpha_mode",0))!=0:return false
		var qs:=SceneRecords.quads(source,rec)
		if qs.size()!=1:return false
		quads.append(qs[0])
	var wall:Array=quads[0].vertices;var cap:Array=quads[1].vertices
	if wall.size()!=4 or cap.size()!=4:return false
	var a:Vector3=wall[0];var b:Vector3=wall[1];var c:Vector3=wall[2];var d:Vector3=wall[3]
	if b-a!=Vector3(1,1,0) or c.x!=a.x or c.y!=a.y or c.z>=a.z or d-c!=Vector3(1,1,0) or cap!=[a,a+Vector3(1,0,0),a,b]:return false
	for i in 2:
		var rec:Dictionary=group.records[i]
		if SceneRecords.condition(source.bundle.decode_u16(rec.offset),preview_flags,_native_camera_angle())==1:_draw_world_quad(quads[i].vertices,quads[i].word)
	return true


## Opt-in original construction walls have an explicitly outward ordered
## vertical face. Camera-facing rejection is geometric; no asset-name tests.
func _outward_visible(q:Dictionary)->bool:
	var v:Array=q.vertices
	var d:Vector3=v[1]-v[0]
	var normal:=Vector2(-d.y,d.x)
	var camera:Vector2=[Vector2(1,1),Vector2(-1,1),Vector2(-1,-1),Vector2(1,-1)][orbit_quarter]
	return normal.dot(camera)>0.00001
func _draw_construction(index:int)->void:
	if not show_parts:return
	var group:Dictionary=construction_sort_groups[index]
	if group.get("native_rows",false):
		var rows:Array=group.records.duplicate();rows.sort_custom(_scene_event_less)
		for r in rows:_draw_record(r)
		return
	var outward:bool=group.records.any(func(r):return r.get("outward_cull",false))
	if not outward and (_draw_prism(index,group) or _draw_diagonal_pair(group)):return
	if outward and group.records.size()==1 and group.records[0].get("uv_rect",[0,0,256,256])==[0,0,256,256] and int(group.records[0].get("alpha_mode",0))==0:
		var r:Dictionary=group.records[0]
		if not SceneRecords.condition(source.bundle.decode_u16(r.offset),preview_flags,_native_camera_angle())==1:return
		for q in SceneRecords.quads(source,r):
			if (comparison_scene_only and not placement_ghost_only) or _outward_visible(q):_draw_world_quad(q.vertices,q.word)
		return
	# Single qualified palette-cycling water quads use the ordinary
	# draw path, retaining source palette frames instead of raster-caching.
	if group.records.size()==1:
		var rec:Dictionary=group.records[0]
		var qs:=SceneRecords.quads(source,rec)
		if qs.size()==1 and borrowed_cycles.has(int(qs[0].word)):
			if SceneRecords.condition(source.bundle.decode_u16(rec.offset),preview_flags,_native_camera_angle())==1:_draw_world_quad(qs[0].vertices,qs[0].word)
			return
	var step:=cell_size*zoom
	var phase:=Vector2(fposmod(origin.x,1.0),fposmod(origin.y,1.0))
	var key:="%d:%d:%.5f:%.5f:%.5f:%d"%[index,orbit_quarter,step,phase.x,phase.y,int(comparison_scene_only)]
	if not construction_render_cache.has(key):
		var lo:=Vector2(INF,INF);var hi:=Vector2(-INF,-INF)
		for record:Dictionary in group.records:
			for quad:Dictionary in SceneRecords.quads(source,record):
				for vertex:Vector3 in quad.vertices:
					var point:=_iso_point(vertex.x,vertex.y,vertex.z)
					lo=lo.min(point);hi=hi.max(point)
		if not Rect2(lo,hi-lo).intersects(Rect2(Vector2.ZERO,size)):return
		if construction_render_cache.size()>=64:construction_render_cache.erase(construction_render_cache.keys()[0])
		var faces:Array=[]
		for record:Dictionary in group.records:
			if SceneRecords.condition(source.bundle.decode_u16(record.offset),preview_flags,_native_camera_angle())!=1:continue
			for quad:Dictionary in SceneRecords.quads(source,record):
				if record.get("outward_cull",false) and (not comparison_scene_only or placement_ghost_only) and not _outward_visible(quad):continue
				faces.append({"vertices":quad.vertices,"texture":_scene_texture(quad.word),"uv_rect":record.get("uv_rect",[0,0,256,256]),"alpha_mode":record.get("alpha_mode",0)})
		construction_render_cache[key]=ConstructionRaster.render(faces,orbit_quarter,512,step,phase)
	var raster:Dictionary=construction_render_cache[key]
	if raster.is_empty():return
	var box:Rect2=raster.bounds
	draw_texture_rect(raster.texture,Rect2(origin+box.position*step,box.size*step),false,Color.WHITE if show_art else Color(0.52,0.62,0.71))

## A horizontal scene surface physically below all terrain corners it covers
## is an underlay (e.g. water below the AREA060 bridge), not a roof/prop.
## Render it before opaque ground and walls to preserve real scene occlusion.
func _is_ground_underlay(record:Dictionary)->bool:
	if record.op!=0:return false
	var quads:=SceneRecords.quads(source,record)
	if quads.is_empty():return false
	var bytes:PackedByteArray=source.bundle;var w:int=source.width;var h:int=source.height
	for q in quads:
		var v:Array=q.vertices
		if v.size()!=4 or not v.all(func(p):return is_equal_approx(p.z,v[0].z)):return false
		var low:=Vector2(INF,INF);var high:=Vector2(-INF,-INF)
		for p:Vector3 in v:low=low.min(Vector2(p.x,p.y));high=high.max(Vector2(p.x,p.y))
		if high.x<=low.x or high.y<=low.y or high.x-low.x>4 or high.y-low.y>4:return false
		for y in range(floori(low.y),ceili(high.y)):
			for x in range(floori(low.x),ceili(high.x)):
				if x<0 or y<0 or x>=w or y>=h or not bytes.decode_u16(source.grid+2*(y*w+x)):return false
				for k in 4:
					if SceneRecords.corner(bytes,w,h,x,y,k)<=v[0].z:return false
	return true

func _draw_ground_underlays()->void:
	if comparison_exclude_underlays or comparison_terrain_only:return
	for record in scene.get("records",[]):
		if not underlay_records.has(int(record.offset)) or construction_records.has(int(record.offset)):continue
		if comparison_isolation==0 or (comparison_isolation==1 and (comparison_cells.has(Vector2i(record.x,record.y)) or comparison_scene_cells.has(Vector2i(record.x,record.y)))):_draw_record(record)
	for i:int in underlay_groups:
		if comparison_isolation==0 or (comparison_isolation==2 and i==comparison_group):_draw_construction(i)

## The native field renderer uses g_AreaDrawMode == GFX_LAYER_FIELD_SCENE.
## Area_DrawPartQuads sends 0x4000 texture flags to other ordering tables;
## do not pull these records into the ordinary field-row queue.
func _field_row_record(r:Dictionary)->bool:
	var op:int=r.op
	if SceneRecords.pair_type(op):return show_vegetation
	if op in [4,52] or (op>=63 and op<=74):return show_walls
	if op==39:return show_billboards
	if op in [15,16,34]:return show_parts
	if op==0 and show_parts:
		var bytes:PackedByteArray=source.bundle
		for at in range(int(r.offset)+20,int(r.end),20):
			if bytes.decode_u32(at)&0x4000:return false
		return true
	return false

## An authored group is rasterized as a single 3D object. Its old center
## is only a scene-sort hint: drawing there lets front footprint floor
## cells erase its base. Wait until the entire horizontal footprint has
## been visited, while keeping native individual scene records row-based.
func _group_field_row(group:Dictionary)->int:
	var cache:Dictionary=group.get("field_rows",{})
	if cache.has(orbit_quarter):return int(cache[orbit_quarter])
	var farthest:=float(_rotated(group.x,group.y).x+_rotated(group.x,group.y).y)
	for record:Dictionary in group.records:
		for q:Dictionary in SceneRecords.quads(source,record,preview_tick):
			for v:Vector3 in q.vertices:
				var p:=_rotated(v.x,v.y);farthest=maxf(farthest,p.x+p.y)
	var end:=ceili(farthest)+1;cache[orbit_quarter]=end;group.field_rows=cache;return end

## Sprite-pair world vertices are anchored one cell west of record storage.
## The editor's floor packets use cell origins, so wait through the actual
## ground-contact footprint rather than cutting roots with coplanar grass.
## Truly nearer elevated terrain still arrives after the pair.
func _pair_field_row(record:Dictionary)->int:
	var cache:Dictionary=record.get("field_rows",{})
	if cache.has(orbit_quarter):return int(cache[orbit_quarter])
	var p:=_rotated(record.x,record.y);var max_depth:float=p.x+p.y
	for q:Dictionary in SceneRecords.quads(source,record):
		for v:Vector3 in q.vertices:
			var at:=_rotated(v.x,v.y);max_depth=maxf(max_depth,at.x+at.y)
	var end:=ceili(max_depth)+1;cache[orbit_quarter]=end;record.field_rows=cache;return end

## Opcode 39's record storage can be one cell east of the real sprite.
## In rotated editor views its floor used to be drawn after the sprite,
## burying the barrel/sack base. Determine the actual ground-contact
## depth from the native sprite anchor and the lower frame box. Elevated
## foreground cells still need to draw after the sprite.
func _billboard_field_row(record:Dictionary)->int:
	var cache:Dictionary=record.get("billboard_rows",{})
	if cache.has(orbit_quarter):return int(cache[orbit_quarter])
	var real:=SceneRecords.sprite(source,record)
	var stored:=_rotated(record.x,record.y)
	if real.is_empty():return int(stored.x+stored.y)
	var pos:Vector3=real.position;var box:Rect2=real.box
	var at:=_rotated(pos.x,pos.y);var anchor:=Vector2i(floori(pos.x),floori(pos.y));var rotated_anchor:=_rotated(anchor.x,anchor.y)
	var anchor_row:=int(rotated_anchor.x+rotated_anchor.y)
	# The cell-origin sort has different near-corner offsets per orbit.
	var near_delta:int=[0,-1,-2,-1][orbit_quarter]
	var bottom_depth:float=at.x+at.y+maxf(0.0,box.end.y)*4.5/(128.0*0.36)
	var end:=maxi(anchor_row+1,floori(bottom_depth)-near_delta+1)
	# Never postpone a sprite past a genuinely higher nearby foreground
	# tile. Its terrain and native wall are allowed to occlude the prop.
	var point:=Vector2((at.x-at.y)*0.7,(at.x+at.y)*0.36-pos.z*0.125)
	var sprite_rect:=Rect2(point+box.position*(4.5/128.0),box.size*(4.5/128.0))
	for y in range(anchor.y-2,anchor.y+3):
		for x in range(anchor.x-2,anchor.x+3):
			if x<1 or y<1 or x>=int(source.width)-1 or y>=int(source.height)-1:continue
			var c:=Codec.cell(source,x,y)
			if not c.tile or c.corners.max()<=pos.z:continue
			var p:=_rotated(x,y);var depth:=int(p.x+p.y)
			if depth<=anchor_row or depth>=end:continue
			var bounds:=Rect2()
			for k in 4:
				var corner:=_rotated(x+(k&1),y+(k>>1))
				var q:=Vector2((corner.x-corner.y)*0.7,(corner.x+corner.y)*0.36-float(c.corners[k])*0.125)
				bounds=Rect2(q,Vector2.ZERO) if k==0 else bounds.expand(q)
			if bounds.intersects(sprite_rect):end=mini(end,depth)
	cache[orbit_quarter]=end;record.billboard_rows=cache;return end

## An independently placed rotor may sit on the front of an authored
## housing, whose faces are rasterized together and scheduled as a group.
## Source field-row order alone hid the rotor behind that group even
## when it was physically closer to the camera. Use the actual separated
## world bounds for nearby attached housings; leave original source
## records and unrelated scenes on their existing native field order.
func _moving_field_row(record:Dictionary)->int:
	var data:=preload("res://native_rotation.gd").decode(source,record)
	var stored:=_rotated(record.x,record.y);var base:=int(stored.x+stored.y)
	if data.is_empty() or not data.parts.any(func(p):return Borrow.is_marker(int(p.word))):return base
	var lo:=Vector3(INF,INF,INF);var hi:=Vector3(-INF,-INF,-INF);var farthest:float=base
	for part in data.parts:
		for v in preload("res://native_rotation.gd").world_vertices(data,part,preview_tick):
			lo=lo.min(v);hi=hi.max(v)
			var p:=_rotated(v.x,v.y);farthest=maxf(farthest,p.x+p.y)
	var desired:=ceili(farthest)+1
	var lower:=-2147483647;var upper:=2147483647
	var camera:Vector2=[Vector2(1,1),Vector2(-1,1),Vector2(-1,-1),Vector2(1,-1)][orbit_quarter]
	for group in construction_sort_groups:
		if not group.records.all(_field_row_record):continue
		if not group.has("world_bounds"):
			var gl:=Vector3(INF,INF,INF);var gh:=Vector3(-INF,-INF,-INF)
			for r in group.records:
				for q in SceneRecords.quads(source,r):
					for v in q.vertices:gl=gl.min(v);gh=gh.max(v)
			group.world_bounds=[gl,gh]
		var gl:Vector3=group.world_bounds[0];var gh:Vector3=group.world_bounds[1]
		if hi.z<=gl.z or lo.z>=gh.z:continue
		var side:=Vector2.ZERO
		if hi.y>gl.y and lo.y<gh.y:
			if lo.x>=gh.x-0.001 and lo.x-gh.x<=0.75:side=Vector2.RIGHT
			elif hi.x<=gl.x+0.001 and gl.x-hi.x<=0.75:side=Vector2.LEFT
		if side==Vector2.ZERO and hi.x>gl.x and lo.x<gh.x:
			if lo.y>=gh.y-0.001 and lo.y-gh.y<=0.75:side=Vector2.DOWN
			elif hi.y<=gl.y+0.001 and gl.y-hi.y<=0.75:side=Vector2.UP
		if side==Vector2.ZERO:continue
		var row:=_group_field_row(group)
		if side.dot(camera)>0:lower=maxi(lower,row+1)
		else:upper=mini(upper,row-1)
	# Multiple separated attached housings can impose conflicting sort
	# constraints; don't invent an order for that ambiguous case.
	if lower>upper:return base
	return clampi(desired,lower,upper)

func _field_event_row(event:Dictionary)->int:
	if event.has("row"):return int(event.row)
	var p:=_rotated(event.x,event.y);return int(p.x+p.y)

func _draw_field_event(event:Dictionary)->void:
	if event.has("actor_frame"):_draw_actor_event(event)
	elif event.has("construction_group"):_draw_construction(int(event.construction_group))
	else:_draw_record(event)

func _draw_iso()->void:
	_draw_ground_underlays()
	var bytes:PackedByteArray=source.bundle
	var viewport:=Rect2(Vector2.ZERO,size)
	var w:=int(source.width)
	var h:=int(source.height)
	# Native field-scene packets are linked one cell row at a time.
	# Preserve the existing scene depth order, including authored mesh groups,
	# as field-scene events rather than drawing vegetation over all terrain.
	# Explicit non-field texture flags, source masks and underlays remain in
	# their separate paths. The construction group remains one raster unit.
	var row_events:Array=[]
	var scheduled_records:Dictionary={}
	var scheduled_groups:Dictionary={}
	if not comparison_scene_only and not comparison_terrain_only and comparison_isolation!=2:
		for r:Dictionary in scene.get("records",[]):
			if construction_records.has(int(r.offset)) or underlay_records.has(int(r.offset)):continue
			if not _field_row_record(r):continue
			var p:=Vector2i(r.x,r.y)
			if comparison_isolation==1 and not comparison_cells.has(p) and not comparison_scene_cells.has(p):continue
			var event:Dictionary=r
			if SceneRecords.pair_type(r.op):event=r.duplicate();event.row=_pair_field_row(r)
			elif r.op==39:event=r.duplicate();event.row=_billboard_field_row(r)
			elif r.op==34:event=r.duplicate();event.row=_moving_field_row(r)
			row_events.append(event);scheduled_records[int(r.offset)]=true
		if comparison_isolation==0 and show_parts:
			for i in construction_sort_groups.size():
				if underlay_groups.has(i):continue
				var group:Dictionary=construction_sort_groups[i]
				if group.get("native_rows",false) or not group.records.all(_field_row_record):continue
				row_events.append({"construction_group":i,"x":group.x,"y":group.y,"row":_group_field_row(group)});scheduled_groups[i]=true
		if comparison_isolation==0:row_events.append_array(actor_preview_events())
		row_events.sort_custom(func(a,b):return _field_event_row(a)<_field_event_row(b) if _field_event_row(a)!=_field_event_row(b) else _scene_event_less(a,b))
	var event_index:=0
	for cell:Vector2i in ([] if comparison_scene_only else _ordered_cells()):
		# Flush even for an unpainted, offscreen or comparison-excluded
		# cell; the original side record can sit in a lower/empty neighbor.
		if event_index<row_events.size():
			var rotated:=_rotated(cell.x,cell.y);var row_depth:=rotated.x+rotated.y
			while event_index<row_events.size():
				var event:Dictionary=row_events[event_index]
				if _field_event_row(event)>row_depth:break
				_draw_field_event(event);event_index+=1
		if comparison_isolation==2 or (comparison_isolation==1 and not comparison_cells.has(cell)):continue
		var x:=cell.x;var y:=cell.y
		var i:=y*w+x
		var tile:=int(paint_preview.get(Vector2i(x,y),bytes.decode_u16(source.grid+i*2)))
		if tile==0 and (comparison_clean or not source.get("blank_draft",false)): continue
		var quad:=_iso_quad(x,y,bytes)
		var bounds:=Rect2(quad[0],Vector2.ZERO)
		for point in quad: bounds=bounds.expand(point)
		if not bounds.intersects(viewport): continue
		var texture:Texture2D=_floor_texture(Vector2i(x,y),tile,true)
		var height:=bytes.decode_s8(48+i*4)
		var color:=Color.WHITE if texture else Color.from_hsv(0.35-clampf(float(height)/400.0,-0.2,0.2),0.48,clampf(0.57+float(height)/350.0,0.28,0.90))
		var uv:=PackedVector2Array([Vector2.ZERO,Vector2(1,0),Vector2.ONE,Vector2(0,1)])
		if tile==0:
			draw_colored_polygon(quad,Color("#263245"))
			var outline:=quad.duplicate()
			outline.append(outline[0])
			draw_polyline(outline,Color("#344359"),0.5)
			continue
		# For affine terrain, use camera-relative corner ordering so the GPU
		# triangulates the same screen-space diagonal at every quarter-turn.
		# Retain the original corner order for nonplanar native cells.
		if orbit_quarter!=0 and height+bytes.decode_s8(51+i*4)==bytes.decode_s8(49+i*4)+bytes.decode_s8(50+i*4):
			var ordered:=PackedVector2Array();var ordered_uv:=PackedVector2Array()
			for j in 4:
				var k:=posmod(j+orbit_quarter,4)
				ordered.append(quad[k]);ordered_uv.append(uv[k])
			quad=ordered;uv=ordered_uv
		draw_polygon(quad,PackedColorArray([color,color,color,color]),uv,texture)
		if show_walls:
			_draw_wall(x,y,false)
			_draw_wall(x,y,true)
		if show_collision and bytes[source.code+i]&0xf0 in [0x10,0x30]:
			draw_colored_polygon(quad,Color(0.95,0.60,0.12,0.5) if bytes[source.code+i]==0x30 else Color(0.87,0.14,0.17,0.5))
	# Flush records whose cell row lies beyond the authored floor extent.
	while event_index<row_events.size():
		_draw_field_event(row_events[event_index]);event_index+=1
	if show_zones:
		for zone:Dictionary in source.get("blank_settings",{}).get("zones",[]):
			for y in range(int(zone.y0),int(zone.y1)+1):
				for x in range(int(zone.x0),int(zone.x1)+1):
					draw_colored_polygon(_iso_quad(x,y,bytes),Color(0.1,0.85,0.65,0.24) if int(zone.rate)==0 else Color(0.9,0.5,0.1,0.24))
	# Static scene placements are separate from floor presence (overhangs/vegetation).
	var ordered:Array=scene.get("records",[]).filter(func(r):return not construction_records.has(int(r.offset)) and not underlay_records.has(int(r.offset)) and not scheduled_records.has(int(r.offset)))
	for i in construction_sort_groups.size():
		if underlay_groups.has(i) or scheduled_groups.has(i):continue
		var group:Dictionary=construction_sort_groups[i]
		if group.get("native_rows",false) and comparison_isolation!=2:continue
		ordered.append({"construction_group":i,"x":group.x,"y":group.y})
	ordered.sort_custom(_scene_event_less)
	for record:Dictionary in ([] if comparison_terrain_only else ordered):
		if record.has("construction_group"):
			if comparison_isolation==0 or (comparison_isolation==2 and int(record.construction_group)==comparison_group):_draw_construction(int(record.construction_group))
		elif comparison_isolation==0 or (comparison_isolation==1 and (comparison_cells.has(Vector2i(record.x,record.y)) or comparison_scene_cells.has(Vector2i(record.x,record.y)))):_draw_record(record)
	_draw_exits()
	_draw_spawns()
	_draw_sign_markers()
	for p:Vector2i in fidelity_marks:
		draw_colored_polygon(_iso_quad(p.x,p.y,bytes),fidelity_marks[p])
	for p in region:
		draw_colored_polygon(_iso_quad(p.x,p.y,bytes),Color(0.2,0.7,1,0.23))
	for p:Vector2i in object_preview:
		draw_colored_polygon(_iso_quad(p.x,p.y,bytes),object_preview[p] if object_preview[p] is Color else Color(0.2,0.8,0.6,0.35))
	for p:Vector2i in paint_invalid:
		var outline:=_iso_quad(p.x,p.y,bytes)
		outline.append(outline[0])
		draw_polyline(outline,Color("#f26959"),2.5)
	if selected.x>=0:
		var points:=_iso_quad(selected.x,selected.y,bytes)
		points.append(points[0])
		draw_polyline(points,Color("#f2ce77"),2.0)

func _pick_iso(point:Vector2)->Vector2i:
	var bytes:PackedByteArray=source.bundle
	var order:=_ordered_cells()
	for i in range(order.size()-1,-1,-1):
		var cell:Vector2i=order[i]
		if (source.get("blank_draft",false) or fidelity_marks.has(cell) or bytes.decode_u16(source.grid+2*(cell.y*source.width+cell.x))!=0) and Geometry2D.is_point_in_polygon(point,_iso_quad(cell.x,cell.y,bytes)):
			return cell
	return Vector2i(-1,-1)
func _draw_fence_preview()->void:
	if fence_preview.is_empty() or comparison_clean:return
	var builder:=preload("res://fence_builder.gd")
	var step:=cell_size*zoom
	for row in fence_preview:
		var edge:Vector3i=row.edge;var p:=Vector2i(edge.x,edge.y)
		var q:=p+(Vector2i.RIGHT if edge.z==0 else Vector2i.DOWN)
		var color:=Color("#f26959") if row.get("unsupported",false) else Color("#f2ce77") if row.gap else Color("#4be6b4")
		var a:=origin+Vector2(p)*step;var b:=origin+Vector2(q)*step
		if isometric:
			var z:=builder.heights(source.bundle,source.width,source.height,edge)
			a=_iso_point(p.x,p.y,z.x+(0 if row.gap else 8));b=_iso_point(q.x,q.y,z.y+(0 if row.gap else 8))
		draw_line(a,b,color,3.0,true);draw_circle(a,3.0,color);draw_circle(b,3.0,color)

func _draw() -> void:
	if not placement_ghost_only:_sync_placement_ghost()
	if comparison_isolation==0 and not placement_ghost_only:draw_rect(Rect2(Vector2.ZERO,size),Color("#111926"))
	if not source.get("ok",false):
		return
	if isometric:
		_draw_iso()
		_draw_fence_preview()
		_draw_camera_limits()
		_draw_construction_issues()
		return
	var step:=cell_size*zoom
	var bytes:PackedByteArray=source.bundle
	for y in int(source.height):
		for x in int(source.width):
			var i:int=y*source.width+x
			var tile:=int(paint_preview.get(Vector2i(x,y),bytes.decode_u16(source.grid+i*2)))
			if placement_ghost_only and tile==0:continue
			var height:=bytes.decode_s8(48+i*4)
			var c:=Color("#263245") if tile==0 else Color.from_hsv(0.35-clampf(float(height)/400.0,-0.2,0.2),0.48,clampf(0.57+float(height)/350.0,0.28,0.90))
			var rect:=Rect2(origin+Vector2(x,y)*step,Vector2(step-0.5,step-0.5))
			if rect.intersects(Rect2(Vector2.ZERO,size)):
				draw_rect(rect,c)
				if show_art and tiles and tile!=0:
					var texture:=_floor_texture(Vector2i(x,y),tile,false)
					if texture: draw_texture_rect(texture,rect,false)
				if show_collision and bytes[source.code+i]&0xf0 in [0x10,0x30] and (tile!=0 or not source.get("blank_draft",false)):
					draw_rect(rect,Color(0.95,0.60,0.12,0.5) if bytes[source.code+i]==0x30 else Color(0.87,0.14,0.17,0.5))
	_draw_exits()
	_draw_spawns()
	_draw_sign_markers()
	for p:Vector2i in fidelity_marks:
		draw_rect(Rect2(origin+Vector2(p)*step,Vector2.ONE*step),fidelity_marks[p])
	for p in region:
		draw_rect(Rect2(origin+Vector2(p)*step,Vector2.ONE*step),Color(0.2,0.7,1,0.23))
	if show_zones:
		for zone:Dictionary in source.get("blank_settings",{}).get("zones",[]):
			var rect:=Rect2(origin+Vector2(zone.x0,zone.y0)*step,Vector2(zone.x1-zone.x0+1,zone.y1-zone.y0+1)*step)
			draw_rect(rect,Color(0.1,0.85,0.65,0.24) if int(zone.rate)==0 else Color(0.9,0.5,0.1,0.24))
			draw_rect(rect,Color(0.1,0.85,0.65) if int(zone.rate)==0 else Color(0.9,0.5,0.1),false,2.0)
	for p:Vector2i in object_preview:
		draw_rect(Rect2(origin+Vector2(p)*step,Vector2.ONE*step),object_preview[p] if object_preview[p] is Color else Color(0.2,0.8,0.6,0.35))
	for p:Vector2i in paint_invalid:
		draw_rect(Rect2(origin+Vector2(p)*step,Vector2.ONE*step),Color("#f26959"),false,2.5)
	if selected.x>=0:
		draw_rect(Rect2(origin+Vector2(selected)*step,Vector2.ONE*step),Color("#f2ce77"),false,2.0)
	_draw_fence_preview()
	_draw_camera_limits()
	_draw_construction_issues()


func _cell_at(point:Vector2)->Vector2i:
	var pos:=_pick_iso(point) if isometric else Vector2i(((point-origin)/(cell_size*zoom)).floor())
	if pos.x<0 or pos.y<0 or pos.x>=source.width or pos.y>=source.height:return Vector2i(-1,-1)
	return pos

func _stroke_point(pos:Vector2i)->void:
	if pos.x<0:
		stroke_last=Vector2i(-1,-1)
		return
	if stroke_last.x>=0:
		for cell:Vector2i in Codec.region_cells(stroke_last,pos,2,0,source.width,source.height):
			stroke_cell.emit(cell)
	else:stroke_cell.emit(pos)
	stroke_last=pos
	stroke_updated.emit()
	# Smart terrain requests redraw only after a changed preview state.
	# Other brushes still update their simple highlight on each event.
	if tool_mode not in [5,6,11]:queue_redraw()

func _finish_stroke()->void:
	if not stroke_active:return
	stroke_active=false
	stroke_last=Vector2i(-1,-1)
	stroke_finished.emit()
	paint_preview.clear()
	floor_preview.clear()
	paint_invalid.clear()
	object_preview.clear()
	queue_redraw()

func _gui_input(event: InputEvent) -> void:
	if not source.get("ok",false):return
	if event is InputEventMouseButton:
		if not event.pressed and event.button_index==MOUSE_BUTTON_LEFT:
			_finish_stroke()
			return
		if not event.pressed:return
		if event.button_index==MOUSE_BUTTON_WHEEL_UP or event.button_index==MOUSE_BUTTON_WHEEL_DOWN:
			var old:=zoom
			zoom=clampf(zoom*(1.15 if event.button_index==MOUSE_BUTTON_WHEEL_UP else 1.0/1.15),0.3,5.0)
			origin=event.position-(event.position-origin)*(zoom/old)
			queue_redraw()
			accept_event()
		elif event.button_index==MOUSE_BUTTON_LEFT:
			var pos:=_cell_at(event.position)
			if pos.x<0:return
			selected=pos
			if tool_mode in [1,2,5,6,7,8,9,10,11,12,13,14,15,16,17,23,24]:
				stroke_active=true
				stroke_last=Vector2i(-1,-1)
				paint_preview.clear()
				floor_preview.clear()
				paint_invalid.clear()
				object_preview.clear()
				stroke_started.emit()
				_stroke_point(pos)
			elif tool_mode in [3,4,18,19,20,21,22,25]:
				canvas_action.emit(pos)
			else:cell_selected.emit(pos.x,pos.y)
			queue_redraw()
			accept_event()
	elif event is InputEventMouseMotion:
		if stroke_active:
			if event.button_mask&MOUSE_BUTTON_MASK_LEFT:_stroke_point(_cell_at(event.position))
			else:_finish_stroke()
			accept_event()
		elif event.button_mask&MOUSE_BUTTON_MASK_MIDDLE:
			origin+=event.relative
			queue_redraw()
		elif tool_mode in [3,7,8,9,10,18,19,20,21,22,25]:
			canvas_hover.emit(_cell_at(event.position))

func _draw_camera_limits()->void:
	if not show_camera_bounds:return
	var bounds:Dictionary=source.get("camera_bounds",{})
	if bounds.is_empty():return
	var points:=PackedVector2Array()
	for pos in [Vector2(bounds.x0,bounds.y0),Vector2(bounds.x1,bounds.y0),Vector2(bounds.x1,bounds.y1),Vector2(bounds.x0,bounds.y1),Vector2(bounds.x0,bounds.y0)]:
		points.append(_iso_point(pos.x,pos.y,0) if isometric else origin+(pos+Vector2(0.5,0.5))*cell_size*zoom)
	draw_polyline(points,Color("#41d9f4"),2.5)
	for i in 4:draw_circle(points[i],3.5,Color("#41d9f4"))

func _draw_sign_markers()->void:
	if comparison_clean:return
	for sign:Dictionary in source.get("blank_interactions",[]):
		var x:=int(sign.x);var y:=int(sign.y)
		var b:PackedByteArray=source.bundle
		var z:float=(SceneRecords.corner(b,source.width,source.height,x,y,1)+SceneRecords.corner(b,source.width,source.height,x,y,2))*0.5
		var p:=_iso_point(x+0.5,y+0.5,z) if isometric else origin+Vector2(x+0.5,y+0.5)*cell_size*zoom
		var active:=SceneRecords.condition(int(sign.get("condition",0x4001)),preview_flags)==1
		draw_circle(p,8.0,Color("#f8cd76") if active else Color("#758093"))
		draw_circle(p,8.0,Color("#3c2918"),false,1.5)
		draw_string(ThemeDB.fallback_font,p+Vector2(-2.5,4.5),"!" if active else "-",HORIZONTAL_ALIGNMENT_LEFT,-1,13,Color("#3c2918"))
