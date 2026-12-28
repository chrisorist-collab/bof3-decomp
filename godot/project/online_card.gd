extends RefCounted
# PSX one-block MCR layout; SaveData offsets asserted in include/menu/save_data.h.
const IDs:=preload("res://area_identity.gd")
const SIZE := 0x20000
const BLOCK := 0x2000
const HEADER := 0x200
const DATA := 0x10b0
const NAME := "BASLUS-00422BOF300"
const CHAR_SIZE := 0xa4
const LEADER := 0x682
const SUMMARY := 0xca0
const FRAME := 128

static func digest(bytes: PackedByteArray) -> String:
	var ctx := HashingContext.new()
	ctx.start(HashingContext.HASH_SHA256)
	ctx.update(bytes)
	return ctx.finish().hex_encode()

static func checksum(bytes: PackedByteArray, start: int, count: int) -> int:
	var total := 0
	for i in range(start, start + count):
		total += bytes[i]
	return total & 0xffff

static func frame_xor(bytes: PackedByteArray, offset: int) -> int:
	var value := 0
	for i in range(offset, offset + FRAME - 1):
		value ^= bytes[i]
	return value

static func leader_offset(data: PackedByteArray) -> int:
	if data.size() != DATA or data[LEADER] > 6:
		return -1
	for i in 8:
		var pos := 0x90 + i * CHAR_SIZE
		if data[pos + 5] == data[LEADER]:
			return pos
	return -1

static func valid_payload(data: PackedByteArray) -> bool:
	var leader := leader_offset(data)
	if leader < 0 or data[LEADER+1] != 255 or data[LEADER+2] != 255 or data[LEADER+3] != data[LEADER] or data[LEADER+4] != 255 or data[LEADER+5] != 255:
		return false
	if data[0]>=20 or (data[0x74c]&127)>=20: return false
	if not IDs.valid(data.decode_u16(0x24)) or data.decode_u32(0x28) >= 256*65536 or data.decode_u32(0x2c) >= 256*65536 or data[0x27] > 7:
		return false
	if not data[leader+6] in range(1, 100) or data[SUMMARY+8] != data[leader+6] or data.decode_u32(SUMMARY+16) != data.decode_u32(leader+8):
		return false
	if data.slice(SUMMARY,SUMMARY+5) != data.slice(leader,leader+5) or data[SUMMARY+5] != data[LEADER]:
		return false
	var max_hp:=data.decode_u16(leader+0x1c)
	var max_ap:=data.decode_u16(leader+0x1e)
	if max_hp<1 or max_hp>999 or max_ap>999 or data.decode_u16(leader+20)>max_hp or data.decode_u16(leader+22)>max_ap: return false
	for i in range(6):
		if data[leader+14+i]>=[83,68,68,68,52,52][i]: return false
	for cat in 4:
		for i in 128:
			var item:=data[0x774+cat*128+i]
			var count:=data[0x974+cat*128+i]
			if item>=[92,83,68,52][cat] or count>99 or (item==0 and count!=0): return false
	for i in 9:
		var mask:=data.decode_u16(0xcbc+i*2)
		if not mask: return false
	var expected := data.decode_u16(0x70)
	return (checksum(data,0,DATA) - data[0x70] - data[0x71]) & 0xffff == expected

static func build(image: PackedByteArray) -> PackedByteArray:
	if image.size() != HEADER + DATA or image[0] != 83 or image[1] != 67 or image[2] != 19 or image[3] != 1 or not valid_payload(image.slice(HEADER)):
		return PackedByteArray()
	var card := PackedByteArray()
	card.resize(SIZE)
	card[0]=77
	card[1]=67
	card[127]=frame_xor(card,0)
	for slot in range(1,16):
		var off := slot * FRAME
		card.encode_u32(off,0x51 if slot == 1 else 0xa0)
		card.encode_u16(off+8,0xffff)
		if slot == 1:
			card.encode_u32(off+4,BLOCK)
			var name := NAME.to_ascii_buffer()
			for i in name.size():
				card[off+10+i]=name[i]
		card[off+127]=frame_xor(card,off)
	for slot in range(16,36):
		var off := slot * FRAME
		card.encode_u32(off,0xffffffff)
		card.encode_u16(off+8,0xffff)
		card[off+127]=frame_xor(card,off)
	for i in image.size():
		card[BLOCK+i]=image[i]
	return card

static func valid(card: PackedByteArray) -> bool:
	if card.size()!=SIZE or card[0]!=77 or card[1]!=67 or card[127]!=frame_xor(card,0):
		return false
	for slot in range(1,16):
		var off := slot*FRAME
		if card[off+127]!=frame_xor(card,off):
			return false
		if card.decode_u32(off)!=(0x51 if slot==1 else 0xa0) or card.decode_u16(off+8)!=0xffff:
			return false
	if card.decode_u32(FRAME+4)!=BLOCK or card.slice(FRAME+10,FRAME+10+NAME.length()).get_string_from_ascii()!=NAME:
		return false
	return card[BLOCK]==83 and card[BLOCK+1]==67 and card[BLOCK+2]==19 and card[BLOCK+3]==1 and valid_payload(card.slice(BLOCK+HEADER,BLOCK+HEADER+DATA))

static func payload(card: PackedByteArray) -> PackedByteArray:
	return card.slice(BLOCK+HEADER,BLOCK+HEADER+DATA) if valid(card) else PackedByteArray()

# Guests cannot increase currency or total item ownership in battle. Equipment
# transfers are counted together with the inventory so equipping is not a gain.
static func owned_items(data: PackedByteArray) -> Dictionary:
	var result: Dictionary={}
	for cat in 4:
		for i in 128:
			var item:=data[0x774+cat*128+i]
			if item:
				var key:=cat*256+item
				result[key]=int(result.get(key,0))+data[0x974+cat*128+i]
	var leader:=leader_offset(data)
	if leader>=0:
		for i in 6:
			var item:=data[leader+14+i]
			if item:
				var key: int=[1,2,2,2,3,3][i]*256+item
				result[key]=int(result.get(key,0))+1
	return result

static func guest_no_loot(previous: PackedByteArray, next: PackedByteArray) -> bool:
	if not valid_payload(previous) or not valid_payload(next): return false
	if previous.decode_u32(0x678)!=next.decode_u32(0x678) or previous.decode_u32(0x758)!=next.decode_u32(0x758): return false
	var old:=owned_items(previous)
	var current:=owned_items(next)
	for key in current:
		if int(current[key])>int(old.get(key,0)): return false
	return true

## Server-only logical area migration; all other card bytes are preserved,
## including character progress, inventory, runtime state, and saved coordinates.
static func remap_starter_card(card:PackedByteArray)->PackedByteArray:
	if not valid(card):return PackedByteArray()
	var out:=card.duplicate()
	var data_offset:=BLOCK+HEADER
	if out.decode_u16(data_offset+0x24)!=IDs.STARTER_CARRIER:return out
	out.encode_u16(data_offset+0x24,IDs.CUSTOM_STARTER)
	out.encode_u16(data_offset+0x70,0)
	out.encode_u16(data_offset+0x70,checksum(out,data_offset,DATA))
	return out if valid(out) else PackedByteArray()
