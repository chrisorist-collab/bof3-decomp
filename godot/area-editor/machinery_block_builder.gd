extends RefCounted
## Independent rectangular patterned solid machine block: native cap
## references, real terrain height/collision, native positive and rotated reverse fascia.
const Reverse:=preload("res://machinery_reverse_fascia.gd")
const C:=preload("res://area_codec.gd")
const S:=preload("res://machinery_block_source.gd")
const R:=preload("res://pattern_border_source.gd")
const G:=preload("res://native_ground_palette.gd")
const T:=preload("res://native_tiles.gd")
const F:=preload("res://cliff_builder.gd")
const P:=preload("res://pool_builder.gd")

static func footprint(anchor:Vector2i,size:Vector2i,style:Dictionary,donor:Dictionary)->Dictionary:
 if not style.get("ok",false):return style
 if not style.widths.has(size.x) or not style.depths.has(size.y):return C.fail("Choose source-qualified even core dimensions.")
 var south:=S.sequence(style.south,size.x);var east:=S.sequence(style.east,size.y)
 if south.size()!=size.x or east.size()!=size.y:return C.fail("No native ordered fascia sequence fits these dimensions.")
 var parts:Dictionary={};var margin:Dictionary={}
 for y in range(-1,size.y+1):
  for x in range(-1,size.x+1):
   var q:=Vector2i(x,y);var role:=R.role(q,size);var part:Dictionary
   if role.is_empty():part={"cap":int(donor.tiles)+4*int(style.field[posmod(x,2)+2*posmod(y,2)]),"south":-1,"east":-1}
   elif role in ["S0","S1"]:part=south[x]
   elif role in ["E0","E1"]:part=east[y]
   else:part=style.caps[role]
   parts[anchor+q]=part
 for y in range(-2,size.y+2):
  for x in range(-2,size.x+2):
   var p:=anchor+Vector2i(x,y)
   if not parts.has(p):margin[p]=true
 return {"ok":true,"parts":parts,"margin":margin,"south":south,"east":east}

static func apply(doc:Dictionary,target:Dictionary,donor:Dictionary,anchor:Vector2i,size:Vector2i,family:int,replace:bool=false,stack:bool=false)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open an authored custom AREA200 draft first.")
 var g:=G.new(donor,T.new(donor));var style:=S.learn(g,family)
 var refs:Dictionary={}
 for r:Dictionary in doc.get("borrowed_tiles",[]):refs[Vector2i(r.x,r.y)]=r
 if stack:
  if not style.get("ok",false) or int(style.get("stack_witnesses",0))<2:return C.fail("This source lacks two observed complete stacked solid fascia foundations.")
  var selected:Dictionary=refs.get(anchor,{})
  if int(selected.get("area",-1))!=int(donor.area) or selected.get("source_sha256","")!=donor.source_sha256 or selected.has("orientation") or selected.has("join"):return C.fail("Select the matching solid patterned block's interior.")
  var slot:int=style.field.find((int(selected.offset)-int(donor.tiles))/4)
  if slot<0:return C.fail("Select an interior pattern square, not the lower block's trim.")
  anchor=anchor-Vector2i(slot%2,slot/2)+Vector2i.ONE
 var plan:=footprint(anchor,size,style,donor)
 if not plan.ok:return plan
 if P._protected(doc,plan.parts):return C.fail("Block overlaps an authored object, spawn, interaction or navigation region.")
 for r:Dictionary in doc.get("wall_tiles",[]):
  if plan.parts.has(Vector2i(r.x,r.y)):return C.fail("Block overlaps an authored retaining wall.")
 var before:=C.materialize(doc,target)
 if not before.ok:return before
 var l:=C.Blank.layout(doc,target);l.bundle=before.bundle
 var level:=999
 for p:Vector2i in plan.parts.keys()+plan.margin.keys():
  if p.x<1 or p.y<1 or p.x>=l.width-1 or p.y>=l.height-1:return C.fail("Complete block and one-cell level margin must fit inside the canvas.")
  var c:=C.cell(l,p.x,p.y)
  if c.corners.min()!=c.corners.max() or (stack and (c.tile==0 or c.code!=16)) or (not stack and c.tile!=0 and c.code!=0):return C.fail("Stacking requires a solid flat patterned foundation and margin." if stack else "Prepare a flat open foundation and margin; solid objects, slopes and native actions are protected.")
  if level==999:level=c.corners[0]
  if c.corners[0]!=level:return C.fail("The whole foundation and margin must be at one height.")
  if stack:
   var r:Dictionary=refs.get(p,{})
   if int(r.get("area",-1))!=int(donor.area) or r.get("source_sha256","")!=donor.source_sha256 or r.has("orientation") or r.has("join"):return C.fail("Stacking requires the matching native solid block material throughout.")
   if plan.parts.has(p):
    var local:=p-(anchor-Vector2i.ONE);var expected:int=int(donor.tiles)+4*int(style.field[posmod(local.x,2)+2*posmod(local.y,2)])
    if int(r.offset)!=expected:return C.fail("Upper block must cover complete underlying floor squares and preserve the lower rim or insets.")
  elif plan.parts.has(p) and c.tile!=0 and not replace:return C.fail("Existing floor would be replaced. Enable Replace ordinary open ground if intended.")
 var top:int=level+int(style.rise)
 if top>127:return C.fail("The measured native block rise exceeds the signed height range.")
 var batches:Dictionary={};var patch:Dictionary={}
 for p:Vector2i in plan.parts:
  var off:int=plan.parts[p].cap
  if not batches.has(off):batches[off]=[]
  batches[off].append(p)
  patch[p]={"corners":[top,top,top,top],"solid":1,"restore":false}
 var out:=doc.duplicate(true)
 for off:int in batches:
  var points:Array[Vector2i]=[];points.assign(batches[off]);var result:=C.paint_borrowed_tiles(out,target,points,donor,off)
  if not result.ok:return result
  out=result.document
 var shaped:=C.Blank.set_cell_relief_patch(out,target,patch,true)
 if not shaped.ok:return shaped
 out=shaped.document
 var mid:=C.materialize(out,target)
 if not mid.ok:return mid
 var dims:=C.Blank.dimensions(out,target);var walls:Dictionary={};var faces:=0
 for r:Dictionary in out.get("wall_tiles",[]):walls[Vector3i(r.x,r.y,r.side)]=r
 for p:Vector2i in plan.parts:
  var part:Dictionary=plan.parts[p]
  for side in [1,2]:
   var off:int=part.south if side==1 else part.east
   var actual:bool=C.Records.edge(mid.bundle,dims.x,dims.y,p.x,p.y,side==2)
   if actual!=(off>=0):return C.fail("Native block cap and fascia topology disagree.")
   if not actual:continue
   if F.profile(mid.bundle,dims.x,dims.y,p,side)!=Vector2i(style.rise,style.rise):return C.fail("Block cannot realize the native fascia drop.")
   walls[Vector3i(p.x,p.y,side)]={"x":p.x,"y":p.y,"side":side,"area":donor.area,"offset":off,"source_sha256":donor.source_sha256};faces+=1
 if not walls.is_empty():out.wall_tiles=walls.values()
 var final:=C.materialize(out,target)
 if not final.ok:return final
 if final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams:return C.fail("Block would introduce missing retaining faces or unsafe seams.")
 l.bundle=final.bundle
 for p:Vector2i in plan.parts:
  var c:=C.cell(l,p.x,p.y)
  if c.tile==0 or c.corners!=[top,top,top,top] or c.code!=16:return C.fail("Block top is not uniformly solid at the measured height.")
 var reverse:=Reverse.complete(out,target,donor,plan,anchor,size,level,int(style.rise))
 if not reverse.ok:return reverse
 return {"ok":true,"document":C.Blank.canonical(reverse.document),"reverse_faces":reverse.faces,"plan":plan,"style":style,"anchor":anchor,"stack":stack,"base":level,"top":top,"solid_cells":plan.parts.size(),"faces":faces}

