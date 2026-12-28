extends RefCounted
## Original water style: repeatedly observed palette-cycling horizontal
## quads above native water-code terrain, with independently measured depth.
const R:=preload("res://scene_records.gd")
const T:=preload("res://native_tiles.gd")
const A:=preload("res://asset_inventory.gd")
const B:=preload("res://borrowed_material.gd")
static var cache:Dictionary={}

static func learn(donor:Dictionary)->Dictionary:
 if not donor.get("ok",false):return {"ok":false,"error":"Choose an original AREA with native animated water."}
 var hash_value:String=donor.source_sha256
 if cache.has(hash_value):return cache[hash_value]
 var t:=T.new(donor);var references:Dictionary={};var groups:Dictionary={}
 for ref in A.build(donor):
  if ref.category==3:references[int(ref.word)]=int(ref.offset)
 var w:int=donor.width;var h:int=donor.height;var b:PackedByteArray=donor.bundle
 for r in R.scan(donor).records:
  if r.op!=0:continue
  for q in R.quads(donor,r):
   var word:int=q.word
   if not references.has(word) or not B.validate(donor,word) or not t.has_cycle(word):continue
   var v:Array=q.vertices
   if v.size()!=4 or not v.all(func(p):return p.z==v[0].z) or v[0].z!=floorf(v[0].z):continue
   var lo:=Vector2(INF,INF);var hi:=Vector2(-INF,-INF)
   for p:Vector3 in v:lo=lo.min(Vector2(p.x,p.y));hi=hi.max(Vector2(p.x,p.y))
   if lo!=lo.floor() or hi!=hi.floor():continue
   var span:=Vector2i(hi-lo)
   if span.x<1 or span.y<1 or span.x>2 or span.y>2:continue
   var z:=int(v[0].z);var water_cells:Array[Vector2i]=[];var bed_rows:Array=[]
   for y in range(int(lo.y),int(hi.y)):
    for x in range(int(lo.x),int(hi.x)):
     if x<1 or y<1 or x>=w-1 or y>=h-1:continue
     var i:=y*w+x;var tile:=b.decode_u16(donor.grid+2*i)
     if tile==0 or b[donor.code+i]!=64:continue
     var corners:Array[int]=[]
     for k in 4:corners.append(b.decode_s8(48+4*i+k))
     if corners.max()>z:continue
     water_cells.append(Vector2i(x,y))
     if corners.max()==corners.min() and z-corners[0]>0:bed_rows.append(Vector2i(tile,z-corners[0]))
   if water_cells.size()!=span.x*span.y:continue
   var key:=str([t._palette_bounds(word),z])
   if not groups.has(key):groups[key]={"planes":{},"bed":{},"wet":{},"observations":0,"level":z}
   var g:Dictionary=groups[key];g.observations+=1
   if not g.planes.has(span):g.planes[span]={}
   g.planes[span][word]=int(g.planes[span].get(word,0))+1
   for p in water_cells:g.wet[p]=true
   for bed in bed_rows:g.bed[bed]=int(g.bed.get(bed,0))+1
 var best:Dictionary={}
 for g:Dictionary in groups.values():
  if g.observations>=4 and g.planes.has(Vector2i(2,2)) and not g.bed.is_empty() and (best.is_empty() or g.observations>best.observations):best=g
 if best.is_empty():return {"ok":false,"error":"No repeated native palette-cycling water planes above water-code beds in this AREA."}
 var bed:=Vector2i.ZERO;var count:=0
 for k:Vector2i in best.bed:
  if best.bed[k]>count:bed=k;count=best.bed[k]
 var banks:Dictionary={}
 for p:Vector2i in best.wet:
  for d:Vector2i in [Vector2i.LEFT,Vector2i.RIGHT,Vector2i.UP,Vector2i.DOWN]:
   var at:=p+d
   if at.x<1 or at.y<1 or at.x>=w-1 or at.y>=h-1 or best.wet.has(at):continue
   var i:=at.y*w+at.x
   if b[donor.code+i]!=16 or not b.decode_u16(donor.grid+2*i):continue
   var a:Array[int]=[]
   for k in 4:a.append(b.decode_s8(48+4*i+k))
   if a.min()!=best.level or a.max()<=best.level:continue
   var rise:int=a.max()-best.level
   if a.count(best.level)==2 and a.count(best.level+rise)==2:banks[rise]=int(banks.get(rise,0))+1
 var bank:=0;var bank_count:=0
 for rise:int in banks:
  if banks[rise]>bank_count:bank=rise;bank_count=banks[rise]
 if bank==0:return {"ok":false,"error":"Native water has no repeated matching exposed bank profile."}
 var spans:Dictionary={};var allowed:Dictionary={}
 for span:Vector2i in best.planes:
  var pool:Array=[]
  for word:int in best.planes[span]:
   # Edge masks in the native river have black cutout pixels.
   # Only full open-water swatches are reusable on arbitrary drawn edges.
   var texture:=t.texture_word(word,[],0)
   if texture==null:continue
   var image:=texture.get_image();var clean:=true
   for y in image.get_height():
    for x in image.get_width():
     var color:=image.get_pixel(x,y)
     if color.a<0.99 or color.r+color.g+color.b<0.05:clean=false;break
    if not clean:break
   if not clean:continue
   var ref_offset:int=references[word];allowed[ref_offset]=true
   pool.append({"word":word,"offset":ref_offset,"count":best.planes[span][word]})
  pool.sort_custom(func(a,b):return a.count>b.count or (a.count==b.count and a.offset<b.offset))
  if not pool.is_empty():spans[span]=pool
 var result={"ok":true,"area":donor.area,"source_sha256":hash_value,"planes":spans,"allowed":allowed,"observations":best.observations,"bed_offset":int(donor.tiles)+4*bed.x,"depth":bed.y,"bank_rise":bank,"bed_observations":count,"bank_observations":bank_count,"level":best.level}
 if cache.size()>16:cache.clear()
 cache[hash_value]=result;return result

