extends RefCounted
## Source-qualified continuous open relief; signed ellipses share one vertex field.
const C:=preload("res://area_codec.gd")
const G:=preload("res://native_ground_palette.gd")
const T:=preload("res://native_tiles.gd")
const P:=preload("res://room_builder.gd")
const CORNERS:=[Vector2i.ZERO,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.ONE]
static func learn(d:Dictionary,family:int)->Dictionary:
 if not d.get("ok",false):return C.fail("Select an original terrain material.")
 var g:=G.new(d,T.new(d));var profiles:Dictionary={};var rows:Dictionary={};var flat:Dictionary={}
 for y in range(1,d.height-1):
  for x in range(1,d.width-1):
   var c:=C.cell(d,x,y);var labels:Array=g._material_labels(c.tile)
   if not c.tile or c.code!=0 or labels!=[family,family,family,family] or C.Records.wall_offset(d,x,y,false)>=0 or C.Records.wall_offset(d,x,y,true)>=0:continue
   var z:Array=c.corners.map(func(v):return v-c.corners.min());var span:int=z.max()
   if span>4:continue
   var offset:int=d.tiles+c.tile*4
   if not C.Borrow.validate(d,d.bundle.decode_u32(offset),true):continue
   var key:=str(z);profiles[key]=int(profiles.get(key,0))+1
   var rk:=str([z,offset])
   if not rows.has(rk):rows[rk]={"z":z,"offset":offset,"art":g.tile_art[c.tile],"count":0,"witness":Vector2i(x,y),"witness_z":c.corners[0]}
   rows[rk].count+=1
   if span==0:flat[offset]=int(flat.get(offset,0))+1
 if flat.is_empty() or profiles.size()<5:return C.fail("This ground has insufficient observed open slope profiles. Select outdoor native terrain.")
 var offsets:Array=flat.keys();offsets.sort_custom(func(a,b):return flat[a]>flat[b])
 var by_profile:Dictionary={}
 for r in rows.values():
  var k:=str(r.z)
  if not by_profile.has(k):by_profile[k]=[]
  by_profile[k].append(r)
 return {"ok":true,"floor":family,"profiles":profiles,"rows":by_profile,"ground":g,"flat_refs":flat,"lawn_offset":offsets[0]}
static func _corners(vertices:Dictionary,p:Vector2i,base:int)->Array:
 var h:Array=[]
 for c:Vector2i in CORNERS:h.append(int(vertices.get(p+c,base)))
 return h
static func _profile(h:Array)->Array:
 return h.map(func(v):return v-h.min())
static func footprint(features:Array,style:Dictionary,base:int,dims:Vector2i)->Dictionary:
 if not style.get("ok",false):return C.fail("Select a native open terrain style.")
 if features.is_empty() or features.size()>24:return C.fail("Add 1-24 hill or valley features.")
 var inputs:Array=[];var lo:=Vector2i(999,999);var hi:=Vector2i(-999,-999);var pins:Dictionary={}
 for f in features:
  var center:Vector2i=f.get("center",Vector2i(-1,-1));var radii:Vector2i=f.get("radius",Vector2i.ZERO);var rise:int=f.get("rise",0);var angle:=deg_to_rad(float(f.get("angle",0.0)))
  if center.x<2 or center.y<2 or center.x>=dims.x-2 or center.y>=dims.y-2 or radii.x<3 or radii.y<3 or radii.x>60 or radii.y>60 or rise==0 or absi(rise)>64:return C.fail("Each feature needs an interior center, radii 3-60 and signed nonzero rise up to 64.")
  var extent:=Vector2i(ceili(sqrt(pow(radii.x*cos(angle),2)+pow(radii.y*sin(angle),2))),ceili(sqrt(pow(radii.x*sin(angle),2)+pow(radii.y*cos(angle),2))))
  if (center-extent).x<1 or (center-extent).y<1 or (center+extent).x>dims.x-1 or (center+extent).y>dims.y-1:return C.fail("Feature ellipse extends outside the interior canvas.")
  lo=lo.min(center-extent);hi=hi.max(center+extent)
  inputs.append({"center":Vector2(center),"radii":Vector2(radii),"rise":rise,"angle":angle});pins[center]=true
 if (hi.x-lo.x+1)*(hi.y-lo.y+1)>12000:return C.fail("Plan covers too much canvas; split it into smaller landscapes.")
 var vertices:Dictionary={};var cells:Dictionary={}
 for y in range(lo.y,hi.y+1):
  for x in range(lo.x,hi.x+1):
   var p:=Vector2i(x,y);var value:=0.0
   for f in inputs:
    var q:Vector2=(Vector2(p)-f.center).rotated(-float(f.angle))/f.radii
    var r:=q.length()
    if r<1:value+=float(f.rise)*(0.5+0.5*cos(r*PI))
   var h:=base+roundi(value)
   if h< -128 or h>127:return C.fail("Combined contours exceed the signed native height range.")
   vertices[p]=h
   if h!=base:
    for c:Vector2i in CORNERS:cells[p-c]=true
 if cells.is_empty() or cells.size()>4500:return C.fail("Landscape must change 1-4500 terrain cells.")
 for p:Vector2i in cells:
  if p.x<1 or p.y<1 or p.x>=dims.x-1 or p.y>=dims.y-1:return C.fail("Raised or lowered corners reach the map border.")
 var profiles:Dictionary=style.profiles;var original:=vertices.duplicate();var keys:Array=vertices.keys()
 keys.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
 var corrected:=0
 for sweep in 12:
  var order:=keys.duplicate()
  if sweep%2:order.reverse()
  var changed:=0
  for p:Vector2i in order:
   if pins.has(p):continue
   var neighbors:Array[Vector2i]=[]
   for c:Vector2i in CORNERS:
    if cells.has(p-c):neighbors.append(p-c)
   if neighbors.size()!=4:continue
   var previous:int=vertices[p];var winner:=previous;var best:=INF
   for value in range(maxi(-128,int(original[p])-1),mini(127,int(original[p])+1)+1):
    vertices[p]=value;var score:=0.0;var legal:=true
    for n in neighbors:
     var z:=_profile(_corners(vertices,n,base))
     if z.max()>3:legal=false;break
     if not profiles.has(str(z)):score+=1.0
    if not legal:continue
    score+=0.07*absf(value-int(original[p]))
    if score<best or (is_equal_approx(score,best) and value==previous):best=score;winner=value
   vertices[p]=winner;changed+=int(winner!=previous)
  if changed==0:break
 for p in vertices:corrected+=int(vertices[p]!=original[p])
 var patch:Dictionary={};var histogram:Dictionary={};var minimum:=base;var maximum:=base
 for p:Vector2i in cells:
  var h:=_corners(vertices,p,base);var z:=_profile(h);var grade:int=z.max()
  if grade>3:return C.fail("Open slope at %s exceeds 3 units. Widen the feature or reduce its rise/depth."%p)
  if not profiles.has(str(z)):return C.fail("No exact native open profile %s at %s. Adjust shape or choose another material."%[z,p])
  histogram[grade]=int(histogram.get(grade,0))+1;minimum=mini(minimum,h.min());maximum=maxi(maximum,h.max())
  patch[p]={"corners":h,"solid":0,"restore":false}
 return {"ok":true,"cells":cells,"patch":patch,"histogram":histogram,"min":minimum,"max":maximum,"corrected":corrected}
