extends RefCounted

const Protocol := preload("res://online_protocol.gd")
const Message := Protocol.Message
const Phase := Protocol.Phase
const Command := Protocol.Command
const TLS:=preload("res://online_tls.gd")
const Recent:=preload("res://online_recent.gd")
const Card:=preload("res://online_card.gd")
const World:=preload("res://online_world.gd")
var media_path:=""
var world_preparing:=false
var blank_start_available:=false
var blank_start_id:=-1
var custom_area_installed:=false
var playtest_travel_started:=false

class TimedPose:
	var time: int
	var pose: PackedInt32Array

	func _init(arrival: int, values: PackedInt32Array) -> void:
		time = arrival
		pose = values

var bridge: Node
var recents: Recent
var auth_serial:=0
var auth_packet:=PackedInt32Array()
var authenticated:=false
var hello_sent:=false
var identity_account:=""
var revision:=0
var initial_saved:=false
var save_counter:=0
var save_pending:=false
var pending_save:=PackedInt32Array()
var pending_image:=PackedByteArray()
var pending_digest:=""
var last_save_digest:=""
var last_save_image:=PackedByteArray()
var next_save_position:=0
var save_retry_at:=0
var save_failed:=false
var quit_requested:=false
var quit_target_sequence:=0
var persistence_fight:=0
var native_save_sequence:=0
var native_save_kind:=0
var last_native_sequence:=0
var status := ""
var host: ENetConnection
var server: ENetPacketPeer
var id := 0
var remote_id := 0
var remote_identity := PackedInt32Array()
var sequence := 0
var remote_sequence := -1
var samples: Array[TimedPose] = []
var next_heartbeat := 0
var next_pose := 0
var last_seen := 0
var deadline := 0
var status_until := 0
var ready := false
var waiting_for_menu := false
var slot := 0
var area := Protocol.AREA
var visit := 1
var activity := -1
var remote_visit := 0
var remote_activity := Protocol.Activity.FREE
var remote_fight := 0
var own_fight := 0
var requested_open := false
var pending_fight := 0
var joined_fight := false
var snapshot_sent := PackedInt32Array()
var battle_snapshot := PackedInt32Array()
var next_battle_snapshot := 0
var command_round := 0
var round_open_sent := 0
var choice_sent := 0
var local_command_round := 0
var local_command_phase := Protocol.RoundPhase.IDLE
var command_deadline := 0
var forced_defend := false
var join_request := 0
var join_cancel := 0
var travel_pending := false
var script_travel_pending := false
var warp_waiting_native := false
var native_visit_pending := false
var recovering := false
var fallback_loading := false
var shared_fight := false
var checkpoint_sent := 0
var rt_intent_sent := 0
var rt_journal_epoch := 0
var rt_journal_tick := 0
var rt_intent_queue: Array[PackedInt32Array] = []
var rt_preparing := false
var checkpoint_ack := 0
var reconstructing := false
var trace_sent := 0
var trace_received := 0
var trace_consumed := 0
var trace_buffer := PackedInt32Array()
var closing_replica := false
var terminal_reason := 0
var terminal_deadline := 0
var native_results := false
var rejected_offer := false


func _init(runtime: Node,media:String="") -> void:
	bridge = runtime
	media_path=media


