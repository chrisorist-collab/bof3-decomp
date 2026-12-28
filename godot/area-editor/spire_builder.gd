extends RefCounted
## Complete native spired structures, including source-measured relief,
## blocked foundation, surrounding terrain trim and exact source scene faces.
const C:=preload("res://area_codec.gd")
const R:=preload("res://scene_records.gd")
const A:=preload("res://asset_inventory.gd")
const D:=preload("res://composite_document.gd")
const F:=preload("res://cliff_builder.gd")
const B:=preload("res://borrowed_material.gd")
const P:=preload("res://room_builder.gd")
static var cache:Dictionary={}

static func _flat(c:Dictionary,z:int,code:int)->bool:
 return c.get("ok",false) and c.tile!=0 and c.code==code and c.corners==[z,z,z,z]

## A spire is a repeated eight-face native record: two crossed uprights,
## two side faces, and four triangular pitched caps meeting at one apex.
static func _spire(donor:Dictionary,r:Dictionary,art:Dictionary)->Dictionary:
 if r.op!=0 or donor.bundle.decode_u16(r.offset)!=0x4001:return {}
 var qs:=R.quads(donor,r)
 if qs.size()!=8:return {}
 var p:=Vector2i(r.x-1,r.y);var center:=C.cell(donor,p.x,p.y)
 if not center.get("ok",false) or center.code!=16 or center.corners.max()!=center.corners.min():return {}
 var z:int=center.corners[0];var origin:=Vector3(p.x,p.y,z);var mesh:Array=[];var words:Array=[];var offsets:Array=[];var peak:=Vector3.ZERO
 for i in 8:
  var q:Dictionary=qs[i];var vertices:Array=q.vertices
  if vertices.size()!=4 or not art.has(int(q.word)) or not B.validate(donor,q.word):return {}
  var v:Array=vertices.map(func(pt):return pt-origin)
  if not v.all(func(pt):return pt.x>0 and pt.x<1 and pt.y>0 and pt.y<1 and pt.z>=0 and pt.z<32):return {}
  if i<4:
   if v[0].z<=0 or v[1].z!=v[0].z or v[2].z!=0 or v[3].z!=0 or Vector2(v[0].x,v[0].y)!=Vector2(v[2].x,v[2].y) or Vector2(v[1].x,v[1].y)!=Vector2(v[3].x,v[3].y):return {}
   var delta:Vector3=v[1]-v[0]
   if i<2 and (delta.x==0 or delta.y==0):return {}
   if i>=2 and (delta.x==0)==(delta.y==0):return {}
  else:
   if v[0]!=v[1] or v[0].x!=0.5 or v[0].y!=0.5 or v[0].z<=v[2].z or v[2].z!=v[3].z:return {}
   if i==4:peak=v[0]
   elif v[0]!=peak:return {}
  mesh.append(v);words.append(int(q.word));offsets.append(int(q.offset))
 return {"at":p,"z":z,"record":int(r.offset),"mesh":mesh,"words":words,"offsets":offsets,"height":peak.z,"signature":str([mesh,words])}

static func _foundation(donor:Dictionary,row:Dictionary,radius:int,floors:Dictionary,walls:Dictionary)->Dictionary:
 var p:Vector2i=row.at
 if p.x-radius-1<1 or p.y-radius-1<1 or p.x+radius+1>=donor.width-1 or p.y+radius+1>=donor.height-1:return {}
 var ring:Dictionary={};var stone:Dictionary={};var base:int=C.cell(donor,p.x-radius-1,p.y-radius-1).corners[0]
 var top:int=row.z
 if top<=base:return {}
 for y in range(-radius-1,radius+2):
  for x in range(-radius-1,radius+2):
   var rel:=Vector2i(x,y);var q:=p+rel;var c:=C.cell(donor,q.x,q.y)
   if not c.ok or c.tile==0:return {}
   var offset:int=donor.tiles+4*int(c.tile)
   if not floors.has(offset) or not B.validate(donor,floors[offset]):return {}
   if maxi(absi(x),absi(y))==radius+1:
    if not _flat(c,base,0):return {}
    ring[rel]=offset;continue
   if c.code!=16 or c.corners.min()<base or c.corners.max()>top:return {}
   var part:Dictionary={"floor":offset,"corners":c.corners.map(func(v):return v-base),"walls":{}}
   for side in [1,2]:
    var off:=R.wall_offset(donor,q.x,q.y,side==2,true)
    if off<0:continue
    var word:int=donor.bundle.decode_u32(off)
    if not (side==2 and word==0) and (not walls.has(off) or not B.validate(donor,word,true)):return {}
    part.walls[side]={"offset":off,"profile":F.profile(donor.bundle,donor.width,donor.height,q,side),"suppressed":side==2 and word==0}
   stone[rel]=part
 return {"radius":radius,"rise":top-base,"base":base,"at":p,"record":row.record,"spire":row,"stone":stone,"ring":ring}

