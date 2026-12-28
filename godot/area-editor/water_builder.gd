extends RefCounted
## Independent channel designer: user draws centerline, native source supplies
## the bed depth, bank rise and animated water references only.
const C:=preload("res://area_codec.gd")
const W:=preload("res://water_source.gd")
const D:=preload("res://composite_document.gd")
const T:=preload("res://native_tiles.gd")
const G:=preload("res://native_ground_palette.gd")
const CN:=preload("res://composite_native.gd")
const M:=preload("res://native_mesh.gd")
const CORNERS:=[Vector2i.ZERO,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.ONE]

static func footprint(points:Array[Vector2i],radius:int)->Dictionary:
 if points.size()<2 or points.size()>65 or radius<1 or radius>4:return C.fail("Use 2-65 channel points and radius 1-4.")
 var wet:Dictionary={}
 for i in range(1,points.size()):
  var a:=points[i-1];var b:=points[i];var span:=maxi(absi(b.x-a.x),absi(b.y-a.y))
  if span==0 or span>128:return C.fail("Choose distinct nearby channel points.")
  for step in range(span+1):
   var at:=Vector2i(Vector2(a).lerp(Vector2(b),float(step)/span).round())
   for dy in range(-radius,radius+1):
    for dx in range(-radius,radius+1):
     if dx*dx+dy*dy<=radius*radius:wet[at+Vector2i(dx,dy)]=true
   if wet.size()>256:return C.fail("Build up to 256 water cells per channel stroke.")
 var bank:Dictionary={}
 for p:Vector2i in wet:
  for y in range(-1,2):
   for x in range(-1,2):
    var q:=p+Vector2i(x,y)
    if not wet.has(q):bank[q]=true
 return {"ok":true,"wet":wet,"bank":bank}

static func _wet_vertex(v:Vector2i,wet:Dictionary)->int:
 var count:=0
 for delta:Vector2i in CORNERS:count+=int(wet.has(v-delta))
 return count

static func _plane(donor:Dictionary,style:Dictionary,span:Vector2i,art:Dictionary,offset_z:int)->Dictionary:
 var d:=D.new_document();d.name="Native animated channel surface";d.width=1;d.height=1;d.anchor_x=0;d.anchor_y=0;d.elevation=offset_z
 d.collision_width=span.x;d.collision_height=span.y;d.solid=false;d.authored_surface=true
 d.pieces=[D.ref(donor,{"offset":int(art.offset),"category":3},0,0)]
 d.authored_mesh=[[[0,0,0],[span.x*64,0,0],[0,span.y*64,0],[span.x*64,span.y*64,0]]]
 return d

static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,family:int,points:Array[Vector2i],radius:int)->Dictionary:
 var route:=footprint(points,radius)
 if not route.ok:return route
 return apply_route(doc,source,donor,family,route,points[0])

