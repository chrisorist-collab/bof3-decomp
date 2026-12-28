extends RefCounted
## A native corner is contextual rather than one tile per compass direction.
## Store the full available eight-sector label ring plus the four actual
## 2x2 corner neighborhoods, each consisting of three adjacent cells.
## Unknown/sloped/different-height neighbors are not filled or inferred.
const C:=preload("res://area_codec.gd")
const R:=preload("res://native_transition_ring.gd")
const CORNER_SECTORS:=[[0,1,2],[2,3,4],[4,5,6],[6,7,0]]
var cache:Dictionary={}

func _key(labels:Array,neighbors:Dictionary,sectors:Array)->String:
 var signature:=str(labels)
 for d:int in sectors:
  var row:Dictionary=neighbors.get(d,{})
  if row.is_empty() or row.get("labels",[]).size()!=4 or row.labels.has(-1):return ""
  signature+="|"+str(row.labels)
 return signature

func signatures(labels:Array,neighbors:Dictionary)->Array:
 var result:Array=[]
 for k in 4:
  var sector:Array=CORNER_SECTORS[k]
  var key:=_key(labels,neighbors,sector)
  if not key.is_empty():result.append("%d:%s"%[k,key])
  # Preserve the actual two-neighbor geometry when the third corner cell
  # was sloped, blocked or otherwise unavailable in the original map.
  for i in 3:
   var axes:Array=[sector[i],sector[(i+1)%3]]
   var partial:=_key(labels,neighbors,axes)
   if not partial.is_empty():result.append("p%d.%d:%s"%[k,i,partial])
 var full:=_key(labels,neighbors,[0,1,2,3,4,5,6,7])
 if not full.is_empty():result.append("8:"+full)
 return result

func corner_role(labels:Array,family:int)->String:
 var count:=labels.count(family)
 if count==1:return "convex"
 if count==3:return "concave"
 if count!=2:return "not-transition"
 if labels[0]==labels[3]:return "diagonal"
 return "straight"

func learn(g)->Dictionary:
 var sha:String=g.source.source_sha256
 if cache.has(sha):return cache[sha]
 var source:Dictionary=g.source;var atlas:Dictionary=g.arrangement._base_atlas(g,int(source.area));var map:Dictionary={};var patterns:Dictionary={};var pure_pixels:Dictionary={};var by_tile_pixels:Dictionary={}
 for f in g.materials.size():
  var tex:Texture2D=g.decoder.swatch(int(g.materials[f].tile))
  if tex!=null:pure_pixels[f]=C.sha256(tex.get_image().get_data())
 for y in range(1,int(source.height)-1):
  for x in range(1,int(source.width)-1):
   var p:=Vector2i(x,y);var c:=C.cell(source,x,y)
   if c.code!=0 or c.corners.min()!=c.corners.max():continue
   var r:Dictionary=atlas.get("offsets",{}).get(int(source.tiles)+4*int(c.tile),{})
   if r.is_empty() or r.labels.size()!=4 or r.labels.has(-1) or int(r.flat_open)<1:continue
   var tile:int=r.tile
   if not by_tile_pixels.has(tile):
    var tex:Texture2D=g.decoder.swatch(tile)
    by_tile_pixels[tile]=C.sha256(tex.get_image().get_data()) if tex!=null else ""
   map[p]={"tile":tile,"labels":r.labels,"offset":int(r.offset),"z":c.corners[0],"pixel":by_tile_pixels[tile]}
 var pure_contacts:Dictionary={};var mixed_cells:=0;var full_cells:=0;var context_count:=0
 for p:Vector2i in map:
  var c:Dictionary=map[p];var neighbors:Dictionary={}
  for d in 8:
   var q:Vector2i=p+R.DIRS[d];var n:Dictionary=map.get(q,{})
   if not n.is_empty() and n.z==c.z:neighbors[d]=n
  var labels:Array=c.labels
  if labels.all(func(f):return f==labels[0]):
   var center:int=labels[0]
   if c.pixel!=pure_pixels.get(center,""):continue
   for d:int in neighbors:
    var n:Dictionary=neighbors[d];var role:=corner_role(n.labels,center)
    var ids:Dictionary={}
    for v:int in n.labels:ids[v]=true
    if role=="not-transition" or ids.size()!=2:continue
    var other:int=-1
    for v:int in ids:
     if v!=center:other=v
    if other<0:continue
    var pair:="%d:%d"%[center,other]
    if not pure_contacts.has(pair):pure_contacts[pair]={}
    if not pure_contacts[pair].has(d):pure_contacts[pair][d]={}
    var roles:Dictionary=pure_contacts[pair][d]
    if not roles.has(role):roles[role]={"count":0,"tiles":{}}
    var row:Dictionary=roles[role];row.count+=1
    if not row.tiles.has(n.tile):row.tiles[n.tile]={"count":0,"offset":n.offset,"labels":n.labels,"witness":[[p.x,p.y],[p.x+R.DIRS[d].x,p.y+R.DIRS[d].y]],"height":c.z}
    row.tiles[n.tile].count+=1
   continue
  mixed_cells+=1
  var signatures_here:=signatures(labels,neighbors)
  full_cells+=int(neighbors.size()==8)
  for key:String in signatures_here:
   if not patterns.has(key):patterns[key]={}
   var by_tile:Dictionary=patterns[key]
   if not by_tile.has(c.tile):by_tile[c.tile]={"count":0,"offset":c.offset,"labels":labels,"witness":[p.x,p.y],"height":c.z}
   by_tile[c.tile].count+=1;context_count+=1
 var result:Dictionary={"source_sha256":sha,"area":int(source.area),"contexts":patterns,"contacts":pure_contacts,"mixed":mixed_cells,"full":full_cells,"witnesses":context_count}
 cache[sha]=result;return result

