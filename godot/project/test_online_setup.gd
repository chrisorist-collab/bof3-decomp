extends SceneTree
const Session = preload("res://online_session.gd")
const Protocol = preload("res://online_protocol.gd")
const START = 1 << 3
const DOWN = 1 << 6
const CONFIRM = 1 << 14
var bridge: Node
var online: Session
var frame: Image
var capture_dir: String
func _initialize() -> void:
	call_deferred("_run")
func _poll() -> PackedInt32Array:
	online.update()
	var f: Image = bridge.call("take_video_frame")
	if f != null: frame = f
	return bridge.call("online_snapshot")
func _hold(pad: int, ms: int) -> void:
	bridge.call("set_pad_buttons", pad)
	var end := Time.get_ticks_msec() + ms
	while Time.get_ticks_msec() < end:
		_poll()
		await process_frame
	bridge.call("set_pad_buttons", 0)
func _wait(phase: int, stage: int, step: int, timeout: int, press_start := false) -> bool:
	var end := Time.get_ticks_msec() + timeout
	while Time.get_ticks_msec() < end:
		var s := _poll()
		if s[0] == phase and (stage < 0 or (s[16] == stage and (step < 0 or s[18] == step) and s[19] == 0)):
			bridge.call("set_pad_buttons", 0)
			return true
		if press_start: bridge.call("set_pad_buttons", START if Time.get_ticks_msec() % 800 < 120 else 0)
		await process_frame
	bridge.call("set_pad_buttons", 0)
	return false
func _capture(label: String) -> void:
	await _hold(0, 250)
	if frame != null: frame.save_png(capture_dir.path_join(label + ".png"))
	print("M3_CAPTURE ",label," ",_poll().slice(0,20))
func _fail(message: String) -> void:
	push_error(message + " " + str(_poll().slice(0,20)) + " " + online.status)
	online.leave()
	quit(1)
