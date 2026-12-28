extends RefCounted
## Source opcode 34: Area_DrawParts -> Camera_SetModelMatrix -> RotMatrix.
## All numbers below come from the native packed record; no simulated
## per-object motion or inferred vertices. Editor uses existing ortho view.
static func signed10(word:int)->int:
 var n:=word&1023
 return n-1024 if n&512 else n

static func packed_axes(word:int)->Vector3i:
 return Vector3i((word>>20)&1023,(word>>10)&1023,word&1023)

## Exact authored world XY quarter-turn, after the original native matrix.
## This is editor metadata, not an approximation to native Euler rates.
static func rotate_xy(p:Vector2i,turn:int)->Vector2i:
 match turn:
  1:return Vector2i(-p.y,p.x)
  2:return -p
  3:return Vector2i(p.y,-p.x)
 return p

static func rotate_vector(p:Vector3,turn:int)->Vector3:
 match turn:
  1:return Vector3(-p.y,p.x,p.z)
  2:return Vector3(-p.x,-p.y,p.z)
  3:return Vector3(p.y,-p.x,p.z)
 return p

static func rotate_cell_relative(p:Vector3,turn:int)->Vector3:
 var center:=Vector3(0.5,0.5,0)
 return center+rotate_vector(p-center,turn)

static func rotate_corners(corners:Array,turn:int)->Array:
 var result:=corners.duplicate()
 for i in turn:result=[result[2],result[0],result[3],result[1]]
 return result

static func authored_turn(source:Dictionary,word:int)->int:
 if not preload("res://borrowed_material.gd").is_marker(word):return 0
 var id:=word&preload("res://borrowed_material.gd").ID_MASK
 for row in source.get("borrowed",[]):
  if int(row.id)==id and int(row.category)==12:return int(row.get("model_turn",0))
 return 0

static func decode(source:Dictionary,r:Dictionary)->Dictionary:
 if int(r.op)!=34:return {}
 var b:PackedByteArray=source.bundle;var p:int=r.offset;var stop:int=r.end
 if p<48 or stop>b.size() or stop<p+36 or (stop-p-12)%24!=0 or int(b[p+2])*4!=stop-p:return {}
 var center:=Vector3(r.x+0.5,r.y+0.5,0)
 var local_origin:=Vector3(b.decode_s8(p+7)/64.0,b.decode_s8(p+6)/64.0,-b.decode_s16(p+4)/16.0)
 var speed:=packed_axes(b.decode_u32(p+8));var parts:Array[Dictionary]=[]
 for at in range(p+12,stop,24):
  var vertices:Array[Vector3i]=[]
  for i in 4:
   var bits:=packed_axes(b.decode_u32(at+4+4*i))
   vertices.append(Vector3i(signed10(bits.x),signed10(bits.y),signed10(bits.z)))
  parts.append({"axes":packed_axes(b.decode_u32(at))*4,"vertices":vertices,"word":b.decode_u32(at+20),"offset":at})
 var turn:=authored_turn(source,int(parts[0].word))
 # The original packed signed offsets stay intact. A world turn may map
 # -128 to +128, which is valid spatially but cannot be stored in an s8.
 # Derive the oriented pivot directly from the exact reference metadata.
 var origin:=center+rotate_vector(local_origin,turn)
 return {"origin":origin,"speed":speed,"parts":parts,"tag":b.decode_u16(p),"offset":p,"turn":turn}

static func gcd(a:int,b:int)->int:
 while b!=0:
  var r:=a%b;a=b;b=r
 return a

static func period(speed:Vector3i)->int:
 return 4096/gcd(gcd(gcd(4096,speed.x*4),speed.y*4),speed.z*4)

static func angles(speed:Vector3i,initial:Vector3i,tick:int)->Vector3i:
 var a:=initial+speed*((tick&4095)*4)
 return Vector3i(a.x&4095,a.y&4095,a.z&4095)

static var trig_cache:Dictionary={}
static func trig(angle:int)->Vector2i:
 var n:=angle&4095
 if not trig_cache.has(n):
  var rad:=float(n)*TAU/4096.0
  trig_cache[n]=Vector2i(roundi(cos(rad)*4096.0),roundi(sin(rad)*4096.0))
 return trig_cache[n]

## PSYQ-style fixed 12-bit matrix coefficients. Native RotMatrix uses
## Rx*Ry*Rz, truncating each stated intermediate multiplication.
static func matrix12(a:Vector3i)->Array[Vector3i]:
 var x:=trig(a.x);var y:=trig(a.y);var z:=trig(a.z)
 var tx:=(-z.x*y.y)>>12;var ty:=(-z.y*y.y)>>12
 return [
  Vector3i((z.x*y.x)>>12,(-z.y*y.x)>>12,y.y),
  Vector3i(((z.y*x.x)>>12)-((tx*x.y)>>12),((z.x*x.x)>>12)+((ty*x.y)>>12),(-y.x*x.y)>>12),
  Vector3i(((z.y*x.y)>>12)+((tx*x.x)>>12),((z.x*x.y)>>12)-((ty*x.x)>>12),(y.x*x.x)>>12)
 ]

static func dot(a:Vector3i,b:Vector3i)->int:
 return a.x*b.x+a.y*b.y+a.z*b.z

static func local_vertices(data:Dictionary,part:Dictionary,tick:int)->Array[Vector3]:
 var m:=matrix12(angles(data.speed,part.axes,tick));var vertices:Array[Vector3]=[]
 for v:Vector3i in part.vertices:
  # Retain the fixed-point matrix fraction in local model space.
  # Native xyz are world units; one cell =128, one height unit =16.
  vertices.append(rotate_vector(Vector3(dot(m[0],v)/524288.0,dot(m[1],v)/524288.0,-dot(m[2],v)/65536.0),int(data.get("turn",0))))
 return vertices

static func world_vertices(data:Dictionary,part:Dictionary,tick:int)->Array[Vector3]:
 var vertices:Array[Vector3]=[]
 for v in local_vertices(data,part,tick):vertices.append(data.origin+v)
 return vertices

static func quads(source:Dictionary,r:Dictionary,tick:int=0)->Array:
 var out:Array=[];var data:=decode(source,r)
 if data.is_empty():return out
 for part in data.parts:
  out.append({"vertices":world_vertices(data,part,tick),"word":part.word,"offset":part.offset})
 return out

static func describe(source:Dictionary,r:Dictionary)->String:
 var data:=decode(source,r)
 if data.is_empty():return "Invalid rotating part record"
 var cycle:=period(data.speed)
 return "%d native 3D faces; %s; %s."%[data.parts.size(),"static rotated geometry" if cycle==1 else "%d-tick rotation cycle, rates %s"%[cycle,str(data.speed)],"editor-only placement supported; runtime deferred"]
