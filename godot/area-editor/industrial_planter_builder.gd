extends RefCounted
## Native six-unit greenhouse planters are solid terrain, not planar decals.
const C:=preload("res://area_codec.gd")
const F:=preload("res://cliff_builder.gd")
const Pipe:=preload("res://industrial_pipe_builder.gd")
const Bench:=preload("res://industrial_bench_builder.gd")
const SHA:="0f97913b0cd28b6ab0a77af104cb7651642c04a3c6e9a34a1a5a0b5304f63027"
const WITNESS:=Vector2i(57,87)
const SOLID_CAPS:=[[714,715,716,569],[717,688,689,533],[349,311,313,127]]
const LIVE_CAPS:=[[684,685,686,529],[687,688,689,533],[309,311,313,127]]
const SOUTH:=[0x547000B0,0x547000B1,0x547000B2,0x547000B3]
const EAST:=[0x145000B3,0x545000B1,0x545000B0]
static func learn(d:Dictionary)->Dictionary:
 if not d.get("ok",false) or int(d.area)!=118 or str(d.source_sha256)!=SHA:return C.fail("Choose the original AREA118 greenhouse planter artwork.")
 var parts:Dictionary={};var observations:=0
 for start in [Vector2i(57,69),Vector2i(63,69),Vector2i(57,74),Vector2i(63,74),WITNESS,Vector2i(63,87)]:
  var solid:bool=start.y==87
  var caps:Array=SOLID_CAPS if solid else LIVE_CAPS
  for y in 3:
   for x in 4:
    var p:Vector2i=start+Vector2i(x,y);var c:=C.cell(d,p.x,p.y);var cap:int=d.tiles+4*int(c.tile)
    var expected_cap:int=caps[y][x]
    if start.x==63 and solid and y==2 and x==0:expected_cap=351
    if start.x==63 and not solid and y==0 and x==3:expected_cap=531
    if c.tile!=expected_cap or c.corners!=[14,14,14,14] or not C.Borrow.validate(d,d.bundle.decode_u32(cap),true):return C.fail("Native greenhouse cap witness changed.")
    if solid and (c.code!=16 or C.height_lift(d,p.x,p.y)!=0):return C.fail("Native solid planter source changed.")
    var links:Dictionary={}
    for side in [1,2]:
     var edge:bool=(y==2 if side==1 else x==3)
     var off:=C.Records.wall_offset(d,p.x,p.y,side==2,true)
     if not edge:
      if off>=0:return C.fail("Unexpected native interior planter wall.")
      continue
     var expected:int=(SOUTH[x] if x!=0 or (solid and start.x==57) else 0x147000B0) if side==1 else (0x545000B3 if y==0 and start.x==63 and not solid else EAST[y])
     if off<0 or d.bundle.decode_u32(off)!=expected or F.profile(d.bundle,d.width,d.height,p,side)!=Vector2i(6,6):return C.fail("Native greenhouse six-unit fascia changed.")
     links[side]={"offset":off,"profile":Vector2i(6,6)}
    if solid and start==WITNESS:parts[Vector2i(x,y)]={"cap":cap,"relief":[6,6,6,6],"links":links}
  observations+=1
 return {"ok":true,"parts":parts,"observations":observations}
static func size_for(pairs:int,depth:int)->Vector2i:return Vector2i(2+2*pairs,depth)
static func role(q:Vector2i,size:Vector2i)->Vector2i:
 return Vector2i(0 if q.x==0 else 3 if q.x==size.x-1 else 1+posmod(q.x-1,2),0 if q.y==0 else 2 if q.y==size.y-1 else 1)
static func anchors(anchor:Vector2i,pairs:int,depth:int,columns:int,rows:int,gap:int)->Array[Vector2i]:
 var out:Array[Vector2i]=[];var size:=size_for(pairs,depth)
 for y in rows:
  for x in columns:out.append(anchor+Vector2i(x*(size.x+gap),y*(size.y+gap)))
 return out
static func fits(anchor:Vector2i,pairs:int,depth:int,columns:int,rows:int,gap:int,dims:Vector2i)->bool:
 var size:=size_for(pairs,depth)
 return anchor.x>=1 and anchor.y>=1 and anchor.x+columns*size.x+(columns-1)*gap<=dims.x-2 and anchor.y+rows*size.y+(rows-1)*gap<=dims.y-2
static func footprint(anchor:Vector2i,pairs:int,depth:int,columns:int,rows:int,gap:int)->Array[Vector2i]:
 var out:Array[Vector2i]=[];var size:=size_for(pairs,depth)
 for p in anchors(anchor,pairs,depth,columns,rows,gap):
  for y in size.y:
   for x in size.x:out.append(p+Vector2i(x,y))
 return out
static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,anchor:Vector2i,pairs:int,depth:int,columns:int,rows:int,gap:int,complete:bool=true)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open an authored custom AREA200 draft first.")
 if pairs<1 or depth<3 or columns<1 or rows<1 or gap<0:return C.fail("Choose a complete planter shape and nonnegative spacing.")
 if not fits(anchor,pairs,depth,columns,rows,gap,C.Blank.dimensions(doc,source)):return C.fail("Planter footprints and margins extend beyond the map.")
 var ev:=learn(donor)
 if not ev.ok:return ev
 var size:=size_for(pairs,depth);var plan:Dictionary={};var sites:=anchors(anchor,pairs,depth,columns,rows,gap)
 for p in sites:
  for y in size.y:
   for x in size.x:
    var q:=Vector2i(x,y);plan[p+q]=ev.parts[role(q,size)]
 var made:=Pipe.apply_plan(doc,source,donor,anchor,plan,"Hydroponic planter")
 if not made.ok:return made
 made.reverse_faces=0
 if complete:
  var finished:=Bench.complete_rear(made.document,source,donor,sites,size)
  if not finished.ok and not doc.get("design_override",false):return finished
  if finished.ok:made.document=finished.document;made.reverse_faces=finished.faces
 made.beds=sites.size();made.size=size;made.witnesses=ev.observations
 return made
