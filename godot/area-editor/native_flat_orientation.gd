extends RefCounted
## Source-grounded, absent flat-floor UV orientations. Only graph-proven
## mixed material art with original flat/open use and native flat neighbor
## evidence is admitted. No derived artwork enters the native catalog.
const C:=preload("res://area_codec.gd")
const O:=preload("res://native_relief_orientation.gd")
var ready:=false
var patterns:Dictionary={}
var variation_patterns:Dictionary={}
var variations_ready:=false
var by_ref:Dictionary={}
var native_witnesses:Dictionary={}
var cross=preload("res://native_cross_flat_orientation.gd").new()

func _flat_source(g,p:Vector2i)->bool:
 var w:int=g.source.width
 if p.x<1 or p.y<1 or p.x>=w-1 or p.y>=int(g.source.height)-1:return false
 var bytes:PackedByteArray=g.source.bundle
 if bytes[int(g.source.code)+p.y*w+p.x]!=0 or g._native_tile(bytes,w,p)<=0:return false
 var z:int=g._height(bytes,w,p,0)
 for k in range(1,4):
  if g._height(bytes,w,p,k)!=z:return false
 return true

func _native_rings(g,atlas:Dictionary)->Dictionary:
 var flat:Dictionary={};var bytes:PackedByteArray=g.source.bundle
 var w:int=g.source.width;var h:int=g.source.height
 for y in range(1,h-1):
  for x in range(1,w-1):
   var p:=Vector2i(x,y)
   if not _flat_source(g,p):continue
   var off:int=int(g.source.tiles)+4*g._native_tile(bytes,w,p)
   var row:Dictionary=atlas.offsets.get(off,{})
   if not row.is_empty() and not row.has("orientation_witness"):flat[p]=row
 var found:Dictionary={}
 for p:Vector2i in flat:
  var row:Dictionary=flat[p]
  if not row.mixed or row.proof.has(0):continue
  var coverage:=0;var edges:=0
  for d in 4:
   var q:Vector2i=p+g.DIRS[d]
   if not flat.has(q) or not g._same_edge(bytes,w,p,q,d):continue
   var other:Dictionary=flat[q]
   var match_edge:=true;var gap:=0.0
   for k in 2:
    if row.labels[g.EDGE_CORNERS[d][k]]!=other.labels[g.OPPOSITE_CORNERS[d][k]]:match_edge=false;break
   if not match_edge:continue
   for k in 4:gap+=row.strips[d][k].distance_to(other.strips[(d+2)%4][k])/4.0
   if gap>0.12:continue
   for corner:int in g.EDGE_CORNERS[d]:coverage|=1<<corner
   edges+=1
  if coverage!=15 or edges<2:continue
  if not found.has(int(row.art)):found[int(row.art)]={"count":0,"witness":[p.x,p.y],"edges":edges}
  found[int(row.art)].count+=1
 return found

func learn(g)->void:
 if ready:return
 ready=true
 var atlas:Dictionary=g.arrangement._base_atlas(g,int(g.source.area))
 if atlas.is_empty():return
 native_witnesses=_native_rings(g,atlas)
 var seen:Dictionary={};var ambiguous:Dictionary={};var derived:Dictionary={}
 for rows in atlas.patterns.values():
  for row:Dictionary in rows:
   var aid:int=row.art
   if seen.has(aid):continue
   seen[aid]=true
   if not row.mixed or row.has("orientation_witness") or row.proof.has(0) or row.flat_open<1 or not native_witnesses.has(aid):continue
   var distinct:Dictionary={}
   for f:int in row.labels:distinct[f]=true
   if distinct.size()<2 or g.arrangement.intentional_shade_pair(g,row.labels):continue
   if distinct.keys().any(func(f):return g.materials[f].get("isolated_relief",false) or int(g.materials[f].source_context.flat_open)<1):continue
   for p:Array in O.PERMS.slice(1):
    var labs:=O.perm(row.labels,p)
    var mask:String=g._pattern(labs)
    # Existing native flat shape is always preferable to an invented orientation.
    if atlas.patterns.get(mask,[]).any(func(r):return int(r.flat_open)>0 and not r.has("orientation_witness")):continue
    var v:Dictionary=g.relief_orientation._virtual_art(g,aid,p)
    if v.is_empty() or ambiguous.has(int(v.word)):continue
    if derived.has(int(v.word)) and derived[int(v.word)].labels!=labs:
     derived.erase(int(v.word));ambiguous[int(v.word)]=true;continue
    var r:Dictionary=v.duplicate(true)
    r.labels=labs;r.virtual_art.labels=labs;r.proof=O.perm(row.proof,p)
    r.source_labels=row.labels.duplicate();r.source_ring=native_witnesses[aid]
    r.rotation_perm=p.duplicate()
    r.area=int(g.source.area);r.offset=int(g.source.tiles)+4*int(r.tile);r.source_sha256=g.source.source_sha256
    derived[int(r.word)]=r
 for r:Dictionary in derived.values():
  var key:String=g._pattern(r.labels)
  if not patterns.has(key):patterns[key]=[]
  patterns[key].append(r)
  by_ref[Vector2i(int(r.offset),int(r.orientation))]=r

