extends Node

const Protocol := preload("res://online_protocol.gd")
const Message := Protocol.Message
const Accounts := preload("res://online_accounts.gd")
const TLS := preload("res://online_tls.gd")
const World := preload("res://online_world.gd")
var world_digest:=World.RETAIL
var start_area:=Protocol.AREA
var compatible_previous:Array[String]=[]
var legacy_starter_previous:Array[String]=[]
var installed_maps:Dictionary={}
var private_mount_preview:=false

class Player:
	var account := ""
	var revision := 0
	var save_id := ""
	var save_fight := 0
	var last_save_sequence := 0
	var terminal_reason := 0
	var last_auth := -1000
	var id := 0
	var slot := -1
	var last_seen := 0
	var ready_deadline := 0
	var latest := PackedInt32Array()
	var identity := PackedInt32Array()
	var area := Protocol.AREA
	var visit := 1
	var activity := Protocol.Activity.BUSY
	var last_request := 0
	var fight := 0

class Fight:
	var owner: ENetPacketPeer
	var guest: ENetPacketPeer
	var revision := 0
	var deadline := 0
	var committed := false
	var snapshot := PackedInt32Array()
	var checkpoint_revision := 0
	var realtime := false
	var realtime_live := false
	var realtime_sequence := 0
	var trace_frame := 0
	var command_round := 0
	var command_deadline := 0
	var choices: Array[PackedInt32Array] = [PackedInt32Array(), PackedInt32Array()]

var host := ENetConnection.new()
var players: Dictionary[ENetPacketPeer, Player] = {}
var accounts: Accounts
var auth_attempts: Dictionary={}
var save_batches: Dictionary={}
var next_id := 1
var next_heartbeat := 0
var next_fight := 1
var fights: Dictionary[int, Fight] = {}


func _ready() -> void:
	World.configure_standard_world()
	var media:=World.server_media()
	var resolved:=World.resolve(media)
	if not resolved.ok:
		push_error("ONLINE world: "+str(resolved.error));get_tree().quit(1);return
	world_digest=resolved.digest
	installed_maps=resolved.get("maps",{})
	var requested:=OS.get_environment("BOF3_ONLINE_START_AREA").strip_edges()
	if not requested.is_empty():
		if not requested.is_valid_int() or int(requested) not in [9,Protocol.CUSTOM_STARTER] or not installed_maps.get(int(requested),{}).has("blank_spawn"):
			push_error("ONLINE start area requires a validated authored blank map.");get_tree().quit(1);return
		start_area=int(requested)
	var previous_root:=OS.get_environment("BOF3_ONLINE_STARTER_PREVIOUS_ROOT").strip_edges()
	if not previous_root.is_empty() and start_area in [9,Protocol.CUSTOM_STARTER] and OS.get_environment("BOF3_ONLINE_MODS")=="starter":
		compatible_previous=World.compatible_starter_revisions(previous_root,resolved,media)
		for revision in compatible_previous:print("M5_STARTER_COMPATIBLE_REVISION ",revision)
		if start_area==Protocol.CUSTOM_STARTER:
			legacy_starter_previous=World.legacy_starter_revisions(previous_root,resolved,media)
			for revision in legacy_starter_previous:print("M5_STARTER_LOGICAL_ID_MIGRATION ",revision)
		if compatible_previous.is_empty() and legacy_starter_previous.is_empty():print("M5_STARTER_PREVIOUS_NOT_COMPATIBLE; saved world checks remain strict")
	if World.retail_compatible(resolved):
		compatible_previous.append(World.RETAIL)
		print("M5_RETAIL_WORLD_COMPATIBLE existing retail positions unchanged")
	print("ONLINE_START_AREA ",start_area)
	private_mount_preview=OS.get_environment("BOF3_ONLINE_PLAYTEST")=="1" and OS.get_environment("BOF3_ONLINE_PLAYTEST_AREA")=="23" and resolved.get("maps",{}).has(23)
	print("M5_WORLD ",world_digest)
	var security: Node=ClassDB.instantiate("BOF3RuntimeNode")
	add_child(security)
	accounts=Accounts.new(security,Accounts.directory())
	var tls:=TLS.server_options() if accounts.healthy else null
	if not tls:
		push_error("ONLINE account storage or server certificate unavailable.");get_tree().quit(1);return
	# Extra transport connections let the server explain why the room is full.
	var status := host.create_host_bound(Protocol.ADDRESS, Protocol.port(), 8, 2)
	if status != OK:
		push_error("Cannot start BOF3 ONLINE on %s:%d (%s)." % [Protocol.ADDRESS, Protocol.port(), error_string(status)])
		get_tree().quit(1)
		return
	if host.dtls_server_setup(tls)!=OK:
		push_error("ONLINE DTLS setup failed.");get_tree().quit(1);return
	print("BOF3 ONLINE listening on %s:%d" % [Protocol.ADDRESS, Protocol.port()])