func update() -> void:
	var now := Time.get_ticks_msec()
	var snapshot: PackedInt32Array = bridge.call("online_snapshot")
	var phase := snapshot[0]
	if phase==Phase.AUTH:
		if world_preparing:
			var prepared:int=bridge.call("online_world_status")
			if prepared!=0:
				world_preparing=false
				if prepared<0:
					auth_packet.clear()
					bridge.call("online_auth_result",-1,"Native custom map source validation failed.",PackedByteArray())
				elif host==null: _connect_to_server(now)
				elif server.get_state()==ENetPacketPeer.STATE_CONNECTED: Protocol.send(server,auth_packet);auth_packet.clear()
		if recents==null or (recents.key.is_empty() and not TLS.identity().is_empty()): recents=Recent.new(bridge)
		_poll_auth(now)
	if waiting_for_menu:
		if phase in [Phase.MENU, Phase.SETUP, Phase.AUTH]:
			waiting_for_menu = false
			status_until = now + 5000
		else:
			return
	if host == null:
		if now >= status_until or phase == Phase.OFFLINE:
			status = ""
		return

	for count in 64:
		var event := host.service(0)
		match event[0]:
			ENetConnection.EVENT_NONE:
				break
			ENetConnection.EVENT_CONNECT:
				if not auth_packet.is_empty() and not world_preparing: Protocol.send(server,auth_packet);auth_packet.clear()
			ENetConnection.EVENT_RECEIVE:
				var packet := Protocol.receive(server, event[3])
				if not packet.is_empty():
					last_seen = now
					_receive(packet, now)
			ENetConnection.EVENT_DISCONNECT, ENetConnection.EVENT_ERROR:
				_fail("Disconnected from the local ONLINE server." if id else "Local ONLINE server unavailable.")
		if host == null:
			return

	if phase in [Phase.MENU,Phase.RETURNING,Phase.OFFLINE]:
		if authenticated and id:
			_save_field(now,true)
			if save_pending: host.flush();return
		leave();return
	if phase==Phase.CONNECTING and authenticated and not hello_sent:
		hello_sent=true
		deadline=now+Protocol.LOAD_MS
		Protocol.send(server,PackedInt32Array([Message.HELLO,Protocol.VERSION,Protocol.AREA,Protocol.SPAWN_PROFILE]))
	if phase in [Phase.AUTH,Phase.SETUP] and not hello_sent:
		if now-last_seen>=Protocol.TIMEOUT_MS:
			_fail("Local ONLINE server unavailable.");return
		if now>=next_heartbeat:
			Protocol.send(server,PackedInt32Array([Message.PING]));next_heartbeat=now+Protocol.HEARTBEAT_MS
		host.flush();return
	# The snapshot predates packet processing. On the recovery WARP it still
	# reports the failed Cedar load until the queued native command runs.
	if fallback_loading and phase != Phase.SPAWN_FAILED:
		fallback_loading = false
	if phase == Phase.SPAWN_FAILED:
		if area != Protocol.AREA and not recovering:
			recovering = true
			deadline = now + Protocol.LOAD_MS
			request_travel(Protocol.AREA)
			status = "No safe spawn in the selected area. Returning to McNeil."
		elif (travel_pending or fallback_loading) and now < deadline and now - last_seen < Protocol.TIMEOUT_MS:
			# Wait for the accepted fallback to reach the native scheduler.
			pass
		else:
			_fail("Could not find a safe spawn in McNeil.")
		if host != null:
			if now >= next_heartbeat and server.get_state() == ENetPacketPeer.STATE_CONNECTED:
				Protocol.send(server, PackedInt32Array([Message.PING]))
				next_heartbeat = now + Protocol.HEARTBEAT_MS
			host.flush()
		return
	if phase == Phase.RETURNING or phase == Phase.OFFLINE:
		leave()
		return
	if (not ready and now >= deadline and not (Protocol.playtest_enabled() and snapshot[8]==Protocol.Activity.SCRIPT and revision>0)) or now - last_seen >= Protocol.TIMEOUT_MS:
		if id == 0:
			_fail("No response from the local ONLINE server.")
		elif phase == Phase.LOADING and now >= deadline:
			_fail("Timed out entering McNeil.")
		else:
			_fail("Lost contact with the local ONLINE server.")
		return
	if now >= next_heartbeat and server.get_state() == ENetPacketPeer.STATE_CONNECTED:
		Protocol.send(server, PackedInt32Array([Message.PING]))
		next_heartbeat = now + Protocol.HEARTBEAT_MS
	# A WARP acknowledgement changes the server visit before the native worker
	# consumes the command. Do not interpret its old area as a new native visit.
	if warp_waiting_native and phase==Phase.IN_FIELD and snapshot[7]==area:
		warp_waiting_native=false
	if id and phase == Phase.IN_FIELD and not travel_pending and not warp_waiting_native:
		if snapshot[7] != area:
			# An in-flight field save belongs to the departing visit. Finish
			# it before changing server area, or every retry will be rejected.
			if save_pending:
				_save_field(now)
			elif (ready or (Protocol.playtest_enabled() and revision>0 and snapshot[8]==Protocol.Activity.SCRIPT)) and not native_visit_pending:
				native_visit_pending = true
				_clear_remote()
				Protocol.send(server, PackedInt32Array([Message.AREA_VISIT, visit, snapshot[7]]))
		elif not native_visit_pending:
			if not ready and Protocol.playtest_enabled() and snapshot[8]==Protocol.Activity.SCRIPT and revision>0 and activity!=Protocol.Activity.SCRIPT:
				activity=Protocol.Activity.SCRIPT
				Protocol.send(server,PackedInt32Array([Message.ACTIVITY,visit,activity]))
			_save_field(now)
			if initial_saved:
				_send_local_pose(snapshot.slice(1, 6), now)
				if not playtest_travel_started and Protocol.playtest_enabled() and OS.get_environment("BOF3_ONLINE_PLAYTEST")=="1" and (not OS.get_environment("BOF3_ONLINE_MODS").is_empty() or not OS.get_environment("BOF3_ONLINE_ORDER_FILE").is_empty()):
					playtest_travel_started=true
					var target:=OS.get_environment("BOF3_ONLINE_PLAYTEST_AREA")
					if target.is_valid_int() and (int(target) in debug_destinations() or int(target)==23) and int(target)!=area:
						request_travel(int(target))
			_update_battle(snapshot, now)
			_draw_remote(now)
	host.flush()


