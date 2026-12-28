extends RefCounted

const ADDRESS := "127.0.0.1"
const PORT := 7000
static func port() -> int:
	var override:=OS.get_environment("BOF3_ONLINE_PORT")
	var value:=int(override)
	return value if value>=1024 and value<=65535 else PORT
const IDs:=preload("res://area_identity.gd")
const VERSION := 93
const AREA_COUNT := IDs.NATIVE_COUNT
const CUSTOM_STARTER:=IDs.CUSTOM_STARTER
const AREA := 0
const SPAWN_PROFILE := 1
const SLOTS := 2
const TIMEOUT_MS := 5000
const LOAD_MS := 30000
const HEARTBEAT_MS := 1000
const POSE_MS := 50
const INTERPOLATION_MS := 100

enum Message {
	HELLO, ACCEPT, READY, JOIN, POSE, LEAVE, LEFT, PING, REJECT,
	ACTIVITY, TRAVEL, WARP, TRAVEL_DENIED, OPEN_BATTLE, BATTLE_STATE,
	JOIN_FIGHT, OFFER, SNAPSHOT, ACK, COMMIT, CLOSE, ROUND_CHOICE,
	BATTLE_CHECKPOINT, BATTLE_TRACE, ROUND_OPEN, ROUND_TIMER, ROUND_RESOLVE, AREA_VISIT, AUTH_REQUEST, AUTH_REPLY, SAVE_UPDATE, SAVE_ACK, RT_INTENT, RT_JOURNAL,
}
enum Rejection { VERSION, FULL, LOAD_TIMEOUT }
enum Phase { OFFLINE, CONNECTING, LOADING, IN_FIELD, SPAWN_FAILED, MENU, RETURNING, SETUP, AUTH }
enum Command { NONE, ACCEPT, CANCEL, TRAVEL, JOIN_CLOSED, JOIN_OFFER, JOIN_COMMIT, BATTLE_OUTCOME = 8 }
enum Activity { FREE, BUSY, BATTLE, JOIN_PENDING, GUEST, DEBUG, SCRIPT }
enum CloseReason { CANCELLED, ENDED, TIMEOUT, VICTORY, ESCAPE, DEFEAT, DISCONNECTED, REJECTED }
const CEDAR_WOODS := 9
const SNAPSHOT_WORDS := 50
enum RoundPhase { IDLE, SELECTING, LOCKED, RESOLVING }
const GUEST_COMMAND_MS := 10000
const CHOICE_WORDS := 8
const PROFILE_WORDS := 338
const CHECKPOINT_WORDS := 8192
const TRACE_WORDS := 19
const RT_INTENT_WORDS := 7
const RT_JOURNAL_WORDS := 313
const TRACE_BATCH := 128
const TRACE_LIMIT := 512
const SYNC_TIMEOUT_MS := 10000
const AREAS := {AREA: "McNeil", CEDAR_WOODS: "Cedar Woods before Nue", CUSTOM_STARTER: "Starter Meadow (custom)"}
const WORD_COUNTS := [4, 3, 12, 12, 9, 1, 2, 1, 2, 3, 2, 3, 1, 2, 4,
		9 + PROFILE_WORDS, 2 + PROFILE_WORDS, SNAPSHOT_WORDS + 2, 3, 3, 3, 3 + CHOICE_WORDS, CHECKPOINT_WORDS + 2, 0,
		4, 4, 4 + CHOICE_WORDS * 2, 3, 53, 1244, 1202, 4, 2 + RT_INTENT_WORDS, 2 + RT_JOURNAL_WORDS]


static func send(peer: ENetPacketPeer, words: PackedInt32Array) -> void:
	if peer == null or peer.get_state() != ENetPacketPeer.STATE_CONNECTED:
		return
	var packet := PackedByteArray()
	packet.resize(words.size() * 4)
	for index in words.size():
		packet.encode_s32(index * 4, words[index])
	var is_pose := words[0] == Message.POSE
	peer.send(1 if is_pose else 0, packet, 0 if is_pose else ENetPacketPeer.FLAG_RELIABLE)


