extends RefCounted
const Card := preload("res://online_card.gd")
const TOKEN_LIFETIME := 86400 * 30
const JOURNAL := "pending.json"
var native: Node
var root: String
var healthy := false
var crypto := Crypto.new()

func _init(bridge: Node, directory: String) -> void:
	native=bridge
	root=directory
	if DirAccess.make_dir_recursive_absolute(ProjectSettings.globalize_path(root)) != OK:
		return
	healthy=_recover()

static func directory() -> String:
	var path := OS.get_environment("BOF3_ONLINE_ACCOUNT_DIR")
	return path if not path.is_empty() else "user://online-server"

func _path(id: String, file: String) -> String:
	return root.path_join(id).path_join(file)

func _valid_id(id: String) -> bool:
	return id.length()==64 and id.hex_decode().size()==32 and id.hex_decode().hex_encode()==id

func _json(path: String) -> Dictionary:
	if not FileAccess.file_exists(path):
		return {}
	var f := FileAccess.open(path,FileAccess.READ)
	if not f or f.get_length()>4*1024*1024:
		return {}
	var value: Variant=JSON.parse_string(f.get_as_text())
	return value if value is Dictionary else {}

func _write(path: String, value: Dictionary) -> bool:
	return native.call("account_write",path,JSON.stringify(value).to_utf8_buffer())

func _meta(id: String) -> Dictionary:
	if not _valid_id(id):
		return {}
	var m:=_json(_path(id,"account.json"))
	if m.get("id","")!=id or str(m.get("salt","")).length()!=32 or str(m.get("password","")).length()!=64 or not m.has("revision"):
		return {}
	return m

func authenticate(username: String, secret: PackedByteArray, create: bool, token_login: bool) -> Dictionary:
	if not healthy:
		return {"error":"Server storage unavailable."}
	username=username.strip_edges()
	if username.length()<3 or username.length()>32:
		return {"error":"Username must be 3 to 32 characters."}
	for c in username:
		if c.unicode_at(0)<32 or c.unicode_at(0)>126:
			return {"error":"Use printable username characters."}
	if not token_login and (secret.get_string_from_utf8().length()<6 or secret.size()>128):
		return {"error":"Password must be 6 or more characters (128-byte maximum)."}
	var id:=username.to_lower().sha256_text()
	var path:=_path(id,"account.json")
	var m:=_meta(id)
	if create:
		if FileAccess.file_exists(path) or DirAccess.dir_exists_absolute(ProjectSettings.globalize_path(root.path_join(id))):
			return {"error":"Username unavailable."}
		var salt:=crypto.generate_random_bytes(16)
		var hashed: PackedByteArray=native.call("account_hash",secret,salt)
		if hashed.size()!=32:
			return {"error":"Server password service unavailable."}
		if DirAccess.make_dir_recursive_absolute(ProjectSettings.globalize_path(root.path_join(id)))!=OK:
			return {"error":"Server storage unavailable."}
		m={"id":id,"username":username,"salt":salt.hex_encode(),"password":hashed.hex_encode(),"revision":0,"digest":"","backup_digest":"","last_result":""}
		if not _write(path,m):
			return {"error":"Server storage unavailable."}
	elif m.is_empty():
		# Same expensive operation for an unknown account, avoiding a cheap username timing probe.
		if not token_login:
			var unused: PackedByteArray=native.call("account_hash",secret,crypto.generate_random_bytes(16))
		return {"error":"Incorrect username or password."}
	else:
		if token_login:
			if secret.size()!=32 or int(m.get("token_expiry",0))<=int(Time.get_unix_time_from_system()) or not native.call("account_equal",Card.digest(secret).hex_decode(),str(m.get("token_digest","")).hex_decode()):
				return {"error":"Shortcut expired. Enter password."}
		else:
			var hashed: PackedByteArray=native.call("account_hash",secret,str(m.salt).hex_decode())
			if not native.call("account_equal",hashed,str(m.password).hex_decode()):
				return {"error":"Incorrect username or password."}
	return {"id":id,"username":m.username}

func issue_token(id: String) -> PackedByteArray:
	var m:=_meta(id)
	if not healthy or m.is_empty():
		return PackedByteArray()
	var token:=crypto.generate_random_bytes(32)
	m.token_digest=Card.digest(token)
	m.token_expiry=int(Time.get_unix_time_from_system())+TOKEN_LIFETIME
	return token if _write(_path(id,"account.json"),m) else PackedByteArray()

func _card(path: String) -> PackedByteArray:
	var f:=FileAccess.open(path,FileAccess.READ)
	return f.get_buffer(Card.SIZE) if f and f.get_length()==Card.SIZE else PackedByteArray()

