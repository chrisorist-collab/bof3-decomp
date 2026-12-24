extends SceneTree
const Media:=preload("res://disc_media.gd")
const Codec:=preload("res://area_codec.gd")
var failures:=0
func check(condition:bool,label:String)->void:
	if not condition:
		failures+=1
		printerr(label)

func record(lba:int,bytes:int,is_dir:bool,name:String)->PackedByteArray:
	var n:=name.to_ascii_buffer()
	var r:=PackedByteArray()
	r.resize(33+n.size()+(1 if n.size()%2==0 else 0))
	r[0]=r.size()
	r.encode_u32(2,lba)
	r.encode_u32(10,bytes)
	r[25]=2 if is_dir else 0
	r[28]=1
	r[31]=1
	r[32]=n.size()
	for i in n.size(): r[33+i]=n[i]
	return r

func make_sector(payload:PackedByteArray)->PackedByteArray:
	var raw:=PackedByteArray()
	raw.resize(2352)
	raw[15]=2
	raw[18]=8
	raw[22]=8
	for i in payload.size(): raw[24+i]=payload[i]
	return raw

func write_fixture(path:String,corrupt:bool=false)->void:
	var f:=FileAccess.open(path,FileAccess.WRITE)
	for lba in 24:
		var p:=PackedByteArray()
		p.resize(2048)
		match lba:
			16:
				p[0]=1
				var descriptor:="CD001".to_ascii_buffer()
				for i in descriptor.size(): p[i+1]=descriptor[i]
				p[6]=1
				var root:=record(20,2048,true,"R")
				for i in root.size(): p[156+i]=root[i]
			20:
				var directory:=record(21,2048,true,"BIN")
				for i in directory.size(): p[i]=directory[i]
			21:
				var directory:=record(22,2048,true,"WORLD00")
				for i in directory.size(): p[i]=directory[i]
			22:
				var row:=record(23,2048,false,"AREA000.EMI;1")
				if corrupt: row.encode_u32(2,2000)
				for i in row.size(): p[i]=row[i]
			23:
				for i in p.size(): p[i]=i%251
		f.store_buffer(make_sector(p))
	f.close()

func _initialize()->void:
	var args:=OS.get_cmdline_user_args()
	if args.size()!=1:
		quit(2)
		return
	var dir:=args[0]
	var bin:=dir.path_join("fixture.bin")
	var cue:=dir.path_join("fixture.cue")
	write_fixture(bin)
	var cf:=FileAccess.open(cue,FileAccess.WRITE)
	cf.store_string('FILE "fixture.bin" BINARY\n  TRACK 01 MODE2/2352\n    INDEX 01 00:00:00\n')
	cf.close()
	var expected:=PackedByteArray()
	expected.resize(2048)
	for i in expected.size(): expected[i]=i%251
	var before:=FileAccess.get_sha256(bin)
	check(Media.read_file(bin,"BIN/WORLD00/AREA000.EMI",2048)==expected,"BIN lookup failed")
	check(Media.read_file(cue,"bin/world00/area000.emi",2048)==expected,"CUE lookup failed")
	check(Media.read_file(bin,"BIN/WORLD00/AREA000.EMI",2047).is_empty(),"Wrong size accepted")
	check(Media.read_file(bin,"BIN/WORLD00/AREA001.EMI",2048).is_empty(),"Missing entry accepted")
	check(not Codec.check_media(bin).ok,"Synthetic disc passed original verification")
	check(FileAccess.get_sha256(bin)==before,"Source fixture changed")
	write_fixture(dir.path_join("bad.bin"),true)
	check(Media.read_file(dir.path_join("bad.bin"),"BIN/WORLD00/AREA000.EMI",2048).is_empty(),"Invalid extent accepted")
	print("M5_DISC_MEDIA failures=",failures)
	quit(0 if failures==0 else 1)
