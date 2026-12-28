extends RefCounted
## Read-only scene geometry decoded from Area_CellDrawLayer and its native handlers.
## Preview conditions are deliberately explicit; no execution of scenario scripts.
const COUNTS=[3,2,3,3,3,3,3,3,3,0,0,0]
const CX=[-247,-66,181,-181,66,247,-256,0,0,256,0,0,-123,-33,90,-90,33,123,-123,-33,90,-90,33,123,-247,-66,181,-181,66,247,-123,-33,90,-90,33,123,-247,-66,181,-181,66,247,-247,-66,181,-181,66,247,-123,-33,90,-90,33,123]
const CY=[-66,-247,-181,181,247,66,0,-256,256,0,0,0,-33,-123,-90,90,123,33,-33,-123,-90,90,123,33,-66,-247,-181,181,247,66,-33,-123,-90,90,123,33,-66,-247,-181,181,247,66,-66,-247,-181,181,247,66,-33,-123,-90,90,123,33]
const HEIGHT=[512,512,256,128,640,256,512,512,256,0]
const TOP=[0,63,0,63,0,31,32,63,80,143,32,63,80,143,0,63,0,31,0,0]
const BOTTOM=[31,32,31,32,15,16,47,48,111,112,47,48,111,112,31,32,15,16,0,0]
const LEFT=[0,0,64,80,0,64,80,0,64,0,0,0]
const RIGHT=[63,63,95,95,79,95,143,63,95,0,0,0]
const CLUT=[0,0,0,0,224,0,176,0,0,0,0,0]

static func scan(source:Dictionary)->Dictionary:
	var b:PackedByteArray=source.bundle
	var result:Dictionary={"ok":false,"cells":0,"records":[],"opcodes":{}}
	if b.size()<48:return result
	var p:=b.decode_u16(0x24)*4
	if p<48 or p+4>b.size():return result
	while p+4<=b.size():
		if b.decode_u32(p)==0:
			result.ok=true
			return result
		var end:=p+b.decode_u16(p+2)*4
		if end<=p+4 or end>b.size():return result
		var q:=p+4
		result.cells+=1
		while q<end:
			if q+4>end:return result
			var length:=int(b[q+2])*4
			if length<4 or q+length>end:return result
			var op:=int(b[q+3])
			result.opcodes[op]=result.opcodes.get(op,0)+1
			result.records.append({"x":int(b[p+1]),"y":int(b[p]),"offset":q,"end":q+length,"op":op})
			q+=length
		p=end
	return result

static func valid_authored_condition(value:Variant)->bool:
	if not (value is int or value is float) or not is_finite(float(value)) or float(value)!=floor(float(value)) or value<0 or value>0x4001:return false
	var tag:=int(value)
	return tag in [0x4000,0x4001] or (tag<0x4000 and ((tag>>8)&31)<20 and (tag&255)<64)

## Original draw-only event tags address the SaveData event-bit field at
## 0x650: row20 from the scene flag base 0x5b0, 8 bytes/row. The
## SYS_TestFlag low byte selects at most 32 of its 40 valid bytes.
## Original FB00/FB01 draws use actual camera angle. FE00..03 remain exact source draw predicates for the real engine scene mode; loading initializes mode 0. No script or mode manipulation is introduced. Only exact source provenance admits these tags. This does not broaden authored exits, signs or arbitrary scene flags.
static func valid_source_context_condition(value:Variant)->bool:
	return (value is int or value is float) and is_finite(float(value)) and float(value)==floor(float(value)) and value>=0 and value<=0xffff and ((int(value)&0xff00) in [0x1400,0x3400] or int(value) in [0xfb00,0xfb01,0xfe00,0xfe01,0xfe02,0xfe03,0xff00,0xfd01,0xfd02,0xfd03,0xfd05,0xfd06,0xfd07,0xfd08,0xfd09,0xfd0a,0xfa09])

## Source-only static billboard mode/chapter predicates. Never allow an arbitrary
## authored billboard to synthesize a native scenario condition.
static func valid_source_mode_billboard_condition(value:Variant)->bool:
	return valid_source_context_condition(value) and (int(value) in [0xfe00,0xfe01,0xfe02,0xfe03,0xfa09])
