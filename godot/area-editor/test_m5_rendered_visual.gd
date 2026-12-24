extends SceneTree
func _initialize():call_deferred("run")
func run():
	var a:=OS.get_cmdline_user_args()
	var ui:Control=load("res://main.tscn").instantiate()
	root.add_child(ui)
	await process_frame
	ui._load_media(a[0])
	ui._open_area(9)
	ui.grid.toggle_projection()
	ui.grid.show_spawn_candidates=true
	ui.grid.zoom=3.0
	var pos:Vector2=ui.grid._iso_point(15.0,28.0,48.0)
	ui.grid.origin+=ui.grid.size*0.5-pos
	ui.grid.queue_redraw()
	await RenderingServer.frame_post_draw
	await RenderingServer.frame_post_draw
	var diagnostic:=root.get_texture().get_image()
	if diagnostic==null or diagnostic.is_empty():printerr("Did not render editor");quit(1);return
	if diagnostic.save_png(a[2].path_join("editor-diagnostic.png"))!=OK:quit(1);return
	ui.playtest.location=a[1]
	ui.playtest.server_pid=OS.get_process_id()
	ui._show_native_view()
	ui._update_native_view()
	if a.size()>4:
		ui.native_screens[0].get_parent().get_child(0).text=a[3]
		ui.native_screens[1].get_parent().get_child(0).text=a[4]
		ui.native_status.text="Matched-camera native renderer comparison (captured on this PC)"
		ui.native_poll_at=Time.get_ticks_msec()+5000
	await RenderingServer.frame_post_draw
	await RenderingServer.frame_post_draw
	var shot:Image=ui.native_view.get_texture().get_image()
	if shot==null or shot.is_empty():
		shot=root.get_texture().get_image()
	if shot==null or shot.is_empty():printerr("Did not render native panel");quit(1);return
	if shot.save_png(a[2].path_join("editor-native-view.png"))!=OK:quit(1);return
	var exact:=true
	for i in 2:
		var original:=Image.load_from_file(a[1].path_join("client%d-frame.png"%i))
		var tex:Texture2D=ui.native_screens[i].texture
		if tex==null or tex.get_image().get_data()!=original.get_data():exact=false
	ui.playtest.server_pid=-1
	ui.native_view.hide()
	print("M5_EDITOR_RENDERED_VISUAL_PASS ",exact," diagnostic=",diagnostic.get_size()," native=",shot.get_size())
	quit(0 if exact else 1)
