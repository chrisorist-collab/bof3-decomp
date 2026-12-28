extends Control

# Classic's active-high port-one wire order (Select through Square).
const PAD_KEYS := [
	KEY_BACKSPACE, KEY_3, KEY_4, KEY_ENTER, KEY_UP, KEY_RIGHT, KEY_DOWN, KEY_LEFT,
	KEY_1, KEY_2, KEY_Q, KEY_W, KEY_S, KEY_X, KEY_Z, KEY_A,
]
const PAD_BUTTONS := [
	JOY_BUTTON_BACK, JOY_BUTTON_LEFT_STICK, JOY_BUTTON_RIGHT_STICK, JOY_BUTTON_START,
	JOY_BUTTON_DPAD_UP, JOY_BUTTON_DPAD_RIGHT, JOY_BUTTON_DPAD_DOWN, JOY_BUTTON_DPAD_LEFT,
	-1, -1, JOY_BUTTON_LEFT_SHOULDER, JOY_BUTTON_RIGHT_SHOULDER,
	JOY_BUTTON_Y, JOY_BUTTON_B, JOY_BUTTON_A, JOY_BUTTON_X,
]
const AXIS_DEADZONE := 0.5
const AUTH_DIRECTION_KEYS := [KEY_UP, KEY_RIGHT, KEY_DOWN, KEY_LEFT]
const OnlineSession := preload("res://online_session.gd")
const OnlineServer := preload("res://online_server.gd")
const EditorPreviewFeed := preload("res://editor_preview_feed.gd")

@onready var bridge: Node = get_node_or_null("Runtime")
@onready var display: AspectRatioContainer = $Display
@onready var screen: TextureRect = $Display/Video
@onready var status: Label = $Center/Panel/Status
@onready var disc_choices: HBoxContainer = $Center/Panel/DiscChoices
@onready var disc_dialog: FileDialog = $DiscDialog

var editor_preview_feed:=EditorPreviewFeed.new()
var launched := false
var close_requested := false
var launch_from_args := false
var video_texture: ImageTexture
var latched_buttons := 0
var release_at_vblank := 0
var online: OnlineSession
var debug_panel: PanelContainer
var debug_text: Label
var debug_choice := 0
var debug_destination := -1
var consumed_pad := 0
var battle_hint: Label
var battle_input_revision := 0
var battle_input_ready := false


func _ready() -> void:
	var args := OS.get_cmdline_user_args()
	if args == PackedStringArray(["--online-server"]):
		add_child(OnlineServer.new())
		return
	var ready: bool = (
		is_instance_valid(bridge)
		and bridge.is_class("BOF3RuntimeNode")
		and bridge.has_method("bridge_api_version")
		and bridge.call("bridge_api_version") == 9
	)
	if not ready:
		status.text = "The native host extension is unavailable or out of date."
		if not args.is_empty():
			get_tree().quit(1)
		return
	if args.has("--smoke-test"):
		print("PHASE2_GDEXTENSION_OK")
		get_tree().quit(0)
		return
	if args.size() > 1:
		push_error("Expected an absolute disc path after --")
		get_tree().quit(2)
		return

	disc_dialog.file_selected.connect(_start)
	disc_dialog.dir_selected.connect(_start)
	$Center/Panel/DiscChoices/OpenImage.pressed.connect(
		_choose_disc.bind(FileDialog.FILE_MODE_OPEN_FILE)
	)
	$Center/Panel/DiscChoices/OpenFolder.pressed.connect(
		_choose_disc.bind(FileDialog.FILE_MODE_OPEN_DIR)
	)
	disc_choices.show()
	launch_from_args = args.size() == 1
	if launch_from_args:
		_start(args[0])
	elif OS.has_feature("editor"):
		var local_disc := str(ProjectSettings.get_setting("bof3/playtest/disc_path", ""))
		if not local_disc.is_empty():
			_start(local_disc)


func _choose_disc(mode: FileDialog.FileMode) -> void:
	disc_dialog.file_mode = mode
	if mode == FileDialog.FILE_MODE_OPEN_DIR:
		disc_dialog.title = "Select the extracted US disc folder"
		disc_dialog.filters = PackedStringArray()
	else:
		disc_dialog.title = "Select a US disc image"
		disc_dialog.filters = PackedStringArray(["*.cue, *.bin ; Disc Images"])
	disc_dialog.popup_centered_clamped(Vector2i(580, 320), 0.9)


