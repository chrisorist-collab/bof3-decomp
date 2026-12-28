extends RefCounted
## Some outdoor ground is an alternating coherent surface, not a random
## distribution of individual tiles. The original can shift phase between
## patches; prove horizontal and vertical adjacency, not absolute parity.
const C:=preload("res://area_codec.gd")
const INDEX:="res://native-ground-local-phase-catalog.json"
static var _catalog:Array=[]
static var _loaded:=false
static func catalog()->Array:
 if _loaded:return _catalog
 _loaded=true
 var data:Variant=JSON.parse_string(FileAccess.get_file_as_string(INDEX))
 if data is Dictionary and data.get("format","")=="BOF3-NATIVE-GROUND-LOCAL-PHASE-1":_catalog=data.get("areas",[])
 return _catalog

static func lookup(g,family:int)->Dictionary:
 for r:Dictionary in catalog():
  if int(r.area)==int(g.source.area) and int(r.family)==family and r.sha==g.source.source_sha256:return r
 return {}

static func learn(g,family:int)->Dictionary:
 return learn_record(g,family,lookup(g,family))

static func learn_record(g,family:int,record:Dictionary)->Dictionary:
 if record.is_empty():return {}
 var tiles:Array=record.pattern.map(func(v):return int(v))
 if tiles.size()!=4:return {}
 var ids:Array=[];var pixels:Dictionary={}
 for tile:int in tiles:
  var aid:int=g.tile_art.get(tile,-1)
  if aid<0 or ids.has(aid) or g.arts[aid].labels!=[family,family,family,family] or g.decoder.has_cycle(int(g.arts[aid].word)):return {}
  var tex:Texture2D=g.decoder.swatch(tile)
  if tex==null:return {}
  pixels[C.sha256(tex.get_image().get_data())]=true
  ids.append(aid)
 if pixels.size()!=4:return {}
 var s:Dictionary=g.source;var atlas:Dictionary={};var flat:Dictionary={};var pure:=[family,family,family,family]
 var counts:Dictionary={};var witnesses:Dictionary={};var tested:=0;var hits:=0
 # Exact local identity is necessary when an arrangement atlas omits the
 # primary descriptor, as with AREA124 tile 88. Never infer missing art.
 var local_art:bool=record.get("local_art",false)
 if not local_art:atlas=g.arrangement._base_atlas(g,int(s.area))
 for y in range(1,int(s.height)-1):
  for x in range(1,int(s.width)-1):
   var c:=C.cell(s,x,y)
   if c.code!=0 or c.corners.min()!=c.corners.max():continue
   var ai:int=-1
   if local_art:
    ai=g.tile_art.get(int(c.tile),-1)
    if ai<0 or g.arts[ai].labels!=pure or g.decoder.has_cycle(int(g.arts[ai].word)):continue
   else:
    var row:Dictionary=atlas.get("offsets",{}).get(int(s.tiles)+4*int(c.tile),{})
    if row.is_empty() or row.labels!=pure:continue
    ai=row.art
   var phase:=ids.find(ai)
   if phase>=0:counts[phase]=int(counts.get(phase,0))+1
   flat[Vector2i(x,y)]={"phase":phase,"z":c.corners[0]}
 for p:Vector2i in flat:
  var from:Dictionary=flat[p];var phase:int=from.phase
  if phase<0:continue
  for d in 4:
   var n:Dictionary=flat.get(p+g.DIRS[d],{})
   if n.is_empty() or n.z!=from.z:continue
   var expect:int=phase^ (2 if d in [0,2] else 1)
   var k:=Vector2i(phase,d)
   if not witnesses.has(k):witnesses[k]=[0,0]
   witnesses[k][1]+=1;tested+=1
   if n.phase==expect:witnesses[k][0]+=1;hits+=1
 if counts.size()!=4 or counts.values().min()<24 or witnesses.size()!=16 or tested<200 or float(hits)/float(tested)<0.68:return {}
 var weakest:=1.0
 for v:Array in witnesses.values():
  var rate:=float(v[0])/float(v[1]);weakest=minf(weakest,rate)
  if int(v[0])<8 or rate<0.45:return {}
 # Correct phase neighbors must also have compatible actual texture edges.
 var max_gap:=0.0
 for i in 4:
  for d in 4:
   var to:int=i^(2 if d in [0,2] else 1)
   var a_strips:Array=[];var b_strips:Array=[]
   if local_art:
    a_strips=g.arts[ids[i]].edge_strips;b_strips=g.arts[ids[to]].edge_strips
   else:
    var ar:Dictionary=atlas.offsets.get(int(s.tiles)+4*int(tiles[i]),{})
    var br:Dictionary=atlas.offsets.get(int(s.tiles)+4*int(tiles[to]),{})
    if ar.is_empty() or br.is_empty():return {}
    a_strips=ar.strips;b_strips=br.strips
   var gap:=0.0
   for k in 4:gap+=a_strips[d][k].distance_to(b_strips[(d+2)%4][k])/4.0
   max_gap=maxf(max_gap,gap)
 if max_gap>0.12:return {}
 return {"source_sha256":s.source_sha256,"area":int(s.area),"family":family,"primary":ids[0],"base":tiles[0],"details":[],"standalone_count":0,"density":0.0,"phase_tiles":tiles,"phase_arts":ids,"phase_count":4,"phase_witnesses":hits,"local_phase_tested":tested,"local_phase_counts":counts,"local_phase_min_support":weakest,"local_phase_max_gap":max_gap}


## Separate distinct source-proven coherent floor styles that a colour
## clustering pass has merged. Only the four exact witnessed native arts
## move; existing family indices and unrelated transitions remain intact.
static func split_qualified(g)->void:
 for record:Dictionary in catalog():
  if not record.has("split_from") or int(record.area)!=int(g.source.area) or record.sha!=g.source.source_sha256:continue
  var old:int=record.split_from;var mid:int=record.family
  if old<0 or old>=g.materials.size() or mid!=g.materials.size() or not record.get("local_art",false):continue
  var proof:=learn_record(g,old,record)
  if proof.is_empty():continue
  var parent:Dictionary=g.materials[old];var ids:Array=proof.phase_arts
  if ids.has(parent.art) or not ids.all(func(id):return parent.seeds.has(id)):continue
  var total:=0
  for id:int in ids:total+=int(g.arts[id].occurrences)
  for id:int in ids:
   parent.seeds.erase(id);g.arts[id].seed=mid;g.arts[id].labels=[mid,mid,mid,mid]
  parent.occurrences-=total
  g.materials.append({"art":proof.primary,"tile":proof.base,"seeds":ids.duplicate(),"pure":0,"transitions":0,"transition_keys":{},"occurrences":total})
