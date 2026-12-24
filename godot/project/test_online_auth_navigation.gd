extends SceneTree

var main: Control
func _initialize():
	call_deferred("run")
func press(code: Key, unicode:=0):
	var e:=InputEventKey.new()
	e.physical_keycode=code
	e.keycode=code
	e.unicode=unicode
	e.pressed=true
	Input.parse_input_event(e)
	await create_timer(0.12).timeout
	e=InputEventKey.new()
	e.physical_keycode=code
	e.keycode=code
	e.pressed=false
	Input.parse_input_event(e)
	await create_timer(0.25).timeout
func pad(button: JoyButton):
	var e:=InputEventJoypadButton.new()
	e.button_index=button
	e.pressed=true
	Input.parse_input_event(e)
	await create_timer(0.12).timeout
	e=InputEventJoypadButton.new()
	e.button_index=button
	e.pressed=false
	Input.parse_input_event(e)
	await create_timer(0.25).timeout
func phase() -> int:
	return main.bridge.call("online_snapshot")[0]
func shot(name: String):
	main.set_process(false)
	await create_timer(0.15).timeout
	var frame: Image=main.bridge.call("take_video_frame")
	main.set_process(true)
	if frame: frame.save_png(OS.get_environment("BOF3_ONLINE_CAPTURE_DIR").path_join(name+".png"))
func run():
	main=load("res://main.tscn").instantiate()
	root.add_child(main)
	var end:=Time.get_ticks_msec()+40000
	while Time.get_ticks_msec()<end and phase()!=5:
		await press(KEY_ENTER,13)
	if phase()!=5:
		push_error("Title unavailable focus="+str(root.has_focus()));quit(1);return
	await create_timer(0.7).timeout
	await shot("title-before-selection")
	await press(KEY_DOWN)
	await shot("title-selected")
	await press(KEY_ENTER,13)
	end=Time.get_ticks_msec()+10000
	while Time.get_ticks_msec()<end and phase()!=8: await process_frame
	if phase()!=8:
		push_error("Auth unavailable focus="+str(root.has_focus()));quit(2);return
	await create_timer(0.5).timeout
	await shot("main")
	main.online.recents.names.assign(["TestAlice", "TestBob"])
	main.online.recents.refresh()
	await press(KEY_LEFT);await press(KEY_ENTER,13);await shot("recent")
	await press(KEY_ENTER,13);await shot("recent-password")
	await press(KEY_ESCAPE,27);await shot("recent-back")
	await press(KEY_RIGHT);await press(KEY_ENTER,13);await shot("login-popup")
	await press(KEY_Z,122);await press(KEY_S,115);await shot("username")
	await press(KEY_DOWN);await press(KEY_A,97);await press(KEY_S,115);await press(KEY_B,98);await shot("masked-password")
	await press(KEY_ESCAPE,27);await shot("login-back")
	await press(KEY_RIGHT);await press(KEY_ENTER,13);await shot("create-popup")
	await pad(JOY_BUTTON_A);await shot("controller-grid")
	await pad(JOY_BUTTON_DPAD_RIGHT);await pad(JOY_BUTTON_A);await shot("controller-entered")
	await pad(JOY_BUTTON_START);await shot("create-typed")
	await press(KEY_ESCAPE,27);await shot("create-back")
	await pad(JOY_BUTTON_Y);await shot("controller-title-back")
	if phase()!=5:
		push_error("Controller Cancel did not return to title; phase="+str(phase()));quit(3);return
	await press(KEY_ENTER,13)
	if phase()!=8:
		push_error("Could not re-enter ONLINE after controller Cancel");quit(4);return
	await press(KEY_LEFT);await press(KEY_ENTER,13);await shot("recent-reopened")
	await press(KEY_S,115);await shot("keyboard-recent-back")
	if phase()!=8:
		push_error("Keyboard Cancel skipped ONLINE parent");quit(5);return
	await press(KEY_S,115);await shot("keyboard-title-back")
	if phase()!=5:
		push_error("Keyboard Cancel did not return to title; phase="+str(phase()));quit(6);return
	print("M4_MAIN_KEY_NAV_DONE focus=",root.has_focus()," phase=",phase())
	main.bridge.call("request_stop")
	await create_timer(0.5).timeout
	quit(0)
