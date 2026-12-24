extends "res://test_m5_third_route.gd"
func run():
	var args:=OS.get_cmdline_user_args()
	var who:=args[1]
	bridge=ClassDB.instantiate("BOF3RuntimeNode");root.add_child(bridge);online=Session.new(bridge,args[0])
	if not bridge.call("start_runtime",args[0]):fail("boot");return
	if not await phase(Protocol.Phase.MENU,40000,true):fail("title");return
	await hold(0,600);await hold(1<<6,100);await hold(0,120);await hold(8,120)
	if not await phase(Protocol.Phase.AUTH,8000):fail("auth");return
	await hold(0,300);await key(13);await type("Testbattle"+who);await key(13);await type("Test password");await key(13)
	if not await await_area(23,65000):fail("private target");return
	var q:=poll()
	print("M5_PRIVATE_MOUNT ",who," ",q.slice(0,9)," visit=",online.visit," revision=",online.revision)
	if q[1]<7*65536 or q[1]>15*65536 or q[2]<7*65536 or q[2]>15*65536:fail("source anchor");return
	var end:=Time.get_ticks_msec()+22000
	while Time.get_ticks_msec()<end and online.remote_id==0:poll();await process_frame
	if online.remote_id==0:fail("peer reunion");return
	await snapfile("private-mount")
	if poll()[6]==0:fail("remote not rendered");return
	await hold(0,2500)
	online.request_quit()
	end=Time.get_ticks_msec()+12000
	while Time.get_ticks_msec()<end and not online.finish_quit():poll();await process_frame
	if not online.finish_quit():fail("save receipt");return
	online.leave();bridge.call("request_stop");await hold(0,250)
	print("M5_PRIVATE_MOUNT_PASS ",who);quit(0)
