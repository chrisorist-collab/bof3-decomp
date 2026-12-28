extends RefCounted
## Native terrain approaches to industrial upper ducts. The main terrain
## owns the grade, and only the adjoining span uses the secondary table.
const C:=preload("res://area_codec.gd")
const F:=preload("res://cliff_builder.gd")
const E:=preload("res://industrial_elbow_source.gd")
const D:=preload("res://composite_document.gd")
const B:=preload("res://layered_bridge_builder.gd")
const P:=preload("res://room_builder.gd")
static func learn(donor:Dictionary)->Dictionary:
 var elbow:=E.learn(donor)
 if not elbow.ok:return elbow
 var a:Vector2i=elbow.witness+Vector2i(5,1);var top:int=elbow.deck_z
 var steps:Array=[];var tiles:=C.Paint.inventory(donor)
 for x in 6:
  var high:=top-maxi(0,x-1)*6;var low:=high-(0 if x==0 else 6)
  var caps:Array=[]
  for y in 3:
   var p:=a+Vector2i(x,y);var c:=C.cell(donor,p.x,p.y)
   if c.corners!=[high,low,high,low] or c.tile<1 or not tiles.has(c.tile):return C.fail("Source graded industrial lane does not have three matching six-unit courses.")
   var offset:int=donor.tiles+4*c.tile
   if not C.Borrow.validate(donor,donor.bundle.decode_u32(offset),true):return C.fail("Native industrial ramp material is not resident.")
   caps.append(offset)
  var side:=-1
  if x>0:
   var p:=a+Vector2i(x,2);side=C.Records.wall_offset(donor,p.x,p.y,false)
   if side<0 or F.profile(donor.bundle,donor.width,donor.height,p,1)!=Vector2i(8,8) or not C.Borrow.validate(donor,donor.bundle.decode_u32(side),true):return C.fail("Source industrial ramp is missing an eight-unit fascia profile.")
  steps.append({"caps":caps,"side":side,"relative":[high-top,low-top,high-top,low-top]})
 # Native flat landing omits the terrain side and draws a separate 8-high
 # fascia quad at its south edge. Verify the exact word and shape.
 var face_offset:=-1
 for r in C.Records.scan(donor).records:
  if r.op!=0:continue
  for q in C.Records.quads(donor,r):
   var p:=a+Vector2i(0,3)
   if q.vertices==[Vector3(p.x,p.y,top),Vector3(p.x+1,p.y,top),Vector3(p.x,p.y,top-8),Vector3(p.x+1,p.y,top-8)]:
    face_offset=int(q.offset)+16;break
 if face_offset<0:return C.fail("No source industrial landing fascia.")
 var word:int=donor.bundle.decode_u32(face_offset)
 for r in preload("res://asset_inventory.gd").build(donor):
  if r.category==3 and r.word==word:face_offset=r.offset;break
 return {"ok":true,"area":donor.area,"source_sha256":donor.source_sha256,"witness":a,"top":top,"grade":6,"steps":steps,"landing_fascia":face_offset}
static func footprint(anchor:Vector2i,courses:int)->Array[Vector2i]:
 var out:Array[Vector2i]=[]
 for x in courses+1:
  for y in 3:out.append(anchor+Vector2i(x,y))
 return out
