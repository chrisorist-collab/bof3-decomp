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

@onready var bridge: Node = get_node_or_null("Runtime")
@onready var screen: TextureRect = $Display/Video
@onready var status: Label = $Center/Panel/Status
@onready var disc_choices: HBoxContainer = $Center/Panel/DiscChoices
@onready var disc_dialog: FileDialog = $DiscDialog

var launched := false
var close_requested := false
var launch_from_args := false
var video_texture: ImageTexture
var latched_buttons := 0
var release_at_vblank := 0


func _ready() -> void:
	var args := OS.get_cmdline_user_args()
	var ready: bool = (
		is_instance_valid(bridge)
		and bridge.is_class("BOF3RuntimeNode")
		and bridge.has_method("bridge_api_version")
		and bridge.call("bridge_api_version") == 3
	)
	if not ready:
		status.text = "The Phase 4 native host extension is unavailable."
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
	else:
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
		bridge.call("request_stop")
	elif what == NOTIFICATION_WM_WINDOW_FOCUS_OUT:
		latched_buttons = 0
		release_at_vblank = 0
		bridge.call("set_pad_buttons", 0)


func _input(event: InputEvent) -> void:
	if not launched or not get_window().has_focus() or not event.is_pressed() or event.is_echo():
		return
	var bit := -1
	if event is InputEventKey:
		bit = PAD_KEYS.find(event.physical_keycode)
	elif event is InputEventJoypadButton:
		bit = PAD_BUTTONS.find(event.button_index)
	if bit >= 0:
		# A tap can arrive and release between two Godot frames. Keep it
		# asserted until the native clock has had time to sample it.
		latched_buttons |= 1 << bit
		release_at_vblank = 0


func _unhandled_key_input(event: InputEvent) -> void:
	if launched and event is InputEventKey:
		if event.pressed and not event.echo and event.keycode == KEY_ESCAPE:
			bridge.call("request_stop")
			get_viewport().set_input_as_handled()


func _process(_delta: float) -> void:
	if not launched:
		return
	var state: String = bridge.call("runtime_state")
	if state == "exited" or state == "failed":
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

	bridge.call("set_pad_buttons", _pad_buttons() if state == "running" else 0)
	var frame: Image = bridge.call("take_video_frame")
	if frame == null:
		status.text = bridge.call("bridge_status")
		return
	if video_texture == null or video_texture.get_size() != Vector2(frame.get_size()):
		video_texture = ImageTexture.create_from_image(frame)
		screen.texture = video_texture
	else:
		video_texture.update(frame)
	$Center.hide()


func _pad_buttons() -> int:
	if not get_window().has_focus():
		return 0
	var buttons := 0
	for bit in PAD_KEYS.size():
		if Input.is_physical_key_pressed(PAD_KEYS[bit]):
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
