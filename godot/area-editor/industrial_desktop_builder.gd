extends RefCounted
## Native computer desks are authored solid terrain. The monitor face is
## a separate native Always-visible two-record seam, not a flat cap tile.
const C:=preload("res://area_codec.gd")
const F:=preload("res://cliff_builder.gd")
const Pipe:=preload("res://industrial_pipe_builder.gd")
const D:=preload("res://composite_document.gd")
const I:=preload("res://asset_inventory.gd")
const M:=preload("res://native_mesh.gd")
const R:=preload("res://reverse_retaining_builder.gd")
const SHA:="eae481b811d132c5a1be46314188336ae703fa71e75d13a42c92b1faa9b5369e"
const PHASE:=[55,73,106,46]
const MONITOR:=Vector2i(84,43)
const TOWER:=Vector2i(81,44)
const START:=Vector2i(84,42)
const END:=Vector2i(84,47)
static func _part(d:Dictionary,p:Vector2i,tile:int,relief:Array,code:int=16,lift:int=0)->Dictionary:
 var c:=C.cell(d,p.x,p.y);var cap:int=d.tiles+4*tile
 if c.tile!=tile or c.code!=code or c.corners!=relief.map(func(v):return 8+int(v)) or C.height_lift(d,p.x,p.y)!=lift or not C.Borrow.validate(d,d.bundle.decode_u32(cap),true):return {}
 var links:Dictionary={}
 for side in [1,2]:
  var off:=C.Records.wall_offset(d,p.x,p.y,side==2,true)
  if off<0:continue
  var word:int=d.bundle.decode_u32(off)
  var link:Dictionary={"offset":off,"profile":F.profile(d.bundle,d.width,d.height,p,side)}
  if side==2 and word==0:link.suppressed=true
  elif not C.Borrow.validate(d,word,true):return {}
  links[side]=link
 return {"cap":cap,"relief":relief,"links":links,"native":p}
static func _pair(d:Dictionary,p:Vector2i,tiles:Array,reliefs:Array,codes:Array=[16,16],lifts:Array=[0,0])->Array:
 var rows:Array=[]
 for x in 2:
  var part:=_part(d,p+Vector2i(x,0),tiles[x],reliefs[x],codes[x],lifts[x])
  if part.is_empty():return []
  rows.append(part)
 return rows
static func learn(d:Dictionary)->Dictionary:
 if not d.get("ok",false) or int(d.area)!=117 or str(d.source_sha256)!=SHA:return C.fail("Choose native AREA117 computer desk artwork.")
 var flat:=[8,8,8,8];var tall:=[16,16,16,16];var slope:=[10,8,10,8]
 var start:=_pair(d,START,[440,359],[flat,flat])
 var end:=_pair(d,END,[213,115],[flat,flat])
 var monitor:=_pair(d,MONITOR,[97,100],[tall,slope],[16,81],[0,1])
 var monitor_end:=_pair(d,MONITOR+Vector2i(0,3),[97,112],[tall,slope],[16,81],[0,1])
 var tower_a:=_pair(d,TOWER,[365,367],[tall,flat])
 var tower_b:=_pair(d,TOWER+Vector2i.DOWN,[109,371],[tall,flat])
 var middle_a:=_pair(d,MONITOR+Vector2i.DOWN,[441,361],[flat,flat])
 var middle_b:=_pair(d,MONITOR+2*Vector2i.DOWN,[442,363],[flat,flat])
 var t_middle_a:=_pair(d,TOWER+2*Vector2i.DOWN,[441,373],[flat,flat])
 var t_middle_b:=_pair(d,TOWER+3*Vector2i.DOWN,[442,371],[flat,flat])
 for pair:Array in [start,end,monitor,monitor_end,tower_a,tower_b,middle_a,middle_b,t_middle_a,t_middle_b]:
  if pair.size()!=2:return C.fail("Native computer desk cap or relief witness changed.")
 if not monitor[0].links.get(2,{}).get("suppressed",false) or monitor[0].links[2].profile!=Vector2i(6,6) or monitor[1].links[1].profile!=Vector2i(2,0):return C.fail("Original monitor seam witness changed.")
 # Each of the two Always-visible original packets retains its exact
 # ordinal and vertex order; one is a degenerate triangle edge.
 var inv:=I.build(d);var index:=M.scene_index(d)
 var t:=D.new_document();t.name="Native computer screen and seam";t.width=2;t.height=1;t.anchor_x=0;t.anchor_y=0;t.solid=false
 var faces:Array=[];var refs:Array=[]
 for j in 2:
  var off:int=[61604,61640][j];var ref:Dictionary={"type":0,"record":off,"quad":off+4}
  var face:=M.face(d,ref,index)
  if face.is_empty() or face.word!=[0x01700803,0x275090ea][j] or int(face.tag)!=0x4001:return C.fail("Original native computer screen record changed.")
  var fragment:Dictionary={}
  for a in inv:
   if M.matches(a,face,ref):fragment=a;break
  if fragment.is_empty():return C.fail("Original computer screen material unavailable.")
  t.pieces.append(D.ref(d,fragment,j,0));refs.append(ref);faces.append(face)
 var layout:=M.layout(faces,d)
 if layout.anchor!=MONITOR+Vector2i.RIGHT or layout.size!=Vector2i.ONE or layout.low.z!=16 or layout.high.z!=24:return C.fail("Original screen has unexpected physical bounds.")
 t.native_mesh=refs;t.elevation=-1
 return {"ok":true,"start":start,"end":end,"monitor":monitor,"monitor_end":monitor_end,"tower":[tower_a,tower_b],"middle":[middle_a,middle_b],"tower_middle":[t_middle_a,t_middle_b],"screen":t}