func _connect_to_server(now: int) -> void:
	status = "Connecting to local ONLINE serverÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¦"
	host = ENetConnection.new()
	if host.create_host(1, 2) != OK:
		host = null
		_fail("Could not open an ONLINE connection.")
		return
	var tls:=TLS.client_options()
	if not tls or host.dtls_client_setup("BOF3-ONLINE",tls)!=OK:
		_fail("Trusted server certificate unavailable.");return
	server = host.connect_to_host(Protocol.ADDRESS, Protocol.port(), 2)
	if server == null:
		_fail("Could not connect to the local ONLINE server.")
		return
	deadline = now + Protocol.TIMEOUT_MS
	last_seen = now
	next_heartbeat = now + Protocol.HEARTBEAT_MS


func _receive(packet: PackedInt32Array, now: int) -> void:
	match packet[0]:
		Message.AUTH_REPLY: _auth_reply(packet,now)
		Message.SAVE_ACK:
			if save_pending and packet[2]==save_counter:
				if packet[3]==0:
					revision=packet[1];save_pending=false;save_failed=false;initial_saved=true
					last_save_image=pending_image;last_save_digest=pending_digest;next_save_position=now+5000
					bridge.call("online_save_ack",native_save_sequence)
					last_native_sequence=native_save_sequence
					if native_save_kind==2: persistence_fight=0
				else:
					save_failed=true
					status="Save failed. Retrying (Enter to retry now)."
		Message.ACCEPT:
			if id == 0 and packet[1] > 0 and packet[2] >= 0 and packet[2] < Protocol.SLOTS:
				id = packet[1]
				slot = packet[2]
				deadline = now + Protocol.LOAD_MS
				status = "Entering %s..." % Protocol.AREAS.get(area,"saved area")
				bridge.call("online_command", Command.ACCEPT, slot)
		Message.REJECT:
			match packet[1]:
				Protocol.Rejection.VERSION:
					_fail("The ONLINE server uses a different game or protocol version.")
				Protocol.Rejection.FULL:
					_fail("The McNeil room is full.")
				Protocol.Rejection.LOAD_TIMEOUT:
					_fail("Timed out entering McNeil.")
				_:
					_fail("The local ONLINE server refused the connection.")
		Message.JOIN:
			if ready and packet[1] > 0 and packet[1] != id and remote_id == 0:
				remote_id = packet[1]
				remote_visit = packet[8]
				remote_identity = packet.slice(9,12)
				_record_pose(packet, now)
		Message.POSE:
			if remote_id > 0 and packet[1] == remote_id and packet[8] == remote_visit:
				_record_pose(packet, now)
		Message.LEFT:
			if packet[1] == remote_id:
				_expire_remote_question(now)
				_clear_remote()
		Message.ACTIVITY:
			if packet[1] == remote_id:
				remote_activity = packet[2]
		Message.WARP:
			warp_waiting_native=true
			initial_saved=false
			travel_pending = false
			ready = false
			activity = -1
			area = packet[1]
			fallback_loading = recovering and area == Protocol.AREA
			visit = packet[2]
			deadline = now + Protocol.LOAD_MS
			_clear_remote()
			if script_travel_pending:
				script_travel_pending=false
				last_native_sequence=maxi(last_native_sequence,bridge.call("online_save_sequence"))
				bridge.call("online_script_travel",area,last_save_image.slice(0x200))
			else:
				bridge.call("online_command", Command.TRAVEL, area)
			status = "No safe spawn in the selected area. Returning to McNeil." if fallback_loading else "Entering %sÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¦" % Protocol.AREAS.get(area,"Mount Glaus" if area==23 else "saved area")
		Message.AREA_VISIT:
			if native_visit_pending and packet[1] == visit + 1:
				native_visit_pending = false
				initial_saved=false
				ready = false
				activity = -1
				visit = packet[1]
				area = packet[2]
				deadline = now + Protocol.LOAD_MS
		Message.TRAVEL_DENIED:
			script_travel_pending=false
			travel_pending = false
			status = "Area change unavailable."
			status_until = now + 3000
		Message.BATTLE_STATE:
			if packet[1] == id:
				own_fight = packet[2]
			elif packet[1] == remote_id:
				if packet[2] == 0:
					_expire_remote_question(now)
				remote_fight = packet[2] if packet[3] else 0
		Message.OFFER:
			if packet[1] == own_fight:
				rejected_offer = false
				checkpoint_sent = 0
				trace_sent = 0
				_reset_command_round()
				bridge.call("online_guest_offer", packet[1], packet.slice(2))
		Message.SNAPSHOT:
			if packet[1] == pending_fight:
				battle_snapshot = packet.slice(2)
		Message.BATTLE_CHECKPOINT:
			if packet[1] == pending_fight and not reconstructing:
				reconstructing = true
				rt_preparing = packet[4] == 1
				closing_replica = false
				checkpoint_ack = 0
				trace_received = 0
				trace_consumed = 0
				trace_buffer.clear()
				bridge.call("online_replay_start", packet.slice(2))
				status = "Preparing the battleÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¦"
			elif packet[1] == pending_fight and rt_preparing and joined_fight and packet[4] == 2:
				rt_preparing = false
				bridge.call("online_replay_start",packet.slice(2))
				status = ""
		Message.BATTLE_TRACE:
			if packet[1] == pending_fight and joined_fight and packet[2] == trace_received + 1:
				var last := trace_received + int((packet.size() - 3) / Protocol.TRACE_WORDS)
				if last - trace_consumed > Protocol.TRACE_LIMIT:
					_end_replica(Protocol.CloseReason.TIMEOUT)
				else:
					trace_received = last
					trace_buffer.append_array(packet.slice(3))
		Message.RT_INTENT:
			if packet[1] == own_fight and shared_fight:
				rt_intent_queue.append(packet.slice(2))
		Message.COMMIT:
			if packet[1] == own_fight or packet[1] == pending_fight:
				persistence_fight=packet[1]
				bridge.call("online_command", Command.JOIN_COMMIT, packet[1])
				if packet[1] == pending_fight:
					joined_fight = true
					status = ""
				else:
					shared_fight = true
		Message.ROUND_OPEN:
			if _shared_battle_is(packet[1]):
				command_round = packet[2]
				command_deadline = 0
				forced_defend = false
		Message.ROUND_TIMER:
			if _shared_battle_is(packet[1]) and packet[2] == command_round:
				command_deadline = now + packet[3]
		Message.ROUND_RESOLVE:
			if _shared_battle_is(packet[1]) and packet[2] == command_round:
				command_deadline = 0
				forced_defend = packet[3] != 0
				bridge.call("online_round_resolve", packet[2], packet.slice(4))
		Message.CLOSE:
			if packet[1] == pending_fight and joined_fight and packet[2] in [
					Protocol.CloseReason.VICTORY, Protocol.CloseReason.ESCAPE, Protocol.CloseReason.DEFEAT]:
				# Reliable trace packets precede this terminal notice. Do not abort
				# the native result overlay: it is responsible for EXP and BGM.
				terminal_reason = packet[2]
				terminal_deadline = now + Protocol.SYNC_TIMEOUT_MS
				return
			if packet[1] == own_fight or packet[1] == pending_fight:
				if packet[2] not in [Protocol.CloseReason.VICTORY,Protocol.CloseReason.ESCAPE,Protocol.CloseReason.DEFEAT]:
					persistence_fight=0
					if save_pending and pending_save[3]: save_pending=false;pending_save.clear()
				bridge.call("online_command", Command.JOIN_CLOSED, 0)
			if packet[1] == pending_fight:
				_close_guest(packet[2], now)
			if packet[1] == own_fight:
				shared_fight = false
				_reset_command_round()