func _start(disc: String) -> void:
	latched_buttons = 0
	release_at_vblank = 0
	launched = bridge.call("start_runtime", disc)
	online = OnlineSession.new(bridge,disc) if launched else null
	$OnlineStatus.hide()
	status.text = bridge.call("bridge_status")
	disc_choices.visible = not launched
	if launched:
		get_tree().auto_accept_quit = false
		disc_dialog.current_dir = disc if DirAccess.dir_exists_absolute(disc) else disc.get_base_dir()
	elif launch_from_args:
		push_error(status.text)
		get_tree().quit(1)


func _notification(what: int) -> void:
	if not launched:
		return
	if what == NOTIFICATION_WM_CLOSE_REQUEST:
		close_requested = true
		online.request_quit()
	elif what == NOTIFICATION_WM_WINDOW_FOCUS_OUT:
		latched_buttons = 0
		release_at_vblank = 0
		bridge.call("set_pad_buttons", 0)
		battle_input_ready = false


func _input(event: InputEvent) -> void:
	if not launched or not get_window().has_focus() or not event.is_pressed() or event.is_echo():
		return
	if close_requested and online.save_failed and event is InputEventKey and event.physical_keycode in [KEY_ENTER,KEY_KP_ENTER]:
		online.save_retry_at=0
		get_viewport().set_input_as_handled();return
	if event is InputEventKey and bridge.call("online_snapshot")[0]==OnlineSession.Phase.AUTH and event.physical_keycode not in AUTH_DIRECTION_KEYS:
		var code: int=event.unicode
		match event.physical_keycode:
			KEY_BACKSPACE: code=8
			KEY_TAB: code=9
			KEY_ENTER,KEY_KP_ENTER: code=13
			KEY_ESCAPE: code=27
		if code: bridge.call("online_auth_key",code)
		get_viewport().set_input_as_handled();return
	if event is InputEventKey and event.physical_keycode == KEY_F1:
		if OnlineSession.Protocol.playtest_enabled() and online.id:
			_toggle_debug()
			get_viewport().set_input_as_handled()
		return
	var bit := _event_pad_bit(event)
	if debug_panel and debug_panel.visible and bit in [3, 4, 6, 12, 14]:
		_handle_debug_input(bit)
		return
	if online.reconstructing and not online.joined_fight and bit == 12:
		online.cancel_join()
		return
	if bit >= 0:
		# A tap can arrive and release between two Godot frames. Keep it
		# asserted until the native clock has had time to sample it.
		latched_buttons |= 1 << bit
		release_at_vblank = 0


# Shared by production input and the focused frontend routing qualification.
func _event_pad_bit(event: InputEvent) -> int:
	if event is InputEventKey:
		return PAD_KEYS.find(event.physical_keycode)
	if event is InputEventJoypadButton:
		return PAD_BUTTONS.find(event.button_index)
	return -1


func _unhandled_key_input(event: InputEvent) -> void:
	if launched and event is InputEventKey:
		if event.pressed and not event.echo and event.keycode == KEY_ESCAPE:
			close_requested=true
			online.request_quit()
			get_viewport().set_input_as_handled()


