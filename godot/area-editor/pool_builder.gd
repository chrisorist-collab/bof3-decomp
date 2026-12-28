extends RefCounted
## Construct a new recessed architectural basin on level authored ground.
## Original source supplies only observed stone cap, wall and water art.
const C:=preload("res://area_codec.gd")
const S:=preload("res://pool_source.gd")
const W:=preload("res://water_builder.gd")
const CN:=preload("res://composite_native.gd")
const M:=preload("res://native_mesh.gd")
const F:=preload("res://cliff_builder.gd")
static func footprint(anchor:Vector2i,shape:Dictionary)->Dictionary:
 var width:=int(shape.width);var height:=int(shape.height);var neck:=int(shape.get("neck",0));var inset:=int(shape.get("inset",0))
 if width<2 or width>16 or height<2 or height>16 or width%2 or height%2 or neck<0 or neck>=height or neck%2 or inset<0 or inset%2 or inset*2>=width or (neck==0)!=(inset==0):return C.fail("Use even basin dimensions (2-16), and an optional narrower even front section.")
 var wet:Dictionary={};var rim:Dictionary={};var planes:Array[Vector2i]=[]
 for y in range(0,height,2):
  var margin:=inset if y<neck else 0
  for x in range(margin,width-margin,2):
   var p:=anchor+Vector2i(x,y);planes.append(p)
   for dy in 2:
    for dx in 2:wet[p+Vector2i(dx,dy)]=true
 for p:Vector2i in wet:
  for dy in range(-1,2):
   for dx in range(-1,2):
    var at:=p+Vector2i(dx,dy)
    if not wet.has(at):rim[at]=S.role(at,wet)
 return {"ok":true,"wet":wet,"rim":rim,"planes":planes}
static func _protected(doc:Dictionary,all:Dictionary)->bool:
 if int(doc.get("target_area",-1))==200 and doc.get("design_override",false):return false
 for row in doc.get("new_exits",[])+doc.get("source_walk_cells",[])+doc.get("interactions",[])+doc.get("source_effect_refs",[]):
  if all.has(Vector2i(row.x,row.y)):return true
 for placed in doc.get("composites",[]):
  for p:Vector2i in CN.authored_cells(placed.template):
   if all.has(Vector2i(placed.x,placed.y)+M.rotate_xy(p,int(placed.template.facing))):return true
 var actors:Array=doc.get("source_actor_refs",[])+doc.get("inbound_links",[])
 var spawn:Dictionary=doc.get("spawn",{})
 if not spawn.is_empty():actors.append(spawn)
 for ref in actors:
  var p:=Vector2i(int(ref.x2)/2,int(ref.y2)/2)
  if all.has(p) or all.has(p+Vector2i.RIGHT):return true
 for ref in doc.get("source_width_regions",[]):
  var bounds:=Rect2i(int(ref.dx),int(ref.dy),int(ref.w),int(ref.h))
  for p:Vector2i in all:
   if bounds.has_point(p):return true
 return false
static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,anchor:Vector2i,shape:Dictionary)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open a custom AREA200 draft first.")
 var style:=S.learn(donor)
 if not style.ok:return style
 var route:=footprint(anchor,shape)
 if not route.ok:return route
 var all:Dictionary=route.wet.duplicate();all.merge(route.rim)
 if _protected(doc,all):return C.fail("Basin overlaps an existing object, spawn, interaction or authored navigation.")
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var layout:=C.Blank.layout(doc,source);layout.bundle=before.bundle
 var land:=999
 for p:Vector2i in all:
  if p.x<1 or p.y<1 or p.x>=layout.width-1 or p.y>=layout.height-1:return C.fail("Basin and complete stone rim must fit inside the painted map.")
  var c:=C.cell(layout,p.x,p.y)
  if c.code!=0 or not c.tile or c.corners.min()!=c.corners.max():return C.fail("Basin needs level open painted ground.")
  if land==999:land=c.corners[0]
  if c.corners[0]!=land:return C.fail("Basin must occupy a single level plaza.")
 var bed:=land-int(style.depth);var rim_z:=land+int(style.rim_rise)
 if bed< -128 or rim_z>127:return C.fail("Basin exceeds native signed height range.")
 var batches:Dictionary={};var patch:Dictionary={}
 batches[style.bed_offset]=[]
 for p:Vector2i in route.wet:
  batches[style.bed_offset].append(p);patch[p]={"corners":[bed,bed,bed,bed],"solid":1,"restore":false}
 for p:Vector2i in route.rim:
  var role:int=route.rim[p]
  if not style.caps.has(role):return C.fail("Source stone rim has no observed cap for this corner configuration.")
  var offset:int=style.caps[role]
  if not batches.has(offset):batches[offset]=[]
  batches[offset].append(p);patch[p]={"corners":[rim_z,rim_z,rim_z,rim_z],"solid":1,"restore":false}
 var out:=doc.duplicate(true)
 for offset in batches:
  var cells:Array[Vector2i]=[];cells.assign(batches[offset])
  var painted:=C.paint_borrowed_tiles(out,source,cells,donor,offset)
  if not painted.ok:return painted
  out=painted.document
 var shaped:=C.Blank.set_cell_relief_patch(out,source,patch,true)
 if not shaped.ok:return shaped
 out=shaped.document
 var interim:=C.materialize(out,source)
 if not interim.ok:return interim
 var changed_layout:=C.Blank.layout(out,source);changed_layout.bundle=interim.bundle
 var dims:=C.Blank.dimensions(out,source)
 var edge_refs:Dictionary={}
 for row in out.get("wall_tiles",[]):edge_refs[Vector3i(row.x,row.y,row.side)]=row
 var affected:Dictionary={}
 for p:Vector2i in all:
  for q in [p,p+Vector2i.UP,p+Vector2i.LEFT]:
   if q.x>=1 and q.y>=1 and q.x<dims.x-1 and q.y<dims.y-1:affected[q]=true
 var painted_edges:=0
 for p:Vector2i in affected:
  if not C.cell(changed_layout,p.x,p.y).tile:continue
  for side in [1,2]:
   if not C.Records.edge(interim.bundle,dims.x,dims.y,p.x,p.y,side==2):continue
   var delta:=F.profile(interim.bundle,dims.x,dims.y,p,side)
   if not route.rim.has(p):
    if delta==F.profile(before.bundle,dims.x,dims.y,p,side):continue
    return C.fail("An adjacent raised structure conflicts with the new pool rim.")
   var key:=Vector2i(side,delta.x)
   if delta.x!=delta.y or not style.walls.has(key):return C.fail("Pool rim would require a wall drop not observed in the source. Use level surrounding ground.")
   edge_refs[Vector3i(p.x,p.y,side)]={"x":p.x,"y":p.y,"side":side,"area":donor.area,"offset":int(style.walls[key]),"source_sha256":donor.source_sha256};painted_edges+=1
 out.wall_tiles=edge_refs.values()
 for p:Vector2i in route.planes:
  var plane:=W._plane(donor,style,Vector2i(2,2),{"offset":style.plane_offset},int(style.depth));plane.name="Native animated masonry pool surface"
  out.composites.append({"x":p.x,"y":p.y,"template":plane})
 var final:=C.materialize(out,source)
 if not final.ok:return final
 if final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams:return C.fail("Basin introduced an unresolved wall or unsafe seam.")
 return {"ok":true,"document":C.Blank.canonical(out),"cells":route.wet.size(),"rim_cells":route.rim.size(),"planes":route.planes.size(),"walls":painted_edges,"water_level":land,"bed_level":bed,"rim_level":rim_z,"style":style,"plan":route}
