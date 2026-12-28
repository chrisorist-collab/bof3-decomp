extends RefCounted
## Native control furniture is primary terrain plus an independent source
## handle or the original camera-facing floor pad. No retail action hook.
const C:=preload("res://area_codec.gd")
const F:=preload("res://cliff_builder.gd")
const Pipe:=preload("res://industrial_pipe_builder.gd")
const D:=preload("res://composite_document.gd")
const I:=preload("res://asset_inventory.gd")
const M:=preload("res://native_mesh.gd")
const W:=preload("res://prefab_wall_rotation.gd")
const B:=preload("res://reverse_retaining_builder.gd")
const SHA:="474c1d0aa6e0937f3a64ec5dcbf315bf5a644fa5bbc22b6b87200c023b0cb547"
const SINGLE:=Vector2i(13,12)
const DOUBLE:=Vector2i(75,44)
const PAD:=63940
const HANDLES:=[60304,60408]
static func _part(s:Dictionary,p:Vector2i,base:int,tile:int,corners:Array)->Dictionary:
 var c:=C.cell(s,p.x,p.y)
 if int(c.code)!=81 or c.tile!=tile or c.corners!=corners.map(func(v):return v+base):return {}
 var cap:int=s.tiles+4*tile;var links:Dictionary={}
 if not C.Borrow.validate(s,s.bundle.decode_u32(cap),true):return {}
 for side in [1,2]:
  var off:=C.Records.wall_offset(s,p.x,p.y,side==2)
  if off<0:continue
  if not C.Borrow.validate(s,s.bundle.decode_u32(off),true):return {}
  links[side]={"offset":off,"profile":F.profile(s.bundle,s.width,s.height,p,side)}
 return {"cap":cap,"relief":corners,"links":links}
static func learn(s:Dictionary)->Dictionary:
 if not s.get("ok",false) or int(s.area)!=119 or str(s.source_sha256)!=SHA:return C.fail("Select native AREA119 control artwork.")
 var one:=_part(s,SINGLE,8,30,[6,6,8,8]);var left:=_part(s,DOUBLE,32,212,[8,8,6,6]);var right:=_part(s,DOUBLE+Vector2i.RIGHT,32,48,[8,8,6,6])
 if one.is_empty() or left.is_empty() or right.is_empty() or one.links.size()!=2 or left.links.size()!=1 or right.links.size()!=2:return C.fail("Native terminal geometry is no longer verified.")
 var index:=M.scene_index(s);var inv:=I.build(s);var handles:Array=[]
 for off:int in HANDLES:
  var refs:Array=[];var faces:Array=[];var t:=D.new_document()
  t.name="Native industrial lever "+str(handles.size()+1);t.width=5;t.height=1;t.anchor_x=0;t.anchor_y=0;t.solid=false
  for j in 5:
   var ref:Dictionary={"type":0,"record":off,"quad":off+4+j*20}
   var face:=M.face(s,ref,index)
   if face.is_empty() or face.word!=[0xbe80012d,0xbe80012e,0xbe80012c,0xbe80012b,0xbe80012a][j]:return C.fail("Native five-face lever witness changed.")
   var fragment:Dictionary={}
   for r in inv:
    if M.matches(r,face,ref):fragment=r;break
   if fragment.is_empty():return C.fail("Native lever material unavailable.")
   t.pieces.append(D.ref(s,fragment,j,0));refs.append(ref);faces.append(face)
  var layout:=M.layout(faces,s)
  if layout.anchor!=SINGLE or layout.size!=Vector2i.ONE:return C.fail("Native handle no longer sits on the lever pedestal.")
  t.elevation=layout.low.z-15.0;t.native_mesh=refs;handles.append(t)
 var sprite:=I.source_billboard(s,PAD)
 if sprite.is_empty() or sprite.position!=Vector3(60,72,32) or sprite.word!=0x3780812f:return C.fail("Native yellow pad sprite changed.")
 var pad:=D.new_document();pad.name="Native yellow floor pad";pad.width=1;pad.height=1;pad.anchor_x=0;pad.anchor_y=0;pad.billboard=true;pad.solid=false;pad.native_billboard=PAD;pad.pieces=[D.ref(s,sprite,0,0)]
 return {"ok":true,"single":{Vector2i.ZERO:one},"double":{Vector2i.ZERO:left,Vector2i.RIGHT:right},"handles":handles,"pad":pad}