func _process(_delta: float) -> void:
	if not launched:
		return
	var state: String = bridge.call("runtime_state")
	if state == "exited" or state == "failed":
		online.leave()
		online = null
		_close_debug()
		if battle_hint:
			battle_hint.hide()
		$OnlineStatus.hide()
		launched = false
		get_tree().auto_accept_quit = true
		status.text = bridge.call("bridge_status")
		$Center.show()
		disc_choices.show()
		screen.texture = null
		video_texture = null
		if state == "failed" and launch_from_args:
			push_error(status.text)
		if close_requested or launch_from_args:
			get_tree().quit(1 if state == "failed" else 0)
		return

	online.update()
	if close_requested and online.finish_quit():
		online.leave();bridge.call("request_stop")
	_update_online_panels()
	$OnlineStatus.text = (
		"Area change queued until field control returns. F1 cancels."
		if debug_destination >= 0 else online.status
	)
	$OnlineStatus.visible = not $OnlineStatus.text.is_empty()
	var pad: int = _pad_buttons() if state == "running" and not close_requested else 0
	consumed_pad &= pad
	pad &= ~consumed_pad
	if online.joined_fight or online.shared_fight:
		pad = _private_battle_pad(pad)
	else:
		battle_input_revision = 0
	if debug_panel and debug_panel.visible: pad=0
	bridge.call("set_pad_buttons", pad)
	var frame: Image = bridge.call("take_video_frame")
	if frame == null:
		status.text = bridge.call("bridge_status")
		return
	if online.reconstructing and not online.joined_fight:
		return
	if not editor_preview_feed.destination.is_empty():
		editor_preview_feed.publish(frame,online.ready,bridge.call("online_snapshot"))
	var display_aspect: float = bridge.call("video_display_aspect")
	if not is_equal_approx(display.ratio, display_aspect):
		display.ratio = display_aspect
	if video_texture == null or video_texture.get_size() != Vector2(frame.get_size()):
		video_texture = ImageTexture.create_from_image(frame)
		screen.texture = video_texture
	else:
		video_texture.update(frame)
	$Center.hide()


func _panel(top: float) -> PanelContainer:
	var panel := PanelContainer.new()
	add_child(panel)
	panel.set_anchors_and_offsets_preset(Control.PRESET_CENTER_TOP)
	panel.offset_top = top
	panel.offset_left = -200
	panel.offset_right = 200
	panel.mouse_filter = Control.MOUSE_FILTER_IGNORE
	panel.hide()
	return panel


func _toggle_debug() -> void:
	debug_destination = -1
	if not debug_panel:
		debug_panel = _panel(28)
		debug_text = Label.new()
		debug_panel.add_child(debug_text)
	if debug_panel.visible:
		_close_debug()
		return
	var destinations:Array[int]=online.debug_destinations()
	debug_choice=(destinations.find(online.area)+1)%destinations.size()
	latched_buttons = 0
	bridge.call("online_debug", true)
	debug_panel.show()


func _close_debug() -> void:
	if debug_panel:
		debug_panel.hide()
	bridge.call("online_debug", false)


func _handle_debug_input(bit: int) -> void:
	consumed_pad |= 1 << bit
	match bit:
		4:
			debug_choice=posmod(debug_choice-1,online.debug_destinations().size())
		6:
			debug_choice=posmod(debug_choice+1,online.debug_destinations().size())
		12:
			_close_debug()
		3, 14:
			var destinations:Array[int]=online.debug_destinations()
			debug_destination = destinations[debug_choice]
			_close_debug()


func _update_online_panels() -> void:
	if not online.id:
		debug_destination = -1
	elif debug_destination >= 0:
		var state: PackedInt32Array = bridge.call("online_snapshot")
		if online.can_debug_travel(state):
			online.request_travel(debug_destination,true)
			debug_destination = -1
	if debug_panel and debug_panel.visible:
		if not online.id:
			_close_debug()
		else:
			var state: PackedInt32Array = bridge.call("online_snapshot")
			var battle_id := maxi(online.own_fight, online.pending_fight)
			var activities := ["Field", "Busy", "Battle", "Waiting to join", "Shared battle", "Debug inspection", "Scripted scene"]
			debug_text.text = "ONLINE debug   |   Slot %d   |   AREA%03d.EMI\n" % [online.slot + 1, online.area]
			debug_text.text += "Position %.2f, %.2f, %.2f   |   Facing %d\n" % [
				state[1] / 65536.0, state[2] / 65536.0, state[3] / 65536.0, state[4]]
			debug_text.text += "%s   |   Battle %s\n\n" % [activities[state[8]], str(battle_id) if battle_id else "—"]
			debug_text.text += "Change Area\n"
			var destinations:Array[int]=online.debug_destinations()
			for index in destinations.size():
				var id:int=destinations[index]
				debug_text.text+="%s AREA%03d.EMI   %s\n"%[">" if debug_choice==index else " ",id,OnlineSession.Protocol.AREAS[id]]
			if state[8]==OnlineSession.Protocol.Activity.SCRIPT:
				debug_text.text += "\nEscaping restores the last saved checkpoint."
			debug_text.text += "\nUp / Down    Confirm    F1 or Cancel to close"
	if online.native_results or (not online.joined_fight and not online.shared_fight):
		if battle_hint:
			battle_hint.hide()
		return
	if not battle_hint:
		battle_hint = Label.new()
		add_child(battle_hint)
		battle_hint.set_anchors_and_offsets_preset(Control.PRESET_TOP_RIGHT)
		battle_hint.offset_left = -220
		battle_hint.offset_right = -12
		battle_hint.offset_top = 8
		battle_hint.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
		battle_hint.mouse_filter = Control.MOUSE_FILTER_IGNORE
		battle_hint.add_theme_color_override("font_outline_color", Color.BLACK)
		battle_hint.add_theme_constant_override("outline_size", 6)
	if online.forced_defend:
		battle_hint.text = "Time expired. " + ("You defend." if online.joined_fight else "Guest defends.")
	elif online.can_choose_battle_command():
		battle_hint.text = "Choose your action"
		if online.command_deadline:
			var seconds := ceili(maxi(0, online.command_deadline - Time.get_ticks_msec()) / 1000.0)
			battle_hint.text += "  ·  %ds" % seconds
	elif online.local_command_phase == OnlineSession.Protocol.RoundPhase.LOCKED:
		battle_hint.text = "Action locked"
		if online.command_deadline and online.shared_fight:
			var seconds := ceili(maxi(0, online.command_deadline - Time.get_ticks_msec()) / 1000.0)
			battle_hint.text += "  ·  Waiting for guest  %ds" % seconds
	else:
		battle_hint.text = ""
	battle_hint.visible = not battle_hint.text.is_empty() and (not debug_panel or not debug_panel.visible)


