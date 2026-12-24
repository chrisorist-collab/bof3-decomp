extends Control
## Diagnostic map grid: native tile presence and authored height colors, not the native renderer.
signal cell_selected(x: int,y: int)
const Codec := preload("res://area_codec.gd")
var source: Dictionary={}
const NativeTiles:=preload("res://native_tiles.gd")
var tiles:NativeTiles
var show_art:=true
var isometric:=false
var show_spawn_candidates:=false
var show_collision:=false
var selected:=Vector2i(-1,-1)
var region:Array[Vector2i]=[]
var zoom:=1.0
var origin:=Vector2(12,12)
var cell_size:=8.0
func display(value: Dictionary) -> void:
	if value.get("ok",false) and (tiles==null or tiles.source.get("source_sha256")!=value.get("source_sha256")):
		tiles=NativeTiles.new(value)
	source=value
	region.clear()
	selected=Vector2i(-1,-1)
	queue_redraw()
func toggle_projection()->void:
	isometric=not isometric
	origin=Vector2(size.x*0.5,30) if isometric else Vector2(12,12)
	queue_redraw()

func _iso_point(x:float,y:float,h:float)->Vector2:
	var step:=cell_size*zoom
	# Native grid cell pitch=128, corner height step=16; editor orthographic projection.
	return origin+Vector2((x-y)*step*0.7,(x+y)*step*0.36-h*step*0.125)

func _iso_quad(x:int,y:int,bytes:PackedByteArray)->PackedVector2Array:
	var i:int=y*source.width+x
	var a:=float(bytes.decode_s8(48+i*4))
	var b:=float(bytes.decode_s8(49+i*4))
	var c:=float(bytes.decode_s8(50+i*4))
	var d:=float(bytes.decode_s8(51+i*4))
	return PackedVector2Array([_iso_point(x,y,a),_iso_point(x+1,y,b),_iso_point(x+1,y+1,d),_iso_point(x,y+1,c)])

func _draw_spawns()->void:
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
		var color:=Color("#f2ce77") if record.conditions.is_empty() else Color("#e09b68")
		draw_circle(pos,3.5,color)
		draw_circle(pos,4.5,Color("#141923"),false,1.0)
func _draw_exits()->void:
	var program:Dictionary=source.get("program",{})
	var step:=cell_size*zoom
	for exit_record:Dictionary in program.get("exits",[]):
		var color:=Color("#c88bef") if exit_record.key==0xffff else Color("#60d9ed")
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

func _draw_iso()->void:
	var bytes:PackedByteArray=source.bundle
	var viewport:=Rect2(Vector2.ZERO,size)
	var w:=int(source.width)
	var h:=int(source.height)
	for diagonal in range(w+h-1):
		for x in range(maxi(0,diagonal-h+1),mini(w,diagonal+1)):
			var y:=diagonal-x
			var i:=y*w+x
			var tile:=bytes.decode_u16(source.grid+i*2)
			if tile==0: continue
			var quad:=_iso_quad(x,y,bytes)
			var bounds:=Rect2(quad[0],Vector2.ZERO)
			for point in quad: bounds=bounds.expand(point)
			if not bounds.intersects(viewport): continue
			var texture:Texture2D=tiles.swatch(tile) if show_art and tiles else null
			var height:=bytes.decode_s8(48+i*4)
			var color:=Color.WHITE if texture else Color.from_hsv(0.35-clampf(float(height)/400.0,-0.2,0.2),0.48,clampf(0.57+float(height)/350.0,0.28,0.90))
			var uv:=PackedVector2Array([Vector2.ZERO,Vector2(1,0),Vector2.ONE,Vector2(0,1)])
			draw_polygon(quad,PackedColorArray([color,color,color,color]),uv,texture)
			if show_collision and bytes[source.code+i]&0xf0==0x10:
				draw_colored_polygon(quad,Color(0.87,0.14,0.17,0.5))
	_draw_exits()
	_draw_spawns()
	for p in region:
		draw_colored_polygon(_iso_quad(p.x,p.y,bytes),Color(0.2,0.7,1,0.23))
	if selected.x>=0:
		var points:=_iso_quad(selected.x,selected.y,bytes)
		points.append(points[0])
		draw_polyline(points,Color("#f2ce77"),2.0)

func _pick_iso(point:Vector2)->Vector2i:
	var bytes:PackedByteArray=source.bundle
	var w:=int(source.width)
	var h:=int(source.height)
	for diagonal in range(w+h-2,-1,-1):
		for x in range(mini(w-1,diagonal),maxi(0,diagonal-h+1)-1,-1):
			var y:=diagonal-x
			if bytes.decode_u16(source.grid+2*(y*w+x))!=0 and Geometry2D.is_point_in_polygon(point,_iso_quad(x,y,bytes)):
				return Vector2i(x,y)
	return Vector2i(-1,-1)
func _draw() -> void:
	draw_rect(Rect2(Vector2.ZERO,size),Color("#111926"))
	if not source.get("ok",false):
		return
	if isometric:
		_draw_iso()
		return
	var step:=cell_size*zoom
	var bytes:PackedByteArray=source.bundle
	for y in int(source.height):
		for x in int(source.width):
			var i:int=y*source.width+x
			var tile:=bytes.decode_u16(source.grid+i*2)
			var height:=bytes.decode_s8(48+i*4)
			var c:=Color("#263245") if tile==0 else Color.from_hsv(0.35-clampf(float(height)/400.0,-0.2,0.2),0.48,clampf(0.57+float(height)/350.0,0.28,0.90))
			var rect:=Rect2(origin+Vector2(x,y)*step,Vector2(step-0.5,step-0.5))
			if rect.intersects(Rect2(Vector2.ZERO,size)):
				draw_rect(rect,c)
				if show_art and tiles and tile!=0:
					var texture:=tiles.swatch(tile)
					if texture: draw_texture_rect(texture,rect,false)
				if show_collision and bytes[source.code+i]&0xf0==0x10:
					draw_rect(rect,Color(0.87,0.14,0.17,0.5))
	_draw_exits()
	_draw_spawns()
	for p in region:
		draw_rect(Rect2(origin+Vector2(p)*step,Vector2.ONE*step),Color(0.2,0.7,1,0.23))
	if selected.x>=0:
		draw_rect(Rect2(origin+Vector2(selected)*step,Vector2.ONE*step),Color("#f2ce77"),false,2.0)
func _gui_input(event: InputEvent) -> void:
	if not source.get("ok",false):
		return
	if event is InputEventMouseButton and event.pressed:
		if event.button_index==MOUSE_BUTTON_WHEEL_UP or event.button_index==MOUSE_BUTTON_WHEEL_DOWN:
			var old:=zoom
			zoom=clampf(zoom*(1.15 if event.button_index==MOUSE_BUTTON_WHEEL_UP else 1.0/1.15),0.3,5.0)
			origin=event.position-(event.position-origin)*(zoom/old)
			queue_redraw()
			accept_event()
		elif event.button_index==MOUSE_BUTTON_LEFT:
			var pos:=_pick_iso(event.position) if isometric else Vector2i(((event.position-origin)/(cell_size*zoom)).floor())
			if pos.x>=0 and pos.y>=0 and pos.x<source.width and pos.y<source.height:
				selected=pos
				queue_redraw()
				cell_selected.emit(pos.x,pos.y)
				accept_event()
	elif event is InputEventMouseMotion and event.button_mask & MOUSE_BUTTON_MASK_MIDDLE:
		origin+=event.relative
		queue_redraw()