func _process(_delta: float) -> void:
	var now := Time.get_ticks_msec()
	for count in 128:
		var event := host.service(0)
		var peer: ENetPacketPeer = event[1]
		match event[0]:
			ENetConnection.EVENT_NONE:
				break
			ENetConnection.EVENT_ERROR:
				get_tree().quit(1)
				return
			ENetConnection.EVENT_CONNECT:
				var player := Player.new()
				player.last_seen = now
				players[peer] = player
			ENetConnection.EVENT_RECEIVE:
				var packet := Protocol.receive(peer, event[3])
				if players.has(peer) and not packet.is_empty():
					_receive(peer, packet, now)
			ENetConnection.EVENT_DISCONNECT:
				_remove(peer)

	for peer in players.keys():
		var player := players[peer]
		if now - player.last_seen >= Protocol.TIMEOUT_MS:
			_remove(peer)
			peer.peer_disconnect(0)
		elif player.slot >= 0 and player.latest.is_empty() and now >= player.ready_deadline and not (Protocol.playtest_enabled() and player.activity==Protocol.Activity.SCRIPT and player.revision>0):
			_reject(peer, Protocol.Rejection.LOAD_TIMEOUT)
		elif now >= next_heartbeat:
			Protocol.send(peer, PackedInt32Array([Message.PING]))
	if now >= next_heartbeat:
		next_heartbeat = now + Protocol.HEARTBEAT_MS
	for battle_id in fights.keys():
		var fight := fights[battle_id]
		if fight.deadline and now >= fight.deadline:
			_release_guest(battle_id, Protocol.CloseReason.TIMEOUT)
		if fight.command_deadline and now >= fight.command_deadline:
			_expire_guest_choice(battle_id)
	host.flush()