func _send_local_pose(pose: PackedInt32Array, now: int) -> void:
	if not ready:
		var packet := Protocol.motion_packet(Message.READY, 0, sequence, pose, visit)
		var identity := Protocol.profile_identity(bridge.call("online_profile"))
		if not Protocol.valid_identity(identity):
			return
		packet.append_array(identity)
		Protocol.send(server, packet)
		ready = true
		recovering = false
		fallback_loading = false
		status = ""
		next_pose = now + Protocol.POSE_MS
	elif now >= next_pose:
		sequence += 1
		Protocol.send(server, Protocol.motion_packet(Message.POSE, 0, sequence, pose, visit))
		next_pose = now + Protocol.POSE_MS


func can_debug_travel(state:PackedInt32Array)->bool:
	if not id or not Protocol.playtest_enabled() or travel_pending or native_visit_pending or warp_waiting_native or save_pending or own_fight or pending_fight or requested_open or persistence_fight:
		return false
	if state[0]!=Phase.IN_FIELD or state[7]!=area: return false
	if state[8]==Protocol.Activity.SCRIPT:
		return revision>0 and last_save_image.size()==0x12b0 and activity==Protocol.Activity.SCRIPT
	return ready and last_save_image.size()==0x12b0 and state[8] in [Protocol.Activity.FREE,Protocol.Activity.DEBUG]

func request_travel(destination: int, scripted:=false) -> void:
	if host == null or travel_pending or (destination == area and ready and not scripted):
		return
	if scripted and (not Protocol.playtest_enabled() or last_save_image.size()!=0x12b0):return
	script_travel_pending=scripted
	travel_pending = true
	Protocol.send(server, PackedInt32Array([Message.TRAVEL, destination]))
	host.flush()


