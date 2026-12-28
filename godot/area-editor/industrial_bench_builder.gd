extends RefCounted
## AREA119 laboratory tables are primary terrain with native six-unit east
## and south fascia. Independent overhead ducts are not part of the furniture.
const C:=preload("res://area_codec.gd")
const F:=preload("res://cliff_builder.gd")
const Pipe:=preload("res://industrial_pipe_builder.gd")
const WallTurn:=preload("res://prefab_wall_rotation.gd")
const Reverse:=preload("res://reverse_retaining_builder.gd")
const SHA:="474c1d0aa6e0937f3a64ec5dcbf315bf5a644fa5bbc22b6b87200c023b0cb547"
const WITNESSES:=[Vector2i(68,52),Vector2i(73,52)]
const CAPS:=[[[612,466],[619,474],[631,486],[278,93]],[[613,468],[620,476],[632,488],[280,96]]]
static func learn(d:Dictionary)->Dictionary:
 if not d.get("ok",false) or int(d.area)!=119 or str(d.source_sha256)!=SHA:return C.fail("Choose native AREA119 laboratory artwork.")
 var styles:Array=[]
 for k in 2:
  var start:Vector2i=WITNESSES[k];var parts:Dictionary={}
  for y in 4:
   for x in 2:
    var q:=Vector2i(x,y);var p:=start+q;var c:=C.cell(d,p.x,p.y);var cap:int=d.tiles+4*int(c.tile)
    if c.tile!=CAPS[k][y][x] or c.corners!=[14,14,14,14] or c.code!=(192 if q==Vector2i.ZERO else 0) or not C.Borrow.validate(d,d.bundle.decode_u32(cap),true):return C.fail("Native workbench cap/profile changed.")
    var links:Dictionary={}
    for side in [1,2]:
     var off:=C.Records.wall_offset(d,p.x,p.y,side==2)
     var expected:bool=(side==1 and y==3) or (side==2 and x==1)
     if expected:
      if off<0 or F.profile(d.bundle,d.width,d.height,p,side)!=Vector2i(6,6) or not C.Borrow.validate(d,d.bundle.decode_u32(off),true):return C.fail("Native workbench fascia changed.")
      links[side]={"offset":off,"profile":Vector2i(6,6)}
     elif off>=0:return C.fail("Unexpected embedded native workbench edge.")
    parts[q]={"cap":cap,"relief":[6,6,6,6],"links":links}
  styles.append({"parts":parts,"witness":start})
 # These compact electrical cabinets recur at two different main heights.
 # Their C51 interaction action belongs to the retail scenario. The decorative
 # cabinet uses solid authored terrain and its south cable remains walkable.
 var electrical:Dictionary={}
 for witness in [Vector2i(79,59),Vector2i(79,63),Vector2i(79,67),Vector2i(60,68),Vector2i(60,70)]:
  var c:=C.cell(d,witness.x,witness.y);var cable:=C.cell(d,witness.x,witness.y+1)
  var z:int=c.corners[0]
  if c.tile!=108 or c.code!=81 or c.corners!=[z,z,z,z] or C.height_lift(d,witness.x,witness.y)!=2 or cable.tile!=637 or cable.code!=0 or cable.corners!=[z-6,z-6,z-6,z-6]:return C.fail("Native electrical fixture and cable witness changed.")
  var box_cap:int=d.tiles+4*108;var cable_cap:int=d.tiles+4*637
  if d.bundle.decode_u32(box_cap)!=0x77800088 or d.bundle.decode_u32(cable_cap)!=0x3780009a:return C.fail("Native electrical art words changed.")
  var links:Dictionary={}
  for side in [1,2]:
   var off:=C.Records.wall_offset(d,witness.x,witness.y,side==2)
   if off<0 or F.profile(d.bundle,d.width,d.height,witness,side)!=Vector2i(6,6) or not C.Borrow.validate(d,d.bundle.decode_u32(off),true):return C.fail("Native electrical fascia changed.")
   links[side]={"offset":off,"profile":Vector2i(6,6)}
  electrical={Vector2i.ZERO:{"cap":box_cap,"relief":[6,6,6,6],"links":links},Vector2i.DOWN:{"cap":cable_cap,"relief":[0,0,0,0],"links":{},"solid":0}}
 return {"ok":true,"styles":styles,"electrical":electrical,"electrical_witnesses":5}
