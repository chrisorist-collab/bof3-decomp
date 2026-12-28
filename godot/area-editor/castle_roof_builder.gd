extends RefCounted
## Independent terrain-based castle wing: measured cross-section plus
## user-selected length and repeat count. No native map stamps or scripts.
const C:=preload("res://area_codec.gd")
const S:=preload("res://castle_roof_source.gd")
const B:=preload("res://hedge_builder.gd")
const P:=preload("res://room_builder.gd")
const F:=preload("res://cliff_builder.gd")
static func footprint(anchor:Vector2i,length:int,pairs:int,style:Dictionary,bays:int=0,spacing:int=4,south_length:int=8)->Dictionary:
 if not style.ok:return style
 if style.get("joined",false):return joined_footprint(anchor,length,south_length,pairs,bays,spacing,style)
 if style.get("east_wing",false):return east_footprint(anchor,length,bays,spacing,style)
 if length<3 or length>40 or pairs<1 or pairs>6:return C.fail("Choose wing length 3-40 and 1-6 repeated center-course pairs.")
 var cells:Dictionary={};var parts:Dictionary={};var width:=S.row(style,false,pairs).size()
 for y in length:
  var row:=S.row(style,y==length-1,pairs,y)
  if row.size()!=width:return C.fail("Native body and terminal width disagree.")
  for x in width:
   var p:=anchor+Vector2i(x,y);cells[p]=true;parts[p]=row[x]
 return {"ok":true,"cells":cells,"parts":parts,"width":width,"length":length,"pairs":pairs}
static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,family:int,anchor:Vector2i,length:int,pairs:int,direction:int=0,bays:int=0,spacing:int=4,south_length:int=8)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open an authored custom AREA200 draft first.")
 var style:=S.learn_joined(donor,family) if direction==2 else (S.learn_east(donor,family) if direction==1 else S.learn(donor,family));var plan:=footprint(anchor,length,pairs,style,bays,spacing,south_length)
 if not plan.ok:return plan
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var old:=C.Blank.layout(doc,source);old.bundle=before.bundle
 if P._protected(doc,plan.cells):return C.fail("Castle wing intersects protected map content.")
 if anchor.x<2 or anchor.y<2 or anchor.x+plan.width>=old.width-1 or anchor.y+plan.length>=old.height-1:return C.fail("Keep the entire wing and clear margin inside the canvas.")
 var base:int=C.cell(old,anchor.x,anchor.y).corners[0]
 if base+style.max_height>127 or base< -128:return C.fail("Castle roof exceeds signed native height range.")
 var refs:Dictionary={}
 for row in doc.get("borrowed_tiles",[]):refs[Vector2i(row.x,row.y)]=row
 var ring:Dictionary={}
 for p:Vector2i in plan.cells:
  var c:=C.cell(old,p.x,p.y);var ref:Dictionary=refs.get(p,{})
  if not c.tile or c.code!=0 or c.corners!=[base,base,base,base] or not B._ref(ref,donor) or not style.ground_offsets.has(int(ref.get("offset",-1))):return C.fail("Prepare level native paving; existing objects and unrelated terrain are protected.")
  for d:Vector2i in [Vector2i.UP,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.LEFT]:
   var q:=p+d
   if not plan.cells.has(q):ring[q]=true
 for p:Vector2i in ring:
  var c:=C.cell(old,p.x,p.y)
  if not c.tile or c.code!=0 or c.corners!=[base,base,base,base]:return C.fail("Keep a clear level margin around this independent wing.")
 var patches:Dictionary={};var batches:Dictionary={};var hidden:=0
 for p:Vector2i in plan.cells:
  var part:Dictionary=plan.parts[p]
  var corners:Array=part.height.map(func(z):return base+int(z))
  patches[p]={"corners":corners,"solid":1,"restore":false}
  var offset:int=part.cap
  if not batches.has(offset):batches[offset]=[]
  batches[offset].append(p)
  if donor.bundle.decode_u32(offset)==0:hidden+=1
 var out:=doc.duplicate(true)
 for off in batches:
  var points:Array[Vector2i]=[];points.assign(batches[off])
  var painted:=C.paint_borrowed_tiles(out,source,points,donor,int(off))
  if not painted.ok:return painted
  out=painted.document
 var shaped:=C.Blank.set_cell_relief_patch(out,source,patches,true)
 if not shaped.ok:return shaped
 out=shaped.document
 var mid:=C.materialize(out,source)
 if not mid.ok:return mid
 var dims:=C.Blank.dimensions(out,source);var walls:Dictionary={}
 for r in out.get("wall_tiles",[]):walls[Vector3i(r.x,r.y,r.side)]=r
 var south:=0;var east:=0;var welded:=0;var negative_joins:=0
 for p:Vector2i in plan.cells:
  var part:Dictionary=plan.parts[p]
  for side in [1,2]:
   var q:=p+(Vector2i.DOWN if side==1 else Vector2i.RIGHT)
   var off:int=part.south if side==1 else part.east
   var actual:=F.profile(mid.bundle,dims.x,dims.y,p,side)
   if not C.Records.edge(mid.bundle,dims.x,dims.y,p.x,p.y,side==2):
    if off>=0:return C.fail("An observed castle fascia unexpectedly vanished at %s."%p)
    if plan.cells.has(q):
     if actual==Vector2i.ZERO:welded+=1
     elif actual.x<=0 and actual.y<=0:negative_joins+=1
    continue
   var profile:Vector2i=part.s if side==1 else part.e
   if off<0 or profile!=actual:return C.fail("Unobserved castle wall profile at %s: %s."%[p,actual])
   walls[Vector3i(p.x,p.y,side)]={"x":p.x,"y":p.y,"side":side,"area":donor.area,"offset":off,"source_sha256":donor.source_sha256}
   if side==1:south+=1
   else:east+=1
 out.wall_tiles=walls.values()
 var final:=C.materialize(out,source)
 if not final.ok:return final
 if final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams:return C.fail("Castle wing introduced missing visible walls or unsafe terrain seams.")
 return {"ok":true,"document":C.Blank.canonical(out),"style":style,"plan":plan,"base":base,"hidden":hidden,"south_faces":south,"east_faces":east,"welded_edges":welded,"negative_joins":negative_joins}