func _receive(peer: ENetPacketPeer, packet: PackedInt32Array, now: int) -> void:
	var player := players[peer]
	player.last_seen = now
	if player.account.is_empty() and packet[0] not in [Message.AUTH_REQUEST,Message.PING,Message.LEAVE]: return
	match packet[0]:
		Message.AUTH_REQUEST:
			_auth(peer,player,packet,now)
		Message.SAVE_UPDATE:
			_save(peer,player,packet)
		Message.HELLO:
			if player.slot < 0:
				_admit(peer, packet, now)
		Message.READY:
			if player.slot >= 0 and player.revision>0 and player.latest.is_empty() and packet[8] == player.visit:
				var identity := packet.slice(9,12)
				if not player.identity.is_empty() and identity != player.identity:
					return
				player.identity = identity
				packet[1] = player.id
				player.latest = packet.slice(0,9)
				player.activity = Protocol.Activity.FREE
				for other in players:
					if other != peer and _same_area(player, players[other]):
						_send_join(peer, players[other])
						_send_join(other, player)
				print("ONLINE ready id=%d slot=%d area=%d" % [player.id, player.slot, player.area])
		Message.POSE:
			if not player.latest.is_empty() and packet[8] == player.visit and packet[2] > player.latest[2]:
				packet[1] = player.id
				player.latest = packet
				_relay(peer, packet)
		Message.ACTIVITY:
			if player.slot>=0 and packet[1] == player.visit and packet[2] in Protocol.Activity.values() and (not player.latest.is_empty() or (Protocol.playtest_enabled() and packet[2]==Protocol.Activity.SCRIPT and player.revision>0)):
				player.activity = packet[2]
				_relay(peer, PackedInt32Array([Message.ACTIVITY, player.id, player.activity]))
		Message.TRAVEL:
			if (Protocol.playtest_enabled() and player.slot>=0 and not player.fight and not player.save_fight
					and ((not player.latest.is_empty() and player.activity in [Protocol.Activity.FREE,Protocol.Activity.DEBUG]
					and _debug_destination(packet[1],false))
					or (player.revision>0 and player.activity==Protocol.Activity.SCRIPT and _debug_destination(packet[1],true)))):
				_warp(peer, packet[1], now)
			elif (player.latest.is_empty() and player.area != Protocol.AREA
					and packet[1] == Protocol.AREA):
				_warp(peer, Protocol.AREA, now)
			else:
				Protocol.send(peer, PackedInt32Array([Message.TRAVEL_DENIED]))
		Message.AREA_VISIT:
			if (player.slot >= 0 and packet[1] == player.visit and _valid_area(packet[2])
					and packet[2] != player.area):
				if player.fight:
					if fights[player.fight].owner == peer:
						_end_fight(player.fight, Protocol.CloseReason.ENDED)
					else:
						_release_guest(player.fight, Protocol.CloseReason.ENDED)
				_change_visit(peer, packet[2], now)
				Protocol.send(peer, PackedInt32Array([Message.AREA_VISIT, player.visit, player.area]))
		Message.OPEN_BATTLE:
			if (not player.fight and not player.save_fight and not player.latest.is_empty() and player.visit == packet[1]
					and player.activity == Protocol.Activity.BATTLE):
				var fight := Fight.new()
				player.terminal_reason=0
				fight.owner = peer
				player.fight = next_fight
				fights[next_fight] = fight
				next_fight += 1
				Protocol.send(peer, PackedInt32Array([Message.BATTLE_STATE, player.id, player.fight, 1]))
				_advertise(player.fight)
		Message.JOIN_FIGHT:
			_join_fight(peer, player, packet)
		Message.SNAPSHOT:
			_record_battle(peer, packet, now)
		Message.ACK:
			var fight := fights.get(packet[1]) as Fight
			if (fight and fight.guest == peer and not fight.committed and fight.deadline
					and packet[2] == fight.revision and packet[2] == fight.checkpoint_revision):
				fight.committed = true
				fight.deadline = 0
				players[fight.owner].save_fight=packet[1]
				players[peer].save_fight=packet[1]
				save_batches[packet[1]]={"host":fight.owner,"id":Crypto.new().generate_random_bytes(16).hex_encode(),"peers":[fight.owner,peer],"key":"","pending":{},"round":0,"last_round":0,"realtime":fight.realtime,"rt_ticks":{},"rt_journal":PackedInt32Array()}
				Protocol.send(fight.owner, PackedInt32Array([Message.COMMIT, packet[1], packet[2]]))
				Protocol.send(peer, PackedInt32Array([Message.COMMIT, packet[1], packet[2]]))
		Message.ROUND_OPEN:
			_open_command_round(peer, packet)
		Message.ROUND_CHOICE:
			_accept_round_choice(peer, packet, now)
		Message.BATTLE_CHECKPOINT:
			var fight := fights.get(packet[1]) as Fight
			if (fight and fight.owner == peer and fight.guest and packet[2] > 0 and packet[3] == player.area):
				if not fight.committed and not fight.checkpoint_revision and packet[4] in [0,1]:
					fight.checkpoint_revision = packet[2]
					fight.realtime = packet[4] == 1
					Protocol.send(fight.guest, packet)
				elif fight.committed and fight.realtime and not fight.realtime_live and packet[4] == 2 and packet[2] > fight.checkpoint_revision:
					fight.checkpoint_revision = packet[2]
					fight.realtime_live = true
					Protocol.send(fight.guest, packet)
		Message.BATTLE_TRACE:
			var fight := fights.get(packet[1]) as Fight
			if (fight and fight.owner == peer and fight.guest and fight.committed
					and (fight.realtime_live or (fight.command_round and not fight.choices[0].is_empty() and not fight.choices[1].is_empty()))
					and packet[2] == fight.trace_frame + 1):
				fight.trace_frame += int((packet.size() - 3) / Protocol.TRACE_WORDS)
				Protocol.send(fight.guest, packet)
		Message.RT_JOURNAL:
			var fight:=fights.get(packet[1]) as Fight
			var batch:Dictionary=save_batches.get(packet[1],{})
			if fight and fight.owner==peer and fight.realtime_live and not batch.is_empty() and packet[2]==fight.checkpoint_revision and packet[3]>0:
				var previous:PackedInt32Array=batch.rt_journal
				if previous.is_empty() or packet[3]>previous[1]:
					batch.rt_journal=packet.slice(2)
		Message.RT_INTENT:
			var fight := fights.get(packet[1]) as Fight
			if (fight and fight.committed and fight.realtime_live and fight.guest == peer
					and packet[2] == fight.checkpoint_revision and packet[4] > fight.realtime_sequence):
				fight.realtime_sequence = packet[4]
				Protocol.send(fight.owner, packet)
		Message.CLOSE:
			var fight := fights.get(packet[1]) as Fight
			if fight and fight.owner == peer:
				if packet[2] == Protocol.CloseReason.REJECTED and fight.guest:
					_release_guest(packet[1], Protocol.CloseReason.REJECTED)
				else:
					_end_fight(packet[1], clampi(packet[2], Protocol.CloseReason.ENDED, Protocol.CloseReason.DEFEAT))
			elif fight and fight.guest == peer:
				if packet[2] in [Protocol.CloseReason.TIMEOUT, Protocol.CloseReason.REJECTED]:
					_release_guest(packet[1], packet[2])
				elif not fight.committed:
					var reason := Protocol.CloseReason.REJECTED if packet[2] == Protocol.CloseReason.REJECTED else Protocol.CloseReason.CANCELLED
					_release_guest(packet[1], reason)
		Message.LEAVE:
			_remove(peer)
			peer.peer_disconnect(0)


