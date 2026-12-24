extends "res://test_m5_visual_capture.gd"
func capture(label:String):
	await hold(0,350)
	if frame:frame.save_png(OS.get_environment("BOF3_ONLINE_CAPTURE_DIR").path_join(label+".png"))
func run():
	var args:=OS.get_cmdline_user_args()
	var edited:=args[1]=="edited"
	bridge=ClassDB.instantiate("BOF3RuntimeNode");root.add_child(bridge);online=Session.new(bridge,args[0])
	if not bridge.call("start_runtime",args[0]):fail("boot");return
	if not await phase(Protocol.Phase.MENU,40000,true):fail("title");return
	await hold(0,600);await hold(1<<6,100);await hold(0,120);await hold(8,120)
	if not await phase(Protocol.Phase.AUTH,8000):fail("auth");return
	await hold(0,300);await key(13);await type("TestbattleA");await key(13);await type("Test password");await key(13)
	var end:=Time.get_ticks_msec()+45000
	while Time.get_ticks_msec()<end and not online.ready:poll();await process_frame
	if not online.ready:fail("ready");return
	await capture("start")
	var initial:=poll()
	if initial[7]!=23 or initial[1]!=11*65536 or initial[2]!=11*65536:fail("source pose");return
	# Source g_FacingOffsets[3] => positive X, zero Y; real directional pad.
	var greatest:=initial[1]
	var heights:Dictionary={}
	bridge.call("set_pad_buttons",32|64)
	end=Time.get_ticks_msec()+2100
	while Time.get_ticks_msec()<end:
		var q:=poll()
		greatest=maxi(greatest,q[1]);heights[q[3]]=true
		if q[7]!=23 or online.own_fight: fail("interrupted walk");return
		await process_frame
	bridge.call("set_pad_buttons",0)
	await capture("after-walk")
	var final:=poll()
	print("M5_TRAVERSE ",args[1]," initial=",initial.slice(0,9)," final=",final.slice(0,9)," greatest_x=",greatest," height_samples=",heights.keys())
	if edited and (greatest>=13*65536 or greatest<=11*65536 or heights.size()<2):fail("edited slope/solid crossing");return
	if not edited and greatest<13*65536:fail("retail baseline did not cross");return
	online.request_quit()
	end=Time.get_ticks_msec()+12000
	while Time.get_ticks_msec()<end and not online.finish_quit():poll();await process_frame
	if not online.finish_quit():fail("save receipt");return
	online.leave();bridge.call("request_stop");await hold(0,250)
	print("M5_TRAVERSE_PASS ",args[1]);quit(0)
