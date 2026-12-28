extends RefCounted
## Exact geometry from source polygon/terrain references. No vertex or asset bytes
## are embedded in the authoring document.
const R:=preload("res://scene_records.gd")
const DIRECTIONS=[Vector2i.RIGHT,Vector2i.DOWN,Vector2i.LEFT,Vector2i.UP]
static func scene_index(source:Dictionary)->Dictionary:
	var result:Dictionary={}
	for r:Dictionary in R.scan(source).records:
		if r.op not in [0,16]:continue
		var runs:Dictionary={}
		if r.op==16:
			for run:Dictionary in R.animation_runs(source,r):runs[int(run.offset)]=run
		for q:Dictionary in R.quads(source,r):
			result[int(q.offset)]={"record":r,"quad":q,"animation":runs.get(int(q.offset),{})}
	return result

static func integer(v:Variant,lo:int,hi:int)->bool:
	return (v is int or v is float) and is_finite(float(v)) and float(v)==floor(float(v)) and int(v)>=lo and int(v)<=hi

static func face(source:Dictionary,ref:Dictionary,index:Dictionary)->Dictionary:
	if not integer(ref.get("type"),0,3):return {}
	var kind:=int(ref.type)
	var b:PackedByteArray=source.bundle
	var w:int=source.width;var h:int=source.height
	if kind==0:
		if ref.size()!=3 or not integer(ref.get("record"),48,b.size()-4) or not integer(ref.get("quad"),48,b.size()-20):return {}
		var entry:Dictionary=index.get(int(ref.quad),{})
		if entry.is_empty() or int(entry.record.offset)!=int(ref.record):return {}
		return {"vertices":entry.quad.vertices,"word":int(entry.quad.word),"animation":entry.animation,"tag":b.decode_u16(int(entry.record.offset)),"op":int(entry.record.op),"cell":Vector2i(entry.record.x,entry.record.y),"word_offset":int(ref.quad)+16 if int(entry.record.op)==0 else -1}
	if ref.size()!=3 or not integer(ref.get("x"),1,w-2) or not integer(ref.get("y"),1,h-2):return {}
	var x:=int(ref.x);var y:=int(ref.y)
	var tile:=b.decode_u16(source.grid+2*(y*w+x))
	if tile==0:return {}
	var off:int=source.tiles+4*tile
	var a:=R.corner(b,w,h,x,y,0);var c:=R.corner(b,w,h,x,y,1)
	var d:=R.corner(b,w,h,x,y,2);var e:=R.corner(b,w,h,x,y,3)
	var vertices:Array[Vector3]=[]
	if kind==1:
		vertices=[Vector3(x,y,a),Vector3(x+1,y,c),Vector3(x,y+1,d),Vector3(x+1,y+1,e)]
	else:
		var east:=kind==3
		if not R.edge(b,w,h,x,y,east):return {}
		off+=4*(1+int(east and R.edge(b,w,h,x,y,false)))
		if east:vertices=[Vector3(x+1,y+1,e),Vector3(x+1,y,c),Vector3(x+1,y+1,R.corner(b,w,h,x+1,y,2)),Vector3(x+1,y,R.corner(b,w,h,x+1,y,0))]
		else:vertices=[Vector3(x,y+1,d),Vector3(x+1,y+1,e),Vector3(x,y+1,R.corner(b,w,h,x,y+1,0)),Vector3(x+1,y+1,R.corner(b,w,h,x,y+1,1))]
	if off<48 or off+4>b.size():return {}
	return {"vertices":vertices,"word":b.decode_u32(off),"offset":off,"animation":{},"tag":0x4001,"cell":Vector2i(x,y)}

static func matches(fragment:Dictionary,actual:Dictionary,ref:Dictionary)->bool:
	if actual.is_empty():return false
	var type:=int(ref.type)
	if type>0:return int(fragment.category)==(1 if type==1 else 2) and int(fragment.offset)==int(actual.offset) and int(fragment.word)==int(actual.word)
	var run:Dictionary=actual.animation
	if not run.is_empty() and run.words.size()>1:
		if int(fragment.category)!=7 or not fragment.has("animation"):return false
		var known:Dictionary=fragment.animation
		return run.period==known.period and run.thresholds==known.thresholds and run.words==known.words
	return int(fragment.category)==3 and int(fragment.word)==int(actual.word)