static func east_footprint(anchor:Vector2i,length:int,bays:int,spacing:int,style:Dictionary)->Dictionary:
 if length<3 or length>40 or bays<0 or bays>10 or spacing<3 or spacing>20:return C.fail("Choose length 3-40, 0-10 dormer pairs, and spacing 3-20.")
 if bays>0 and 1+(bays-1)*spacing+2>=length:return C.fail("Leave a plain course at the start and enough room for every paired dormer and the terminal.")
 var cells:Dictionary={};var parts:Dictionary={};var inserts:Dictionary={}
 for i in bays:
  var pair:Array=style.bays[i%style.bays.size()]
  inserts[1+i*spacing]=pair[0];inserts[2+i*spacing]=pair[1]
 for x in length:
  var col:Array=style.end if x==length-1 else inserts.get(x,style.variants[x%style.variants.size()])
  for y in 6:
   var p:=anchor+Vector2i(x,y);cells[p]=true;parts[p]=col[y]
 return {"ok":true,"cells":cells,"parts":parts,"width":length,"length":6,"pairs":0,"dormer_pairs":bays,"spacing":spacing}

static func joined_footprint(anchor:Vector2i,east_length:int,south_length:int,pairs:int,bays:int,spacing:int,style:Dictionary)->Dictionary:
 if south_length<2 or south_length>40 or pairs<1 or pairs>6:return C.fail("Choose 2-40 narrow south courses and 1-6 terminal center pairs.")
 var arm:=east_footprint(anchor+Vector2i(6,0),east_length,bays,spacing,style.east_style)
 if not arm.ok:return arm
 var cells:Dictionary=arm.cells;var parts:Dictionary=arm.parts
 for y in 6:
  for x in 6:
   var p:=anchor+Vector2i(x,y);cells[p]=true;parts[p]=style.junction[y][x]
 for y in south_length:
  var row:Array=style.transition if y==south_length-1 else style.narrow[y%style.narrow.size()]
  for x in 6:
   var p:=anchor+Vector2i(x,6+y);cells[p]=true;parts[p]=row[x]
 var width:=0
 for y in 3:
  var row:=S.row(style.north_style,y==2,pairs,style.wide_variants[y%2])
  width=row.size()
  for x in width:
   var p:=anchor+Vector2i(x,6+south_length+y);cells[p]=true;parts[p]=row[x]
 return {"ok":true,"cells":cells,"parts":parts,"width":maxi(width,6+east_length),"length":6+south_length+3,"pairs":pairs,"dormer_pairs":bays,"spacing":spacing,"east_length":east_length,"south_length":south_length,"terminal_width":width,"junction_cells":36}
