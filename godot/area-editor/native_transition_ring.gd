extends RefCounted
## Eight-direction native terrain grammar. Keep original cell positions as
## witnesses, never assume rotations or infer missing neighbours from color.
const C:=preload("res://area_codec.gd")
const DIRS:=[Vector2i(0,-1),Vector2i(1,-1),Vector2i(1,0),Vector2i(1,1),Vector2i(0,1),Vector2i(-1,1),Vector2i(-1,0),Vector2i(-1,-1)]
const NAMES:=["N","NE","E","SE","S","SW","W","NW"]
var cache:Dictionary={}

func learn(g)->Dictionary:
 var key:String=g.source.source_sha256
 if cache.has(key):return cache[key]
 var source:Dictionary=g.source
 var atlas:Dictionary=g.arrangement.atlas(g,int(source.area))
 # Some AREAs do not yet have qualified arrangement pairs. Their local
 # source labels remain useful, but the report must distinguish this from
 # the completed native orientation classification.
 var classified:=not atlas.is_empty()
 if not classified:atlas=g.arrangement._base_atlas(g,int(source.area))
 var map:Dictionary={}
 for y in range(1,int(source.height)-1):
  for x in range(1,int(source.width)-1):
   var c:=C.cell(source,x,y)
   if c.code!=0 or c.corners.min()!=c.corners.max():continue
   var r:Dictionary=atlas.offsets.get(int(source.tiles)+4*int(c.tile),{})
   if r.is_empty() or r.labels.size()!=4 or int(r.flat_open)<1:continue
   map[Vector2i(x,y)]={"tile":int(r.tile),"offset":int(r.offset),"labels":r.labels.duplicate(),"height":int(c.corners[0]),"art":int(r.art)}
 # A corner-classified "pure" tile can still contain a partial patch of
 # dirt in its interior. Use the exact palette center pixel art, not just
 # four matching corner labels or an inferred material role.
 var bases:Dictionary={};var pixels:Dictionary={}
 for f in g.materials.size():
  var tile:int=g.materials[f].tile;var tex:Texture2D=g.decoder.swatch(tile)
  if tex!=null:bases[f]={"tile":tile,"pixel":C.sha256(tex.get_image().get_data())}
 var centers:Dictionary={};var adjacency:Dictionary={}
 for p:Vector2i in map:
  var center:Dictionary=map[p];var f:int=center.labels[0]
  if not bases.has(f) or not center.labels.all(func(v):return v==f):continue
  if not pixels.has(center.tile):
   var tex:Texture2D=g.decoder.swatch(int(center.tile))
   pixels[center.tile]=C.sha256(tex.get_image().get_data()) if tex!=null else ""
  if pixels[center.tile]!=bases[f].pixel:continue
  if not centers.has(f):centers[f]={"count":0,"tiles":{},"directions":{},"base":bases[f]}
  var material:Dictionary=centers[f];material.count+=1
  material.tiles[center.tile]=int(material.tiles.get(center.tile,0))+1
  if not adjacency.has(center.tile):adjacency[center.tile]={}
  for d in 8:
   var n:Dictionary=map.get(p+DIRS[d],{})
   if n.is_empty() or n.height!=center.height:continue
   if not adjacency[center.tile].has(d):adjacency[center.tile][d]={}
   var by_tile:Dictionary=adjacency[center.tile][d]
   by_tile[n.tile]=int(by_tile.get(n.tile,0))+1
   if n.labels==center.labels:continue
   if not material.directions.has(d):material.directions[d]={}
   var directional:Dictionary=material.directions[d]
   if not directional.has(n.tile):directional[n.tile]={"tile":n.tile,"offset":n.offset,"labels":n.labels.duplicate(),"count":0,"witnesses":[]}
   var record:Dictionary=directional[n.tile];record.count+=1
   if record.witnesses.size()<8:record.witnesses.append({"center":[p.x,p.y],"center_tile":center.tile,"neighbor":[p.x+DIRS[d].x,p.y+DIRS[d].y],"height":center.height})
 var result:Dictionary={"area":int(source.area),"source_sha256":key,"centers":centers,"adjacency":adjacency,"classified":classified}
 cache[key]=result
 return result

func pair(g,center:int,other:int)->Array:
 var learned:=learn(g);var material:Dictionary=learned.centers.get(center,{})
 var directions:Array=[]
 for d in 8:
  var rows:Array=[];var observed:int=0
  for r:Dictionary in material.get("directions",{}).get(d,{}).values():
   if not r.labels.has(center) or not r.labels.has(other) or not r.labels.all(func(f):return f in [center,other]):continue
   rows.append(r.duplicate(true));observed+=int(r.count)
  rows.sort_custom(func(a,b):return a.count>b.count or (a.count==b.count and a.tile<b.tile))
  directions.append({"direction":NAMES[d],"observed":observed,"tiles":rows})
 return directions

func score(g,center_tile:int,neighbor_tile:int,direction:int)->int:
 return int(learn(g).adjacency.get(center_tile,{}).get(direction,{}).get(neighbor_tile,0))

## Use all eight actual pure-center neighbours as a soft preference, never
## replacing an existing valid tile or changing its intended corner mask.
## Compare every touching rendered texture, including derived corners.
var candidate_mode:=false
const QUALIFICATION:="res://native-transition-ring-qualification.json"
static var qualified:Dictionary={}
func allowed(g,labels:Array)->bool:
 if candidate_mode:return true
 if qualified.is_empty() and FileAccess.file_exists(QUALIFICATION):
  var j:Variant=JSON.parse_string(FileAccess.get_file_as_string(QUALIFICATION))
  if j is Dictionary:qualified=j
 var ids:Array=[]
 for f in labels:
  if not ids.has(f):ids.append(f)
 ids.sort()
 for r in qualified.get("areas",[]):
  if int(r.area)==int(g.source.area) and r.sha==g.source.source_sha256 and r.pairs.any(func(v):return v.map(func(f):return int(f))==ids):return true
 return false

