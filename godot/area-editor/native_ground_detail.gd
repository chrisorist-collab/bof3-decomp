extends RefCounted
## Sparse native surface details. A detail must have repeated original
## flat-open placements with all eight surrounding cells belonging to the
## identical dominant native floor art, not merely a similar palette color.
## This excludes pieces of larger decorations, relief and shadow motifs.
const C:=preload("res://area_codec.gd")
const DIRS:=[Vector2i.UP,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.LEFT]
var cache:Dictionary={}

func learn(g,family:int)->Dictionary:
 if cache.has(family):return cache[family]
 var style:=_learn(g,family)
 cache[family]=style
 return style

func _learn(g,family:int)->Dictionary:
 if family<0 or family>=g.materials.size() or g.materials[family].get("isolated_relief",false):return {}
 var seed_count:int=g.materials[family].seeds.size()
 if seed_count<2:return {}
 var source:Dictionary=g.source
 var pos:Dictionary={};var counts:Dictionary={}
 for y in range(1,int(source.height)-1):
  for x in range(1,int(source.width)-1):
   var c:=C.cell(source,x,y)
   if c.code!=0 or c.corners.min()!=c.corners.max():continue
   var aid:int=g.tile_art.get(c.tile,-1)
   if aid<0:continue
   var art:Dictionary=g.arts[aid]
   if int(art.seed)!=family or art.floor<1 or art.labels!=[family,family,family,family] or g.decoder.has_cycle(int(art.word)):continue
   pos[Vector2i(x,y)]={"aid":aid,"z":c.corners[0]}
   counts[aid]=int(counts.get(aid,0))+1
 if counts.size()<2:return {}
 var ids:=counts.keys()
 ids.sort_custom(func(x,y):return counts[x]>counts[y] or (counts[x]==counts[y] and x<y))
 var primary:int=ids[0];var base:Dictionary=g.arts[primary]
 var base_img:Image=g.decoder.swatch(int(base.floor)).get_image()
 var standalone:Dictionary={};var interior_count:=0
 for p:Vector2i in pos:
  var r:Dictionary=pos[p];var ok:=true;var exact:=true
  for dy in range(-1,2):
   for dx in range(-1,2):
    if dx==0 and dy==0:continue
    var q:=p+Vector2i(dx,dy)
    if not pos.has(q) or pos[q].z!=r.z:ok=false;break
    if pos[q].aid!=primary:exact=false
   if not ok:break
  if not ok:continue
  interior_count+=1
  if not exact or r.aid==primary:continue
  if not standalone.has(r.aid):standalone[r.aid]=[]
  standalone[r.aid].append(p)
 if interior_count<10:return {}
 var details:Array=[];var total:=0
 for aid:int in standalone:
  var witnesses:Array=standalone[aid]
  if witnesses.size()<3:continue
  var art:Dictionary=g.arts[aid]
  if (int(art.word)&C.Paint.ORDER_MASK)!=(int(base.word)&C.Paint.ORDER_MASK):continue
  if art.mean.distance_to(base.mean)>0.065 or absf(g._luma(art.mean)-g._luma(base.mean))>0.04 or art.shadow_fraction>0.02 or art.deep_shadow_fraction>0.07 or absf(art.roughness-base.roughness)>0.06:continue
  var img:Image=g.decoder.swatch(int(art.floor)).get_image()
  if img.get_data()==base_img.get_data():continue
  var worst:=0.0
  for d in 4:
   var gap:=0.0
   for k in 4:gap+=art.edge_strips[d][k].distance_to(base.edge_strips[(d+2)%4][k])/4.0
   worst=maxf(worst,gap)
  if worst>0.08:continue
  details.append({"art":aid,"tile":int(art.floor),"count":witnesses.size(),"edge_gap":worst,"witnesses":witnesses})
  total+=witnesses.size()
 if details.is_empty():return {}
 details.sort_custom(func(x,y):return x.tile<y.tile)
 return {"source_sha256":source.source_sha256,"area":int(source.area),"family":family,"primary":primary,"base":int(base.floor),"details":details,"interior_count":interior_count,"standalone_count":total,"density":float(total)/float(interior_count)}

static func _random(p:Vector2i,salt:int)->float:
 var v:int=(p.x*73856093)^(p.y*19349663)^(salt*83492791)
 v=((v^(v>>16))*0x45d9f3b)&0xffffffff
 v=((v^(v>>16))*0x45d9f3b)&0xffffffff
 v=(v^(v>>16))&0xffffffff
 return float(v)/4294967296.0

static func _site(p:Vector2i,style:Dictionary)->bool:
 # Local minima produce stable irregular spacing, with no adjacent details.
 # Match the observed sparse native frequency (up to the spacing capacity).
 var salt:int=style.area*997+style.family*127+17
 var threshold:=1.0-pow(maxf(0.001,1.0-9.0*minf(float(style.density),0.11)),1.0/9.0)
 var v:=_random(p,salt)
 if v>=threshold:return false
 for dy in range(-1,2):
  for dx in range(-1,2):
   if dx==0 and dy==0:continue
   if _random(p+Vector2i(dx,dy),salt)<=v:return false
 return true