static func learn(donor:Dictionary)->Dictionary:
 if not donor.get("ok",false):return C.fail("Choose a native spired-structure donor AREA.")
 var hash_value:String=donor.source_sha256
 if cache.has(hash_value):return cache[hash_value]
 var art:Dictionary={};var floors:Dictionary={};var walls:Dictionary={}
 for f in A.build(donor):
  if f.category==3:art[int(f.word)]=int(f.offset)
  elif f.category==1:floors[int(f.offset)]=int(f.word)
  elif f.category==2:walls[int(f.offset)]=int(f.word)
 var groups:Dictionary={}
 for r in R.scan(donor).records:
  var row:=_spire(donor,r,art)
  if row.is_empty():continue
  if not groups.has(row.signature):groups[row.signature]={"spire":row,"observations":0,"styles":{}}
  var g:Dictionary=groups[row.signature];g.observations+=1
  for radius in [1,2]:
   var part:=_foundation(donor,row,radius,floors,walls)
   if part.is_empty():continue
   var key:=Vector2i(radius,part.rise)
   if not g.styles.has(key):g.styles[key]=[]
   g.styles[key].append(part)
 var choices:Array=[]
 for g in groups.values():
  if g.observations>=2 and not g.styles.is_empty():choices.append(g)
 if choices.is_empty():return C.fail("No repeated native spire with exact solid foundation and level walkable perimeter.")
 choices.sort_custom(func(a,b):return a.observations>b.observations)
 var out:Dictionary=choices[0];out.ok=true;out.area=donor.area;out.source_sha256=hash_value;out.art=art
 # Representative unshaded surrounding floor is actually adjacent to a
 # qualified ring; user may paint another level floor of the same AREA.
 var witnesses:Array=out.styles.values()[0];var witness:Dictionary=witnesses[0]
 var at:Vector2i=witness.at;var radius:int=witness.radius
 var exterior:Dictionary={}
 for y in range(-radius-2,radius+3):
  for x in range(-radius-2,radius+3):
   if maxi(absi(x),absi(y))!=radius+2:continue
   var c:=C.cell(donor,at.x+x,at.y+y)
   if _flat(c,witness.base,0):
    var ref:int=donor.tiles+4*int(c.tile)
    if floors.has(ref) and B.validate(donor,floors[ref]):exterior[ref]=int(exterior.get(ref,0))+1
 var best:=0;var chosen:int=witness.ring.values()[0]
 for ref in exterior:
  if exterior[ref]>best:chosen=ref;best=exterior[ref]
 out.ground_offset=chosen;cache[hash_value]=out;return out

static func template(donor:Dictionary,style:Dictionary,witness:Dictionary)->Dictionary:
 var t:=D.new_document();t.name="Native spired roof assembly";t.width=8;t.height=1;t.anchor_x=0;t.anchor_y=0;t.collision_width=1;t.collision_height=1;t.solid=false;t.native_mesh=[]
 for i in 8:
  t.pieces.append(D.ref(donor,{"category":3,"offset":style.art[witness.spire.words[i]]},i,0))
  t.native_mesh.append({"type":0,"record":witness.record,"quad":witness.spire.offsets[i]})
 return t

## Independent design: explicit user-chosen center points and native foundation
## variants. Preserve one open ring around every structure; no overlap.
static func footprint(size:Vector2i,style:Dictionary,placements:Array)->Dictionary:
 if not style.ok:return style
 if placements.is_empty() or placements.size()>64:return C.fail("Choose 1-64 spire placements.")
 var occupied:Dictionary={};var stone:Dictionary={};var ring:Dictionary={};var chosen:Array=[]
 for i in placements.size():
  var e:Dictionary=placements[i];var p:Vector2i=e.at;var key:Vector2i=e.style
  if not style.styles.has(key):return C.fail("Choose an observed native foundation variant.")
  var arr:Array=style.styles[key];var w:Dictionary=arr[i%arr.size()]
  for y in range(-w.radius-1,w.radius+2):
   for x in range(-w.radius-1,w.radius+2):
    var q:=p+Vector2i(x,y)
    if q.x<1 or q.y<1 or q.x>=size.x-1 or q.y>=size.y-1 or occupied.has(q):return C.fail("Give each foundation a separate open native ring inside the map.")
    occupied[q]=true
  for rel:Vector2i in w.stone:stone[p+rel]=w.stone[rel]
  for rel:Vector2i in w.ring:ring[p+rel]=w.ring[rel]
  chosen.append({"at":p,"witness":w})
 return {"ok":true,"stone":stone,"ring":ring,"occupied":occupied,"placements":chosen}

