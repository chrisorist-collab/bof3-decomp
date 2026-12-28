extends RefCounted
## Native AREA119 two-lane metal staircase, with actual signed terrain,
## asymmetric retaining profiles and exact source traversal at its foot.
const C:=preload("res://area_codec.gd")
const F:=preload("res://cliff_builder.gd")
const P:=preload("res://room_builder.gd")
const Reverse:=preload("res://reverse_retaining_builder.gd")
const SHA:="474c1d0aa6e0937f3a64ec5dcbf315bf5a644fa5bbc22b6b87200c023b0cb547"
const WITNESS:=Vector2i(64,69)
const HIGH_PHASE:=[9,154,87,39]
const LOW_PHASE:=[364,126,358,356]

static func _cap(d:Dictionary,tile:int)->int:
 return int(d.tiles)+4*tile

static func _part(d:Dictionary,p:Vector2i,z:int,cap_id:int,corners:Array,code:int=0)->Dictionary:
 var c:=C.cell(d,p.x,p.y)
 if not c.ok or int(c.tile)!=cap_id or int(c.code)!=code or c.corners!=corners.map(func(v):return int(v)+z) or C.height_lift(d,p.x,p.y)!=0:return {}
 var off:=_cap(d,cap_id)
 if not C.Borrow.validate(d,d.bundle.decode_u32(off),true):return {}
 return {"cap":off,"relative":corners.duplicate(),"native":p,"code":code,"links":{}}

static func _link(d:Dictionary,p:Vector2i,side:int,profile:Vector2i)->Dictionary:
 var off:=C.Records.wall_offset(d,p.x,p.y,side==2)
 if off<0 or F.profile(d.bundle,d.width,d.height,p,side)!=profile or not C.Borrow.validate(d,d.bundle.decode_u32(off),true):return {}
 return {"offset":off,"profile":profile}

static var _style:Dictionary={}
static var _reverse_style:Dictionary={}
static func learn(d:Dictionary)->Dictionary:
 if not d.get("ok",false) or int(d.area)!=119 or str(d.source_sha256)!=SHA:return C.fail("Choose native AREA119 industrial staircase artwork.")
 if not _style.is_empty():return _style
 var parts:Dictionary={};var count:=0
 # Source local footprint includes the upper approach, retained high bank,
 # stair faces, split-layer threshold and lower receiving landing.
 var caps:=[[39,87,494],[540,649,542],[548,649,550],[554,653,556],[560,364,126],[562,358,356]]
 for row in 6:
  var y:=row-1
  for col in 3:
   var q:=Vector2i(col-1,y);var c:Array=[24,24,24,24];var code:=0
   if col>0 and y>=0 and y<=2:c=[24-8*y,24-8*y,16-8*y,16-8*y]
   elif col>0 and y>=3:c=[0,0,0,0];code=32 if y==3 else 0
   var part:=_part(d,WITNESS+q,8,int(caps[row][col]),c,code)
   if part.is_empty():return C.fail("Native stair profile differs at "+str(WITNESS+q)+".")
   if (col==0 and y>=0) or (col==2 and y<=2):
    var profile:=Vector2i(24,24)
    if col==0 and y<=2:profile=Vector2i(8*y,8*(y+1))
    if col==2 and y>=0:profile=Vector2i(24-8*y,16-8*y)
    var link:=_link(d,WITNESS+q,2,profile)
    if link.is_empty():return C.fail("Native staircase asymmetric retaining face changed.")
    part.links[2]=link;count+=1
   parts[q]=part
 var widths:=PackedByteArray()
 for e:Dictionary in d.entries:
  if int(e.type)==0 and int(e.address)==0x80032000:widths=d.archive.slice(e.offset,e.offset+e.size)
 for x in [0,1]:
  var p:=WITNESS+Vector2i(x,3);var i:=p.y*int(d.width)+p.x
  if widths.size()<=i/2 or (int(widths[i/2]&15) if i&1 else int(widths[i/2]>>4))!=0 or not C.source_walk_code(32):return C.fail("Native staircase foot reach-code proof unavailable.")
 # Independent deck edge roles, verified at real 32-to-8 transitions.
 var east:Dictionary={};var south:Dictionary={}
 for witness in [Vector2i(65,68),Vector2i(65,67)]:
  var row:=_link(d,witness,2,Vector2i(24,24))
  if row.is_empty():return C.fail("Native east industrial deck edge missing.")
  east[posmod(witness.y,2)]={"cap":_cap(d,int(C.cell(d,witness.x,witness.y).tile)),"link":row}
 for witness in [Vector2i(14,3),Vector2i(13,3)]:
  var row:=_link(d,witness,1,Vector2i(24,24))
  if row.is_empty():return C.fail("Native south industrial deck edge missing.")
  south[posmod(witness.x,2)]={"cap":_cap(d,int(C.cell(d,witness.x,witness.y).tile)),"link":row}
 _style={"ok":true,"parts":parts,"east":east,"south":south,"faces":count,"witness":WITNESS,"drop":24,"courses":3}
 return _style

