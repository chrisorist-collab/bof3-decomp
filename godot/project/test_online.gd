extends SceneTree

# Run two separate processes with --script res://test_online.gd -- DISC A|B.
# Start the ONLINE server first. Use a separate empty save directory per process.
const Session := preload("res://online_session.gd")
const PreviewFeed:=preload("res://editor_preview_feed.gd")
const Protocol := preload("res://online_protocol.gd")
const Phase := Protocol.Phase
const START := 1 << 3
const DOWN := 1 << 6
const MOVE := [1 << 5, 1 << 6, 1 << 7, 1 << 4]
const CONFIRM := 1 << 14
const ACTION := 1 << 12

# Only the regression driver can inject a transport delay. Production session
# and server code never use this subclass, and no battle frames are modified.
class DelayedTraceSession extends Session:
	var trace_gate := 0
	var initial_delay := 180
	var batch_delay := 120

	func _init(runtime: Node, stress: bool = false, media:String="") -> void:
		super(runtime,media)
		if stress:
			initial_delay = 650
			batch_delay = 400

	func _deliver_trace(received: int) -> void:
		if not trace_buffer.is_empty():
			var now := Time.get_ticks_msec()
			if not trace_gate:
				trace_gate = now + initial_delay
				return
			if now < trace_gate:
				return
			trace_gate = now + batch_delay
		super._deliver_trace(received)

var bridge: Node
var online: Session
var captured_frame: Image
var preview_feed:=PreviewFeed.new()
var capture_dir := OS.get_environment("BOF3_ONLINE_CAPTURE_DIR")
var recovery_case := OS.get_environment("BOF3_ONLINE_RECOVERY")
var setup_character := int(OS.get_environment("BOF3_M3_TEST_CHARACTER"))
var setup_custom := OS.get_environment("BOF3_M3_TEST_CUSTOM")
var field_identity := PackedInt32Array()
var field_record := PackedByteArray()
# Frame-by-frame check of delivered native scanout, opt-in for ordinary
# physical combat. Intentional title/field transitions are outside this window.
var audit_scanout := OS.get_environment("BOF3_ONLINE_SCANOUT_AUDIT") == "1"
var audit_frames := 0
var audit_black := 0
var audit_combat_frames := 0
var audit_combat_black := 0
var audit_first_black_saved := false
var audit_peak_backlog := 0
var stress_trace := OS.get_environment("BOF3_ONLINE_TEST_TRACE_DELAY") == "stress"



func _initialize() -> void:
	call_deferred("_run")


func _poll() -> PackedInt32Array:
	online.update()
	var state: PackedInt32Array = bridge.call("online_snapshot")
	if online.joined_fight and state[8] == Protocol.Activity.GUEST:
		audit_peak_backlog = maxi(audit_peak_backlog, state[72])
	if not capture_dir.is_empty():
		var frame: Image = bridge.call("take_video_frame")
		if frame != null:
			captured_frame = frame
			preview_feed.publish(frame,online.ready,state)
			if audit_scanout and online.joined_fight and state[8] == Protocol.Activity.GUEST and state[14] == 0:
				audit_frames += 1
				var in_trace := online.trace_received > 0
				if in_trace:
					audit_combat_frames += 1
				var dark := true
				for y in range(4, frame.get_height(), 8):
					for x in range(4, frame.get_width(), 8):
						var c := frame.get_pixel(x, y)
						if maxf(c.r, maxf(c.g, c.b)) > 0.04:
							dark = false
							break
					if not dark:
						break
				if dark:
					audit_black += 1
					if in_trace:
						audit_combat_black += 1
					if not audit_first_black_saved:
						frame.save_png(capture_dir.path_join("first-black-scanout.png"))
						audit_first_black_saved = true
						print("ONLINE_BLACK_FRAME ", state.slice(69, 77))
	return state


func _capture(label: String) -> bool:
	if capture_dir.is_empty():
		return true
	await _hold(0, 300)
	var frame := captured_frame
	if frame == null or frame.is_empty():
		push_warning("Missing capture " + label)
		return false
	var path := capture_dir.path_join(label + ".png")
	if frame.save_png(path) != OK:
		return false
	print("ONLINE_CAPTURE ", path, " ", frame.get_size())
	return true


func _until(phase: int, ms: int, pad: int = 0) -> bool:
	var end := Time.get_ticks_msec() + ms
	while Time.get_ticks_msec() < end:
		if _poll()[0] == phase:
			bridge.call("set_pad_buttons", 0)
			return true
		bridge.call("set_pad_buttons", pad if Time.get_ticks_msec() % 800 < 160 else 0)
		await process_frame
	bridge.call("set_pad_buttons", 0)
	return false


func _hold(pad: int, ms: int, release := true) -> void:
	_set_test_pad(pad)
	var end := Time.get_ticks_msec() + ms
	while Time.get_ticks_msec() < end:
		_poll()
		await process_frame
	if release:
		_set_test_pad(0)


func _set_test_pad(pad: int) -> void:
	bridge.call("set_pad_buttons", pad)


func _fail(reason: String) -> void:
	push_error("%s / %s / %s" % [reason, online.status, bridge.call("bridge_status")])
	online.leave()
	quit(1)


func _wait_setup(stage: int, step: int, ms: int) -> bool:
	var end := Time.get_ticks_msec() + ms
	while Time.get_ticks_msec() < end:
		var s := _poll()
		if s[0] == Phase.SETUP and s[16] == stage and (step < 0 or s[18] == step) and s[19] == 0:
			return true
		await process_frame
	return false


func _auth_key(key: int) -> void:
	bridge.call("online_auth_key",key)
	await _hold(0,70)

