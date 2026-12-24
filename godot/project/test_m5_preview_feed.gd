extends SceneTree
const Feed:=preload("res://editor_preview_feed.gd")
const P:=preload("res://online_protocol.gd")
func _initialize():
	var a:=OS.get_cmdline_user_args()
	var path:=a[1].path_join("client0-frame.png")
	OS.set_environment("BOF3_ONLINE_PLAYTEST","1")
	OS.set_environment("BOF3_ONLINE_ACCOUNT_DIR",a[1].path_join("accounts"))
	OS.set_environment("BOF3_M5_EDITOR_VIEW",path)
	OS.set_environment("BOF3_ONLINE_PLAYTEST_AREA","9")
	var img:=Image.load_from_file(a[0])
	if img==null:quit(1);return
	var feed:=Feed.new()
	var state:=PackedInt32Array([P.Phase.AUTH,0,0,0,0,0,0,9,P.Activity.FREE])
	feed.publish(img,true,state)
	if FileAccess.file_exists(path):printerr("Authentication captured");quit(1);return
	state[0]=P.Phase.IN_FIELD;state[7]=0
	feed.publish(img,true,state)
	if FileAccess.file_exists(path):printerr("Wrong area captured");quit(1);return
	state[7]=9
	feed.publish(img,false,state)
	if FileAccess.file_exists(path):printerr("Unready captured");quit(1);return
	feed.publish(img,true,state)
	var actual:=Image.load_from_file(path)
	if actual==null or actual.get_data()!=img.get_data():printerr("Native pixels differ");quit(1);return
	feed.next_frame=0
	feed.publish(Image.load_from_file(a[2]),true,state)
	var next:=Image.load_from_file(path)
	var reference:=Image.load_from_file(a[2])
	if next==null or next.get_data()!=reference.get_data():printerr("Atomic update failed");quit(1);return
	print("M5_NATIVE_FEED_PASS exact native pixels, no auth/wrong-area/unready capture")
	quit()
