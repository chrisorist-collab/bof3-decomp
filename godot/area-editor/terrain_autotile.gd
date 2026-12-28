extends RefCounted
## A source-local, corner-Wang terrain brush. The two reference swatches describe
## the foreground and the ground; no synthesized texture or descriptor is used.
## The inferred masks are editable suggestions, not retail semantic metadata.
const C:=preload("res://area_codec.gd")
const Tiles:=preload("res://native_tiles.gd")
const CORNERS:=[Vector2i(0,0),Vector2i(1,0),Vector2i(0,1),Vector2i(1,1)]
const EDGES:=[Vector2i(0,-1),Vector2i(1,0),Vector2i(0,1),Vector2i(-1,0)]
const MIN_SEPARATION:=0.05
const MAX_ERROR:=0.90
const CORNER_MARGIN:=0.035
var source:Dictionary
var known:Dictionary
var decoder:Tiles
var masks:Dictionary={}
var manual:Dictionary={}
var choices:Array=[]
var stats:Dictionary={}
var ground:=-1
var path:=-1
var error:=""
var coverage:=0
var grid_size:Vector2i

func _init(base:Dictionary,tiles:Tiles)->void:
 source=base
 grid_size=Vector2i(base.width,base.height)
 known=C.Paint.inventory(base)
 decoder=tiles
 for i in 16:choices.append([])

func _rgb(c:Color)->Vector3:
 return Vector3(c.r,c.g,c.b)

func _sample(tile:int)->Dictionary:
 if stats.has(tile):return stats[tile]
 var tex:Texture2D=decoder.swatch(tile)
 if not tex:return {}
 var image:=tex.get_image()
 var samples:=PackedVector3Array()
 var mean:=Vector3.ZERO
 var alpha:=0
 for y in 16:
  for x in 16:
   var color:=image.get_pixel(x,y)
   var rgb:=_rgb(color)
   samples.append(rgb)
   mean+=rgb
   if color.a>=0.95:alpha+=1
 if alpha<246:return {}
 mean/=256.0
 # Four oriented edge strips, four segments per edge. Match against neighboring
 # edges in the same world orientation, not against unrotated atlas coordinates.
 var edges:=[]
 for side in 4:
  var edge:=PackedVector3Array()
  for segment in 4:
   var avg:=Vector3.ZERO
   for k in 4:
    for inset in 2:
     var p:=Vector2i(segment*4+k,inset)
     match side:
      1:p=Vector2i(15-inset,segment*4+k)
      2:p=Vector2i(segment*4+k,15-inset)
      3:p=Vector2i(inset,segment*4+k)
     avg+=samples[p.y*16+p.x]
   edge.append(avg/8.0)
  edges.append(edge)
 var result:={"mean":mean,"pixels":samples,"edges":edges}
 stats[tile]=result
 return result

func _infer(sample:Dictionary,a:Vector3,b:Vector3,separation:float)->Dictionary:
 var corners:=[0.0,0.0,0.0,0.0]
 var total:=0.0
 var pixels:PackedVector3Array=sample.pixels
 for y in 16:
  for x in 16:
   var v:=pixels[y*16+x]
   var da:=v.distance_squared_to(a)
   var db:=v.distance_squared_to(b)
   total+=minf(da,db)
   var p:=db/maxf(da+db,0.000001)
   if (x<4 or x>=12) and (y<4 or y>=12):
    var index:=int(x>=12)+2*int(y>=12)
    corners[index]+=p/16.0
 var rms:=sqrt(total/256.0)/separation
 if rms>MAX_ERROR:return {}
 var mask:=0
 var ambiguity:=0.0
 for i in 4:
  var v:float=corners[i]
  if absf(v-0.5)<CORNER_MARGIN:return {}
  if v>=0.5:mask|=1<<i
  ambiguity+=minf(v,1.0-v)/4.0
 return {"mask":mask,"quality":rms+0.8*ambiguity}