func _private_battle_pad(pad: int) -> int:
	var revision := online.local_command_round
	if revision != battle_input_revision:
		battle_input_revision = revision
		battle_input_ready = false
	if debug_panel and debug_panel.visible:
		battle_input_ready = false
		return 0
	# Realtime uses independent native action clocks and must never pass
	# through the old per-round selection/lock gate (especially on the guest).
	var snapshot: PackedInt32Array = bridge.call("online_snapshot")
	if snapshot.size()>85 and snapshot[85]:
		return pad
	if online.native_results:
		# Results are native, not a private command selection or host replay.
		return pad
	if online.local_command_phase == OnlineSession.Protocol.RoundPhase.RESOLVING:
		return pad if online.shared_fight else pad & (1 << 12)
	if not online.can_choose_battle_command():
		return 0
	if pad == 0:
		battle_input_ready = true
	return pad if battle_input_ready else 0


func _pad_buttons() -> int:
	if not get_window().has_focus():
		return 0
	var buttons := 0
	var login: bool=bridge.call("online_snapshot")[0]==OnlineSession.Phase.AUTH
	for bit in PAD_KEYS.size():
		if (not login or PAD_KEYS[bit] in AUTH_DIRECTION_KEYS) and Input.is_physical_key_pressed(PAD_KEYS[bit]):
			buttons |= 1 << bit
	for device in Input.get_connected_joypads():
		for bit in PAD_BUTTONS.size():
			var button: int = PAD_BUTTONS[bit]
			if button >= 0 and Input.is_joy_button_pressed(device, button):
				buttons |= 1 << bit
		var x := Input.get_joy_axis(device, JOY_AXIS_LEFT_X)
		var y := Input.get_joy_axis(device, JOY_AXIS_LEFT_Y)
		if y < -AXIS_DEADZONE:
			buttons |= 1 << 4
		if x > AXIS_DEADZONE:
			buttons |= 1 << 5
		if y > AXIS_DEADZONE:
			buttons |= 1 << 6
		if x < -AXIS_DEADZONE:
			buttons |= 1 << 7
		if Input.get_joy_axis(device, JOY_AXIS_TRIGGER_LEFT) > AXIS_DEADZONE:
			buttons |= 1 << 8
		if Input.get_joy_axis(device, JOY_AXIS_TRIGGER_RIGHT) > AXIS_DEADZONE:
			buttons |= 1 << 9
	if latched_buttons != 0:
		var now: int = bridge.call("runtime_vsync")
		if release_at_vblank == 0:
			release_at_vblank = now + 2
		elif now >= release_at_vblank:
			latched_buttons = 0
	return buttons | latched_buttons
