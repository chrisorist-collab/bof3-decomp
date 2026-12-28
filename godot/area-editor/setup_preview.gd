extends RefCounted
## Read-only, source-bounded preview of Area_RunSetupRecords.
## No actor scripts run; these are setup dispatch candidates, not guarantees
## that a later actor script leaves the sprite active.
const UNKNOWN:=-1
const Program:=preload("res://area_program.gd")
var bytes:PackedByteArray
var cursor:=0
var failed:=false
var seen_tags:Dictionary={}
var row_ids:Dictionary={}
var scene_bits:Dictionary={}

func parse(data:PackedByteArray)->Dictionary:
	bytes=data;cursor=0;failed=false;scene_bits.clear();row_ids.clear()
	var blocks:=_block([0xff],0)
	if failed or cursor>=bytes.size() or bytes[cursor]!=0xff:return {"ok":false}
	return {"ok":true,"nodes":blocks,"scene_bits":scene_bits.keys(),"rows":row_ids.keys()}

func _block(stops:Array,depth:int)->Array:
	var out:Array=[]
	if depth>32:failed=true;return out
	while not failed and cursor<bytes.size():
		var op:=int(bytes[cursor])
		if op in stops:return out
		if op<0xf0:
			var n:int=Program.LENGTHS[op>>4]
			if cursor+n>bytes.size():failed=true;break
			var node:Dictionary={"op":"record","offset":cursor,"type":op>>4}
			if op>>4==9:node.search=int(bytes[cursor+8]);node.hide=bool(bytes[cursor+12]&1)
			out.append(node);cursor+=n;continue
		match op:
			0xf0,0xf1:
				if cursor+2>=bytes.size():failed=true;break
				var test:=int(bytes[cursor+1])&31;var arg:=int(bytes[cursor+2])
				if not _valid_test(test):failed=true;break
				_add_test(test,arg);cursor+=3
				var yes:=_block([0xfd,0xfe],depth+1)
				var no:Array=[]
				if not failed and cursor<bytes.size() and bytes[cursor]==0xfd:
					cursor+=1;no=_block([0xfe],depth+1)
				if failed or cursor>=bytes.size() or bytes[cursor]!=0xfe:failed=true;break
				cursor+=1
				out.append({"op":"if","test":test,"arg":arg,"negate":op==0xf1,"yes":yes,"no":no})
			0xf4:
				if cursor+1>=bytes.size():failed=true;break
				var test:=int(bytes[cursor+1])
				if not _valid_test(test):failed=true;break
				cursor+=2
				var branches:Array=[]
				var fallback:=false
				while not failed and cursor<bytes.size() and bytes[cursor]!=0xf5:
					var marker:=int(bytes[cursor])
					if marker==0xf6 and not fallback and cursor+1<bytes.size():
						var labels:Array=[]
						while cursor+1<bytes.size() and bytes[cursor]==0xf6:
							var arg:=int(bytes[cursor+1]);_add_test(test,arg);labels.append(arg);cursor+=2
						# Native false branch stops at the next F6, whereas a
						# selected branch skips consecutive labels and executes
						# their common body. Nonempty fallthrough is opaque.
						branches.append({"args":labels,"body":_block([0xf8],depth+1)})
					elif marker==0xf7 and not fallback:
						fallback=true;cursor+=1
						branches.append({"args":[-1],"body":_block([0xf8],depth+1)})
					else:failed=true;break
					if failed or cursor>=bytes.size() or bytes[cursor]!=0xf8:failed=true;break
					cursor+=1
				if failed or cursor>=bytes.size() or bytes[cursor]!=0xf5:failed=true;break
				cursor+=1;out.append({"op":"chain","test":test,"branches":branches})
			0xf9:
				if cursor+1>=bytes.size():failed=true;break
				var row:=int(bytes[cursor+1]);row_ids[row]=true
				out.append({"op":"row","row":row});cursor+=2
			0xfa:
				out.append({"op":"row","row":-1});cursor+=1
			_:failed=true
	failed=true;return out

func _valid_test(test:int)->bool:return test>=0 and test<Program.TEST_NAMES.size() and test!=10
func _add_test(test:int,arg:int)->void:
	if test==2 and arg<64:scene_bits[arg]=true

