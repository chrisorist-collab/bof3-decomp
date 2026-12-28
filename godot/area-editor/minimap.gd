extends Control
signal navigate(cell:Vector2)
var source:Dictionary={}
var tex:Texture2D
var map_rect:Rect2
func display(value:Dictionary)->void:
	source=value
	if not source.get("ok",false):return
	var image:=Image.create_empty(source.width,source.height,false,Image.FORMAT_RGBA8)
	var bytes:PackedByteArray=source.bundle
	for y in int(source.height):
		for x in int(source.width):
			var i:int=y*source.width+x
			if bytes.decode_u16(source.grid+2*i)!=0:
				var h:=float(bytes.decode_s8(48+4*i))
				image.set_pixel(x,y,Color.from_hsv(0.32,0.35,clampf(0.5+h/200.0,0.2,0.95)))
	tex=ImageTexture.create_from_image(image)
	queue_redraw()
func _draw()->void:
	draw_rect(Rect2(Vector2.ZERO,size),Color("#111926"))
	if not tex:return
	var scale:=minf(size.x/source.width,size.y/source.height)
	var dims:=Vector2(source.width,source.height)*scale
	map_rect=Rect2((size-dims)*0.5,dims)
	draw_texture_rect(tex,map_rect,false)
func _gui_input(event:InputEvent)->void:
	if event is InputEventMouseButton and event.pressed and event.button_index==MOUSE_BUTTON_LEFT and map_rect.has_point(event.position):
		navigate.emit((event.position-map_rect.position)/map_rect.size*Vector2(source.width,source.height))
		accept_event()