## Repair an already authored native-machine perimeter without changing
## its top, terrain geometry, collision, positive fascia or stacked tier.
static func repair(doc:Dictionary,target:Dictionary,donor:Dictionary,anchor:Vector2i,size:Vector2i,family:int)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open an authored custom AREA200 draft first.")
 var g:=G.new(donor,T.new(donor));var style:=S.learn(g,family)
 var plan:=footprint(anchor,size,style,donor)
 if not plan.ok:return plan
 var before:=C.materialize(doc,target)
 if not before.ok:return before
 var layout:=C.Blank.layout(doc,target);layout.bundle=before.bundle
 var first:=anchor-Vector2i.ONE;var bounds:=Rect2i(Vector2i.ONE,Vector2i(layout.width-2,layout.height-2))
 if not bounds.has_point(first-Vector2i.ONE) or not bounds.has_point(anchor+size+Vector2i.ONE):return C.fail("Complete block and margin must fit.")
 var c:=C.cell(layout,first.x,first.y);var top:int=c.corners[0]
 var refs:Dictionary={};var walls:Dictionary={}
 for row:Dictionary in doc.get("borrowed_tiles",[]):refs[Vector2i(row.x,row.y)]=row
 for row:Dictionary in doc.get("wall_tiles",[]):walls[Vector3i(row.x,row.y,row.side)]=row
 for p:Vector2i in plan.parts:
  var local:=p-anchor;var cell:=C.cell(layout,p.x,p.y)
  if cell.code!=16 or cell.corners.min()<top:return C.fail("Select a complete solid machine block with the correct dimensions.")
  var role:=R.role(local,size)
  if role.is_empty():continue
  var ref:Dictionary=refs.get(p,{})
  if cell.corners!=[top,top,top,top] or int(ref.get("area",-1))!=int(donor.area) or ref.get("source_sha256","")!=donor.source_sha256 or ref.has("orientation") or ref.has("join"):return C.fail("Machine rim is not the matching native phase and elevation.")
  var expected:int=plan.parts[p].cap
  var actual:int=ref.get("offset",-1)
  if actual<0:return C.fail("Missing machine rim art.")
  var a:=g.decoder.floor_texture_word(donor.bundle.decode_u32(actual))
  var b:=g.decoder.floor_texture_word(donor.bundle.decode_u32(expected))
  if a==null or b==null or a.get_image().get_data()!=b.get_image().get_data():return C.fail("Machine rim does not match the native role; select its exact dimensions.")
  for side in [1,2]:
   var off:int=plan.parts[p].south if side==1 else plan.parts[p].east
   if off<0:continue
   var row:Dictionary=walls.get(Vector3i(p.x,p.y,side),{})
   if int(row.get("area",-1))!=int(donor.area) or row.get("source_sha256","")!=donor.source_sha256 or bool(row.get("suppressed",false)) or int(row.get("offset",-1))<0 or donor.bundle.decode_u32(int(row.offset))!=donor.bundle.decode_u32(off) or F.profile(before.bundle,layout.width,layout.height,p,side)!=Vector2i(style.rise,style.rise):return C.fail("Positive native fascia must match the full existing perimeter.")
 var result:=Reverse.complete(doc,target,donor,plan,anchor,size,top-int(style.rise),int(style.rise))
 if not result.ok:return result
 return {"ok":true,"document":result.document,"reverse_faces":result.faces,"added":result.added}
