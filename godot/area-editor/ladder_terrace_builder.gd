extends RefCounted
## Native B3 east-facing ladder strips and independently constructed landings.
## Source traversal proofs are applied by the existing compiler, never synthesized.
const C:=preload("res://area_codec.gd")
const F:=preload("res://cliff_builder.gd")
const G:=preload("res://native_ground_palette.gd")
const T:=preload("res://native_tiles.gd")
const R:=preload("res://scene_records.gd")
const P:=preload("res://room_builder.gd")
static func _flat(c:Dictionary,z:int)->bool:
 return c.get("ok",false) and c.tile>0 and c.code==0 and c.corners==[z,z,z,z]
static func _native_cap(d:Dictionary,c:Dictionary)->bool:
 return c.tile>0 and C.Borrow.validate(d,d.bundle.decode_u32(d.tiles+c.tile*4),true)
static func _row(d:Dictionary,g:G,table:PackedByteArray,p:Vector2i,family:int)->Dictionary:
 var c:=C.cell(d,p.x,p.y)
 if c.code!=0xb3 or not _native_cap(d,c) or c.corners.min()!=c.corners.max():return {}
 var z:int=c.corners[0];var left:=C.cell(d,p.x-1,p.y);var right:=C.cell(d,p.x+1,p.y)
 var low:int=right.corners[0]
 if z<=low or not _flat(left,z) or not _flat(right,low) or g._material_labels(left.tile)!=[family,family,family,family] or not g._material_labels(right.tile).has(family):return {}
 var east:=R.wall_offset(d,p.x,p.y,true)
 if east<0 or F.profile(d.bundle,d.width,d.height,p,2)!=Vector2i(z-low,z-low) or not C.Borrow.validate(d,d.bundle.decode_u32(east)):return {}
 var i:int=p.y*d.width+p.x;var cls:int=int(table[i/2]&15) if i&1 else int(table[i/2]>>4)
 if cls not in [0,1,3]:return {}
 return {"p":p,"high":z,"low":low,"cap":d.tiles+c.tile*4,"east":east,"class":cls,"left":d.tiles+left.tile*4,"right":d.tiles+right.tile*4}
static func learn(d:Dictionary,family:int)->Dictionary:
 if not d.get("ok",false):return C.fail("Choose an original terrain donor.")
 var g:=G.new(d,T.new(d));var width:PackedByteArray
 for e in d.entries:
  if e.type==0 and e.address==0x80032000:width=d.archive.slice(e.offset,e.offset+e.size)
 if width.size()<(int(d.width)*int(d.height)+1)/2:return C.fail("Donor has no native traversal table.")
 var flat:Dictionary={};var south:Dictionary={};var rows:Dictionary={};var styles:Array=[]
 for y in range(1,d.height-1):
  for x in range(1,d.width-1):
   var p:=Vector2i(x,y);var c:=C.cell(d,x,y)
   if c.tile and c.code==0 and c.corners.min()==c.corners.max() and g._material_labels(c.tile)==[family,family,family,family] and _native_cap(d,c):
    var off:int=d.tiles+c.tile*4;flat[off]=int(flat.get(off,0))+1
   if (c.code&0xf0)!=0xb0 and c.tile and c.corners.min()==c.corners.max() and g._material_labels(c.tile).count(family)>=2:
    var off:=R.wall_offset(d,x,y,false)
    if off>=0 and C.Borrow.validate(d,d.bundle.decode_u32(off)):
     var drop:=F.profile(d.bundle,d.width,d.height,p,1)
     if drop.x>0 and drop.x==drop.y:
      if not south.has(drop.x):south[drop.x]={}
      var group:Dictionary=south[drop.x]
      if not group.has(off):group[off]={"offset":off,"count":0,"witness":p,"cap":c.tile}
      group[off].count+=1
   if x>1 and x<d.width-2 and c.code==0xb3:
    var row:=_row(d,g,width,p,family)
    if not row.is_empty():rows[p]=row
 for p:Vector2i in rows:
  var start:Dictionary=rows[p];var prev:Dictionary=rows.get(p-Vector2i.DOWN,{})
  if not prev.is_empty() and prev.high==start.high and prev.low==start.low:continue
  var run:Array=[];var q:=p
  while rows.has(q):
   var r:Dictionary=rows[q]
   if r.high!=start.high or r.low!=start.low:break
   run.append(r);q+=Vector2i.DOWN
  if run.size()<2 or run.size()>16:continue
  var drop:int=start.high-start.low;var south_ref:Dictionary={}
  if south.has(drop):
   for r in south[drop].values():
    if south_ref.is_empty() or r.count>south_ref.count:south_ref=r
  styles.append({"origin":p,"length":run.size(),"high":start.high,"low":start.low,"drop":drop,"parts":run,"south":south_ref})
 if flat.is_empty() or styles.is_empty():return C.fail("No verified flat east-facing native B3 ladder strip for this terrain.")
 styles.sort_custom(func(a,b):return (not a.south.is_empty() and b.south.is_empty()) if a.south.is_empty()!=b.south.is_empty() else (a.drop<b.drop if a.drop!=b.drop else (a.origin.y<b.origin.y if a.origin.y!=b.origin.y else a.origin.x<b.origin.x)))
 var offsets:Array=flat.keys();offsets.sort_custom(func(a,b):return flat[a]>flat[b])
 return {"ok":true,"family":family,"flat_refs":flat,"floor":offsets[0],"styles":styles,"ground":g}
