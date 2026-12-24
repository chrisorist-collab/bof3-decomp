extends SceneTree
const World:=preload("res://online_world.gd")
var world_digest:=World.RETAIL
const P=preload("res://online_protocol.gd")
const Server=preload("res://online_server.gd")
const TLS=preload("res://online_tls.gd")
var connections: Array[ENetConnection]=[]
var peers: Array[ENetPacketPeer]=[]
func _initialize(): call_deferred("run")
func fail(msg:String):
	push_error("M4_WIRE_FAIL "+msg);quit(1);assert(false,msg)
func connect_peer()->int:
	var h:=ENetConnection.new()
	if h.create_host(1,2)!=OK or h.dtls_client_setup("BOF3-ONLINE",TLS.client_options())!=OK: fail("DTLS host")
	var peer:=h.connect_to_host(P.ADDRESS,P.port(),2)
	connections.append(h);peers.append(peer)
	var end:=Time.get_ticks_msec()+6000
	while Time.get_ticks_msec()<end:
		var e:=h.service(0)
		if e[0]==ENetConnection.EVENT_CONNECT: return peers.size()-1
		await process_frame
	fail("DTLS connection");return -1
func request(i:int, op:int, name:String, secret:PackedByteArray,digest:String=World.RETAIL)->PackedInt32Array:
	# Rate limit is intentionally exercised without bypassing the server.
	await create_timer(0.55).timeout
	P.send(peers[i],P.auth_request(op,name,secret,digest));connections[i].flush()
	var end:=Time.get_ticks_msec()+6000
	while Time.get_ticks_msec()<end:
		for j in peers.size():
			var event:=connections[j].service(0)
			if event[0]==ENetConnection.EVENT_RECEIVE:
				var packet:=P.receive(peers[j],event[3])
				if j==i and not packet.is_empty() and packet[0]==P.Message.AUTH_REPLY: return packet
			P.send(peers[j],PackedInt32Array([P.Message.PING]));connections[j].flush()
		await process_frame
	fail("response timeout");return PackedInt32Array()
func run():
	var world:=World.resolve(OS.get_environment("BOF3_ONLINE_MEDIA"))
	if not world.ok or world.digest==World.RETAIL: fail("fixture world");return
	world_digest=world.digest
	root.add_child(Server.new())
	var a:=await connect_peer()
	var refusal:=await request(a,2,"MismatchUser","123456".to_utf8_buffer())
	var error:=P.unblob(refusal.slice(8)).slice(64,64+refusal[6]).get_string_from_ascii()
	if refusal[1]!=0 or not error.contains("manifest mismatch"): fail("retail rejected");return
	var id:="mismatchuser".sha256_text()
	if DirAccess.dir_exists_absolute(OS.get_environment("BOF3_ONLINE_ACCOUNT_DIR").path_join(id)): fail("mismatch created account");return
	refusal=await request(a,2,"MismatchUser","123456".to_utf8_buffer(),"a".repeat(64))
	if refusal[1]!=0: fail("different map accepted");return
	var ok:=await request(a,2,"MismatchUser","123456".to_utf8_buffer(),world_digest)
	if ok[1]!=1: fail("matching manifest rejected");return
	print("M5_WORLD_WIRE_OK mismatch rejected before account creation; matching admitted")
	P.send(peers[a],PackedInt32Array([P.Message.LEAVE]));connections[a].flush()
	await create_timer(0.3).timeout
	for h in connections: h.destroy()
	quit(0)