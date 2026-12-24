extends SceneTree
const Session=preload("res://online_session.gd")
const Protocol=preload("res://online_protocol.gd")
var bridge: Node
var online: Session
var frame: Image
var capture_dir: String
func _initialize(): call_deferred("run")
func poll() -> PackedInt32Array:
	online.update()
	var image: Image=bridge.call("take_video_frame")
	if image: frame=image
	return bridge.call("online_snapshot")
func hold(pad: int, ms: int):
	bridge.call("set_pad_buttons",pad)
	var end:=Time.get_ticks_msec()+ms
	while Time.get_ticks_msec()<end:
		poll();await process_frame
	bridge.call("set_pad_buttons",0)
func wait(phase: int, stage: int, step: int, ms: int, start:=false)->bool:
	var end:=Time.get_ticks_msec()+ms
	while Time.get_ticks_msec()<end:
		var s:=poll()
		if s[0]==phase and (stage<0 or (s[16]==stage and (step<0 or s[18]==step))):
			bridge.call("set_pad_buttons",0);return true
		if start: bridge.call("set_pad_buttons",8 if Time.get_ticks_msec()%800<120 else 0)
		await process_frame
	bridge.call("set_pad_buttons",0);return false
func check(ok: bool, label: String):
	if not ok:
		push_error("M4_FAIL "+label+" "+str(poll().slice(0,20))+" "+online.status)
		quit(1);assert(ok,label)
func key(k: int):
	bridge.call("online_auth_key",k)
	await hold(0,70)
func type(s: String):
	for c in s: await key(c.unicode_at(0))
func capture(label: String):
	await hold(0,200)
	if frame: frame.save_png(capture_dir.path_join(label+".png"))
func run():
	var args:=OS.get_cmdline_user_args()
	var returning:=args[1]=="resume"
	capture_dir=OS.get_environment("BOF3_ONLINE_CAPTURE_DIR")
	bridge=ClassDB.instantiate("BOF3RuntimeNode");root.add_child(bridge);online=Session.new(bridge,args[0])
	check(bridge.call("start_runtime",args[0]),"boot")
	check(await wait(Protocol.Phase.MENU,-1,-1,40000,true),"title")
	await hold(0,600)
	await hold(1<<6,100);await hold(0,120);await hold(8,120)
	check(await wait(Protocol.Phase.AUTH,-1,-1,8000),"auth menu")
	await hold(0,300);await capture("login")
	if not returning: await key(9)
	await key(13)
	await capture("login-popup" if returning else "create")
	var account:=OS.get_environment("BOF3_M4_TEST_ACCOUNT")
	await type(account if not account.is_empty() else "M4Alice")
	await key(13);await type("Test password")
	await capture("masked")
	await key(13)
	if not returning:
		check(await wait(Protocol.Phase.SETUP,1,2,15000),"authenticated selector")
		await hold(0,200)
		await hold(1<<6,100);await hold(0,120)
		await hold(1<<6,100);await hold(0,120)
		await hold(8,100)
		check(await wait(Protocol.Phase.SETUP,2,-1,12000),"name")
		await hold(0,800)
		# Native Start accepts default character name and opens Config.
		await hold(8,120)
		check(await wait(Protocol.Phase.SETUP,3,-1,12000),"config")
		await hold(0,700);await hold(8,120);await hold(0,500)
	var end:=Time.get_ticks_msec()+45000
	while Time.get_ticks_msec()<end and not online.ready: poll();await process_frame
	check(online.ready and online.revision>0,"field with durable save")
	await capture("field")
	var s:=poll();print("M4_NATIVE_FIELD ",s.slice(0,9)," rev=",online.revision," profile=",bridge.call("online_profile").slice(0,7))
	var music_image: PackedByteArray=bridge.call("online_save_image")
	check(music_image.size()==0x12b0,"native save image")
	print("M4_FIELD_BGM area=",s[7]," active=",music_image[0x951])
	if OS.has_environment("BOF3_M4_EXPECT_BGM"):
		check(music_image[0x951]==int(OS.get_environment("BOF3_M4_EXPECT_BGM")),"native active field BGM on login")
	if OS.has_environment("BOF3_M4_EXPECT_AP"):
		var profile:PackedInt32Array=bridge.call("online_profile")
		check(profile.to_byte_array().decode_u16(22)==int(OS.get_environment("BOF3_M4_EXPECT_AP")),"saved AP after fresh login")
		print("M4_RESUMED_AP ",profile.to_byte_array().decode_u16(22))
	if OS.has_environment("BOF3_M4_TEST_SECOND_FIGHT"):
		for attempt in 100:
			await hold([16,32,64,128][attempt%4],340)
			if online.own_fight: break
		check(online.own_fight>0 and poll()[21]==int(OS.get_environment("BOF3_M4_EXPECT_AP")),"next encounter AP")
		print("M4_NEXT_ENCOUNTER_AP ",poll()[21])
	if OS.has_environment("BOF3_M4_EXPECT_HP"):
		var profile:PackedInt32Array=bridge.call("online_profile")
		check(profile.to_byte_array().decode_u16(20)==int(OS.get_environment("BOF3_M4_EXPECT_HP")),"saved HP after fresh login")
		var saved:PackedByteArray=bridge.call("online_save_image")
		check(saved[0x200+0x974]==int(OS.get_environment("BOF3_M4_EXPECT_HERB")),"saved herb count")
		print("M4_RESUMED_HP_ITEM ",profile.to_byte_array().decode_u16(20)," ",saved[0x200+0x974])
	if OS.has_environment("BOF3_M4_TEST_ITEM_MENU") or OS.has_environment("BOF3_M4_TEST_ITEM_USE"):
		await hold(1<<15,140);await hold(0,2200);await capture("field-menu")
		await hold(1<<14,120);await hold(0,1500);await capture("field-item-menu")
		if OS.has_environment("BOF3_M4_TEST_ITEM_USE"):
			var base_revision:=online.revision
			for i in 3:
				await hold(1<<14,120);await hold(0,600);await capture("use-step-"+str(i))
			var limit:=Time.get_ticks_msec()+10000
			while Time.get_ticks_msec()<limit and (online.revision<=base_revision or online.save_pending): poll();await process_frame
			var saved:PackedByteArray=bridge.call("online_save_image")
			check(online.revision>base_revision and saved[0x200+0x974]==1 and saved.decode_u16(0x200+0x90+3*0xa4+20)==22,"item effect and immediate durable save")
			print("M4_ITEM_COMMITTED rev=",online.revision," HP=22 herb=1")
			if OS.has_environment("BOF3_M4_TEST_CRASH"):
				while true: poll();await process_frame
	if not returning:
		await hold(1<<5,650);await hold(0,5400)
		print("M4_NATIVE_MOVED ",poll().slice(0,9)," rev=",online.revision)
		await capture("moved")
	online.request_travel(Protocol.CEDAR_WOODS)
	var travel_end:=Time.get_ticks_msec()+20000
	while Time.get_ticks_msec()<travel_end:
		var travel_state:=poll()
		if online.ready and travel_state[7]==Protocol.CEDAR_WOODS: break
		await process_frame
	check(online.ready and poll()[7]==Protocol.CEDAR_WOODS,"Cedar Woods native travel")
	await capture("cedar")
	print("M5_NATIVE_TRAVEL_OK")
	online.request_quit()
	var qend:=Time.get_ticks_msec()+12000
	while Time.get_ticks_msec()<qend and not online.finish_quit(): poll();await process_frame
	check(online.finish_quit(),"clean quit save receipt")
	online.leave();bridge.call("request_stop");await hold(0,500);quit(0)