static func footprint(anchor:Vector2i,width:int,style:Dictionary,install:bool)->Dictionary:
 if width<3 or width>20:return C.fail("Choose a landing width of 3-20 cells.")
 var length:int=style.length
 if not install and style.south.is_empty():return C.fail("This ladder has no observed same-drop ordinary south retaining face; use existing-edge installation.")
 var ladder:Array[Vector2i]=[];var cells:Dictionary={};var landings:Dictionary={}
 for n in length:
  var p:=anchor+Vector2i(0,n) if install else anchor+Vector2i(width-1,n)
  ladder.append(p)
  landings[p+Vector2i.RIGHT]=true;landings[p+Vector2i.LEFT]=true
  if install:cells[p]=true
  else:
   for x in width:cells[anchor+Vector2i(x,n)]=true
 return {"ok":true,"cells":cells,"ladder":ladder,"landings":landings}
static func _compatible(c:Dictionary,ref:Dictionary,donor:Dictionary,learned:Dictionary,z:int)->bool:
 if not _flat(c,z) or int(ref.get("area",-1))!=int(donor.area) or str(ref.get("source_sha256",""))!=str(donor.source_sha256):return false
 var g:G=learned.ground;var labels:Array=g._material_labels(int((int(ref.offset)-int(donor.tiles))/4))
 return labels.size()==4 and labels.has(int(learned.family))
