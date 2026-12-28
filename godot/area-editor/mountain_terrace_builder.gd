extends RefCounted
## Source-measured open terraces and connected, independently drawn access.
const C:=preload("res://area_codec.gd")
const G:=preload("res://native_ground_palette.gd")
const T:=preload("res://native_tiles.gd")
const V:=preload("res://cavern_source.gd")
const W:=preload("res://woodland_source.gd")
const P:=preload("res://room_builder.gd")
const CORNERS:=[Vector2i.ZERO,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.ONE]
const DIRS:=[Vector2i.UP,Vector2i.DOWN,Vector2i.LEFT,Vector2i.RIGHT]

static func learn(d:Dictionary,family:int)->Dictionary:
 if not d.get("ok",false):return C.fail("Select an original outdoor grass material.")
 var g:=G.new(d,T.new(d));var linked:=g.relief_style(family)
 if not linked.ok:return linked
 var profiles:Dictionary={};var rows:Dictionary={};var grass_rows:Dictionary={};var open_grades:Dictionary={};var solid_grades:Dictionary={}
 var flat_refs:Dictionary={};var rock:=-1;var best:=0
 for f:int in linked.families:
  if f==family:continue
  var n:int=linked.histogram.get(f,{}).get("steep_solid",0)
  if n>best:rock=f;best=n
 if rock<0:return C.fail("No linked native rock family.")
 for y in range(1,d.height-1):
  for x in range(1,d.width-1):
   var c:=C.cell(d,x,y);var labels:=g._material_labels(c.tile)
   if not c.tile or c.code not in [0,16] or labels.size()!=4 or not labels.all(func(v):return v in linked.families) or C.Records.wall_offset(d,x,y,false)>=0 or C.Records.wall_offset(d,x,y,true)>=0:continue
   var z:Array=c.corners.map(func(v):return v-c.corners.min());var offset:int=d.tiles+c.tile*4
   if not C.Borrow.validate(d,d.bundle.decode_u32(offset),true):continue
   var key:=str([c.code,z]);profiles[key]=int(profiles.get(key,0))+1
   var rk:=str([c.code,z,offset])
   if not rows.has(rk):rows[rk]={"solid":c.code==16,"z":z,"labels":labels,"offset":offset,"art":g.tile_art[c.tile],"count":0,"witness":Vector2i(x,y),"witness_z":c.corners[0]}
   rows[rk].count+=1
   var grade:int=z.max()
   if c.code==0 and labels==[family,family,family,family]:
    if grade==0:grass_rows[offset]=int(grass_rows.get(offset,0))+1;flat_refs[offset]=true
   if c.code==0 and grade>0 and W.oriented(grade).has(z):open_grades[grade]=int(open_grades.get(grade,0))+1
   if c.code==16 and grade>4 and W.oriented(grade).has(z):solid_grades[grade]=int(solid_grades.get(grade,0))+1
 var step:=0;var bank:=0;best=0
 for grade:int in open_grades:
  if grade<=2 and grade>step and W.oriented(grade).any(func(z):return profiles.has(str([0,z]))):step=grade;best=open_grades[grade]
 best=0
 for grade:int in solid_grades:
  if grade<=16 and solid_grades[grade]>best and W.oriented(grade).all(func(z):return profiles.has(str([16,z]))):bank=grade;best=solid_grades[grade]
 if step==0 or bank==0 or grass_rows.is_empty() or bank%step!=0:return C.fail("Selected terrain lacks supported native open and fully oriented solid grades.")
 var offsets:Array=grass_rows.keys();offsets.sort_custom(func(a,b):return grass_rows[a]>grass_rows[b])
 return {"ok":true,"floor":family,"rock":rock,"step":step,"outer":bank,"profiles":profiles,"rows":rows.values(),"ground":g,"lawn_offset":offsets[0],"flat_refs":flat_refs}