func _update_battle(snapshot: PackedInt32Array, now: int) -> void:
	native_results = joined_fight and snapshot[14] in [Protocol.CloseReason.VICTORY, Protocol.CloseReason.ESCAPE, Protocol.CloseReason.DEFEAT] and snapshot[8] == Protocol.Activity.GUEST
	if native_results:
		local_command_phase = Protocol.RoundPhase.IDLE
		forced_defend = false
	if status_until and now >= status_until and not pending_fight:
		status = ""
		status_until = 0
	if snapshot[8] != activity:
		activity = snapshot[8]
		Protocol.send(server, PackedInt32Array([Message.ACTIVITY, visit, activity]))
	if snapshot[13] and not requested_open:
		requested_open = true
		Protocol.send(server, PackedInt32Array([Message.OPEN_BATTLE, visit]))
	if own_fight and snapshot[15] == 3 and not rejected_offer:
		rejected_offer = true
		Protocol.send(server, PackedInt32Array([Message.CLOSE, own_fight, Protocol.CloseReason.REJECTED]))
	if own_fight and snapshot[15] != 3 and snapshot[16] and now >= next_battle_snapshot:
		var state := snapshot.slice(16, 66)
		if state != snapshot_sent:
			var packet := PackedInt32Array([Message.SNAPSHOT, own_fight])
			packet.append_array(state)
			Protocol.send(server, packet)
			snapshot_sent = state
		next_battle_snapshot = now + 100
	if own_fight and snapshot[69] and (snapshot[15] == 1 or (snapshot[85] and shared_fight)) and snapshot[69] != checkpoint_sent:
		var packet := PackedInt32Array([Message.BATTLE_CHECKPOINT, own_fight])
		packet.append_array(bridge.call("online_replay_setup"))
		Protocol.send(server, packet)
		checkpoint_sent = snapshot[69]
	if shared_fight and not rt_intent_queue.is_empty():
		if bridge.call("online_rt_receive",rt_intent_queue[0]):
			rt_intent_queue.pop_front()
	if shared_fight and snapshot[85]:
		var journal:PackedInt32Array = bridge.call("online_rt_journal")
		if journal.size()==Protocol.RT_JOURNAL_WORDS and journal[0]==checkpoint_sent and (journal[0]!=rt_journal_epoch or journal[1]>rt_journal_tick):
			rt_journal_epoch=journal[0];rt_journal_tick=journal[1]
			var receipt:=PackedInt32Array([Message.RT_JOURNAL,own_fight])
			receipt.append_array(journal);Protocol.send(server,receipt)
	if shared_fight and trace_sent < snapshot[70]:
		var frames: PackedInt32Array = bridge.call("online_replay_read", trace_sent + 1)
		if frames.is_empty():
			Protocol.send(server, PackedInt32Array([Message.CLOSE, own_fight, Protocol.CloseReason.REJECTED]))
			shared_fight = false
		else:
			var packet := PackedInt32Array([Message.BATTLE_TRACE, own_fight, trace_sent + 1])
			packet.append_array(frames)
			Protocol.send(server, packet)
			trace_sent += int(frames.size() / Protocol.TRACE_WORDS)
	# Flush the final combat trace before CLOSE. Both messages are reliable
	# and ordered; after result entry the guest uses its own native input.
	if not snapshot[13] and requested_open and own_fight and (not shared_fight or trace_sent >= snapshot[70]):
		Protocol.send(server, PackedInt32Array([Message.CLOSE, own_fight, snapshot[14]]))
		own_fight = 0
		requested_open = false
		shared_fight = false
		_reset_command_round()
		snapshot_sent.clear()
	if terminal_reason:
		if snapshot[14] == terminal_reason:
			terminal_deadline = 0 # results may wait for the guest's confirmation
			if snapshot[8] == Protocol.Activity.FREE:
				_close_guest(terminal_reason, now)
		elif terminal_deadline and now >= terminal_deadline:
			bridge.call("online_command", Command.JOIN_CLOSED, 0)
			_close_guest(terminal_reason, now)
		elif snapshot[71] >= trace_received and snapshot[8] == Protocol.Activity.GUEST:
			bridge.call("online_command", Command.BATTLE_OUTCOME, terminal_reason)
	if joined_fight and snapshot[73]:
		_end_replica(Protocol.CloseReason.REJECTED)
		return
	if pending_fight and reconstructing and not joined_fight and not battle_snapshot.is_empty():
		if snapshot[73]:
			_end_replica(Protocol.CloseReason.REJECTED)
		elif snapshot[69] == battle_snapshot[0] and snapshot[69] != checkpoint_ack:
			checkpoint_ack = snapshot[69]
			Protocol.send(server, PackedInt32Array([Message.ACK, pending_fight, checkpoint_ack]))
	if joined_fight and snapshot[85] and snapshot[86] > 0 and snapshot[88] > rt_intent_sent:
		rt_intent_sent = snapshot[88]
		var request := PackedInt32Array([Message.RT_INTENT,pending_fight])
		request.append_array(snapshot.slice(86,86+Protocol.RT_INTENT_WORDS))
		Protocol.send(server,request)
	if joined_fight and reconstructing:
		_deliver_trace(snapshot[71] + snapshot[72])
	_update_private_commands(snapshot)
	if snapshot[10] > join_request and not save_pending:
		join_request = snapshot[10]
		pending_fight = snapshot[67]
		closing_replica = false
		var packet := PackedInt32Array([Message.JOIN_FIGHT, snapshot[66], pending_fight, join_request])
		packet.append_array(snapshot.slice(1, 5))
		packet.append(visit)
		packet.append_array(bridge.call("online_profile"))
		Protocol.send(server, packet)
		status = "Preparing to join the battleÃƒÂ¢Ã¢â€šÂ¬Ã‚Â¦"
	if snapshot[11] > join_cancel:
		join_cancel = snapshot[11]
		if pending_fight and not joined_fight:
			cancel_join()