func _run() -> void:
	var args := OS.get_cmdline_user_args()
	if args.size() != 2 or args[1] not in ["A", "B", "battle-A", "battle-B", "unavailable", "server-loss"]:
		quit(2)
		return
	bridge = ClassDB.instantiate("BOF3RuntimeNode")
	root.add_child(bridge)
	var delay := OS.get_environment("BOF3_ONLINE_TEST_TRACE_DELAY")
	online = DelayedTraceSession.new(bridge, stress_trace,args[0]) if delay in ["1", "stress"] else Session.new(bridge,args[0])
	if not bridge.call("start_runtime", args[0]):
		_fail("Runtime did not start")
		return
	if not await _until(Phase.MENU, 40000, START):
		_fail("Post-Start menu did not open")
		return
	await _hold(0, 450)
	await _hold(DOWN, 120)
	await _hold(0, 120)
	await _hold(START, 120)
	if not await _until(Phase.AUTH,8000):
		_fail("Native login did not open");return
	await _hold(0,300)
	var resume_test:=OS.has_environment("BOF3_M4_RESUME_TEST")
	if not resume_test: await _auth_key(9)
	await _auth_key(13)
	var user: String="Test"+args[1].replace("-","")
	for c in user: await _auth_key(c.unicode_at(0))
	await _auth_key(13)
	for c in "Test password": await _auth_key(c.unicode_at(0))
	await _auth_key(13)
	if not resume_test:
		if not await _wait_setup(1, 2, 15000):
			_fail("Character selector did not open")
			return
		await _hold(0, 400)
		for i in range(1, setup_character + 1):
			await _hold(DOWN, 110)
			await _hold(0, 400)
			if not await _wait_setup(1, 2, 15000):
				_fail("Character preview load failed")
				return
			await _hold(0, 350)
			if _poll()[17] != i:
				_fail("Wrong character selected")
				return
		await _hold(START, 120)
		if not await _wait_setup(2, 2, 15000):
			_fail("Name entry did not open")
			return
		await _hold(0, 300)
		if setup_custom != "":
			if setup_custom == "B":
				await _hold(MOVE[0], 110)
				await _hold(0, 130)
			for i in range(5):
				await _hold(CONFIRM, 110)
				await _hold(0, 120)
		await _hold(START, 120)
		if not await _wait_setup(3, -1, 15000):
			_fail("Config did not open")
			return
		await _hold(0, 2500)
		if OS.get_environment("BOF3_M3_TEST_SLOW_HOST") == "1" and args[1] == "battle-A":
			await _hold(DOWN, 110)
			await _hold(0, 130)
			await _hold(MOVE[0], 110)
			await _hold(0, 130)
			await _hold(START, 120)
			await _hold(0, 300)
		await _hold(CONFIRM, 120)
	if args[1] == "unavailable":
		if not await _wait_setup(5, -1, 15000):
			_fail("Unavailable server did not preserve setup for retry")
			return
		print("BOF3_ONLINE_UNAVAILABLE_OK")
		quit(0)
		return
	if not await _until(Phase.IN_FIELD, Protocol.LOAD_MS):
		_fail("ONLINE did not reach a walkable spawn")
		return
	var initial := _poll()
	var profile: PackedInt32Array = bridge.call("online_profile")
	field_identity = Protocol.profile_identity(profile)
	field_record = profile.to_byte_array()
	if field_identity.is_empty() or field_identity[0] != setup_character:
		_fail("Wrong local character record")
		return
	if not resume_test and setup_custom != "" and field_record.slice(0,5) != setup_custom.repeat(5).to_ascii_buffer():
		_fail("Wrong local custom name")
		return
	print("M3_LOCAL_PROFILE ", field_record.slice(0,24))
	print("ONLINE_TEST_SPAWN ", args[1], " ", initial)
	if args[1] == "server-loss":
		if not await _returned_to_menu():
			_fail("Server loss did not return to the ONLINE menu")
			return
		print("BOF3_ONLINE_SERVER_LOSS_OK")
		quit(0)
		return
	var end := Time.get_ticks_msec() + 20000
	while Time.get_ticks_msec() < end:
		if online.remote_id and _poll()[6] != 0:
			break
		_poll()
		await process_frame
	if not online.remote_id or _poll()[6] == 0:
		_fail("Native renderer did not draw the remote sprite")
		return
	print("ONLINE_TEST_VISIBLE ", args[1])
	if args[1] in ["battle-A", "battle-B"]:
		await _battle_playtest(args[1] == "battle-A")
		return
	if args[1] == "A":
		await _hold(0, 250)
		for direction in MOVE:
			await _hold(direction, 420)
			if _poll().slice(1, 3) != initial.slice(1, 3):
				break
		if _poll().slice(1, 3) == initial.slice(1, 3):
			_fail("The local leader did not move")
			return
		await _hold(0, 500)
		print("ONLINE_TEST_MOVED ", _poll())
		online.leave()
	else:
		var first: PackedInt32Array = online.samples.back().pose.slice(0, 2)
		var changed := false
		var leave_deadline := Time.get_ticks_msec() + 8000
		while Time.get_ticks_msec() < leave_deadline and online.remote_id:
			_poll()
			if not online.samples.is_empty():
				changed = changed or online.samples.back().pose.slice(0, 2) != first
			await process_frame
		# LEFT clears the mailbox immediately. The native frame running at
		# delivery time may still contain the old sprite.
		await _hold(0, 150)
		if not changed or online.remote_id or _poll()[6] != 0:
			_fail("Remote motion=%s, remaining peer=%d, queued sprite=%d" % [
				changed, online.remote_id, _poll()[6]])
			return
		print("ONLINE_TEST_PEER_MOVED_AND_LEFT")
		online.leave()
	print("BOF3_ONLINE_OK ", args[1])
	quit(0)


func _returned_to_menu() -> bool:
	var deadline := Time.get_ticks_msec() + 35000
	while Time.get_ticks_msec() < deadline:
		if _poll()[0] == Phase.MENU and not online.status.is_empty() and not online.waiting_for_menu:
			return true
		await process_frame
	return false


func _expect(check: Callable, ms: int) -> bool:
	var end := Time.get_ticks_msec() + ms
	while Time.get_ticks_msec() < end:
		if check.call(_poll()):
			return true
		await process_frame
	return false


func _travel_isolation(starter: bool) -> void:
	for target_area in [Protocol.CEDAR_WOODS, Protocol.AREA]:
		var previous_area := online.area
		if starter:
			bridge.call("online_debug", true)
			if not await _expect(func(s: PackedInt32Array) -> bool:
				return s[8] == Protocol.Activity.DEBUG and online.activity == Protocol.Activity.DEBUG, 3000):
				_fail("Free-field debug did not reach its distinct travel activity")
				return
			online.request_travel(target_area)
			bridge.call("online_debug", false)
			if not await _expect(func(s: PackedInt32Array) -> bool:
				return s[0] == Phase.IN_FIELD and s[7] == target_area and not online.remote_id and s[6] == 0, 15000):
				_fail("Independent travel retained a departed peer")
				return
			print("BOF3_ONLINE_TRAVEL_SOLO_OK ", target_area)
		else:
			var pose := _poll().slice(1, 4)
			if not await _expect(func(s: PackedInt32Array) -> bool:
				return s[7] == previous_area and not online.remote_id and s[6] == 0, 15000):
				_fail("Other client's independent warp moved or retained the peer")
				return
			await _hold(0, 900)
			if _poll().slice(1, 4) != pose:
				_fail("Independent warp moved the stationary client")
				return
			print("BOF3_ONLINE_TRAVEL_STAY_OK ", previous_area)
			online.request_travel(target_area)
		if not await _expect(func(s: PackedInt32Array) -> bool:
			return s[0] == Phase.IN_FIELD and s[7] == target_area and s[6] == 1 and online.remote_id > 0, 15000):
			_fail("Reunion did not reconstruct the peer")
			return
		print("BOF3_ONLINE_TRAVEL_REUNION_OK ", target_area)
		await _hold(0, 1200)
	await _capture("travel-restored")
	await _hold(0, 1500)
	online.leave()
	quit(0)


