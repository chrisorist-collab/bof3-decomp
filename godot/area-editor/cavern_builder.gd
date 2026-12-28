extends RefCounted
## Independent winding excavation: a single welded corner field with level
## walkable interior, two source-measured rocky grades and a solid dark cap.
const C:=preload("res://area_codec.gd")
const S:=preload("res://cavern_source.gd")
const P:=preload("res://room_builder.gd")
const G:=preload("res://native_ground_palette.gd")
const CORNERS:=[Vector2i.ZERO,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.ONE]
static func footprint(points:Array[Vector2i],radius:int,cap_width:int,style:Dictionary,top:int)->Dictionary:
 if points.size()<2 or points.size()>65 or radius<1 or radius>6 or cap_width<1 or cap_width>3:return C.fail("Use 2-65 path points, corridor radius 1-6, dark cap width 1-3.")
 var depth:int=style.inner+style.outer
 if top>127 or top-depth< -128:return C.fail("The excavated floor exceeds signed native elevation.")
 var floor_cells:Dictionary={};var vertex:Dictionary={};var cells:Dictionary={};var patch:Dictionary={};var layers:Dictionary={}
 for i in range(1,points.size()):
  var a:=points[i-1];var b:=points[i];var span:=maxi(absi(b.x-a.x),absi(b.y-a.y))
  if span<1 or span>128:return C.fail("Choose distinct, nearby corridor points.")
  for s in range(span+1):
   var p:=Vector2i(Vector2(a).lerp(Vector2(b),float(s)/span).round())
   for dy in range(-radius,radius+1):
    for dx in range(-radius,radius+1):
     if dx*dx+dy*dy<=radius*radius:floor_cells[p+Vector2i(dx,dy)]=true
   if floor_cells.size()>1200:return C.fail("Use up to 1200 open cells per cavern stroke.")
 var reach:=2+cap_width
 for p:Vector2i in floor_cells:
  for dy in range(-reach,reach+1):
   for dx in range(-reach,reach+1):cells[p+Vector2i(dx,dy)]=true
  for corner:Vector2i in CORNERS:
   var at:=p+corner
   for dy in range(-3,4):
    for dx in range(-3,4):
     var q:=at+Vector2i(dx,dy);var d:=maxi(absi(dx),absi(dy))
     vertex[q]=mini(int(vertex.get(q,3)),d)
 if cells.size()>4500:return C.fail("Choose a smaller cavern stroke.")
 for p:Vector2i in cells:
  var z:Array=[];var labels:Array=[];var bands:Array=[]
  for d:Vector2i in CORNERS:
   var layer:int=vertex.get(p+d,3);bands.append(layer)
   z.append(top-depth if layer==0 else (top-int(style.outer) if layer==1 else top))
   labels.append(style.floor if layer==0 else (style.rock if layer<=2 else style.cap))
  var walk:=floor_cells.has(p)
  if walk:labels=[style.floor,style.floor,style.floor,style.floor]
  elif bands.min()<2:
   # The original steep exposure is predominantly rock. Only the shallow
   # foot blends with the floor, while the outer rock joins the dark cap.
   if bands.max()<2:labels=labels.map(func(v):return style.floor if v==style.floor else style.rock)
   else:labels=labels.map(func(v):return style.rock if v!=style.floor else style.floor)
  patch[p]={"corners":z,"solid":int(not walk),"restore":false}
  layers[p]=labels
 return {"ok":true,"floor":floor_cells,"cells":cells,"patch":patch,"labels":layers,"depth":depth,"top":top,"floor_z":top-depth}
static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,family:int,points:Array[Vector2i],radius:int,cap_width:int)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open a custom AREA200 draft first.")
 var style:=S.learn(donor,family)
 if not style.ok:return style
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var layout:=C.Blank.layout(doc,source);layout.bundle=before.bundle
 if points.is_empty():return C.fail("Draw a corridor first.")
 var top:int=doc.get("void_height",doc.get("base_height",0))
 var plan:=footprint(points,radius,cap_width,style,top)
 if not plan.ok:return plan
 if P._protected(doc,plan.cells):return C.fail("Cavern intersects an existing object, spawn, exit or interaction.")
 for p:Vector2i in plan.cells:
  if p.x<1 or p.y<1 or p.x>=layout.width-1 or p.y>=layout.height-1:return C.fail("Cavern and rock apron exceed the interior canvas.")
  var c:=C.cell(layout,p.x,p.y)
  if c.tile and (c.code!=0 or c.corners!=[top,top,top,top]):return C.fail("Carve the cavern on empty or level open ground; raised or blocked construction is protected.")
 var rows:Dictionary={};var choices:Dictionary={};var cache:Dictionary={};var g: G=style.ground
 var keys:Array=plan.cells.keys();keys.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
 for p:Vector2i in keys:
  var z:Array=plan.patch[p].corners;var labels:Array=plan.labels[p];var solid:=bool(plan.patch[p].solid)
  var key:=str([z,labels,solid])
  if not cache.has(key):cache[key]=S.candidates(style,z,solid,labels)
  var options:Array=cache[key]
  if options.is_empty():return C.fail("Unobserved oriented native cavern art at %s (profile %s)."%[p,z])
  choices[p]=options
 for sweep in 4:
  var order:=keys.duplicate()
  if sweep%2:order.reverse()
  for p:Vector2i in order:
   var best:=INF
   for r in choices[p]:
    var score:=float(r.mismatch)*0.65-log(1.0+float(r.count))*0.06
    var labels:Array=plan.labels[p]
    if labels.all(func(v):return v==style.cap) and r.z==[0,0,0,0]:
     if r.black:score-=2.0
     elif r.art>=0:score+=g.arts[r.art].mean.length()*4.0
    elif r.art>=0 and labels.has(style.cap):
     # Dark natural rock is preferred over brown timber strips which share
     # the broadly clustered dark-cap family.
     var mean:Vector3=g.arts[r.art].mean
     score+=maxf(0.0,mean.x-mean.z)*8.0
    for d in 4:
     var q:Vector2i=p+G.DIRS[d]
     if not rows.has(q):continue
     var other:Dictionary=rows[q]
     var edge:Vector3=Vector3.ZERO if r.art<0 else g.arts[r.art].edges[d]
     var opposite:Vector3=Vector3.ZERO if other.art<0 else g.arts[other.art].edges[(d+2)%4]
     score+=edge.distance_to(opposite)*0.45
     if r.art>=0 and other.art>=0 and g._observed[r.art].has(other.art*4+d):score-=0.07
    if score<best:best=score;rows[p]=r
 var batches:Dictionary={};var exact:=0;var approx:=0;var flat:=0
 for p:Vector2i in keys:
  var r:Dictionary=rows[p]
  if not batches.has(r.offset):batches[r.offset]=[]
  batches[r.offset].append(p)
  if plan.patch[p].corners.min()==plan.patch[p].corners.max():flat+=1
  elif r.error==0:exact+=1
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
 if final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams:return C.fail("Cavern would introduce an unresolved terrain seam or untextured edge.")
 return {"ok":true,"document":C.Blank.canonical(shaped.document),"plan":plan,"style":style,"rows":rows,"walk":plan.floor.size(),"rock":exact+approx,"exact":exact,"approximate":approx,"flat":flat,"variants":batches.size()}
