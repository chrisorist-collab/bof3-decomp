extends RefCounted
## Source-derived faceted rope drum. The five visible native rope surfaces
## and two end frames are measured, while three reverse/underside faces
## close the original camera-dependent profile. No source layout is stored.
const C:=preload("res://area_codec.gd")
const D:=preload("res://composite_document.gd")
const S:=preload("res://ship_source.gd")
const M:=preload("res://native_mesh.gd")
const R:=preload("res://scene_records.gd")
const CN:=preload("res://composite_native.gd")

static func template(style:Dictionary,length:int,facing:int)->Dictionary:
 if length<1 or length>3 or facing<0 or facing>3 or style.get("winch",[]).size()!=7:return {}
 var t:=D.new_document();t.name="Native-style deck rope winch";t.width=10;t.height=1;t.anchor_x=0;t.anchor_y=0;t.collision_width=1;t.collision_height=length+1;t.solid=true;t.facing=facing;t.authored_mesh=[]
 var roles:Array=style.winch
 var profile:=[[Vector2(1,5.5),Vector2(0.6875,3)],[Vector2(0,8),Vector2(0.3125,10.5)],[Vector2(0.3125,10.5),Vector2(0.6875,10.5)],[Vector2(0.6875,10.5),Vector2(1,8)],[Vector2(1,8),Vector2(1,5.5)]]
 for i in profile.size():
  _surface(t,roles[i],profile[i][0],profile[i][1],length)
 for i in 2:
  var y:=0.5+float(i*length)
  _face(t,roles[5+i],[Vector3(0,y,10.5),Vector3(1,y,10.5),Vector3(0,y,0),Vector3(1,y,0)])
 # New fully enclosed drum: match the mirror of the measured right
 # lower slope and upright face, and close the underside with top art.
 # These three roles are deliberately authored rather than source matches.
 _surface(t,roles[0],Vector2(0.3125,3),Vector2(0,5.5),length)
 _surface(t,roles[4],Vector2(0,5.5),Vector2(0,8),length)
 _surface(t,roles[2],Vector2(0.6875,3),Vector2(0.3125,3),length)
 return t

static func _surface(t:Dictionary,ref:Dictionary,a:Vector2,b:Vector2,length:int)->void:
 _face(t,ref,[Vector3(a.x,0.5,a.y),Vector3(b.x,0.5,b.y),Vector3(a.x,0.5+length,a.y),Vector3(b.x,0.5+length,b.y)])

static func _face(t:Dictionary,ref:Dictionary,vertices:Array)->void:
 var copy:=ref.duplicate(true);copy.x=t.pieces.size();copy.y=0;t.pieces.append(copy)
 var points:Array=[]
 for p:Vector3 in vertices:points.append([roundi(p.x*64),roundi(p.y*64),roundi(p.z*16)])
 t.authored_mesh.append(points)

static func footprint(anchor:Vector2i,length:int,facing:int)->Array[Vector2i]:
 var result:Array[Vector2i]=[]
 if length<1 or length>3 or facing<0 or facing>3:return result
 for y in range(length+1):result.append(anchor+M.rotate_xy(Vector2i(0,y),facing))
 return result

static func _bounds(vertices:Array)->Array[Vector3]:
 var lo:=Vector3(INF,INF,INF);var hi:=Vector3(-INF,-INF,-INF)
 for v:Vector3 in vertices:lo=lo.min(v);hi=hi.max(v)
 return [lo,hi]

static func _overlap(a:Array,b:Array)->bool:
 # Permit touching boundaries (a flush placement against the bow). A
 # zero-thickness existing panel inside the new volume still conflicts.
 for axis in 3:
  if a[1][axis]<=b[0][axis]+0.00001 or b[1][axis]<=a[0][axis]+0.00001:return false
 return true

static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,anchor:Vector2i,length:int=2,facing:int=0)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open an authored custom AREA200 draft.")
 var learned:=S.learn(donor)
 if not learned.ok:return learned
 var t:=template(learned.styles[0],length,facing)
 if t.is_empty():return C.fail("Choose a winch length of 1–3 cells and a quarter-turn rotation.")
 var old:=C.materialize(doc,source)
 if not old.ok:return old
 var layout:=C.Blank.layout(doc,source);layout.bundle=old.bundle
 var fp:=footprint(anchor,length,facing);var cells:Dictionary={}
 var base:=C.cell(layout,anchor.x,anchor.y)
 if not base.ok or not base.tile:return C.fail("Select clear painted level deck.")
 var z:int=base.corners[0]
 for p in fp:
  var c:=C.cell(layout,p.x,p.y)
  if p.x<1 or p.y<1 or p.x>=layout.width-1 or p.y>=layout.height-1 or not c.ok or not c.tile or c.code!=0 or c.corners!=[z,z,z,z]:return C.fail("Winch requires an open, level deck footprint.")
  cells[p]=true
 for row in doc.get("new_exits",[])+doc.get("source_walk_cells",[])+doc.get("interactions",[])+doc.get("source_effect_refs",[]):
  if cells.has(Vector2i(row.x,row.y)):return C.fail("Winch overlaps protected navigation or an effect.")
 for row in doc.get("source_actor_refs",[])+doc.get("inbound_links",[])+([doc.spawn] if not doc.get("spawn",{}).is_empty() else []):
  var p:=Vector2i(int(row.x2)/2,int(row.y2)/2)
  if cells.has(p) or cells.has(p+Vector2i.RIGHT):return C.fail("Winch overlaps an actor or spawn landing.")
 for row in doc.get("source_width_regions",[]):
  var region:=Rect2i(row.dx,row.dy,row.w,row.h)
  for p in fp:
   if region.has_point(p):return C.fail("Winch overlaps retained native traversal.")
 for placement in doc.get("composites",[]):
  if placement.template.has("authored_mesh") or placement.template.has("native_mesh"):continue
  for p:Vector2i in CN.authored_cells(placement.template):
   if cells.has(Vector2i(placement.x,placement.y)+M.rotate_xy(p,int(placement.template.facing))):return C.fail("Winch overlaps a placed object.")
 var volume:Array=[]
 for face in t.authored_mesh:
  for p in face:
   var xy:=M.rotate_xy(Vector2i(int(p[0])-32,int(p[1])-32),facing)+anchor*64+Vector2i(32,32)
   volume.append(Vector3(xy.x/64.0,xy.y/64.0,z+float(p[2])/16.0))
 var bounds:=_bounds(volume)
 for row in R.scan(layout).records:
  for quad in R.quads(layout,row):
   if _overlap(bounds,_bounds(quad.vertices)):return C.fail("Winch intersects an existing scene face.")
 var placed:=C.place_composite(doc,source,t,anchor.x,anchor.y)
 if not placed.ok:return placed
 return {"ok":true,"document":placed.document,"bundle":placed.bundle,"template":t,"footprint":fp,"native_size":length==2,"source_faces":7,"closure_faces":3}
