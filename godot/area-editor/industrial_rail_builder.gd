extends RefCounted
## AREA117 two-lane ribbed bank rail, independently sized upper apron and
## recessed side console. No original map, trigger or script is copied.
const C:=preload("res://area_codec.gd")
const F:=preload("res://cliff_builder.gd")
const P:=preload("res://room_builder.gd")
const R:=preload("res://reverse_retaining_builder.gd")
const D:=preload("res://composite_document.gd")
const SHA:="eae481b811d132c5a1be46314188336ae703fa71e75d13a42c92b1faa9b5369e"
const WITNESS:=Vector2i(38,25)
const PHASE:=[55,73,106,46]
static func _part(d:Dictionary,p:Vector2i,tile:int,relief:Array,code:int)->Dictionary:
 var c:=C.cell(d,p.x,p.y);var cap:int=d.tiles+4*tile
 if c.tile!=tile or c.code!=code or c.corners!=relief.map(func(z):return int(z)+8) or C.height_lift(d,p.x,p.y)!=0 or not C.Borrow.validate(d,d.bundle.decode_u32(cap),true):return {}
 return {"cap":cap,"relief":relief,"code":code,"native":p,"links":{}}
static func _link(d:Dictionary,p:Vector2i,side:int,profile:Vector2i,word:int)->Dictionary:
 var off:=C.Records.wall_offset(d,p.x,p.y,side==2)
 if off<0 or d.bundle.decode_u32(off)!=word or F.profile(d.bundle,d.width,d.height,p,side)!=profile or not C.Borrow.validate(d,word,true):return {}
 return {"profile":profile,"offset":off}
static func learn(d:Dictionary)->Dictionary:
 if not d.get("ok",false) or int(d.area)!=117 or str(d.source_sha256)!=SHA:return C.fail("Choose original AREA117 ribbed rail and console art.")
 var widths:=PackedByteArray()
 for e:Dictionary in d.entries:
  if int(e.type)==0 and int(e.address)==0x80032000:widths=d.archive.slice(e.offset,e.offset+e.size)
 var roles:Array=[]
 for j in [0,2,6,11]:
  var lanes:Array=[];var zz:=([16,16,20,20] if j==0 else ([20,20,16,16] if j==11 else [20,20,20,20]))
  for x in 2:
   var q:=WITNESS+Vector2i(x,j);var tile:int=430 if x==0 else (355 if j==11 else (341 if j==6 else 325))
   var part:=_part(d,q,tile,zz,32);var i:=q.y*int(d.width)+q.x
   if part.is_empty() or widths.size()<=i/2 or (int(widths[i/2]&15) if i&1 else int(widths[i/2]>>4))!=0:return C.fail("Native rail cap/zero-reach proof changed.")
   if x==1:
    var prof:Vector2i={0:Vector2i(0,4),2:Vector2i(4,4),6:Vector2i(12,12),11:Vector2i(12,8)}[j]
    var word:int=0x54500139 if j<=2 else (0x54500131 if j==6 else 0x54500806)
    var link:=_link(d,q,2,prof,word)
    if link.is_empty():return C.fail("Native rail side profile changed.")
    part.links[2]=link
   lanes.append(part)
  roles.append(lanes)
 var console:=_part(d,Vector2i(40,31),205,[8,0,8,0],16)
 var console_end:=_link(d,Vector2i(40,36),1,Vector2i(8,0),0x65700806)
 var step:=_link(d,Vector2i(40,30),1,Vector2i(8,16),0x41700801)
 var south_a:=_link(d,Vector2i(41,30),1,Vector2i(16,16),0x41700115)
 var south_b:=_link(d,Vector2i(42,30),1,Vector2i(16,16),0x41700116)
 var east:=_link(d,Vector2i(39,37),2,Vector2i(16,16),0x41500116)
 if console.is_empty() or console_end.is_empty() or step.is_empty() or south_a.is_empty() or south_b.is_empty() or east.is_empty():return C.fail("Native bank console or retaining wall evidence changed.")
 return {"ok":true,"roles":roles,"console":console,"console_end":console_end,"step":step,"south":[south_a,south_b],"east":east}
static func footprint(anchor:Vector2i,upper:int,recess:int,west:int,east:int)->Array[Vector2i]:
 var pts:Array[Vector2i]=[]
 for y in range(-2,upper+recess+2):
  for x in range(-west,2):pts.append(anchor+Vector2i(x,y))
 for y in range(-2,upper):
  for x in range(2,2+east):pts.append(anchor+Vector2i(x,y))
 for y in range(upper,upper+recess):pts.append(anchor+Vector2i(2,y))
 return pts
