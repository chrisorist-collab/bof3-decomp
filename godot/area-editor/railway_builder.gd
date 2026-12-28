extends RefCounted
## Independent railway ribbon: exact source-qualified paired art, optional
## source-derived hillside profile. No minecart scripts or fabricated curves.
const C:=preload("res://area_codec.gd")
const S:=preload("res://railway_source.gd")
const F:=preload("res://cliff_builder.gd")
const P:=preload("res://room_builder.gd")
const D:=preload("res://composite_document.gd")
static func footprint(anchor:Vector2i,style:Dictionary,shape:Dictionary)->Dictionary:
 var length:=int(shape.length);var mode:=int(shape.mode);var high_pad:=int(shape.get("high_pad",1));var low_pad:=int(shape.get("low_pad",1))
 if length<4 or length>96 or length%2 or mode not in [0,1] or high_pad<1 or high_pad>6 or low_pad<1 or low_pad>6:return C.fail("Use an even 4-96 cell north/south rail length and 1-6 shoulder cells.")
 if mode==1 and (not style.get("shelf",false) or (high_pad>1 and not style.get("wide_high",false)) or (low_pad>1 and not style.get("wide_low",false))):return C.fail("This source style has no complete measured hillside and requested shoulder roles.")
 var cells:Dictionary={};var rails:Dictionary={};var trees:Array[Vector2i]=[]
 for y in length:
  var phase:=posmod(y-1,2)
  var rail_parts:Array=style.rows[phase]
  if mode==1 and y==0:rail_parts=style.start
  if mode==1 and y==length-1:rail_parts=style.end
  for x in 2:
   var p:=anchor+Vector2i(x,y);rails[p]=true
   cells[p]={"part":rail_parts[x],"rail":true,"rel":[0,0,0,0]}
  if mode==1:
   var bank:Dictionary=style.bank_rows[phase] if y>0 and y<length-1 else (style.bank_start if y==0 else style.bank_end)
   var lo:=-int(style.west)-high_pad;var hi:=int(style.east)+1+low_pad
   for x in range(lo,hi+1):
    if x in [0,1]:continue
    var key:=clampi(x,-int(style.west)-2,int(style.east)+3)
    var part:Dictionary=bank[key].duplicate(true);var p:=anchor+Vector2i(x,y)
    if x>int(style.east)+2 and style.has("neutral_low"):part.cap=style.neutral_low
    cells[p]={"part":part,"rail":false,"rel":part.corners}
 if mode==1 and bool(shape.get("tree_line",false)):
  var tree:Dictionary=style.get("trees",{})
  if tree.is_empty() or low_pad<int(tree.min_pad):return C.fail("Select a source-qualified tree style and at least %d lower apron cells, or turn off native trees."%int(tree.get("min_pad",4)))
  var idx:=0
  for y in range(2,length-1,int(tree.spacing)):
   var p:=anchor+Vector2i(int(tree.offsets[idx%2]),y)
   if not cells.has(p) or not cells.has(p+Vector2i.RIGHT):return C.fail("Native tree requires two painted apron cells.")
   trees.append(p);idx+=1
   for d:Vector2i in tree.shade:
    var q:=p+d
    if not cells.has(q) or cells[q].rel!=[style.low,style.low,style.low,style.low]:continue
    cells[q].part.cap=tree.shade[d]
 return {"ok":true,"cells":cells,"rails":rails,"trees":trees}
