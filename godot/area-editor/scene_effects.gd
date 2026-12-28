extends RefCounted
## Source-only visual effects. These are materialized from the author's local
## verified media, never persisted as copied native color or vertex payload.
const Records:=preload("res://scene_records.gd")
const Rotation:=preload("res://native_rotation.gd")
const Borrow:=preload("res://borrowed_material.gd")
const PLUME_WORD:=0xBA009124
const MAX_EFFECTS:=128

static func fail(message:String)->Dictionary:
	return {"ok":false,"error":message}

static func flat_mask(op:int)->int:
	var mask:=op-16
	return mask if mask>0 and mask<16 and (mask&7)!=0 else 0

static func inactive_colors(source:Dictionary)->Dictionary:
	var b:PackedByteArray=source.bundle
	if b.size()<48:return fail("Truncated source bundle.")
	var colors:=[b.decode_u16(0x1a),b.decode_u16(0x1c)]
	var p:=4*b.decode_u16(0x20)
	if p<48 or p+4>b.size():return fail("Invalid source opcode list.")
	while p+4<=b.size():
		if b.decode_u32(p)==0:return {"ok":true,"colors":colors}
		var n:=4*int(b[p+2])
		if n<4 or p+n>b.size():return fail("Invalid source opcode record.")
		if (b[p+3]&0x3f)==1:
			if n!=12:return fail("Unsupported source color opcode.")
			# Area_LatchBundleColors inactive branch assigns the low u16.
			colors=[b.decode_u16(p+4),b.decode_u16(p+8)]
		p+=n
	return fail("Unterminated source opcode list.")

static func layer_geometry(source:Dictionary,pos:Vector2i,mask:int,original:bool)->bool:
	var w:=int(source.width);var h:=int(source.height)
	var b:PackedByteArray=source.bundle
	if pos.x<1 or pos.y<1 or pos.x>=w-1 or pos.y>=h-1:return false
	var at:=int(source.grid)+2*(pos.y*w+pos.x)
	if at+2>b.size() or not b.decode_u16(at):return false
	if mask&2:
		if not Records.edge(b,w,h,pos.x,pos.y,false):return false
		if original and Records.wall_offset(source,pos.x,pos.y,false)<0:return false
	if mask&4:
		if not Records.edge(b,w,h,pos.x,pos.y,true):return false
		if original and Records.wall_offset(source,pos.x,pos.y,true)<0:return false
	return true

static var rotation_cache:Dictionary={}

## Native model records have independent static and moving qualification.
static func describe_rotation(donor:Dictionary,r:Dictionary)->Dictionary:
	return _describe_model(donor,r,false)

static func describe_static(donor:Dictionary,r:Dictionary)->Dictionary:
	return _describe_model(donor,r,true)

static func _describe_model(donor:Dictionary,r:Dictionary,is_static:bool)->Dictionary:
	var key:=str(donor.source_sha256)+":"+str(r.offset)+":"+str(is_static)
	if rotation_cache.has(key):return rotation_cache[key]
	var data:=Rotation.decode(donor,r)
	if data.is_empty() or data.tag!=0x4001:return fail("Unsupported native rotating record or condition.")
	var period:=Rotation.period(data.speed)
	if (is_static and period!=1) or (not is_static and period not in [64,512]):return fail("Native model does not match selected static or moving category.")
	var pos:=Vector2i(r.x,r.y)
	if not layer_geometry(donor,pos,1,true):return fail("Rotating fixture has no verified source anchor.")
	var base:=Records.corner(donor.bundle,donor.width,donor.height,pos.x,pos.y,0)
	var relief:Array=[]
	for k in 4:
		relief.append(Records.corner(donor.bundle,donor.width,donor.height,pos.x,pos.y,k)-base)
	if not is_static and relief.any(func(v):return v!=0):return fail("Moving fixture requires a level source anchor.")
	var materials:Array=[]
	for part in data.parts:
		if Borrow.is_marker(int(part.word)) or not Borrow.validate(donor,int(part.word)):return fail("Rotating source art is not resident in the original AREA.")
		materials.append({"relative":int(part.offset)-int(r.offset)+20,"offset":int(part.offset)+20,"word":int(part.word)})
	var lo:=Vector3(INF,INF,INF);var hi:=Vector3(-INF,-INF,-INF)
	for tick in period:
		for part in data.parts:
			for v in Rotation.world_vertices(data,part,tick):
				lo=lo.min(v);hi=hi.max(v)
	var origin:=Vector3(pos.x,pos.y,base)
	var result:={"ok":true,"kind":"rotation","cell":pos,"base":base,"pivot":data.origin-origin,"low":lo-origin,"high":hi-origin,"period":period,"relief":relief,"parts":data.parts.size(),"materials":materials,"speed":data.speed}
	rotation_cache[key]=result
	return result

