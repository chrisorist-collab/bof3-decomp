extends SceneTree

# Run with --script res://test_lifecycle.gd -- [<disc>].
var bridge: Node


func _initialize() -> void:
	call_deferred("run")


func check(ok: bool, message: String) -> bool:
	if not ok:
		push_error(message + " / " + str(bridge.call("bridge_status")))
		quit(1)
	return ok


func wait_for(target: String) -> bool:
	var deadline := Time.get_ticks_msec() + 15000
	while Time.get_ticks_msec() < deadline:
		var state: String = bridge.call("runtime_state")
		if state == target:
			return true
		if state in ["failed", "exited"]:
			break
		await process_frame
	return check(false, "Expected " + target)


func run() -> void:
	var args := OS.get_cmdline_user_args()
	if args.size() > 1:
		quit(2)
		return
	bridge = ClassDB.instantiate("BOF3RuntimeNode")
	root.add_child(bridge)
	if not check(bridge.call("runtime_state") == "idle", "Initial state"):
		return
	bridge.call("request_stop")
	if not check(not bridge.call("start_runtime", ""), "Accepted empty paths"):
		return
	var invalid := ProjectSettings.globalize_path("res://project.godot")
	if not check(bridge.call("start_runtime", invalid), "Classic launch failed"):
		return
	if not check(not bridge.call("start_runtime", invalid), "Duplicate launch"):
		return
	var second: Node = ClassDB.instantiate("BOF3RuntimeNode")
	root.add_child(second)
	var conflict: bool = second.call("start_runtime", invalid)
	second.free()
	if not check(not conflict, "Two nodes acquired Classic"):
		return
	if not await wait_for("failed"):
		return
	if not check(bridge.call("runtime_exit_code") == 2, "Expected disc verification failure"):
		return
	print("PHASE3_INVALID_MEDIA_OK")
	if args.is_empty():
		quit(0)
		return
	if not check(bridge.call("start_runtime", args[0]), "Startup failed"):
		return
	bridge.call("request_stop")
	if not await wait_for("exited"):
		return
	print("PHASE3_CANCEL_OK")
	for mode in ["stop", "remove"]:
		if not check(bridge.call("start_runtime", args[0]), "Restart failed"):
			return
		if not await wait_for("running"):
			return
		var initial: int = bridge.call("runtime_vsync")
		var frame := Engine.get_process_frames()
		await create_timer(2.0).timeout
		var frames := Engine.get_process_frames() - frame
		var active: bool = bridge.call("runtime_state") == "running"
		if not check(frames > 2 and active, "Host stalled or Classic exited early"):
			return
		var current: int = bridge.call("runtime_vsync")
		if not check(current > initial, "Native VBlank counter stalled"):
			return
		var frame_image: Image = bridge.call("take_video_frame")
		if not check(frame_image != null and not frame_image.is_empty(), "No native frame"):
			return
		if not check(frame_image.get_format() == Image.FORMAT_RGB8, "Unexpected frame format"):
			return
		var aspect: float = bridge.call("video_display_aspect")
		if not check(
			is_equal_approx(aspect, (4.0 / 3.0) * (256.0 / 280.0)),
			"Unexpected NTSC display aspect"
		):
			return
		print("PHASE4_VIDEO_OK ", frame_image.get_width(), "x", frame_image.get_height())
		print("PHASE5_DISPLAY_ASPECT_OK ", aspect)
		print("VBlanks ", initial, " -> ", current, " across ", frames, " Godot frames")
		if mode == "stop":
			bridge.call("request_stop")
			bridge.call("request_stop")
			if not await wait_for("exited"):
				return
		else:
			root.remove_child(bridge)
		var clean: bool = bridge.call("runtime_state") == "exited"
		if not check(clean and bridge.call("runtime_exit_code") == 0, "Unclean " + mode):
			return
		print("PHASE3_", mode.to_upper(), "_OK")
	bridge.free()
	print("PHASE3_LIFECYCLE_OK")
	quit(0)
