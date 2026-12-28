extends "res://native_blend_shape.gd"
## Experimental source-shape extraction. A mixed flat native tile is not
## generally a reversible two-texture blend. Classify only from original
## material families and independent source corner witnesses; explicitly
## report ambiguous pixels. No baked color pixels enter the document.
const C:=preload("res://area_codec.gd")
const Ring:=preload("res://native_transition_ring.gd")
const HERE:=[[0,1],[1],[1,3],[3],[2,3],[2],[0,2],[0]]
const THERE:=[[2,3],[2],[0,2],[0],[0,1],[1],[1,3],[3]]
static func samples(g,family:int)->Dictionary:
 var result:Dictionary={};var count:=0
 for id:int in g.materials[family].seeds:
  var tile:int=g.arts[id].floor
  if tile<1:continue
  var tex:Texture2D=g.decoder.swatch(tile)
  if tex==null:continue
  var im:=tex.get_image()
  if im.get_size()!=Vector2i(16,16):continue
  for y in 16:
   for x in 16:
    var c:=im.get_pixel(x,y)
    if c.a<0.99:continue
    var k:int=c.to_rgba32()
    result[k]=int(result.get(k,0))+1;count+=1
 return {"hist":result,"count":count}
static func source_rows(g,a:int,b:int)->Array:
 var atlas:Dictionary=g.arrangement._base_atlas(g,int(g.source.area))
 var center_hash:Dictionary={}
 for f in [a,b]:
  var t:Texture2D=g.decoder.swatch(int(g.materials[f].tile))
  if t!=null:center_hash[f]=C.sha256(t.get_image().get_data())
 if center_hash.size()!=2:return []
 var base:Dictionary=g.source;var map:Dictionary={};var source_hashes:Dictionary={}
 for y in range(1,int(base.height)-1):
  for x in range(1,int(base.width)-1):
   var c:=C.cell(base,x,y)
   if c.code!=0 or c.corners.min()!=c.corners.max():continue
   var r:Dictionary=atlas.get("offsets",{}).get(int(base.tiles)+int(c.tile)*4,{})
   if r.is_empty() or r.labels.size()!=4 or (r.mixed and r.proof.has(0)) or int(r.flat_open)<1 or r.labels.any(func(f):return f not in [a,b]):continue
   var tile:int=r.tile
   if not source_hashes.has(tile):
    var t:Texture2D=g.decoder.swatch(tile)
    source_hashes[tile]=C.sha256(t.get_image().get_data()) if t!=null else ""
   map[Vector2i(x,y)]={"tile":tile,"labels":r.labels,"offset":int(r.offset),"z":c.corners[0],"hash":source_hashes[tile]}
 var selected:Dictionary={}
 for p:Vector2i in map:
  var r:Dictionary=map[p]
  if r.labels.count(b) in [0,4]:continue
  var known:=0;var pure:=0;var neighbors:Array=[];var agreement:=0;var conflict:=0
  for di in 8:
   var n:Dictionary=map.get(p+Ring.DIRS[di],{})
   if n.is_empty() or n.z!=r.z:neighbors.append([]);continue
   known+=1;neighbors.append(n.labels)
   var f:int=n.labels[0]
   var exact:bool=n.labels.all(func(v):return v==f) and n.hash==center_hash.get(f,"")
   if exact:
    pure+=1
    for k in HERE[di].size():
     if r.labels[HERE[di][k]]==n.labels[THERE[di][k]]:agreement+=1
     else:conflict+=1
  if pure<1 or known<3 or agreement<1 or conflict>0:continue
  var item:=r.duplicate(true);item.witness=p;item.neighbors=neighbors;item.pure_neighbors=pure;item.known_neighbors=known;item.exact_corner_contacts=agreement
  if not selected.has(r.tile) or pure*10+known>int(selected[r.tile].pure_neighbors)*10+int(selected[r.tile].known_neighbors):selected[r.tile]=item
 return selected.values()
static func mask_id(labels:Array,f:int)->int:
 var key:=0
 for i in 4:
  if int(labels[i])==f:key|=1<<i
 return key
