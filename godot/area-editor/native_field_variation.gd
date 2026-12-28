extends RefCounted
## Repeatable native meadow variation. The source witness must be flat,
## open, surrounded by its own material, and away from scene geometry.
## Use only exact resident native pixel art, never shade or relief inference.
const C:=preload("res://area_codec.gd")
const R:=preload("res://scene_records.gd")
const D:=preload("res://native_ground_detail.gd")
const CATALOG:="res://native-field-variation-catalog.json"
static var catalog:Dictionary={}
var styles:Dictionary={}
var hashes:Dictionary={}

func _pixel(g,row:Dictionary)->String:
 var word:int=row.word
 if not hashes.has(word):
  var tex:Texture2D=g.decoder.swatch(int(row.tile))
  hashes[word]=C.sha256(tex.get_image().get_data()) if tex!=null else ""
 return hashes[word]

func learn(g,family:int)->Dictionary:
 if styles.has(family):return styles[family]
 var style:=_learn(g,family)
 styles[family]=style
 return style

func _learn(g,family:int)->Dictionary:
 if catalog.is_empty():
  var v:Variant=JSON.parse_string(FileAccess.get_file_as_string(CATALOG))
  if v is Dictionary:catalog=v
 var receipt:Dictionary={}
 for row:Dictionary in catalog.get("areas",[]):
  if int(row.area)==int(g.source.area) and row.sha==g.source.source_sha256 and int(row.family)==family:receipt=row;break
 if receipt.is_empty() or not g.arrangement.enabled(g) or not g.native_detail.learn(g,family).is_empty():return {}
 var source:Dictionary=g.source;var evidence=g
 if int(receipt.evidence_area)!=int(source.area):
  var donor:Dictionary=g.arrangement.donor(g,int(receipt.evidence_area))
  if donor.is_empty() or donor.source.source_sha256!=receipt.evidence_sha:return {}
  source=donor.source;evidence=donor.model
 elif source.source_sha256!=receipt.evidence_sha:return {}
 var pure:=[family,family,family,family]
 var atlas:Dictionary=evidence.arrangement._base_atlas(evidence,int(source.area))
 var local_atlas:Dictionary=g.arrangement._base_atlas(g,int(g.source.area))
 var available:Dictionary={}
 for r:Dictionary in local_atlas.get("patterns",{}).get(g._pattern(pure),[]):
  var tile:int=r.tile
  if int(r.flat_open)<1 or g.decoder.has_cycle(int(r.word)) or not (int(g.known.get(tile,0))&1):continue
  var pixel:=_pixel(g,r)
  if pixel.is_empty():continue
  if not available.has(pixel) or tile<int(available[pixel].tile):available[pixel]=r
 var scene_near:Dictionary={}
 for r:Dictionary in R.scan(source).records:
  var p:=Vector2i(int(r.x),int(r.y))
  for dy in range(-3,4):
   for dx in range(-3,4):
    if dx*dx+dy*dy<=9:scene_near[p+Vector2i(dx,dy)]=true
 var cells:Dictionary={};var data:Dictionary={};var evidence_pixels:Dictionary={}
 for y in range(1,int(source.height)-1):
  for x in range(1,int(source.width)-1):
   var c:=C.cell(source,x,y)
   if c.code!=0 or c.corners.min()!=c.corners.max():continue
   var r:Dictionary=atlas.get("offsets",{}).get(int(source.tiles)+4*int(c.tile),{})
   if r.is_empty() or r.labels!=pure or evidence.decoder.has_cycle(int(r.word)):continue
   var word:int=r.word
   if not evidence_pixels.has(word):
    var t:Texture2D=evidence.decoder.swatch(int(r.tile))
    evidence_pixels[word]=C.sha256(t.get_image().get_data()) if t!=null else ""
   var pixel:String=evidence_pixels[word]
   if pixel.is_empty():continue
   cells[Vector2i(x,y)]={"pixel":pixel,"z":c.corners[0]}
   data[pixel]=r
 var cardinal:Dictionary={};var interior:Dictionary={};var witnessed:Dictionary={}
 for p:Vector2i in cells:
  var center:Dictionary=cells[p];var card:=true;var ring:=true
  for dy in range(-1,2):
   for dx in range(-1,2):
    if dx==0 and dy==0:continue
    var q:=p+Vector2i(dx,dy)
    if not cells.has(q) or cells[q].z!=center.z:
     ring=false
     if dx==0 or dy==0:card=false
  var pixel:String=center.pixel
  if card:cardinal[pixel]=int(cardinal.get(pixel,0))+1
  if ring and not scene_near.has(p):
   interior[pixel]=int(interior.get(pixel,0))+1
   if not witnessed.has(pixel):witnessed[pixel]=[]
   witnessed[pixel].append([p.x,p.y])
 var large:=interior.keys()
 large.sort_custom(func(a,b):return interior[a]>interior[b] or (interior[a]==interior[b] and a<b))
 if large.size()<2:return {}
 var base_pixel:String=large[0]
 if not available.has(base_pixel):return {}
 var base:Dictionary=available[base_pixel];var base_art:Dictionary=g.arts[base.art]
 var rows:Array=[];var total:=0;var all_count:=0
 for n:int in interior.values():all_count+=n
 for pixel:String in large.slice(1):
  if int(cardinal.get(pixel,0))<2 or not available.has(pixel):continue
  var r:Dictionary=available[pixel];var art:Dictionary=g.arts[r.art]
  if (int(r.word)&C.Paint.ORDER_MASK)!=(int(base.word)&C.Paint.ORDER_MASK) or art.mean.distance_to(base_art.mean)>0.065 or absf(g._luma(art.mean)-g._luma(base_art.mean))>0.04 or absf(art.roughness-base_art.roughness)>0.06 or art.shadow_fraction>0.02 or art.deep_shadow_fraction>0.07:continue
  var max_gap:=0.0
  for d in 4:
   var gap:=_gap(r,base,d)
   max_gap=maxf(max_gap,gap)
  if max_gap>0.08:continue
  var count:int=interior[pixel]
  rows.append({"tile":int(r.tile),"art":int(r.art),"pixel":pixel,"count":count,"cardinal":int(cardinal[pixel]),"witnesses":witnessed[pixel],"source_tile":int(data[pixel].tile)})
  total+=count
 if rows.is_empty():return {}
 return {"family":family,"base":int(base.tile),"base_pixel":base_pixel,"rows":rows,"count":total,"all_count":all_count,"density":float(total)/float(all_count),"evidence_area":int(source.area),"evidence_sha":source.source_sha256}