## Orient all relative bounds about the center of the storage cell.
## Corner zero may change on asymmetric terrain; preserve absolute support.
static func oriented(effect:Dictionary,turn:int)->Dictionary:
	if turn==0:return effect
	var out:=effect.duplicate(true)
	var heights:=Rotation.rotate_corners(effect.relief,turn)
	var dz:=int(heights[0]);out.base=int(effect.base)+dz
	out.relief=heights.map(func(z):return int(z)-dz)
	out.pivot=Rotation.rotate_cell_relative(effect.pivot,turn)-Vector3(0,0,dz)
	var lo:=Vector3(INF,INF,INF);var hi:=Vector3(-INF,-INF,-INF)
	for x in [effect.low.x,effect.high.x]:
		for y in [effect.low.y,effect.high.y]:
			for z in [effect.low.z,effect.high.z]:
				var p:=Rotation.rotate_cell_relative(Vector3(x,y,z),turn)-Vector3(0,0,dz)
				lo=lo.min(p);hi=hi.max(p)
	out.low=lo;out.high=hi
	return out

static func describe(donor:Dictionary,r:Dictionary)->Dictionary:
	if int(r.op)==34:
		var model:=Rotation.decode(donor,r)
		if not model.is_empty() and Rotation.period(model.speed)==1:return describe_static(donor,r)
		return describe_rotation(donor,r)
	var b:PackedByteArray=donor.bundle
	var mask:=flat_mask(int(r.op))
	var pos:=Vector2i(r.x,r.y)
	if mask:
		if int(r.end)-int(r.offset)!=4 or not layer_geometry(donor,pos,mask,true):return fail("Unsupported source flat-overlay geometry.")
		var palette:=inactive_colors(donor)
		if not palette.ok:return palette
		return {"ok":true,"kind":"flat","mask":mask,"color":int(palette.colors[mask>>3]),"cell":pos}
	if int(r.op)==15:
		if int(r.end)-int(r.offset)!=4 or b.decode_u16(r.offset)!=0 or not layer_geometry(donor,pos,1,true) or not layer_geometry(donor,pos+Vector2i.LEFT,1,true) or not Borrow.validate(donor,PLUME_WORD):return fail("Unsupported source plume anchor or texture.")
		return {"ok":true,"kind":"plume","word":PLUME_WORD,"cell":pos}
	if int(r.op)==33:
		var count:=int(b[r.offset+2])
		if count<9 or (count-1)%8!=0 or count>65 or not layer_geometry(donor,pos,1,true):return fail("Unsupported source Gouraud record.")
		return {"ok":true,"kind":"gouraud","quads":(count-1)/8,"cell":pos}
	return fail("Unsupported source effect opcode.")

## Reject fragmented same-pivot static models even from hand-edited drafts.
static func validate_static_group(donor:Dictionary,records:Dictionary,ref:Dictionary,refs:Array,target:Dictionary)->Dictionary:
	var r:Dictionary=records[int(ref.offset)]
	if int(r.op)!=34:return {"ok":true}
	var model:=Rotation.decode(donor,r)
	if model.is_empty() or Rotation.period(model.speed)!=1:return {"ok":true}
	var pivot:Vector3=model.origin
	var turn:=int(ref.get("turn",0));var anchor:=Vector2i(ref.x,ref.y)
	var description:=describe_static(donor,r)
	if not description.ok:return description
	var source_z:=int(oriented(description,turn).base)
	var target_z:=Records.corner(target.bundle,target.width,target.height,int(ref.x),int(ref.y),0)
	for member in records.values():
		if int(member.op)!=34:continue
		var other:=Rotation.decode(donor,member)
		if other.is_empty() or Rotation.period(other.speed)!=1 or Vector2(other.origin.x,other.origin.y)!=Vector2(pivot.x,pivot.y):continue
		var dest:=anchor+Rotation.rotate_xy(Vector2i(member.x-r.x,member.y-r.y),turn)
		var found:=false
		for candidate in refs:
			if int(candidate.area)==int(ref.area) and int(candidate.offset)==int(member.offset) and candidate.source_sha256==ref.source_sha256 and Vector2i(candidate.x,candidate.y)==dest and int(candidate.get("lift",0))==int(ref.get("lift",0)) and int(candidate.get("turn",0))==turn:
				found=true;break
		if not found:return fail("Static fixture requires every original same-pivot model record.")
		if not layer_geometry(target,dest,1,false):return fail("Static fixture requires complete painted support.")
		var member_description:=describe_static(donor,member)
		if not member_description.ok:return member_description
		if Records.corner(target.bundle,target.width,target.height,dest.x,dest.y,0)-target_z!=int(oriented(member_description,turn).base)-source_z:return fail("Static fixture requires matching relative support heights.")
	return {"ok":true}