func _spawn_failure_playtest(starter: bool) -> void:
	if starter:
		online.request_travel(Protocol.CEDAR_WOODS)
		var failed := false
		var observed := ""
		var until := Time.get_ticks_msec() + 40000
		while Time.get_ticks_msec() < until:
			var local := _poll()
			var state := str([local[0], local[7], local[8], online.area, online.id, online.ready, online.recovering, online.travel_pending, online.status])
			if state != observed:
				print("SPAWN_RECOVERY_STATE ", state)
				observed = state
			failed = failed or local[0] == Phase.SPAWN_FAILED or online.recovering
			if failed and local[0] == Phase.IN_FIELD and local[7] == Protocol.AREA and online.remote_id and local[6] == 1:
				break
			await process_frame
		var after := _poll()
		if not failed or after[0] != Phase.IN_FIELD or after[7] != Protocol.AREA or after[6] != 1:
			_fail("Injected native no-open-cell spawn failed to recover")
			return
		print("BOF3_ONLINE_NATIVE_SPAWN_FALLBACK_OK")
	else:
		var pose := _poll().slice(1, 4)
		if not await _expect(func(s: PackedInt32Array) -> bool: return not online.remote_id and s[6] == 0, 12000):
			_fail("Failed visit left the departing peer visible")
			return
		if not await _expect(func(s: PackedInt32Array) -> bool: return online.remote_id > 0 and s[6] == 1 and s[7] == Protocol.AREA, 18000):
			_fail("Recovered peer did not reappear in McNeil")
			return
		if _poll().slice(1, 4) != pose:
			_fail("Failed visit moved the stationary player")
			return
		print("BOF3_ONLINE_NATIVE_SPAWN_PEER_RECOVERY_OK")
	await _capture("spawn-fallback")
	await _hold(0, 2000)
	online.leave()
	quit(0)


func _mixed_round(starter: bool) -> bool:
	if not await _expect(func(_s: PackedInt32Array) -> bool: return online.can_choose_battle_command(), 12000):
		_fail("Mixed party command did not open")
		return false
	if not await _guest_take_turn(true):
		_fail("Mixed party command did not lock")
		return false
	if not await _expect(func(s: PackedInt32Array) -> bool:
		return s[74] >= 2 and online.can_choose_battle_command(), 45000):
		_print_round_state("mixed round stalled")
		await _capture("mixed-round-stalled")
		_fail("Mixed party round did not finish")
		return false
	print("M3_MIXED_ROUND ", "host" if starter else "guest", " ", _poll().slice(20,26))
	await _capture("mixed-round2")
	return true


func _verify_own_field() -> bool:
	await _hold(0, 350)
	var profile: PackedInt32Array = bridge.call("online_profile")
	var record := profile.to_byte_array()
	if Protocol.profile_identity(profile) != field_identity or record.slice(14,20) != field_record.slice(14,20) or (record.decode_u32(8)<=field_record.decode_u32(8) if recovery_case=="mixed-victory" else record.decode_u32(8)!=field_record.decode_u32(8)):
		_fail("Own character/equipment/HP/AP did not restore")
		return false
	var end:=Time.get_ticks_msec()+15000
	while Time.get_ticks_msec()<end and (online.persistence_fight or online.save_pending):
		_poll();await process_frame
	if online.persistence_fight or online.save_pending:
		_fail("Final account save not confirmed");return false
	if OS.has_environment("BOF3_M4_EXPECT_LEVELUP") and record[6]<=field_record[6]:
		_fail("Native level gain did not persist");return false
	print("M4_PERSISTED_FIELD_OK rev=",online.revision," original=",field_record.slice(0,24)," final=",record.slice(0,24))
	return true