func _admit(peer: ENetPacketPeer, hello: PackedInt32Array, now: int) -> void:
	if hello[1] != Protocol.VERSION or hello[2] != Protocol.AREA or hello[3] != Protocol.SPAWN_PROFILE:
		_reject(peer, Protocol.Rejection.VERSION)
		return
	var used: Array[int] = []
	for player in players.values():
		used.append(player.slot)
	for slot in Protocol.SLOTS:
		if slot not in used:
			var player := players[peer]
			player.slot = slot
			player.id = next_id
			next_id += 1
			player.ready_deadline = now + Protocol.LOAD_MS
			Protocol.send(peer, PackedInt32Array([Message.ACCEPT, player.id, slot]))
			return
	_reject(peer, Protocol.Rejection.FULL)


func _valid_area(id:int)->bool:
	return Protocol.IDs.valid_world_area(id,installed_maps)

func _debug_destination(id:int,scripted:bool)->bool:
	return (Protocol.AREAS.has(id) and _valid_area(id)) or (not scripted and private_mount_preview and id==23)

func _same_area(a: Player, b: Player) -> bool:
	return not a.latest.is_empty() and not b.latest.is_empty() and a.area == b.area


func _send_join(peer: ENetPacketPeer, player: Player) -> void:
	var packet := player.latest.duplicate()
	packet[0] = Message.JOIN
	packet.append_array(player.identity)
	Protocol.send(peer, packet)
	Protocol.send(peer, PackedInt32Array([Message.ACTIVITY, player.id, player.activity]))
	if player.fight:
		var fight := fights[player.fight]
		if players[fight.owner] == player:
			Protocol.send(peer, PackedInt32Array([
				Message.BATTLE_STATE, player.id, player.fight, int(fight.guest == null)]))


func _relay(source: ENetPacketPeer, packet: PackedInt32Array) -> void:
	for peer in players:
		if peer != source and _same_area(players[source], players[peer]):
			Protocol.send(peer, packet)


func _remove(peer: ENetPacketPeer) -> void:
	if not players.has(peer):
		return
	var player := players[peer]
	_save_departure(peer)
	if player.fight:
		var fight := fights[player.fight]
		if fight.owner == peer:
			_end_fight(player.fight, Protocol.CloseReason.DISCONNECTED)
		else:
			_release_guest(player.fight, Protocol.CloseReason.DISCONNECTED)
	if not player.latest.is_empty():
		_relay(peer, PackedInt32Array([Message.LEFT, player.id]))
		print("ONLINE left id=%d" % player.id)
	players.erase(peer)


func _warp(peer: ENetPacketPeer, area: int, now: int) -> void:
	_change_visit(peer, area, now)
	Protocol.send(peer, PackedInt32Array([Message.WARP, area, players[peer].visit]))


func _change_visit(peer: ENetPacketPeer, area: int, now: int) -> void:
	var player := players[peer]
	_relay(peer, PackedInt32Array([Message.LEFT, player.id]))
	player.latest.clear()
	player.activity=Protocol.Activity.BUSY
	player.area = area
	player.visit += 1
	player.ready_deadline = now + Protocol.LOAD_MS


func _advertise(battle_id: int) -> void:
	var fight := fights[battle_id]
	_relay(fight.owner, PackedInt32Array([
		Message.BATTLE_STATE, players[fight.owner].id, battle_id, int(fight.guest == null)]))


