extends SceneTree
const Session = preload("res://online_session.gd")
const Protocol = preload("res://online_protocol.gd")
var bridge: Node
var session: Session
var latest: Image
func _initialize():
	call_deferred("run")
func _hold(pad: int, duration: int):
	bridge.call("set_pad_buttons",pad)
	var until := Time.get_ticks_msec()+duration
	while Time.get_ticks_msec()<until:
		session.update()
		var f: Image=bridge.call("take_video_frame")
		if f != null: latest=f
		await process_frame
	bridge.call("set_pad_buttons",0)
func run():
	var args:=OS.get_cmdline_user_args()
	bridge=ClassDB.instantiate("BOF3RuntimeNode")
	root.add_child(bridge)
	session=Session.new(bridge)
	if not bridge.call("start_runtime",args[0]):
		quit(1)
		return
	var until:=Time.get_ticks_msec()+40000
	while Time.get_ticks_msec()<until:
		await _hold(1<<3,120)
		await _hold(0,400)
		var snap:PackedInt32Array=bridge.call("online_snapshot")
		if snap[0]==Protocol.Phase.MENU:break
	await _hold(0,800)
	var dir:=OS.get_environment("BOF3_ONLINE_CAPTURE_DIR")
	latest.save_png(dir.path_join("title.png"))
	await _hold(1<<14,120)
	await _hold(0,5000)
	latest.save_png(dir.path_join("offline-choice.png"))
	await _hold(1<<14,120)
	await _hold(0,3000)
	latest.save_png(dir.path_join("native-card-slot.png"))
	await _hold(1<<14,120)
	await _hold(0,500)
	await _hold(1<<14,120)
	await _hold(0,16000)
	latest.save_png(dir.path_join("native-card-loaded.png"))
	var snap:PackedInt32Array=bridge.call("online_snapshot")
	print("M4_CARD_READER_PHASE ",snap[0], " network=",session.id)
	quit(0 if snap[0]==Protocol.Phase.OFFLINE and session.id==0 else 1)