static func layout(faces:Array,source:Dictionary)->Dictionary:
	if faces.is_empty():return {}
	var lo:=Vector3(INF,INF,INF);var hi:=Vector3(-INF,-INF,-INF)
	for f:Dictionary in faces:
		for v:Vector3 in f.vertices:
			lo=lo.min(v);hi=hi.max(v)
	var anchor:=Vector2i(floori(lo.x),floori(lo.y))
	# A genuine degenerate source face exactly on the east/south interior
	# boundary belongs to the adjacent inner anchor. Never move vertices.
	if lo.x==hi.x and lo.x==float(source.width-1):anchor.x=source.width-2
	if lo.y==hi.y and lo.y==float(source.height-1):anchor.y=source.height-2
	# Native static Always scene records can occupy the invisible outer
	# ring. Anchor at the adjacent inner cell without moving the vertices.
	# Runtime admission of the ring remains exact original source only.
	if lo.x>=0 and lo.y>=0 and hi.x<=source.width and hi.y<=source.height and faces.all(func(f):return int(f.get("op",-1))==0 and int(f.get("tag",-1))==0x4001):
		anchor.x=clampi(anchor.x,1,source.width-2)
		anchor.y=clampi(anchor.y,1,source.height-2)
	# A bounding face may lie exactly on a cell boundary. Do not include
	# neighboring cells solely because they touch the outer edge.
	var end:=Vector2i(maxi(anchor.x,ceili(hi.x)-1),maxi(anchor.y,ceili(hi.y)-1))
	var native_blocked:Array[Vector2i]=[]
	var b:PackedByteArray=source.bundle
	for y in range(anchor.y,end.y+1):
		for x in range(anchor.x,end.x+1):
			if x<0 or y<0 or x>=source.width or y>=source.height:continue
			var i:int=y*source.width+x
			if b.decode_u16(source.grid+2*i)!=0 and b[source.code+i]&0xf0==0x10:native_blocked.append(Vector2i(x,y)-anchor)
	return {"low":lo,"high":hi,"anchor":anchor,"size":end-anchor+Vector2i.ONE,"blocked":native_blocked}

static func rotate_xy(p:Vector2i,facing:int)->Vector2i:
	var axis:Vector2i=DIRECTIONS[facing]
	return Vector2i(p.x*axis.x-p.y*axis.y,p.x*axis.y+p.y*axis.x)

static func place_face(face:Dictionary,layout_info:Dictionary,anchor:Vector2i,facing:int,ground:float)->Dictionary:
	var old:Vector2i=layout_info.anchor
	var cell:Vector2i=anchor+rotate_xy(face.cell-old,facing)
	# Rotate about the exact source anchor cell center. Preserve each native
	# integer coordinate and vertex/UV ordering (including skewed panels).
	var points:Array[Vector3i]=[]
	for v in face.vertices:
		var p:=Vector2i(roundi((v.x-old.x-0.5)*64),roundi((v.y-old.y-0.5)*64))
		p=rotate_xy(p,facing)+Vector2i(anchor.x*64+32,anchor.y*64+32)
		var h:=roundi((float(v.z)-float(layout_info.low.z)+ground)*16)
		points.append(Vector3i(p.x,p.y,h))
	var low:=Vector2i(2147483647,2147483647);var high:=Vector2i(-2147483647,-2147483647)
	for p:Vector3i in points:
		low=low.min(Vector2i(p.x,p.y));high=high.max(Vector2i(p.x,p.y))
	# Shift record cell only when signed 8-bit native local coordinates
	# cannot represent the translated face at its original relative cell.
	for axis in 2:
		var min_cell:=ceili(float(high[axis]-127-32)/64.0)
		var max_cell:=floori(float(low[axis]+128-32)/64.0)
		if min_cell>max_cell:return {}
		cell[axis]=clampi(cell[axis],min_cell,max_cell)
	var local:Array[Vector3i]=[]
	for p:Vector3i in points:
		local.append(Vector3i(p.x-cell.x*64-32,p.y-cell.y*64-32,p.z))
	return {"cell":cell,"vertices":local,"world":points}


## New author-defined quads use integer native units: x/y 1/64 cell and z
## 1/16 height unit. Only material identity is inherited; no source geometry.
static func authored_face(value:Variant,word:int)->Dictionary:
	if not value is Array or value.size()!=4:return {}
	var vertices:Array[Vector3]=[]
	var center:=Vector3.ZERO
	for p in value:
		if not p is Array or p.size()!=3 or not integer(p[0],-64,32*64) or not integer(p[1],-64,32*64) or not integer(p[2],0,127*16):return {}
		var v:=Vector3(float(p[0])/64.0,float(p[1])/64.0,float(p[2])/16.0)
		vertices.append(v);center+=v*0.25
	var lo:=Vector2(INF,INF);var hi:=Vector2(-INF,-INF)
	for v in vertices:
		lo=lo.min(Vector2(v.x,v.y));hi=hi.max(Vector2(v.x,v.y))
	if (hi.x-lo.x)*64.0>255 or (hi.y-lo.y)*64.0>255:return {}
	var normal:Vector3=(vertices[1]-vertices[0]).cross(vertices[2]-vertices[0])
	var second:Vector3=(vertices[3]-vertices[1]).cross(vertices[2]-vertices[1])
	if normal.length_squared()+second.length_squared()<0.000001:return {}
	if normal.length_squared()>0.000001 and second.length_squared()>0.000001 and normal.normalized().dot(second.normalized())<0.999:return {}
	return {"vertices":vertices,"cell":Vector2i(floori(center.x),floori(center.y)),"word":word,"op":0,"tag":0x4001,"animation":{}}