# An unaccepted native question is not a reservation. The server only sends
# CLOSE to a reserved guest, so close a matching question on presence loss
# or the terminal BATTLE_STATE explicitly. Never close an unrelated fight.
func _expire_remote_question(now: int) -> void:
	if pending_fight or joined_fight or not remote_id or not remote_fight:
		return
	var local: PackedInt32Array = bridge.call("online_snapshot")
	if local[9] and local[66] == remote_id and local[67] == remote_fight:
		bridge.call("online_command", Command.JOIN_CLOSED, 0)
		status = "The battle has ended."
		status_until = now + 4000


func _close_guest(reason: int, now: int) -> void:
	native_results = false
	terminal_reason = 0
	terminal_deadline = 0
	pending_fight = 0
	joined_fight = false
	_reset_command_round()
	battle_snapshot.clear()
	reconstructing = false
	trace_buffer.clear()
	status = [
		"", "The battle has ended.", "Could not sync the battle.", "Victory!", "Escaped.",
		"The party was defeated.", "The battle ended when the other player disconnected.",
		"The battle is unavailable.",
	][reason] if reason in range(8) else "The battle has ended."
	status_until = now + 4000


func _shared_battle_is(battle_id: int) -> bool:
	return (shared_fight and battle_id == own_fight) or (joined_fight and battle_id == pending_fight)


func _reset_command_round() -> void:
	rt_intent_sent = 0
	rt_journal_epoch = 0
	rt_journal_tick = 0
	rt_intent_queue.clear()
	rt_preparing = false
	command_round = 0
	round_open_sent = 0
	choice_sent = 0
	local_command_round = 0
	local_command_phase = Protocol.RoundPhase.IDLE
	command_deadline = 0
	forced_defend = false


func _update_private_commands(snapshot: PackedInt32Array) -> void:
	if snapshot[85] or terminal_reason or native_results or (not shared_fight and not joined_fight):
		return
	local_command_round = snapshot[74]
	local_command_phase = snapshot[76]
	if shared_fight and local_command_round > round_open_sent:
		round_open_sent = local_command_round
		Protocol.send(server, PackedInt32Array([Message.ROUND_OPEN, own_fight, local_command_round, snapshot[75]]))
	var slot := 1 if joined_fight else 0
	if (local_command_round > choice_sent and local_command_round == command_round
			and local_command_phase == Protocol.RoundPhase.LOCKED and snapshot[75] & (1 << slot)):
		choice_sent = local_command_round
		var battle_id := pending_fight if joined_fight else own_fight
		var packet := PackedInt32Array([Message.ROUND_CHOICE, battle_id, command_round])
		packet.append_array(snapshot.slice(77, 77 + Protocol.CHOICE_WORDS))
		Protocol.send(server, packet)


func can_choose_battle_command() -> bool:
	return local_command_phase == Protocol.RoundPhase.SELECTING


func cancel_join() -> void:
	if pending_fight and not joined_fight:
		_end_replica(Protocol.CloseReason.CANCELLED)


func _end_replica(reason: int) -> void:
	if closing_replica:
		return
	closing_replica = true
	Protocol.send(server, PackedInt32Array([Message.CLOSE, pending_fight, reason]))
	host.flush()


func _deliver_trace(received: int) -> void:
	if received > trace_consumed:
		trace_buffer = trace_buffer.slice((received - trace_consumed) * Protocol.TRACE_WORDS)
		trace_consumed = received
	if not trace_buffer.is_empty():
		bridge.call("online_replay_push", trace_consumed + 1, trace_buffer.slice(0, Protocol.TRACE_BATCH * Protocol.TRACE_WORDS))


