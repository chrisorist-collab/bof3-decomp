extends RefCounted
## Independent authoring with a learned native recessed band vocabulary.
## Width/placement are authored, never the original source map layout.
const C:=preload("res://area_codec.gd")
const S:=preload("res://recessed_band_source.gd")
const P:=preload("res://pool_builder.gd")
const R:=preload("res://scene_records.gd")
const T:=preload("res://native_tiles.gd")
const G:=preload("res://native_ground_palette.gd")
static func footprint(anchor:Vector2i,core_width:int,style:Dictionary)->Dictionary:
 if core_width<4 or core_width>48:return C.fail("Choose a native band core width of 4–48 cells.")
 var cells:Dictionary={};var all:Dictionary={}
 for y in range(-1,int(style.native_rows)+1):
  for x in range(-1,core_width+3):
   var p:=anchor+Vector2i(x,y)
   all[p]=true
   if x>=0 and x<=core_width+1 and y>=0 and y<int(style.native_rows):cells[p]=true
 return {"ok":true,"cells":cells,"all":all}
static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,anchor:Vector2i,core_width:int,family:int)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open a custom AREA200 draft first.")
 var g:=G.new(donor,T.new(donor));var style:=S.learn(g,family)
 if not style.ok:return style
 var plan:=footprint(anchor,core_width,style)
 if not plan.ok:return plan
 if P._protected(doc,plan.all):return C.fail("Band overlaps an authored object, spawn, interaction or navigation region.")
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var layout:=C.Blank.layout(doc,source);layout.bundle=before.bundle
 var land:=999
 for p:Vector2i in plan.all:
  var c:=C.cell(layout,p.x,p.y)
  if not c.get("ok",false) or c.tile==0 or c.code!=0 or c.corners.min()!=c.corners.max():return C.fail("Prepare a level open painted rectangle including one cell of margin.")
  if land==999:land=c.corners[0]
  if c.corners[0]!=land:return C.fail("Band and surrounding retaining edges need one level foundation.")
 var bed:int=land-int(style.depth)
 if bed< -128:return C.fail("Recess exceeds the native signed height range.")
 var batches:Dictionary={};var patch:Dictionary={};var roles:Dictionary={}
 for p:Vector2i in plan.cells:
  var x:int=p.x-anchor.x;var y:int=p.y-anchor.y;var row:Dictionary=style.rows[y]
  var offset:int=row.left if x==0 else row.right if x==core_width+1 else row.middle
  if not batches.has(offset):batches[offset]=[]
  batches[offset].append(p);roles[p]=offset
  patch[p]={"corners":[bed,bed,bed,bed],"solid":0,"restore":false}
 var out:=doc.duplicate(true)
 for offset in batches:
  var pts:Array[Vector2i]=[];pts.assign(batches[offset])
  var paint:=C.paint_borrowed_tiles(out,source,pts,donor,int(offset))
  if not paint.ok:return paint
  out=paint.document
 var sculpt:=C.Blank.set_cell_relief_patch(out,source,patch,true)
 if not sculpt.ok:return sculpt
 out=sculpt.document
 var mid:=C.materialize(out,source)
 if not mid.ok:return mid
 var dims:=C.Blank.dimensions(out,source)
 var walls:Dictionary={};var authored:Dictionary={}
 for row in out.get("wall_tiles",[]):walls[Vector3i(row.x,row.y,row.side)]=row
 for x in core_width+2:
  var p:=anchor+Vector2i(x,-1)
  if not R.edge(mid.bundle,dims.x,dims.y,p.x,p.y,false):return C.fail("Native north retaining drop not present.")
  var offset:int=style.north_left if x==0 else style.north_right if x==core_width+1 else style.north_middle
  var row:Dictionary={"x":p.x,"y":p.y,"side":1,"area":donor.area,"offset":offset,"source_sha256":donor.source_sha256}
  walls[Vector3i(p.x,p.y,1)]=row;authored[Vector3i(p.x,p.y,1)]=row
 for y in int(style.native_rows):
  var p:=anchor+Vector2i(-1,y)
  if not R.edge(mid.bundle,dims.x,dims.y,p.x,p.y,true):return C.fail("Native west retaining drop not present.")
  var row:Dictionary={"x":p.x,"y":p.y,"side":2,"area":donor.area,"offset":int(style.rows[y].west_wall),"source_sha256":donor.source_sha256}
  walls[Vector3i(p.x,p.y,2)]=row;authored[Vector3i(p.x,p.y,2)]=row
 out.wall_tiles=walls.values()
 var final:=C.materialize(out,source)
 if not final.ok:return final
 if final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams:return C.fail("Band would introduce a missing retaining edge or unsafe seam.")
 return {"ok":true,"document":C.Blank.canonical(out),"cells":plan.cells.size(),"walls":authored.size(),"roles":roles,"wall_refs":authored,"bed":bed,"land":land,"style":style}