func learn(base_tile:int,foreground:int)->bool:
 masks.clear()
 manual.clear()
 for i in 16:choices[i]=[]
 coverage=0
 ground=base_tile
 path=foreground
 error=""
 if base_tile==foreground or not known.has(base_tile) or not known.has(foreground):
  error="Choose two different native terrain swatches."
  return false
 var base:=_sample(base_tile)
 var fore:=_sample(foreground)
 if base.is_empty() or fore.is_empty():
  error="Both swatches must have opaque native floor art."
  return false
 var a:Vector3=fore.mean
 var b:Vector3=base.mean
 var separation:=a.distance_to(b)
 if separation<MIN_SEPARATION:
  error="The selected materials are too similar to infer transitions."
  return false
 var ids:Array=known.keys()
 ids.sort()
 for tile:int in ids:
  var sample:=_sample(tile)
  if sample.is_empty():continue
  var guess:=_infer(sample,a,b,separation)
  if tile==ground:guess={"mask":0,"quality":0.0}
  elif tile==path:guess={"mask":15,"quality":0.0}
  if guess.is_empty():continue
  masks[tile]=int(guess.mask)
  choices[guess.mask].append({"tile":tile,"quality":float(guess.quality)})
 for i in 16:
  choices[i].sort_custom(func(x,y):return x.quality<y.quality or (is_equal_approx(x.quality,y.quality) and x.tile<y.tile))
  if not choices[i].is_empty():coverage+=1
 return true

func assign(mask:int,tile:int)->bool:
 if mask<0 or mask>15 or not known.has(tile) or _sample(tile).is_empty():return false
 if (tile==ground and mask!=0) or (tile==path and mask!=15):return false
 # Explicit user correction wins over a guessed assignment.
 if masks.has(tile):
  var old:int=masks[tile]
  choices[old]=choices[old].filter(func(row):return row.tile!=tile)
 masks[tile]=mask
 choices[mask].push_front({"tile":tile,"quality":-1.0})
 manual[tile]=mask
 coverage=0
 for i in 16:
  if not choices[i].is_empty():coverage+=1
 return true

func _tile(bytes:PackedByteArray,p:Vector2i)->int:
 return bytes.decode_u16(4*bytes.decode_u16(2)+2*(p.y*grid_size.x+p.x))

func _interior(p:Vector2i)->bool:
 return p.x>0 and p.y>0 and p.x<grid_size.x-1 and p.y<grid_size.y-1

func _eligible(bytes:PackedByteArray,p:Vector2i)->bool:
 return _interior(p) and masks.has(_tile(bytes,p))

func _walkable(bytes:PackedByteArray,p:Vector2i)->bool:
 return _eligible(bytes,p) and bytes[4*bytes.decode_u16(0x14)+p.y*grid_size.x+p.x]==0

func _height(bytes:PackedByteArray,p:Vector2i,k:int)->int:
 return bytes.decode_s8(0x30+4*(p.y*grid_size.x+p.x)+k)

func _compatible(bytes:PackedByteArray,p:Vector2i,tile:int,blank:bool=false)->bool:
 if blank:
  var current:=_tile(bytes,p)
  if current==0 or not (int(known.get(tile,0))&1):return false
  return (source.bundle.decode_u32(source.tiles+4*current)&C.Paint.ORDER_MASK)==(source.bundle.decode_u32(source.tiles+4*tile)&C.Paint.ORDER_MASK)
 return C.Paint.compatible(source,bytes,p.x,p.y,tile,known)

func _pick(bytes:PackedByteArray,p:Vector2i,mask:int,desired:Dictionary,selected:Dictionary,blank:bool=false)->int:
 var current:=_tile(bytes,p)
 if masks.get(current,-1)==mask:return current
 var best:=-1
 var cost:=INF
 for row:Dictionary in choices[mask]:
  var tile:int=row.tile
  if not _compatible(bytes,p,tile,blank):continue
  var score:float=row.quality
  # Select from real same-mask variants using compatible neighbors' edge colors.
  var sample:=_sample(tile)
  var seams:=0.0
  var n:=0
  for side in 4:
   var q:Vector2i=p+EDGES[side]
   if not _interior(q):continue
   var adj:int=selected.get(q,_tile(bytes,q))
   if desired.has(q) and masks.get(adj,-1)!=int(desired[q]):continue
   if not masks.has(adj):continue
   var other:=_sample(adj)
   if other.is_empty():continue
   for segment in 4:
    seams+=sample.edges[side][segment].distance_to(other.edges[(side+2)%4][segment])
    n+=1
  if n:score+=0.7*seams/n
  if score<cost:
   best=tile
   cost=score
 return best

