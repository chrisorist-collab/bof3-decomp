extends Control
signal clicked(x:int,y:int,erase:bool)
var document:Dictionary={}
var textures:Dictionary={}
var step:=48.0
func show_document(doc:Dictionary,images:Dictionary)->void:
	document=doc
	textures=images
	queue_redraw()
func _draw()->void:
	draw_rect(Rect2(Vector2.ZERO,size),Color("#111926"))
	if document.is_empty():return
	step=minf(size.x/document.width,size.y/document.height)
	for y in int(document.height):
		for x in int(document.width):
			var pos:=Vector2(x,y)*step
			draw_rect(Rect2(pos,Vector2.ONE*step),Color("#29384a"),false)
			var cell:=Vector2i(x,y)
			if textures.has(cell) and textures[cell]:
				draw_texture_rect(textures[cell],Rect2(pos+Vector2.ONE,Vector2.ONE*(step-2)),false)
	if document.has("anchor_x"):
		var anchor:=Vector2(document.anchor_x,document.anchor_y)*step
		draw_rect(Rect2(anchor,Vector2.ONE*step),Color("#f9c66a"),false,3)
		draw_circle(anchor+Vector2.ONE*step*0.5,4,Color("#f9c66a"))
func _gui_input(event:InputEvent)->void:
	if document.is_empty():return
	if event is InputEventMouseButton and event.pressed and event.button_index in [MOUSE_BUTTON_LEFT,MOUSE_BUTTON_RIGHT]:
		var cell:=Vector2i((event.position/step).floor())
		if cell.x>=0 and cell.y>=0 and cell.x<document.width and cell.y<document.height:
			clicked.emit(cell.x,cell.y,event.button_index==MOUSE_BUTTON_RIGHT)
			accept_event()
