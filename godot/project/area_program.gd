extends RefCounted
## Read-only AreaLoad/exit inspector. Original program bytes never enter override docs.
## g_AreaLoads (actor_owner_run.c), AreaLoad (include/area/map.h),
## GameLocale/Choice (game_00.h), Area_RequestLinkAtCell.

static func _offset(pointer:int,start:int,data:PackedByteArray,bytes:int)->int:
	var p:=pointer-start
	return p if p>=0 and bytes>=0 and p<=data.size()-bytes else -1

const LENGTHS:=[0x11,0x10,0x13,0x12,0x11,0x12,0x10,0x11,0x0c,0x0d,0x0e,0x0e,2,4,7]
const TEST_NAMES:=["scenario","area","scene flag","script var 0","script var 1","script var 2","script var 3","scenario state","cell type","scenario flag","undefined","leader","event flag","vital item","scenario at most","party flag","gene found"]

static func _test_label(test:int,arg:int,negate:bool)->String:
	return ("%s%s %d" % ["NOT " if negate else "",TEST_NAMES[test] if test>=0 and test<TEST_NAMES.size() else "opaque test",arg])

static func scan_setup(data:PackedByteArray,start:int,pointer:int)->Dictionary:
	# Structural reference inventory only. Do not run unknown actor logic or pretend
	# that all branches are simultaneously visible at any real game flag state.
	var p:=_offset(pointer,start,data,1)
	var records:Array=[]
	var stack:Array[Dictionary]=[]
	if p<0:
		return {"ok":false,"records":records,"error":"Setup stream is nonlocal."}
	while p<data.size():
		var opcode:=int(data[p])
		if opcode<0xf0:
			var kind:=opcode>>4
			var length:int=LENGTHS[kind]
			if p+length>data.size(): break
			var conditions:Array=[]
			for branch in stack: conditions.append(branch.label)
			var record:Dictionary={"source_address":start+p,"type":kind,"conditions":conditions}
			# Actor_SpawnFromRecord, Actor_SpawnNoRoute, Actor_SpawnAttached,
			# Actor_SpawnVoiced, Actor_SpawnWithAction consume the shared 7/6,9/8 fields.
			if kind<=4:
				record["scene_record"]=(int(data[p+1])<<8)|int(data[p+2])
				record["x"]=float(data[p+7])+(0.5 if data[p+6]!=0 else 0.0)
				record["y"]=float(data[p+9])+(0.5 if data[p+8]!=0 else 0.0)
				record["facing"]=opcode&15
			elif kind in [5,7]:
				record["scene_record"]=(int(data[p+1])<<8)|int(data[p+2])
				record["x"]=float(data[p+6])+(0.5 if data[p+5]!=0 else 0.0)
				record["y"]=float(data[p+8])+(0.5 if data[p+7]!=0 else 0.0)
				record["facing"]=opcode&15
			elif kind==6:
				record["character"]=int(data[p+1])
				record["x"]=float(data[p+5])+(0.5 if data[p+4]!=0 else 0.0)
				record["y"]=float(data[p+7])+(0.5 if data[p+6]!=0 else 0.0)
				record["facing"]=opcode&15
			elif kind in [8,9]:
				record["scene_record"]=(int(data[p+1])<<8)|int(data[p+2])
				record["x"]=float(data[p+5])+(0.5 if data[p+4]!=0 else 0.0)
				record["y"]=float(data[p+7])+(0.5 if data[p+6]!=0 else 0.0)
				record["facing"]=opcode&15
			if kind in [10,11]:
				record["def_row"]=int(data[p+9])
				record["x"]=float(data[p+2])+(0.5 if data[p+1]!=0 else 0.0)
				record["y"]=float(data[p+4])+(0.5 if data[p+3]!=0 else 0.0)
				record["facing"]=opcode&15
			records.append(record)
			p+=length
			continue
		match opcode:
			0xf0,0xf1:
				if p+2>=data.size(): break
				var test:=int(data[p+1])&0x1f
				var arg:=int(data[p+2])
				if test>=TEST_NAMES.size() or test==10: break
				stack.append({"kind":"if","test":test,"arg":arg,"negate":opcode==0xf1,"label":_test_label(test,arg,opcode==0xf1)})
				p+=3
			0xfd:
				if stack.is_empty() or stack[-1].kind!="if": break
				var branch:Dictionary=stack[-1]
				branch.label=_test_label(branch.test,branch.arg,not branch.negate)
				p+=1
			0xfe:
				if stack.is_empty() or stack[-1].kind!="if": break
				stack.pop_back()
				p+=1
			0xf4:
				if p+1>=data.size(): break
				var test:=int(data[p+1])
				if test>=TEST_NAMES.size() or test==10: break
				stack.append({"kind":"chain","test":test,"label":"if-chain (branch not selected)"})
				p+=2
			0xf6:
				if p+1>=data.size() or stack.is_empty() or stack[-1].kind!="chain": break
				stack[-1].label="first matching "+_test_label(stack[-1].test,int(data[p+1]),false)
				p+=2
			0xf7:
				if stack.is_empty() or stack[-1].kind!="chain": break
				stack[-1].label="if-chain fallback"
				p+=1
			0xf8:
				if stack.is_empty() or stack[-1].kind!="chain": break
				stack[-1].label="if-chain branch end"
				p+=1
			0xf5:
				if stack.is_empty() or stack[-1].kind!="chain": break
				stack.pop_back()
				p+=1
			0xf9:
				if p+1>=data.size(): break
				p+=2
			0xfa:
				p+=1
			0xff:
				if stack.is_empty(): return {"ok":true,"records":records,"end":start+p}
				break
			_:
				break
	return {"ok":false,"records":records,"error":"Unresolved setup boundary at 0x%08X" % (start+p)}