func _battle_playtest(starter: bool) -> void:
	if recovery_case == "search-mode":
		if starter:
			await _hold(START, 140)
			if not await _expect(func(s: PackedInt32Array) -> bool: return s[8] == Protocol.Activity.BUSY, 3000):
				_fail("Start did not enter native search mode")
				return
			await _capture("host-search")
			await _hold(0, 2500)
			await _hold(START, 160)
			if not await _expect(func(s: PackedInt32Array) -> bool: return s[8] == Protocol.Activity.FREE, 5000):
				_fail("Start did not exit native search mode")
				return
			await _hold(0, 1000)
		else:
			if not await _expect(func(s: PackedInt32Array) -> bool: return s[12] == 1, 6000):
				_fail("Search mode did not show the busy marker")
				return
			await _capture("guest-search-busy")
			if not await _expect(func(s: PackedInt32Array) -> bool: return s[12] == 0 and s[6] == 1, 8000):
				_fail("Search mode marker did not clear")
				return
		print("BOF3_ONLINE_START_SEARCH_OK")
		online.leave()
		quit(0)
		return
	if recovery_case == "spawn-failure":
		await _spawn_failure_playtest(starter)
		return
	if recovery_case == "travel-isolation":
		await _travel_isolation(starter)
		return
	if recovery_case in ["menu", "menu-camera"]:
		if starter:
			await _hold(1 << 15, 140)
			if not await _expect(func(s: PackedInt32Array) -> bool: return s[8] == Protocol.Activity.BUSY, 5000):
				_fail("Native field menu did not open")
				return
			# Let the native menu finish its fade before visual evidence.
			await _hold(0, 1600)
			await _capture("host-native-menu")
			online.request_travel(Protocol.CEDAR_WOODS)
			if not await _expect(func(s: PackedInt32Array) -> bool:
				return not online.travel_pending and s[8] == Protocol.Activity.BUSY and s[7] == Protocol.AREA, 3000):
				_fail("Server allowed travel during a real native menu")
				return
			print("BOF3_ONLINE_NATIVE_MENU_TRAVEL_DENIED")
			await _hold(0, 5500 if recovery_case == "menu-camera" else 1400)
			var end := Time.get_ticks_msec() + 6000
			while Time.get_ticks_msec() < end and _poll()[8] != Protocol.Activity.FREE:
				await _hold(ACTION, 120)
				await _hold(0, 200)
			if _poll()[8] != Protocol.Activity.FREE:
				_fail("Native field menu did not close")
				return
			print("BOF3_ONLINE_NATIVE_MENU_OK")
			await _hold(0, 2000)
		else:
			if not await _expect(func(s: PackedInt32Array) -> bool: return s[12] == 1, 7000):
				_fail("Peer native menu did not display busy dots")
				return
			await _capture("guest-menu-busy-marker")
			if recovery_case == "menu-camera":
				var before_camera := captured_frame.get_data()
				# Original native R1 view and right-angle orbit. Hold rather
				# than release during capture so the camera cannot return early.
				await _hold((1 << 11) | (1 << 5), 1150, false)
				if _poll()[8] != Protocol.Activity.BUSY or captured_frame == null or captured_frame.get_data() == before_camera:
					_fail("Native orbit did not produce a distinct camera frame")
					return
				if not capture_dir.is_empty() and captured_frame.save_png(capture_dir.path_join("guest-orbit-marker.png")) != OK:
					_fail("Could not capture the orbit frame")
					return
				print("BOF3_ONLINE_NATIVE_ORBIT_FRAME_OK")
				await _hold(0, 1700)
			if not await _expect(func(s: PackedInt32Array) -> bool: return s[12] == 0, 15000):
				_fail("Peer native menu marker did not clear")
				return
			print("BOF3_ONLINE_NATIVE_MENU_MARKER_OK")
		online.leave()
		quit(0)
		return
	if starter:
		bridge.call("online_debug", true)
		await _hold(0, 850)
		bridge.call("online_debug", false)
	else:
		if not await _expect(func(s: PackedInt32Array) -> bool: return s[12] == 1, 4000):
			_fail("Debug menu did not display the peer's busy marker")
			return
		if not await _expect(func(s: PackedInt32Array) -> bool: return s[12] == 0, 4000):
			_fail("Busy marker stayed after debug menu closed")
			return
		print("BOF3_ONLINE_BUSY_OK")
	online.request_travel(Protocol.CEDAR_WOODS)
	if not await _expect(func(s: PackedInt32Array) -> bool:
		return s[0] == Phase.IN_FIELD and s[7] == Protocol.CEDAR_WOODS and s[6] == 1, 12000):
		_fail("Cedar Woods did not load and reunite the players")
		return
	print("BOF3_ONLINE_CEDAR_OK ", _poll().slice(1, 9))
	if starter:
		for attempt in 100:
			await _hold(MOVE[attempt % MOVE.size()], 340)
			if online.own_fight:
				break
		if not online.own_fight:
			_fail("Natural encounter did not open")
			return
		var starter_return_pose := _poll().slice(1, 4)
		print("BOF3_ONLINE_ENCOUNTER_OK ", _poll().slice(1, 9))
		await _capture("host-solo")
		if recovery_case == "solo-defeat":
			await _solo_defeat()
			return
		if recovery_case == "prompt-ended":
			if not await _expect(func(_s: PackedInt32Array) -> bool:
				return online.remote_activity == Protocol.Activity.BUSY, 25000):
				_fail("Guest did not open the question before solo ending")
				return
			await _hold(0, 500)
			var end := Time.get_ticks_msec() + 65000
			while Time.get_ticks_msec() < end and online.own_fight:
				await _hold(1 << 11, 140, false)
				await _hold((1 << 11) | CONFIRM, 140)
				await _hold(0, 350)
			if online.own_fight or online.shared_fight:
				_fail("Solo encounter did not end while question was open")
				return
			print("BOF3_ONLINE_SOLO_ENDED_OK")
			await _hold(0, 2200)
			online.leave()
			quit(0)
			return
		if recovery_case == "late-checkpoint":
			for attempt in 80:
				if _poll()[17] >= 2:
					break
				await _hold(CONFIRM, 120)
				await _hold(0, 160)
			if _poll()[17] < 2:
				print("SOLO_ROUND_FINAL ", _poll().slice(13, 26), " menu=", _poll()[68])
				await _capture("host-solo-turn-failed")
				_fail("Solo round did not finish before the checkpoint")
				return
		if not await _expect(func(_s: PackedInt32Array) -> bool:
			return online.shared_fight, 60000 if recovery_case in ["targeting", "targeting-geometry", "pending-cancel"] else 30000):
			_fail("Second fighter did not enter at a command phase")
			return
		print("BOF3_ONLINE_JOIN_HOST_OK")
		await _capture("host-joined")
		if recovery_case in ["mixed-battle", "mixed-victory"] and not await _mixed_round(true):
			return
		if recovery_case == "hud-damage":
			await _hud_damage_test(true)
			return
		if recovery_case == "battle-server-loss":
			await _await_battle_server_loss()
			return
		if recovery_case == "host-disconnect":
			await _hold(0, 1000)
			online.leave()
			print("BOF3_ONLINE_HOST_LEFT")
			quit(0)
			return
		online.request_travel(Protocol.AREA)
		if not await _expect(func(_s: PackedInt32Array) -> bool: return not online.travel_pending, 3000) or online.area != Protocol.CEDAR_WOODS:
			_fail("Battle travel was not blocked")
			return
		print("BOF3_ONLINE_BATTLE_TRAVEL_BLOCKED")
		if recovery_case in ["victory", "defeat", "mixed-victory"]:
			var wanted := Protocol.CloseReason.VICTORY if recovery_case != "defeat" else Protocol.CloseReason.DEFEAT
			var end := Time.get_ticks_msec() + (180000 if recovery_case == "defeat" else 120000)
			var host_result_frames := 0
			while Time.get_ticks_msec() < end:
				var state := _poll()
				if recovery_case == "defeat" and not online.shared_fight and state[14] != wanted:
					_fail("Shared battle ended before native defeat")
					return
				if state[14] >= Protocol.CloseReason.VICTORY and state[8] == Protocol.Activity.FREE and not online.own_fight and (recovery_case!="defeat" or (state[7]==Protocol.AREA and online.ready)):
					break
				if recovery_case == "defeat":
					# Examine is a legal, non-damaging command that does not
					# halve incoming damage like Defend. Let a real enemy win.
					if online.can_choose_battle_command() and state[75] & 1:
						if not await _defeat_examine(0):
							_fail("Starter failed to lock native Examine")
							return
					elif state[76] == Protocol.RoundPhase.RESOLVING:
						# Native learning messages need a button press to close.
						# Cancel cannot commit a command in the next private menu.
						await _hold(ACTION, 90)
					else:
						await _hold(0, 140)
				else:
					if state[14] == Protocol.CloseReason.VICTORY and host_result_frames < 8:
						await _hold(0, 700)
						await _capture("host-native-result-%d" % host_result_frames)
						host_result_frames += 1
					await _hold(CONFIRM, 140) # default Attack / native results
				await _hold(0, 180)
			var returned := _poll()
			if returned[14] != wanted or returned[8] != Protocol.Activity.FREE or (returned[7]!=Protocol.AREA if recovery_case=="defeat" else returned.slice(1, 4) != starter_return_pose):
				print("OUTCOME_FINAL_STATE ", returned.slice(0,24), " expected=", starter_return_pose)
				await _capture("host-outcome-failed")
				_fail("Native " + recovery_case + " outcome did not return starter")
				return
			await _capture("host-" + recovery_case)
			if recovery_case == "defeat" and not _check_defeat_recovery():
				return
			if recovery_case == "mixed-victory" and not await _verify_own_field():
				return
			print("BOF3_ONLINE_HOST_" + recovery_case.to_upper() + "_OK")
			online.leave()
			quit(0)
			return
		if recovery_case in ["escape", "mixed-battle"]:
			var end := Time.get_ticks_msec() + 65000
			while Time.get_ticks_msec() < end:
				var state := _poll()
				if state[14] == Protocol.CloseReason.ESCAPE and state[8] == Protocol.Activity.FREE and not online.own_fight:
					break
				await _hold(1 << 11, 140) # native R1 escape command
				# Battle_ReadCommandMenu clears panel_slot when the direction
				# is released. Keep R1 asserted while confirming the command.
				await _hold((1 << 11) | CONFIRM, 140)
				await _hold(0, 350)
			var returned := _poll()
			if returned[14] != Protocol.CloseReason.ESCAPE or returned[8] != Protocol.Activity.FREE or returned.slice(1, 4) != starter_return_pose:
				print("ESCAPE_FINAL_STATE ", returned.slice(0, 24), " expected=", starter_return_pose)
				await _capture("host-escape-failed")
				_fail("Native escape did not return the starter to its saved field pose")
				return
			await _capture("host-escaped")
			if recovery_case == "mixed-battle" and not await _verify_own_field():
				return
			print("BOF3_ONLINE_ESCAPE_HOST_OK")
			online.leave()
			quit(0)
			return
		if not await _expect(func(_s: PackedInt32Array) -> bool: return online.can_choose_battle_command(), 10000):
			_fail("Host did not receive its private command menu")
			return
		await _hold(0, 7500 if recovery_case.is_empty() else 500)
		await _hold(MOVE[0], 140, false)
		await _hold(MOVE[0] | CONFIRM, 140)
		if not await _expect(func(s: PackedInt32Array) -> bool:
			return s[18] in [3, 4] or s[14] >= Protocol.CloseReason.VICTORY, 22000):
			_fail("The shared native turn did not resolve")
			return
		print("BOF3_ONLINE_SHARED_TURN_OK")
		if recovery_case == "private-timeout":
			if not await _expect(func(_s: PackedInt32Array) -> bool:
				return online.local_command_round == 2 and online.can_choose_battle_command(), 18000):
				_fail("Host did not open a fresh private menu after the timed-out turn")
				return
			if not await _guest_take_turn(true):
				_print_round_state("host could not lock")
				_fail("Host could not confirm an action in the next round")
				return
			_print_round_state("host locked")
			if not await _expect(func(s: PackedInt32Array) -> bool:
				return s[74] == 2 and s[76] == Protocol.RoundPhase.RESOLVING and not online.forced_defend, 12000):
				_print_round_state("host did not resolve")
				_fail("The next round did not resolve using the guest's new choice")
				return
			print("BOF3_ONLINE_NATIVE_NEXT_ROUND_HOST_OK")
		if recovery_case=="guest-item":
			if not await _expect(func(_s:PackedInt32Array)->bool: return online.local_command_round>=2 and online.can_choose_battle_command(),65000):
				_fail("Durable item round did not finish");return
			var saved:PackedByteArray=bridge.call("online_save_image")
			if saved[0x200+0x974]!=2: _fail("Guest used host inventory");return
			print("M4_BATTLE_ITEM_HOST_UNCHANGED count=2")
		if recovery_case == "guest-heal":
			if not await _expect(func(s: PackedInt32Array) -> bool:
				return s[24] == 7, 35000):
				_fail("Guest's Heal did not spend AP from their own fighter")
				return
			print("BOF3_ONLINE_GUEST_HEAL_AP_OK")
			if not await _expect(func(_s:PackedInt32Array)->bool: return online.local_command_round>=2 and online.can_choose_battle_command(),45000):
				_fail("Heal round was not durably committed");return
			await _hold(0, 1100)
			print("ONLINE_HUD_HOST ", _poll().slice(20, 26))
			await _capture("host-after-guest-heal")
		if recovery_case == "guest-disconnect":
			if not await _expect(func(s: PackedInt32Array) -> bool:
				return not online.shared_fight and s[18] == 1 and s[23] == 0, 35000):
				_fail("Guest departure did not restore solo combat")
				return
			await _capture("host-solo-restored")
			print("BOF3_ONLINE_GUEST_REMOVED_OK")
	else:
		if not await _expect(func(_s: PackedInt32Array) -> bool: return online.remote_fight > 0, 42000):
			_fail("The other client's fight did not appear")
			return
		if recovery_case == "solo-defeat":
			var original := _poll().slice(1, 4)
			if not await _expect(func(_s: PackedInt32Array) -> bool: return not online.remote_fight, 160000):
				_fail("Solo defeat did not close the encounter")
				return
			if _poll().slice(1, 4) != original:
				_fail("Solo defeat moved the field player")
				return
			print("BOF3_ONLINE_SOLO_DEFEAT_OBSERVER_OK")
			online.leave()
			quit(0)
			return
		if recovery_case == "late-checkpoint":
			await _hold(0, 16000)
		if not await _face_and_prompt():
			_fail("Could not open the native join dialogue")
			return
		print("BOF3_ONLINE_JOIN_PROMPT_OK")
		if recovery_case == "prompt-ended":
			var original := _poll().slice(1, 4)
			if not await _expect(func(s: PackedInt32Array) -> bool:
				return not s[9] and s[8] == Protocol.Activity.FREE and not online.remote_fight and online.status == "The battle has ended.", 70000):
				_fail("Ended battle left stale native question or controls")
				return
			if online.pending_fight or online.joined_fight or _poll().slice(1, 4) != original:
				_fail("Ended question changed field position or reserved a fighter")
				return
			print("BOF3_ONLINE_PROMPT_ENDED_OK")
			await _capture("guest-expired-prompt")
			online.leave()
			quit(0)
			return
		await _capture("guest-prompt")
		# Native prompt requires a sampled release before any answer.
		await _hold(0, 150)
		await _hold(CONFIRM, 100)
		if _poll()[9] or online.pending_fight:
			_fail("Default No did not leave the battle alone")
			return
		print("BOF3_ONLINE_JOIN_DECLINE_OK")
		await _hold(0, 100)
		await _hold(ACTION, 100)
		if not _poll()[9]:
			_fail("Action could not reopen the native prompt")
			return
		print("BOF3_ONLINE_JOIN_REOPEN_OK")
		if recovery_case in ["targeting", "targeting-geometry"]:
			var cancelled_pose := _poll().slice(1, 4)
			await _hold(0, 150)
			await _hold(ACTION, 100)
			await _hold(0, 150)
			if _poll()[9] or online.pending_fight or _poll().slice(1, 4) != cancelled_pose:
				_fail("Cancel did not restore the joiner's field state")
				return
			print("BOF3_ONLINE_JOIN_CANCEL_OK")
			# A directional hold and Action cannot simultaneously admit a moving player.
			await _hold(MOVE[0] | ACTION, 140)
			if _poll()[9] or online.pending_fight:
				_fail("Moving player opened a join prompt")
				return
			print("BOF3_ONLINE_MOVING_TARGET_REJECTED")
			await _hold(0, 900)
			if recovery_case == "targeting-geometry" and not await _negative_target_geometry():
				return
			if not await _face_and_prompt():
				_fail("Valid targeting did not recover after cancellation/movement")
				return
		var return_pose := _poll().slice(1, 4)
		await _hold(0, 100)
		await _hold(DOWN, 100)
		await _hold(0, 100)
		await _hold(CONFIRM, 50 if recovery_case == "pending-cancel" else 100)
		if recovery_case == "pending-cancel":
			if not await _expect(func(_s: PackedInt32Array) -> bool: return online.pending_fight > 0, 2000) or online.joined_fight:
				_fail("Could not sample the reserved, uncommitted join")
				return
			# Use exactly the two production cancellation routes: the main
			# scene handles reconstructing guests; native field handles waiting.
			if online.reconstructing:
				online.cancel_join()
			else:
				await _hold(0, 100)
				if online.reconstructing:
					online.cancel_join()
				else:
					await _hold(ACTION, 100)
			if not await _expect(func(s: PackedInt32Array) -> bool:
				return not online.pending_fight and not online.joined_fight and s[8] == Protocol.Activity.FREE and s[6] == 1 and online.remote_fight > 0, 12000):
				_fail("Pending cancellation did not restore a solo battle and field control")
				return
			if _poll().slice(1, 4) != return_pose:
				_fail("Pending cancellation changed field position")
				return
			print("BOF3_ONLINE_NATIVE_PENDING_CANCEL_OK")
			if not await _face_and_prompt():
				_fail("Cannot ask again after cancelled reservation")
				return
			await _hold(0, 140)
			await _hold(DOWN, 100)
			await _hold(0, 100)
			await _hold(CONFIRM, 100)
		if not await _expect(func(_s: PackedInt32Array) -> bool: return online.joined_fight, 12000):
			_fail("Yes did not commit a shared battle")
			return
		print("BOF3_ONLINE_JOIN_GUEST_OK ", online.battle_snapshot.slice(0, 10))
		var local := _poll()
		if recovery_case == "late-checkpoint":
			var damaged := false
			for enemy in 8:
				var offset := 10 + enemy * 5
				var hp := online.battle_snapshot[offset + 1]
				damaged = damaged or (online.battle_snapshot[offset] >= 0 and hp < online.battle_snapshot[offset + 2])
				if local[16 + offset + 1] != hp:
					_fail("Enemy HP did not survive reconstruction")
					return
			if local[17] < 2 or local[17] != online.battle_snapshot[1] or not damaged:
				_fail("Join did not load the damaged roster at the existing round")
				return
			print("BOF3_ONLINE_LATE_CHECKPOINT_OK round=", local[17], " native_frames=", local[71])
		if not await _capture("guest-joined"):
			_fail("Native reconstructed battle frame unavailable")
			return
		if recovery_case in ["mixed-battle", "mixed-victory"] and not await _mixed_round(false):
			return
		if recovery_case == "hud-damage":
			await _hud_damage_test(false)
			return
		if recovery_case == "battle-server-loss":
			await _await_battle_server_loss()
			return
		if recovery_case == "host-disconnect":
			if not await _expect(func(s: PackedInt32Array) -> bool:
				return not online.joined_fight and not online.pending_fight and s[8] == 0, 8000):
				_fail("Host disconnect did not restore guest control")
				return
			if _poll().slice(1, 4) != return_pose:
				_fail("Guest did not retain its field pose")
				return
			await _capture("guest-field-restored")
			print("BOF3_ONLINE_HOST_DISCONNECT_OK")
			online.request_travel(Protocol.AREA)
			if not await _expect(func(s: PackedInt32Array) -> bool:
				return s[0] == Phase.IN_FIELD and s[7] == Protocol.AREA, 12000):
				_fail("Recovered guest could not travel to McNeil")
				return
			print("BOF3_ONLINE_RETURN_MCNEIL_OK")
			online.leave()
			quit(0)
			return
		if recovery_case in ["victory", "defeat", "mixed-victory"]:
			var expected := "Victory!" if recovery_case != "defeat" else "The party was defeated."
			var end := Time.get_ticks_msec() + (185000 if recovery_case == "defeat" else 125000)
			var correct := false
			var result_frames := 0
			while Time.get_ticks_msec() < end:
				var state := _poll()
				if recovery_case == "defeat" and state[73]:
					_fail("Shared defeat diverged during native replay")
					return
				if online.status == expected:
					correct = true
				if not online.joined_fight and state[8] == Protocol.Activity.FREE and (recovery_case!="defeat" or (state[7]==Protocol.AREA and online.ready)):
					break
				if recovery_case == "defeat":
					if online.can_choose_battle_command() and state[75] & 2 and not await _defeat_examine(1):
						_fail("Guest failed to lock native Examine")
						return
				elif online.can_choose_battle_command():
					await _guest_take_turn(false)
				elif state[14] == Protocol.CloseReason.VICTORY:
					if state[8] == Protocol.Activity.GUEST and not await _expect(func(_s: PackedInt32Array) -> bool: return online.native_results, 1000):
						_fail("Guest result input is not exposed to the main game")
						return
					if result_frames < 8:
						await _hold(0, 700)
						await _capture("guest-native-result-%d" % result_frames)
						result_frames += 1
					await _hold(CONFIRM, 140)
					await _hold(0, 180)
				await process_frame
			if not correct or _poll()[8] != Protocol.Activity.FREE or (_poll()[7]!=Protocol.AREA if recovery_case=="defeat" else _poll().slice(1, 4) != return_pose):
				_fail("Guest did not receive " + recovery_case + " and recover its own field pose")
				return
			await _capture("guest-" + recovery_case)
			if recovery_case == "defeat" and (not _check_defeat_recovery() or not _check_scanout_audit()):
				return
			if recovery_case == "mixed-victory" and (not await _verify_own_field() or not _check_scanout_audit()):
				return
			print("BOF3_ONLINE_GUEST_" + recovery_case.to_upper() + "_OK")
			online.leave()
			quit(0)
			return
		if recovery_case in ["escape", "mixed-battle"]:
			var end := Time.get_ticks_msec() + 70000
			var escaped := false
			while Time.get_ticks_msec() < end:
				var state := _poll()
				if online.status == "Escaped.":
					escaped = true
				if escaped and not online.joined_fight and state[8] == Protocol.Activity.FREE:
					break
				if online.can_choose_battle_command():
					await _guest_take_turn(true)
				await process_frame
			if not escaped or _poll()[8] != Protocol.Activity.FREE or _poll().slice(1, 4) != return_pose:
				_fail("Guest did not receive escape and recover its own field pose")
				return
			await _capture("guest-escaped")
			if recovery_case == "mixed-battle" and not await _verify_own_field():
				return
			print("BOF3_ONLINE_ESCAPE_GUEST_OK")
			online.leave()
			quit(0)
			return
		if not await _expect(func(_s: PackedInt32Array) -> bool:
			return online.can_choose_battle_command(), 10000):
			_fail("The guest never received a turn command")
			return
		if recovery_case.is_empty():
			await _hold(0, 580)
			if not await _guest_open_and_cancel(1 << 4, 1, "abilities"):
				_fail("Guest could not use the native abilities menu")
				return
			if not await _guest_open_and_cancel(DOWN, 2, "items"):
				_fail("Guest could not use the native item menu")
				return
			print("BOF3_ONLINE_NATIVE_GUEST_MENUS_OK")
		if recovery_case=="guest-item":
			await _hold(DOWN,140,false);await _hold(DOWN|CONFIRM,140)
			if not await _expect(func(_s:PackedInt32Array)->bool: return _guest_menu(4,2),6000):
				_fail("Guest native item list did not open");return
			await _capture("guest-item-inventory")
		if recovery_case == "guest-heal":
			await _hold(1 << 4, 140, false)
			await _hold((1 << 4) | CONFIRM, 140)
			if not await _expect(func(_s: PackedInt32Array) -> bool: return _guest_menu(4, 1), 4000):
				_fail("Guest could not select an ability for their turn")
				return
			await _hold(0, 400)
		if recovery_case == "private-timeout":
			await _hold(1 << 4, 140, false)
			await _hold((1 << 4) | CONFIRM, 140)
			if not await _expect(func(_s: PackedInt32Array) -> bool: return _guest_menu(4, 1), 6000):
				_fail("Guest did not open a private submenu before the deadline")
				return
			if not await _expect(func(_s: PackedInt32Array) -> bool: return online.forced_defend, 12500):
				_fail("Guest was not forced to Defend")
				return
			if not await _expect(func(s: PackedInt32Array) -> bool:
				return s[71] > 0 and s[76] == Protocol.RoundPhase.RESOLVING and s[77] == 2, 5000):
				_fail("Guest did not leave its submenu and apply native Defend")
				return
			print("BOF3_ONLINE_NATIVE_TIMEOUT_DEFEND_OK")
			if not await _expect(func(_s: PackedInt32Array) -> bool:
				return online.local_command_round == 2 and online.can_choose_battle_command() and online.command_deadline > 0, 20000):
				_print_round_state("guest did not see deadline")
				_fail("Guest did not receive a fresh private menu and deadline")
				return
			if not await _guest_take_turn(false):
				_fail("Guest could not submit a fresh choice before the deadline")
				return
			if not await _expect(func(s: PackedInt32Array) -> bool:
				return s[74] == 2 and s[76] == Protocol.RoundPhase.RESOLVING and s[77] == 1 and not online.forced_defend, 5000):
				_fail("Guest's new action was not applied")
				return
			print("BOF3_ONLINE_NATIVE_NEXT_ROUND_GUEST_OK")
			await _hold(0, 1000)
			online.leave()
			quit(0)
			return
		if not await _guest_take_turn(false):
			_fail("The authority did not accept the guest's native command")
			return
		print("BOF3_ONLINE_GUEST_COMMAND_OK")
		if recovery_case.is_empty():
			if online.command_deadline or online.local_command_phase != Protocol.RoundPhase.LOCKED:
				_fail("Guest could not lock independently before the host's action")
				return
			print("BOF3_ONLINE_GUEST_LOCKED_FIRST_OK")
			if not await _expect(func(s: PackedInt32Array) -> bool: return s[71] > 0 and s[18] in [2, 3, 4], 12000):
				_fail("The guest did not advance its local resolution")
				return
		if recovery_case=="guest-item":
			if not await _expect(func(_s:PackedInt32Array)->bool: return online.local_command_round>=2 and online.can_choose_battle_command(),65000):
				_print_round_state("item round stalled");_fail("Guest durable item round did not finish");return
			var saved:PackedByteArray=bridge.call("online_save_image")
			if saved[0x200+0x974]!=0: _fail("Guest item not consumed");return
			print("M4_BATTLE_ITEM_GUEST_CONSUMED count=0")
		if recovery_case == "guest-heal":
			if not await _expect(func(s: PackedInt32Array) -> bool: return s[24] == 7, 35000):
				_print_round_state("guest Heal stalled")
				_fail("Guest replica did not spend AP from its own fighter")
				return
			if not await _expect(func(_s:PackedInt32Array)->bool: return online.local_command_round>=2 and online.can_choose_battle_command(),45000):
				_fail("Guest heal round was not durably committed");return
			await _hold(0, 1100)
			print("ONLINE_HUD_GUEST ", _poll().slice(20, 26))
			await _capture("guest-after-guest-heal")
			if not _check_scanout_audit():
				return
	await _hold(0, 750)
	online.leave()
	quit(0)


