extends SceneTree
func _initialize():call_deferred("run")
func run():
	var a:=OS.get_cmdline_user_args()
	var ui:Control=load("res://main.tscn").instantiate()
	root.add_child(ui)
	await process_frame
	ui.playtest.location=a[1]
	# Test-only: an active private process lifetime, never stopped by the fixture.
	ui.playtest.server_pid=OS.get_process_id()
	ui._show_native_view()
	await process_frame
	ui._update_native_view()
	var picture:=Image.load_from_file(a[1].path_join("client0-frame.png"))
	var actual:Texture2D=ui.native_screens[0].texture
	var success:bool=actual!=null and actual.get_image().get_data()==picture.get_data() and ui.native_status.text.contains("1/2 received")
	ui.playtest.server_pid=-1
	ui.native_view.hide()
	print("M5_NATIVE_VIEW_PASS ",success," exact native pixel buffer in editor TextureRect")
	quit(0 if success else 1)
