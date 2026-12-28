extends RefCounted
## Parametric source-derived vessel. All cells and original faces are generated
## from the taper and requested body length; no source AREA rectangle is copied.
const C:=preload("res://area_codec.gd")
const R:=preload("res://scene_records.gd")
const S:=preload("res://ship_source.gd")
const D:=preload("res://composite_document.gd")
const M:=preload("res://native_mesh.gd")
const CN:=preload("res://composite_native.gd")
const PATH:=[Vector2(0,0),Vector2(1,1),Vector2(2,1.5),Vector2(3,2)]

static func plan(size:Vector2i,start:Vector2i,length:int,style:Dictionary)->Dictionary:
 if length<4 or length>24:return C.fail("Choose 4–24 main deck cells.")
 if start.x<2 or start.y<5 or start.x+5+length>=size.x-1 or start.y+3>=size.y-1:return C.fail("Keep the complete hull and sea apron inside the map.")
 var hull:Dictionary={};var water:Dictionary={};var all:Dictionary={}
 for relative in style.core:
  var part:Dictionary=style.core[relative]
  hull[start+relative]={"floor":part.floor,"rise":part.rise,"solid":1,"walls":part.walls}
 for ix in range(3,5+length):
  for iy in range(-3,2):
   var p:=start+Vector2i(ix,iy)
   if hull.has(p):continue
   var body:Dictionary=style.body[posmod(ix-5,style.body.size())]
   var floor:Dictionary=style.deck
   if iy==-3:floor=style.north_deck
   elif iy==1:floor=body.floor
   var solid:=int(iy in [-3,1] or ix==4+length)
   hull[p]={"floor":floor,"rise":[12,12,12,12],"solid":solid,"walls":{1:body.wall} if iy==1 else {}}
 for ix in range(-1,6+length):
  for iy in range(-4,3):
   var p:=start+Vector2i(ix,iy);all[p]=true
   if not hull.has(p):water[p]=true
 return {"ok":true,"hull":hull,"water":water,"all":all,"length":length}

static func _wall(a:Vector3,b:Vector3)->Array:
 return [a,b,Vector3(a.x,a.y,0),Vector3(b.x,b.y,0)]

static func _placement(anchor:Vector2i,faces:Array,name:String)->Dictionary:
 var t:=D.new_document();t.name=name;t.width=faces.size();t.height=1;t.anchor_x=0;t.anchor_y=0;t.collision_width=1;t.collision_height=1;t.solid=false
 t.authored_mesh=[];t.authored_face_cull=[]
 for i in faces.size():
  var f:Dictionary=faces[i];var ref:Dictionary=f.ref.duplicate(true);ref.x=i;ref.y=0;t.pieces.append(ref)
  var v:Array=[]
  for p:Vector3 in f.vertices:v.append([roundi((p.x-anchor.x)*64),roundi((p.y-anchor.y)*64),roundi(p.z*16)])
  t.authored_mesh.append(v);t.authored_face_cull.append(i==0)
 return {"x":anchor.x,"y":anchor.y,"template":t}

static func _geom(start:Vector2i,length:int,style:Dictionary)->Array:
 var x:=float(start.x);var y:=float(start.y);var result:Array=[]
 for i in 3:
  var p:Vector2=PATH[i];var n:Vector2=PATH[i+1]
  var a:=Vector3(x+p.x,y+p.y,23-i);var b:=Vector3(x+n.x,y+n.y,22-i)
  var sa:=Vector3(a.x,y if i==0 else y+1,a.z);var sb:=Vector3(b.x,sa.y,b.z)
  var sc:= [a,sb,a,b] if i==0 else [sa,sb,a,b]
  result.append(_placement(start+Vector2i(i,0 if i==0 else 1),[{"ref":style.bow_south[i],"vertices":_wall(a,b)},{"ref":style.bow_south_caps[i],"vertices":sc}],"Tapered bow south section"))
  var na:=Vector3(a.x,2*y-1-a.y,a.z);var nb:=Vector3(b.x,2*y-1-b.y,b.z)
  var ia:=Vector3(na.x,y-1 if i==0 else y-2,na.z);var ib:=Vector3(nb.x,ia.y,nb.z)
  result.append(_placement(start+Vector2i(i,-2 if i==0 else -3),[{"ref":style.bow_south[i],"vertices":_wall(nb,na)},{"ref":style.bow_north_caps[i],"vertices":[na,nb,ia,ib]}],"Tapered bow north section"))
 # The front closure and the opposite side are newly authored, not native
 # camera-dependent records. Use the original hull material by reference.
 result.append(_placement(start+Vector2i(-1,-1),[{"ref":style.bow_south[0],"vertices":_wall(Vector3(x,y-1,23),Vector3(x,y,23))}],"Closed vessel prow"))
 for ix in range(3,5+length):
  var height0:=20 if ix==3 else 19 if ix==4 else 12
  var height1:=19 if ix==3 else 12
  var ref:Dictionary=style.core[Vector2i(ix,1)].walls[1] if ix<5 else style.body[posmod(ix-5,style.body.size())].wall
  var a:=Vector3(x+ix,y-3,height0);var b:=Vector3(x+ix+1,y-3,height1)
  result.append(_placement(start+Vector2i(ix,-4),[{"ref":ref,"vertices":_wall(b,a)}],"Closed north hull side"))
 # The original positive south wall on the opposite (north) raised
 # lip supplies the inner face on the south lip. Its landing is +12,
 # so build the reverse wall relative to the true low deck anchor.
 for ix in [3,4]:
  var h0:=8 if ix==3 else 7
  var h1:=7 if ix==3 else 0
  var ref:Dictionary=style.core[Vector2i(ix,-3)].walls[1]
  var a:=Vector3(x+ix,y+1,h0);var b:=Vector3(x+ix+1,y+1,h1)
  result.append(_placement(start+Vector2i(ix,0),[{"ref":ref,"vertices":_wall(b,a)}],"Closed inner foredeck lip"))
 return result