# Let original opponents damage the guest while both players choose Defend.
# Never write synthetic HP: confirm the live native HUD and then remove the guest.
func _hud_damage_test(starter: bool) -> void:
	var initial := _poll()[23]
	var label := "host" if starter else "guest"
	var end := Time.get_ticks_msec() + 65000
	while Time.get_ticks_msec() < end:
		var state := _poll()
		if state[23] > 0 and state[23] < initial:
			await _hold(0, 900)
			state = _poll()
			if state[23] > 0 and state[23] < initial:
				print("ONLINE_HUD_DAMAGE ", label, " ", state.slice(20, 26), " initial=", initial)
				await _capture(label + "-guest-damaged")
				if starter:
					if not await _expect(func(s: PackedInt32Array) -> bool:
						return not online.shared_fight and s[18] == 1 and s[23] == 0, 35000):
						_fail("Guest gauge was not removed at the safe command boundary")
						return
					await _capture("host-hud-solo-restored")
					print("BOF3_ONLINE_HUD_SOLO_RESTORED_OK")
				else:
					await _hold(0, 1500)
				print("BOF3_ONLINE_HUD_DAMAGE_OK ", label)
				if not starter and not _check_scanout_audit():
					return
				online.leave()
				quit(0)
				return
		if online.can_choose_battle_command():
			await _guest_take_turn(true)
		else:
			await _hold(0, 120)
	_fail("Natural encounter did not damage the surviving guest")
	return