func _join_fight(peer: ENetPacketPeer, player: Player, packet: PackedInt32Array) -> void:
	if packet[3] <= player.last_request:
		return
	player.last_request = packet[3]
	var fight := fights.get(packet[2]) as Fight
	if fight and fight.owner != peer and not player.fight and fight.guest == null:
		var owner := players[fight.owner]
		if (owner.id == packet[1] and _same_area(player, owner) and packet[8] == player.visit
				and player.activity == Protocol.Activity.JOIN_PENDING and _nearby(owner.latest, packet)
				and Protocol.profile_identity(packet.slice(9)) == player.identity):
			var saved:=accounts.load_card(player.account,world_digest)
			if saved.has("error") or saved.image.is_empty():
				Protocol.send(peer,PackedInt32Array([Message.CLOSE,packet[2],Protocol.CloseReason.REJECTED]));return
			var data: PackedByteArray=saved.image.slice(0x200)
			var offset:=Accounts.Card.leader_offset(data)
			var profile:=data.slice(offset,offset+Accounts.Card.CHAR_SIZE)
			profile.append_array(data.slice(0xc70,0xc74))
			profile.append_array(data.slice(0x774,0xb74))
			profile.append_array(data.slice(0x6a8,0x6c8))
			profile.append_array(data.slice(0xb94,0xc14))
			var authoritative:=Protocol.blob(profile,Protocol.PROFILE_WORDS*4)
			if Protocol.profile_identity(authoritative)!=player.identity:
				Protocol.send(peer,PackedInt32Array([Message.CLOSE,packet[2],Protocol.CloseReason.REJECTED]));return
			player.fight = packet[2]
			player.terminal_reason=0
			fight.guest = peer
			fight.command_round = 0
			fight.command_deadline = 0
			fight.snapshot.clear()
			fight.revision = 0
			fight.checkpoint_revision = 0
			fight.realtime = false
			fight.realtime_live = false
			fight.realtime_sequence = 0
			fight.trace_frame = 0
			_advertise(packet[2])
			var offer := PackedInt32Array([Message.OFFER, packet[2]])
			offer.append_array(authoritative)
			Protocol.send(fight.owner, offer)
			return
	var reason := Protocol.CloseReason.REJECTED if fight else Protocol.CloseReason.ENDED
	Protocol.send(peer, PackedInt32Array([Message.CLOSE, packet[2], reason]))


func _nearby(owner_pose: PackedInt32Array, request: PackedInt32Array) -> bool:
	var dx := owner_pose[3] - request[4]
	var dy := owner_pose[4] - request[5]
	if request[7] not in range(8) or absi(dx) > 104000 or absi(dy) > 104000:
		return false
	var facing: Vector2i = [
		Vector2i(-1, -1), Vector2i(0, -1), Vector2i(1, -1), Vector2i(1, 0),
		Vector2i(1, 1), Vector2i(0, 1), Vector2i(-1, 1), Vector2i(-1, 0)
	][request[7]]
	return (absi(owner_pose[5] - request[6]) < 257 * 65536
		and (not facing.x or dx * facing.x > 0) and (not facing.y or dy * facing.y > 0)
		and (absi(dx) >= 8192 or absi(dy) >= 8192))


func _record_battle(peer: ENetPacketPeer, packet: PackedInt32Array, now: int) -> void:
	var fight := fights.get(packet[1]) as Fight
	if not fight or fight.owner != peer or not fight.guest or packet[2] <= 0:
		return
	if packet[2] < fight.revision or (not fight.committed and (fight.deadline or packet[5] != 1)):
		return
	fight.snapshot = packet
	fight.revision = packet[2]
	if not fight.committed:
		fight.deadline = now + Protocol.SYNC_TIMEOUT_MS
	Protocol.send(fight.guest, packet)


func _open_command_round(peer: ENetPacketPeer, packet: PackedInt32Array) -> void:
	var fight := fights.get(packet[1]) as Fight
	if not fight or fight.realtime or fight.owner != peer or not fight.committed or packet[2] != fight.command_round + 1 or packet[3] not in range(4):
		return
	if fight.command_round and (fight.choices[0].is_empty() or fight.choices[1].is_empty()):
		return
	var batch: Dictionary=save_batches.get(packet[1],{})
	if batch.is_empty() or int(batch.last_round)<packet[2]-1: return
	batch.round=packet[2]
	fight.command_round = packet[2]
	fight.command_deadline = 0
	for slot in 2:
		fight.choices[slot] = PackedInt32Array() if packet[3] & (1 << slot) else PackedInt32Array([-1, slot, 0, 0, 0, 0, 0, 0])
	Protocol.send(fight.owner, packet)
	Protocol.send(fight.guest, packet)
	_resolve_command_round(packet[1], false)