static func _plan(d:Dictionary,style:Dictionary,anchor:Vector2i,upper:int,recess:int,west:int,east:int)->Dictionary:
 var plan:Dictionary={};var total:=upper+recess
 for p:Vector2i in footprint(anchor,upper,recess,west,east):
  var q:=p-anchor;var native:=WITNESS+q
  var tile:int=PHASE[posmod(native.x,2)+2*posmod(native.y,2)]
  var row:Dictionary={"cap":int(d.tiles)+4*tile,"relief":[16,16,16,16],"code":0,"links":{}}
  if q.x in [0,1] and q.y>=0 and q.y<total:
   var role:=0 if q.y==0 else (3 if q.y==total-1 else (1 if q.y<upper else 2))
   row=style.roles[role][q.x].duplicate(true)
  elif q.x==2 and q.y>=upper and q.y<total:
   row=style.console.duplicate(true)
   if q.y==total-1:row.links[1]=style.console_end
  elif q.x>=2 and q.y==upper-1:
   row.links[1]=style.step if q.x==2 else style.south[posmod(q.x-3,2)]
  plan[p]=row
 return plan
static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,anchor:Vector2i,upper:int,recess:int,west:int,east:int,complete:bool=true)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open an authored custom AREA200 draft.")
 if upper<2 or recess<2 or west<1 or east<2:return C.fail("Choose two rail reaches, a west bank and room for the recessed console.")
 var style:=learn(donor)
 if not style.ok:return style
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var l:=C.Blank.layout(doc,source);l.bundle=before.bundle
 var plan:=_plan(donor,style,anchor,upper,recess,west,east)
 var free:bool=doc.get("design_override",false)
 if P._protected(doc,plan) and not free:return C.fail("Rail bank overlaps existing scenery or navigation; keep your design if intended.")
 var b:=C.cell(l,anchor.x,anchor.y)
 if not b.ok:return C.fail("Rail footprint outside map.")
 var base:int=b.corners[0]
 if base>107:return C.fail("Rail rise exceeds signed native elevation.")
 var batches:Dictionary={};var patch:Dictionary={};var walks:Array=[]
 for p:Vector2i in plan:
  if p.x<2 or p.y<2 or p.x>=l.width-2 or p.y>=l.height-2:return C.fail("Rail and surrounding foundation must fit within the map.")
  var c:=C.cell(l,p.x,p.y)
  if C.height_lift(l,p.x,p.y)!=0:return C.fail("Rail cannot replace an existing secondary-height surface.")
  if not free and (not c.tile or c.code!=0 or c.corners!=[base,base,base,base]):return C.fail("Rail foundation needs level open floor; keep your design to reshape it.")
  var row:Dictionary=plan[p]
  var rel:Array=row.relief
  if not batches.has(row.cap):batches[row.cap]=[]
  batches[row.cap].append(p)
  patch[p]={"corners":rel.map(func(v):return base+int(v)),"solid":int(row.code==16),"restore":false}
  if row.code==32:
   var q:Vector2i=row.native;walks.append({"x":p.x,"y":p.y,"area":117,"sx":q.x,"sy":q.y,"source_sha256":SHA,"z":base-8})
  for n in [p+Vector2i.UP,p+Vector2i.LEFT,p+Vector2i.RIGHT,p+Vector2i.DOWN]:
   if plan.has(n):continue
   var edge:=C.cell(l,n.x,n.y)
   if not free and (not edge.tile or edge.corners!=[base,base,base,base]):return C.fail("Rail adjacent foundation needs level lower floor; keep your design if intended.")
 var out:=doc.duplicate(true)
 for off:int in batches:
  var cells:Array[Vector2i]=[];cells.assign(batches[off])
  var paint:=C.paint_borrowed_tiles(out,source,cells,donor,off)
  if not paint.ok:return paint
  out=paint.document
 var shaped:=C.Blank.set_cell_relief_patch(out,source,patch,true,walks)
 if not shaped.ok:return shaped
 out=shaped.document
 var mid:=C.materialize(out,source)
 if not mid.ok:return mid
 var refs:Dictionary={};var faces:=0
 for row:Dictionary in out.get("wall_tiles",[]):refs[Vector3i(row.x,row.y,row.side)]=row
 for p:Vector2i in plan:
  for side in [1,2]:
   var key:=Vector3i(p.x,p.y,side);refs.erase(key)
   if not C.Records.edge(mid.bundle,l.width,l.height,p.x,p.y,side==2):continue
   var profile:=F.profile(mid.bundle,l.width,l.height,p,side)
   var link:Dictionary=plan[p].links.get(side,{})
   if link.is_empty() and profile==Vector2i(16,16):link=style.east if side==2 else style.south[posmod(p.x-anchor.x,2)]
   if link.is_empty() or profile!=link.profile:
    if free:continue
    return C.fail("Rail retaining edge differs from native source profile "+str([p,side,profile])+". Keep your design if intended.")
   refs[key]={"x":p.x,"y":p.y,"side":side,"area":117,"offset":link.offset,"source_sha256":SHA};faces+=1
 out.wall_tiles=refs.values()
 var final:=C.materialize(out,source)
 if not final.ok:return final
 var reverse:=0;var unsupported:Array=[];var reflected:=0
 if complete:
  var learned:=R.learn_links(donor)
  if learned.ok:
   var points:Array[Vector2i]=[];points.assign(plan.keys())
   var rear:=R.apply(out,source,points,donor,learned)
   if rear.ok:
    out=rear.document;reverse=rear.changed;unsupported=rear.unsupported
    # No reusable native reverse-link witness matched the rising 4-unit
    # triangle. Complete only that measured edge with reflected source
    # fascia art, not a claimed original placement.
    for missing:Dictionary in unsupported.duplicate():
     if missing.cell!=anchor or not missing.west or missing.heights!=[float(base+16),float(base+20),float(base+16),float(base+16)]:continue
     var t:=D.new_document();t.name="Custom reflected rail start fascia";t.width=1;t.height=1;t.anchor_x=0;t.anchor_y=0;t.solid=false
     t.authored_mesh=[[[64,0,0],[64,64,64],[64,0,0],[64,64,0]]]
     t.authored_face_cull=[true]
     t.pieces=[D.ref(donor,{"offset":style.roles[0][1].links[2].offset,"category":2},0,0)]
     var placed:=C.place_composite(out,source,t,anchor.x-1,anchor.y)
     if placed.ok:
      var check:=C.materialize(placed.document,source)
      if check.ok:
       var dest:=C.Blank.layout(placed.document,source);dest.bundle=check.bundle
       var edge:=R.edge(dest,anchor,true);var found:=false
       for record:Dictionary in C.Records.scan(dest).records:
        if int(record.op)!=0:continue
        for q:Dictionary in C.Records.quads(dest,record):
         if R.sig(q.vertices)==R.sig(edge.vertices):found=true;break
        if found:break
       if found and check.width_table==final.width_table and check.wall_missing==final.wall_missing:
        out=placed.document;unsupported.erase(missing);reflected+=1
 final=C.materialize(out,source)
 if not final.ok:return final
 if not free and (final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams):return C.fail("Rail footprint introduces unmatched edges or unsafe seams.")
 var active:Dictionary={}
 for proof:Dictionary in final.source_walk_proofs:active[int(proof.dst)]=proof
 for walk:Dictionary in walks:
  var proof:Dictionary=active.get(int(walk.y)*int(l.width)+int(walk.x),{})
  if proof.is_empty() or int(proof.area)!=117 or int(proof.src)!=int(walk.sy)*int(donor.width)+int(walk.sx) or int(proof.z)!=int(walk.z):return C.fail("One or more native rail threshold proofs did not compile.")
 if complete:
  var layout:=C.Blank.layout(out,source);layout.bundle=final.bundle
  var scene_edges:Dictionary={}
  for record:Dictionary in C.Records.scan(layout).records:
   if int(record.op)==0:
    for q:Dictionary in C.Records.quads(layout,record):scene_edges[R.sig(q.vertices)]=true
  unsupported=[]
  for p:Vector2i in plan:
   for westward in [false,true]:
    var edge:=R.edge(layout,p,westward)
    if not edge.is_empty() and not scene_edges.has(R.sig(edge.vertices)):unsupported.append({"cell":p,"west":westward,"heights":edge.heights})
 return {"ok":true,"document":C.Blank.canonical(out),"cells":plan.size(),"faces":faces,"reverse":reverse+reflected,"reflected":reflected,"unsupported":unsupported.size(),"unsupported_edges":unsupported,"walks":walks.size(),"base":base}