const RETAIL_WORLD:="0000000000000000000000000000000000000000000000000000000000000000"
func load_card(id: String,world:String=RETAIL_WORLD,compatible_previous:Variant="",legacy_starter_previous:Array[String]=[]) -> Dictionary:
	var m:=_meta(id)
	if not healthy or m.is_empty():
		return {"error":"Server storage unavailable."}
	if int(m.revision)==0:
		if FileAccess.file_exists(_path(id,"current.mcr")) or FileAccess.file_exists(_path(id,"backup.mcr")):
			return {"error":"Character save metadata invalid."}
		return {"revision":0,"image":PackedByteArray()}
	var stored_world:=str(m.get("world",RETAIL_WORLD))
	var card:=_card(_path(id,"current.mcr"))
	if stored_world!=world:
		if stored_world in legacy_starter_previous:return _migrate_starter_card(id,m,card,world,legacy_starter_previous)
		if not ((compatible_previous is String and not compatible_previous.is_empty() and stored_world==compatible_previous) or (compatible_previous is Array and stored_world in compatible_previous)):
			return {"error":"Saved position belongs to another map manifest. Restore that world or contact server owner."}
		if not Card.valid(card) or Card.digest(card)!=m.digest:
			return {"error":"Restore the previous world to recover this save before upgrading."}
		# A server-verified position-compatible revision changes only the account's
		# manifest binding. Preserve current and backup card bytes exactly.
		if str(m.get("backup_world",RETAIL_WORLD))==stored_world:
			var old_backup:=_card(_path(id,"backup.mcr"))
			if Card.valid(old_backup) and Card.digest(old_backup)==m.get("backup_digest",""):m.backup_world=world
		m.world=world
		m.revision=int(m.revision)+1
		m.last_result=""
		if not _write(_path(id,"account.json"),m):
			return {"error":"Could not update saved world binding."}
		print("M5_STARTER_WORLD_UPGRADED revision=",m.revision)
		return {"revision":int(m.revision),"image":card.slice(Card.BLOCK,Card.BLOCK+Card.HEADER+Card.DATA)}
	if Card.valid(card) and Card.digest(card)==m.digest:
		return {"revision":int(m.revision),"image":card.slice(Card.BLOCK,Card.BLOCK+Card.HEADER+Card.DATA)}
	if str(m.get("backup_world",RETAIL_WORLD))!=world:
		return {"error":"Backup belongs to another map manifest."}
	var backup:=_card(_path(id,"backup.mcr"))
	if not Card.valid(backup) or Card.digest(backup)!=m.get("backup_digest",""):
		return {"error":"Character save and backup unreadable. Contact server owner."}
	# Do not roll the revision backwards. Preserve the verified backup.
	m.revision=int(m.revision)+1
	m.digest=Card.digest(backup)
	if not native.call("account_write",_path(id,"current.mcr"),backup) or not _write(_path(id,"account.json"),m):
		return {"error":"Character save recovery failed."}
	return {"revision":int(m.revision),"image":backup.slice(Card.BLOCK,Card.BLOCK+Card.HEADER+Card.DATA)}

# Each update is an authenticated account ID, base revision, native image and stable result ID.
# A durable journal publishes both accounts together. No acknowledgment until all files commit.
func commit(updates: Array) -> Dictionary:
	if not healthy or updates.is_empty() or updates.size()>2:
		return {"error":"Server storage unavailable."}
	var records: Array=[]
	var revisions: Dictionary={}
	for u in updates:
		var id: String=u.id
		var m:=_meta(id)
		if m.is_empty() or revisions.has(id):
			return {"error":"Invalid account."}
		var revision:=int(m.revision)
		if not str(u.result).is_empty() and u.result==m.get("last_result",""):
			revisions[id]=revision
			continue
		if int(u.base)!=revision:
			return {"error":"Stale save revision."}
		var world:=str(u.get("world",RETAIL_WORLD))
		if revision and str(m.get("world",RETAIL_WORLD))!=world:
			return {"error":"Saved world manifest changed."}
		var next:=Card.build(u.image)
		if next.is_empty():
			return {"error":"Invalid character save."}
		var old:=PackedByteArray()
		if revision:
			old=_card(_path(id,"current.mcr"))
			if not Card.valid(old) or Card.digest(old)!=m.digest:
				return {"error":"Current save unreadable."}
			var prev:=Card.payload(old)
			var after:=Card.payload(next)
			if prev[Card.LEADER]!=after[Card.LEADER] or prev.slice(Card.SUMMARY,Card.SUMMARY+5)!=after.slice(Card.SUMMARY,Card.SUMMARY+5):
				return {"error":"Character identity cannot change."}
		m.backup_world=str(m.get("world",RETAIL_WORLD))
		m.world=world
		m.revision=revision+1
		m.backup_digest=Card.digest(old) if not old.is_empty() else ""
		m.digest=Card.digest(next)
		m.last_result=u.result
		revisions[id]=int(m.revision)
		records.append({"id":id,"meta":m,"card":Marshalls.raw_to_base64(next),"backup":Marshalls.raw_to_base64(old) if not old.is_empty() else ""})
	if records.is_empty():
		return {"revisions":revisions}
	if not _write(root.path_join(JOURNAL),{"records":records}):
		return {"error":"Save journal unavailable."}
	healthy=_recover()
	return {"revisions":revisions} if healthy else {"error":"Save pending recovery."}

