extends RefCounted
## Learn repeated native tree shade motifs rather than copying scene layouts.
const C:=preload("res://area_codec.gd")
const I:=preload("res://asset_inventory.gd")
const R:=preload("res://scene_records.gd")
const G:=preload("res://native_ground_palette.gd")
const T:=preload("res://native_tiles.gd")
static func _is_lawn(g:G,tile:int,family:int)->bool:
 return tile>0 and g._material_labels(tile)==[family,family,family,family]
static func _cap_ok(d:Dictionary,p:Vector2i,c:Dictionary,z:int)->bool:
 return c.get("ok",false) and c.tile>0 and c.corners==[z,z,z,z] and C.Borrow.validate(d,d.bundle.decode_u32(d.tiles+c.tile*4),true) and R.wall_offset(d,p.x,p.y,false)<0 and R.wall_offset(d,p.x,p.y,true)<0
static func learn(d:Dictionary,family:int)->Dictionary:
 if not d.get("ok",false):return C.fail("Select original area lawn in Terrain autotiles.")
 var g:=G.new(d,T.new(d))
 if family<0 or family>=g.materials.size():return C.fail("Select a native lawn family.")
 var patterns:Dictionary={};var variants:Dictionary={};var small:Dictionary={};var points:Array[Vector2i]=[]
 for r in R.scan(d).records:
  if not R.pair_type(int(r.op)):continue
  var f:=I.source_vegetation(d,int(r.offset))
  if f.is_empty() or not C.Borrow.validate(d,int(f.preview_word)):continue
  var p:Vector2i=f.anchor
  if p.x<2 or p.y<2 or p.x>=d.width-2 or p.y>=d.height-2:continue
  var c:=C.cell(d,p.x,p.y);var z:int=c.corners[0]
  if not _cap_ok(d,p,c,z):continue
  var size:Vector2i=f.preview_uv[3]-f.preview_uv[0]+Vector2i.ONE;var key:=str([r.op,f.preview_word,f.preview_uv])
  if size.x>=64 and size.y>=64:
   points.append(p)
   var caps:Array=[];var edge_ok:=true;var border_matches:=0;var border_total:=0
   for y in range(-1,2):
    for x in range(-1,2):
     var q:=p+Vector2i(x,y);var n:=C.cell(d,q.x,q.y)
     if not _cap_ok(d,q,n,z):edge_ok=false;continue
     var labels:Array=g._material_labels(n.tile)
     if labels.size()!=4:edge_ok=false;continue
     for k in 4:
      var corner:=Vector2i(k%2,k/2)
      if x+corner.x==-1 or x+corner.x==2 or y+corner.y==-1 or y+corner.y==2:
       border_total+=1;border_matches+=int(labels[k]==family)
     caps.append(int(d.tiles+n.tile*4))
   if not edge_ok or caps.size()!=9 or border_matches*4<border_total*3:continue
   var k:=str(caps)
   if not patterns.has(k):patterns[k]={"count":0,"caps":caps,"variants":{}}
   var pat:Dictionary=patterns[k];pat.count+=1
   if not pat.variants.has(key):pat.variants[key]={"op":int(r.op),"count":0,"fragment":f,"z":z,"p":p}
   pat.variants[key].count+=1
   # Keep the last real witness of each variant; all refer to the same shade.
   pat.variants[key].fragment=f;pat.variants[key].z=z;pat.variants[key].p=p
  elif size.x<=32 and size.y<=32:
   var neighbors:=0
   for y in range(-2,3):
    for x in range(-2,3):
     var q:=p+Vector2i(x,y);var n:=C.cell(d,q.x,q.y)
     if n.get("ok",false) and n.tile and g._material_labels(n.tile).has(family):neighbors+=1
   var storage:=C.cell(d,p.x+1,p.y)
   if neighbors<1 or not storage.tile:continue
   if not small.has(key):small[key]={}
   var variant:Dictionary=small[key];var cap:int=d.tiles+c.tile*4
   if not variant.has(cap):variant[cap]={"op":int(r.op),"count":0,"fragment":f,"z":z,"p":p,"cap":cap}
   variant[cap].count+=1
 var best:Dictionary={}
 for pat in patterns.values():
  if int(pat.count)>int(best.get("count",0)):best=pat
 if best.is_empty() or best.count<3:return C.fail("No repeated complete native tree shade with this lawn boundary.")
 var trees:Array=best.variants.values();trees.sort_custom(func(a,b):return a.count>b.count if a.count!=b.count else a.op<b.op)
 var understory:Array=[]
 for key in small:
  var found:Dictionary={}
  for row in small[key].values():
   if row.count>found.get("count",0):found=row
  if not found.is_empty():understory.append(found)
 understory.sort_custom(func(a,b):return a.count>b.count if a.count!=b.count else a.op<b.op)
 var spacing:Dictionary={}
 for p in points:
  var nearest:=999
  for q in points:
   if p!=q:nearest=mini(nearest,maxi(absi(p.x-q.x),absi(p.y-q.y)))
  if nearest<999:spacing[nearest]=int(spacing.get(nearest,0))+1
 var mode:=4;var count:=0
 for k in spacing:
  if spacing[k]>count:mode=k;count=spacing[k]
 return {"ok":true,"family":family,"ground":g,"shade":best.caps,"witnesses":best.count,"trees":trees,"understory":understory,"spacing":spacing,"mode":mode}