static func receive(peer: ENetPacketPeer, channel: int) -> PackedInt32Array:
	var packet := peer.get_packet()
	if packet.size() < 4 or packet.size() % 4 or packet.size() > (CHECKPOINT_WORDS+2) * 4:
		return PackedInt32Array()
	var kind := packet.decode_s32(0)
	if kind < 0 or kind >= WORD_COUNTS.size():
		return PackedInt32Array()
	if kind == Message.BATTLE_TRACE:
		var words := packet.size() >> 2
		if words < 3 + TRACE_WORDS or words > 3 + TRACE_BATCH * TRACE_WORDS or (words - 3) % TRACE_WORDS:
			return PackedInt32Array()
	elif packet.size() != WORD_COUNTS[kind] * 4:
		return PackedInt32Array()
	if channel != (1 if kind == Message.POSE else 0):
		return PackedInt32Array()
	var result := PackedInt32Array()
	for offset in range(0, packet.size(), 4):
		result.append(packet.decode_s32(offset))
	if kind in [Message.READY, Message.JOIN, Message.POSE]:
		if (result[2] < 0 or result[3] < 0 or result[3] >= 256 * 65536
				or result[4] < 0 or result[4] >= 256 * 65536
				or result[6] < 0 or result[6] > 7 or result[7] < 0 or result[7] > 2):
			return PackedInt32Array()
	if kind in [Message.READY, Message.JOIN] and not valid_identity(result.slice(9, 12)):
		return PackedInt32Array()
	return result


# Native NameEntry grid, excluding the five command cells. Zero/0xff are
# the original bounded padding/blank conventions. Names are exactly five bytes.
const NAME_GLYPHS := [0, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 60, 61, 62, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175, 176, 177, 178, 179, 180, 181, 182, 183, 184, 185, 186, 187, 188, 189, 190, 191, 192, 193, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226, 227, 228, 229, 230, 231, 232, 233, 234, 235, 236, 237, 238, 239, 240, 241, 242, 243, 244, 245, 246, 247, 248, 249, 250, 251, 252, 255]


static func profile_identity(profile: PackedInt32Array) -> PackedInt32Array:
	if profile.size() < 2:
		return PackedInt32Array()
	return PackedInt32Array([(profile[1] >> 8) & 255, profile[0], profile[1] & 255])


static func valid_identity(identity: PackedInt32Array) -> bool:
	if identity.size() != 3 or identity[0] < 0 or identity[0] > 6 or identity[2] < 0 or identity[2] > 255:
		return false
	var nonblank := false
	for i in range(5):
		var glyph := (identity[1] >> (8 * i)) & 255 if i < 4 else identity[2]
		if glyph not in NAME_GLYPHS:
			return false
		nonblank = nonblank or glyph not in [0, 255]
	return nonblank


static func motion_packet(kind: int, id: int, sequence: int, pose: PackedInt32Array, visit: int) -> PackedInt32Array:
	var words := PackedInt32Array([kind, id, sequence])
	words.append_array(pose)
	words.append(visit)
	return words


static func playtest_enabled() -> bool:
	return OS.is_debug_build() or OS.get_environment("BOF3_ONLINE_PLAYTEST") == "1"



# Fixed-size bounded byte sections, encoded on the reliable channel.
const AUTH_REQUEST_WORDS := 53
const AUTH_REPLY_WORDS := 8 + (32+32+96+0x12b0)/4
const SAVE_WORDS := 6 + 0x12b0/4
static func blob(bytes: PackedByteArray, size: int) -> PackedInt32Array:
	var bounded:=bytes.duplicate()
	bounded.resize(size)
	var result:=PackedInt32Array()
	for i in range(0,size,4): result.append(bounded.decode_s32(i))
	return result
static func unblob(words: PackedInt32Array) -> PackedByteArray:
	var result:=PackedByteArray()
	result.resize(words.size()*4)
	for i in words.size(): result.encode_s32(i*4,words[i])
	return result
static func auth_request(op: int, name: String, secret: PackedByteArray, world_digest: String = "0000000000000000000000000000000000000000000000000000000000000000") -> PackedInt32Array:
	var n:=name.to_utf8_buffer()
	if n.size()>32 or secret.size()>128: return PackedInt32Array()
	var result:=PackedInt32Array([Message.AUTH_REQUEST,VERSION,op,n.size(),secret.size()])
	n.resize(32);n.append_array(secret)
	result.append_array(blob(n,160))
	var digest:=world_digest.hex_decode()
	if digest.size()!=32 or digest.hex_encode()!=world_digest: return PackedInt32Array()
	result.append_array(blob(digest,32))
	return result
static func auth_reply(status: int, revision: int, area: int, name: String, token: PackedByteArray, error: String, image: PackedByteArray) -> PackedInt32Array:
	var n:=name.to_utf8_buffer()
	var e:=error.to_ascii_buffer()
	var p:=PackedInt32Array([Message.AUTH_REPLY,status,revision,area,n.size(),token.size(),mini(e.size(),96),image.size()])
	p.append_array(blob(n,32));p.append_array(blob(token,32));p.append_array(blob(e,96));p.append_array(blob(image,0x12b0))
	return p
