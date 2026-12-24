extends SceneTree
const Recent=preload("res://online_recent.gd")
const TLS=preload("res://online_tls.gd")
const Store=preload("res://online_accounts.gd")
func _initialize(): call_deferred("run")
func run():
	var node: Node=ClassDB.instantiate("BOF3RuntimeNode");root.add_child(node)
	var dir:=Store.directory()
	DirAccess.make_dir_recursive_absolute(ProjectSettings.globalize_path(dir))
	if not TLS.server_options(): quit(1);return
	OS.set_environment("BOF3_ONLINE_RECENT_FILE",dir.path_join("recent.json"))
	var token:=Crypto.new().generate_random_bytes(32)
	var r:=Recent.new(node)
	r.remember("Alice",token);r.remember("Bob",token);r.remember("Alice",token)
	r=Recent.new(node)
	if r.names!=["Alice","Bob"]: push_error("M4 MRU order");quit(1);return
	var credential_ok: bool=r.token("Alice")==token
	r.remember("Chris",token)
	if r.names!=["Chris","Alice"]: push_error("M4 MRU eviction");quit(1);return
	r.forget("Alice")
	r=Recent.new(node)
	if r.names!=["Chris"] or not r.token("Alice").is_empty(): push_error("M4 MRU forget");quit(1);return
	r.forget("Chris");r.forget("Bob")
	print("M4_RECENT_OK order eviction forget credential_store=",credential_ok)
	quit(0)