func support(learned:Dictionary,tile:int,keys:Array)->float:
 var score:=0.0
 for key:String in keys:
  var count:int=learned.contexts.get(key,{}).get(tile,{}).get("count",0)
  score+=(3.0 if key.begins_with("8:") else (0.5 if key.begins_with("p") else 1.0))*log(1.0+float(count))
 return score

## Candidate pass selects only source-witnessed alternatives with the same
## intended corner semantics. Refuse substitutions that worsen observed
## pure-center support, introduce seams, or increase identical neighboring art.
const QUALIFICATION:="res://native-corner-context-qualification.json"
static var qualified:Dictionary={}
var candidate_mode:=false
func allowed(g,labels:Array)->bool:
 if candidate_mode:return true
 if qualified.is_empty():
  var v:Variant=JSON.parse_string(FileAccess.get_file_as_string(QUALIFICATION))
  if v is Dictionary:qualified=v
 var ids:Array=[]
 for f:int in labels:
  if not ids.has(f):ids.append(f)
 ids.sort()
 for r:Dictionary in qualified.get("areas",[]):
  if int(r.area)==int(g.source.area) and r.sha==g.source.source_sha256 and r.pairs.any(func(v):return v.map(func(f):return int(f))==ids):return true
 return false

func apply(g,desired:Dictionary,patch:Dictionary,local:Dictionary,external:Dictionary,transforms:Dictionary,preview:Dictionary,missing:Dictionary,arrangement_refs:Dictionary)->Dictionary:
 var changes:Dictionary={};var learned:Dictionary={};var ring:Dictionary={}
 var paths:=local.keys();paths.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
 var learner=g.transition_ring
 for p:Vector2i in paths:
  if not desired.has(p) or missing.has(p) or transforms.has(p) or external.has(p) or not g._flat_open_surface(p):continue
  var labels:Array=desired[p];var ids:Dictionary={}
  for f:int in labels:ids[f]=true
  if ids.size()<2 or not allowed(g,labels):continue
  var original:Dictionary=learner._entry(g,p,local,external,transforms)
  if original.is_empty() or original.labels!=labels or int(original.flat_open)<1:continue
  var neighbors:Dictionary={};var complete:=true
  for d in 8:
   var q:Vector2i=p+R.DIRS[d]
   if not learner._same_level(g,p,q):continue
   var n:Dictionary=learner._entry(g,q,local,external,transforms)
   if n.is_empty() or missing.has(q):
    if d%2==0:complete=false
    continue
   neighbors[d]=n
  if not complete or neighbors.is_empty():continue
  var keys:=signatures(labels,neighbors)
  if keys.is_empty():continue
  if learned.is_empty():learned=learn(g);ring=learner.learn(g)
  var old_score:=support(learned,int(original.tile),keys)
  var old_ring:float=learner._support(ring,int(original.tile),neighbors)
  var old_gaps:Array=learner._gaps(original,neighbors);var old_repeat:int=learner._repeats(g,original,neighbors)
  var best:Dictionary={};var best_score:=old_score;var best_gap:=INF
  var original_pixel:String=g.organic_edge.pixel_id(g,int(original.word))
  for r:Dictionary in g.arrangement.atlas(g,int(g.source.area)).patterns.get(g._pattern(labels),[]):
   var tile:int=r.tile
   if r.labels!=labels or int(r.flat_open)<1 or tile==int(original.tile) or not g._compatible(p,tile) or not g._paint_context_allowed(p,r):continue
   if g.organic_edge.pixel_id(g,int(r.word))==original_pixel:continue
   var score:=support(learned,tile,keys)
   if score<=old_score+0.01 or learner._support(ring,tile,neighbors)+0.001<old_ring or learner._repeats(g,r,neighbors)>old_repeat:continue
   var gaps:Array=learner._gaps(r,neighbors);var good:=true;var total:=0.0
   for i in gaps.size():
    if gaps[i]>old_gaps[i]+0.002 or gaps[i]>0.12:good=false;break
    total+=gaps[i]
   if not good:continue
   if score>best_score or (is_equal_approx(score,best_score) and total<best_gap):best=r;best_score=score;best_gap=total
  if best.is_empty():continue
  var tile:int=best.tile
  local[p]=tile
  if tile==g._existing_tile(p) and not g._existing_external.has(p) and not g._existing_transformed.has(p):
   patch.erase(p);preview.erase(p);arrangement_refs.erase(p)
  else:patch[p]=tile;preview[p]=g._recipient_anchor(tile);arrangement_refs[p]=best
  changes[p]={"before":int(original.tile),"after":tile,"support_before":old_score,"support_after":best_score}
 return changes
