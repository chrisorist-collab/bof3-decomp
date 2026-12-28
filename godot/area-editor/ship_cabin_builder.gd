extends RefCounted
## Independent parametric cabin built out of actual native raised terrain,
## not flattened façade stamps. Source references are material roles only.
const C:=preload("res://area_codec.gd")
const D:=preload("res://composite_document.gd")
const R:=preload("res://scene_records.gd")
const S:=preload("res://ship_cabin_source.gd")
const W:=preload("res://ship_winch.gd")
const CN:=preload("res://composite_native.gd")
const M:=preload("res://native_mesh.gd")

static func roles(length:int)->Array[int]:
 var r:Array[int]=[0,1,2,3]
 for i in range(length-6):r.append(3 if i%2==0 else 2)
 r.append_array([4,5]);return r

static func footprint(at:Vector2i,length:int)->Array[Vector2i]:
 var cells:Array[Vector2i]=[]
 for x in length:
  for y in 3:cells.append(at+Vector2i(x,y))
 return cells

static func plan(at:Vector2i,length:int,style:Dictionary)->Dictionary:
 if length<6 or length>9:return C.fail("Choose 6–9 cabin courses.")
 var cells:Dictionary={};var course_roles:=roles(length)
 for i in length:
  var k:=course_roles[i];var z0:=22 if i==0 else 26;var z1:=22 if i==length-1 else 26
  for j in 2:
   var high:=i==length-2 and j==0
   var shape:Array=[36,36,36,36] if high else [z0,z1,z0,z1]
   var floor_ref:Dictionary=style.chimney.cap if high else style.roof[k][j]
   var wall:Dictionary={}
   if j==1:wall[1]=style.facade[k] if i<4 or i>=length-2 else style.facade[4]
   if i==length-1:wall[2]=style.east[j]
   if high:wall={1:style.chimney.south,2:style.chimney.east}
   cells[at+Vector2i(i,j)]={"rise":shape,"floor":floor_ref,"walls":wall,"solid":1}
  var walk:Dictionary=style.walk[k]
  cells[at+Vector2i(i,2)]={"rise":walk.rise,"floor":walk.floor,"walls":{1:walk.wall} if i>0 else {},"solid":0}
 return {"ok":true,"cells":cells}

static func _face(at:Vector2i,base:int,ref:Dictionary,v:Array,cull:bool,name:String)->Dictionary:
 var t:=D.new_document();t.name=name;t.width=1;t.height=1;t.anchor_x=0;t.anchor_y=0;t.solid=false
 var copy:=ref.duplicate(true);copy.x=0;copy.y=0;t.pieces=[copy]
 var points:Array=[]
 for p:Vector3 in v:points.append([roundi((p.x-at.x)*64),roundi((p.y-at.y)*64),roundi((p.z-base)*16)])
 t.authored_mesh=[points]
 if cull:t.authored_face_cull=[true]
 return {"x":at.x,"y":at.y,"template":t}

static func _wall(a:Vector3,b:Vector3,low0:float,low1:float)->Array:
 return [a,b,Vector3(a.x,a.y,low0),Vector3(b.x,b.y,low1)]

static func _closures(at:Vector2i,length:int,z:int,style:Dictionary)->Array:
 var x:=at.x;var y:=at.y;var faces:Array=[]
 for i in length:
  var a:=Vector3(x+i,y,z+(22 if i==0 else 26));var b:=Vector3(x+i+1,y,z+(22 if i==length-1 else 26))
  # First exact native north source plane. Remaining back faces are
  # newly generated with opaque original wood trim, not copied geometry.
  faces.append(_face(at+Vector2i(i,-1),z,style.north if i==0 else style.facade[4],_wall(a,b,z,z) if i==0 else _wall(b,a,z,z),i!=0,"Native-style cabin north closure"))
 for j in 2:
  var a:=Vector3(x,y+j,z+22);var b:=Vector3(x,y+j+1,z+22)
  faces.append(_face(at+Vector2i(-1,j),z,style.facade[4],_wall(a,b,z,z),true,"Authored cabin west closure"))
 var cx:=x+length-2
 faces.append(_face(Vector2i(cx,-1+y),z,style.chimney.south,_wall(Vector3(cx+1,y,z+36),Vector3(cx,y,z+36),z+26,z+26),true,"Authored chimney north closure"))
 faces.append(_face(Vector2i(cx-1,y),z+26,style.chimney.east,_wall(Vector3(cx,y,z+36),Vector3(cx,y+1,z+36),z+26,z+26),true,"Authored chimney west closure"))
 # Raised stair landing: real eight-unit step, covered on its reverse face.
 faces.append(_face(at+Vector2i(0,2),z,style.walk[1].wall,_wall(Vector3(x+1,y+2,z+8),Vector3(x+1,y+3,z+8),z,z),true,"Raised stairwalk west riser"))
 # The measured inner partition is retained behind the transparent window;
 # a second newly authored interior backing prevents seeing through the cabin.
 faces.append(_face(at+Vector2i(-1,0),z,style.lining,[Vector3(x+0.5625,y+1,z+12.5),Vector3(x+0.5625,y,z+12.5),Vector3(x+0.5625,y+1,z+4.5),Vector3(x+0.5625,y,z+4.5)],false,"Window interior partition"))
 for i in 2:
  faces.append(_face(at+Vector2i(i,-1),z,style.facade[4],_wall(Vector3(x+i,y+0.75,z+22),Vector3(x+i+1,y+0.75,z+22),z,z),false,"Recessed cabin window backing"))
 return faces

