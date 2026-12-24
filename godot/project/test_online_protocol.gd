extends SceneTree
# A transport-only fixture for race and timeout ordering. It does not
# substitute for the two native game processes in test_online.gd.
const Protocol := preload("res://online_protocol.gd")
const Server := preload("res://online_server.gd")
const M := Protocol.Message
const TLS := preload("res://online_tls.gd")
const Card := preload("res://online_card.gd")

var hosts: Array[ENetConnection] = []
var peers: Array[ENetPacketPeer] = []
var queues: Array[Array] = [[], []]
var player_ids := [0, 0]
var visits := [1, 1]
var revisions := [0,0]
var save_seq := [0,0]
var areas := [0,0]

func _initialize() -> void:
	call_deferred("_run")

func _pump() -> void:
	for i in hosts.size():
		for count in 64:
			var event := hosts[i].service(0)
			if event[0] == ENetConnection.EVENT_NONE:
				break
			if event[0] == ENetConnection.EVENT_RECEIVE:
				var packet := Protocol.receive(peers[i], event[3])
				if not packet.is_empty() and packet[0] != M.PING:
					queues[i].append(packet)
		hosts[i].flush()

func _send(i: int, words: Array) -> void:
	Protocol.send(peers[i], PackedInt32Array(words))
	hosts[i].flush()

func _wait(i: int, kind: int, timeout_ms: int) -> PackedInt32Array:
	var end := Time.get_ticks_msec() + timeout_ms
	var heartbeat := 0
	while Time.get_ticks_msec() < end:
		_pump()
		if Time.get_ticks_msec() >= heartbeat:
			for j in peers.size():
				_send(j, [M.PING])
			heartbeat = Time.get_ticks_msec() + 500
		for j in queues[i].size():
			if queues[i][j][0] == kind:
				var packet: PackedInt32Array = queues[i][j]
				queues[i].remove_at(j)
				return packet
		await process_frame
	return PackedInt32Array()

func _fail(reason: String) -> void:
	push_error("PROTOCOL_RACE_FAIL: " + reason)
	for host in hosts:
		host.destroy()
	quit(1)

func _image(i:int)->PackedByteArray:
	var bytes:=PackedByteArray()
	bytes.resize(Card.HEADER+Card.DATA);bytes[0]=83;bytes[1]=67;bytes[2]=19;bytes[3]=1
	var p:=Card.HEADER
	bytes.encode_u16(p+0x24,areas[i]);bytes.encode_u32(p+0x28,(10+i)*65536);bytes.encode_u32(p+0x2c,10*65536)
	for k in 6: bytes[p+Card.LEADER+k]=0 if k in [0,3] else 255
	for k in 8: bytes[p+0x90+k*Card.CHAR_SIZE+5]=k
	var c:=p+0x90
	for k in 3: bytes[c+k]="Ryu".unicode_at(k);bytes[p+Card.SUMMARY+k]="Ryu".unicode_at(k)
	bytes[c+6]=1;bytes[p+Card.SUMMARY+8]=1;bytes.encode_u16(c+0x1c,20);bytes.encode_u16(c+20,20)
	for k in 9: bytes.encode_u16(p+0xcbc+k*2,1<<k)
	bytes.encode_u16(p+0x70,Card.checksum(bytes,p,Card.DATA))
	return bytes

func _submit_save(i:int, fight:=0, round_number:=0, kind:=0)->PackedInt32Array:
	save_seq[i]+=1
	var packet:=PackedInt32Array([M.SAVE_UPDATE,revisions[i],save_seq[i],fight,round_number,kind])
	packet.append_array(Protocol.blob(_image(i),0x12b0))
	Protocol.send(peers[i],packet);hosts[i].flush()
	return packet

func _ack_save(i:int)->bool:
	var ack:=await _wait(i,M.SAVE_ACK,3000)
	if ack.is_empty() or ack[2]!=save_seq[i] or ack[3]!=0 or ack[1]!=revisions[i]+1: return false
	revisions[i]=ack[1];return true

func _ready_pose(i:int)->void:
	_submit_save(i)
	if not await _ack_save(i): _fail("initial or travel save");return
	_send(i, [M.READY, player_ids[i], 0, (10+i)*65536, 10*65536, 0, 3 if i == 0 else 7, 0, visits[i], 0, 0x00757952, 0])


func _join(fight: int, request: int, facing := 7) -> void:
	var packet := [M.JOIN_FIGHT, player_ids[0], fight, request, 11*65536, 10*65536, 0, facing, visits[1]]
	for word in Protocol.PROFILE_WORDS:
		packet.append(0x00757952 if word == 0 else 0 if word == 1 else word)
	_send(1, packet)