static func inspect(source:Dictionary)->Dictionary:
	var pointers:Variant=JSON.parse_string(FileAccess.get_file_as_string("res://area_load_addresses.json"))
	if not pointers is Dictionary or not pointers.has(str(source.area)):
		return {"ok":false,"error":"Unknown source AreaLoad record."}
	var pointer:=int(pointers[str(source.area)])
	var raw:PackedByteArray=source.archive
	for entry:Dictionary in source.entries:
		if entry.type!=0 or entry.address!=0x801f2c00:
			continue
		var offset:=pointer-int(entry.address)
		if offset<0 or offset+0x44>entry.size or entry.first_word!=52+source.area:
			continue
		var data:=raw.slice(entry.offset,entry.offset+entry.size)
		var start:=int(entry.address)
		var info:Dictionary={"ok":true,"address":pointer,"entry":entry.index,"setup":data.decode_u32(offset),"callback":data.decode_u32(offset+0x40),"flags":data[offset+0x32],"exits":[]}
		info["setup_inventory"]=scan_setup(data,start,int(info.setup))
		if info.setup_inventory.ok:
			var begin:=int(info.setup)-start
			info["preview_bytes"]=data.slice(begin,int(info.setup_inventory.end)-start+1)
		# Compiled source arrays: AREA000_SETUP_STREAM_BYTES (2180) and
		# AREA009_SETUP_STREAM_BYTES (328). Entire arrays checked against disc.
		var setup_size:=2180 if source.area==0 else (328 if source.area==9 else (304 if source.area==23 else 0))
		var setup_offset:=_offset(int(info.setup),start,data,setup_size)
		if setup_size>0 and setup_offset>=0 and info.setup_inventory.ok:
			info["setup_bytes"]=data.slice(setup_offset,setup_offset+setup_size)
		var exits_pointer:=data.decode_u32(offset+0x20)
		if exits_pointer==0:
			return info
		var count:=int(data[offset+0x30])+1
		var exits:=_offset(exits_pointer,start,data,12*count)
		if exits<0:
			return {"ok":false,"error":"Exit records outside local program payload."}
		for i in count:
			var p:=exits+12*i
			var key:=data.decode_u16(p+2)
			var row:Dictionary={"id":i,"source_address":start+p,"x":data[p],"y":data[p+1],"mode":data[p+8],"span":data[p+9],"facing":data[p+10],"key":key,"choices":[]}
			if key==0xffff:
				var list:=int(data.decode_u16(p+4))
				var counts:=_offset(data.decode_u32(offset+0x28)+list,start,data,1)
				var lists:=_offset(data.decode_u32(offset+0x24)+list*4,start,data,4)
				if counts<0 or lists<0:
					return {"ok":false,"error":"Conditional exit list outside local program."}
				var choice_count:=int(data[counts])
				# Native tests the declared count, then dereferences the next row as fallback.
				var choices:=_offset(data.decode_u32(lists),start,data,(choice_count+1)*10)
				if choices<0:
					return {"ok":false,"error":"Conditional choice records outside local program."}
				row["choice_count"]=choice_count
				for j in choice_count+1:
					var q:=choices+j*10
					row.choices.append({"id":j,"fallback":j==choice_count,"source_address":start+q,"area":data.decode_u16(q),"entry_x":data.decode_u16(q+2),"entry_y":data.decode_u16(q+4),"flag_row":data[q+6],"flag_bit":data[q+7],"facing":data[q+8]})
			else:
				row["entry_x"]=data.decode_u16(p+4)
				row["entry_y"]=data.decode_u16(p+6)
			info.exits.append(row)
		return info
	return {"ok":false,"error":"AreaLoad uses a shared or nonlocal program; opaque until audited."}
