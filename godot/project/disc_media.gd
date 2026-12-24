extends RefCounted
## Read-only MODE2/2352 ISO9660 source, matching Classic disc_cue.cpp.
## Reads only requested data files; never extracts a disc or exports payloads.
const RAW:=2352
const DATA:=2048
const PAYLOAD:=24
const MAX_DIR:=1024*1024

static func _track(path:String)->String:
	if path.get_extension().to_lower()=="bin":
		return path
	if path.get_extension().to_lower()!="cue":
		return ""
	var cue:=FileAccess.open(path,FileAccess.READ)
	if cue==null or cue.get_length()>65536:
		return ""
	for line in cue.get_as_text().split("\n"):
		var clean:=line.strip_edges()
		if not clean.to_upper().begins_with("FILE "): continue
		var first:=clean.find('"')
		var last:=clean.find('"',first+1)
		if first<0 or last<=first+1: return ""
		var filename:=clean.substr(first+1,last-first-1).replace("\\","/")
		# Same-directory relative image; no implicit external paths.
		if filename.is_absolute_path() or ":" in filename or ".." in filename.split("/"): return ""
		if clean.substr(last+1).strip_edges().to_upper()!="BINARY": return ""
		return path.get_base_dir().path_join(filename)
	return ""

static func _sector(file:FileAccess,lba:int)->PackedByteArray:
	if lba<0 or (lba+1)*RAW>file.get_length(): return PackedByteArray()
	file.seek(lba*RAW)
	var raw:=file.get_buffer(RAW)
	if raw.size()!=RAW or raw[15]!=2 or (raw[18]&0x20)!=0: return PackedByteArray()
	if raw.slice(16,20)!=raw.slice(20,24): return PackedByteArray()
	return raw.slice(PAYLOAD,PAYLOAD+DATA)

static func _record(data:PackedByteArray,p:int,total:int)->Dictionary:
	if p<0 or p+34>data.size(): return {}
	var length:=int(data[p])
	var namesize:=int(data[p+32])
	if length<34 or p+length>data.size() or namesize<1 or 33+namesize>length: return {}
	var lba:=int(data.decode_u32(p+2))
	var size:=int(data.decode_u32(p+10))
	if lba>=total or size>(total-lba)*DATA: return {}
	# Reject multi-extent/interleaved records, which the current game provider
	# also cannot materialize as a single contiguous data file.
	if (data[p+25]&0x80)!=0 or data[p+26]!=0 or data[p+27]!=0 or data[p+1]!=0: return {}
	return {"lba":lba,"size":size,"directory":(data[p+25]&2)!=0,"length":length,
		"name":data.slice(p+33,p+33+namesize).get_string_from_ascii().get_slice(";",0).to_upper()}

static func _find(file:FileAccess,directory:Dictionary,name:String,total:int)->Dictionary:
	if not directory.get("directory",false) or directory.size<=0 or directory.size>MAX_DIR: return {}
	var remaining:int=directory.size
	var lba:int=directory.lba
	while remaining>0:
		var sector:=_sector(file,lba)
		if sector.size()!=DATA: return {}
		var limit:=mini(remaining,DATA)
		var p:=0
		while p<limit and sector[p]!=0:
			var row:=_record(sector,p,total)
			if row.is_empty() or p+row.length>limit: return {}
			if row.name==name: return row
			p+=row.length
		remaining-=limit
		lba+=1
	return {}

static func read_file(media:String,relative:String,expected_size:int)->PackedByteArray:
	# The caller supplies a catalogued exact path and byte count, never a path
	# from an override document.
	if expected_size<=0 or expected_size>16*1024*1024: return PackedByteArray()
	if DirAccess.dir_exists_absolute(media):
		var original:=FileAccess.open(media.path_join(relative),FileAccess.READ)
		if original==null or original.get_length()!=expected_size: return PackedByteArray()
		return original.get_buffer(expected_size)
	var track:=_track(media)
	if track.is_empty(): return PackedByteArray()
	var file:=FileAccess.open(track,FileAccess.READ)
	if file==null or file.get_length()%RAW!=0: return PackedByteArray()
	var total:=int(file.get_length()/RAW)
	var pvd:=_sector(file,16)
	if pvd.size()!=DATA or pvd[0]!=1 or pvd.slice(1,6).get_string_from_ascii()!="CD001" or pvd[6]!=1: return PackedByteArray()
	var row:=_record(pvd,156,total)
	for part in relative.replace("\\","/").to_upper().split("/"):
		if row.is_empty(): return PackedByteArray()
		row=_find(file,row,part,total)
	if row.is_empty() or row.directory or row.size!=expected_size: return PackedByteArray()
	var result:=PackedByteArray()
	result.resize(expected_size)
	var pos:=0
	while pos<expected_size:
		var sector:=_sector(file,row.lba+int(pos/DATA))
		if sector.size()!=DATA: return PackedByteArray()
		var count:=mini(DATA,expected_size-pos)
		for i in count: result[pos+i]=sector[i]
		pos+=count
	return result
