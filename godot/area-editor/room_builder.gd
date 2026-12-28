extends RefCounted
## Native-style room planning: new geometry, observed modular art only.
## Back north/west walls are real raised solid terrain; the foreground
## remains cut away. Optional open corridors carry no native story codes.
const C:=preload("res://area_codec.gd")
const S:=preload("res://room_source.gd")
const F:=preload("res://cliff_builder.gd")
const CN:=preload("res://composite_native.gd")
const M:=preload("res://native_mesh.gd")
const DIR:=[Vector2i.ZERO,Vector2i.UP,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.LEFT]
static func footprint(anchor:Vector2i,shape:Dictionary)->Dictionary:
 var w:=int(shape.width);var h:=int(shape.height);var side:=int(shape.get("opening",0));var span:=int(shape.get("door_width",2));var length:=int(shape.get("corridor",0))
 var industrial:=shape.has("industrial_floor")
 if w<6 or h<6 or w>30 or h>30 or w%2 or h%2 or side<0 or side>4 or span<2 or span>6 or (span%2 and not industrial) or length<0 or length>12 or (side>0 and span>(w if side in [1,3] else h)-2):return C.fail("Choose even room dimensions 6-30, and a centered 2-6-cell opening.")
 var floor:Dictionary={};var walls:Dictionary={};var route:Dictionary={};var threshold:Dictionary={};var corridor_walls:Dictionary={}
 for y in h:
  for x in w:floor[anchor+Vector2i(x,y)]=Vector2i(x,y)
 for x in range(-1,w):walls[anchor+Vector2i(x,-1)]=Vector2i(x,-1)
 for y in h:walls[anchor+Vector2i(-1,y)]=Vector2i(-1,y)
 if side>0:
  var direction:Vector2i=DIR[side];var horizontal:=side in [1,3]
  var inset:=((w if horizontal else h)-span)/2
  var start:=Vector2i(inset,0 if side==1 else h-1) if horizontal else Vector2i(0 if side==4 else w-1,inset)
  var across:=Vector2i.RIGHT if horizontal else Vector2i.DOWN
  for col in span:
   var local:=start+across*col
   threshold[anchor+local]=true
   # North and west connections also replace one high-wall row with
   # open floor. East and south already have a true cutaway edge.
   var n:=length+int(side in [1,4])
   for row in range(1,n+1):
    var p:=anchor+local+direction*row
    walls.erase(p);floor[p]=local+direction*row;route[p]=Vector2i(col,row-1)
  if bool(shape.get("corridor_wall",false)):
   for p:Vector2i in route:
    var back:=p+(Vector2i.LEFT if horizontal else Vector2i.UP)
    if floor.has(back) or walls.has(back):continue
    # The back-facing corridor wall is the same source-qualified
    # module as the room: west for a north/south route, north for E/W.
    walls[back]=back-anchor;corridor_walls[back]=2 if horizontal else 1
 return {"ok":true,"floor":floor,"walls":walls,"corridor_walls":corridor_walls,"threshold":threshold,"corridor":route,"width":w,"height":h}
static func _floor_part(s:Dictionary,q:Vector2i,w:int,h:int,threshold:bool)->Dictionary:
 var x:=q.x;var y:=q.y
 var phase:=posmod(y-1,2)*2+posmod(x-1,2)
 if threshold:return s.interior[phase]
 if x==0 and y==0:return s.corners.nw
 if x==w-1 and y==0:return s.corners.ne
 if x==0 and y==h-1:return s.corners.sw
 if x==w-1 and y==h-1:return s.corners.se
 if y==0:return s.north[posmod(x-1,s.north.size())]
 if y==h-1:return s.south[posmod(x-1,s.south.size())]
 if x==0:return s.west[posmod(y-1,s.west.size())]
 if x==w-1:return s.east[posmod(y-1,s.east.size())]
 return s.interior[phase]
static func _corridor_part(s:Dictionary,p:Vector2i,local:Vector2i,plan:Dictionary)->Dictionary:
 var phase:=posmod(local.y-1,2)*2+posmod(local.x-1,2)
 var south:bool=not plan.floor.has(p+Vector2i.DOWN) and not plan.walls.has(p+Vector2i.DOWN)
 var east:bool=not plan.floor.has(p+Vector2i.RIGHT) and not plan.walls.has(p+Vector2i.RIGHT)
 if south and east:return s.corners.se
 if south:return s.south[posmod(local.x-1,s.south.size())]
 if east:return s.east[posmod(local.y-1,s.east.size())]
 return s.interior[phase]