static func footprint(anchor:Vector2i,columns:int,rows:int,gap_x:int,gap_y:int,style:int=2)->Array[Vector2i]:
 var cells:Array[Vector2i]=[]
 for j in rows:
  for i in columns:
   var w:=1 if style==3 else 2;var h:=2 if style==3 else 4
   var p:=anchor+Vector2i(i*(w+gap_x),j*(h+gap_y))
   for y in h:
    for x in w:cells.append(p+Vector2i(x,y))
 return cells
static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,anchor:Vector2i,style:int,columns:int,rows:int,gap_x:int,gap_y:int,complete:bool=true)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open an authored custom AREA200 draft first.")
 if style not in [0,1,2,3] or columns<1 or rows<1 or gap_x<0 or gap_y<0:return C.fail("Select a valid table style and bank dimensions.")
 var evidence:=learn(donor)
 if not evidence.ok:return evidence
 var plan:Dictionary={}
 for j in rows:
  for i in columns:
   var w:=1 if style==3 else 2;var h:=2 if style==3 else 4
   var p:=anchor+Vector2i(i*(w+gap_x),j*(h+gap_y))
   var selected:int=(i+j)%2 if style==2 else style
   var parts:Dictionary=evidence.electrical if style==3 else evidence.styles[selected].parts
   for q:Vector2i in parts:plan[p+q]=parts[q]
 # Solid furniture is intentional: native C0 is also a world-map link code
 # and its retail movement table belongs to the surrounding scripted map.
 # Do not import that trigger or surrounding overhead duct.
 var made:=Pipe.apply_plan(doc,source,donor,anchor,plan,"Laboratory bench")
 if not made.ok:return made
 if complete:
  var anchors:Array[Vector2i]=[]
  for j in rows:
   for i in columns:anchors.append(anchor+Vector2i(i*((1 if style==3 else 2)+gap_x),j*((2 if style==3 else 4)+gap_y)))
  var finished:=complete_rear(made.document,source,donor,anchors,Vector2i.ONE if style==3 else Vector2i(2,4))
  if not finished.ok and not doc.get("design_override",false):return finished
  if finished.ok:made.document=finished.document;made.reverse_faces=finished.faces
 made.benches=columns*rows;made.fixtures=style==3
 return made

