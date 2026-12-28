extends RefCounted
## Exact source-material companion atlas. The candidate area group comes
## from a 200-AREA exact pixel census; identities and all corner/edge evidence
## are verified again against the current local media before use.
const C:=preload("res://area_codec.gd")
const T:=preload("res://native_tiles.gd")
const AREAS:=[0,3,5,6,12,61,95]
const EDGE:=[[0,1],[1,3],[2,3],[0,2]]
const OPPOSITE:=[[2,3],[0,2],[0,1],[1,3]]
const DIRS:=[Vector2i.UP,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.LEFT]
var donors:Dictionary={}
var pairs:Dictionary={}
var matches:Dictionary={}
var primary_images:Dictionary={}
var resolved_refs:Dictionary={}

func possible(primary)->bool:
 return int(primary.source.area) in AREAS

func donor(primary,area:int)->Dictionary:
 if donors.has(area):return donors[area]
 var source:=C.read_original(primary.source.media_root,area)
 if not source.ok:return {}
 var t:=T.new(source)
 var model=load("res://native_ground_palette.gd").new(source,t)
 donors[area]={"source":source,"decoder":t,"model":model}
 return donors[area]

func family_matches(primary,area:int)->Dictionary:
 if matches.has(area):return matches[area]
 var d:=donor(primary,area)
 if d.is_empty():return {}
 var actual:Dictionary={};var hashed:Dictionary={}
 for family in primary.materials.size():
  if not primary_images.has(family):
   var img:Image=primary.decoder.swatch(primary.materials[family].tile).get_image()
   primary_images[family]=img.get_data()
  var key:=hash(primary_images[family])
  if not hashed.has(key):hashed[key]=[]
  hashed[key].append(family)
 for art in d.model.arts:
  if art.floor<0 or art.occurrences<=0:continue
  var pixels:PackedByteArray=d.decoder.swatch(art.floor).get_image().get_data()
  for family in hashed.get(hash(pixels),[]):
   # Hashes only accelerate exact byte equality; no color-only matches.
   if not actual.has(family) and pixels==primary_images[family]:actual[family]=art.floor
 matches[area]=actual
 return actual

static func sample(tex:Image,a:Vector3,b:Vector3,ids:Array)->Dictionary:
 var labels:Array=[];var colors:Array=[];var quality:=0.0;var strong:=true
 for k in 4:
  var mean:=Vector3.ZERO
  for x in 2:
   for y in 2:
    var c:=tex.get_pixel(15-x if k&1 else x,15-y if k&2 else y)
    mean+=Vector3(c.r,c.g,c.b)/4.0
  var da:=mean.distance_to(a);var db:=mean.distance_to(b)
  labels.append(ids[0] if da<db else ids[1]);colors.append(mean)
  strong=strong and minf(da,db)<=0.13 and absf(da-db)>=0.025
  quality+=minf(da,db)
 return {"labels":labels,"colors":colors,"quality":quality,"strong":strong}

func candidates(primary,area:int,ids:Array)->Dictionary:
 var key:="%d:%d:%d"%[area,ids[0],ids[1]]
 if pairs.has(key):return pairs[key]
 var result:Dictionary={};pairs[key]=result
 var m:=family_matches(primary,area)
 if not m.has(ids[0]) or not m.has(ids[1]):return result
 var d:=donor(primary,area);var native=d.model
 var a:Vector3=primary.arts[primary.materials[ids[0]].art].mean
 var b:Vector3=primary.arts[primary.materials[ids[1]].art].mean
 if a.distance_to(b)<0.047:return result
 var samples:Array=[]
 for art in native.arts:samples.append(sample(d.decoder.swatch(art.representative).get_image(),a,b,ids))
 for aid in native.arts.size():
  var art:Dictionary=native.arts[aid];var s:Dictionary=samples[aid]
  if not s.strong or s.labels.all(func(v):return v==s.labels[0]) or art.occurrences<=0:continue
  if not C.Borrow.validate(d.source,art.word,true) or C.Borrow.is_marker(art.word) or d.decoder.has_cycle(art.word):continue
  var proof:Array=[0,0,0,0]
  for obs:int in native._observed[aid]:
   var other:int=obs/4;var dir:int=obs%4;var n:Dictionary=samples[other]
   for k in 2:
    var corner:int=EDGE[dir][k];var adjacent:int=OPPOSITE[dir][k]
    if n.labels[adjacent]==s.labels[corner] and s.colors[corner].distance_to(n.colors[adjacent])<0.13:
     proof[corner]+=native._observed[aid][obs]
  if proof.has(0):continue
  var pattern:String=primary._pattern(s.labels)
  if not result.has(pattern):result[pattern]=[]
  for tile:int in art.tiles:
   result[pattern].append({"area":area,"tile":tile,"offset":int(d.source.tiles)+4*tile,"source_sha256":d.source.source_sha256,"word":art.word,"labels":s.labels.duplicate(),"quality":s.quality,"proof":proof.duplicate(),"edges":art.edges,"strips":art.edge_strips,"occ":art.occurrences,"flat_open":art.flat_open,"flat_solid":art.flat_solid,"relief_open":art.relief_open,"relief_solid":art.relief_solid,"slope_profiles":art.slope_profiles})
 return result

