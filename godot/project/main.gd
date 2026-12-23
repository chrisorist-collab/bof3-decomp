extends Control

# UI and a media-free smoke assertion only. No runtime/game logic.
func _ready() -> void:
	var bridge: Node = get_node_or_null("Runtime")
	var smoke_test: bool = OS.get_cmdline_user_args().has("--smoke-test")
	var ready: bool = (
		ClassDB.class_exists("BOF3RuntimeNode")
		and is_instance_valid(bridge)
		and bridge.is_class("BOF3RuntimeNode")
		and bridge.has_method("bridge_api_version")
		and bridge.has_method("bridge_status")
	)
	if ready:
		ready = bridge.call("bridge_api_version") == 1
	$Center/Status.text = (
		bridge.call("bridge_status") if ready else "Native host extension unavailable."
	)
	if smoke_test:
		if ready:
			print("PHASE2_GDEXTENSION_OK")
			get_tree().quit(0)
		else:
			push_error("PHASE2_GDEXTENSION_FAILED")
			get_tree().quit(1)