static func footprint(points:Array[Vector2i],route:Array[Vector2i],radius:int,rise:int,shelf_rise:int,shelf_width:int,landing:int,style:Dictionary,base:int)->Dictionary:
 var step:int=style.step;var bank:int=style.outer
 if points.size()<3 or points.size()>65 or route.size()!=3 or radius<1 or radius>3 or shelf_width<2 or shelf_width>8 or landing<2 or landing>8:return C.fail("Use a summit polygon, three access anchors, and a broad middle landing.")
 if shelf_rise<bank or rise<=shelf_rise or rise%bank!=0 or shelf_rise%bank!=0 or base+rise>127 or base< -128:return C.fail("Choose increasing shelf/summit heights in native bank increments.")
 var poly:=PackedVector2Array()
 for p in points:
  if p.x<1 or p.y<1 or p.x>250 or p.y>250:return C.fail("Summit points must be inside the map.")
  poly.append(Vector2(p))
 if Geometry2D.triangulate_polygon(poly).is_empty():return C.fail("Draw a valid simple summit outline.")
 for i in points.size():
  if points[i]==points[(i+1)%points.size()]:return C.fail("Remove duplicate summit corners.")
  for j in range(i+2,points.size()):
   if i==0 and j==points.size()-1:continue
   if Geometry2D.segment_intersects_segment(poly[i],poly[(i+1)%poly.size()],poly[j],poly[(j+1)%poly.size()])!=null:return C.fail("Summit outline must not cross itself.")
 for p in route:
  if p.x<1 or p.y<1 or p.x>250 or p.y>250:return C.fail("Access anchors must be inside the map.")
 var start:=route[0];var middle:=route[1];var end:=route[2];var dv:=end-start;var direction:=Vector2i(signi(dv.x),signi(dv.y))
 var length:=absi(dv.x)+absi(dv.y);var mid:=absi(middle.x-start.x)+absi(middle.y-start.y)
 var lower:=shelf_rise/step;var upper:=(rise-shelf_rise)/step
 var grade_profile:Array=[]
 for c:Vector2i in CORNERS:
  var k:int=c.x if direction.x>0 else (1-c.x if direction.x<0 else (c.y if direction.y>0 else 1-c.y))
  grade_profile.append(k*step)
 if not style.profiles.has(str([0,grade_profile])):return C.fail("This terrain has no exact native %d-unit access grade in the selected direction."%step)
 if (dv.x!=0 and dv.y!=0) or direction==Vector2i.ZERO or middle!=start+direction*mid or length>128 or mid-lower<2 or mid+landing+upper>length-1:return C.fail("The three access anchors must be cardinal, with enough courses for both climbs and flat landings.")
 var top:Dictionary={};var distances:Dictionary={};var vertices:Dictionary={};var open_ramp:Dictionary={};var seed:Dictionary={};var cells:Dictionary={}
 var lo:=points[0];var hi:=points[0]
 for p in points:lo=lo.min(p);hi=hi.max(p)
 if (hi.x-lo.x)*(hi.y-lo.y)>4500:return C.fail("Summit outline is too large.")
 for y in range(lo.y,hi.y):
  for x in range(lo.x,hi.x):
   var p:=Vector2i(x,y)
   if Geometry2D.is_point_in_polygon(Vector2(p)+Vector2(0.5,0.5),poly):
    top[p]=true
    for c:Vector2i in CORNERS:distances[p+c]=0
 if top.is_empty() or not top.has(end):return C.fail("End the access lane inside the summit outline.")
 var upper_courses:int=(rise-shelf_rise)/bank;var reach:int=upper_courses+shelf_width-1+shelf_rise/bank
 for p:Vector2i in distances.keys():
  for dy in range(-reach-1,reach+2):
   for dx in range(-reach-1,reach+2):
    var q:=p+Vector2i(dx,dy);var dist:=maxi(absi(dx),absi(dy));distances[q]=mini(int(distances.get(q,999)),dist)
 for p:Vector2i in distances:
  var dist:int=distances[p]
  vertices[p]=base+maxi(0,rise-bank*dist) if dist<upper_courses else base+maxi(0,shelf_rise-bank*maxi(0,dist-(upper_courses+shelf_width-1)))
 var cross:=Vector2i(-direction.y,direction.x);var z:=base
 for j in range(length+1):
  var next:=z+(step if (j>=mid-lower and j<mid) or (j>=mid+landing and j<mid+landing+upper) else 0)
  for lane in range(-radius,radius+1):
   var p:=start+direction*j+cross*lane;open_ramp[p]=true
   for c:Vector2i in CORNERS:
    var k:int=c.x if direction.x>0 else (1-c.x if direction.x<0 else (c.y if direction.y>0 else 1-c.y))
    seed[p+c]=z if k==0 else next
  z=next
 var cut:Dictionary={};var raised:Dictionary={};var envelope:=ceili(float(rise)/bank)
 for p:Vector2i in seed:
  for y in range(-envelope,envelope+1):
   for x in range(-envelope,envelope+1):
    var q:=p+Vector2i(x,y);var distance:=maxi(absi(x),absi(y));cut[q]=mini(int(cut.get(q,127)),int(seed[p])+bank*distance);raised[q]=maxi(int(raised.get(q,-128)),int(seed[p])-bank*distance)
 for p in cut:
  if raised[p]>cut[p]:return C.fail("Access grade conflicts with nearby terrain.")
  vertices[p]=clampi(int(vertices.get(p,base)),int(raised[p]),int(cut[p]))
 for p in seed:
  if vertices[p]!=seed[p]:return C.fail("Access grade conflicts.")
 for p:Vector2i in vertices:
  if vertices[p]!=base:
   for c:Vector2i in CORNERS:cells[p-c]=true
 for p in open_ramp:cells[p]=true
 if cells.size()>4500:return C.fail("Terrace footprint exceeds 4500 cells.")
 var profiles:Dictionary=style.profiles;var pins:Dictionary=seed.duplicate()
 for p:Vector2i in top:
  if DIRS.all(func(v):return top.has(p+v)):
   for c:Vector2i in CORNERS:pins[p+c]=vertices.get(p+c,base+rise)
 var original:Dictionary=vertices.duplicate();var keys:Array=vertices.keys();keys.sort_custom(func(x,y):return x.y<y.y or (x.y==y.y and x.x<y.x))
 for sweep in 6:
  var order:=keys.duplicate()
  if sweep%2:order.reverse()
  for p:Vector2i in order:
   if pins.has(p):continue
   var relevant:Array[Vector2i]=[];var eligible:=true;var flat:=true
   for c:Vector2i in CORNERS:
    var q:=p-c
    if not cells.has(q):eligible=false;break
    relevant.append(q)
    var h:Array=[]
    for k:Vector2i in CORNERS:h.append(int(vertices.get(q+k,base)))
    if h.min()!=h.max():flat=false
   if not eligible or flat:continue
   var prev:int=vertices[p];var score_best:=INF;var winner:=prev
   for value in range(maxi(base,int(original[p])-2*step),mini(base+rise,int(original[p])+2*step)+1,step):
    vertices[p]=value;var score:=0.0;var ok:=true
    for q in relevant:
     var h:Array=[]
     for c:Vector2i in CORNERS:h.append(int(vertices.get(q+c,base)))
     var rel:=h.map(func(v):return v-h.min());var span:int=rel.max();var solid:=not open_ramp.has(q) and span>0
     if span>(bank if solid else step):ok=false;break
     var key:=str([16 if solid else 0,rel]);score+=0.0 if profiles.has(key) else 1.0
    if not ok:continue
    score+=absf(value-int(original[p]))*0.035
    if score<score_best or (is_equal_approx(score,score_best) and value==prev):score_best=score;winner=value
   vertices[p]=winner
 var patch:Dictionary={};var opened:Dictionary={};var summit:=0;var shelf:=0
 for p:Vector2i in cells:
  var h:Array=[]
  for c:Vector2i in CORNERS:h.append(int(vertices.get(p+c,base)))
  var rel:=h.map(func(v):return v-h.min());var span:int=rel.max();var solid:=not open_ramp.has(p) and span>0
  if span>(bank if solid else step):return C.fail("Terrace exceeds native grade.")
  if not solid:
   if not profiles.has(str([0,rel])):return C.fail("No exact native open grade for access.")
   opened[p]=true;summit+=int(h==[base+rise,base+rise,base+rise,base+rise]);shelf+=int(h==[base+shelf_rise,base+shelf_rise,base+shelf_rise,base+shelf_rise])
  patch[p]={"corners":h,"solid":int(solid),"restore":false}
 var connected:Dictionary={};var pending:Array[Vector2i]=[start]
 while not pending.is_empty():
  var p:Vector2i=pending.pop_back()
  if connected.has(p):continue
  connected[p]=true
  for dir in DIRS:
   var q:Vector2i=p+dir
   if opened.has(q) and not connected.has(q):pending.append(q)
 if connected.size()!=opened.size() or not connected.has(end) or summit<10 or shelf<10:return C.fail("Access must connect every terrace; move the middle landing or widen the shelf.")
 return {"ok":true,"cells":cells,"floor":opened,"patch":patch,"ramp":open_ramp,"summit":summit,"shelf":shelf,"end":base+rise}

