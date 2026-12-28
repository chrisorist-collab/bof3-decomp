extends RefCounted
## Independently authored cardinal switchbacks with level turning landings.
const C:=preload("res://area_codec.gd")
const S:=preload("res://woodland_source.gd")
const P:=preload("res://room_builder.gd")
const G:=preload("res://native_ground_palette.gd")
const CORNERS:=[Vector2i.ZERO,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.ONE]
static func footprint(points:Array[Vector2i],radius:int,rise:int,style:Dictionary,base:int)->Dictionary:
 if points.size()<2 or points.size()>65 or radius<1 or radius>3:return C.fail("Use 2-65 cardinal points and trail radius 1-3.")
 var step:int=style.step;var bank:int=style.outer
 if rise%step!=0 or base+rise>127 or base+rise< -128:return C.fail("Choose a signed rise in native %d-unit steps within elevation bounds."%step)
 var courses:=0
 for i in range(1,points.size()):
  var dv:=points[i]-points[i-1];var span:=absi(dv.x)+absi(dv.y)
  if (dv.x!=0 and dv.y!=0) or span<=2*radius+1 or span>128:return C.fail("Each trail segment must be cardinal and longer than its two landings.")
  courses+=span-2*radius-1
 if absi(rise)>courses*step:return C.fail("Not enough straight courses for the requested native grade.")
 var seed:Dictionary={};var route:Dictionary={};var z:=base;var cursor:=0
 for i in points.size():
  var p:=points[i]
  for y in range(-radius,radius+1):
   for x in range(-radius,radius+1):
    var q:=p+Vector2i(x,y)
    if route.has(q):return C.fail("Trail landings overlap or retrace the route.")
    route[q]=true
    for c:Vector2i in CORNERS:
     if seed.has(q+c) and seed[q+c]!=z:return C.fail("Turning landings have conflicting elevations.")
     seed[q+c]=z
  if i==points.size()-1:break
  var diff:=points[i+1]-p;var span:=absi(diff.x)+absi(diff.y);var dir:=Vector2i(signi(diff.x),signi(diff.y));var cross:=Vector2i(-dir.y,dir.x)
  for j in range(radius+1,span-radius):
   var next:=z+signi(rise)*step*(floori(float((cursor+1)*absi(rise)/step)/courses)-floori(float(cursor*absi(rise)/step)/courses));cursor+=1
   for lane in range(-radius,radius+1):
    var q:=p+dir*j+cross*lane
    if route.has(q):return C.fail("Trail segments overlap or retrace the route.")
    route[q]=true
    for c:Vector2i in CORNERS:
     var k:int=c.x if dir.x>0 else (1-c.x if dir.x<0 else (c.y if dir.y>0 else 1-c.y));var h:=z if k==0 else next
     if seed.has(q+c) and seed[q+c]!=h:return C.fail("Adjacent trail courses conflict.")
     seed[q+c]=h
   z=next
  if route.size()>1200:return C.fail("Use up to 1200 open trail cells per stroke.")
 var vertices:Dictionary=seed.duplicate();var reach:=ceili(float(absi(rise))/bank)
 for p:Vector2i in seed:
  for dy in range(-reach,reach+1):
   for dx in range(-reach,reach+1):
    var q:=p+Vector2i(dx,dy);var d:=maxi(absi(dx),absi(dy))
    if rise>=0:vertices[q]=maxi(int(vertices.get(q,base)),maxi(base,int(seed[p])-bank*d))
    else:vertices[q]=mini(int(vertices.get(q,base)),mini(base,int(seed[p])+bank*d))
 for p in seed:
  if vertices[p]!=seed[p]:return C.fail("Switchbacks are too close for their elevation difference; widen the turn spacing.")
 var cells:Dictionary=route.duplicate();var patch:Dictionary={};var labels:Dictionary={}
 for p:Vector2i in vertices:
  if vertices[p]==base:continue
  for c:Vector2i in CORNERS:cells[p-c]=true
 if cells.size()>4500:return C.fail("Choose a smaller trail rise or footprint.")
 for p:Vector2i in cells:
  var heights:Array=[];var wanted:Array=[]
  for c:Vector2i in CORNERS:
   heights.append(int(vertices.get(p+c,base)))
   wanted.append(style.floor if seed.has(p+c) else (style.lawn if vertices.get(p+c,base)==base else style.rock))
  var open:=route.has(p)
  if open:wanted=[style.floor,style.floor,style.floor,style.floor]
  if heights.max()-heights.min()>(step if open else bank):return C.fail("Trail exceeds native measured grades.")
  patch[p]={"corners":heights,"solid":int(not open),"restore":false};labels[p]=wanted
 return {"ok":true,"floor":route,"cells":cells,"patch":patch,"labels":labels,"base":base,"end":z,"courses":courses}
static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,family:int,points:Array[Vector2i],radius:int,rise:int)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open a custom AREA200 draft first.")
 var style:=S.learn(donor,family)
 if not style.ok:return style
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var layout:=C.Blank.layout(doc,source);layout.bundle=before.bundle
 var base:int=doc.get("void_height",doc.get("base_height",0))
 var plan:=footprint(points,radius,rise,style,base)
 if not plan.ok:return plan
 if P._protected(doc,plan.cells):return C.fail("Trail intersects an existing object, spawn, exit or interaction.")
 for p:Vector2i in plan.cells:
  if p.x<1 or p.y<1 or p.x>=layout.width-1 or p.y>=layout.height-1:return C.fail("Trail and banks exceed the interior canvas.")
  var c:=C.cell(layout,p.x,p.y)
  if c.tile and (c.code!=0 or c.corners!=[base,base,base,base]):return C.fail("Build on blank or level open ground; existing relief and blocked cells are protected.")
 var rows:Dictionary={};var choices:Dictionary={};var cache:Dictionary={};var g:G=style.ground
 var keys:Array=plan.cells.keys();keys.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
 for p:Vector2i in keys:
  var h:Array=plan.patch[p].corners;var wanted:Array=plan.labels[p];var open:bool=plan.floor.has(p)
  var key:=str([h,wanted,open])
  if not cache.has(key):cache[key]=S.candidates(style,h,open,wanted)
  var options:Array=cache[key]
  if options.is_empty():return C.fail("No oriented native trail/bank art at %s (profile %s)."%[p,h])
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
 var batches:Dictionary={};var exact:=0;var approx:=0
 for p:Vector2i in keys:
  var r:Dictionary=rows[p]
  if not batches.has(r.offset):batches[r.offset]=[]
  batches[r.offset].append(p)
  if not plan.floor.has(p):
   if r.error==0:exact+=1
   else:approx+=1
 var out:=doc.duplicate(true)
 for offset in batches:
  var points_batch:Array[Vector2i]=[];points_batch.assign(batches[offset])
  var painted:=C.paint_borrowed_tiles(out,source,points_batch,donor,int(offset))
  if not painted.ok:return painted
  out=painted.document
 var shaped:=C.Blank.set_cell_relief_patch(out,source,plan.patch,true)
 if not shaped.ok:return shaped
 var final:=C.materialize(shaped.document,source)
 if not final.ok:return final
 if final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams:return C.fail("Trail introduces a missing edge material or unsafe seam.")
 return {"ok":true,"document":C.Blank.canonical(shaped.document),"plan":plan,"style":style,"rows":rows,"walk":plan.floor.size(),"exact":exact,"approximate":approx,"variants":batches.size()}