static func _wall_part(s:Dictionary,q:Vector2i,w:int,h:int)->Dictionary:
 if q==Vector2i(-1,-1):return s.wall_corners.nw
 if q.y==-1:
  var part:Dictionary=s.north_wall[posmod(q.x,s.north_wall.size())].duplicate()
  if q.x==w-1:part.east=s.wall_corners.north_end.east
  return part
 if q.y==h-1:return s.wall_corners.west_end
 return s.west_wall[posmod(q.y,s.west_wall.size())]
static func _protected(doc:Dictionary,points:Dictionary)->bool:
 if int(doc.get("target_area",-1))==200 and doc.get("design_override",false):return false
 for row in doc.get("new_exits",[])+doc.get("source_walk_cells",[])+doc.get("interactions",[])+doc.get("source_effect_refs",[]):
  if points.has(Vector2i(row.x,row.y)):return true
 for placed in doc.get("composites",[]):
  for p:Vector2i in CN.authored_cells(placed.template):
   if points.has(Vector2i(placed.x,placed.y)+M.rotate_xy(p,int(placed.template.facing))):return true
 for row in doc.get("source_actor_refs",[])+doc.get("inbound_links",[]):
  var p:=Vector2i(int(row.x2)/2,int(row.y2)/2)
  if points.has(p) or points.has(p+Vector2i.RIGHT):return true
 var spawn:Dictionary=doc.get("spawn",{})
 if not spawn.is_empty():
  var p:=Vector2i(int(spawn.x2)/2,int(spawn.y2)/2)
  if points.has(p) or points.has(p+Vector2i.RIGHT):return true
 for ref in doc.get("source_width_regions",[]):
  var bounds:=Rect2i(int(ref.dx),int(ref.dy),int(ref.w),int(ref.h))
  for p:Vector2i in points:
   if bounds.has_point(p):return true
 return false