func for_ref(primary,row:Dictionary,family:int)->Dictionary:
 if not possible(primary) or not int(row.area) in AREAS or int(row.area)==int(primary.source.area):return {}
 var area:int=row.area;var d:=donor(primary,area)
 if d.is_empty() or row.source_sha256!=d.source.source_sha256:return {}
 var m:=family_matches(primary,area)
 if not m.has(family):return {}
 var cache_key:="%d:%d:%d"%[area,row.offset,family]
 if resolved_refs.has(cache_key):return resolved_refs[cache_key]
 var ranked:Array=[]
 for another:int in m:
  if another==family:continue
  var ids:Array=[family,another];ids.sort()
  var atlas:=candidates(primary,area,ids)
  for group in atlas.values():
   for entry in group:
    if int(entry.offset)==int(row.offset):ranked.append(entry)
 ranked.sort_custom(func(a,b):return a.quality<b.quality)
 var found:Dictionary=ranked[0] if not ranked.is_empty() else {}
 # Multiple exact material interiors can share a donor. Choose the closest
 # genuinely supported corner interpretation; do not guess a near tie.
 for other in ranked:
  if other.labels!=found.labels and float(other.quality)-float(found.quality)<0.008:found={};break
 resolved_refs[cache_key]=found
 return found

func pick(primary,labels:Array,p:Vector2i,selected:Dictionary,external:Dictionary,family:int)->Dictionary:
 if not possible(primary):return {}
 var ids:Array=[]
 for k in labels:
  if not ids.has(k):ids.append(k)
 if ids.size()!=2:return {}
 ids.sort()
 var best:Dictionary={};var cost:=INF
 # 61 shares the exact grass and dirt interiors and has native inner corners.
 # Other corpus matches are still evaluated by their actual oriented edges.
 for area in AREAS:
  if area==int(primary.source.area) or area==int(primary._target.area):continue
  var atlas:=candidates(primary,area,ids)
  for entry in atlas.get(primary._pattern(labels),[]):
   if not primary._paint_context_allowed(p,entry):continue
   # The source identity must decode unambiguously for both brush directions
   # after save/reopen; do not select an ambiguous competing material family.
   var decoded_a:=for_ref(primary,entry,ids[0]);var decoded_b:=for_ref(primary,entry,ids[1])
   if decoded_a.is_empty() or decoded_b.is_empty() or decoded_a.labels!=labels or decoded_b.labels!=labels:continue
   var score:float=float(entry.quality)-0.014*log(float(entry.occ)+1.0)
   for d in 4:
    var q:Vector2i=p+DIRS[d]
    if not primary._interior(q) or not primary._same_edge(primary._target_bytes,primary._target_size.x,p,q,d):continue
    var strips:Array=[]
    if external.has(q):strips=external[q].strips
    else:
     var aid:int=primary.tile_art.get(selected.get(q,primary._existing_tile(q)),-1)
     if aid>=0:strips=primary.arts[aid].edge_strips
     elif primary._existing_external.has(q):
      var old:=for_ref(primary,primary._existing_external[q],family)
      if not old.is_empty():strips=old.strips
    if strips.is_empty():continue
    for k in 4:score+=0.35*entry.strips[d][k].distance_to(strips[(d+2)%4][k])
   if score<cost:cost=score;best=entry
 return best

func texture(primary,entry:Dictionary)->Texture2D:
 var d:=donor(primary,int(entry.area))
 return d.decoder.swatch(int(entry.tile)) if not d.is_empty() else null