static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,style:Dictionary,features:Array)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open a custom AREA200 draft first.")
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var layout:=C.Blank.layout(doc,source);layout.bundle=before.bundle
 var base:int=doc.get("void_height",doc.get("base_height",0))
 var plan:=footprint(features,style,base,Vector2i(layout.width,layout.height))
 if not plan.ok:return plan
 if P._protected(doc,plan.cells):return C.fail("Landscape intersects a protected object, spawn, exit or interaction.")
 var refs:Dictionary={}
 for r in doc.get("borrowed_tiles",[]):refs[Vector2i(r.x,r.y)]=r
 for p:Vector2i in plan.cells:
  var c:=C.cell(layout,p.x,p.y)
  if c.tile:
   var r:Dictionary=refs.get(p,{})
   if c.code!=0 or c.corners!=[base,base,base,base] or int(r.get("area",-1))!=int(donor.area) or not style.flat_refs.has(int(r.get("offset",-1))):return C.fail("Use blank or selected-material flat ground; existing relief and unrelated terrain are protected.")
 var keys:Array=plan.cells.keys();keys.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
 var chosen:Dictionary={};var choices:Dictionary={};var g:G=style.ground
 for p:Vector2i in keys:choices[p]=style.rows[str(_profile(plan.patch[p].corners))]
 for sweep in 4:
  var order:=keys.duplicate()
  if sweep%2:order.reverse()
  for p:Vector2i in order:
   var best:=INF
   for r in choices[p]:
    var score:=-log(1.0+float(r.count))*0.06
    for dir in 4:
     var q:Vector2i=p+G.DIRS[dir]
     if not chosen.has(q):continue
     var other:Dictionary=chosen[q];var edge:Vector3=g.arts[r.art].edges[dir];var opposite:Vector3=g.arts[other.art].edges[(dir+2)%4]
     score+=edge.distance_to(opposite)*0.45
     if g._observed[r.art].has(other.art*4+dir):score-=0.07
    if score<best:best=score;chosen[p]=r
 var batches:Dictionary={}
 for p:Vector2i in keys:
  var off:int=chosen[p].offset
  if not batches.has(off):batches[off]=[]
  batches[off].append(p)
 var out:=doc.duplicate(true)
 for off in batches:
  var batch:Array[Vector2i]=[];batch.assign(batches[off]);var ink:=C.paint_borrowed_tiles(out,source,batch,donor,int(off))
  if not ink.ok:return ink
  out=ink.document
 var shaped:=C.Blank.set_cell_relief_patch(out,source,plan.patch,true)
 if not shaped.ok:return shaped
 var final:=C.materialize(shaped.document,source)
 if not final.ok:return final
 if final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams:return C.fail("Landscape introduces a missing edge material or unsafe seam.")
 return {"ok":true,"document":C.Blank.canonical(shaped.document),"plan":plan,"rows":chosen,"exact":plan.cells.size(),"variants":batches.size()}