static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,learned:Dictionary,style:Dictionary,anchor:Vector2i,width:int,install:bool)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open an authored custom AREA200 draft first.")
 if not learned.get("ok",false) or not learned.styles.has(style):return C.fail("Select a verified native ladder style.")
 var plan:=footprint(anchor,width,style,install)
 if not plan.ok:return plan
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var layout:=C.Blank.layout(doc,source);layout.bundle=before.bundle
 if anchor.x<2 or anchor.y<2 or anchor.x>=layout.width-2 or anchor.y>=layout.height-2:return C.fail("Select an interior anchor.")
 var base:int=C.cell(layout,anchor.x,anchor.y).get("corners",[0])[0]
 if install:
  if not doc.get("native_steps",false):return C.fail("Existing-edge installation needs native-step relief.")
  base-=int(style.drop)
 var high:int=base+int(style.drop)
 if base< -128 or high>127:return C.fail("Ladder exceeds signed native range.")
 var full:Dictionary=plan.cells.duplicate();full.merge(plan.landings)
 if P._protected(doc,full):return C.fail("Ladder or landing intersects protected map content.")
 var refs:Dictionary={}
 for r in doc.get("borrowed_tiles",[]):refs[Vector2i(r.x,r.y)]=r
 for p:Vector2i in full:
  if p.x<2 or p.y<2 or p.x>=layout.width-2 or p.y>=layout.height-2:return C.fail("Ladder and landings must fit inside the painted map.")
 if not install:
  for p:Vector2i in plan.cells:
   if not _compatible(C.cell(layout,p.x,p.y),refs.get(p,{}),donor,learned,base):return C.fail("Prepare matching level open native ground before raising the landing.")
  for p:Vector2i in plan.cells:
   for dy in range(-1,2):
    for dx in range(-1,2):
     var q:=p+Vector2i(dx,dy)
     if plan.cells.has(q):continue
     if not _compatible(C.cell(layout,q.x,q.y),refs.get(q,{}),donor,learned,base) or P._protected(doc,{q:true}):return C.fail("Keep a level, unoccupied, native ground margin around the landing.")
 else:
  for p:Vector2i in plan.ladder:
   if not _compatible(C.cell(layout,p.x,p.y),refs.get(p,{}),donor,learned,high) or not _compatible(C.cell(layout,p.x-1,p.y),refs.get(p-Vector2i.RIGHT,{}),donor,learned,high) or not _compatible(C.cell(layout,p.x+1,p.y),refs.get(p+Vector2i.RIGHT,{}),donor,learned,base):return C.fail("Existing east edge must match exact upper and lower landing heights and native ground.")
   if F.profile(before.bundle,layout.width,layout.height,p,2)!=Vector2i(style.drop,style.drop):return C.fail("Existing east edge does not match the source ladder drop.")
 var out:=doc.duplicate(true);var batches:Dictionary={};var patch:Dictionary={}
 for i in style.length:
  var p:Vector2i=plan.ladder[i];var r:Dictionary=style.parts[i]
  if not batches.has(r.cap):batches[r.cap]=[]
  batches[r.cap].append(p)
 for off in batches:
  var points:Array[Vector2i]=[];points.assign(batches[off]);var ink:=C.paint_borrowed_tiles(out,source,points,donor,int(off))
  if not ink.ok:return ink
  out=ink.document
 if not install:
  for p:Vector2i in plan.cells:patch[p]={"corners":[high,high,high,high],"solid":0,"restore":false}
  var shaped:=C.Blank.set_cell_relief_patch(out,source,patch,true)
  if not shaped.ok:return shaped
  out=shaped.document
 var walls:Dictionary={}
 for r in out.get("wall_tiles",[]):walls[Vector3i(r.x,r.y,r.side)]=r
 for i in style.length:
  var p:Vector2i=plan.ladder[i];var r:Dictionary=style.parts[i]
  walls[Vector3i(p.x,p.y,2)]={"x":p.x,"y":p.y,"side":2,"area":donor.area,"offset":r.east,"source_sha256":donor.source_sha256}
 if not install:
  for x in width:
   var p:=anchor+Vector2i(x,style.length-1)
   walls[Vector3i(p.x,p.y,1)]={"x":p.x,"y":p.y,"side":1,"area":donor.area,"offset":style.south.offset,"source_sha256":donor.source_sha256}
 out.wall_tiles=walls.values()
 var stamped:=C.stamp_source_walk(out,source,donor,Rect2i(style.origin,Vector2i(1,style.length)),plan.ladder[0],high-int(style.high))
 if not stamped.ok:return stamped
 var final:=C.materialize(stamped.document,source)
 if not final.ok:return final
 if stamped.changed!=style.length or final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams:return C.fail("Ladder introduces missing walls, unsafe seams or unresolved source traversal.")
 return {"ok":true,"document":C.Blank.canonical(stamped.document),"plan":plan,"high":high,"low":base,"changed":stamped.changed,"style":style}