static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,at:Vector2i,length:int=6)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open an authored custom AREA200 draft.")
 var learned:=S.learn(donor)
 if not learned.ok:return learned
 var style:Dictionary=learned.styles[0];var p:=plan(at,length,style)
 if not p.ok:return p
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var l:=C.Blank.layout(doc,source);l.bundle=before.bundle
 var base:=C.cell(l,at.x,at.y)
 if not base.ok or not base.tile:return C.fail("Select clear level painted deck.")
 var z:int=base.corners[0]
 if z+36>127:return C.fail("Cabin roof exceeds native elevation range.")
 for pt:Vector2i in p.cells:
  var c:=C.cell(l,pt.x,pt.y)
  if pt.x<2 or pt.y<2 or pt.x>=l.width-2 or pt.y>=l.height-2 or not c.ok or not c.tile or c.code!=0 or c.corners!=[z,z,z,z]:return C.fail("Cabin and stairwalk need a clear level 3-cell-wide deck.")
 # Reverse faces are anchored on the actual adjacent flat deck;
 # require those foundation cells, including the hull's north lip.
 for i in length:
  var c:=C.cell(l,at.x+i,at.y-1)
  if not c.ok or not c.tile or c.corners!=[z,z,z,z]:return C.fail("Cabin needs a level north perimeter.")
 for j in 2:
  var c:=C.cell(l,at.x-1,at.y+j)
  if not c.ok or not c.tile or c.corners!=[z,z,z,z]:return C.fail("Cabin needs a level west perimeter.")
 for row in doc.get("new_exits",[])+doc.get("source_walk_cells",[])+doc.get("interactions",[])+doc.get("source_effect_refs",[]):
  if p.cells.has(Vector2i(row.x,row.y)):return C.fail("Cabin overlaps protected navigation or scene effects.")
 for row in doc.get("source_actor_refs",[])+doc.get("inbound_links",[])+([doc.spawn] if not doc.get("spawn",{}).is_empty() else []):
  var pt:=Vector2i(int(row.x2)/2,int(row.y2)/2)
  if p.cells.has(pt) or p.cells.has(pt+Vector2i.RIGHT):return C.fail("Cabin overlaps actor or spawn.")
 for row in doc.get("source_width_regions",[]):
  var region:=Rect2i(row.dx,row.dy,row.w,row.h)
  for pt in p.cells:
   if region.has_point(pt):return C.fail("Cabin overlaps retained native traversal.")
 for placement in doc.get("composites",[]):
  if placement.template.has("authored_mesh") or placement.template.has("native_mesh"):continue
  for pt:Vector2i in CN.authored_cells(placement.template):
   if p.cells.has(Vector2i(placement.x,placement.y)+M.rotate_xy(pt,int(placement.template.facing))):return C.fail("Cabin overlaps an existing object.")
 var bounds:=[Vector3(at.x,at.y,z),Vector3(at.x+length,at.y+3,z+36)]
 for row in R.scan(l).records:
  for q in R.quads(l,row):
   if W._overlap(bounds,W._bounds(q.vertices)):return C.fail("Cabin intersects existing scene geometry.")
 var patch:Dictionary={};var groups:Dictionary={};var candidate:Dictionary=doc
 for pt:Vector2i in p.cells:
  var cell:Dictionary=p.cells[pt];var off:int=cell.floor.offset
  if not groups.has(off):groups[off]=[]
  groups[off].append(pt)
  patch[pt]={"corners":cell.rise.map(func(v):return z+int(v)),"solid":cell.solid,"restore":false}
 for off in groups:
  var points:Array[Vector2i]=[];points.assign(groups[off])
  var painted:=C.paint_borrowed_tiles(candidate,source,points,donor,off)
  if not painted.ok:return painted
  candidate=painted.document
 var relief:=C.Blank.set_cell_relief_patch(candidate,source,patch,true)
 if not relief.ok:return relief
 candidate=relief.document
 var m:=C.materialize(candidate,source)
 if not m.ok:return m
 var walls:Dictionary={}
 for row in candidate.get("wall_tiles",[]):walls[Vector3i(row.x,row.y,row.side)]=row
 var links:=0
 for pt:Vector2i in p.cells:
  for side in [1,2]:
   if not R.edge(m.bundle,l.width,l.height,pt.x,pt.y,side==2):continue
   var ref:Dictionary=p.cells[pt].walls.get(side,{})
   if ref.is_empty():return C.fail("Unqualified cabin wall at "+str(pt)+" side "+str(side))
   walls[Vector3i(pt.x,pt.y,side)]={"x":pt.x,"y":pt.y,"side":side,"area":ref.area,"offset":ref.offset,"source_sha256":ref.source_sha256}
   links+=1
 candidate.wall_tiles=walls.values()
 var closure:=_closures(at,length,z,style)
 candidate.composites.append_array(closure);C.normalize_schema(candidate)
 var final:=C.materialize(candidate,source)
 if not final.ok:return final
 if final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams:return C.fail("Cabin introduces missing wall or unsafe walking seam (%d/%d)."%[final.wall_missing,final.relief_unsafe_seams])
 return {"ok":true,"document":C.Blank.canonical(candidate),"plan":p,"style":style,"deck_height":z,"solid_cells":length*2,"walk_cells":length,"source_links":links,"closure_faces":closure.size(),"native_size":length==6}