## Compile a validated wet/bank footprint using the same source water and relief rules.
static func apply_route(doc:Dictionary,source:Dictionary,donor:Dictionary,family:int,route:Dictionary,anchor:Vector2i)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Use an authored custom AREA200.")
 if not route.get("ok",false) or route.wet.is_empty() or route.wet.size()>256 or not route.wet.has(anchor):return C.fail("Invalid water footprint.")
 var style:=W.learn(donor)
 if not style.ok:return style
 var ground:=G.new(donor,T.new(donor));var relief_style:=ground.relief_style(family)
 if not relief_style.ok:return relief_style
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var layout:=C.Blank.layout(doc,source);layout.bundle=before.bundle
 var first:=C.cell(layout,anchor.x,anchor.y)
 if not first.ok:return first
 var land:int=first.corners[0];var water:=land-int(style.bank_rise);var bed:=water-int(style.depth)
 if bed< -128:return C.fail("Channel bed exceeds signed native corner range.")
 var all:Dictionary=route.wet.duplicate();all.merge(route.bank)
 var prepared:=validate_prepared(doc,layout,donor,ground,relief_style,all,land)
 if not prepared.ok:return prepared
 var wet_cells:Array[Vector2i]=[];wet_cells.assign(route.wet.keys())
 var painted:=C.paint_borrowed_tiles(doc,source,wet_cells,donor,int(style.bed_offset))
 if not painted.ok:return painted
 var patch:Dictionary={}
 for p:Vector2i in all:
  var heights:Array[int]=[]
  for delta:Vector2i in CORNERS:
   var n:=_wet_vertex(p+delta,route.wet)
   heights.append(bed if n==4 else water if n>0 else land)
  patch[p]={"corners":heights,"solid":1,"restore":false}
 var shaped:=C.Blank.set_cell_relief_patch(painted.document,source,patch,true)
 if not shaped.ok:return shaped
 var relief:=ground.plan_relief(source,shaped.document,shaped.bundle,route.bank,family,true)
 if not relief.ok:return relief
 var textured:=ground.commit(source,shaped.document,relief)
 if not textured.ok:return textured
 var out:Dictionary=textured.document.duplicate(true)
 var remaining:Dictionary=route.wet.duplicate();var keys:=remaining.keys()
 keys.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
 var planes:=0;var counts:Dictionary={}
 for p:Vector2i in keys:
  if not remaining.has(p):continue
  var span:=Vector2i.ZERO
  for candidate:Vector2i in [Vector2i(2,2),Vector2i(2,1),Vector2i(1,2),Vector2i.ONE]:
   if not style.planes.has(candidate):continue
   var fits:=true
   for dy in candidate.y:
    for dx in candidate.x:
     if not remaining.has(p+Vector2i(dx,dy)):fits=false
   if fits:span=candidate;break
  if span==Vector2i.ZERO:return C.fail("Source has no native surface size for the remaining channel edge.")
  var pool:Array=style.planes[span];var art:Dictionary=pool[posmod(p.x+p.y,pool.size())]
  var corners:Array=patch[p].corners;var elev:=water-(int(corners[1])+int(corners[2]))/2
  out.composites.append({"x":p.x,"y":p.y,"template":_plane(donor,style,span,art,elev)})
  for dy in span.y:
   for dx in span.x:remaining.erase(p+Vector2i(dx,dy))
  counts[span]=int(counts.get(span,0))+1;planes+=1
 var compiled:=C.materialize(out,source)
 if not compiled.ok:return compiled
 if compiled.wall_missing>before.wall_missing or compiled.relief_unsafe_seams>before.relief_unsafe_seams:return C.fail("Channel introduced an invalid terrain seam.")
 return {"ok":true,"document":C.Blank.canonical(out),"cells":route.wet.size(),"banks":route.bank.size(),"planes":planes,"bank_exact":relief.matched_steep,"bank_approximate":relief.approximate.size(),"bank_missing":relief.missing.size(),"style":style,"counts":counts,"water_level":water,"bed_level":bed}

## Shared source-ground, collision and authored-object protection.
static func validate_prepared(doc:Dictionary,layout:Dictionary,donor:Dictionary,ground:Variant,relief_style:Dictionary,all:Dictionary,land:int)->Dictionary:
 for row in doc.get("new_exits",[])+doc.get("source_walk_cells",[])+doc.get("interactions",[])+doc.get("source_effect_refs",[]):
  if all.has(Vector2i(row.x,row.y)):return C.fail("Channel would replace authored navigation or interaction.")
 for placed in doc.get("composites",[]):
  for p:Vector2i in CN.authored_cells(placed.template):
   if all.has(Vector2i(placed.x,placed.y)+M.rotate_xy(p,int(placed.template.facing))):return C.fail("Channel overlaps existing scenery or construction.")
 var spawn:Dictionary=doc.get("spawn",{})
 if not spawn.is_empty():
  var p:=Vector2i(int(spawn.x2)/2,int(spawn.y2)/2)
  if all.has(p) or all.has(p+Vector2i.RIGHT):return C.fail("Channel would overwrite the spawn footprint.")
 for ref in doc.get("source_actor_refs",[])+doc.get("inbound_links",[]):
  var p:=Vector2i(int(ref.x2)/2,int(ref.y2)/2)
  if all.has(p) or all.has(p+Vector2i.RIGHT):return C.fail("Channel would overwrite an actor or inbound landing.")
 for ref in doc.get("source_width_regions",[]):
  var bounds:=Rect2i(int(ref.dx),int(ref.dy),int(ref.w),int(ref.h))
  for p:Vector2i in all:
   if bounds.has_point(p):return C.fail("Channel overlaps a source-owned traversal region.")
 var foot:Dictionary={}
 for ref in doc.get("borrowed_tiles",[]):foot[Vector2i(ref.x,ref.y)]=ref
 for p:Vector2i in all:
  if p.x<1 or p.y<1 or p.x>=layout.width-1 or p.y>=layout.height-1:return C.fail("Keep channel and bank inside painted map border.")
  var c:=C.cell(layout,p.x,p.y)
  if not c.ok or not c.tile or c.code!=0 or c.corners!=[land,land,land,land]:return C.fail("Channel requires unoccupied level open painted ground for the water and bank footprint.")
  var ref:Dictionary=foot.get(p,{})
  if int(ref.get("area",-1))!=int(donor.area):return C.fail("Paint the chosen native ground donor on the channel and bank first.")
  var tile:=int((int(ref.offset)-int(donor.tiles))/4);var labels:Array=ground._material_labels(tile)
  if labels.size()!=4 or not labels.all(func(v):return relief_style.families.has(v)):return C.fail("Channel crosses unrelated terrain; choose a matching donor ground swatch.")
 return {"ok":true}
