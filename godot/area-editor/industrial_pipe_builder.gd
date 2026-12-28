extends RefCounted
## Pipe relief derives only from actual AREA119 terrain links. A riser and
## graded outlet are separate authored cells, not a borrowed room layout.
const C:=preload("res://area_codec.gd")
const F:=preload("res://cliff_builder.gd")
const P:=preload("res://room_builder.gd")
static func _part(s:Dictionary,p:Vector2i,base:int)->Dictionary:
 var c:=C.cell(s,p.x,p.y)
 if c.tile==0 or c.code!=16 or C.height_lift(s,p.x,p.y)!=0:return {}
 var cap:int=s.tiles+4*c.tile;var b:PackedByteArray=s.bundle
 if not C.Borrow.validate(s,b.decode_u32(cap),true):return {}
 var links:Dictionary={}
 for side in [1,2]:
  var off:=C.Records.wall_offset(s,p.x,p.y,side==2)
  if off<0:continue
  if not C.Borrow.validate(s,b.decode_u32(off),true):return {}
  links[side]={"offset":off,"profile":F.profile(b,s.width,s.height,p,side)}
 return {"cap":cap,"relief":c.corners.map(func(z):return int(z)-base),"links":links}
static func learn(s:Dictionary)->Dictionary:
 if int(s.get("area",-1))!=119:return C.fail("Select AREA119 for native metal pipe forms.")
 var posts:Array=[];var complete:Array=[]
 for y in range(1,s.height-2):
  for x in range(1,s.width-7):
   var p:=Vector2i(x,y);var c:=C.cell(s,x,y)
   if not c.tile or c.code!=16 or c.corners.min()!=c.corners.max():continue
   var lower:=C.cell(s,x,y+1)
   if lower.code!=0 or not lower.tile or lower.corners.min()!=lower.corners.max() or c.corners[0]-lower.corners[0]!=32:continue
   var base:int=lower.corners[0];var top:=_part(s,p,base)
   if top.is_empty() or not top.links.has(1) or not top.links.has(2) or top.links[1].profile!=Vector2i(32,32):continue
   var word:int=s.bundle.decode_u32(top.cap)
   if word==0x65800047 and top.links[2].profile==Vector2i(32,32):
    posts.append({"p":p,"base":base,"part":top});continue
   if word!=0x41800065 or top.links[2].profile!=Vector2i(24,24):continue
   var parts:Array=[top];var good:=true
   for i in range(1,6):
    var q:=p+Vector2i(i,0);var n:=_part(s,q,base)
    if n.is_empty() or not n.links.has(1):good=false;break
    var expected:=[0x01800064,0x01800065,0x01800065,0x01800066,0x14870136]
    if s.bundle.decode_u32(n.cap)!=expected[i-1] or n.relief!=([8,8,8,8] if i<5 else [8,0,8,0]) or n.links[1].profile!=(Vector2i(8,8) if i<5 else Vector2i(8,0)) or n.links.has(2):good=false;break
    var f:=C.cell(s,q.x,q.y+1)
    if f.code!=0 or f.corners!=[base,base,base,base]:good=false;break
    parts.append(n)
   if good and parts.size()==6:complete.append({"p":p,"base":base,"parts":parts})
 if posts.is_empty() or complete.is_empty():return C.fail("Native pipe column or riser/grade sequence not found.")
 return {"ok":true,"area":s.area,"posts":posts,"run":complete[0],"observations":complete.size()}
static func footprint(anchor:Vector2i,kind:int,length:int)->Array[Vector2i]:
 var result:Array[Vector2i]=[]
 for i in (1 if kind==0 else length+2):result.append(anchor+Vector2i(i,0))
 return result
static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,anchor:Vector2i,kind:int,length:int)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open an authored custom AREA200 draft first.")
 var style:=learn(donor)
 if not style.ok:return style
 if kind not in [0,1] or length<3:return C.fail("Use a post or at least three pipe run cells.")
 var points:=footprint(anchor,kind,length);var plan:Dictionary={}
 for i in points.size():
  plan[points[i]]=style.posts[0].part if kind==0 else style.run.parts[0 if i==0 else 1 if i==1 else 4 if i==length else 5 if i==length+1 else 2]
 return apply_plan(doc,source,donor,anchor,plan,"Pipe")