## Mountaineering streams use rectangular op0 palette-cycling water quads
## with a planar grade in the native X direction. Store only measured art
## offsets, spans and elevation deltas, never source layout or absolute Z.
static var cascade_cache:Dictionary={}
static func learn_cascades(donor:Dictionary)->Dictionary:
 if not donor.get("ok",false):return {"ok":false,"error":"Choose a native mountain stream AREA."}
 var hash_value:String=donor.source_sha256
 if cascade_cache.has(hash_value):return cascade_cache[hash_value]
 var flat:=learn(donor)
 if not flat.ok:return flat
 var t:=T.new(donor);var references:Dictionary={};var profiles:Dictionary={}
 var palette_groups:Dictionary={}
 for pool in flat.planes.values():
  for ref in pool:palette_groups[t._palette_bounds(int(ref.word))]=true
 for ref in A.build(donor):
  if ref.category==3:references[int(ref.word)]=int(ref.offset)
 var count:=0;var opacity:Dictionary={}
 for r in R.scan(donor).records:
  if r.op!=0:continue
  for q in R.quads(donor,r):
   var word:int=q.word
   if not references.has(word) or not palette_groups.has(t._palette_bounds(word)) or not B.validate(donor,word) or not t.has_cycle(word):continue
   var v:Array=q.vertices
   if v.size()!=4:continue
   var a:Vector3=v[0];var b:Vector3=v[1];var c:Vector3=v[2];var d:Vector3=v[3]
   var span:=Vector2i(roundi(b.x-a.x),roundi(c.y-a.y))
   if a.x!=floorf(a.x) or a.y!=floorf(a.y) or span.x<1 or span.x>2 or span.y!=2 or a.z!=floorf(a.z) or b.z!=floorf(b.z) or a.z<=b.z:continue
   if b!=Vector3(a.x+span.x,a.y,b.z) or c!=Vector3(a.x,a.y+span.y,a.z) or d!=Vector3(a.x+span.x,a.y+span.y,b.z):continue
   var wet:=true
   for y in range(int(a.y),int(a.y)+span.y):
    for x in range(int(a.x),int(a.x)+span.x):
     if x<1 or y<1 or x>=donor.width-1 or y>=donor.height-1:wet=false;continue
     var i:int=y*int(donor.width)+x
     if donor.bundle[donor.code+i]!=64 or not donor.bundle.decode_u16(donor.grid+2*i):wet=false
   if not wet:continue
   if not opacity.has(word):
    var texture:=t.texture_word(word,[],0);var clean:=texture!=null
    if clean:
     var image:=texture.get_image()
     for y in image.get_height():
      for x in image.get_width():
       var color:=image.get_pixel(x,y)
       if color.a<0.99 or color.r+color.g+color.b<0.05:clean=false;break
      if not clean:break
    opacity[word]=clean
   if not opacity[word]:continue
   var rise:=int(a.z-b.z);var key:=Vector2i(span.x,rise)
   if not profiles.has(key):profiles[key]={}
   var offset:int=references[word]
   if not profiles[key].has(offset):profiles[key][offset]={"offset":offset,"word":word,"count":0}
   profiles[key][offset].count+=1;count+=1
 if profiles.is_empty():return {"ok":false,"error":"This AREA has no verified east-descending animated two-cell-wide stream slope."}
 var list:Array=[]
 for key:Vector2i in profiles:
  var options:Array=profiles[key].values()
  options.sort_custom(func(a,b):return a.count>b.count or (a.count==b.count and a.offset<b.offset))
  list.append({"length":key.x,"drop":key.y,"options":options})
 list.sort_custom(func(a,b):return a.length<b.length or (a.length==b.length and a.drop<b.drop))
 var result:={"ok":true,"profiles":profiles,"list":list,"observations":count,"flat":flat}
 if cascade_cache.size()>16:cascade_cache.clear()
 cascade_cache[hash_value]=result;return result

## Exact reference-footprint predicate shared by the editor and save/reopen.
static func qualified_surface(donor:Dictionary,offset:int,span:Vector2i,vertices:Array)->bool:
 if vertices.size()!=4:return false
 var h:float=vertices[0].z
 var expected:=[Vector3(0,0,h),Vector3(span.x,0,0),Vector3(0,span.y,h),Vector3(span.x,span.y,0)]
 for i in 4:
  if vertices[i]!=expected[i]:return false
 if h==0.0:
  var flat:=learn(donor)
  if flat.ok and flat.planes.has(span) and flat.planes[span].any(func(ref):return int(ref.offset)==offset):return true
  # Architectural pools have separate observed stone-rim and submerged-bed
  # evidence. This does not relax the natural-channel learner.
  if span!=Vector2i(2,2):return false
  var pool:=preload("res://pool_source.gd").learn(donor)
  return pool.ok and pool.plane_offset==offset
 if span.y!=2 or h<0 or h!=floorf(h):return false
 var cascade:=learn_cascades(donor)
 return cascade.ok and cascade.profiles.has(Vector2i(span.x,int(h))) and cascade.profiles[Vector2i(span.x,int(h))].has(offset)