func _accept_round_choice(peer: ENetPacketPeer, packet: PackedInt32Array, now: int) -> void:
	var fight := fights.get(packet[1]) as Fight
	if not fight or not fight.committed or (peer != fight.owner and peer != fight.guest) or packet[2] != fight.command_round or not fight.command_round:
		return
	if fight.command_deadline and now >= fight.command_deadline:
		_expire_guest_choice(packet[1])
	var slot := 0 if peer == fight.owner else 1
	if not fight.choices[slot].is_empty():
		return
	if (packet[3] not in range(6) or packet[4] not in range(256) or packet[5] not in range(65536)
			or packet[6] not in range(256) or packet[7] not in range(4)
			or packet[8] not in range(1 << 25) or packet[9] not in range(1 << 24)
			or packet[10] not in range(1 << 17)):
		return
	fight.choices[slot] = packet.slice(3)
	if slot == 0 and fight.choices[1].is_empty():
		fight.command_deadline = now + Protocol.GUEST_COMMAND_MS
		var timer := PackedInt32Array([Message.ROUND_TIMER, packet[1], packet[2], Protocol.GUEST_COMMAND_MS])
		Protocol.send(fight.owner, timer)
		Protocol.send(fight.guest, timer)
	_resolve_command_round(packet[1], false)


func _expire_guest_choice(battle_id: int) -> void:
	var fight := fights[battle_id]
	fight.command_deadline = 0
	if fight.choices[1].is_empty():
		fight.choices[1] = PackedInt32Array([2, 1, 0, 0, 0, 0, 0, 0]) # Defend
		_resolve_command_round(battle_id, true)


func _resolve_command_round(battle_id: int, forced_defend: bool) -> void:
	var fight := fights[battle_id]
	if fight.choices[0].is_empty() or fight.choices[1].is_empty():
		return
	fight.command_deadline = 0
	var packet := PackedInt32Array([Message.ROUND_RESOLVE, battle_id, fight.command_round, int(forced_defend)])
	for choice in fight.choices:
		packet.append_array(choice)
	Protocol.send(fight.owner, packet)
	Protocol.send(fight.guest, packet)


func _release_guest(battle_id: int, reason: int) -> void:
	var fight := fights[battle_id]
	if fight.guest:
		_save_departure(fight.guest)
		players[fight.guest].fight = 0
		Protocol.send(fight.guest, PackedInt32Array([Message.CLOSE, battle_id, reason]))
		fight.guest = null
		fight.deadline = 0
		fight.committed = false
		fight.command_deadline = 0
		Protocol.send(fight.owner, PackedInt32Array([Message.CLOSE, battle_id, reason]))
	_advertise(battle_id)


func _end_fight(battle_id: int, reason: int) -> void:
	var fight := fights[battle_id]
	players[fight.owner].fight = 0
	players[fight.owner].terminal_reason=reason
	if fight.guest:
		players[fight.guest].fight = 0
		players[fight.guest].terminal_reason=reason
		Protocol.send(fight.guest, PackedInt32Array([Message.CLOSE, battle_id, reason]))
	_relay(fight.owner, PackedInt32Array([Message.BATTLE_STATE, players[fight.owner].id, 0, 0]))
	fights.erase(battle_id)


func _reject(peer: ENetPacketPeer, reason: int) -> void:
	Protocol.send(peer, PackedInt32Array([Message.REJECT, reason]))
	_remove(peer)
	peer.peer_disconnect_later(0)