## Shared native terrain-module compiler. No source scenario or actor codes.
static func apply_plan(doc:Dictionary,source:Dictionary,donor:Dictionary,anchor:Vector2i,plan:Dictionary,label:String)->Dictionary:
 var points:=plan.keys();var before:=C.materialize(doc,source)
 if not before.ok:return before
 var l:=C.Blank.layout(doc,source);l.bundle=before.bundle
 var free:bool=doc.get("design_override",false)
 var covered:Dictionary=plan
 if P._protected(doc,covered) and not free:return C.fail(label+" overlaps existing authored scenery or navigation; keep your design if intended.")
 var base_cell:=C.cell(l,anchor.x,anchor.y)
 if not base_cell.ok:return C.fail(label+" footprint outside canvas.")
 var base:int=base_cell.corners[0]
 var batches:Dictionary={};var patch:Dictionary={}
 for i in points.size():
  var p:Vector2i=points[i]
  if p.x<1 or p.y<1 or p.x>=l.width-2 or p.y>=l.height-2:return C.fail(label+" footprint and one-cell clearance must fit inside canvas.")
  var c:=C.cell(l,p.x,p.y)
  if not free and (c.tile==0 or c.code!=0 or c.corners!=[base,base,base,base]):return C.fail(label+" footprint needs open level painted floor; keep your design to overwrite.")
  if C.height_lift(l,p.x,p.y)!=0:return C.fail(label+" cannot replace an existing secondary height table.")
  var part:Dictionary=plan[p]
  if base+int(part.relief.max())>127 or base+int(part.relief.min())< -128:return C.fail(label+" rise exceeds signed native terrain storage.")
  if not batches.has(part.cap):batches[part.cap]=[]
  batches[part.cap].append(p)
  patch[p]={"corners":part.relief.map(func(z):return base+int(z)),"solid":int(part.get("solid",1)),"restore":false}
  for q in [p+Vector2i.DOWN,p+Vector2i.RIGHT]:
   if covered.has(q):continue
   var n:=C.cell(l,q.x,q.y)
   if not free and (n.tile==0 or n.code!=0 or n.corners!=[base,base,base,base]):return C.fail(label+" side foundation needs level adjacent floor; keep your design to retain its terrain.")
 var out:=doc.duplicate(true)
 for off in batches:
  var cells:Array[Vector2i]=[];cells.assign(batches[off])
  var paint:=C.paint_borrowed_tiles(out,source,cells,donor,off)
  if not paint.ok:return paint
  out=paint.document
 var shaped:=C.Blank.set_cell_relief_patch(out,source,patch,true)
 if not shaped.ok:return shaped
 out=shaped.document
 var mid:=C.materialize(out,source)
 if not mid.ok:return mid
 var refs:Dictionary={};var faces:=0
 for row in out.get("wall_tiles",[]):refs[Vector3i(row.x,row.y,row.side)]=row
 for p:Vector2i in plan:
  for side in [1,2]:
   var key:=Vector3i(p.x,p.y,side);refs.erase(key)
   var actual:=C.Records.edge(mid.bundle,l.width,l.height,p.x,p.y,side==2)
   var link:Dictionary=plan[p].links.get(side,{})
   if not actual:continue
   if link.is_empty() or F.profile(mid.bundle,l.width,l.height,p,side)!=link.profile:
    if free:continue
    return C.fail(label+" side footprint does not match a native retaining profile.")
   refs[key]={"x":p.x,"y":p.y,"side":side,"area":donor.area,"offset":link.offset,"source_sha256":donor.source_sha256}
   # Only callers with explicit original suppressed-east witnesses use
   # this; area_codec independently verifies cap and both corner fields.
   if link.get("suppressed",false):refs[key].suppressed=true
   faces+=1
 out.wall_tiles=refs.values()
 var final:=C.materialize(out,source)
 if not final.ok:return final
 if not free and (final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams):return C.fail(label+" footprint introduces unmatched edges.")
 return {"ok":true,"document":C.Blank.canonical(out),"cells":points.size(),"faces":faces,"base":base,"plan":plan}