func _recover() -> bool:
	var journal:=root.path_join(JOURNAL)
	if not FileAccess.file_exists(journal):
		return true
	var value:=_json(journal)
	var records: Variant=value.get("records",[])
	if not records is Array or records.is_empty() or records.size()>2:
		return false
	# Validate every participant before modifying either card.
	for r in records:
		if not r is Dictionary or not _valid_id(str(r.get("id",""))):
			return false
		var m: Dictionary=r.meta
		var card:=Marshalls.base64_to_raw(r.card)
		var backup:=Marshalls.base64_to_raw(r.backup)
		if m.get("id","")!=r.id or not Card.valid(card) or Card.digest(card)!=m.digest:
			return false
		if not backup.is_empty() and (not Card.valid(backup) or Card.digest(backup)!=m.backup_digest):
			return false
	for r in records:
		var id: String=r.id
		var backup:=Marshalls.base64_to_raw(r.backup)
		if not backup.is_empty() and not native.call("account_write",_path(id,"backup.mcr"),backup):
			return false
		if not native.call("account_write",_path(id,"current.mcr"),Marshalls.base64_to_raw(r.card)) or not _write(_path(id,"account.json"),r.meta):
			return false
	# If interrupted before deletion, replaying the identical journal is safe.
	return DirAccess.remove_absolute(ProjectSettings.globalize_path(journal))==OK

## A logical area migration differs from the old manifest-only rebind.
## Validate current and backup first; commit the card/checksum and world
## metadata together through the existing replayable server journal.
func _migrate_starter_card(id:String,m:Dictionary,old:PackedByteArray,world:String,legacy_previous:Array[String])->Dictionary:
	if not Card.valid(old) or Card.digest(old)!=m.digest:return {"error":"Restore verified prior starter save before migration."}
	var next:=Card.remap_starter_card(old)
	if next.is_empty():return {"error":"Starter save logical identity migration failed."}
	var backup:=_card(_path(id,"backup.mcr"))
	if FileAccess.file_exists(_path(id,"backup.mcr")) and backup.is_empty():return {"error":"Starter backup verification failed; originals preserved."}
	if not backup.is_empty() and (not Card.valid(backup) or Card.digest(backup)!=m.get("backup_digest","")):return {"error":"Starter backup verification failed; originals preserved."}
	# Before any journal or metadata change, retain one exact verified copy
	# of the pre-migration account. Retry completes missing snapshot files
	# only; it never overwrites differing existing bytes.
	if not _preserve_starter_snapshot(id,old,backup):return {"error":"Could not preserve the prior starter account; migration cancelled."}
	if not backup.is_empty():
		if str(m.get("backup_world",RETAIL_WORLD)) in legacy_previous:
			backup=Card.remap_starter_card(backup)
			if backup.is_empty():return {"error":"Starter backup migration failed."}
			m.backup_world=world
			m.backup_digest=Card.digest(backup)
	elif not str(m.get("backup_digest","")).is_empty():
		return {"error":"Starter backup missing; originals preserved."}
	m.world=world;m.revision=int(m.revision)+1;m.last_result="";m.digest=Card.digest(next)
	var record:Dictionary={"id":id,"meta":m,"card":Marshalls.raw_to_base64(next),"backup":Marshalls.raw_to_base64(backup) if not backup.is_empty() else ""}
	if not _write(root.path_join(JOURNAL),{"records":[record]}):return {"error":"Starter ID migration journal unavailable."}
	healthy=_recover()
	if not healthy:return {"error":"Starter ID migration pending storage recovery."}
	print("M5_STARTER_AREA_MIGRATED revision=",m.revision," area=",next.decode_u16(Card.BLOCK+Card.HEADER+0x24))
	return {"revision":int(m.revision),"image":next.slice(Card.BLOCK,Card.BLOCK+Card.HEADER+Card.DATA)}

func _preserve_starter_snapshot(id:String,card:PackedByteArray,backup:PackedByteArray)->bool:
	var account_dir:=DirAccess.open(root.path_join(id))
	if account_dir==null or account_dir.is_link("migration-area200"):return false
	var folder:=_path(id,"migration-area200")
	var metadata:=FileAccess.open(_path(id,"account.json"),FileAccess.READ)
	if metadata==null or metadata.get_length()<1 or metadata.get_length()>4*1024*1024:return false
	var exact_meta:=metadata.get_buffer(metadata.get_length())
	metadata.close()
	var files:Dictionary={"account.json":exact_meta,"current.mcr":card}
	if not backup.is_empty():files["backup.mcr"]=backup
	elif FileAccess.file_exists(folder.path_join("backup.mcr")):return false
	if DirAccess.make_dir_recursive_absolute(ProjectSettings.globalize_path(folder))!=OK:return false
	var directory:=DirAccess.open(folder)
	if directory==null:return false
	for name:String in files:
		var destination:=folder.path_join(name)
		var bytes:PackedByteArray=files[name]
		if directory.is_link(name):return false
		if FileAccess.file_exists(destination):
			if FileAccess.get_file_as_bytes(destination)!=bytes:return false
		elif not native.call("account_write",destination,bytes):return false
		if FileAccess.get_file_as_bytes(destination)!=bytes:return false
	return true
