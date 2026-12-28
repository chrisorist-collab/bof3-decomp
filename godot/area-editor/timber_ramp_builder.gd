extends RefCounted
## Create a new welded wooden ramp shaft between existing lower and upper
## landings. The source supplies only exact oriented art and measured grades.
const C:=preload("res://area_codec.gd")
const S:=preload("res://timber_ramp_source.gd")
const W:=preload("res://timber_source.gd")
const F:=preload("res://cliff_builder.gd")
const P:=preload("res://room_builder.gd")
static func footprint(anchor:Vector2i,style:Dictionary)->Dictionary:
 if not style.get("ok",false):return style
 var cells:Dictionary={};var slope:Dictionary={};var flanks:Dictionary={};var foot:Dictionary={};var upper:Dictionary={};var exit:Dictionary={}
 for x in range(-1,3):upper[anchor+Vector2i(x,0)]=true
 for i in int(style.courses):
  var y:=i+1
  for x in 2:
   var p:=anchor+Vector2i(x,y);slope[p]=Vector2i(x,i);cells[p]=true
  for x in [-1,2]:
   var p:=anchor+Vector2i(x,y);flanks[p]=Vector2i(x,i);cells[p]=true
 for x in 2:
  var p:=anchor+Vector2i(x,int(style.courses)+1);foot[p]=x;cells[p]=true
  exit[p+Vector2i.DOWN]=true
 return {"ok":true,"cells":cells,"slope":slope,"flanks":flanks,"foot":foot,"upper":upper,"exit":exit}