static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,start:Vector2i,length:int)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open an authored custom AREA200 draft first.")
 var learned:=S.learn(donor)
 if not learned.ok:return learned
 var style:Dictionary=learned.styles[0]
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var l:=C.Blank.layout(doc,source);l.bundle=before.bundle
 var p:=plan(Vector2i(l.width,l.height),start,length,style)
 if not p.ok:return p
 var base:=C.cell(l,start.x,start.y)
 if not base.ok or not base.tile:return C.fail("Paint level sea or a clear level foundation first.")
 var sea:int=base.corners[0]
 if sea+23>127:return C.fail("Bow exceeds native height range.")
 for pt:Vector2i in p.all:
  var c:=C.cell(l,pt.x,pt.y)
  if not c.ok or not c.tile or c.corners!=[sea,sea,sea,sea] or c.code not in [0,16]:return C.fail("The previewed hull and sea apron need clear level painted ground.")
 for row in doc.get("new_exits",[])+doc.get("source_walk_cells",[])+doc.get("interactions",[])+doc.get("source_effect_refs",[]):
  if p.all.has(Vector2i(row.x,row.y)):return C.fail("Vessel overlaps protected navigation or scene effects.")
 for placement in doc.get("composites",[]):
  for cell:Vector2i in CN.authored_cells(placement.template):
   var at:=Vector2i(placement.x,placement.y)+M.rotate_xy(cell,int(placement.template.facing))
   if p.all.has(at):return C.fail("Vessel overlaps an existing object.")
 for r in doc.get("source_actor_refs",[])+doc.get("inbound_links",[])+([doc.spawn] if not doc.get("spawn",{}).is_empty() else []):
  var at:=Vector2i(int(r.x2)/2,int(r.y2)/2)
  if p.all.has(at) or p.all.has(at+Vector2i.RIGHT):return C.fail("Vessel overlaps spawn, actor or inbound landing.")
 for r in doc.get("source_width_regions",[]):
  var region:=Rect2i(r.dx,r.dy,r.w,r.h)
  for pt:Vector2i in p.all:
   if region.has_point(pt):return C.fail("Vessel overlaps retained native traversal.")
 var paint_groups:Dictionary={};var patch:Dictionary={}
 for pt:Vector2i in p.all:
  # Keep the user's chosen sea material and its palette animation.
  # The hull alone replaces floor art; the apron only blocks collision.
  if p.hull.has(pt):
   var off:=int(p.hull[pt].floor.offset)
   if not paint_groups.has(off):paint_groups[off]=[]
   paint_groups[off].append(pt)
  var corners:Array=[sea,sea,sea,sea];var solid:=1
  if p.hull.has(pt):
   var part:Dictionary=p.hull[pt];corners=part.rise.map(func(v):return sea+int(v));solid=part.solid
  patch[pt]={"corners":corners,"solid":solid,"restore":false}
 var result:Dictionary=doc
 for off in paint_groups:
  var pts:Array[Vector2i]=[];pts.assign(paint_groups[off])
  var paint:=C.paint_borrowed_tiles(result,source,pts,donor,off)
  if not paint.ok:return paint
  result=paint.document
 var relief:=C.Blank.set_cell_relief_patch(result,source,patch,true)
 if not relief.ok:return relief
 result=relief.document
 var m:=C.materialize(result,source)
 if not m.ok:return m
 var wall_rows:Dictionary={}
 for row in result.get("wall_tiles",[]):wall_rows[Vector3i(row.x,row.y,row.side)]=row
 var source_links:=0;var new_stern:=0
 for pt:Vector2i in p.hull:
  var part:Dictionary=p.hull[pt]
  for side in [1,2]:
   if not R.edge(m.bundle,l.width,l.height,pt.x,pt.y,side==2):continue
   var ref:Dictionary=part.walls.get(side,{})
   if ref.is_empty():
    if side==2 and pt.x==start.x+4+length:
     ref=style.body[posmod(pt.y-start.y,style.body.size())].wall;new_stern+=1
    else:return C.fail("Unqualified hull native wall at "+str(pt)+" side "+str(side))
   else:source_links+=1
   wall_rows[Vector3i(pt.x,pt.y,side)]={"x":pt.x,"y":pt.y,"side":side,"area":ref.area,"offset":ref.offset,"source_sha256":ref.source_sha256}
 result.wall_tiles=wall_rows.values()
 var generated:=_geom(start,length,style);result.composites.append_array(generated)
 C.normalize_schema(result)
 var final:=C.materialize(result,source)
 if not final.ok:return final
 if final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams:return C.fail("Vessel would create missing native wall or unsafe terrain seams: %d/%d."%[final.wall_missing,final.relief_unsafe_seams])
 var open:=0;var faces:=0
 for pt in p.hull:open+=int(p.hull[pt].solid==0)
 for row in generated:faces+=row.template.authored_mesh.size()
 return {"ok":true,"document":C.Blank.canonical(result),"plan":p,"style":style,"hull_cells":p.hull.size(),"deck_cells":open,"source_links":source_links,"authored_stern_links":new_stern,"mesh_faces":faces,"sea_level":sea}