## Optional independently sized mezzanine cut into the full lower floor.
## The left bank extends beyond the lower landing; the stair is not a
## copied AREA layout.  The selected cell is the first descending tread.
static func footprint(anchor:Vector2i,make_deck:bool,width:int=8,depth:int=7,tail:int=6)->Array[Vector2i]:
 var covered:Dictionary={}
 if make_deck:
  for y in range(-depth,tail):
   for x in range(2-width,2):
    if y>=0 and x>=0:continue
    covered[anchor+Vector2i(x,y)]=true
 for y in range(-1,5):
  for x in range(-1,2):covered[anchor+Vector2i(x,y)]=true
 var out:Array[Vector2i]=[];out.assign(covered.keys());return out

static func _plan(d:Dictionary,style:Dictionary,anchor:Vector2i,make_deck:bool,width:int,depth:int,tail:int)->Dictionary:
 var plan:Dictionary={}
 if make_deck:
  for y in range(-depth,tail):
   for x in range(2-width,2):
    if y>=0 and x>=0:continue
    var q:=Vector2i(x,y);var p:=WITNESS+q
    var tile:int=HIGH_PHASE[posmod(p.x,2)+2*posmod(p.y,2)]
    var row:Dictionary={"cap":_cap(d,tile),"relative":[24,24,24,24],"links":{},"code":0}
    if x==1 and y<0:
     var edge:Dictionary=style.east[posmod(p.y,2)];row.cap=edge.cap;row.links[2]=edge.link
    elif x==-1 and y>=0:
     var part:Dictionary=style.parts[Vector2i(-1,3 if y%2 else 4)];row.cap=part.cap;row.links[2]=part.links[2]
    if y==tail-1:
     var edge:Dictionary=style.south[posmod(p.x,2)]
     if not row.links.has(2):row.cap=edge.cap
     row.links[1]=edge.link
    plan[anchor+q]=row
 for q:Vector2i in style.parts:plan[anchor+q]=style.parts[q].duplicate(true)
 return plan