func _run() -> void:
	var args := OS.get_cmdline_user_args()
	capture_dir = OS.get_environment("BOF3_ONLINE_CAPTURE_DIR")
	var choice := int(args[1])
	var peer_choice := int(OS.get_environment("BOF3_M3_TEST_PEER"))
	var custom := OS.get_environment("BOF3_M3_TEST_CUSTOM")
	var retry_test := OS.has_environment("BOF3_M3_TEST_RETRY")
	bridge = ClassDB.instantiate("BOF3RuntimeNode")
	root.add_child(bridge)
	online = Session.new(bridge)
	if not bridge.call("start_runtime", args[0]):
		_fail("boot failed")
		return
	if not await _wait(Protocol.Phase.MENU,-1,0,40000,true):
		_fail("title")
		return
	await _hold(0, 500)
	await _hold(DOWN, 100)
	await _hold(0, 120)
	await _hold(START, 120)
	if not await _wait(Protocol.Phase.SETUP,1,2,12000):
		_fail("selector")
		return
	await _capture("selector-0")
	if OS.has_environment("BOF3_M3_TEST_REPEAT"):
		var last := 0
		var changes := 0
		var loading_frames := 0
		var begin := Time.get_ticks_msec()
		bridge.call("set_pad_buttons",DOWN)
		while Time.get_ticks_msec() - begin < 800:
			var state := _poll()
			if state[19] != 0: loading_frames += 1
			if state[17] != last:
				if state[17] != (last+1)%7:
					_fail("held direction skipped selection")
					return
				changes += 1
				last = state[17]
			await process_frame
		bridge.call("set_pad_buttons",0)
		await _hold(0,200)
		if changes < 4 or loading_frames != 0 or _poll()[17] != last:
			_fail("repeat/key release or cached preview loading")
			return
		print("M3_MENU_REPEAT_OK changes=",changes," loading_frames=",loading_frames)
		await _capture("repeat-released")
		online.leave()
		quit(0)
		return
	if OS.has_environment("BOF3_M3_TEST_CANCEL"):
		await _hold(1 << 12,120)
		if not await _wait(Protocol.Phase.MENU,-1,0,12000):
			_fail("selector Cancel")
			return
		await _capture("cancel-title")
		await _hold(START,120)
		if not await _wait(Protocol.Phase.SETUP,1,2,12000) or _poll()[17] != 0:
			_fail("ONLINE not highlighted or selector failed to reset")
			return
		print("M3_SELECTOR_CANCEL_OK")
	var polish := OS.has_environment("BOF3_M3_TEST_POLISH")
	for i in range(1, choice+1):
		if polish:
			var begin := Time.get_ticks_usec()
			bridge.call("set_pad_buttons",DOWN)
			var done := false
			while Time.get_ticks_usec() - begin < 2000000:
				var state := _poll()
				if state[17] == i and state[19] == 0:
					done = true
					break
				await process_frame
			bridge.call("set_pad_buttons",0)
			print("M3_PREVIEW_LATENCY character=",i," ms=",float(Time.get_ticks_usec()-begin)/1000.0)
			if not done:
				_fail("preview input stalled")
				return
			await _hold(0,90)
		else:
			await _hold(DOWN, 110)
			await _hold(0, 400)
		if not await _wait(Protocol.Phase.SETUP,1,2,12000):
			_fail("preview load")
			return
		await _hold(0, 450)
		if _poll()[17] != i:
			_fail("selection " + str(i))
			return
		await _capture("selector-"+str(i))
	await _hold(START, 120)
	if not await _wait(Protocol.Phase.SETUP,2,2,12000):
		_fail("name")
		return
	await _capture("name")
	if polish:
		await _hold(1 << 5,110)
		await _hold(0,120)
		await _hold(DOWN,110)
		await _hold(0,120)
	if retry_test:
		await _hold(CONFIRM,110)
		await _hold(0,120)
		for i in range(5):
			await _hold(DOWN,110)
			await _hold(0,120)
		await _hold(1 << 7,110)
		await _hold(0,120)
		await _capture("quit-name")
		await _hold(CONFIRM,110)
		if not await _wait(Protocol.Phase.SETUP,1,2,12000) or _poll()[17] != choice:
			_fail("Quit did not retain selected character")
			return
		for i in range(3):
			await _hold(1 << 4,110)
			await _hold(0,450)
			if not await _wait(Protocol.Phase.SETUP,1,2,12000):
				_fail("reselection")
				return
		choice -= 3
		if _poll()[17] != choice:
			_fail("reselected character mismatch")
			return
		await _hold(START,1200)
		if not await _wait(Protocol.Phase.SETUP,2,2,12000):
			_fail("held Start skipped name entry")
			return
		await _hold(0,6000)
		if online.host != null or online.id != 0:
			_fail("network opened before confirmation")
			return
		print("M3_RESELECT_FRESH_PRESS_OK")
	if custom != "":
		if custom == "B":
			await _hold(1 << 5, 110)
			await _hold(0, 130)
		for i in range(5):
			await _hold(CONFIRM, 110)
			await _hold(0, 120)
		await _capture("custom-name")
	await _hold(START,120)
	if not await _wait(Protocol.Phase.SETUP,3,0,12000):
		_fail("config")
		return
	await _hold(0,2000)
	await _capture("config")
	if polish and not retry_test:
		await _hold(DOWN,110)
		await _hold(0,120)
		await _hold(DOWN,110)
		await _hold(0,120)
		await _hold(START,120)
		await _hold(0,250)
	if retry_test:
		await _hold(DOWN,110)
		await _hold(0,130)
		await _hold(1 << 5,110)
		await _hold(0,130)
		for i in range(5):
			await _hold(DOWN,110)
			await _hold(0,130)
		await _hold(CONFIRM,110)
		await _hold(0,130)
		for i in range(2):
			await _hold(DOWN,110)
			await _hold(0,130)
		await _hold(1 << 15,120)
		await _hold(0,130)
		await _capture("config-rebind")
		await _hold(START,120)
		await _hold(0,300)
	await _hold(CONFIRM,120)
	if retry_test:
		if not await _wait(Protocol.Phase.SETUP,5,-1,35000):
			_fail("retry stage")
			return
		await _capture("retry")
		print("M3_RETRY_READY")
		await _hold(0,3500)
		await _hold(START,120)

	if not await _wait(Protocol.Phase.IN_FIELD,-1,0,35000):
		_fail("spawn")
		return
	await _capture("field")
	var profile: PackedInt32Array = bridge.call("online_profile")
	var bytes := profile.to_byte_array()
	print("M3_PROFILE ", bytes.slice(0, 12))
	if bytes[5] != choice:
		_fail("character mismatch")
		return
	print("M3_SETUP_OK ", choice)
	if custom != "" and bytes.slice(0,5) != custom.repeat(5).to_ascii_buffer():
		_fail("custom name mismatch")
		return
	if custom == "":
		var names := ["Ryu", "Nina", "Garr", "Teepo", "Rei", "Momo", "Peco"]
		var expected: PackedByteArray = names[choice].to_ascii_buffer()
		if bytes.slice(0, expected.size()) != expected:
			_fail("default name mismatch")
			return
	if OS.has_environment("BOF3_M3_TEST_SOLO"):
		online.request_travel(Protocol.CEDAR_WOODS)
		var deadline := Time.get_ticks_msec() + 15000
		while Time.get_ticks_msec() < deadline and (_poll()[7] != Protocol.CEDAR_WOODS or _poll()[0] != Protocol.Phase.IN_FIELD):
			await process_frame
		if _poll()[7] != Protocol.CEDAR_WOODS:
			_fail("Solo travel")
			return
		for attempt in range(100):
			await _hold([1<<5,1<<6,1<<7,1<<4][attempt % 4],340)
			if online.own_fight: break
		if not online.own_fight:
			_fail("Solo native encounter")
			return
		await _capture("solo")
		print("M3_SOLO_OK ",choice," ",_poll().slice(16,26))
	if OS.has_environment("BOF3_M3_TEST_PEER"):
		var deadline := Time.get_ticks_msec() + 30000
		var found := false
		while Time.get_ticks_msec() < deadline:
			var state := _poll()
			if state[6] and online.remote_identity.size() == 3 and online.remote_identity[0] == peer_choice:
				found = true
				break
			await process_frame
		if not found:
			_fail("mixed remote identity not visible")
			return
		await _capture("mixed-field")
		print("M3_MIXED_FIELD_OK local=", choice, " peer=", online.remote_identity)
		await _hold(0, 2500)
	online.leave()
	quit(0)
