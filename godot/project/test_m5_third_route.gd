extends "res://test_m5_visual_capture.gd"
## Real controller-driven field links. No debug travel or injected destination.
func await_area(area:int,limit:int)->bool:
	var end:=Time.get_ticks_msec()+limit
	while Time.get_ticks_msec()<end:
		var snap:=poll()
		if online.ready and online.initial_saved and online.area==area and snap[7]==area:return true
		await process_frame
	return false
func walk_until_area(pad:int,area:int,ms:int)->bool:
	bridge.call("set_pad_buttons",pad)
	var end:=Time.get_ticks_msec()+ms
	while Time.get_ticks_msec()<end:
		var snap:=poll()
		if snap[7]==area:
			bridge.call("set_pad_buttons",0)
			return await await_area(area,20000)
		await process_frame
	bridge.call("set_pad_buttons",0)
	return await await_area(area,30000)
func snapfile(label:String):
	await hold(0,600)
	if frame: frame.save_png(OS.get_environment("BOF3_ONLINE_CAPTURE_DIR").path_join(label+".png"))
func run():
	var args:=OS.get_cmdline_user_args()
	var who:=args[1]
	bridge=ClassDB.instantiate("BOF3RuntimeNode");root.add_child(bridge);online=Session.new(bridge,args[0])
	if not bridge.call("start_runtime",args[0]):fail("boot");return
	if not await phase(Protocol.Phase.MENU,40000,true):fail("title");return
	await hold(0,600);await hold(1<<6,100);await hold(0,120);await hold(8,120)
	if not await phase(Protocol.Phase.AUTH,8000):fail("auth");return
	await hold(0,300);await key(13);await type("Testbattle"+who);await key(13);await type("Test password");await key(13)
	if not await await_area(22,45000):fail("source ready");return
	print("M5_ROUTE_START ",who," ",poll().slice(0,9)," visit=",online.visit)
	await snapfile("before-link")
	if who=="B": await hold(0,2400)
	if not await walk_until_area(64|128,23,6000):fail("native entry 22->23");return
	print("M5_ROUTE_INBOUND ",who," ",poll().slice(0,9)," visit=",online.visit," revision=",online.revision)
	await snapfile("arrival")
	var end:=Time.get_ticks_msec()+25000
	while Time.get_ticks_msec()<end and online.remote_id==0:poll();await process_frame
	if online.remote_id==0:fail("peer reunion");return
	print("M5_ROUTE_REUNION ",who," ",poll().slice(0,9)," remote=",online.remote_id)
	await hold(64|128,500 if who=="A" else 850)
	await hold(0,800)
	print("M5_ROUTE_MOVED ",who," ",poll().slice(0,9)," peer=",online.remote_id)
	await snapfile("paired")
	if who=="B": await hold(0,2200)
	if not await walk_until_area(16|32,22,7500):fail("native return 23->22");return
	print("M5_ROUTE_RETURN ",who," ",poll().slice(0,9)," visit=",online.visit," revision=",online.revision)
	await snapfile("return")
	end=Time.get_ticks_msec()+20000
	while Time.get_ticks_msec()<end and online.remote_id==0:poll();await process_frame
	if online.remote_id==0:fail("return reunion");return
	await snapfile("return-paired")
	online.request_quit()
	end=Time.get_ticks_msec()+12000
	while Time.get_ticks_msec()<end and not online.finish_quit():poll();await process_frame
	if not online.finish_quit():fail("save receipt");return
	online.leave();bridge.call("request_stop");await hold(0,250)
	print("M5_NATIVE_ROUTE_PASS ",who)
	quit(0)
