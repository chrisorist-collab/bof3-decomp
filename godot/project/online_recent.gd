extends RefCounted
const TLS=preload("res://online_tls.gd")
var bridge: Node
var names: Array[String]=[]
var key: String
var file: String
func _init(node: Node) -> void:
	bridge=node
	key=TLS.identity()
	var override:=OS.get_environment("BOF3_ONLINE_RECENT_FILE")
	file=override if not override.is_empty() else "user://online-recent-"+key+".json"
	if not OS.has_environment("BOF3_ONLINE_DISABLE_RECALL") and not key.is_empty() and FileAccess.file_exists(file):
		var parsed: Variant=JSON.parse_string(FileAccess.get_file_as_string(file))
		if parsed is Array:
			for name in parsed:
				if name is String and name.length()<=32 and names.size()<2: names.append(name)
	refresh()
func _key(name: String) -> String:
	return key+"/"+name.strip_edges().to_lower().sha256_text()
func token(name: String) -> PackedByteArray:
	if key.is_empty() or OS.has_environment("BOF3_ONLINE_DISABLE_RECALL"): return PackedByteArray()
	return bridge.call("account_token_read",_key(name))
func refresh():
	for i in 2:
		var name:=names[i] if i<names.size() else ""
		bridge.call("online_recent",i,name,not name.is_empty() and token(name).size()==32)
func _reload_names():
	if not FileAccess.file_exists(file): return
	var parsed: Variant=JSON.parse_string(FileAccess.get_file_as_string(file))
	if parsed is Array:
		names.clear()
		for n in parsed:
			if n is String and n.length()<=32 and names.size()<2: names.append(n)
func remember(name: String, value: PackedByteArray):
	if key.is_empty() or OS.has_environment("BOF3_ONLINE_DISABLE_RECALL"): return
	_reload_names()
	for i in range(names.size()-1,-1,-1):
		if names[i].to_lower()==name.to_lower(): names.remove_at(i)
	names.push_front(name)
	if names.size()>2:
		bridge.call("account_token_forget",_key(names.pop_back()))
	if value.size()==32: bridge.call("account_token_write",_key(name),value)
	bridge.call("account_write",file,JSON.stringify(names).to_utf8_buffer())
	refresh()
func forget(name: String):
	_reload_names()
	for i in range(names.size()-1,-1,-1):
		if names[i].to_lower()==name.to_lower(): names.remove_at(i)
	bridge.call("account_token_forget",_key(name))
	bridge.call("account_write",file,JSON.stringify(names).to_utf8_buffer())
	refresh()