static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,style:Dictionary,points:Array[Vector2i],route:Array[Vector2i],radius:int,rise:int,shelf_rise:int,shelf_width:int,landing:int)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open a custom AREA200 draft first.")
 if not style.get("ok",false):return C.fail("Select a supported native terrain material.")
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var layout:=C.Blank.layout(doc,source);layout.bundle=before.bundle
 var base:int=doc.get("void_height",doc.get("base_height",0))
 var plan:=footprint(points,route,radius,rise,shelf_rise,shelf_width,landing,style,base)
 if not plan.ok:return plan
 if P._protected(doc,plan.cells):return C.fail("Terrace intersects a protected object, spawn, exit or interaction.")
 var refs:Dictionary={}
 for r in doc.get("borrowed_tiles",[]):refs[Vector2i(r.x,r.y)]=r
 for p:Vector2i in plan.cells:
  if p.x<1 or p.y<1 or p.x>=layout.width-1 or p.y>=layout.height-1:return C.fail("Terrace exceeds interior canvas.")
  var c:=C.cell(layout,p.x,p.y)
  if c.tile:
   var r:Dictionary=refs.get(p,{})
   if c.code!=0 or c.corners!=[base,base,base,base] or int(r.get("area",-1))!=int(donor.area) or not style.flat_refs.has(int(r.get("offset",-1))):return C.fail("Build on blank or selected-material flat ground. Existing unrelated terrain is protected.")
 var rows:Dictionary={};var choices:Dictionary={};var cache:Dictionary={};var g:G=style.ground
 var keys:Array=plan.cells.keys();keys.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
 for p:Vector2i in keys:
  var h:Array=plan.patch[p].corners;var solid:bool=plan.patch[p].solid!=0
  var wanted:Array=[]
  for k in 4:wanted.append(style.rock if solid and h[k]>base else style.floor)
  var key:=str([h.map(func(v):return v-h.min()),solid,wanted])
  if not cache.has(key):cache[key]=V.candidates(style,h,solid,wanted)
  var options:Array=cache[key]
  if options.is_empty() or (not solid and options[0].error!=0):return C.fail("Missing oriented source art for %s."%p)
  choices[p]=options
 for sweep in 4:
  var order:=keys.duplicate()
  if sweep%2:order.reverse()
  for p:Vector2i in order:
   var best:=INF
   for r in choices[p]:
    var score:=float(r.mismatch)*0.65-log(1.0+float(r.count))*0.06
    for d in 4:
     var q:Vector2i=p+G.DIRS[d]
     if not rows.has(q):continue
     var other:Dictionary=rows[q]
     var edge:Vector3=g.arts[r.art].edges[d];var opposite:Vector3=g.arts[other.art].edges[(d+2)%4]
     score+=edge.distance_to(opposite)*0.45
     if g._observed[r.art].has(other.art*4+d):score-=0.07
    if score<best:best=score;rows[p]=r
 var batches:Dictionary={};var exact:=0;var approximate:=0
 for p:Vector2i in keys:
  var r:Dictionary=rows[p]
  if not batches.has(r.offset):batches[r.offset]=[]
  batches[r.offset].append(p)
  if r.error==0:exact+=1
  else:approximate+=1
 var out:=doc.duplicate(true)
 for off in batches:
  var batch:Array[Vector2i]=[];batch.assign(batches[off]);var ink:=C.paint_borrowed_tiles(out,source,batch,donor,int(off))
  if not ink.ok:return ink
  out=ink.document
 var shaped:=C.Blank.set_cell_relief_patch(out,source,plan.patch,true)
 if not shaped.ok:return shaped
 var final:=C.materialize(shaped.document,source)
 if not final.ok:return final
 if final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams:return C.fail("Terrace introduces missing walls or unsafe seams.")
 return {"ok":true,"document":C.Blank.canonical(shaped.document),"plan":plan,"rows":rows,"exact":exact,"approximate":approximate,"variants":batches.size()}
