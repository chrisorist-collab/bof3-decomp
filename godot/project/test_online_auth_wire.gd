extends SceneTree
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
func request(i:int, op:int, name:String, secret:PackedByteArray)->PackedInt32Array:
	# Rate limit is intentionally exercised without bypassing the server.
	await create_timer(0.55).timeout
	P.send(peers[i],P.auth_request(op,name,secret));connections[i].flush()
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
	root.add_child(Server.new())
	var a:=await connect_peer();var b:=await connect_peer()
	var invalid:=await request(a,2,"AB","123456".to_utf8_buffer())
	if invalid[1]!=0: fail("short username")
	invalid=await request(a,2,"ABC","12345".to_utf8_buffer())
	if invalid[1]!=0: fail("short password")
	var ok:=await request(a,2,"ABC","123456".to_utf8_buffer())
	if ok[1]!=1 or ok[2]!=0 or ok[7]!=0: fail("boundary creation")
	var duplicate:=await request(b,2,"abc","123456".to_utf8_buffer())
	if duplicate[1]!=0: fail("duplicate name")
	var wrong:=await request(b,1,"abc","123456 ".to_utf8_buffer())
	if wrong[1]!=0: fail("password spaces")
	var active:=await request(b,1,"abc","123456".to_utf8_buffer())
	if active[1]!=0: fail("duplicate active login")
	P.send(peers[a],PackedInt32Array([P.Message.LEAVE]));connections[a].flush()
	await create_timer(0.7).timeout
	var token:=P.unblob(ok.slice(8)).slice(32,64)
	var login:=await request(b,3,"ABC",token)
	if login[1]!=1: fail("token login")
	print("M4_AUTH_WIRE_OK bounds duplicates active-session password-preservation token DTLS")
	P.send(peers[b],PackedInt32Array([P.Message.LEAVE]));connections[b].flush()
	await create_timer(0.4).timeout
	for h in connections: h.destroy()
	quit(0)
