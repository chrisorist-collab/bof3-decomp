extends RefCounted
## Proven family-level native surface roles. A brush must not promote a
## structural strip into a field simply because several source uses happened
## to have a flat center. The census nominates families; live source geometry,
## seed identity and graph proof re-establish the complete evidence.
const INDEX:="res://native-contact-family-census.json"
const SIDE_BITS:=5
const SOLID:=1
const SPECIAL:=2
const RISE:=4
const DROP:=8
const CENTER_SPECIAL:=1<<20
static var index:Dictionary={}
static var loaded:=false
var roles:Dictionary={}

static func load_index()->void:
 if loaded:return
 loaded=true
 if not FileAccess.file_exists(INDEX):return
 var data:Variant=JSON.parse_string(FileAccess.get_file_as_string(INDEX))
 if not data is Dictionary or data.get("format","")!="BOF3-NATIVE-CONTACT-FAMILY-CENSUS-1":return
 for entry:Dictionary in data.get("areas",[]):index[int(entry.area)]=entry

static func signature(g,bytes:PackedByteArray,w:int,h:int,code_offset:int,p:Vector2i)->int:
 var result:int=CENTER_SPECIAL if int(bytes[code_offset+p.y*w+p.x])==0xc0 else 0
 for d in 4:
  var q:Vector2i=p+g.DIRS[d]
  # Void alone is never proof of structural contact.
  if q.x<0 or q.y<0 or q.x>=w or q.y>=h or g._native_tile(bytes,w,q)<=0:continue
  var code:int=bytes[code_offset+q.y*w+q.x]
  var bits:=SOLID if code==16 else SPECIAL if code!=0 else 0
  for k in 2:
   var delta:int=g._height(bytes,w,q,g.OPPOSITE_CORNERS[d][k])-g._height(bytes,w,p,g.EDGE_CORNERS[d][k])
   if delta>0:bits|=RISE
   elif delta<0:bits|=DROP
  result|=bits<<(SIDE_BITS*d)
 return result

func learn(g)->void:
 load_index()
 var entry:Dictionary=index.get(int(g.source.area),{})
 if entry.is_empty() or entry.source_sha256!=g.source.source_sha256:return
 var atlas:Dictionary=g.arrangement._base_atlas(g,int(g.source.area))
 if atlas.is_empty():return
 var bytes:PackedByteArray=g.source.bundle
 var w:int=g.source.width;var h:int=g.source.height;var code_offset:int=g.source.code
 var pending:Dictionary={}
 for row:Dictionary in entry.roles:
  var f:int=row.family
  if f<0 or f>=g.materials.size():continue
  var group:Dictionary=g.materials[f]
  if int(group.source_context.flat_open)!=int(row.flat):continue
  var pure_flat:=0;var pure_nonflat:=0;var mixed:=0
  for aid:int in group.seeds:
   var art:Dictionary=g.arts[aid]
   var graph:Dictionary=atlas.get("offsets",{}).get(int(g.source.tiles)+4*int(art.floor),{})
   if graph.is_empty():continue
   if graph.mixed and not graph.proof.has(0):mixed+=int(art.occurrences)
   elif graph.labels==[f,f,f,f]:
    pure_flat+=int(art.flat_open)
    pure_nonflat+=int(art.flat_solid)+int(art.relief_open)+int(art.relief_solid)
  if pure_flat!=0 or pure_nonflat<1 or mixed<1 or pure_nonflat!=int(row.pure_nonflat) or mixed!=int(row.mixed_source):continue
  pending[f]={"flat":int(row.flat),"observed":0,"profiles":{},"tiles":{},"pure_nonflat":pure_nonflat,"mixed_source":mixed,"witnesses":[]}
 for y in h:
  for x in w:
   var p:=Vector2i(x,y)
   var tile:int=g._native_tile(bytes,w,p);var aid:int=g.tile_art.get(tile,-1)
   if aid<0 or not pending.has(int(g.arts[aid].seed)):continue
   var code:int=bytes[code_offset+y*w+x]
   if code not in [0,0xc0]:continue
   var z:int=g._height(bytes,w,p,0);var flat:=true
   for k in range(1,4):
    if g._height(bytes,w,p,k)!=z:flat=false;break
   if not flat:continue
   var role:Dictionary=pending[int(g.arts[aid].seed)]
   role.observed+=1
   var key:=signature(g,bytes,w,h,code_offset,p)
   role.profiles[key]=int(role.profiles.get(key,0))+1
   if not role.tiles.has(tile):role.tiles[tile]={}
   role.tiles[tile][key]=int(role.tiles[tile].get(key,0))+1
   if role.witnesses.size()<16:role.witnesses.append({"x":x,"y":y,"offset":int(g.source.tiles)+4*tile,"profile":key})
 for f:int in pending:
  var role:Dictionary=pending[f]
  if role.observed!=role.flat or role.profiles.has(0):continue
  roles[f]=role

static func matches(observed:int,target:int)->bool:
 return observed!=0 and bool(observed&CENTER_SPECIAL)==bool(target&CENTER_SPECIAL) and (observed&target)==observed

func choices(g,p:Vector2i,family:int)->Array:
 var result:Array=[]
 if not roles.has(family) or not g._flat_open_surface(p):return result
 var target:int=signature(g,g._target_bytes,g._target_size.x,g._target_size.y,g._target_code,p)
 if target==0:return result
 for tile:int in roles[family].tiles:
  if roles[family].tiles[tile].keys().any(func(key):return matches(int(key),target)):
   result.append({"tile":tile,"art":int(g.tile_art[tile]),"quality":0.0})
 return result

func permits(g,p:Vector2i,family:int)->bool:
 if not roles.has(family) or not g._flat_open_surface(p):return true
 return not choices(g,p,family).is_empty()

func permits_tile(g,p:Vector2i,family:int,tile:int)->bool:
 if not roles.has(family) or not g._flat_open_surface(p):return true
 return choices(g,p,family).any(func(row):return int(row.tile)==tile)