static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,anchor:Vector2i,shape:Dictionary)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open a custom AREA200 draft first.")
 var style:=S.learn(donor)
 if not style.ok:return style
 var plan:=footprint(anchor,shape)
 if not plan.ok:return plan
 if style.get("industrial",false):return _apply_industrial(doc,source,donor,anchor,shape,style,plan)
 var all:Dictionary=plan.floor.duplicate();all.merge(plan.walls)
 if _protected(doc,all):return C.fail("Room intersects existing scenery, navigation or authored interaction.")
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var old:=C.Blank.layout(doc,source);old.bundle=before.bundle
 for p:Vector2i in all:
  if p.x<1 or p.y<1 or p.x>=old.width-1 or p.y>=old.height-1:return C.fail("Room, doorway and corridor exceed the interior canvas.")
  if C.cell(old,p.x,p.y).tile:return C.fail("Use empty map space; rooms cannot overwrite existing floor or wall cells.")
 var base:int=style.floor_z;var high:int=base+style.wall_height
 var batches:Dictionary={};var patch:Dictionary={};var parts:Dictionary={}
 for p:Vector2i in all:
  var solid:bool=plan.walls.has(p);var z:=high if solid else base
  var part:Dictionary
  if solid:
   if plan.corridor_walls.has(p):
    var local:Vector2i=plan.walls[p]
    part=style.west_wall[posmod(local.y,style.west_wall.size())] if plan.corridor_walls[p]==2 else style.north_wall[posmod(local.x,style.north_wall.size())]
   else:part=_wall_part(style,plan.walls[p],plan.width,plan.height)
  elif plan.corridor.has(p):part=_corridor_part(style,p,plan.floor[p],plan)
  else:part=_floor_part(style,plan.floor[p],plan.width,plan.height,plan.threshold.has(p))
  parts[p]=part
  if not batches.has(part.cap):batches[part.cap]=[]
  batches[part.cap].append(p);patch[p]={"corners":[z,z,z,z],"solid":int(solid),"restore":false}
 var out:=doc.duplicate(true)
 for offset in batches:
  var points:Array[Vector2i]=[];points.assign(batches[offset])
  var painted:=C.paint_borrowed_tiles(out,source,points,donor,offset)
  if not painted.ok:return painted
  out=painted.document
 var shaped:=C.Blank.set_cell_relief_patch(out,source,patch,true)
 if not shaped.ok:return shaped
 out=shaped.document
 var partial:=C.materialize(out,source)
 if not partial.ok:return partial
 var layout:=C.Blank.layout(out,source);layout.bundle=partial.bundle
 var dims:=C.Blank.dimensions(out,source)
 var touched:Dictionary={}
 for p:Vector2i in all:
  for q in [p,p+Vector2i.LEFT,p+Vector2i.UP]:
   if q.x>=1 and q.y>=1 and q.x<dims.x-1 and q.y<dims.y-1:touched[q]=true
 var refs:Dictionary={}
 for row in out.get("wall_tiles",[]):refs[Vector3i(row.x,row.y,row.side)]=row
 var walls:=0
 for p:Vector2i in touched:
  if not C.cell(layout,p.x,p.y).tile:continue
  for side in [1,2]:
   if not C.Records.edge(partial.bundle,dims.x,dims.y,p.x,p.y,side==2):continue
   var key:=Vector3i(p.x,p.y,side)
   var delta:=F.profile(partial.bundle,dims.x,dims.y,p,side)
   if not all.has(p):
    if delta!=F.profile(before.bundle,dims.x,dims.y,p,side):return C.fail("Existing neighboring terrain has a conflicting elevation.")
    continue
   if delta.x!=delta.y:return C.fail("Room meets uneven bordering terrain.")
   var part:Dictionary=parts[p];var offset:int=part.east if side==2 else part.south
   if plan.walls.has(p):
    if delta.x==style.wall_height:
     if offset<0:offset=style.west_wall[posmod(p.y-anchor.y,style.west_wall.size())].east if side==2 else style.north_wall[posmod(p.x-anchor.x,style.north_wall.size())].south
    elif delta.x==high:
     offset=style.wall_corners.north_end.east if side==2 else style.wall_corners.west_end.south
    else:return C.fail("Room wall meets a non-native height drop.")
   else:
    if delta.x!=base:return C.fail("Room floor meets a non-native height drop.")
    if offset<0:offset=style.east[posmod(p.y-anchor.y-1,style.east.size())].east if side==2 else style.south[posmod(p.x-anchor.x-1,style.south.size())].south
   if offset<0:return C.fail("Native style lacks the required edge material.")
   refs[key]={"x":p.x,"y":p.y,"side":side,"area":donor.area,"offset":offset,"source_sha256":donor.source_sha256};walls+=1
 if not refs.is_empty():out.wall_tiles=refs.values()
 var final:=C.materialize(out,source)
 if not final.ok:return final
 if final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams:return C.fail("Room introduced an unresolved wall or unsafe terrain seam.")
 return {"ok":true,"document":C.Blank.canonical(out),"floor_cells":plan.floor.size(),"wall_cells":plan.walls.size(),"corridor_cells":plan.corridor.size(),"wall_edges":walls,"style":style,"plan":plan}

