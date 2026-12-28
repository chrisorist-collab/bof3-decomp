extends RefCounted
## Independent stone terrace with an source-qualified walkable access ramp.
const C:=preload("res://area_codec.gd")
const S:=preload("res://stone_platform_source.gd")
const H:=preload("res://hedge_source.gd")
const B:=preload("res://hedge_builder.gd")
const P:=preload("res://room_builder.gd")
const F:=preload("res://cliff_builder.gd")
const Rail:=preload("res://fence_builder.gd")
static func footprint(anchor:Vector2i,width:int,depth:int,access:int,style:Dictionary,direction:int=0)->Dictionary:
 if not style.ok:return style
 if not style.ramps.has(direction):return C.fail("No native access evidence for this direction.")
 var span:=depth if direction==0 else width
 if width<3 or width>24 or depth<3 or depth>24 or access<1 or access>mini(span,6):return C.fail("Choose platform width/depth 3-24 and access width 1-6.")
 var deck:Dictionary={};var ramp:Dictionary={};var cells:Dictionary={};var approach:Dictionary={}
 for y in depth:
  for x in width:
   var p:=anchor+Vector2i(x,y);deck[p]=true;cells[p]=true
 var n:int=style.ramps[direction].parts.size();var inset:int=(span-access)/2
 for lane in access:
  for course in n:
   var p:=anchor+(Vector2i(width+course,inset+lane) if direction==0 else Vector2i(inset+lane,-1-course))
   ramp[p]=Vector2i(course,lane);cells[p]=true
  approach[anchor+(Vector2i(width+n,inset+lane) if direction==0 else Vector2i(inset+lane,-1-n))]=true
 return {"ok":true,"deck":deck,"ramp":ramp,"cells":cells,"approach":approach,"access":access,"direction":direction,"inset":inset}
