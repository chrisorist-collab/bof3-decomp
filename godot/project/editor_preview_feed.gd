extends RefCounted
## Local, private playtest-only native frame publisher. Never captures login,
## password, character setup, or any production session.
const Protocol:=preload("res://online_protocol.gd")
var destination:=""
var next_frame:=0
func _init()->void:
	if OS.get_environment("BOF3_ONLINE_PLAYTEST")!="1": return
	var path:=OS.get_environment("BOF3_M5_EDITOR_VIEW").replace("\\","/").simplify_path()
	var accounts:=OS.get_environment("BOF3_ONLINE_ACCOUNT_DIR").replace("\\","/").simplify_path()
	if path.get_file() not in ["client0-frame.png","client1-frame.png"] or accounts.get_file()!="accounts":return
	if path.get_base_dir().to_lower()!=accounts.get_base_dir().to_lower():return
	destination=path
func publish(frame:Image,ready:bool,snapshot:PackedInt32Array)->void:
	if destination.is_empty() or frame==null or not ready or snapshot.size()<9:return
	if snapshot[0]!=Protocol.Phase.IN_FIELD or snapshot[7]!=int(OS.get_environment("BOF3_ONLINE_PLAYTEST_AREA")):return
	if snapshot[8] not in [Protocol.Activity.FREE,Protocol.Activity.BUSY,Protocol.Activity.DEBUG,Protocol.Activity.SCRIPT]:return
	var now:=Time.get_ticks_msec()
	if now<next_frame:return
	next_frame=now+300
	var bytes:=frame.save_png_to_buffer()
	if bytes.is_empty():return
	var temporary:=destination+".tmp"
	var f:=FileAccess.open(temporary,FileAccess.WRITE)
	if f==null:return
	f.store_buffer(bytes);f.close()
	DirAccess.rename_absolute(temporary,destination)