static func footprint(anchor:Vector2i,style:int,count:int,gap:int)->Array[Vector2i]:
 var cells:Array[Vector2i]=[];var width:=2 if style==2 else 1
 for i in count:
  for x in width:cells.append(anchor+Vector2i(i*(width+gap)+x,0))
 return cells

## The opposite-sloped single/double desks supply each other's matching
## rear geometry. This completes the new custom object using native
## measured wall art, not an alleged original north/west face.
static func rear_faces(doc:Dictionary,source:Dictionary,donor:Dictionary,anchors:Array[Vector2i],style:int)->Dictionary:
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var layout:=C.Blank.layout(doc,source);layout.bundle=before.bundle
 var result:=doc.duplicate(true);var cache:Dictionary={};var donors:Dictionary={119:donor};var added:=0
 for anchor:Vector2i in anchors:
  for side in [1,2]:
   var witness:=DOUBLE if style!=2 else SINGLE
   if side==2 and style!=2:witness=DOUBLE+Vector2i.RIGHT
   var src_base:=32 if style!=2 else 8
   var v:=W.positive(donor,witness,side);var off:=C.Records.wall_offset(donor,witness.x,witness.y,side==2)
   if v.is_empty() or off<0:return C.fail("No source measured reverse profile.")
   for i in (2 if style==2 and side==1 else 1):
    var to:=anchor+Vector2i(i,0);var normal:=Vector2i.UP if side==1 else Vector2i.LEFT
    var edge:=B.edge(layout,to,side==2)
    if edge.is_empty():continue
    var desired:=W.rotate_world(v,witness,to,2)
    var shift:int=roundi((edge.low-src_base)*16)
    for j in desired.size():desired[j].z+=shift
    var actual:=W.negative_mesh({"area":119,"source_sha256":SHA,"offset":off,"word":donor.bundle.decode_u32(off)},desired,to,normal,layout,source,donors,cache)
    if not actual.ok:return actual
    result.composites.append(actual.placement);added+=1
 var final:=C.materialize(result,source)
 if not final.ok:return final
 if final.width_table!=before.width_table or final.wall_missing!=before.wall_missing or final.relief_unsafe_seams!=before.relief_unsafe_seams:return C.fail("Rear facade unexpectedly changed native collision or terrain.")
 return {"ok":true,"document":C.Blank.canonical(result),"faces":added}

static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,anchor:Vector2i,style:int,count:int,gap:int,complete:bool=true)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open an authored custom AREA200 draft first.")
 if style not in [0,1,2,3] or count<1 or gap<0:return C.fail("Choose a control form and placement count.")
 var evidence:=learn(donor)
 if not evidence.ok:return evidence
 var anchors:Array[Vector2i]=[];var width:=2 if style==2 else 1;var plan:Dictionary={}
 for i in count:
  var p:=anchor+Vector2i(i*(width+gap),0);anchors.append(p)
  if style!=3:
   var parts:Dictionary=evidence.double if style==2 else evidence.single
   for q:Vector2i in parts:plan[p+q]=parts[q]
 var out:=doc.duplicate(true);var faces:=0;var reverse:=0
 if style!=3:
  var shaped:=Pipe.apply_plan(doc,source,donor,anchor,plan,"Industrial control")
  if not shaped.ok:return shaped
  out=shaped.document;faces=shaped.faces
  if complete:
   var enclosed:=rear_faces(out,source,donor,anchors,style)
   if not enclosed.ok:
    if not doc.get("design_override",false):return C.fail(str(enclosed.error)+" Keep your design without completing the rear.")
   else:out=enclosed.document;reverse=enclosed.faces
 if style!=2:
  var template:Dictionary=evidence.pad if style==3 else evidence.handles[style]
  for p:Vector2i in anchors:
   var r:=C.place_composite(out,source,template,p.x,p.y)
   if not r.ok:return r
   out=r.document
 var final:=C.materialize(out,source)
 if not final.ok:return final
 return {"ok":true,"document":C.Blank.canonical(out),"cells":width*count,"faces":faces+reverse,"count":count}
