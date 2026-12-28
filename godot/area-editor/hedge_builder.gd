extends RefCounted
## Independent raised hedge or masonry ribbon with true collision, native cap/face
## auto-selection and source-only lawn shadow transitions.
const C:=preload("res://area_codec.gd")
const S:=preload("res://hedge_source.gd")
const P:=preload("res://room_builder.gd")
const F:=preload("res://cliff_builder.gd")
const G:=preload("res://native_ground_palette.gd")
const CORNERS:=[Vector2i.ZERO,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.ONE]
static func footprint(points:Array[Vector2i],width:int,gap_start:int,gap_length:int)->Dictionary:
 if points.size()<2 or points.size()>65 or width<1 or width>4:return C.fail("Choose 2-65 cardinal path points and wall width 1-4.")
 var path:Array[Vector2i]=[];var used:Dictionary={}
 for i in range(1,points.size()):
  var a:=points[i-1];var b:=points[i];var diff:=b-a
  if diff==Vector2i.ZERO or (diff.x!=0 and diff.y!=0):return C.fail("Draw distinct cardinal path segments; add a corner for each turn.")
  var n:=absi(diff.x)+absi(diff.y);var d:=Vector2i(signi(diff.x),signi(diff.y))
  for j in range(n):
   var p:=a+d*j
   if used.has(p):return C.fail("Do not retrace a path segment; use a separate connected wall stroke.")
   path.append(p);used[p]=true
   if path.size()>180:return C.fail("Wall path is limited to 180 center cells.")
 if points[-1]!=points[0]:
  if used.has(points[-1]):return C.fail("The wall path retraces an existing center cell.")
  path.append(points[-1])
 var lo:=-(width-1)/2;var hi:=lo+width
 var cells:Dictionary={};var gap:Dictionary={}
 for p:Vector2i in path:
  for y in range(lo,hi):
   for x in range(lo,hi):cells[p+Vector2i(x,y)]=true
 if gap_start<0 or gap_length<0 or (gap_length>0 and (gap_start<1 or gap_start+gap_length>=path.size())):return C.fail("Choose a gate gap within a straight portion of the path.")
 if gap_length>0:
  var d:Vector2i=path[gap_start]-path[gap_start-1]
  for i in range(gap_start,gap_start+gap_length+1):
   if path[i]-path[i-1]!=d:return C.fail("Place the gate within a straight segment, away from corners.")
  var other:=Vector2i.DOWN if d.x!=0 else Vector2i.RIGHT
  for i in range(gap_start,gap_start+gap_length):
   for off in range(lo,hi):gap[path[i]+other*off]=true
  for p in gap:cells.erase(p)
 if cells.size()>1000 or cells.is_empty():return C.fail("Use at most 1000 wall cells per stroke.")
 return {"ok":true,"cells":cells,"gap":gap,"path":path}
static func _mask(cells:Dictionary,p:Vector2i)->int:
 var m:=0
 for d in 4:
  if cells.has(p+G.DIRS[d]):m|=1<<d
 return m
static func _shadow_mask(cells:Dictionary,p:Vector2i)->int:
 var m:=0
 for k in 4:
  var v:Vector2i=p+CORNERS[k]
  for d:Vector2i in CORNERS:
   if cells.has(v-d):m|=1<<k;break
 return m