func plan(bytes:PackedByteArray,stroke:Dictionary,erase:bool=false,blank:bool=false,excluded:Dictionary={})->Dictionary:
 grid_size=Vector2i(bytes[0],bytes[1])
 if coverage==0:return {"ok":false,"error":"Set ground and path swatches first.","patch":{}}
 var vertices:Dictionary={}
 var skipped:=0
 for p:Vector2i in stroke:
  # Restrict the core brush to walkable, classified terrain and compatible
  # geometry. Do not turn arbitrary roof/rock/billboard cells into a path.
  if not _walkable(bytes,p) or excluded.has(p):
   skipped+=1
   continue
  for k in 4:
   var v:Vector2i=p+CORNERS[k]
   vertices[Vector3i(v.x,v.y,_height(bytes,p,k))]=true
 var touched:Dictionary={}
 for v:Vector3i in vertices:
  for k in 4:
   var p:Vector2i=Vector2i(v.x,v.y)-CORNERS[k]
   # The halo can blend over nonwalkable grass but never crosses a separate
   # surface at another height. Collision remains original and unmodified.
   if not _eligible(bytes,p) or excluded.has(p) or _height(bytes,p,k)!=v.z:continue
   var mask:int=touched.get(p,0)
   touched[p]=mask|(1<<k)
 var desired:Dictionary={}
 for p:Vector2i in touched:
  var old:int=masks[_tile(bytes,p)]
  var mask:int=(old&~int(touched[p])) if erase else (old|int(touched[p]))
  if mask!=old:desired[p]=mask
 var keys:Array=desired.keys()
 keys.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
 var patch:Dictionary={}
 var missing:Dictionary={}
 for p:Vector2i in keys:
  var replacement:=_pick(bytes,p,desired[p],desired,patch,blank)
  if replacement<0:missing[p]=desired[p]
  else:patch[p]=replacement
 # A missing transition aborts the whole stroke, instead of leaving hard-edge
 # holes or silently painting an invalid native wall descriptor chain.
 return {"ok":missing.is_empty(),"patch":patch,"missing":missing,"skipped":skipped,"desired":desired,
  "error":"" if missing.is_empty() else "%d transition cells lack compatible native art. No stroke committed."%missing.size()}

func commit(doc:Dictionary,plan_result:Dictionary)->Dictionary:
 if not plan_result.ok:return C.fail(plan_result.error)
 if int(doc.version)>=7:
  var candidate:=doc.duplicate(true)
  var patch:Dictionary=plan_result.patch
  for row in candidate.blank_cells:
   var p:=Vector2i(row.x,row.y)
   if patch.has(p):row.tile=patch[p]
  if candidate.has("borrowed_tiles"):candidate.borrowed_tiles=candidate.borrowed_tiles.filter(func(r):return not patch.has(Vector2i(r.x,r.y)))
  C.normalize_schema(candidate)
  var checked:=C.materialize(candidate,source)
  return {"ok":true,"document":C.canonical(candidate),"bundle":checked.bundle,"changed":patch.size()} if checked.ok else checked
 var rows:Dictionary={}
 for row in doc.get("tiles",[]):rows[Vector2i(row.x,row.y)]=row
 var candidate:=doc.duplicate(true)
 var patch:Dictionary=plan_result.patch
 for p:Vector2i in patch:
  var tile:int=patch[p]
  if tile==_tile(source.bundle,p):rows.erase(p)
  else:rows[p]={"x":p.x,"y":p.y,"tile":tile}
 candidate.tiles=rows.values()
 if candidate.has("borrowed_tiles"):candidate.borrowed_tiles=candidate.borrowed_tiles.filter(func(r):return not patch.has(Vector2i(r.x,r.y)))
 C.normalize_schema(candidate)
 var checked:=C.materialize(candidate,source)
 return {"ok":true,"document":C.canonical(candidate),"bundle":checked.bundle,"changed":patch.size()} if checked.ok else checked