static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,family:int,anchor:Vector2i,shape:Dictionary)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open a custom AREA200 draft first.")
 var style:=S.learn(donor,family)
 if not style.ok:return style
 var plan:=footprint(anchor,style,shape)
 if not plan.ok:return plan
 if P._protected(doc,plan.cells):return C.fail("Track overlaps an authored object, navigation or interaction.")
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var old:=C.Blank.layout(doc,source);old.bundle=before.bundle
 var shelf:=int(shape.mode)==1;var level:int=style.z if shelf else 999
 for p:Vector2i in plan.cells:
  if p.x<1 or p.y<1 or p.x>=old.width-1 or p.y>=old.height-1:return C.fail("Railway and hillside shoulder exceed the canvas.")
  var c:=C.cell(old,p.x,p.y)
  if shelf:
   if c.tile and (c.code!=0 or c.corners!=[0,0,0,0]):return C.fail("Build the native hillside shelf on empty or level open zero-height ground.")
  else:
   if not c.tile or c.code not in [0,16] or c.corners.min()!=c.corners.max():return C.fail("Prepared track needs level painted terrain in both columns.")
   if level==999:level=c.corners[0]
   if c.corners[0]!=level:return C.fail("Native track is level north/south; no slope art was observed for this style.")
 var batches:Dictionary={};var patch:Dictionary={};var parts:Dictionary={}
 for p:Vector2i in plan.cells:
  var row:Dictionary=plan.cells[p];var part:Dictionary=row.part;var rel:Array=row.rel
  var heights:Array=[]
  for z in rel:heights.append(level+int(z))
  if heights.min()<-128 or heights.max()>127:return C.fail("Required rail bed exceeds the signed native height range.")
  # Exposed terminating edge is only qualified at original rail elevation.
  if not shelf and p.y==anchor.y+int(shape.length)-1:
   var below:=C.cell(old,p.x,p.y+1)
   if below.corners[0]<level or below.corners[1]<level:
    if level!=style.z or below.corners[0]!=0 or below.corners[1]!=0:return C.fail("Exposed railway end needs an observed native height profile or continuing level ground.")
    part=style.end[p.x-anchor.x]
  parts[p]=part
  if not batches.has(part.cap):batches[part.cap]=[]
  batches[part.cap].append(p);patch[p]={"corners":heights,"solid":1,"restore":false}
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
 for p:Vector2i in plan.cells:
  for q in [p,p+Vector2i.LEFT,p+Vector2i.UP]:
   if q.x>=1 and q.y>=1 and q.x<dims.x-1 and q.y<dims.y-1:touched[q]=true
 var refs:Dictionary={}
 for row in out.get("wall_tiles",[]):refs[Vector3i(row.x,row.y,row.side)]=row
 var walls:=0
 for p:Vector2i in touched:
  if not C.cell(layout,p.x,p.y).tile:continue
  for side in [1,2]:
   if not C.Records.edge(partial.bundle,dims.x,dims.y,p.x,p.y,side==2):continue
   var delta:=F.profile(partial.bundle,dims.x,dims.y,p,side)
   if not plan.cells.has(p):
    if delta!=F.profile(before.bundle,dims.x,dims.y,p,side):return C.fail("Railway would conflict with adjacent terrain or retaining faces.")
    continue
   var part:Dictionary=parts[p];var offset:int=part.east if side==2 else part.south
   if side==2 and plan.rails.has(p):
    if p.x!=anchor.x+1 or not style.has("drop") or delta!=Vector2i(int(style.drop),int(style.drop)):return C.fail("Track east retaining edge differs from the observed native drop.")
   elif side==1:
    var heights:Array=patch[p].corners
    if p.y!=anchor.y+int(shape.length)-1 or delta!=Vector2i(heights[2],heights[3]):return C.fail("Unobserved railway end/slope edge; use an open zero-height boundary.")
   if offset<0:return C.fail("Selected railway source lacks the required retaining edge art.")
   refs[Vector3i(p.x,p.y,side)]={"x":p.x,"y":p.y,"side":side,"area":donor.area,"offset":offset,"source_sha256":donor.source_sha256};walls+=1
 if not refs.is_empty():out.wall_tiles=refs.values()
 if not plan.trees.is_empty():
  var tree:Dictionary=style.trees
  var template:=D.new_document();template.name="Native railway apron tree";template.width=1;template.height=1;template.anchor_x=0;template.anchor_y=0;template.vegetation=true;template.native_vegetation=tree.record
  template.pieces=[D.ref(donor,{"offset":tree.offset,"category":6},0,0)]
  for p:Vector2i in plan.trees:out.composites.append({"x":p.x,"y":p.y,"template":template.duplicate(true)})
 var final:=C.materialize(out,source)
 if not final.ok:return final
 if final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams:return C.fail("Railway produced an unresolved wall or native terrain seam.")
 return {"ok":true,"document":C.Blank.canonical(out),"rails":plan.rails.size(),"banks":plan.cells.size()-plan.rails.size(),"walls":walls,"trees":plan.trees.size(),"level":level,"style":style,"plan":plan}