## Native AREA119 furniture and AREA118 planters omit north/west fascia. For custom designs,
## complete those two sides from the opposite source artwork, rotated
## exactly, rather than pretending the native source owns those faces.
static func complete_rear(doc:Dictionary,source:Dictionary,donor:Dictionary,anchors:Array[Vector2i],size:Vector2i)->Dictionary:
 var merged:=C.materialize(doc,source)
 if not merged.ok:return merged
 var layout:=C.Blank.layout(doc,source);layout.bundle=merged.bundle
 var refs:Dictionary={}
 for r in doc.get("wall_tiles",[]):refs[Vector3i(r.x,r.y,r.side)]=r
 var existing:Dictionary={}
 for r in C.Records.scan(layout).records:
  if r.op!=0:continue
  for q in C.Records.quads(layout,r):existing[Reverse.sig(q.vertices)]=true
 var out:=doc.duplicate(true);var donors:Dictionary={int(donor.area):donor};var cache:Dictionary={};var count:=0
 for p:Vector2i in anchors:
  for side in [1,2]:
   for i in (size.x if side==1 else size.y):
    var high:=p+Vector2i(i,0) if side==1 else p+Vector2i(0,i)
    var normal:=Vector2i.UP if side==1 else Vector2i.LEFT
    var edge:=Reverse.edge(layout,high,side==2)
    if edge.is_empty():continue
    if existing.has(Reverse.sig(edge.vertices)):continue
    var opposite:=high+Vector2i(0,size.y-1) if side==1 else high+Vector2i(size.x-1,0)
    var ref:Dictionary=refs.get(Vector3i(opposite.x,opposite.y,side),{})
    if ref.is_empty() or int(ref.area)!=int(donor.area) or str(ref.source_sha256)!=str(donor.source_sha256):return C.fail("No matching native furniture fascia on the opposite edge. Keep your design without completing the rear.")
    var v:=WallTurn.positive(layout,opposite,side)
    if v.is_empty():return C.fail("Furniture rear requires matching physical side relief.")
    var desired:=WallTurn.rotate_world(v,opposite,high,2)
    var face:Dictionary=ref.duplicate(true);face.word=donor.bundle.decode_u32(int(ref.offset))
    var mesh:=WallTurn.negative_mesh(face,desired,high,normal,layout,source,donors,cache)
    if not mesh.ok:return C.fail("Furniture rear: "+str(mesh.error)+" Keep your design without completing the rear.")
    out.composites.append(mesh.placement);existing[Reverse.sig(edge.vertices)]=true;count+=1
 var final:=C.materialize(out,source)
 if not final.ok:return final
 if final.width_table!=merged.width_table or final.wall_missing!=merged.wall_missing or final.relief_unsafe_seams!=merged.relief_unsafe_seams:return C.fail("Rear fascia changed the furniture geometry or collision.")
 return {"ok":true,"document":C.Blank.canonical(out),"faces":count}



static func repair(doc:Dictionary,source:Dictionary,donor:Dictionary,anchor:Vector2i)->Dictionary:
 var evidence:=learn(donor)
 if not evidence.ok:return evidence
 var refs:Dictionary=preload("res://sculpt_texture.gd").rows(doc,"borrowed_tiles")
 var styles:Array=[evidence.electrical,evidence.styles[0].parts,evidence.styles[1].parts]
 for j in 3:
  var good:=true
  for q:Vector2i in styles[j]:
   var r:Dictionary=refs.get(anchor+q,{})
   if _ref_word(donor,r)!=donor.bundle.decode_u32(int(styles[j][q].cap)):good=false;break
  if good:
   var anchors:Array[Vector2i]=[anchor]
   return complete_rear(doc,source,donor,anchors,Vector2i.ONE if j==0 else Vector2i(2,4))
 return C.fail("Select the original upper-left cell of a complete native laboratory table or electrical cabinet.")

const FLOOR_PHASES:=[[9,154,87,39],[364,126,358,356]]
static func _ref_word(donor:Dictionary,r:Dictionary)->int:
 if int(r.get("area",-1))!=119 or str(r.get("source_sha256",""))!=SHA or r.has("join"):return -1
 var off:int=r.get("offset",-1)
 if off<int(donor.tiles) or off+4>donor.bundle.size():return -1
 var word:int=donor.bundle.decode_u32(off)
 if r.has("orientation"):word=(word&~0x70000)|(int(r.orientation)<<16)
 return word

## A real cable replaces one floor tile. Three adjacent cap references
## determine its base phase; never infer material from world-coordinate parity.
static func _turned_word(t,word:int,turn:int)->int:
 var o:int=t.floor_orientation(word,turn)
 return (word&~0x70000)|(o<<16) if o>=0 else -1