static func station_kind(style:int,i:int)->int:
 return i%2 if style==2 else style
static func rows_for(style:int,stations:int)->int:
 var rows:=2
 for i in stations:rows+=1+station_kind(style,i)+int(i<stations-1)*2
 return rows
static func footprint(anchor:Vector2i,style:int,stations:int,banks:int,gap:int)->Array[Vector2i]:
 var out:Array[Vector2i]=[]
 for j in banks:
  for y in rows_for(style,stations):
   for x in 2:out.append(anchor+Vector2i(j*(2+gap)+x,y))
 return out
static func _emit(plan:Dictionary,row:Array,at:Vector2i)->void:
 for x in 2:plan[at+Vector2i(x,0)]=row[x]
static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,anchor:Vector2i,style:int,stations:int,banks:int,gap:int,complete:bool=true,reflect:bool=true)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open an authored custom AREA200 draft first.")
 if style not in [0,1,2] or stations<1 or banks<1 or gap<0:return C.fail("Choose a computer bank form and dimensions.")
 var ev:=learn(donor)
 if not ev.ok:return ev
 var plan:Dictionary={};var screens:Array[Vector2i]=[]
 for j in banks:
  var p:=anchor+Vector2i(j*(2+gap),0);var y:=0
  _emit(plan,ev.start,p);y+=1
  for i in stations:
   var kind:=station_kind(style,i)
   if kind==0:
    _emit(plan,ev.monitor_end if i==stations-1 else ev.monitor,p+Vector2i(0,y));screens.append(p+Vector2i(1,y));y+=1
   else:
    for row:Array in ev.tower:
     _emit(plan,row,p+Vector2i(0,y));y+=1
   if i<stations-1:
    for row:Array in (ev.tower_middle if kind==1 else ev.middle):
     _emit(plan,row,p+Vector2i(0,y));y+=1
  _emit(plan,ev.end,p+Vector2i(0,y))
 var made:=Pipe.apply_plan(doc,source,donor,anchor,plan,"Computer desk bank")
 if not made.ok:return made
 var out:Dictionary=made.document
 for p:Vector2i in screens:
  var place:=C.place_composite(out,source,ev.screen,p.x,p.y)
  if not place.ok:return place
  out=place.document
 var before:=C.materialize(out,source)
 if not before.ok:return before
 var reverse:=0;var unsupported:Array=[];var reflected:=0
 if complete:
  var learned:=R.learn_links(donor)
  if learned.ok:
   var points:Array[Vector2i]=[];points.assign(plan.keys())
   var result:=R.apply(out,source,points,donor,learned)
   if result.ok:
    out=result.document;reverse=result.changed;unsupported=result.unsupported
    # No original north-facing 2/0 monitor wedge link matched. Author the
    # complementary reflected triangle with its original south fascia.
    for missing:Dictionary in (unsupported.duplicate() if reflect else []):
     var p:Vector2i=missing.cell
     if p not in screens or missing.west or missing.heights!=[float(made.base+10),float(made.base+8),float(made.base+8),float(made.base+8)]:continue
     var t:=D.new_document();t.name="Custom reflected monitor north wedge";t.width=1;t.height=1;t.anchor_x=0;t.anchor_y=0;t.solid=false
     t.authored_mesh=[[[64,64,0],[0,64,32],[64,64,0],[0,64,0]]];t.authored_face_cull=[true]
     t.pieces=[D.ref(donor,{"offset":ev.monitor[1].links[1].offset,"category":2},0,0)]
     var placed:=C.place_composite(out,source,t,p.x,p.y-1)
     if not placed.ok:continue
     var checked:=C.materialize(placed.document,source)
     if not checked.ok or checked.width_table!=before.width_table or checked.wall_missing!=before.wall_missing:continue
     var layout:=C.Blank.layout(placed.document,source);layout.bundle=checked.bundle
     var target:=R.edge(layout,p,false);var found:=false
     var material:Dictionary={}
     for row in checked.borrowed:material[int(row.id)]=int(row.word)
     for record:Dictionary in C.Records.scan(layout).records:
      if int(record.op)!=0:continue
      for q:Dictionary in C.Records.quads(layout,record):
       var word:int=q.word
       if C.Borrow.is_marker(word):word=int(material.get(word&C.Borrow.ID_MASK,-1))
       if word==0x01700803 and R.sig(q.vertices)==R.sig(target.vertices):found=true;break
      if found:break
     if found:out=placed.document;unsupported.erase(missing);reflected+=1
 var final:=C.materialize(out,source)
 if not final.ok:return final
 if final.wall_missing!=before.wall_missing or final.width_table!=before.width_table or final.relief_unsafe_seams!=before.relief_unsafe_seams:return C.fail("Computer rear faces altered terrain or collision.")
 if complete:
  var layout:=C.Blank.layout(out,source);layout.bundle=final.bundle;var supported:Dictionary={}
  for record:Dictionary in C.Records.scan(layout).records:
   if int(record.op)==0:
    for q:Dictionary in C.Records.quads(layout,record):supported[R.sig(q.vertices)]=true
  unsupported=[]
  for p:Vector2i in plan:
   for west in [false,true]:
    var edge:=R.edge(layout,p,west)
    if not edge.is_empty() and not supported.has(R.sig(edge.vertices)):unsupported.append({"cell":p,"west":west,"heights":edge.heights})
 return {"ok":true,"document":C.Blank.canonical(out),"cells":plan.size(),"faces":made.faces+reverse+reflected,"screens":screens.size(),"reflected":reflected,"unsupported":unsupported,"banks":banks}