func _check_defeat_recovery() -> bool:
	if online.persistence_fight:
		_fail("Native field control returned before the final shared save was acknowledged")
		return false
	var profile: PackedInt32Array = bridge.call("online_profile")
	var record := profile.to_byte_array()
	if Protocol.profile_identity(profile) != field_identity or record.decode_u16(20) != 1:
		_fail("Native defeat did not restore the local fighter at 1 HP")
		return false
	if record[6] != field_record[6] or record.decode_u32(8) != field_record.decode_u32(8):
		_fail("Native defeat changed the local fighter's level or EXP")
		return false
	if record.decode_u16(22) != field_record.decode_u16(22):
		_fail("Native Examine defeat changed the local fighter's AP")
		return false
	return true


func _check_scanout_audit() -> bool:
	print("BOF3_ONLINE_PACING_BACKLOG peak=", audit_peak_backlog)
	if stress_trace and audit_peak_backlog <= 8:
		_fail("Pacing stress test did not exercise the former 8x threshold")
		return false
	if not audit_scanout:
		return true
	print("BOF3_ONLINE_SCANOUT_AUDIT frames=", audit_frames, " black=", audit_black,
		" trace_frames=", audit_combat_frames, " trace_black=", audit_combat_black)
	if audit_frames < 20 or audit_combat_frames < 20 or audit_black:
		_fail("Black or insufficient scanout during ordinary shared combat")
		return false
	return true