static func condition(tag:int, flags:Dictionary,angle:int=0x200)->int:
	var cls:=tag&0xff00
	if cls==0x4000:return tag&1
	if cls<0x2000:return int(flags.get(tag,false))
	if cls<0x4000:return int(not flags.get(tag&0x1fff,false))
	if cls==0xff00:return tag&1 # inactive scenario preview
	if cls==0xfe00:return int((tag&255)==0)
	if cls==0xfc00:return tag&1 # field, no camera look/shop
	if cls==0xfb00:return (tag&1)^int(((angle-0x200)&0xfff)<0x801)
	if cls==0xfd00 or cls==0xfa00:return -1 # unknown runtime context
	return tag&1

static func pair_type(op:int)->bool:
	return op in [1,2,3,5,6,7,8,9,10,11,12,13,14,49,50,51,53,54,55,56,57,58,59,60,61,62]

static func corner(b:PackedByteArray,w:int,h:int,x:int,y:int,n:int)->float:
	if x<0 or y<0 or x>=w or y>=h:return 0.0
	return float(b.decode_s8(48+4*(y*w+x)+n))

static func edge(b:PackedByteArray,w:int,h:int,x:int,y:int,east:bool)->bool:
	if east:
		return x+1<w and (corner(b,w,h,x+1,y,0)<corner(b,w,h,x,y,1) or corner(b,w,h,x+1,y,2)<corner(b,w,h,x,y,3))
	return y+1<h and (corner(b,w,h,x,y+1,0)<corner(b,w,h,x,y,2) or corner(b,w,h,x,y+1,1)<corner(b,w,h,x,y,3))

static func wall_offset(source:Dictionary,x:int,y:int,east:bool,include_suppressed:bool=false)->int:
	# South descriptor zero is a real native tile (Area_CellUpload); east zero suppresses its slot.
	# Authored blank maps permit floor-only descriptor chains, not inherited walls.
	if source.get("blank_draft",false):return -1
	var b:PackedByteArray=source.get("original_bundle",source.bundle)
	var w:int=source.width
	var h:int=source.height
	if not edge(b,w,h,x,y,east):return -1
	var tile:=b.decode_u16(source.grid+2*(y*w+x))
	if tile==0:return -1
	var offset:int=source.tiles+4*(tile+1+int(east and edge(b,w,h,x,y,false)))
	return offset if offset+4<=b.size() and (not east or include_suppressed or b.decode_u32(offset)!=0) else -1

static func wall_word(source:Dictionary,x:int,y:int,east:bool)->int:
	var offset:=wall_offset(source,x,y,east)
	return source.get("original_bundle",source.bundle).decode_u32(offset) if offset>=0 else 0

static func vertex(b:PackedByteArray,p:int,x:float,y:float)->Vector3:
	return Vector3(x+b.decode_s8(p+3)/64.0,y+b.decode_s8(p+2)/64.0,-b.decode_s16(p)/16.0)

static func animation_runs(source:Dictionary,r:Dictionary)->Array[Dictionary]:
	var out:Array[Dictionary]=[]
	if r.op!=16:return out
	var b:PackedByteArray=source.bundle
	var p:int=r.offset+4
	while p+20<=r.end:
		var period:=int(b[p+16])
		var count:=int(b[p+17])
		var start:=p+16+((count+5)>>2)*4
		var stop:=start+count*4
		if not period or not count or count>32 or stop>r.end:return []
		var thresholds:=b.slice(p+18,p+18+count)
		var words:Array[int]=[]
		var previous:=0
		for i in count:
			if thresholds[i]<=previous:return []
			previous=thresholds[i]
			var word:=b.decode_u32(start+i*4)
			if not word:return []
			words.append(word)
		if previous!=period:return []
		out.append({"offset":p,"start":start,"stop":stop,"period":period,"thresholds":thresholds,"words":words})
		p=stop
	return out if p==r.end else []

static func animation_index(run:Dictionary,tick:int)->int:
	var phase:=posmod(tick,int(run.period))
	for i in run.thresholds.size():
		if phase<int(run.thresholds[i]):return i
	return 0