static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,anchor:Vector2i,courses:int)->Dictionary:
 var style:=learn(donor)
 if not style.ok:return style
 if courses<1 or courses>5:return C.fail("Choose one to five witnessed six-unit native ramp courses.")
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var old:=C.Blank.layout(doc,source);old.bundle=before.bundle
 var covered:=footprint(anchor,courses);var protection:Dictionary={}
 for p in covered:protection[p]=true
 if P._protected(doc,protection):return C.fail("Industrial ramp footprint intersects protected authored content.")
 var preceding:=C.cell(old,anchor.x-1,anchor.y)
 if not preceding.ok or preceding.tile==0:return C.fail("Select the open floor cell immediately east of a level upper duct or landing.")
 var top:int=preceding.corners[1]+C.height_lift(old,anchor.x-1,anchor.y)
 for y in 3:
  var p:=anchor+Vector2i(-1,y);var cell:=C.cell(old,p.x,p.y);var lift:=C.height_lift(old,p.x,p.y)
  if cell.tile==0 or cell.code!=0 or cell.corners[1]+lift!=top or cell.corners[3]+lift!=top:return C.fail("Prepare a three-lane level upper duct outlet or open landing.")
 if top>127 or top-courses*6-8< -128:return C.fail("Ramp exceeds signed native elevation range.")
 var patch:Dictionary={};var batches:Dictionary={};var refs:Dictionary={};var touched:Dictionary={}
 var free:bool=doc.get("design_override",false)
 for x in courses+1:
  var high:=top-maxi(0,x-1)*6;var low:=high-(0 if x==0 else 6)
  for y in 3:
   var p:=anchor+Vector2i(x,y)
   if p.x<1 or p.y<1 or p.x>=old.width-1 or p.y>=old.height-1:return C.fail("Ramp and its fascia must remain inside the native map.")
   if C.height_lift(old,p.x,p.y)!=0:return C.fail("Ramp footprint overlaps an existing secondary height.")
   var off:int=style.steps[x].caps[y]
   if not batches.has(off):batches[off]=[]
   batches[off].append(p);patch[p]={"corners":[high,low,high,low],"solid":0,"restore":false};touched[p]=true
  for y in [-1,3]:
   var p:=anchor+Vector2i(x,y)
   if p.x<1 or p.y<1 or p.x>=old.width-1 or p.y>=old.height-1:return C.fail("Ramp and side backing must stay inside the native map.")
   var edge:=C.cell(old,p.x,p.y)
   if edge.tile!=0:
    if not free:return C.fail("Ramp side footprint intersects existing painted terrain. Keep your design to leave that side untouched.")
    continue
   # The landing uses a separate suspended fascia, not a drawn terrain wall.
   var delta:=0 if x==0 else 8
   patch[p]={"corners":[high-delta,low-delta,high-delta,low-delta],"solid":-1,"restore":false}
 for y in 3:
  var p:=anchor+Vector2i(courses+1,y)
  if p.x<1 or p.x>=old.width-1:return C.fail("Ramp needs one interior cell beyond its lower end.")
  var end:=C.cell(old,p.x,p.y);var bottom:=top-courses*6
  if end.tile==0:patch[p]={"corners":[bottom,bottom,bottom,bottom],"solid":-1,"restore":false}
  elif not free and (end.code!=0 or end.corners[0]!=bottom or end.corners[2]!=bottom or C.height_lift(old,p.x,p.y)!=0):return C.fail("Ramp bottom does not meet an open receiving floor at its exact elevation. Keep your design to retain the existing neighbor.")
 var out:=doc.duplicate(true)
 for off in batches:
  var points:Array[Vector2i]=[];points.assign(batches[off])
  var paint:=C.paint_borrowed_tiles(out,source,points,donor,off)
  if not paint.ok:return paint
  out=paint.document
 var shaped:=C.Blank.set_cell_relief_patch(out,source,patch,true)
 if not shaped.ok:return shaped
 out=shaped.document
 var interim:=C.materialize(out,source)
 if not interim.ok:return interim
 var layout:=C.Blank.layout(out,source);layout.bundle=interim.bundle
 for row in out.get("wall_tiles",[]):refs[Vector3i(row.x,row.y,row.side)]=row
 for x in range(1,courses+1):
  var p:=anchor+Vector2i(x,2);var profile:=F.profile(interim.bundle,layout.width,layout.height,p,1)
  if profile==Vector2i(8,8):refs[Vector3i(p.x,p.y,1)]={"x":p.x,"y":p.y,"side":1,"area":donor.area,"offset":style.steps[x].side,"source_sha256":donor.source_sha256}
  elif not free:return C.fail("Ramp fascia profile differs from native eight-unit edge because an existing terrain footprint intersects.")
 if not refs.is_empty():out.wall_tiles=refs.values()
 # The exact original landing panel hangs below the cap; its face is
 # independent of the lower terrain and does not add collision or lift.
 var t:=D.new_document();t.name="Industrial approach landing fascia";t.width=1;t.height=1;t.anchor_x=0;t.anchor_y=0;t.elevation=-8;t.authored_mesh=[]
 B.add_face(t,donor,int(style.landing_fascia),[[0,64,128],[64,64,128],[0,64,0],[64,64,0]])
 var place:=C.place_composite(out,source,t,anchor.x,anchor.y+2)
 if not place.ok:return place
 out=place.document
 var final:=C.materialize(out,source)
 if not final.ok:return final
 if not free and final.wall_missing>before.wall_missing:return C.fail("The approach footprint introduces an unmatched retaining edge.")
 return {"ok":true,"document":C.Blank.canonical(out),"cells":covered.size(),"faces":courses+1,"top":top,"bottom":top-courses*6,"grade":6}