func _await_battle_server_loss() -> void:
	print("BOF3_ONLINE_WAITING_FOR_BATTLE_SERVER_LOSS")
	if not await _returned_to_menu():
		_fail("Server loss during shared command entry did not restore the ONLINE menu")
		return
	print("BOF3_ONLINE_BATTLE_SERVER_LOSS_OK")
	quit(0)


func _print_round_state(label: String) -> void:
	var state := _poll()
	print("ROUND_TEST ", label, " battle=", state.slice(16, 26), " native=", state.slice(68),
		" round=", online.command_round, " deadline=", online.command_deadline)


func _guest_menu(step: int, substep: int) -> bool:
	var local: PackedInt32Array = bridge.call("online_snapshot")
	var menu := step | (substep << 8) | (1 << 16)
	return online.can_choose_battle_command() and local[68] == menu


func _guest_open_and_cancel(direction: int, substep: int, label: String) -> bool:
	await _hold(direction, 140, false)
	await _hold(direction | CONFIRM, 140)
	if not await _expect(func(_s: PackedInt32Array) -> bool: return _guest_menu(4, substep), 4000):
		return false
	await _capture("guest-native-" + label)
	for attempt in 7:
		await _hold(ACTION, 100)
		await _hold(0, 150)
		if _guest_menu(2, 0):
			return true
	return false