func _record_pose(packet: PackedInt32Array, now: int) -> void:
	if packet[2] <= remote_sequence:
		return
	remote_sequence = packet[2]
	var pose := packet.slice(3, 8)
	if not samples.is_empty():
		var last := samples.back() as TimedPose
		if absi(pose[0] - last.pose[0]) > 4 * 65536 or absi(pose[1] - last.pose[1]) > 4 * 65536:
			samples.clear()
	samples.append(TimedPose.new(now, pose))
	if samples.size() > 8:
		samples.pop_front()


func _draw_remote(now: int) -> void:
	if samples.is_empty():
		return
	var target := now - Protocol.INTERPOLATION_MS
	while samples.size() > 1 and samples[1].time <= target:
		samples.pop_front()
	var pose := samples[0].pose.duplicate()
	if samples.size() > 1:
		var fraction := clampf(inverse_lerp(samples[0].time, samples[1].time, target), 0.0, 1.0)
		for axis in 3:
			pose[axis] = roundi(lerpf(pose[axis], samples[1].pose[axis], fraction))
	pose.append(remote_activity)
	pose.append(remote_fight)
	if remote_identity.is_empty():
		return
	pose.append(remote_identity[0])
	bridge.call("online_remote", remote_id, pose)


func _clear_remote() -> void:
	samples.clear()
	remote_id = 0
	remote_identity.clear()
	remote_sequence = -1
	remote_visit = 0
	remote_activity = Protocol.Activity.FREE
	remote_fight = 0
	bridge.call("online_remote", 0, PackedInt32Array())


func _fail(reason: String) -> void:
	print("ONLINE_SESSION_FAILURE area=",area," visit=",visit," ready=",ready," recovery=",recovering," reason=",reason)
	status = reason
	if not authenticated:
		bridge.call("online_auth_result",-1,reason,PackedByteArray())
		leave();return
	waiting_for_menu = true
	bridge.call("online_command", Command.CANCEL, 0)
	leave()


func request_quit() -> void:
	quit_requested=true
	quit_target_sequence=bridge.call("online_save_sequence")

func finish_quit() -> bool:
	if not authenticated or not id or not host: return true
	if not save_pending and last_native_sequence>=quit_target_sequence: return true
	_save_field(Time.get_ticks_msec(),true)
	host.flush()
	if save_pending:
		status="Save failed. Retrying (Enter to retry now)." if save_failed else "Saving account before exit..."
		return false
	return true

func leave() -> void:
	if host != null:
		if server != null and server.get_state() == ENetPacketPeer.STATE_CONNECTED:
			Protocol.send(server, PackedInt32Array([Message.LEAVE]))
			host.flush()
			server.peer_disconnect_now()
		host.destroy()
		host = null
		server = null
	authenticated=false;hello_sent=false;identity_account="";initial_saved=false;save_pending=false;save_failed=false;save_retry_at=0;next_save_position=0;pending_image.clear();pending_digest=""
	world_preparing=false;playtest_travel_started=false;blank_start_available=false;blank_start_id=-1;custom_area_installed=false;auth_packet.clear();pending_save.clear();last_save_image.clear();last_save_digest="";revision=0;save_counter=0;persistence_fight=0;last_native_sequence=0
	id = 0
	sequence = 0
	ready = false
	area = Protocol.AREA
	visit = 1
	activity = -1
	own_fight = 0
	requested_open = false
	pending_fight = 0
	joined_fight = false
	snapshot_sent.clear()
	battle_snapshot.clear()
	join_request = 0
	join_cancel = 0
	_reset_command_round()
	travel_pending = false
	script_travel_pending=false
	warp_waiting_native=false
	native_visit_pending = false
	recovering = false
	fallback_loading = false
	shared_fight = false
	rt_preparing=false;rt_intent_sent=0;rt_journal_epoch=0;rt_journal_tick=0;rt_intent_queue.clear()
	checkpoint_sent=0;checkpoint_ack=0;trace_sent=0;trace_received=0;trace_consumed=0
	reconstructing = false
	terminal_reason = 0
	terminal_deadline = 0
	native_results = false
	trace_buffer.clear()
	bridge.call("online_debug", false)
	_clear_remote()

