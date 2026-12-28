extends RefCounted
## Exact native diagonal retaining edge: vertical (1,1) face and triangular
## upper cap. The blocked ground cells and south descriptor are source proofs.
const C:=preload("res://area_codec.gd")
const R:=preload("res://scene_records.gd")
const A:=preload("res://asset_inventory.gd")
const D:=preload("res://composite_document.gd")
const M:=preload("res://native_mesh.gd")
const CN:=preload("res://composite_native.gd")
const B:=preload("res://borrowed_material.gd")
static var cache:Dictionary={}

static func _flat(c:Dictionary,z:int,code:int)->bool:
 return c.get("ok",false) and c.tile!=0 and c.corners==[z,z,z,z] and c.code==code

static func learn(donor:Dictionary)->Dictionary:
 if not donor.get("ok",false):return C.fail("Choose a native diagonal retaining-edge AREA.")
 var fingerprint:String=donor.source_sha256
 if cache.has(fingerprint):return cache[fingerprint]
 var refs:Dictionary={};var walls:Dictionary={};var groups:Dictionary={}
 for ref in A.build(donor):
  if ref.category==3:refs[int(ref.word)]=ref.offset
  if ref.category==2:walls[int(ref.offset)]=ref.word
 for row in R.scan(donor).records:
  if row.op!=0 or row.x<2 or row.y<2 or row.x>=donor.width-2 or row.y>=donor.height-2:continue
  if donor.bundle.decode_u16(row.offset)!=0x4001:continue
  var quads:=R.quads(donor,row)
  if quads.size()!=2:continue
  var p:=Vector2i(row.x,row.y);var lower:=C.cell(donor,p.x,p.y)
  if not lower.ok or lower.code!=16 or lower.corners.max()!=lower.corners.min():continue
  var z:int=lower.corners[0]
  var a:Dictionary=quads[0];var b:Dictionary=quads[1]
  var v:Array=a.vertices;var cap:Array=b.vertices
  if v.size()!=4 or cap.size()!=4:continue
  var rise:float=v[0].z-z
  if rise!=floorf(rise) or rise<=0 or rise>32:continue
  var lo:=Vector3(p.x,p.y,z);var hi:=lo+Vector3(0,0,rise)
  if v!=[hi,hi+Vector3(1,1,0),lo,lo+Vector3(1,1,0)] or cap!=[hi,hi+Vector3(1,0,0),hi,hi+Vector3(1,1,0)]:continue
  if not refs.has(int(a.word)) or not refs.has(int(b.word)) or not B.validate(donor,a.word) or not B.validate(donor,b.word):continue
  var north:=C.cell(donor,p.x,p.y-1);var east:=C.cell(donor,p.x+1,p.y);var west:=C.cell(donor,p.x-1,p.y);var south:=C.cell(donor,p.x,p.y+1)
  if not _flat(north,z+int(rise),16) or not _flat(east,z+int(rise),16) or not _flat(west,z,0) or not _flat(south,z,0):continue
  var slot:=R.wall_offset(donor,p.x,p.y-1,false,true)
  if slot<0 or not walls.has(slot) or int(walls[slot])!=0 or not B.validate(donor,0,true):continue
  var signature:=str([rise,a.word,b.word])
  if not groups.has(signature):groups[signature]={"rise":int(rise),"wall":int(refs[int(a.word)]),"cap":int(refs[int(b.word)]),"members":[],"lower_refs":[],"upper_refs":[],"south_refs":[]}
  var style:Dictionary=groups[signature];var low_ref:int=donor.tiles+4*int(lower.tile);var high_ref:int=donor.tiles+4*int(north.tile)
  style.members.append({"at":p,"z":z,"record":row.offset,"lower":low_ref,"upper":high_ref,"slot":slot})
  if not style.lower_refs.has(low_ref):style.lower_refs.append(low_ref)
  if not style.upper_refs.has(high_ref):style.upper_refs.append(high_ref)
  if not style.south_refs.has(slot):style.south_refs.append(slot)
 var choices:Array=[]
 for style in groups.values():
  var points:Dictionary={}
  for item in style.members:points[item.at]=true
  var longest:=0
  for p:Vector2i in points:
   if points.has(p-Vector2i.ONE):continue
   var n:=0
   while points.has(p+Vector2i.ONE*n):n+=1
   longest=maxi(longest,n)
  if longest>=2:
   style.longest=longest;style.observations=style.members.size();choices.append(style)
 if choices.is_empty():return C.fail("No consecutive native diagonal retaining faces with paired top caps and blocked lower cells.")
 choices.sort_custom(func(a,b):return a.observations>b.observations)
 var result:Dictionary=choices[0];result.ok=true;result.area=donor.area;result.source_sha256=fingerprint
 # Find straight south retaining courses on the same source drop/ordinary
 # low land. Art is measured, never invented or rotated.
 var straight:Dictionary={}
 for y in range(1,donor.height-1):
  for x in range(1,donor.width-1):
   var north:=C.cell(donor,x,y);var south:=C.cell(donor,x,y+1)
   if not north.ok or not south.ok or not _flat(north,north.corners[0],16) or not _flat(south,north.corners[0]-int(result.rise),0):continue
   var slot:=R.wall_offset(donor,x,y,false)
   if slot<0 or not walls.has(slot) or not B.validate(donor,walls[slot]):continue
   var key:=Vector2i(int(donor.tiles)+4*int(north.tile),slot);straight[key]={"floor":key.x,"wall":key.y}
 result.straight=straight.values()
 cache[fingerprint]=result;return result

