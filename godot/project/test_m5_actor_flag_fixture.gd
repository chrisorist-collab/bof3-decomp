extends SceneTree
## Private test only: duplicate a generated account card and exercise the
## original type-9 searched flag. No production account or original card used.
const Card:=preload("res://online_card.gd")
const Codec:=preload("res://area_codec.gd")
const Program:=preload("res://area_program.gd")
func _initialize()->void:
	var args:=OS.get_cmdline_user_args()
	if args.size()!=3: quit(2);return
	# The destination must be a dedicated copy created by the test launcher.
	var dir:=args[1]
	var account:=args[2].to_lower().sha256_text()
	var path:=dir.path_join(account)
	var current:=path.path_join("current.mcr")
	var meta_file:=path.path_join("account.json")
	var card:=FileAccess.get_file_as_bytes(current)
	var meta:Variant=JSON.parse_string(FileAccess.get_file_as_string(meta_file))
	if not meta is Dictionary or not Card.valid(card) or Card.digest(card)!=meta.digest:
		printerr("Invalid private fixture card");quit(1);return
	var image:=card.slice(Card.BLOCK,Card.BLOCK+Card.HEADER+Card.DATA)
	var source:=Codec.read_original(args[0],9)
	var info:=Program.inspect(source)
	var edited:Dictionary={}
	for row in info.setup_inventory.records:
		if row.type==9:
			edited=row;break
	if edited.is_empty(): quit(1);return
	var off:=int(edited.source_address)-int(info.setup)
	var flag:=int(info.setup_bytes[off+8])
	var hide:bool=(int(info.setup_bytes[off+12])&1)!=0
	if image.decode_u16(Card.HEADER+0x24)!=9:
		printerr("Expected actual Cedar saved location");quit(1);return
	var bitpos:=Card.HEADER+0x6ec+flag/8
	var was:bool=(image[bitpos]&(1<<(flag%8)))!=0
	image[bitpos]=image[bitpos]|(1<<(flag%8))
	image.encode_u16(Card.HEADER+0x70,0)
	image.encode_u16(Card.HEADER+0x70,Card.checksum(image,Card.HEADER,Card.DATA))
	var new_card:=Card.build(image)
	if not Card.valid(new_card): quit(1);return
	meta.digest=Card.digest(new_card)
	var file:=FileAccess.open(current,FileAccess.WRITE);file.store_buffer(new_card);file.close()
	file=FileAccess.open(meta_file,FileAccess.WRITE);file.store_string(JSON.stringify(meta));file.close()
	print("M5_ACTOR_FLAG_FIXTURE offset=",off," flag=",flag," previous=",was," searched=true native_hides=",hide)
	quit(0 if not was else 1)