static func cable_floor(donor:Dictionary,refs:Dictionary,p:Vector2i,turn:int=0)->Dictionary:
 var candidates:Array=[]
 var t:=preload("res://native_tiles.gd").new(donor) if turn!=0 else null
 for family in 2:
  for phase in 4:
   var good:=true
   for d in [Vector2i.LEFT,Vector2i.RIGHT,Vector2i.DOWN]:
    var i:int=posmod(d.x+(phase&1),2)+2*posmod(d.y+((phase>>1)&1),2)
    var expected:int=donor.bundle.decode_u32(int(donor.tiles)+4*int(FLOOR_PHASES[family][i]))
    if turn!=0:expected=_turned_word(t,expected,turn)
    var offset:=preload("res://native_mesh.gd").rotate_xy(d,turn)
    if _ref_word(donor,refs.get(p+offset,{}))!=expected:good=false;break
   if good:
    var row:Dictionary={"family":family,"tile":int(FLOOR_PHASES[family][phase])}
    if turn!=0:row.orientation=int(t.floor_orientation(donor.bundle.decode_u32(int(donor.tiles)+4*int(row.tile)),turn))
    candidates.append(row)
 return candidates[0] if candidates.size()==1 else {}

static func reconcile_paint(before:Dictionary,target:Dictionary,result:Dictionary,smart_area:int=-1,smart_family:int=-1)->Dictionary:
 if not result.get("ok",false) or int(before.get("target_area",-1))!=200 or int(result.get("changed",0))<1:return result
 var old:Dictionary=preload("res://sculpt_texture.gd").rows(before,"borrowed_tiles")
 if not old.values().any(func(r):return int(r.get("area",-1))==119 and r.get("source_sha256","")==SHA):return result
 var donor:=C.read_original(target.media_root,119)
 if not donor.ok or donor.source_sha256!=SHA:return result
 var now:Dictionary=preload("res://sculpt_texture.gd").rows(result.document,"borrowed_tiles")
 var out:Dictionary=result.document;var changed:=0;var kept:=0
 var t:=preload("res://native_tiles.gd").new(donor)
 for p:Vector2i in old:
  var turn:=-1;var q:=p
  for r in 4:
   if _ref_word(donor,old[p])!=_turned_word(t,0x3780009a,r):continue
   var n:=p+preload("res://native_mesh.gd").rotate_xy(Vector2i.UP,r)
   if _ref_word(donor,old.get(n,{}))!=_turned_word(t,0x77800088,r):continue
   turn=r;q=n;break
  if turn<0:continue
  var former:=cable_floor(donor,old,p,turn)
  if former.is_empty():continue
  var fresh:=cable_floor(donor,now,p,turn)
  var cabinet_changed:bool=now.get(q,{})!=old[q]
  var cable_changed:bool=now.get(p,{})!=old[p]
  if smart_area==119 and smart_family==int(former.family) and fresh==former:
   # Ordinary floor strokes preserve the whole object and baked cable.
   for cell in [q,p]:
    if now.get(cell,{})==old[cell]:continue
    var r:=C.paint_borrowed_tiles(out,target,[cell],donor,int(old[cell].offset),int(old[cell].get("orientation",-1)))
    if not r.ok:return r
    out=r.document;kept+=1
  elif cabinet_changed and not cable_changed:
   # Direct removal of the cabinet retires its baked cable, with exact
   # source-proven base phase. Explicit cable painting is never undone.
   var base:Dictionary=fresh if not fresh.is_empty() else former
   var r:=C.paint_borrowed_tiles(out,target,[p],donor,int(donor.tiles)+4*int(base.tile),int(base.get("orientation",-1)))
   if not r.ok:return r
   out=r.document;changed+=1
 if changed==0 and kept==0:return result
 var compiled:=C.materialize(out,target)
 if not compiled.ok:return compiled
 var answer:=result.duplicate(true);answer.document=out;answer.bundle=compiled.bundle;answer.changed=0 if out==before else maxi(1,int(result.changed)+changed-kept)
 answer.warning=str(result.get("warning",""))+" %d electrical cable tiles restored; %d fixture pieces preserved."%[changed,kept]
 return answer