static func _ref(row:Dictionary,donor:Dictionary)->bool:return int(row.get("area",-1))==int(donor.area) and str(row.get("source_sha256",""))==str(donor.source_sha256)
static func _flat(z:int,solid:bool)->Dictionary:return {"corners":[z,z,z,z],"solid":int(solid),"restore":false}
static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,family:int,points:Array[Vector2i],width:int,gap_start:int,gap_length:int,kind:String="hedge")->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open a custom AREA200 draft first.")
 var style:=S.learn(donor,family,kind)
 if not style.ok:return style
 var plan:=footprint(points,width,gap_start,gap_length)
 if not plan.ok:return plan
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var old:=C.Blank.layout(doc,source);old.bundle=before.bundle
 var refs:Dictionary={};var existing:Dictionary={}
 for row in doc.get("borrowed_tiles",[]):
  var p:=Vector2i(row.x,row.y);refs[p]=row
  if not _ref(row,donor) or not style.cap_offsets.has(int(row.offset)):continue
  var c:=C.cell(old,p.x,p.y)
  if c.code==16 and c.corners.min()==c.corners.max():existing[p]=int(c.corners[0])
 var base:=999
 for p:Vector2i in plan.cells:
  if p.x<2 or p.y<2 or p.x>=old.width-2 or p.y>=old.height-2:return C.fail("Wall and shaded lawn margin must fit the interior canvas.")
  var c:=C.cell(old,p.x,p.y)
  if existing.has(p):
   if base==999:base=int(existing[p])-int(style.height)
   if existing[p]!=base+style.height:return C.fail("Wall strokes cannot bridge differing native base heights.")
   continue
  if not c.tile or c.code!=0 or c.corners.min()!=c.corners.max() or not refs.has(p) or not _ref(refs[p],donor) or not style.ground_offsets.has(int(refs[p].offset)):return C.fail("Paint level related native lawn first; unrelated ground and structures are protected.")
  if base==999:base=c.corners[0]
  if c.corners[0]!=base:return C.fail("Wall strokes need a common level base.")
 var top:=base+int(style.height)
 if top>127 or base< -128:return C.fail("Wall exceeds signed native height range.")
 for p:Vector2i in plan.gap:
  var c:=C.cell(old,p.x,p.y)
  if not c.tile or c.code!=0 or c.corners!=[base,base,base,base]:return C.fail("Gate gap must contain actual open level ground.")
 var union:Dictionary={};var affected:Dictionary=plan.cells.duplicate();var added:=0
 for p in existing:
  if existing[p]==top:union[p]=true
 for p:Vector2i in plan.cells:
  if not union.has(p):added+=1
  union[p]=true
  for d:Vector2i in G.DIRS:
   if existing.get(p+d,999)==top:affected[p+d]=true
 if added==0:return C.fail("The stroke adds no new wall cells.")
 if P._protected(doc,affected):return C.fail("Wall would intersect protected scenery, spawn or navigation.")
 var parts:Dictionary={};var patch:Dictionary={};var batches:Dictionary={};var exact_caps:=0;var nearby_caps:=0
 for p:Vector2i in affected:
  var mask:=_mask(union,p);var sides:=0
  for side in [1,2]:
   var q:=p+(Vector2i.DOWN if side==1 else Vector2i.RIGHT)
   if union.has(q):continue
   var c:=C.cell(old,q.x,q.y)
   var edge:Array=[c.corners[0],c.corners[1] if side==1 else c.corners[2]]
   if edge!=[base,base]:return C.fail("Wall edge conflicts with existing raised terrain; prepare a level lawn.")
   sides|=side
  var part:=S.part(style,mask,sides)
  if part.is_empty():return C.fail("No native cap/face combination for the wall corner.")
  if part.mask==mask:exact_caps+=1
  else:nearby_caps+=1
  parts[p]=part;patch[p]=_flat(top,true)
  if not batches.has(part.cap):batches[part.cap]=[]
  batches[part.cap].append(p)
 var shadow:Dictionary={};var exact_shadow:=0;var nearby_shadow:=0;var retained:=0
 for p:Vector2i in affected:
  for dy in range(-1,2):
   for dx in range(-1,2):
    var q:=p+Vector2i(dx,dy)
    if union.has(q) or shadow.has(q):continue
    shadow[q]=true
 for p:Vector2i in shadow:
  var c:=C.cell(old,p.x,p.y);var row:Dictionary=refs.get(p,{})
  if c.code!=0 or not c.tile or c.corners!=[base,base,base,base] or not _ref(row,donor) or not style.ground_offsets.has(int(row.get("offset",-1))) or P._protected(doc,{p:true}):retained+=1;continue
  var shade:=S.shade(style,_shadow_mask(union,p))
  if shade.is_empty():retained+=1;continue
  if shade.exact:exact_shadow+=1
  else:nearby_shadow+=1
  shadow[p]=shade
  if not batches.has(shade.offset):batches[shade.offset]=[]
  batches[shade.offset].append(p)
 var out:=doc.duplicate(true)
 for off in batches:
  var points_batch:Array[Vector2i]=[];points_batch.assign(batches[off])
  var painted:=C.paint_borrowed_tiles(out,source,points_batch,donor,int(off))
  if not painted.ok:return painted
  out=painted.document
 var shaped:=C.Blank.set_cell_relief_patch(out,source,patch,true)
 if not shaped.ok:return shaped
 out=shaped.document
 var interim:=C.materialize(out,source)
 if not interim.ok:return interim
 var dims:=C.Blank.dimensions(out,source);var layout:=C.Blank.layout(out,source);layout.bundle=interim.bundle
 var walls:Dictionary={}
 for row in out.get("wall_tiles",[]):walls[Vector3i(row.x,row.y,row.side)]=row
 var faces:=0
 for p:Vector2i in affected:
  var part:Dictionary=parts[p]
  for side in [1,2]:
   if not C.Records.edge(interim.bundle,dims.x,dims.y,p.x,p.y,side==2):continue
   var delta:=F.profile(interim.bundle,dims.x,dims.y,p,side)
   var off:int=part.south if side==1 else part.east
   if delta!=Vector2i(style.height,style.height) or off<0:return C.fail("Unresolved source retaining face.")
   walls[Vector3i(p.x,p.y,side)]={"x":p.x,"y":p.y,"side":side,"area":donor.area,"offset":off,"source_sha256":donor.source_sha256};faces+=1
 if not walls.is_empty():out.wall_tiles=walls.values()
 var final:=C.materialize(out,source)
 if not final.ok:return final
 if final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams:return C.fail("Wall produced a missing face or an unsafe terrain seam.")
 return {"ok":true,"document":C.Blank.canonical(out),"plan":plan,"style":style,"union":union,"affected":affected,"parts":parts,"shadow":shadow,"base":base,"top":top,"added":added,"joined":affected.size()-added,"faces":faces,"cap_exact":exact_caps,"cap_nearby":nearby_caps,"shade_exact":exact_shadow,"shade_nearby":nearby_shadow,"unrelated_retained":retained}