static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,anchor:Vector2i,make_deck:bool=true,width:int=8,depth:int=7,tail:int=6)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open an authored custom AREA200 draft first.")
 var style:=learn(donor)
 if not style.ok:return style
 if make_deck and (width<3 or depth<1 or tail<6 or width>254 or depth>254 or tail>254):return C.fail("The mezzanine must include its two stair lanes, a side bank and complete lower landing.")
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var old:=C.Blank.layout(doc,source);old.bundle=before.bundle
 var plan:=_plan(donor,style,anchor,make_deck,width,depth,tail)
 var free:bool=doc.get("design_override",false)
 if P._protected(doc,plan) and not free:return C.fail("Stair or platform footprint overlaps existing authored scenery or navigation; keep your design if intended.")
 var low_cell:=C.cell(old,anchor.x+2,anchor.y)
 var start_cell:=C.cell(old,anchor.x,anchor.y-1)
 if not low_cell.ok or not start_cell.ok or not low_cell.tile or not start_cell.tile:return C.fail("Paint the lower floor and upper approach footprint first.")
 var base:int=low_cell.corners[0] if make_deck else int(start_cell.corners[0])-24
 if base< -128 or base+24>127:return C.fail("Stair elevation exceeds the signed native range.")
 var batches:Dictionary={};var patch:Dictionary={};var walks:Array=[];var covered:Dictionary={}
 for p:Vector2i in plan:
  var c:=C.cell(old,p.x,p.y)
  if p.x<1 or p.y<1 or p.x>=old.width-1 or p.y>=old.height-1:return C.fail("Stair and platform footprint must fit inside the map.")
  if not c.tile:return C.fail("Paint the stair or platform footprint first.")
  if C.height_lift(old,p.x,p.y)!=0:return C.fail("Stair footprint intersects an existing secondary-height surface.")
  var row:Dictionary=plan[p];var z:Array=row.relative.map(func(v):return base+int(v))
  if not free:
   if c.code!=0 and c.code!=32:return C.fail("Stair footprint overlaps occupied terrain; keep your design if intended.")
   if make_deck and c.corners!=[base,base,base,base]:return C.fail("New platform footprint needs level lower floor; keep your design to reshape existing terrain.")
   if not make_deck and row.relative[0]==row.relative[1] and row.relative[0]==row.relative[2] and row.relative[0]==row.relative[3] and c.corners!=z:return C.fail("Prepared upper bank or lower receiving floor elevation does not match the native staircase; keep your design to reshape.")
  if not batches.has(row.cap):batches[row.cap]=[]
  batches[row.cap].append(p);patch[p]={"corners":z,"solid":0,"restore":false};covered[p]=true
  if int(row.code)==32:
   var n:Vector2i=row.native;walks.append({"x":p.x,"y":p.y,"area":119,"sx":n.x,"sy":n.y,"source_sha256":SHA,"z":base-8})
 # Verify right-hand lower floor next to the source-proven faces.
 for p:Vector2i in plan:
  for side:int in plan[p].links:
   var q:=p+(Vector2i.RIGHT if side==2 else Vector2i.DOWN)
   if plan.has(q):continue
   var c:=C.cell(old,q.x,q.y)
   if not free and (not c.ok or not c.tile or c.corners!=[base,base,base,base]):return C.fail("The stair or deck side footprint needs level lower floor; keep your design to retain adjacent relief.")
 # The prepared lower landing connects to unmodified ground beyond it.
 if not free:
  for x in [0,1]:
   var c:=C.cell(old,anchor.x+x,anchor.y+5)
   if not c.ok or not c.tile or c.code!=0 or c.corners!=[base,base,base,base]:return C.fail("Lower landing must meet open level receiving floor; keep your design if intended.")
 var out:=doc.duplicate(true)
 for off:int in batches:
  var points:Array[Vector2i]=[];points.assign(batches[off])
  var painted:=C.paint_borrowed_tiles(out,source,points,donor,off)
  if not painted.ok:return painted
  out=painted.document
 var shaped:=C.Blank.set_cell_relief_patch(out,source,patch,true,walks)
 if not shaped.ok:return shaped
 out=shaped.document
 var middle:=C.materialize(out,source)
 if not middle.ok:return middle
 var layout:=C.Blank.layout(out,source);layout.bundle=middle.bundle
 var refs:Dictionary={}
 for row in out.get("wall_tiles",[]):refs[Vector3i(row.x,row.y,row.side)]=row
 var faces:=0
 for p:Vector2i in plan:
  for side in [1,2]:
   var key:=Vector3i(p.x,p.y,side);refs.erase(key)
   if not C.Records.edge(middle.bundle,layout.width,layout.height,p.x,p.y,side==2):continue
   var link:Dictionary=plan[p].links.get(side,{})
   if link.is_empty() or F.profile(middle.bundle,layout.width,layout.height,p,side)!=link.profile:
    if free:continue
    return C.fail("Stair or deck retaining footprint does not match a native wall profile. Keep your design if the adjacent terrain is intentional.")
   refs[key]={"x":p.x,"y":p.y,"side":side,"area":119,"offset":int(link.offset),"source_sha256":SHA};faces+=1
 if refs.is_empty():out.erase("wall_tiles")
 else:out.wall_tiles=refs.values()
 var final:=C.materialize(out,source)
 if not final.ok:return final
 var reverse_faces:=0
 if make_deck:
  var high:Array[Vector2i]=[]
  layout.bundle=final.bundle
  for p:Vector2i in plan:
   if not Reverse.edge(layout,p,true).is_empty() or not Reverse.edge(layout,p,false).is_empty():high.append(p)
  if not high.is_empty():
   if _reverse_style.is_empty():
    var learned:=Reverse.learn_links(donor)
    if not learned.ok:return learned
    _reverse_style=learned
   var closed:=Reverse.apply(out,source,high,donor,_reverse_style)
   if not closed.ok:
    if not free:return C.fail("Mezzanine reverse retaining footprint is not supported: "+str(closed.error))
   else:
    if not free and not closed.unsupported.is_empty():return C.fail("Mezzanine reverse retaining footprint has unsupported profiles.")
    out=closed.document;reverse_faces=closed.changed
    final=C.materialize(out,source)
    if not final.ok:return final
 if not free and (final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams):return C.fail("Stair footprint introduces unmatched retaining edges or unsafe relief seams.")
 # Re-check that both exact native threshold records actually survived compile.
 for r:Dictionary in walks:
  var i:=int(r.y)*int(layout.width)+int(r.x)
  if int(final.bundle[layout.code+i])!=32:return C.fail("Native split-layer threshold did not survive authoring.")
 return {"ok":true,"document":C.Blank.canonical(out),"cells":covered.size(),"footprint":covered,"faces":faces,"reverse_faces":reverse_faces,"top":base+24,"bottom":base,"walks":walks.size()}