static func quads(source:Dictionary,r:Dictionary,tick:int=0)->Array:
	var b:PackedByteArray=source.bundle
	var out:Array=[]
	var p:int=r.offset+4
	var x:float=r.x+0.5
	var y:float=r.y+0.5
	if r.op==0:
		while p+20<=r.end:
			var vertices:Array[Vector3]=[]
			for j in 4:vertices.append(vertex(b,p+4*j,x,y))
			out.append({"vertices":vertices,"word":b.decode_u32(p+16),"offset":p})
			p+=20
	elif r.op==16:
		for run in animation_runs(source,r):
			var vertices:Array[Vector3]=[]
			for j in 4:vertices.append(vertex(b,run.offset+4*j,x,y))
			out.append({"vertices":vertices,"word":run.words[animation_index(run,tick)],"offset":run.offset})
	elif r.op==34:
		out=preload("res://native_rotation.gd").quads(source,r,tick)
	elif r.op in [4,52]:
		var a:=float(b[48+4*(int(r.y)*int(source.width)+int(r.x))+2]) if r.x<source.width and r.y<source.height else 0.0
		var c:=float(b[48+4*(int(r.y)*int(source.width)+int(r.x))+1]) if r.x<source.width and r.y<source.height else 0.0
		out.append({"vertices":[Vector3(x-0.5,y+0.5,a+8),Vector3(x+0.5,y-0.5,c+8),Vector3(x-0.5,y+0.5,a),Vector3(x+0.5,y-0.5,c)],"word":0xb1800110,"offset":r.offset})
	elif r.op>=63 and r.op<=74:
		var typ:int=(r.op-63)>>1
		var side:=typ if typ<4 else (typ-4)*2
		var words:=[0xb1800007,0xb1810007,0xbd800006,0xbd810006]
		var w:int=source.width
		var h:int=source.height
		for j in (1 if typ<4 else 2):
			var left:bool=bool(side&1)
			var a:=corner(b,w,h,r.x,r.y,0)
			var c:=corner(b,w,h,r.x,r.y,2 if left else 1)
			var na:=corner(b,w,h,r.x-int(left),r.y-int(not left),1 if left else 2)
			var nc:=corner(b,w,h,r.x-int(left),r.y-int(not left),3)
			if na>a or nc>c:
				a=na
				c=nc
			var sx:float=x-0.5
			var sy:float=y-0.5
			var ex:=sx+int(not left)
			var ey:=sy+int(left)
			var word:int=words[side]
			if r.end-r.offset==4+4*(1 if typ<4 else 2):
				var candidate:=b.decode_u32(r.offset+4+4*j)
				if (candidate&~(0x40004000|0x7ff))==0x2b800800:word=candidate
			out.append({"vertices":[Vector3(sx,sy,a+8),Vector3(ex,ey,c+8),Vector3(sx,sy,a),Vector3(ex,ey,c)],"word":word,"offset":r.offset})
			side+=1
	elif pair_type(r.op):
		var i:int=(r.op&15)-1
		if i<0 or i>=COUNTS.size() or COUNTS[i]==0:return out
		x-=1.0
		var z:float=(corner(b,source.width,source.height,r.x-1,r.y,1)+corner(b,source.width,source.height,r.x-1,r.y,2))*0.5
		var top:float=z+HEIGHT[i]/16.0
		var word:int=0xb0800000|((CLUT[i]>>4)<<24)
		if r.end-r.offset==8:
			var candidate:=b.decode_u32(r.offset+4)
			if (candidate&~(0x40004000|0x7ff))==0x2b800800:word=candidate
		for plane in COUNTS[i]:
			for j in 2:
				var k:int=6*i+2*plane+j
				var ex:float=x+CX[k]/128.0
				var ey:float=y+CY[k]/128.0
				var uv:Array[Vector2i]=[Vector2i(LEFT[i],TOP[2*i+j]),Vector2i(RIGHT[i],TOP[2*i+j]),Vector2i(LEFT[i],BOTTOM[2*i+j]),Vector2i(RIGHT[i],BOTTOM[2*i+j])]
				out.append({"vertices":[Vector3(ex,ey,top),Vector3(ex,ey,z),Vector3(x,y,top),Vector3(x,y,z)],"word":word,"uv":uv,"offset":r.offset})
	return out

static func sprite(source:Dictionary,r:Dictionary)->Dictionary:
	var b:PackedByteArray=source.bundle
	var p:int=r.offset
	if p+12>r.end or b[p+8]==0 or b[p+9]==0:return {}
	var frames:=int(b[p+9])
	if p+10+frames>r.end:return {}
	var i:=0
	while i<frames and b[p+10+i]==0:i+=1
	if i==frames:return {}
	var box:=p+((frames+5)>>2)*4+i*8+8
	if box+8>r.end:return {}
	return {"position":vertex(b,p+4,r.x+0.5,r.y+0.5),"box":Rect2(-b.decode_s8(box),-b.decode_s8(box+2),b.decode_s8(box+1),b.decode_s8(box+3)),"word":b.decode_u32(box+4)}