static func _flat(z:int,solid:bool)->Dictionary:return {"corners":[z,z,z,z],"solid":int(solid),"restore":false}
static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,family:int,anchor:Vector2i)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open an authored custom AREA200 draft first.")
 var style:=S.learn(donor,family)
 if not style.ok:return style
 var walls:=W.learn(donor,family)
 if not walls.ok:return walls
 var plan:=footprint(anchor,style)
 var protected:Dictionary=plan.cells.duplicate();protected.merge(plan.upper);protected.merge(plan.exit)
 if P._protected(doc,protected):return C.fail("The access ramp intersects protected scenery, spawn or navigation.")
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var old:=C.Blank.layout(doc,source);old.bundle=before.bundle
 for p:Vector2i in protected:
  if p.x<1 or p.y<1 or p.x>=old.width-1 or p.y>=old.height-1:return C.fail("Ramp and landings must fit inside the map.")
 var top:int=C.cell(old,anchor.x,anchor.y).corners[0];var base:=top-int(style.height)
 if base< -128 or top>127:return C.fail("Access ramp exceeds signed native height range.")
 for p:Vector2i in plan.upper:
  var c:=C.cell(old,p.x,p.y)
  if not c.tile or c.corners!=[top,top,top,top] or (p.x in [anchor.x,anchor.x+1] and c.code!=0):return C.fail("Select the first of two open cells at the south edge of a four-cell-wide upper landing.")
 for p:Vector2i in plan.exit:
  var c:=C.cell(old,p.x,p.y)
  if not c.tile or c.code!=0 or c.corners!=[base,base,base,base]:return C.fail("Prepare two open level lower approach cells at the foot of the ramp.")
 for p:Vector2i in plan.cells:
  var c:=C.cell(old,p.x,p.y)
  if c.corners!=[base,base,base,base] or (c.tile and c.code!=0):return C.fail("Ramp construction requires empty or open level lower ground; existing structures stay intact.")
 var parts:Dictionary={};var patch:Dictionary={};var batches:Dictionary={}
 for p:Vector2i in plan.slope:
  var q:Vector2i=plan.slope[p];var hi:=top-q.y*int(style.grade);var lo:=hi-int(style.grade)
  patch[p]={"corners":[hi,hi,lo,lo],"solid":0,"restore":false};parts[p]=style.rows[q.y].ramp[q.x]
 for p:Vector2i in plan.flanks:
  var q:Vector2i=plan.flanks[p];patch[p]=_flat(top,true);parts[p]=style.rows[q.y].left if q.x<0 else style.rows[q.y].right
 for p:Vector2i in plan.foot:
  patch[p]=_flat(base,false);parts[p]=style.foot[plan.foot[p]]
 for p:Vector2i in patch:
  var off:int=parts[p].cap
  if not batches.has(off):batches[off]=[]
  batches[off].append(p)
 var out:=doc.duplicate(true)
 for off in batches:
  var points:Array[Vector2i]=[];points.assign(batches[off])
  var painted:=C.paint_borrowed_tiles(out,source,points,donor,off)
  if not painted.ok:return painted
  out=painted.document
 var shaped:=C.Blank.set_cell_relief_patch(out,source,patch,true)
 if not shaped.ok:return shaped
 out=shaped.document
 var interim:=C.materialize(out,source)
 if not interim.ok:return interim
 var dims:=C.Blank.dimensions(out,source);var layout:=C.Blank.layout(out,source);layout.bundle=interim.bundle
 var touched:Dictionary={}
 for p:Vector2i in patch:
  for q in [p,p+Vector2i.UP,p+Vector2i.LEFT]:
   if q.x>=1 and q.y>=1 and q.x<dims.x-1 and q.y<dims.y-1:touched[q]=true
 var refs:Dictionary={}
 for row in out.get("wall_tiles",[]):refs[Vector3i(row.x,row.y,row.side)]=row
 var faces:=0;var outside_faces:=0
 for p:Vector2i in touched:
  if not C.cell(layout,p.x,p.y).tile:continue
  for axis in [1,2]:
   if not C.Records.edge(interim.bundle,dims.x,dims.y,p.x,p.y,axis==2):continue
   var delta:=F.profile(interim.bundle,dims.x,dims.y,p,axis)
   var key:=Vector3i(p.x,p.y,axis)
   if not patch.has(p):
    if delta!=F.profile(before.bundle,dims.x,dims.y,p,axis):return C.fail("Ramp conflicts with a neighboring authored retaining face.")
    continue
   var off:=-1
   var row:Dictionary=parts[p];var want:Vector2i=row.s if axis==1 else row.e
   var original:int=row.south if axis==1 else row.east
   if plan.flanks.has(p):
    var role:Vector2i=plan.flanks[p]
    if original>=0 and want==delta:off=original
    elif role.x==2 and axis==2 and delta.x>=0 and delta.y>=0:
     # An outer edge against a user-authored level can be shorter than the
     # source void edge. Reuse an exactly observed dark native height.
     off=W.edge_ref(walls,axis,delta,false)
     if off>=0:outside_faces+=1
    if off<0:return C.fail("No exact native retaining face at %s, %s."%[p,delta])
   elif plan.foot.has(p) and refs.has(key) and delta==F.profile(before.bundle,dims.x,dims.y,p,axis):
    continue
   else:return C.fail("Access ramp would introduce an unwelded walking edge.")
   refs[key]={"x":p.x,"y":p.y,"side":axis,"area":donor.area,"offset":off,"source_sha256":donor.source_sha256};faces+=1
 if not refs.is_empty():out.wall_tiles=refs.values()
 var final:=C.materialize(out,source)
 if not final.ok:return final
 if final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams:return C.fail("The ramp introduced an unresolved native edge.")
 # Verify both two-cell routes against actual compiled signed corners,
 # including the unchanged upper and lower approach cells.
 layout=C.Blank.layout(out,source);layout.bundle=final.bundle
 for x in 2:
  for i in range(int(style.courses)+2):
   var a:=C.cell(layout,anchor.x+x,anchor.y+i);var b:=C.cell(layout,anchor.x+x,anchor.y+i+1)
   if a.code!=0 or b.code!=0 or a.corners[2]!=b.corners[0] or a.corners[3]!=b.corners[1]:return C.fail("Compiled ramp does not connect both open landings.")
 return {"ok":true,"document":C.Blank.canonical(out),"plan":plan,"style":style,"base":base,"top":top,"grade":style.grade,"slope_cells":plan.slope.size(),"flank_cells":plan.flanks.size(),"foot_cells":plan.foot.size(),"faces":faces,"outer_faces":outside_faces}