## Industrial rooms have continuous plain floor tiles and black wall caps,
## not the raised patterned perimeter of AREA160.
static func _apply_industrial(doc:Dictionary,source:Dictionary,donor:Dictionary,anchor:Vector2i,shape:Dictionary,style:Dictionary,plan:Dictionary)->Dictionary:
 var all:Dictionary=plan.floor.duplicate();all.merge(plan.walls)
 if _protected(doc,all):return C.fail("Room intersects existing scenery, navigation or authored interaction.")
 var initial:=C.materialize(doc,source)
 if not initial.ok:return initial
 var old:=C.Blank.layout(doc,source);old.bundle=initial.bundle
 var free:bool=doc.get("design_override",false)
 var base:=int(shape.get("industrial_elevation",0));var high:=base+24
 if base< -128 or high>127 or (base< -120 and (not style.ends[0].has(24) or not style.ends[1].has(24))):return C.fail("Industrial room elevation exceeds signed native terrain storage.")
 var phase:Array=style.phases.get(int(shape.get("industrial_floor",0)),style.phases[0])
 var patch:Dictionary={};var batches:Dictionary={};var roles:Dictionary={};var refs:Dictionary={}
 for row in doc.get("wall_tiles",[]):refs[Vector3i(row.x,row.y,row.side)]=row
 for p:Vector2i in all:
  if p.x<1 or p.y<1 or p.x>=old.width-2 or p.y>=old.height-2:return C.fail("Room needs one interior cell of edge clearance.")
  if C.cell(old,p.x,p.y).tile and not free:return C.fail("Room intersects existing painted terrain; keep your design to replace it.")
  var solid:bool=plan.walls.has(p);var q:=p-anchor
  var side:=1 if q.x==-1 or plan.corridor_walls.get(p,0)==2 else 0
  var cap:int=style.corner if q==Vector2i(-1,-1) else style.caps[side] if solid else phase[posmod(q.x,2)+2*posmod(q.y,2)]
  if not batches.has(cap):batches[cap]=[]
  batches[cap].append(p);var z:=high if solid else base
  patch[p]={"corners":[z,z,z,z],"solid":int(solid),"restore":false}
  if solid:roles[p]=side
 # Every exposed face is qualified by orientation and profile. Terminations
 # in source 117 drop 32 units, using unpainted backing at -8.
 for p:Vector2i in all:
  for side in [0,1]:
   var n:=p+(Vector2i.DOWN if side==0 else Vector2i.RIGHT)
   if all.has(n):continue
   if C.cell(old,n.x,n.y).tile:
    if not free:return C.fail("Room meets pre-existing terrain; keep your design to retain the neighbor.")
    continue
   var z:=base
   if roles.has(p) and int(roles[p])!=side:
    z=high-(24 if style.ends[roles[p]].has(24) else 32)
   elif roles.has(p):z=high # no invented front face on void
   patch[n]={"corners":[z,z,z,z],"solid":-1,"restore":false}
 var out:=doc.duplicate(true)
 for off in batches:
  var points:Array[Vector2i]=[];points.assign(batches[off])
  var paint:=C.paint_borrowed_tiles(out,source,points,donor,off)
  if not paint.ok:return paint
  out=paint.document
 var shaped:=C.Blank.set_cell_relief_patch(out,source,patch,true)
 if not shaped.ok:return shaped
 out=shaped.document
 var m:=C.materialize(out,source)
 if not m.ok:return m
 var n_edges:=0
 for p:Vector2i in all:
  for side in [0,1]:
   var k:=Vector3i(p.x,p.y,side+1);refs.erase(k)
   if not C.Records.edge(m.bundle,old.width,old.height,p.x,p.y,side==1):continue
   var delta:=F.profile(m.bundle,old.width,old.height,p,side+1)
   var q:=p-anchor;var offset:=-1
   if roles.has(p):
    var n:=p+(Vector2i.DOWN if side==0 else Vector2i.RIGHT)
    if delta==Vector2i(24,24) and plan.floor.has(n):
     var along:=q.x if side==0 else q.y
     offset=style.plain[side][posmod(along,2)]
     var count:int=plan.width if side==0 else plan.height
     var first:=(count-5)/2
     var panel:Dictionary=style.panel[side]
     if bool(shape.get("industrial_panels",false)) and not panel.is_empty() and count>=8 and along>=first and along<first+5 and ((side==0 and q.y==-1) or (side==1 and q.x==-1)):
      var complete:=true
      for i in 5:
       var cell:=anchor+(Vector2i(first+i,-1) if side==0 else Vector2i(-1,first+i))
       if not plan.walls.has(cell) or not plan.floor.has(cell+(Vector2i.DOWN if side==0 else Vector2i.RIGHT)):complete=false
      if complete:offset=panel.offsets[along-first]
    elif delta.x==delta.y:
     offset=int(style.ends[int(roles[p])].get(delta.x,-1))
   if offset<0:
    if free:continue
    return C.fail("Industrial room meets a non-native edge profile.")
   refs[k]={"x":p.x,"y":p.y,"side":side+1,"area":donor.area,"offset":offset,"source_sha256":donor.source_sha256};n_edges+=1
 out.wall_tiles=refs.values()
 var final:=C.materialize(out,source)
 if not final.ok:return final
 if not free and (final.wall_missing>initial.wall_missing or final.relief_unsafe_seams>initial.relief_unsafe_seams):return C.fail("Industrial room introduces an unresolved edge or uneven seam.")
 return {"ok":true,"document":C.Blank.canonical(out),"floor_cells":plan.floor.size(),"wall_cells":plan.walls.size(),"corridor_cells":plan.corridor.size(),"wall_edges":n_edges,"style":style,"plan":plan}