static func _and(a:int,b:int)->int:
	if a==0 or b==0:return 0
	return 1 if a==1 and b==1 else UNKNOWN
static func _not(a:int)->int:return UNKNOWN if a==UNKNOWN else 1-a
static func _eq(context:Dictionary,key:String,value:int)->int:
	var actual:=int(context.get(key,-1))
	return UNKNOWN if actual<0 else int(actual==value)
static func _flag(flags:Dictionary,key:int,known_clear:bool)->int:
	return int(bool(flags[key])) if flags.has(key) else (0 if known_clear else UNKNOWN)

static func test_value(test:int,arg:int,row:int,context:Dictionary)->int:
	match test:
		0:return _eq(context,"scenario",arg)
		1:return _eq(context,"area",arg)
		2:
			if row<0 or row>=20 or arg>=64:return UNKNOWN
			return _flag(context.get("flags",{}),(row<<8)|arg,bool(context.get("clear_scene",false)))
		7:return _eq(context,"step",arg)
		8:return _eq(context,"cell",arg)
		9:return _eq(context,"scenario_flag",int(arg==1))
		11:return _eq(context,"leader",arg)
		12:return _flag(context.get("events",{}),arg,bool(context.get("clear_events",false)))
		14:
			var scenario:=int(context.get("scenario",-1))
			return UNKNOWN if scenario<0 else int(scenario<=arg)
	return UNKNOWN

static func _merge_rows(rows:Array)->int:
	if rows.is_empty():return -1
	var result:=int(rows[0])
	for row in rows:
		if int(row)!=result:return -1
	return result

static func _eval(nodes:Array,row:int,reached:int,context:Dictionary,out:Dictionary)->int:
	if reached==0:return row
	for node:Dictionary in nodes:
		match node.op:
			"row":row=int(context.get("scenario",-1)) if int(node.row)==-1 else int(node.row)
			"record":
				var status:=reached
				if node.type==9 and node.hide:
					status=_and(status,_not(_flag(context.get("searches",{}),int(node.search),bool(context.get("clear_searches",false)))))
				out[int(node.offset)]=status
			"if":
				var verdict:=test_value(node.test,node.arg,row,context)
				if node.negate:verdict=_not(verdict)
				var possible:Array=[]
				if verdict!=0:possible.append(_eval(node.yes,row,_and(reached,verdict),context,out))
				if verdict!=1:possible.append(_eval(node.no,row,_and(reached,_not(verdict)),context,out))
				row=_merge_rows(possible)
			"chain":
				var remaining:=1
				var possible:Array=[]
				for branch:Dictionary in node.branches:
					if remaining==0:break
					var verdict:=0
					for arg in branch.args:
						var v:=1 if arg==-1 else test_value(node.test,arg,row,context)
						verdict=_not(_and(_not(verdict),_not(v)))
					var selected:=_and(remaining,verdict)
					if selected!=0:possible.append(_eval(branch.body,row,_and(reached,selected),context,out))
					remaining=_and(remaining,_not(verdict))
				if remaining!=0:possible.append(row)
				row=_merge_rows(possible)
	return row

static func evaluate(parsed:Dictionary,context:Dictionary)->Dictionary:
	if not parsed.get("ok",false):return {}
	var result:Dictionary={}
	_eval(parsed.nodes,int(context.get("scenario",-1)),1,context,result)
	return result

static func exit_choice(row:Dictionary,context:Dictionary)->int:
	if int(row.key)!=0xffff:return -2
	for choice:Dictionary in row.choices:
		if choice.fallback:return int(choice.id)
		var tag:=int(choice.get("condition",(int(choice.get("flag_row",255))<<8)|int(choice.get("flag_bit",255))))
		if tag<0 or tag>=0x4000 or ((tag>>8)&31)>=20 or (tag&255)>=64:return UNKNOWN
		var verdict:=_flag(context.get("flags",{}),tag&0x1fff,bool(context.get("clear_scene",false)))
		if tag&0x2000:verdict=_not(verdict)
		if verdict==UNKNOWN:return UNKNOWN
		if verdict==1:return int(choice.id)
	return UNKNOWN
