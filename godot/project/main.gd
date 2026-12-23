extends Control

@onready var bridge: Node = get_node_or_null("Runtime")
var launched := false


func _ready() -> void:
	var args := OS.get_cmdline_user_args()
	var ready: bool = (
		is_instance_valid(bridge)
		and bridge.is_class("BOF3RuntimeNode")
		and bridge.has_method("bridge_api_version")
		and bridge.call("bridge_api_version") == 2
	)
	if not ready:
		$Center/Status.text = "Native host extension unavailable."
		if not args.is_empty():
			get_tree().quit(1)
		return
	$Center/Status.text = bridge.call("bridge_status")
	if args.has("--smoke-test"):
		print("PHASE2_GDEXTENSION_OK")
		get_tree().quit(0)
		return
	if args.is_empty():
		return
	if args.size() != 1:
		push_error("Expected an absolute disc path after --")
		get_tree().quit(2)
		return
	launched = bridge.call("start_runtime", args[0])
	$Center/Status.text = bridge.call("bridge_status")
	if not launched:
		push_error($Center/Status.text)
		get_tree().quit(1)
		return
	get_tree().auto_accept_quit = false


func _notification(what: int) -> void:
	if what == NOTIFICATION_WM_CLOSE_REQUEST and launched:
		bridge.call("request_stop")


func _process(_delta: float) -> void:
	if not launched:
		return
	$Center/Status.text = bridge.call("bridge_status")
	match bridge.call("runtime_state"):
		"exited":
			get_tree().quit(0)
		"failed":
			push_error($Center/Status.text)
			get_tree().quit(1)