static func _chosen(p:Vector2i,style:Dictionary)->int:
 var ticket:=int(_random(p,int(style.area)*997+int(style.family)*127+1009)*int(style.standalone_count))
 for r:Dictionary in style.details:
  if ticket<int(r.count):return int(r.tile)
  ticket-=int(r.count)
 return int(style.details.back().tile)

static func _final_art(g,p:Vector2i,local_patch:Dictionary,external:Dictionary)->int:
 if external.has(p):return -1
 var tile:int=local_patch.get(p,g._existing_tile(p))
 return int(g.tile_art.get(tile,-1))

static func _plain(g,p:Vector2i,local_patch:Dictionary,external:Dictionary,style:Dictionary)->bool:
 if not g._interior(p) or g._target_sloped(p):return false
 if g._target_tile(p)>0 and int(g._target_bytes[g._target_code+p.y*g._target_size.x+p.x])!=0:return false
 return _final_art(g,p,local_patch,external)==int(style.primary)

static func _ring(g,p:Vector2i,style:Dictionary,local_patch:Dictionary,external:Dictionary)->bool:
 if not g._interior(p) or g._target_sloped(p):return false
 var z:int=g._height(g._target_bytes,g._target_size.x,p,0)
 for dy in range(-1,2):
  for dx in range(-1,2):
   if dx==0 and dy==0:continue
   var q:=p+Vector2i(dx,dy)
   if not _plain(g,q,local_patch,external,style) or int(g._height(g._target_bytes,g._target_size.x,q,0))!=z:return false
 return true

func reconcile(g,patch:Dictionary,local_patch:Dictionary,preview:Dictionary,external:Dictionary)->Dictionary:
 # A newly created path or material boundary must not leave a previously
 # generated isolated tuft/crack beside the wrong ground. Restore its
 # dominant native base where the original eight-cell context is lost.
 var touched:Dictionary={}
 for p:Vector2i in patch:
  for dy in range(-1,2):
   for dx in range(-1,2):touched[p+Vector2i(dx,dy)]=true
 var restored:Dictionary={}
 for p:Vector2i in touched:
  if not g._interior(p) or g._target_sloped(p) or external.has(p):continue
  var aid:=_final_art(g,p,local_patch,external)
  if aid<0:continue
  var family:int=g.arts[aid].seed
  if family<0 or family>=g.materials.size():continue
  var old_style:=learn(g,family)
  if old_style.is_empty() or not old_style.details.any(func(row):return int(row.art)==aid) or _ring(g,p,old_style,local_patch,external):continue
  var tile:int=old_style.base
  if not g._compatible(p,tile) or not g._paint_context_allowed(p,g.arts[g.tile_art[tile]]):continue
  var anchor:int=g._recipient_anchor(tile)
  if anchor<1:continue
  patch[p]=tile;local_patch[p]=tile;preview[p]=anchor;restored[p]=tile
 return restored

func apply(g,style:Dictionary,core:Dictionary,desired:Dictionary,patch:Dictionary,local_patch:Dictionary,preview:Dictionary,external:Dictionary)->Dictionary:
 if style.is_empty():return {}
 var candidates:Dictionary={}
 for p:Vector2i in core:
  candidates[p]=true
  # On a split stroke, the previously painted boundary becomes eligible
  # once the neighboring new ground is painted; it follows the same hash.
  if local_patch.has(p):
   for dy in range(-1,2):
    for dx in range(-1,2):candidates[p+Vector2i(dx,dy)]=true
 var applied:Dictionary={}
 var keys:=candidates.keys();keys.sort_custom(func(x,y):return x.y<y.y or (x.y==y.y and x.x<y.x))
 for p:Vector2i in keys:
  if not _site(p,style) or not _plain(g,p,local_patch,external,style):continue
  if desired.has(p) and desired[p]!=[style.family,style.family,style.family,style.family]:continue
  var z:int=g._height(g._target_bytes,g._target_size.x,p,0)
  var eligible:=true
  for dy in range(-1,2):
   for dx in range(-1,2):
    if dx==0 and dy==0:continue
    var q:=p+Vector2i(dx,dy)
    if not _plain(g,q,local_patch,external,style) or int(g._height(g._target_bytes,g._target_size.x,q,0))!=z:eligible=false;break
   if not eligible:break
  if not eligible:continue
  var tile:=_chosen(p,style)
  if not g._compatible(p,tile) or not g._paint_context_allowed(p,g.arts[g.tile_art[tile]]):continue
  var anchor:int=g._recipient_anchor(tile)
  if anchor<1:continue
  patch[p]=tile;local_patch[p]=tile;preview[p]=anchor
  applied[p]=tile
 return applied