func _poll_auth(now: int) -> void:
	var request: PackedByteArray=bridge.call("online_auth_request")
	if request.size()!=170: return
	var serial:=request.decode_s32(0)
	var op:=request.decode_s32(4)
	if serial==auth_serial or not op: return
	auth_serial=serial
	var name_bytes:=request.slice(8,41)
	while not name_bytes.is_empty() and name_bytes[-1]==0: name_bytes.resize(name_bytes.size()-1)
	var name:=name_bytes.get_string_from_ascii()
	if op==4:
		recents.forget(name);return
	var secret:=request.slice(41)
	while not secret.is_empty() and secret[-1]==0: secret.resize(secret.size()-1)
	if op==3: secret=recents.token(name)
	World.configure_standard_world()
	var world:=World.resolve(media_path)
	if not world.ok:
		bridge.call("online_auth_result",-1,str(world.error),PackedByteArray());return
	var maps:Dictionary=world.get("maps",{})
	custom_area_installed=maps.get(Protocol.CUSTOM_STARTER,{}).has("blank_spawn")
	blank_start_id=Protocol.CUSTOM_STARTER if custom_area_installed else (9 if maps.get(9,{}).has("blank_spawn") else -1)
	blank_start_available=blank_start_id>=0
	auth_packet=Protocol.auth_request(op,name,secret,world.digest)
	if auth_packet.is_empty():
		bridge.call("online_auth_result",-1,"Entry too long.",PackedByteArray());return
	if world.digest!=World.RETAIL:
		if not bridge.has_method("online_prepare_world") or not bridge.call("online_prepare_world",world.wire):
			auth_packet.clear()
			bridge.call("online_auth_result",-1,"Native custom map preparation unavailable.",PackedByteArray());return
		world_preparing=true
		return
	if host==null: _connect_to_server(now)
	elif server.get_state()==ENetPacketPeer.STATE_CONNECTED: Protocol.send(server,auth_packet);auth_packet.clear()

func _auth_reply(packet: PackedInt32Array, now: int) -> void:
	if authenticated: return
	var b:=Protocol.unblob(packet.slice(8))
	if packet[1]!=1:
		status=b.slice(64,64+clampi(packet[6],0,96)).get_string_from_ascii()
		bridge.call("online_auth_result",-1,status,PackedByteArray())
		return
	if packet[2]<0 or not _world_area_valid(packet[3]) or packet[4]<3 or packet[4]>32 or packet[5] not in [0,32] or packet[7] not in [0,0x12b0]:
		_fail("Invalid account response.");return
	if not packet[7] and packet[3]!=Protocol.AREA and not (packet[3]==blank_start_id and blank_start_available):
		_fail("Server selected an unavailable authored starting area.");return
	var name:=b.slice(0,packet[4]).get_string_from_ascii()
	authenticated=true
	revision=packet[2]
	area=packet[3]
	identity_account=name
	recents.remember(name,b.slice(32,32+packet[5]))
	status=""
	deadline=now+Protocol.LOAD_MS
	if packet[7]:last_save_image=b.slice(160,160+0x12b0)
	var payload:=b.slice(160+0x200,160+0x12b0) if packet[7] else PackedByteArray()
	if packet[7] and payload.decode_u16(0x24)!=area:_fail("Saved area identity mismatch.");return
	bridge.call("online_auth_result",2 if packet[7] else (4 if area==Protocol.CUSTOM_STARTER else (3 if area==9 else 1)),"",payload)

func _save_field(now: int, force:=false) -> void:
	if save_pending:
		if now>=save_retry_at:
			Protocol.send(server,pending_save);save_retry_at=now+1500
		return
	var state: PackedInt32Array=bridge.call("online_save_state")
	if state[0]==last_native_sequence or (not state[1] and activity in [Protocol.Activity.BATTLE,Protocol.Activity.GUEST]): return
	var image: PackedByteArray=bridge.call("online_save_image")
	if bridge.call("online_save_sequence")!=state[0]: return
	if image.size()!=0x12b0 or (image.decode_u16(0x224)!=area and state[1]!=2): return
	var stable:=PackedByteArray()
	# Semantic persistent changes checkpoint immediately. Movement, elapsed
	# clocks and transient script/panel counters checkpoint periodically.
	var payload:=image.slice(0x200)
	for bounds in [[0x24,0x26],[0x78,0x80],[0x90,0x6e8],[0x6ec,0x754],[0x754,0x768],[0x774,0xc14],[0xc40,0xc7a],[0xcbc,0xcce]]:
		stable.append_array(payload.slice(bounds[0],bounds[1]))
	var digest:=Card.digest(stable)
	if not state[1] and initial_saved and digest==last_save_digest and (image==last_save_image or (not force and now<next_save_position)): return
	save_counter+=1
	native_save_sequence=state[0];native_save_kind=state[1]
	var packet:=PackedInt32Array([Message.SAVE_UPDATE,revision,save_counter,persistence_fight if state[3] else 0,state[2],state[1]])
	packet.append_array(Protocol.blob(image,0x12b0))
	pending_save=packet;save_pending=true
	pending_image=image;pending_digest=digest
	save_retry_at=now+1500
	Protocol.send(server,packet)

func _world_area_valid(id:int)->bool:
	return Protocol.IDs.native(id) or (id==Protocol.CUSTOM_STARTER and custom_area_installed)

func debug_destinations()->Array[int]:
	var out:Array[int]=[Protocol.AREA,Protocol.CEDAR_WOODS]
	if custom_area_installed:out.append(Protocol.CUSTOM_STARTER)
	return out