func _entry(g,p:Vector2i,local:Dictionary,external:Dictionary,transforms:Dictionary)->Dictionary:
 if transforms.has(p):
  var r:Dictionary=transforms[p]
  return {"labels":r.labels,"strips":r.virtual_art.edge_strips,"area":-1,"word":r.word,"join":r.get("join",[])}
 if external.has(p) or (g._existing_external.has(p) and not local.has(p)):return {}
 if g._existing_transformed.has(p) and not local.has(p):return {}
 return g.arrangement.local(g,int(local.get(p,g._existing_tile(p))))

func _same_level(g,p:Vector2i,q:Vector2i)->bool:
 return g._flat_open_surface(p) and g._flat_open_surface(q) and g._height(g._target_bytes,g._target_size.x,p,0)==g._height(g._target_bytes,g._target_size.x,q,0)

func _support(learned:Dictionary,tile:int,neighbors:Dictionary)->float:
 var value:=0.0
 for d:int in neighbors:
  var n:Dictionary=neighbors[d]
  if not n.has("tile") or n.labels.is_empty() or not n.labels.all(func(v):return v==n.labels[0]):continue
  var f:int=n.labels[0];var direction:int=(d+4)%8
  var family:Dictionary=learned.centers.get(f,{})
  if not family.get("tiles",{}).has(int(n.tile)):continue
  var same:Dictionary=family.get("directions",{}).get(direction,{})
  var count:int=same.get(tile,{}).get("count",0)
  var exact:int=learned.adjacency.get(int(n.tile),{}).get(direction,{}).get(tile,0)
  value+=log(1.0+float(count))+0.5*log(1.0+float(exact))
 return value

func _gaps(r:Dictionary,neighbors:Dictionary)->Array:
 var gaps:Array=[]
 for d in [0,2,4,6]:
  if not neighbors.has(d):continue
  var neighbor:Dictionary=neighbors[d];var gap:=0.0
  for k in 4:gap+=r.strips[d/2][k].distance_to(neighbor.strips[(d/2+2)%4][k])/4.0
  gaps.append(gap)
 return gaps

func _repeats(g,r:Dictionary,neighbors:Dictionary)->int:
 var key:String=g.organic_edge.pixel_id(g,int(r.word));var count:=0
 for d in [0,2,4,6]:
  if not neighbors.has(d):continue
  var n:Dictionary=neighbors[d]
  if n.labels==r.labels and n.has("word") and n.get("join",[]).is_empty() and g.organic_edge.pixel_id(g,int(n.word))==key:count+=1
 return count

func apply(g,desired:Dictionary,patch:Dictionary,local:Dictionary,external:Dictionary,transforms:Dictionary,preview:Dictionary,missing:Dictionary,arrangement_refs:Dictionary)->Dictionary:
 var changes:Dictionary={};var learned:Dictionary={};var paths:=local.keys()
 paths.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
 for p:Vector2i in paths:
  if not desired.has(p) or missing.has(p) or transforms.has(p) or external.has(p) or not g._flat_open_surface(p):continue
  var labels:Array=desired[p];var ids:Dictionary={}
  for f in labels:ids[f]=true
  if ids.size()!=2 or not allowed(g,labels):continue
  var original:Dictionary=_entry(g,p,local,external,transforms)
  if original.is_empty() or original.labels!=labels or int(original.flat_open)<1:continue
  var neighbors:Dictionary={};var complete:=true
  for d in 8:
   var q:Vector2i=p+DIRS[d]
   if not _same_level(g,p,q):continue
   var n:=_entry(g,q,local,external,transforms)
   if n.is_empty() or missing.has(q):
    if d%2==0:complete=false
    continue
   neighbors[d]=n
  if not complete or neighbors.is_empty():continue
  if learned.is_empty():learned=learn(g)
  var old_score:=_support(learned,int(original.tile),neighbors);var old_gaps:=_gaps(original,neighbors);var old_repeats:=_repeats(g,original,neighbors)
  var best:Dictionary={};var best_score:=old_score;var best_gap:=INF
  var original_pixel:String=g.organic_edge.pixel_id(g,int(original.word))
  for r:Dictionary in g.arrangement.atlas(g,int(g.source.area)).patterns.get(g._pattern(labels),[]):
   if r.labels!=labels or int(r.flat_open)<1 or int(r.tile)==int(original.tile) or not g._compatible(p,int(r.tile)) or not g._paint_context_allowed(p,r):continue
   if g.organic_edge.pixel_id(g,int(r.word))==original_pixel:continue
   var support:=_support(learned,int(r.tile),neighbors)
   if support<=old_score+0.01 or _repeats(g,r,neighbors)>old_repeats:continue
   var gaps:=_gaps(r,neighbors);var good:=true;var total:=0.0
   for i in gaps.size():
    if gaps[i]>old_gaps[i]+0.002 or gaps[i]>0.12:good=false;break
    total+=gaps[i]
   if not good:continue
   if support>best_score or (is_equal_approx(support,best_score) and total<best_gap):best=r;best_score=support;best_gap=total
  if best.is_empty():continue
  var tile:int=best.tile;local[p]=tile;patch[p]=tile;preview[p]=g._recipient_anchor(tile);arrangement_refs[p]=best
  changes[p]={"before":int(original.tile),"after":tile,"support_before":old_score,"support_after":best_score}
 return changes