func _gap(a:Dictionary,b:Dictionary,d:int)->float:
 var sum:=0.0
 for k in 4:sum+=a.strips[d][k].distance_to(b.strips[(d+2)%4][k])/4.0
 return sum

func _row(g,p:Vector2i,local:Dictionary,external:Dictionary,transformed:Dictionary)->Dictionary:
 if external.has(p) or transformed.has(p) or (not local.has(p) and (g._existing_external.has(p) or g._existing_transformed.has(p))):return {}
 return g.arrangement.local(g,int(local.get(p,g._existing_tile(p))))

func _plain(g,p:Vector2i,style:Dictionary,local:Dictionary,external:Dictionary,transformed:Dictionary)->bool:
 if not g._flat_open_surface(p) or (g._target_tile(p)<=0 and not local.has(p)):return false
 if g._target_tile(p)>0 and int(g._target_bytes[g._target_code+p.y*g._target_size.x+p.x])!=0:return false
 var row:=_row(g,p,local,external,transformed)
 return not row.is_empty() and row.labels==[style.family,style.family,style.family,style.family]

func _ring(g,p:Vector2i,style:Dictionary,local:Dictionary,external:Dictionary,transformed:Dictionary,desired:Dictionary={})->bool:
 if not _plain(g,p,style,local,external,transformed):return false
 var z:int=g._height(g._target_bytes,g._target_size.x,p,0)
 var pure:=[style.family,style.family,style.family,style.family]
 if desired.has(p) and desired[p]!=pure:return false
 for dy in range(-1,2):
  for dx in range(-1,2):
   if dx==0 and dy==0:continue
   var q:=p+Vector2i(dx,dy)
   if desired.has(q) and desired[q]!=pure:return false
   if not _plain(g,q,style,local,external,transformed) or g._height(g._target_bytes,g._target_size.x,q,0)!=z:return false
 return true