func _open_defeat_examine(slot: int) -> bool:
	var member := slot << 16
	if not await _expect(func(s: PackedInt32Array) -> bool: return s[68] == (member | 2), 6000):
		return false
	var direction := 1 << 7
	await _hold(direction, 140, false)
	await _hold(direction | CONFIRM, 140)
	return await _expect(func(s: PackedInt32Array) -> bool: return s[68] == (member | (3 << 8) | 4), 4000)


func _defeat_examine(slot: int) -> bool:
	if not await _open_defeat_examine(slot):
		return false
	for attempt in range(12):
		await _hold(0, 140)
		await _hold(CONFIRM, 100)
		if not online.can_choose_battle_command():
			return _poll()[77] == 0
	return false


func _solo_defeat() -> void:
	var end := Time.get_ticks_msec() + 145000
	while Time.get_ticks_msec() < end:
		var state := _poll()
		if state[14] == Protocol.CloseReason.DEFEAT and state[7] == Protocol.AREA and online.ready:
			if not _check_defeat_recovery():
				return
			await _capture("host-solo-defeat")
			print("BOF3_ONLINE_HOST_SOLO_DEFEAT_OK")
			online.leave()
			quit(0)
			return
		if state[68] == 2:
			if not await _open_defeat_examine(0):
				_fail("Solo fighter could not open native Examine")
				return
			var examine := 4 | (3 << 8)
			for attempt in range(12):
				await _hold(0, 140)
				await _hold(CONFIRM, 100)
				if _poll()[68] != examine:
					break
		elif state[18] in [2, 3, 4] and state[8] == Protocol.Activity.BATTLE:
			await _hold(ACTION, 90)
		await _hold(0, 140)
	_fail("Solo fighter did not return to McNeil after native defeat")


func _guest_take_turn(defend: bool) -> bool:
	var revision := online.local_command_round if online.can_choose_battle_command() else 0
	if defend:
		var direction := MOVE[0]
		await _hold(direction, 140, false)
		await _hold(direction | CONFIRM, 140)
	for attempt in 12:
		if not online.can_choose_battle_command() or online.local_command_round != revision:
			return true
		await _hold(0, 140)
		await _hold(CONFIRM, 100)
	return false


func _negative_target_geometry() -> bool:
	const WORLD_PAD := [16, 16 | 32, 32, 32 | 64, 64, 64 | 128, 128, 128 | 16]
	if online.samples.is_empty():
		_fail("No target pose for geometry checks")
		return false
	var target: PackedInt32Array = online.samples.back().pose
	var there := Vector2(target[0], target[1])
	var state := _poll()
	var delta := there - Vector2(state[1], state[2])
	var away := posmod(roundi(delta.angle() / (PI / 4)) + 7, 8)
	await _hold(WORLD_PAD[away], 85)
	await _hold(0, 180)
	state = _poll()
	delta = there - Vector2(state[1], state[2])
	var toward := posmod(roundi(delta.angle() / (PI / 4)) + 3, 8)
	if state[4] == toward or delta.length() > 131072:
		_fail("Could not establish a nearby wrong-facing fixture")
		return false
	await _hold(ACTION, 100)
	if _poll()[9] or online.pending_fight:
		_fail("Wrong-facing player opened the question")
		return false
	print("BOF3_ONLINE_WRONG_FACING_REJECTED")
	await _hold(0, 900)
	for attempt in 15:
		state = _poll()
		if Vector2(state[1], state[2]).distance_to(there) > 180224:
			break
		await _hold(WORLD_PAD[posmod(away + (attempt % 3) - 1, 8)], 280)
		await _hold(0, 150)
	state = _poll()
	delta = there - Vector2(state[1], state[2])
	toward = posmod(roundi(delta.angle() / (PI / 4)) + 3, 8)
	await _hold(WORLD_PAD[toward], 85)
	await _hold(0, 180)
	state = _poll()
	if state[4] != toward or Vector2(state[1], state[2]).distance_to(there) <= 155648:
		_fail("Could not establish a stationary out-of-reach fixture facing the target")
		return false
	await _hold(ACTION, 95)
	if _poll()[9] or online.pending_fight:
		_fail("Out-of-reach player opened the question")
		return false
	print("BOF3_ONLINE_RANGE_REJECTED")
	await _hold(0, 900)
	return true


func _face_and_prompt() -> bool:
	const WORLD_PAD := [16, 16 | 32, 32, 32 | 64, 64, 64 | 128, 128, 128 | 16]
	var overlap_checked := false
	var stalled := 0
	var sidestep := [0, 1, -1, 2, -2, 3, -3, 4]
	for attempt in 36:
		if online.samples.is_empty():
			return false
		var before := _poll()
		var target: PackedInt32Array = online.samples.back().pose
		var here := Vector2(before[1], before[2])
		var there := Vector2(target[0], target[1])
		# The encounter may start on the guest's nonblocking field proxy.
		# Move clear first; overlapping players must not be eligible targets.
		if here.distance_to(there) < 8192:
			if not overlap_checked:
				await _hold(ACTION, 95)
				if _poll()[9]:
					return false
				print("BOF3_ONLINE_OVERLAP_REJECTED")
				overlap_checked = true
				# An invalid target preserves Ryu's normal personal action.
				# Let that animation finish before attempting to walk clear.
				await _hold(0, 900)
			await _hold(WORLD_PAD[posmod(before[4] + 4 + attempt, 8)], 450)
			await _hold(0, 165)
			continue
		var facing := posmod(roundi((there - here).angle() / (PI / 4)) + 3, 8)
		if here.distance_to(there) > 81920:
			# Navigate toward the live pose, detouring if a direct grid step
			# hits terrain. Do not start Ryu's personal action from far away.
			await _hold(WORLD_PAD[posmod(facing + sidestep[stalled % sidestep.size()], 8)], 280)
			await _hold(0, 165)
			var after := _poll()
			stalled = stalled + 1 if after.slice(1, 3) == before.slice(1, 3) else 0
			continue
		if attempt == 0 or before[4] != facing:
			await _hold(WORLD_PAD[facing], 85)
			await _hold(0, 165)
		await _hold(ACTION, 95)
		if _poll()[9]:
			return true
		await _hold(0, 200)
		print("JOIN_TEST_TARGET ", _poll().slice(1, 9), " -> ", target)
	return false