static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,style:Dictionary,placements:Array)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Use an authored custom AREA200.")
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var layout:=C.Blank.layout(doc,source);layout.bundle=before.bundle
 var plan:=footprint(Vector2i(layout.width,layout.height),style,placements)
 if not plan.ok:return plan
 if P._protected(doc,plan.occupied):return C.fail("Spire overlaps a protected object, spawn or navigation.")
 var refs:Dictionary={}
 for row in doc.get("borrowed_tiles",[]):refs[Vector2i(row.x,row.y)]=row
 var patch:Dictionary={};var batches:Dictionary={};var wall_rows:Dictionary={}
 for row in plan.placements:
  var p:Vector2i=row.at;var w:Dictionary=row.witness;var c:=C.cell(layout,p.x,p.y);var base:int=c.corners[0]
  if base+w.rise+w.spire.height>127:return C.fail("Spire exceeds the signed source height range.")
  var region:Dictionary=w.stone.duplicate();region.merge(w.ring)
  for rel:Vector2i in region:
   var q:=p+rel;var old:=C.cell(layout,q.x,q.y);var ref:Dictionary=refs.get(q,{})
   if not _flat(old,base,0) or int(ref.get("area",-1))!=int(donor.area) or ref.get("source_sha256","")!=donor.source_sha256:return C.fail("Prepare full level painted ground from the chosen donor, with open surrounding ring.")
   var offset:int=w.stone[rel].floor if w.stone.has(rel) else w.ring[rel]
   if not batches.has(offset):batches[offset]=[]
   batches[offset].append(q)
   if w.stone.has(rel):
    var part:Dictionary=w.stone[rel]
    patch[q]={"corners":part.corners.map(func(v):return base+int(v)),"solid":1,"restore":false}
    for side in part.walls:
     var wall:Dictionary=part.walls[side];wall_rows[Vector3i(q.x,q.y,side)]=wall
 var out:Dictionary=doc.duplicate(true)
 for offset in batches:
  var cells:Array[Vector2i]=[];cells.assign(batches[offset])
  var ink:=C.paint_borrowed_tiles(out,source,cells,donor,int(offset))
  if not ink.ok:return ink
  out=ink.document
 var shaped:=C.Blank.set_cell_relief_patch(out,source,patch,true)
 if not shaped.ok:return shaped
 out=shaped.document
 var mid:=C.materialize(out,source)
 if not mid.ok:return mid
 var walls:Dictionary={}
 for row in out.get("wall_tiles",[]):walls[Vector3i(row.x,row.y,row.side)]=row
 for p:Vector2i in patch:
  for side in [1,2]:
   var k:=Vector3i(p.x,p.y,side);var required:=R.edge(mid.bundle,layout.width,layout.height,p.x,p.y,side==2)
   if required!=wall_rows.has(k):return C.fail("Foundation wall layout differs from original native witness.")
   if not required:continue
   var w:Dictionary=wall_rows[k]
   if F.profile(mid.bundle,layout.width,layout.height,p,side)!=w.profile:return C.fail("Foundation wall profile differs from native witness.")
   var ref:Dictionary={"x":p.x,"y":p.y,"side":side,"area":donor.area,"offset":w.offset,"source_sha256":donor.source_sha256}
   if w.suppressed:ref.suppressed=true
   walls[k]=ref
 if not walls.is_empty():out.wall_tiles=walls.values()
 for row in plan.placements:
  var p:Vector2i=row.at
  out.composites.append({"x":p.x,"y":p.y,"template":template(donor,style,row.witness)})
 var final:=C.materialize(out,source)
 if not final.ok:return final
 if final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams:return C.fail("A spire introduced a missing wall or unsafe seam.")
 return {"ok":true,"document":C.Blank.canonical(out),"plan":plan,"foundation":plan.stone.size(),"ring":plan.ring.size(),"walls":wall_rows.size(),"faces":plan.placements.size()*8}
