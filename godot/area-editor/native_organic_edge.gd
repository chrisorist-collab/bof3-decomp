extends RefCounted
## Natural texture variation on source-qualified continuous flat boundaries.
## Retain all authored corner labels; do not widen or erode a user's path.
const C:=preload("res://area_codec.gd")
const CATALOG:="res://native-organic-edge-catalog.json"
static var catalog:Dictionary={}
var pixel_ids:Dictionary={}

func qualified(g,labels:Array)->bool:
 if catalog.is_empty():
  var data:Variant=JSON.parse_string(FileAccess.get_file_as_string(CATALOG))
  if data is Dictionary:catalog=data
 var ids:Array=[]
 for f:int in labels:
  if not ids.has(f):ids.append(f)
 ids.sort()
 if ids.size()!=2:return false
 for receipt:Dictionary in catalog.get("areas",[]):
  if int(receipt.area)==int(g.source.area) and receipt.sha==g.source.source_sha256:
   return receipt.pairs.any(func(pair):return pair.map(func(v):return int(v))==ids)
 return false

func pixel_id(g,word:int)->String:
 if not pixel_ids.has(word):
  var t:Texture2D=g.decoder.floor_texture_word(word)
  pixel_ids[word]=C.sha256(t.get_image().get_data()) if t!=null else ""
 return pixel_ids[word]

func _entry(g,p:Vector2i,local:Dictionary,transforms:Dictionary)->Dictionary:
 if transforms.has(p):return transforms[p]
 var tile:int=local.get(p,g._existing_tile(p))
 if tile<1:return {}
 var r:Dictionary=g.arrangement.local(g,tile)
 if r.is_empty():return {}
 return r

func _fit_entry(g,row:Dictionary)->Dictionary:
 if row.has("virtual_art"):return row
 var r:=row.duplicate()
 r.virtual_art={"edge_strips":row.strips}
 r.source_ring={"count":int(row.flat_open)}
 return r

func _random(p:Vector2i,word:int)->float:
 return float(posmod(hash(Vector3i(p.x,p.y,word)),1009))/1009.0

func apply(g,desired:Dictionary,patch:Dictionary,local:Dictionary,external:Dictionary,transforms:Dictionary,preview:Dictionary,missing:Dictionary,family:int)->Dictionary:
 var result:Dictionary={}
 var paths:=local.keys()
 paths.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
 var ready:=false
 for p:Vector2i in paths:
  if transforms.has(p) or external.has(p) or missing.has(p) or not desired.has(p) or not g._flat_open_surface(p):continue
  var labels:Array=desired[p]
  var along:=Vector2i.ZERO
  if labels[0]==labels[2] and labels[1]==labels[3] and labels[0]!=labels[1]:along=Vector2i.DOWN
  elif labels[0]==labels[1] and labels[2]==labels[3] and labels[0]!=labels[2]:along=Vector2i.RIGHT
  if along==Vector2i.ZERO or not qualified(g,labels):continue
  var original:=_entry(g,p,local,transforms)
  if original.is_empty() or original.labels!=labels or int(original.flat_open)<1:continue
  var base_pixel:=pixel_id(g,int(original.word))
  var repeats:=0
  for d in [-along,along]:
   var other:=_entry(g,p+d,local,transforms)
   if not other.is_empty() and other.labels==labels and pixel_id(g,int(other.word))==base_pixel:repeats+=1
  if repeats==0:continue
  if not ready:g.flat_orientation.learn_variations(g);ready=true
  var base_fit:float=g.flat_orientation.fit(g,_fit_entry(g,original),p,local,external,transforms,missing,family)
  if base_fit==INF:continue
  var key:String=g._pattern(labels)
  var choices:Array=g.arrangement.atlas(g,int(g.source.area)).patterns.get(key,[]).duplicate()
  choices.append_array(g.flat_orientation.variation_patterns.get(key,[]))
  var best:Dictionary={};var best_score:=INF;var tested:Dictionary={}
  for r:Dictionary in choices:
   if r.labels!=labels or (not r.has("virtual_art") and (int(r.flat_open)<1 or r.proof.has(0))) or not g._compatible(p,int(r.tile)):continue
   var pixel:=pixel_id(g,int(r.word))
   if pixel==base_pixel or pixel.is_empty() or tested.has(pixel):continue
   tested[pixel]=true
   var fit:float=g.flat_orientation.fit(g,_fit_entry(g,r),p,local,external,transforms,missing,family)
   # All seams must still pass the same native edge envelope; do not
   # trade a visibly broken transition for an alternate texture.
   if fit==INF or fit>base_fit+0.065:continue
   var duplicate_neighbor:=false
   for d in [-along,along]:
    var other:=_entry(g,p+d,local,transforms)
    if not other.is_empty() and pixel_id(g,int(other.word))==pixel:duplicate_neighbor=true
   if duplicate_neighbor:continue
   var score:float=fit+0.035*_random(p,int(r.word))
   if score<best_score:best_score=score;best=r
  if best.is_empty():continue
  if repeats==1 and _random(p,int(original.word))>0.48:continue
  if best.has("virtual_art"):
   transforms[p]=best;preview[p]=g._recipient_anchor_word(int(best.word))
  else:
   local[p]=int(best.tile);preview[p]=g._recipient_anchor(int(best.tile))
  patch[p]=int(best.tile)
  result[p]={"before":int(original.word),"after":int(best.word),"seam_before":base_fit,"seam_after":g.flat_orientation.fit(g,_fit_entry(g,best),p,local,external,transforms,missing,family)}
 return result
