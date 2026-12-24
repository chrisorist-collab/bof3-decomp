extends SceneTree
const Store=preload("res://online_accounts.gd")
const Card=preload("res://online_card.gd")
func _initialize():
	call_deferred("run")
func check(ok: bool, label: String):
	if not ok:
		push_error("M4_FAIL "+label)
		quit(1)
		assert(ok,label)
func image(character: int, name: String, x: int) -> PackedByteArray:
	var bytes:=PackedByteArray()
	bytes.resize(Card.HEADER+Card.DATA)
	bytes[0]=83; bytes[1]=67; bytes[2]=19; bytes[3]=1
	var p:=Card.HEADER
	bytes.encode_u16(p+0x24,0)
	bytes.encode_u32(p+0x28,x*65536)
	bytes.encode_u32(p+0x2c,19*65536)
	for i in range(6): bytes[p+Card.LEADER+i]=character if i in [0,3] else 255
	for i in range(8): bytes[p+0x90+i*Card.CHAR_SIZE+5]=i
	var c:=p+0x90+character*Card.CHAR_SIZE
	for i in name.length(): bytes[c+i]=name.unicode_at(i); bytes[p+Card.SUMMARY+i]=name.unicode_at(i)
	bytes[c+6]=1; bytes[p+Card.SUMMARY+8]=1; bytes[p+Card.SUMMARY+5]=character
	bytes.encode_u16(c+0x1c,20); bytes.encode_u16(c+20,20)
	for i in 9: bytes.encode_u16(p+0xcbc+i*2,1<<i)
	bytes.encode_u16(p+0x70,Card.checksum(bytes,p,Card.DATA))
	return bytes
func run():
	var b: Node=ClassDB.instantiate("BOF3RuntimeNode")
	root.add_child(b)
	var salt: PackedByteArray="0123456789abcdef".to_utf8_buffer()
	var hash: PackedByteArray=b.call("account_hash","test-password".to_utf8_buffer(),salt)
	check(hash.size()==32,"argon2id")
	print("M4_ARGON2ID ",hash.hex_encode())
	var dir:=OS.get_environment("BOF3_ONLINE_ACCOUNT_DIR")
	var s:=Store.new(b,dir)
	check(s.healthy,"store ready")
	check(s.authenticate("ab","123456".to_utf8_buffer(),true,false).has("error"),"short username")
	check(s.authenticate("Alice","12345".to_utf8_buffer(),true,false).has("error"),"short password")
	var a:=s.authenticate(" Alice ","123456".to_utf8_buffer(),true,false)
	check(a.has("id"),"create "+str(a))
	check(s.authenticate("ALICE","123456".to_utf8_buffer(),true,false).has("error"),"duplicate")
	check(s.authenticate("alice","wrongxx".to_utf8_buffer(),false,false).has("error"),"wrong secret")
	check(s.authenticate("alice","123456".to_utf8_buffer(),false,false).get("id","")==a.id,"case insensitive")
	var token:=s.issue_token(a.id)
	check(token.size()==32 and s.authenticate("alice",token,false,true).get("id","")==a.id,"token")
	var bob:=s.authenticate("Bob","Abcdef".to_utf8_buffer(),true,false)
	check(bob.has("id"),"second")
	var one:=image(2,"GARR",21)
	check(Card.valid(Card.build(one)),"non-Ryu card")
	var r:=s.commit([{"id":a.id,"base":0,"image":one,"result":"start-A"},{"id":bob.id,"base":0,"image":image(1,"NINA",22),"result":"start-B"}])
	check(r.has("revisions"),"initial save "+str(r))
	var next:=image(2,"GARR",25)
	check(s.commit([{"id":a.id,"base":1,"image":next,"result":"move-A"}]).has("revisions"),"move")
	check(s.commit([{"id":a.id,"base":1,"image":next,"result":"move-A"}]).get("revisions",{}).get(a.id,0)==2,"retry")
	check(s.commit([{"id":a.id,"base":1,"image":one,"result":"stale"}]).has("error"),"stale")
	s=Store.new(b,dir)
	check(s.load_card(a.id).get("image",PackedByteArray())==next,"restart")
	check(s.load_card(bob.id).get("image",PackedByteArray())==image(1,"NINA",22),"account isolation")
	check(b.call("account_write",dir.path_join(a.id).path_join("current.mcr"),PackedByteArray([1])),"corrupt fixture")
	check(s.load_card(a.id).get("image",PackedByteArray())==one,"backup recovery")
	# Simulate a crash after the journal is durable and only one card was replaced.
	var records: Array=[]
	for entry in [[a.id,image(2,"GARR",26)],[bob.id,image(1,"NINA",26)]]:
		var id: String=entry[0]
		var m: Dictionary=s._meta(id)
		var old: PackedByteArray=s._card(s._path(id,"current.mcr"))
		var card:=Card.build(entry[1])
		m.revision=int(m.revision)+1;m.digest=Card.digest(card);m.backup_digest=Card.digest(old);m.last_result="paired-after-crash"
		records.append({"id":id,"meta":m,"card":Marshalls.raw_to_base64(card),"backup":Marshalls.raw_to_base64(old)})
	check(s._write(dir.path_join("pending.json"),{"records":records}),"journal fixture")
	check(b.call("account_write",s._path(a.id,"current.mcr"),Marshalls.base64_to_raw(records[0].card)),"partial apply")
	s=Store.new(b,dir)
	check(s.healthy and s.load_card(a.id).image==image(2,"GARR",26) and s.load_card(bob.id).image==image(1,"NINA",26),"atomic restart recovery")
	var expired: Dictionary=s._meta(a.id);expired.token_expiry=1
	check(s._write(s._path(a.id,"account.json"),expired),"expiry fixture")
	check(s.authenticate("Alice",token,false,true).has("error"),"expired token")
	check(b.call("account_write",s._path(a.id,"current.mcr"),PackedByteArray([1])),"corrupt latest")
	check(b.call("account_write",s._path(a.id,"backup.mcr"),PackedByteArray([1])),"corrupt backup")
	check(s.load_card(a.id).has("error"),"both corrupted fail closed")
	var custom:=s.authenticate("CustomWorld","123456".to_utf8_buffer(),true,false)
	var world:="b".repeat(64)
	var authored:=image(0,"Ryu",25)
	check(s.commit([{"id":custom.id,"base":0,"image":authored,"result":"custom-start","world":world}]).has("revisions"),"custom save")
	var saved_hash:=Card.digest(s._card(s._path(custom.id,"current.mcr")))
	check(s.load_card(custom.id).has("error"),"retail refuses custom position")
	check(s.load_card(custom.id,"c".repeat(64)).has("error"),"changed manifest refuses custom position")
	check(s.commit([{"id":custom.id,"base":1,"image":authored,"result":"wrong-world","world":"c".repeat(64)}]).has("error"),"wrong world commit")
	check(s.load_card(custom.id,world).image==authored and Card.digest(s._card(s._path(custom.id,"current.mcr")))==saved_hash,"custom character preserved")
	print("M5_WORLD_SAVE_OK")
	print("M4_ACCOUNT_STORE_OK")
	quit(0)