static func footprint(start:Vector2i,length:int)->Array[Vector2i]:
 var out:Array[Vector2i]=[]
 for i in range(clampi(length,0,64)):out.append(start+Vector2i.ONE*i)
 return out

static func template(donor:Dictionary,style:Dictionary)->Dictionary:
 var t:=D.new_document();t.name="Native diagonal retaining face and triangular cap";t.width=2;t.height=1;t.anchor_x=0;t.anchor_y=0;t.collision_width=1;t.collision_height=1;t.solid=false
 var h:int=style.rise*16
 t.pieces=[D.ref(donor,{"offset":style.wall,"category":3},0,0),D.ref(donor,{"offset":style.cap,"category":3},1,0)]
 t.authored_mesh=[[[0,0,h],[64,64,h],[0,0,0],[64,64,0]],[[0,0,h],[64,0,h],[0,0,h],[64,64,h]]]
 return t

static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,start:Vector2i,length:int)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Use an authored custom AREA200.")
 if length<1 or length>64:return C.fail("Choose 1-64 diagonal edge cells.")
 var style:=learn(donor)
 if not style.ok:return style
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var layout:=C.Blank.layout(doc,source);layout.bundle=before.bundle
 var points:=footprint(start,length);var edit:Dictionary={};var protected:Dictionary={}
 for p:Vector2i in points:edit[p]=true;edit[p+Vector2i.UP]=true
 for row in doc.get("new_exits",[])+doc.get("source_walk_cells",[])+doc.get("interactions",[])+doc.get("source_effect_refs",[]):protected[Vector2i(row.x,row.y)]=true
 for placed in doc.get("composites",[]):
  for p:Vector2i in CN.authored_cells(placed.template):protected[Vector2i(placed.x,placed.y)+M.rotate_xy(p,int(placed.template.facing))]=true
 for row in doc.get("source_actor_refs",[])+doc.get("inbound_links",[])+([doc.spawn] if not doc.get("spawn",{}).is_empty() else []):
  var p:=Vector2i(int(row.x2)/2,int(row.y2)/2);protected[p]=true;protected[p+Vector2i.RIGHT]=true
 for ref in doc.get("source_width_regions",[]):
  var rect:=Rect2i(int(ref.dx),int(ref.dy),int(ref.w),int(ref.h))
  for p:Vector2i in edit:
   if rect.has_point(p):return C.fail("Diagonal edge overlaps retained native traversal.")
 var first:=C.cell(layout,start.x,start.y)
 if not first.ok:return first
 var z:int=first.corners[0];var hi:int=z+style.rise
 for p:Vector2i in points:
  if p.x<2 or p.y<2 or p.x>=layout.width-2 or p.y>=layout.height-2:return C.fail("Keep the diagonal edge and its neighboring landings inside the map.")
  var lower:=C.cell(layout,p.x,p.y);var north:=C.cell(layout,p.x,p.y-1);var east:=C.cell(layout,p.x+1,p.y);var west:=C.cell(layout,p.x-1,p.y);var south:=C.cell(layout,p.x,p.y+1)
  if not (_flat(lower,z,0) or _flat(lower,z,16)) or not _flat(north,hi,16) or not _flat(east,hi,16) or not _flat(west,z,0) or not _flat(south,z,0):return C.fail("Prepare a flat low diagonal strip with open west/south floor and blocked north/east land "+str(style.rise)+" units higher.")
 for p in edit:
  if protected.has(p):return C.fail("Diagonal retaining edge overlaps an authored object, spawn or navigation.")
 # Select source floor/slot variants by run parity; each north floor is
 # paired with its actual zero-word native south wall (not suppressed).
 var out:Dictionary=doc.duplicate(true);var patch:Dictionary={};var refs:Dictionary={}
 for row in out.get("wall_tiles",[]):refs[Vector3i(row.x,row.y,row.side)]=row
 var paint_groups:Dictionary={}
 for i in points.size():
  var p:Vector2i=points[i];var member:Dictionary=style.members[i%style.members.size()];var n:=p+Vector2i.UP
  for pair in [[member.lower,p],[member.upper,n]]:
   if not paint_groups.has(pair[0]):paint_groups[pair[0]]=[]
   paint_groups[pair[0]].append(pair[1])
  patch[p]={"corners":[z,z,z,z],"solid":1,"restore":false}
  refs[Vector3i(n.x,n.y,1)]={"x":n.x,"y":n.y,"side":1,"area":donor.area,"offset":member.slot,"source_sha256":donor.source_sha256}
 for offset in paint_groups:
  var cells:Array[Vector2i]=[];cells.assign(paint_groups[offset])
  var painted:=C.paint_borrowed_tiles(out,source,cells,donor,offset)
  if not painted.ok:return painted
  out=painted.document
 var relief:=C.Blank.set_cell_relief_patch(out,source,patch,true)
 if not relief.ok:return relief
 out=relief.document;out.wall_tiles=refs.values()
 for p in points:out.composites.append({"x":p.x,"y":p.y,"template":template(donor,style)})
 var final:=C.materialize(out,source)
 if not final.ok:return final
 if final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams:return C.fail("Diagonal retaining edge created an unsafe or missing wall seam.")
 return {"ok":true,"document":C.Blank.canonical(out),"cells":points.size(),"faces":points.size()*2,"style":style,"level":z,"rise":style.rise}