func _auth(peer: ENetPacketPeer, player: Player, packet: PackedInt32Array, now: int) -> void:
	if not player.account.is_empty() or packet[1]!=Protocol.VERSION or packet[2] not in [1,2,3] or packet[3]<0 or packet[3]>32 or packet[4]<0 or packet[4]>128: return
	if Protocol.unblob(packet.slice(45,53)).hex_encode()!=world_digest:
		Protocol.send(peer,Protocol.auth_reply(0,0,0,"",PackedByteArray(),"ONLINE map manifest mismatch. Install the server's active maps.",PackedByteArray()))
		return
	var address:=peer.get_remote_address()
	var attempts: Array=auth_attempts.get(address,[])
	while not attempts.is_empty() and now-int(attempts[0])>60000: attempts.pop_front()
	if attempts.size()>=12 or now-player.last_auth<500:
		Protocol.send(peer,Protocol.auth_reply(0,0,0,"",PackedByteArray(),"Too many attempts. Try again shortly.",PackedByteArray()))
		return
	attempts.append(now);auth_attempts[address]=attempts;player.last_auth=now
	var b:=Protocol.unblob(packet.slice(5))
	var name:=b.slice(0,packet[3]).get_string_from_utf8()
	var result:=accounts.authenticate(name,b.slice(32,32+packet[4]),packet[2]==2,packet[2]==3)
	if not result.has("error"):
		for other in players.values():
			if other.account==result.id:
				result={"error":"Account already signed in."};break
	if not result.has("error"):
		var saved:=accounts.load_card(result.id,world_digest,compatible_previous,legacy_starter_previous)
		if saved.has("error"): result=saved
		else:
			player.account=result.id
			player.revision=saved.revision
			var image: PackedByteArray=saved.image
			player.area=image.decode_u16(0x200+0x24) if not image.is_empty() else start_area
			if not _valid_area(player.area):
				player.account="";player.revision=0
				Protocol.send(peer,Protocol.auth_reply(0,0,0,"",PackedByteArray(),"Saved map is not active in this world.",PackedByteArray()));return
			player.save_id=Crypto.new().generate_random_bytes(16).hex_encode()
			var token:=accounts.issue_token(result.id)
			Protocol.send(peer,Protocol.auth_reply(1,player.revision,player.area,result.username,token,"",image))
			return
	Protocol.send(peer,Protocol.auth_reply(0,0,0,"",PackedByteArray(),result.error,PackedByteArray()))

func _save(peer: ENetPacketPeer, player: Player, packet: PackedInt32Array) -> void:
	if player.account.is_empty() or player.slot<0 or packet[1]<0 or packet[2]<=0 or packet[3]<0 or packet[4]<0 or packet[5] not in [0,1,2,3]: return
	if packet[2]==player.last_save_sequence:
		Protocol.send(peer,PackedInt32Array([Message.SAVE_ACK,player.revision,packet[2],0]));return
	if packet[2]<player.last_save_sequence: return
	var image:=Protocol.unblob(packet.slice(6))
	var saved_area:=image.decode_u16(0x200+0x24)
	if (saved_area!=player.area and not (packet[5]==2 and player.terminal_reason==Protocol.CloseReason.DEFEAT and saved_area==Protocol.AREA)) or not Accounts.Card.valid_payload(image.slice(0x200)):
		Protocol.send(peer,PackedInt32Array([Message.SAVE_ACK,player.revision,packet[2],1]));return
	var update:={"id":player.account,"base":packet[1],"image":image,"result":player.save_id+":"+str(packet[2]),"sequence":packet[2],"world":world_digest}
	var fid:=packet[3]
	if not fid:
		if player.save_fight and packet[5]>0:
			# Only the server can retire shared ownership, never a client.
			fid=player.save_fight
		elif player.save_fight:
			# No field checkpoint until the final shared outcome is committed.
			return
	if packet[5]==3:
		if player.activity not in [Protocol.Activity.BATTLE,Protocol.Activity.GUEST] and not player.save_fight:return
		if fid:
			var real_batch:Dictionary=save_batches.get(fid,{})
			if not real_batch.is_empty():
				if not real_batch.get("realtime",false) or not peer in real_batch.peers or fid!=player.save_fight:return
				if packet[4]<int(real_batch.rt_ticks.get(peer,0)):return
				if peer!=real_batch.host:
					var saved:=accounts.load_card(player.account,world_digest)
					if saved.has("error") or not Accounts.Card.guest_no_loot(saved.image.slice(0x200),image.slice(0x200)):
						Protocol.send(peer,PackedInt32Array([Message.SAVE_ACK,player.revision,packet[2],1]));return
				if _commit_updates({peer:update}):real_batch.rt_ticks[peer]=packet[4]
				return
			elif player.save_fight:return
		_commit_updates({peer:update})
		return
	if fid:
		var batch: Dictionary=save_batches.get(fid,{})
		if batch.is_empty() or not peer in batch.peers or fid!=player.save_fight or packet[5]==0 or packet[4]!=batch.round: return
		if batch.pending.has(peer):
			_commit_batch(fid);return
		if peer!=batch.host:
			var saved:=accounts.load_card(player.account,world_digest)
			if saved.has("error") or not Accounts.Card.guest_no_loot(saved.image.slice(0x200),image.slice(0x200)):
				Protocol.send(peer,PackedInt32Array([Message.SAVE_ACK,player.revision,packet[2],1]));return
		var key:=str(packet[4])+":"+str(packet[5])
		if batch.key!="" and batch.key!=key: return
		batch.key=key
		update.result=batch.id+":"+key
		batch.pending[peer]=update
		_commit_batch(fid)
	else:
		_commit_updates({peer:update})