static func materialize(donor:Dictionary,r:Dictionary,target:Dictionary,anchor:Vector2i,lift:int=0,turn:int=0)->Dictionary:
	if turn<0 or turn>3:return fail("Native model orientation must be 0..3.")
	var effect:=describe(donor,r)
	if not effect.ok:return effect
	var src:PackedByteArray=donor.bundle
	var packet:=src.slice(int(r.offset),int(r.end))
	if effect.kind=="rotation":
		effect=oriented(effect,turn)
		if not layer_geometry(target,anchor,1,false):return fail("Native fixture requires painted ground beneath its storage anchor.")
		var z:=Records.corner(target.bundle,target.width,target.height,anchor.x,anchor.y,0)
		for k in 4:
			if Records.corner(target.bundle,target.width,target.height,anchor.x,anchor.y,k)-z!=int(effect.relief[k]):return fail("Native fixture anchor needs matching source relief.")
		if lift< -64 or lift>64:return fail("Moving fixture adjustment is limited to -64..64 native height units.")
		var shift:=Vector3(anchor.x,anchor.y,z+lift)
		var lo:Vector3=shift+effect.low;var hi:Vector3=shift+effect.high
		if lo.x<1 or lo.y<1 or hi.x>float(target.width-1) or hi.y>float(target.height-1) or lo.z< -128 or hi.z>127:return fail("The complete native rotation sweep crosses the map or signed authoring height range.")
		var dz:=int(z)+lift-int(effect.base)
		var raw_z:=packet.decode_s16(4)-16*dz
		if raw_z< -32768 or raw_z>32767:return fail("Rotating fixture origin exceeds native signed height.")
		packet.encode_s16(4,raw_z)
		## Preserve original signed XY bytes; the editor applies the exact world turn to their decoded vector.
		return {"ok":true,"record":packet,"kind":"rotation","materials":effect.materials,"bounds":[lo,hi],"period":effect.period,"turn":turn}
	if lift!=0 or turn!=0:return fail("Height and orientation adjustment are supported only for native model fixtures.")
	if effect.kind=="flat":
		if not layer_geometry(target,anchor,int(effect.mask),false):return fail("Shade requires the matching rendered terrain layer.")
		packet[2]=2;packet.resize(8);packet.encode_u16(4,int(effect.color));packet.encode_u16(6,0)
		return {"ok":true,"record":packet,"kind":"flat","mask":effect.mask}
	if effect.kind=="plume":
		if not layer_geometry(target,anchor,1,false) or not layer_geometry(target,anchor+Vector2i.LEFT,1,false):return fail("Plume needs rendered storage and native west anchor.")
		packet[2]=2;packet.resize(8)
		return {"ok":true,"record":packet,"kind":"plume","word":PLUME_WORD}
	if not layer_geometry(target,anchor,1,false):return fail("Shadow requires rendered ground.")
	var p:Vector2i=effect.cell
	var target_z:=Records.corner(target.bundle,target.width,target.height,anchor.x,anchor.y,0)
	var donor_z:=Records.corner(donor.bundle,donor.width,donor.height,p.x,p.y,0)
	var dz:=int(target_z-donor_z)
	for k in 4:
		if Records.corner(target.bundle,target.width,target.height,anchor.x,anchor.y,k)-Records.corner(donor.bundle,donor.width,donor.height,p.x,p.y,k)!=dz:return fail("Shadow anchor needs matching source relief.")
	for i in range(4,packet.size(),32):
		for j in 4:
			var q:=i+4*j
			var x:=float(anchor.x)+0.5+float(packet.decode_s8(q+3))/64.0
			var y:=float(anchor.y)+0.5+float(packet.decode_s8(q+2))/64.0
			var z:=packet.decode_s16(q)-16*dz
			if x<0 or y<0 or x>target.width-1 or y>target.height-1 or z<-32768 or z>32767:return fail("Shadow vertex outside native map bounds.")
			packet.encode_s16(q,z)
	return {"ok":true,"record":packet,"kind":"gouraud"}

static func rgb555(word:int)->Color:
	return Color(float(word&31)*8/255.0,float((word>>5)&31)*8/255.0,float((word>>10)&31)*8/255.0)

static func catalog(source:Dictionary)->Array[Dictionary]:
	var out:Array[Dictionary]=[]
	var scan:=Records.scan(source)
	if not scan.ok:return out
	for r in scan.records:
		var op:=int(r.op)
		if not flat_mask(op) and op not in [15,33]:continue
		var effect:=describe(source,r)
		if not effect.ok:continue
		out.append({"cell":Vector2i(r.x,r.y),"area":int(source.area),"source_sha256":str(source.source_sha256),"offset":int(r.offset),"kind":effect.kind})
	return out

