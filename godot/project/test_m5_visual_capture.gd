extends SceneTree
const Feed:=preload("res://editor_preview_feed.gd")
const Session=preload("res://online_session.gd")
const Protocol=preload("res://online_protocol.gd")
var bridge:Node
var online:Session
var frame:Image
var feed:=Feed.new()
func _initialize(): call_deferred("run")
func poll()->PackedInt32Array:
	online.update()
	var image:Image=bridge.call("take_video_frame")
	var snap:PackedInt32Array=bridge.call("online_snapshot")
	if image:
		frame=image
		feed.publish(frame,online.ready,snap)
	return snap
func hold(pad:int,ms:int):
	bridge.call("set_pad_buttons",pad)
	var end:=Time.get_ticks_msec()+ms
	while Time.get_ticks_msec()<end:
		poll();await process_frame
	bridge.call("set_pad_buttons",0)
func phase(wanted:int,ms:int,start:=false)->bool:
	var end:=Time.get_ticks_msec()+ms
	while Time.get_ticks_msec()<end:
		if poll()[0]==wanted:
			bridge.call("set_pad_buttons",0)
			return true
		if start:bridge.call("set_pad_buttons",8 if Time.get_ticks_msec()%800<120 else 0)
		await process_frame
	bridge.call("set_pad_buttons",0)
	return false
func key(k:int):
	bridge.call("online_auth_key",k)
	await hold(0,70)
func type(s:String):
	for c in s: await key(c.unicode_at(0))
func fail(reason:String):
	printerr("M5_VISUAL_FAIL ",reason," state=",poll().slice(0,9)," status=",online.status)
	online.leave()
	bridge.call("request_stop");quit(1)
func run():
	var args:=OS.get_cmdline_user_args()
	var expected_area:=int(args[1])
	var expected_x:=int(args[2])*65536
	var expected_y:=int(args[3])*65536
	var capture:=OS.get_environment("BOF3_ONLINE_CAPTURE_DIR")
	bridge=ClassDB.instantiate("BOF3RuntimeNode");root.add_child(bridge)
	online=Session.new(bridge,args[0])
	if not bridge.call("start_runtime",args[0]): fail("boot");return
	if not await phase(Protocol.Phase.MENU,40000,true): fail("title");return
	await hold(0,600);await hold(1<<6,100);await hold(0,120);await hold(8,120)
	if not await phase(Protocol.Phase.AUTH,8000): fail("auth");return
	await hold(0,300);await key(13)
	await type(OS.get_environment("BOF3_M4_TEST_ACCOUNT"))
	await key(13);await type("Test password");await key(13)
	var end:=Time.get_ticks_msec()+45000
	while Time.get_ticks_msec()<end and not online.ready: poll();await process_frame
	if not online.ready: fail("ready");return
	await hold(0,1000)
	var state:=poll()
	if state[7]!=expected_area or state[1]!=expected_x or state[2]!=expected_y:
		fail("matched camera anchor not reached");return
	print("M5_VISUAL_ANCHOR ",state.slice(0,9))
	for i in 6:
		await hold(0,200)
		if frame==null or frame.save_png(capture.path_join("native-%02d.png"%i))!=OK:
			fail("save native screenshot");return
	online.request_quit()
	end=Time.get_ticks_msec()+12000
	while Time.get_ticks_msec()<end and not online.finish_quit(): poll();await process_frame
	if not online.finish_quit(): fail("save receipt");return
	online.leave();bridge.call("request_stop");await hold(0,250)
	print("M5_VISUAL_CAPTURE_OK")
	quit(0)