# Unlike missing-orientation recovery, these candidates preserve an already
# supported straight edge mask. Their source pixels and native neighbor ring
# are proven exactly as for a missing orientation; selection is optional.
func learn_variations(g)->void:
 if variations_ready:return
 variations_ready=true
 learn(g)
 var atlas:Dictionary=g.arrangement.atlas(g,int(g.source.area))
 var seen:Dictionary={}
 var by_word:Dictionary={};var ambiguous:Dictionary={}
 for rows in atlas.get("patterns",{}).values():
  for row:Dictionary in rows:
   var aid:int=row.art
   if seen.has(aid):continue
   seen[aid]=true
   if not row.mixed or row.flat_open<1 or row.proof.has(0):continue
   var l:Array=row.labels
   if not g.organic_edge.qualified(g,l):continue
   if not ((l[0]==l[1] and l[2]==l[3] and l[0]!=l[2]) or (l[0]==l[2] and l[1]==l[3] and l[0]!=l[1])):continue
   if g.arrangement.intentional_shade_pair(g,l) or l.any(func(f):return g.materials[f].get("isolated_relief",false) or g.contact_family.roles.has(f)):continue
   for p:Array in O.PERMS.slice(1):
    var labels:=O.perm(l,p);var key:String=g._pattern(labels)
    if not native_witnesses.has(aid) and (labels!=l or int(row.flat_open)<3):continue
    if not atlas.patterns.get(key,[]).any(func(r):return int(r.flat_open)>0):continue
    var v:Dictionary=g.relief_orientation._virtual_art(g,aid,p)
    if v.is_empty():
     # The valid UV may already exist among native wall/scene descriptors.
     # Do not deny an independently witnessed texture solely for that reason.
     var ori:int=g.decoder.floor_orientation(int(row.word),O.PERMS.find(p))
     if ori<0:continue
     var word:int=(int(row.word)&~0x70000)|(ori<<16)
     if not C.Borrow.validate(g.source,word,true):continue
     var source_tex:Texture2D=g.decoder.swatch(int(row.tile))
     var dest:Texture2D=g.decoder.floor_texture_word(word)
     if source_tex==null or dest==null or not O.pixels_equal(source_tex.get_image(),dest.get_image(),p):continue
     var virtual_art:Dictionary=g._sample_image(dest.get_image())
     if virtual_art.is_empty():continue
     v={"tile":int(row.tile),"art":aid,"word":word,"orientation":ori,"virtual_art":virtual_art}
    if ambiguous.has(int(v.word)):continue
    if by_word.has(int(v.word)) and by_word[int(v.word)].labels!=labels:
     by_word.erase(int(v.word));ambiguous[int(v.word)]=true;continue
    var r:Dictionary=v.duplicate(true)
    r.labels=labels;r.virtual_art.labels=labels;r.proof=O.perm(row.proof,p)
    r.source_labels=l.duplicate();r.source_ring=native_witnesses.get(aid,{"count":int(row.flat_open),"same_mask_flat_witness":true})
    r.rotation_perm=p.duplicate();r.area=int(g.source.area);r.offset=int(g.source.tiles)+4*int(r.tile);r.source_sha256=g.source.source_sha256
    by_word[int(r.word)]=r
 for r:Dictionary in by_word.values():
  var key:String=g._pattern(r.labels)
  if not variation_patterns.has(key):variation_patterns[key]=[]
  variation_patterns[key].append(r)
  by_ref[Vector2i(int(r.offset),int(r.orientation))]=r

func for_ref(g,row:Dictionary)->Dictionary:
 if row.has("blend"):return {}
 # Joined art belongs to its source palette. It must never be reinterpreted
 # as a cross-AREA single-descriptor UV reference during a palette change.
 if row.has("join"):return g.corner_recipe_solver.for_ref(g,row)
 if int(row.get("area",-1))!=int(g.source.area):
  return cross.for_ref(g,self,row) if g.flat_cross_virtual else {}
 if row.get("source_sha256","")!=g.source.source_sha256:return {}
 learn(g)
 var r:Dictionary=by_ref.get(Vector2i(int(row.offset),int(row.orientation)),{})
 if r.is_empty():
  learn_variations(g)
  r=by_ref.get(Vector2i(int(row.offset),int(row.orientation)),{})
 return g.corner_recipe_solver.for_ref(g,row) if r.is_empty() else r

func _local(g,tile:int)->Dictionary:
 var atlas:Dictionary=g.arrangement._base_atlas(g,int(g.source.area))
 var found:Dictionary=atlas.get("offsets",{}).get(int(g.source.tiles)+4*tile,{})
 if not found.is_empty() and int(found.flat_open)>0:return found
 var aid:int=g.tile_art.get(tile,-1)
 if aid<0:return {}
 var art:Dictionary=g.arts[aid]
 if art.flat_open<1 or art.labels.size()!=4 or art.labels.has(-1) or not art.labels.all(func(v):return v==art.labels[0]):return {}
 return {"labels":art.labels,"strips":art.edge_strips,"flat_open":art.flat_open}