static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,family:int,anchor:Vector2i,width:int,depth:int,access:int,direction:int=0,railings:bool=false,paved:bool=false)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open an authored custom AREA200 draft first.")
 var style:=S.learn(donor,family);var plan:=footprint(anchor,width,depth,access,style,direction)
 if not plan.ok:return plan
 if paved and not style.paved_roles.has(direction):return C.fail("This native ramp has no matching complete paved terrace cap and retaining faces.")
 var roles:Dictionary=style.paved_roles[direction] if paved else style.roles
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var old:=C.Blank.layout(doc,source);old.bundle=before.bundle
 if P._protected(doc,plan.cells):return C.fail("Platform overlaps protected map content.")
 var refs:Dictionary={}
 for row in doc.get("borrowed_tiles",[]):refs[Vector2i(row.x,row.y)]=row
 var base:=0;var top:=0
 for p:Vector2i in plan.cells:
  if p.x<2 or p.y<2 or p.x>=old.width-2 or p.y>=old.height-2:return C.fail("Platform, access and lawn margin must fit inside canvas.")
 base=C.cell(old,anchor.x,anchor.y).corners[0];top=base+style.height
 if top>127 or base< -128:return C.fail("Platform exceeds native signed elevation range.")
 var ring:Dictionary={}
 for p:Vector2i in plan.cells:
  for dy in range(-1,2):
   for dx in range(-1,2):
    var q:=p+Vector2i(dx,dy)
    if not plan.cells.has(q):ring[q]=true
 for p:Vector2i in plan.cells:
  var c:=C.cell(old,p.x,p.y);var r:Dictionary=refs.get(p,{})
  if not c.tile or c.code!=0 or c.corners!=[base,base,base,base] or not B._ref(r,donor) or not style.wall.ground_offsets.has(int(r.get("offset",-1))):return C.fail("Prepare a level related native lawn; unrelated geometry and art are protected.")
 for p:Vector2i in ring:
  var c:=C.cell(old,p.x,p.y)
  if not c.tile or c.code!=0 or c.corners!=[base,base,base,base]:return C.fail("Keep a level open margin around the platform and ramp.")
 var parts:Dictionary={};var patch:Dictionary={};var batches:Dictionary={}
 for p:Vector2i in plan.deck:
  var role:=0
  for side in [1,2]:
   var q:=p+(Vector2i.DOWN if side==1 else Vector2i.RIGHT)
   if not plan.cells.has(q):role|=side
  parts[p]=S.part(roles[role],p.x+p.y,donor);patch[p]=B._flat(top,false)
 for p:Vector2i in plan.ramp:
  var idx:Vector2i=plan.ramp[p];var ramp_style:Dictionary=style.ramps[direction];var r:Dictionary=ramp_style.parts[idx.x]
  parts[p]=r if idx.y==access-1 else r.interior
  var hi:int=top-idx.x*ramp_style.grade;var lo:int=hi-ramp_style.grade
  patch[p]={"corners":[hi,lo,hi,lo] if direction==0 else [lo,lo,hi,hi],"solid":0,"restore":false}
 for p:Vector2i in parts:
  var offset:int=parts[p].cap
  if not batches.has(offset):batches[offset]=[]
  batches[offset].append(p)
 for p:Vector2i in ring:
  var r:Dictionary=refs.get(p,{})
  if not B._ref(r,donor) or not style.wall.ground_offsets.has(int(r.get("offset",-1))) or P._protected(doc,{p:true}):continue
  var sh:=H.shade(style.wall,B._shadow_mask(plan.cells,p))
  if sh.is_empty():continue
  if not batches.has(sh.offset):batches[sh.offset]=[]
  batches[sh.offset].append(p)
 var out:=doc.duplicate(true)
 for offset in batches:
  var points:Array[Vector2i]=[];points.assign(batches[offset])
  var painted:=C.paint_borrowed_tiles(out,source,points,donor,int(offset))
  if not painted.ok:return painted
  out=painted.document
 var shaped:=C.Blank.set_cell_relief_patch(out,source,patch,true)
 if not shaped.ok:return shaped
 out=shaped.document
 var mid:=C.materialize(out,source)
 if not mid.ok:return mid
 var dims:=C.Blank.dimensions(out,source);var walls:Dictionary={}
 for r in out.get("wall_tiles",[]):walls[Vector3i(r.x,r.y,r.side)]=r
 var faces:=0;var slope_faces:=0
 for p:Vector2i in parts:
  for side in [1,2]:
   if not C.Records.edge(mid.bundle,dims.x,dims.y,p.x,p.y,side==2):continue
   var r:Dictionary=parts[p];var offset:int=r.south if side==1 else r.east;var profile:Vector2i=r.s if side==1 else r.e
   var actual:=F.profile(mid.bundle,dims.x,dims.y,p,side)
   if offset<0 or profile!=actual:return C.fail("No exact source stone fascia for edge %s %s."%[p,actual])
   walls[Vector3i(p.x,p.y,side)]={"x":p.x,"y":p.y,"side":side,"area":donor.area,"offset":offset,"source_sha256":donor.source_sha256};faces+=1
   if plan.ramp.has(p):slope_faces+=1
 if not walls.is_empty():out.wall_tiles=walls.values()
 var final:=C.materialize(out,source)
 if not final.ok:return final
 if final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams:return C.fail("Platform would introduce missing faces or unsafe terrain seams.")
 var rails:Dictionary={}
 if railings:
  var route:=rail_plan(anchor,width,depth,plan)
  if not route.ok:return route
  var storage:Dictionary={}
  for row in route.edges:
   if not row.gap:storage[Vector2i(row.edge.x,row.edge.y)]=true
  if P._protected(doc,storage):return C.fail("Perimeter rail storage overlaps protected map content.")
  var learned:=Rail.learn(donor)
  if not learned.ok:return learned
  var family_id:=-1
  for rail_style in learned.styles:
   if rail_style.axes.has_all([0,1]) and not rail_style.corner.is_empty():family_id=rail_style.family;break
  if family_id<0:return C.fail("No matching native two-axis rail style and corner.")
  rails=Rail.apply(out,source,route.points,donor,family_id,route.gap_start,access,true)
  if not rails.ok:return rails
  out=rails.document
  var checked:=C.materialize(out,source)
  if not checked.ok:return checked
  var layout:=C.Blank.layout(out,source);layout.bundle=checked.bundle
  # Verify actual emitted quad bases and heights rather than assuming a
  # lower storage cell ever owns the high platform's rail.
  var expected:Dictionary={}
  for edge:Vector3i in rails.created:expected[edge]=true
  for row in C.Records.scan(layout).records:
   if row.op<63 or row.op>74:continue
   for quad in C.Records.quads(layout,row):
    var v:Array=quad.vertices
    if v.size()!=4:continue
    var a:=Vector2i(roundi(v[2].x),roundi(v[2].y));var b:=Vector2i(roundi(v[3].x),roundi(v[3].y));var delta:=b-a;var p:=a.min(b)
    var edge:=Vector3i(p.x,p.y,0 if delta.x else 1)
    if not expected.has(edge):continue
    if v[2].z!=top or v[3].z!=top or v[0].z!=top+8 or v[1].z!=top+8:return C.fail("Native rail does not sit on the upper terrace.")
    expected.erase(edge)
  if not expected.is_empty():return C.fail("Missing compiled native upper rail segments.")
 return {"ok":true,"document":C.Blank.canonical(out),"style":style,"plan":plan,"parts":parts,"base":base,"top":top,"faces":faces,"slope_faces":slope_faces,"rails":rails,"paved":paved,"deck_family":style.paved_families[direction] if paved else family}
static func rail_plan(anchor:Vector2i,width:int,depth:int,plan:Dictionary)->Dictionary:
 var points:Array[Vector2i]=[anchor,anchor+Vector2i(width,0),anchor+Vector2i(width,depth),anchor+Vector2i(0,depth),anchor]
 var start:int=plan.inset+(width if plan.direction==0 else 0)
 var route:=Rail.plan(points,start,plan.access)
 if route.ok:route.points=points;route.gap_start=start
 return route