func _commit_updates(pending: Dictionary) -> bool:
	var updates: Array=[]
	for update in pending.values(): updates.append(update)
	var result:=accounts.commit(updates)
	if result.has("error"):
		for peer in pending:
			if players.has(peer): Protocol.send(peer,PackedInt32Array([Message.SAVE_ACK,players[peer].revision,pending[peer].sequence,1]))
		return false
	for peer in pending:
		if not players.has(peer): continue
		var player:=players[peer]
		player.revision=result.revisions[player.account]
		player.last_save_sequence=pending[peer].sequence
		Protocol.send(peer,PackedInt32Array([Message.SAVE_ACK,player.revision,player.last_save_sequence,0]))
	return true

func _commit_batch(fid: int) -> void:
	var batch: Dictionary=save_batches.get(fid,{})
	if batch.is_empty() or batch.pending.size()!=batch.peers.size() or batch.pending.is_empty(): return
	if not _commit_updates(batch.pending): return
	var terminal: bool=batch.key.ends_with(":2")
	batch.last_round=int(batch.key.get_slice(":",0))
	batch.pending.clear();batch.key=""
	if terminal:
		for peer in batch.peers:
			if players.has(peer): players[peer].save_fight=0
		save_batches.erase(fid)

func _recover_guest_journal(peer:ENetPacketPeer,batch:Dictionary)->void:
	if not batch.get("realtime",false) or peer==batch.host:return
	var journal:PackedInt32Array=batch.rt_journal
	if journal.size()!=Protocol.RT_JOURNAL_WORDS or journal[1]<=int(batch.rt_ticks.get(peer,0)):return
	var player:=players[peer]
	var saved:=accounts.load_card(player.account,world_digest)
	if saved.has("error"):return
	var image:PackedByteArray=saved.image.duplicate()
	var before:=image.slice(0x200)
	var data:=before.duplicate()
	var leader:=Accounts.Card.leader_offset(data)
	if leader<0 or data[leader+5]!=journal[2] or journal[3]<0 or journal[3]>data.decode_u16(leader+0x1c) or journal[4]<0 or journal[4]>data.decode_u16(leader+0x1e) or journal[5]<0 or journal[5]>65535 or journal[6]<0 or journal[6]>255:return
	data.encode_u16(leader+20,maxi(1,journal[3]));data.encode_u16(leader+22,journal[4])
	data.encode_u16(leader+12,journal[5] & ~(1<<14) if journal[3]==0 else journal[5]);data[leader+24]=journal[6]
	var inventory:=Protocol.unblob(journal.slice(7))
	for i in 1024:data[0x774+i]=inventory[i]
	for i in 40:data[leader+0x5c+i]=inventory[1024+i]
	for i in 32:data[0x6a8+i]=inventory[1064+i]
	for i in 128:data[0xb94+i]=inventory[1096+i]
	data.encode_u16(0x70,0)
	data.encode_u16(0x70,Accounts.Card.checksum(data,0,data.size()))
	if not Accounts.Card.guest_no_loot(before,data):return
	for i in data.size():image[0x200+i]=data[i]
	var update:={"id":player.account,"base":saved.revision,"image":image,"result":batch.id+":departure:"+str(journal[1]),"world":world_digest}
	var result:=accounts.commit([update])
	if not result.has("error"):
		player.revision=result.revisions[player.account]
		print("BOF3_RT_GUEST_JOURNAL_RECOVERED tick=",journal[1]," revision=",player.revision," hp=",journal[3]," ap=",journal[4])
func _save_departure(peer: ENetPacketPeer) -> void:
	if not players.has(peer): return
	var fid:=players[peer].save_fight
	if not fid: return
	var batch: Dictionary=save_batches.get(fid,{})
	if batch.is_empty(): return
	_recover_guest_journal(peer,batch)
	batch.peers.erase(peer)
	# An unacknowledged incomplete shared round is discarded for the departing account.
	batch.pending.erase(peer)
	players[peer].save_fight=0
	if not batch.pending.is_empty(): _commit_batch(fid)
	# Survivor now continues independently. A retransmit of a completed, previously
	# acknowledged save is serviced by last_save_sequence before checking fight ID.
	for survivor in batch.peers:
		if players.has(survivor): players[survivor].save_fight=0
	save_batches.erase(fid)