## A new independent cut reaches the painted west and south borders.
## This avoids inventing unsupported positive east-edge art or end turns.
static func cut_plan(size:Vector2i,start:Vector2i,length:int)->Dictionary:
 if length<1 or length>64 or start.x<3 or start.y<3 or start.x+length>=size.x-2 or start.y+length>=size.y-2:return C.fail("Place the diagonal run inside the painted map, with room above, below and east.")
 var diag:=footprint(start,length);var low:Dictionary={};var upper:Dictionary={};var straight:Dictionary={}
 for y in range(start.y,size.y-1):
  for x in range(1,size.x-1 if y>=start.y+length else start.x+y-start.y+1):low[Vector2i(x,y)]=true
 for x in range(1,start.x):
  var p:=Vector2i(x,start.y-1);straight[p]=true;upper[p]=true
 for p in diag:upper[p+Vector2i.UP]=true;upper[p+Vector2i.RIGHT]=true
 # Finish with an ordinary native south face rather than a reversed
 # west-facing vertical gap (the original map has no such wall slot).
 for x in range(start.x+length,size.x-1):
  var p:=Vector2i(x,start.y+length-1);straight[p]=true;upper[p]=true
 return {"ok":true,"diag":diag,"low":low,"upper":upper,"straight":straight}

static func build_cut(doc:Dictionary,source:Dictionary,donor:Dictionary,start:Vector2i,length:int)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Use an authored custom AREA200.")
 var style:=learn(donor)
 if not style.ok:return style
 if style.straight.is_empty():return C.fail("This donor has no ordinary adjacent native south retaining wall for the new cut.")
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var layout:=C.Blank.layout(doc,source);layout.bundle=before.bundle
 var plan:=cut_plan(Vector2i(layout.width,layout.height),start,length)
 if not plan.ok:return plan
 var first:=C.cell(layout,start.x,start.y)
 if not first.ok:return first
 var hi:int=first.corners[0];var z:int=hi-int(style.rise)
 if z< -128 or int(doc.get("void_height",doc.get("base_height",0)))!=hi:return C.fail("New cut requires a level upper map at its void height; use Install on an existing edge otherwise.")
 var changed:Dictionary=plan.low.duplicate();changed.merge(plan.upper)
 for p:Vector2i in changed:
  if not _flat(C.cell(layout,p.x,p.y),hi,0):return C.fail("Paint the full previewed cut and upper barrier on level open terrain first.")
 for row in doc.get("new_exits",[])+doc.get("source_walk_cells",[])+doc.get("interactions",[])+doc.get("source_effect_refs",[]):
  if changed.has(Vector2i(row.x,row.y)):return C.fail("Cut overlaps protected navigation or interaction.")
 for placed in doc.get("composites",[]):
  for p:Vector2i in CN.authored_cells(placed.template):
   if changed.has(Vector2i(placed.x,placed.y)+M.rotate_xy(p,int(placed.template.facing))):return C.fail("Cut overlaps an existing authored object.")
 for row in doc.get("source_actor_refs",[])+doc.get("inbound_links",[])+([doc.spawn] if not doc.get("spawn",{}).is_empty() else []):
  var p:=Vector2i(int(row.x2)/2,int(row.y2)/2)
  if changed.has(p) or changed.has(p+Vector2i.RIGHT):return C.fail("Cut overlaps an actor, spawn or inbound landing.")
 for row in doc.get("source_width_regions",[]):
  var rect:=Rect2i(row.dx,row.dy,row.w,row.h)
  for p:Vector2i in changed:
   if rect.has_point(p):return C.fail("Cut overlaps retained native traversal.")
 var low:Array[Vector2i]=[];low.assign(plan.low.keys())
 var painted:=C.paint_borrowed_tiles(doc,source,low,donor,style.lower_refs[0])
 if not painted.ok:return painted
 var out:Dictionary=painted.document;var patch:Dictionary={};var refs:Dictionary={}
 for row in out.get("wall_tiles",[]):refs[Vector3i(row.x,row.y,row.side)]=row
 for p:Vector2i in plan.low:patch[p]={"corners":[z,z,z,z],"solid":int(p in plan.diag),"restore":false}
 for p:Vector2i in plan.upper:patch[p]={"corners":[hi,hi,hi,hi],"solid":1,"restore":false}
 var paint_groups:Dictionary={}
 for p:Vector2i in plan.straight:
  var part:Dictionary=style.straight[posmod(p.x,style.straight.size())]
  if not paint_groups.has(part.floor):paint_groups[part.floor]=[]
  paint_groups[part.floor].append(p)
  refs[Vector3i(p.x,p.y,1)]={"x":p.x,"y":p.y,"side":1,"area":donor.area,"offset":part.wall,"source_sha256":donor.source_sha256}
 for key in paint_groups:
  var cells:Array[Vector2i]=[];cells.assign(paint_groups[key])
  painted=C.paint_borrowed_tiles(out,source,cells,donor,key)
  if not painted.ok:return painted
  out=painted.document
 var shaped:=C.Blank.set_cell_relief_patch(out,source,patch,true)
 if not shaped.ok:return shaped
 out=shaped.document;out.wall_tiles=refs.values()
 var result:=apply(out,source,donor,start,length)
 if result.ok:
  var final:=C.materialize(result.document,source)
  if not final.ok:return final
  if final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams:return C.fail("New cut has unsupported surrounding seams.")
  result.plan=plan;result.straight_faces=plan.straight.size()
 return result
