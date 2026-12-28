extends RefCounted
## Native dual-level timber bridges: source art and height-table evidence,
## new dimensions and geometry, no native map footprint copied.
const C:=preload("res://area_codec.gd")
const R:=preload("res://scene_records.gd")
const D:=preload("res://composite_document.gd")
const Industrial:=preload("res://industrial_crossing_source.gd")

static func learn(donor:Dictionary)->Dictionary:
 if not donor.get("ok",false):return C.fail("Choose a native AREA with an elevated timber crossing.")
 var decks:Dictionary={};var sides:Dictionary={}
 for r in R.scan(donor).records:
  if r.op!=0 or donor.bundle.decode_u16(r.offset)!=0x4001:continue
  for q in R.quads(donor,r):
   var v:Array=q.vertices
   var lo:=Vector2(INF,INF);var hi:=Vector2(-INF,-INF)
   for pt:Vector3 in v:lo=lo.min(Vector2(pt.x,pt.y));hi=hi.max(Vector2(pt.x,pt.y))
   if lo!=lo.floor() or hi!=hi.floor():continue
   if hi-lo==Vector2.ONE and v.all(func(pt):return pt.z==v[0].z):
    var p:=Vector2i(lo);var c:=C.cell(donor,p.x,p.y);var lift:=C.height_lift(donor,p.x,p.y)
    if lift<=0 or not c.ok or c.code!=0 or c.tile==0 or not c.corners.all(func(z):return float(z+lift)==v[0].z):continue
    # Exact native ordered top quad: no inferred texture rotation.
    if v!=[Vector3(lo.x,lo.y,v[0].z),Vector3(hi.x,lo.y,v[0].z),Vector3(lo.x,hi.y,v[0].z),Vector3(hi.x,hi.y,v[0].z)]:continue
    decks[p]={"height":lift,"z":v[0].z,"offset":int(q.offset)+16,"word":q.word}
   elif hi-lo==Vector2(1,0) and v[0].z==v[1].z and v[2].z==v[3].z and v[0].z>v[2].z:
    if v!=[Vector3(lo.x,lo.y,v[0].z),Vector3(hi.x,lo.y,v[0].z),Vector3(lo.x,lo.y,v[2].z),Vector3(hi.x,lo.y,v[2].z)]:continue
    sides[Vector2i(lo)]={"height":v[0].z-v[2].z,"z":v[0].z,"offset":int(q.offset)+16,"word":q.word}
 var candidates:Dictionary={}
 for p:Vector2i in decks:
  if decks.has(p+Vector2i.UP):continue
  var top:Dictionary=decks[p];var side:Dictionary=sides.get(p+Vector2i(0,4),{})
  if side.is_empty() or side.height!=top.height or side.z!=top.z:continue
  var materials:Array=[];var words:Array=[]
  for y in 4:
   var q:Dictionary=decks.get(p+Vector2i(0,y),{})
   if q.is_empty() or q.height!=top.height or q.z!=top.z or not C.Borrow.validate(donor,int(q.word),true):break
   materials.append(q.offset);words.append(q.word)
  if materials.size()!=4 or not C.Borrow.validate(donor,int(side.word),true):continue
  words.append(side.word)
  candidates[p]={"offsets":materials,"side":side.offset,"words":words,"height":top.height,"deck_z":top.z}
 var best:Dictionary={}
 for p:Vector2i in candidates:
  var row:Dictionary=candidates[p]
  var previous:Dictionary=candidates.get(p+Vector2i.LEFT,{})
  if previous.get("words",[])==row.words and previous.get("height",0)==row.height:continue
  var n:=1
  while candidates.has(p+Vector2i(n,0)):
   var next:Dictionary=candidates[p+Vector2i(n,0)]
   if next.words!=row.words or next.height!=row.height or next.deck_z!=row.deck_z:break
   n+=1
  if n>=2 and (best.is_empty() or n>best.observations):
   best=row.duplicate();best.merge({"ok":true,"layered":true,"area":donor.area,"source_sha256":donor.source_sha256,"witness":p,"observations":n,"width":4,"rise":int(row.height),"cross":Vector2i.DOWN,"forward":Vector2i.RIGHT})
 if best.is_empty():return Industrial.learn(donor)
 return best

static func add_face(t:Dictionary,donor:Dictionary,offset:int,vertices:Array)->void:
 var i:int=t.pieces.size()
 t.pieces.append(D.ref(donor,{"offset":offset,"category":3},i%16,i/16))
 t.authored_mesh.append(vertices)

static func template(donor:Dictionary,style:Dictionary,length:int)->Dictionary:
 var industrial:bool=style.get("industrial",false)
 var per_row:int=4 if industrial else 5
 if not style.ok or length<1 or length*per_row>128:return C.fail("The span exceeds the 128-face native composite budget.")
 var t:=D.new_document()
 t.name="Native industrial layered duct" if industrial else "Native timber layered overpass";t.width=16;t.height=8;t.anchor_x=0;t.anchor_y=0
 t.collision_width=3 if industrial else length;t.collision_height=length if industrial else 4;t.authored_mesh=[]
 var lift:int=style.rise;var z:=lift*16
 t.authored_lift={"area":donor.area,"source_sha256":donor.source_sha256,"x":style.witness.x,"y":style.witness.y,"height":lift}
 if industrial:
  for y in length:
   var bay:Array=style.bays[y%2]
   for x in 3:
    add_face(t,donor,int(bay[x]),[[x*64,y*64,z],[(x+1)*64,y*64,z],[x*64,(y+1)*64,z],[(x+1)*64,(y+1)*64,z]])
   var lower:int=z-int(style.depth)*16
   add_face(t,donor,int(bay[3]),[[192,(y+1)*64,z],[192,y*64,z],[192,(y+1)*64,lower],[192,y*64,lower]])
  return {"ok":true,"template":t}
 for x in length:
  for y in 4:
   add_face(t,donor,int(style.offsets[y]),[[x*64,y*64,z],[(x+1)*64,y*64,z],[x*64,(y+1)*64,z],[(x+1)*64,(y+1)*64,z]])
  add_face(t,donor,int(style.side),[[x*64,256,z],[(x+1)*64,256,z],[x*64,256,0],[(x+1)*64,256,0]])
 return {"ok":true,"template":t}

static func apply(doc:Dictionary,source:Dictionary,anchor:Vector2i,donor:Dictionary,length:int)->Dictionary:
 var style:=learn(donor)
 if not style.ok:return style
 var built:=template(donor,style,length)
 if not built.ok:return built
 var r:=C.place_composite(doc,source,built.template,anchor.x,anchor.y)
 if r.ok:r.cells=length*int(style.width);r.lift=style.rise;r.faces=length*(int(style.width)+1)
 return r