func _snapshot(fight: int, revision: int, waiting: int) -> void:
	var words: Array = [M.SNAPSHOT, fight, revision, 1, 1, waiting]
	words.resize(Protocol.SNAPSHOT_WORDS + 2)
	for i in range(6, words.size()):
		words[i] = 0
	words[12] = 0 # enemy zero identity (zero is legal)
	words[13] = 10 # enemy zero HP
	_send(0, words)

func _run() -> void:
	root.add_child(Server.new())
	for i in 2:
		var host := ENetConnection.new()
		if host.create_host(1, 2) != OK or host.dtls_client_setup("BOF3-ONLINE",TLS.client_options())!=OK:
			_fail("client host failed")
			return
		hosts.append(host)
		peers.append(host.connect_to_host(Protocol.ADDRESS, Protocol.port(), 2))
		var end := Time.get_ticks_msec() + 6000
		while peers[i].get_state() != ENetPacketPeer.STATE_CONNECTED and Time.get_ticks_msec() < end:
			_pump()
			await process_frame
		Protocol.send(peers[i],Protocol.auth_request(2,"Fixture"+str(i),"test-password".to_utf8_buffer()));hosts[i].flush()
		var auth:=await _wait(i,M.AUTH_REPLY,5000)
		if auth.is_empty() or auth[1]!=1: _fail("auth");return
		_send(i, [M.HELLO, Protocol.VERSION, Protocol.AREA, Protocol.SPAWN_PROFILE])
		var accept := await _wait(i, M.ACCEPT, 3000)
		if accept.is_empty():
			_fail("accept")
			return
		player_ids[i] = accept[1]
		await _ready_pose(i)
	for i in 2:
		if (await _wait(i, M.JOIN, 3000)).is_empty():
			_fail("initial presence")
			return
	# Model a failed native Cedar spawn by never announcing READY. The server
	# must permit the one fallback to McNeil and rebuild both presences.
	_send(0, [M.TRAVEL, Protocol.CEDAR_WOODS])
	var bad_spawn := await _wait(0, M.WARP, 3000)
	if bad_spawn.is_empty() or bad_spawn[1] != Protocol.CEDAR_WOODS:
		_fail("spawn recovery setup")
		return
	if (await _wait(1, M.LEFT, 3000)).is_empty():
		_fail("departing client did not disappear")
		return
	_send(0, [M.TRAVEL, Protocol.AREA])
	var fallback := await _wait(0, M.WARP, 3000)
	if fallback.is_empty() or fallback[1] != Protocol.AREA:
		_fail("unready Cedar visit could not recover to McNeil")
		return
	visits[0] = fallback[2]
	await _ready_pose(0)
	for i in 2:
		if (await _wait(i, M.JOIN, 3000)).is_empty():
			_fail("fallback did not restore same-area presence")
			return
	print("BOF3_PROTOCOL_BAD_SPAWN_FALLBACK_OK")
	_send(0, [M.ACTIVITY, visits[0], Protocol.Activity.BUSY])
	_send(0, [M.TRAVEL, Protocol.CEDAR_WOODS])
	if (await _wait(0, M.TRAVEL_DENIED, 3000)).is_empty():
		_fail("ordinary busy activity could travel")
		return
	_send(0, [M.ACTIVITY, visits[0], Protocol.Activity.DEBUG])
	print("BOF3_PROTOCOL_BUSY_TRAVEL_DENIED_OK")
	for i in 2:
		_send(i, [M.TRAVEL, Protocol.CEDAR_WOODS])
		var warp := await _wait(i, M.WARP, 3000)
		if warp.is_empty():
			_fail("travel")
			return
		visits[i] = warp[2]
		areas[i]=Protocol.CEDAR_WOODS
		await _ready_pose(i)
	for i in 2:
		if (await _wait(i, M.JOIN, 3000)).is_empty():
			_fail("Cedar presence")
			return
	_send(0, [M.ACTIVITY, visits[0], Protocol.Activity.BATTLE])
	_send(1, [M.ACTIVITY, visits[1], Protocol.Activity.JOIN_PENDING])
	_send(0, [M.OPEN_BATTLE, visits[0]])
	var state := await _wait(0, M.BATTLE_STATE, 3000)
	if state.is_empty() or state[2] <= 0:
		_fail("fight")
		return
	var fight := state[2]
	_join(fight, 1, 3) # wrong facing
	var denied := await _wait(1, M.CLOSE, 3000)
	if denied.is_empty() or denied[2] != Protocol.CloseReason.REJECTED:
		_fail("wrong facing accepted")
		return
	_join(fight, 2)
	_join(fight, 2)
	if (await _wait(0, M.OFFER, 3000)).is_empty():
		_fail("no offer")
		return
	if not (await _wait(0, M.OFFER, 300)).is_empty():
		_fail("duplicate offer")
		return
	_snapshot(fight, 1, 1)
	if (await _wait(1, M.SNAPSHOT, 3000)).is_empty():
		_fail("no snapshot")
		return
	_send(1, [M.ACK, fight, 0]) # stale acknowledgement
	if not (await _wait(1, M.COMMIT, 300)).is_empty():
		_fail("stale ack committed")
		return
	var timed_out := await _wait(1, M.CLOSE, Protocol.SYNC_TIMEOUT_MS + 3000)
	if timed_out.is_empty() or timed_out[2] != Protocol.CloseReason.TIMEOUT:
		_fail("missing ack did not time out")
		return
	var released := await _wait(0, M.CLOSE, 3000)
	if released.is_empty() or released[2] != Protocol.CloseReason.TIMEOUT:
		_fail("starter reservation not released")
		return
	print("BOF3_PROTOCOL_DUPLICATE_STALE_TIMEOUT_OK")
	_join(fight, 3)
	if (await _wait(0, M.OFFER, 3000)).is_empty():
		_fail("cannot reserve after sync timeout")
		return
	_send(1, [M.TRAVEL, Protocol.AREA])
	if (await _wait(1, M.TRAVEL_DENIED, 3000)).is_empty():
		_fail("pending join allowed warp")
		return
	_send(1, [M.CLOSE, fight, Protocol.CloseReason.CANCELLED])
	for i in 2:
		var cancelled := await _wait(i, M.CLOSE, 3000)
		if cancelled.is_empty() or cancelled[2] != Protocol.CloseReason.CANCELLED:
			_fail("cancelled reservation did not close both sides")
			return
	_send(1, [M.ACK, fight, 1])
	if not (await _wait(1, M.COMMIT, 300)).is_empty():
		_fail("late acknowledgement committed a cancelled reservation")
		return
	print("BOF3_PROTOCOL_PENDING_TRAVEL_CANCEL_OK")
	_join(fight, 4)
	if (await _wait(0, M.OFFER, 3000)).is_empty():
		_fail("cannot reserve again")
		return
	_snapshot(fight, 2, 1)
	if (await _wait(1, M.SNAPSHOT, 3000)).is_empty():
		_fail("snapshot two")
		return
	var checkpoint: Array = [M.BATTLE_CHECKPOINT, fight, 2, Protocol.CEDAR_WOODS]
	checkpoint.resize(Protocol.CHECKPOINT_WORDS + 2)
	for i in range(4, checkpoint.size()):
		checkpoint[i] = 0
	_send(0, checkpoint)
	if (await _wait(1, M.BATTLE_CHECKPOINT, 3000)).is_empty():
		_fail("missing checkpoint")
		return
	_send(1, [M.ACK, fight, 2])
	for i in 2:
		if (await _wait(i, M.COMMIT, 3000)).is_empty():
			_fail("ack did not commit")
			return
	_send(0, [M.ROUND_OPEN, fight, 1, 3])
	for i in 2:
		if (await _wait(i, M.ROUND_OPEN, 3000)).is_empty():
			_fail("private round did not open on both clients")
			return
	_send(1, [M.ROUND_CHOICE, fight, 1, 4, 1, 1, 0, 0, 0, 0, 0])
	_send(1, [M.ROUND_CHOICE, fight, 1, 2, 1, 0, 0, 0, 0, 0, 0])
	_send(0, [M.BATTLE_TRACE, fight, 1, 0, 3])
	if not (await _wait(1, M.BATTLE_TRACE, 300)).is_empty():
		_fail("host input was relayed before both commands locked")
		return
	if not (await _wait(0, M.ROUND_RESOLVE, 400)).is_empty() or not (await _wait(0, M.ROUND_CHOICE, 300)).is_empty():
		_fail("guest choice was visible before the host locked")
		return
	if not (await _wait(1, M.ROUND_TIMER, 250)).is_empty():
		_fail("guest-first submission started a timer")
		return
	_send(0, [M.ROUND_CHOICE, fight, 1, 1, 3, 0, 0, 0, 0, 0, 0])
	for i in 2:
		var resolved := await _wait(i, M.ROUND_RESOLVE, 3000)
		if resolved.is_empty() or resolved[3] != 0 or resolved[4] != 1 or resolved[4 + Protocol.CHOICE_WORDS] != 4:
			_fail("both choices did not resolve together or a duplicate overwrote the guest")
			return
	_send(0, [M.BATTLE_TRACE, fight, 1, 0, 3])
	if (await _wait(1, M.BATTLE_TRACE, 3000)).is_empty():
		_fail("missing authoritative native frame after resolution")
		return
	var replay:=_submit_save(0,fight,1,1)
	_submit_save(1,fight,1,1)
	for i in 2:
		if not await _ack_save(i): _fail("round durable transaction");return
	# Dropped acknowledgement/retry: identical sequence must retain revision.
	Protocol.send(peers[0],replay);hosts[0].flush()
	var retry:=await _wait(0,M.SAVE_ACK,3000)
	if retry.is_empty() or retry[1]!=revisions[0] or retry[3]!=0: _fail("duplicate save");return
	print("M4_PROTOCOL_ROUND_COMMIT_RETRY_OK")
	_send(0, [M.ROUND_OPEN, fight, 2, 3])
	for i in 2:
		if (await _wait(i, M.ROUND_OPEN, 3000)).is_empty():
			_fail("second private round did not open")
			return
	_send(1, [M.ROUND_CHOICE, fight, 1, 1, 3, 0, 0, 0, 0, 0, 0]) # stale submission
	var started := Time.get_ticks_msec()
	_send(0, [M.ROUND_CHOICE, fight, 2, 4, 0, 1, 0, 0, 0, 0, 0])
	var clock := await _wait(1, M.ROUND_TIMER, 3000)
	if clock.is_empty() or clock[3] != Protocol.GUEST_COMMAND_MS:
		_fail("host lock did not start the ten-second timer")
		return
	if not (await _wait(1, M.ROUND_RESOLVE, 700)).is_empty() or not (await _wait(1, M.ROUND_CHOICE, 300)).is_empty():
		_fail("host choice was visible before guest deadline")
		return
	for i in 2:
		var forced := await _wait(i, M.ROUND_RESOLVE, Protocol.GUEST_COMMAND_MS + 1000)
		if forced.is_empty() or forced[2] != 2 or forced[3] != 1 or forced[4] != 4 or forced[4 + Protocol.CHOICE_WORDS] != 2:
			_fail("timeout did not resolve with guest Defend")
			return
	if Time.get_ticks_msec() - started < Protocol.GUEST_COMMAND_MS - 150:
		_fail("guest was forced to Defend before the deadline")
		return
	_send(1, [M.ROUND_CHOICE, fight, 2, 1, 3, 0, 0, 0, 0, 0, 0])
	if not (await _wait(0, M.ROUND_RESOLVE, 300)).is_empty():
		_fail("late guest choice resolved the round twice")
		return
	print("BOF3_PROTOCOL_PRIVATE_ROUND_TIMEOUT_OK")
	_send(1, [M.TRAVEL, Protocol.AREA])
	if (await _wait(1, M.TRAVEL_DENIED, 3000)).is_empty():
		_fail("battle travel not denied")
		return
	_send(0, [M.CLOSE, fight, Protocol.CloseReason.VICTORY])
	var done := await _wait(1, M.CLOSE, 3000)
	if done.is_empty() or done[2] != Protocol.CloseReason.VICTORY:
		_fail("shared outcome")
		return
	print("BOF3_PROTOCOL_PRIVATE_TRAVEL_OUTCOME_OK")
	var final_saves := [_submit_save(0, fight, 2, 2), _submit_save(1, fight, 2, 2)]
	for i in 2:
		if not await _ack_save(i): _fail("final durable transaction");return
	for i in 2:
		Protocol.send(peers[i], final_saves[i])
		hosts[i].flush()
		var final_retry := await _wait(i, M.SAVE_ACK, 3000)
		if final_retry.is_empty() or final_retry[1] != revisions[i] or final_retry[3] != 0:
			_fail("retrying the final save changed the account revision")
			return
	print("M4_PROTOCOL_FINAL_COMMIT_OK")
	_join(fight, 5)
	var late := await _wait(1, M.CLOSE, 3000)
	if late.is_empty() or late[2] != Protocol.CloseReason.ENDED:
		_fail("ended battle accepted late join")
		return
	print("BOF3_PROTOCOL_LATE_JOIN_OK")
	for i in 2:
		_send(i, [M.LEAVE])
	for host in hosts:
		host.destroy()
	quit(0)