func _site(p:Vector2i,style:Dictionary,area:int)->bool:
 # Sparse irregular local minima avoid adjacent repeating accents. The
 # eligibility threshold follows the actual native interior frequency.
 var salt:int=area*997+int(style.family)*127+713
 var density:float=minf(float(style.density),0.11)
 var threshold:=1.0-pow(maxf(0.001,1.0-9.0*density),1.0/9.0)
 var value:=D._random(p,salt)
 if value>=threshold:return false
 for dy in range(-1,2):
  for dx in range(-1,2):
   if dx==0 and dy==0:continue
   if D._random(p+Vector2i(dx,dy),salt)<=value:return false
 return true

func _tile(p:Vector2i,style:Dictionary,area:int)->int:
 var ticket:=int(D._random(p,area*997+int(style.family)*127+1747)*int(style.count))
 for row:Dictionary in style.rows:
  if ticket<int(row.count):return int(row.tile)
  ticket-=int(row.count)
 return int(style.rows.back().tile)

func reconcile(g,patch:Dictionary,local:Dictionary,preview:Dictionary,external:Dictionary,desired:Dictionary)->Dictionary:
 var restored:Dictionary={}
 var touched:Dictionary={}
 for p:Vector2i in patch.keys():
  for dy in range(-1,2):
   for dx in range(-1,2):touched[p+Vector2i(dx,dy)]=true
 for p:Vector2i in touched:
  if not g._flat_open_surface(p) or external.has(p):continue
  var r:=_row(g,p,local,external,{})
  if r.is_empty() or not r.labels.all(func(f):return f==r.labels[0]):continue
  var family:int=r.labels[0];var style:=learn(g,family)
  if style.is_empty() or not style.rows.any(func(v):return v.pixel==_pixel(g,r)):continue
  if _ring(g,p,style,local,external,{},desired):continue
  if desired.has(p) and desired[p]!=[family,family,family,family]:continue
  var tile:int=style.base
  if not g._compatible(p,tile) or not g._paint_context_allowed(p,g.arts[g.tile_art[tile]]):continue
  patch[p]=tile;local[p]=tile;preview[p]=g._recipient_anchor(tile);restored[p]=tile
 return restored

func apply(g,core:Dictionary,desired:Dictionary,patch:Dictionary,local:Dictionary,preview:Dictionary,external:Dictionary,transformed:Dictionary,family:int)->Dictionary:
 var style:=learn(g,family)
 var applied:Dictionary={}
 if style.is_empty():return applied
 var candidates:Dictionary={}
 for p:Vector2i in core:
  candidates[p]=true
  if local.has(p):
   for dy in range(-1,2):
    for dx in range(-1,2):candidates[p+Vector2i(dx,dy)]=true
 var keys:=candidates.keys()
 keys.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
 for p:Vector2i in keys:
  if not _site(p,style,int(g.source.area)) or not _ring(g,p,style,local,external,transformed,desired):continue
  if desired.has(p) and desired[p]!=[family,family,family,family]:continue
  var former:=_row(g,p,local,external,transformed)
  if _pixel(g,former)!=style.base_pixel:continue
  var tile:=_tile(p,style,int(g.source.area))
  var r:Dictionary=g.arrangement.local(g,tile)
  if r.is_empty() or not g._compatible(p,tile) or not g._paint_context_allowed(p,g.arts[g.tile_art[tile]]):continue
  var fit:=true
  for d in 4:
   var n:=_row(g,p+g.DIRS[d],local,external,transformed)
   if n.is_empty() or _gap(r,n,d)>0.08:fit=false;break
  if not fit:continue
  var anchor:int=g._recipient_anchor(tile)
  if anchor<1:continue
  patch[p]=tile;local[p]=tile;preview[p]=anchor;applied[p]=tile
 return applied