func _neighbor(g,p:Vector2i,local_patch:Dictionary,external:Dictionary,transformed:Dictionary,family:int)->Dictionary:
 if transformed.has(p):return {"labels":transformed[p].labels,"strips":transformed[p].virtual_art.edge_strips}
 if external.has(p):return external[p]
 if local_patch.has(p):return _local(g,int(local_patch[p]))
 if g._existing_transformed.has(p):
  var r:=for_ref(g,g._existing_transformed[p])
  return {} if r.is_empty() else {"labels":r.labels,"strips":r.virtual_art.edge_strips}
 if g._existing_external.has(p):
  var r:Dictionary=g.arrangement.for_ref(g,g._existing_external[p])
  if r.is_empty():r=g.arrangement.cross_existing(g,p)
  if r.is_empty():r=g.companions.for_ref(g,g._existing_external[p],family)
  return r
 return _local(g,g._existing_tile(p))

## The rotated art must agree with all known touching corner labels and edge
## strips, with all four corners witnessed by the actual resolved target ring.
## Never force a missing tile simply because its abstract mask is available.
func fit(g,row:Dictionary,p:Vector2i,local_patch:Dictionary,external:Dictionary,transforms:Dictionary,missing:Dictionary,family:int)->float:
 if not g._flat_open_surface(p) or g._target_tile(p)<=0:return INF
 var covered:=0;var cost:=0.0
 for d in 4:
  var q:Vector2i=p+g.DIRS[d]
  if not g._interior(q) or not g._flat_open_surface(q) or not g._same_edge(g._target_bytes,g._target_size.x,p,q,d):continue
  if missing.has(q) and not transforms.has(q):
   # Missing is not evidence that an occupied neighbor disappeared.
   # Unknown art must reject a derived corner just as it would on the
   # first stroke, even when the next brush now marks it unresolved.
   if g._target_tile(q)>0 and _neighbor(g,q,local_patch,external,transforms,family).is_empty():return INF
   continue
  if g._target_tile(q)<=0 and not local_patch.has(q) and not external.has(q):continue
  var other:=_neighbor(g,q,local_patch,external,transforms,family)
  if other.is_empty() or not other.has_all(["labels","strips"]) or other.labels.size()!=4:return INF
  for k in 2:
   if row.labels[g.EDGE_CORNERS[d][k]]!=other.labels[g.OPPOSITE_CORNERS[d][k]]:return INF
  var gap:=0.0
  for k in 4:gap+=row.virtual_art.edge_strips[d][k].distance_to(other.strips[(d+2)%4][k])/4.0
  if gap>0.12:return INF
  cost+=gap
  for k:int in g.EDGE_CORNERS[d]:covered|=1<<k
 if covered!=15:return INF
 return cost-0.001*log(1.0+float(row.source_ring.count))

func resolve(g,desired:Dictionary,missing:Dictionary,local_patch:Dictionary,external:Dictionary,patch:Dictionary,preview:Dictionary,family:int)->Dictionary:
 var result:Dictionary={}
 if missing.is_empty():return result
 learn(g)
 if patterns.is_empty() and not g.flat_cross_virtual:return result
 for sweep in 4:
  var changed:=0
  var positions:=missing.keys()
  positions.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
  for p:Vector2i in positions:
   var key:String=g._pattern(desired[p]);var best:Dictionary={};var score:=INF
   for row:Dictionary in patterns.get(key,[]):
    if not g._compatible(p,int(row.tile)):continue
    var anchor:int=g._recipient_anchor_word(int(row.word))
    if anchor<1:continue
    var cost:=fit(g,row,p,local_patch,external,result,missing,family)
    if cost<score:score=cost;best=row
   if best.is_empty():continue
   result[p]=best;patch[p]=int(best.tile);preview[p]=g._recipient_anchor_word(int(best.word));missing.erase(p);changed+=1
  if changed==0:break
 # Cross-area derivatives never replace a local, original or previously
 # resolved choice. A second bounded pass sees the final local selections.
 if g.flat_cross_virtual:
  for sweep in 4:
   var changed:=0
   var positions:=missing.keys()
   positions.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
   for p:Vector2i in positions:
    var key:String=g._pattern(desired[p]);var best:Dictionary={};var score:=INF
    for row:Dictionary in cross.rows(g,self,key):
     if int(row.area)==int(g._target.area) or g._recipient_anchor_word(int(row.word))<1:continue
     if not g.arrangement.pair_eligible(g,p,row.labels):continue
     var cost:=fit(g,row,p,local_patch,external,result,missing,family)
     if cost<score:score=cost;best=row
    if best.is_empty():continue
    result[p]=best;patch[p]=int(best.tile);preview[p]=g._recipient_anchor_word(int(best.word));missing.erase(p);changed+=1
   if changed==0:break
 return result
