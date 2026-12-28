extends RefCounted
## Independent six-unit furniture footprints. Original source witnesses
## establish material roles and the real height/anchor conventions.
const C:=preload("res://area_codec.gd")
const R:=preload("res://scene_records.gd")
const A:=preload("res://asset_inventory.gd")
const D:=preload("res://composite_document.gd")
const W:=preload("res://warehouse_builder.gd")
const CB:=preload("res://ship_cabin_builder.gd")
const P:=preload("res://room_builder.gd")
const CG:=preload("res://cargo_builder.gd")
const SW:=preload("res://ship_winch.gd")
const FAMILIES:={
 37:{"name":"Cloth-covered square table","at":Vector2i(18,16),"size":Vector2i(2,2),"base":44,"axis":0,"stock":[62868,62892,63436],"seat":[62924,63036]},
 1:{"name":"Timber bar / long table","at":Vector2i(79,6),"size":Vector2i(5,2),"base":0,"axis":1,"stock":[48520,48544],"seat":[48392,48624]},
 27:{"name":"Kitchen preparation counter","at":Vector2i(53,54),"size":Vector2i(2,9),"base":0,"axis":2,"stock":[65092,65312,65564,65792,66072,66320],"seat":[]}
}
static var cache:Dictionary={}

static func learn(src:Dictionary)->Dictionary:
 if not src.get("ok",false) or not FAMILIES.has(src.get("area",-1)):return C.fail("Select original AREA037 (square table), AREA001 (long table), or AREA027 (counter).")
 if cache.has(src.source_sha256):return cache[src.source_sha256]
 var f:Dictionary=FAMILIES[src.area];var size:Vector2i=f.size;var at:Vector2i=f.at;var z:int=f.base
 var inv:Dictionary={}
 for art in A.build(src):inv[Vector2i(art.category,art.offset)]=art
 var cells:Dictionary={}
 for y in size.y:
  for x in size.x:
   var p:=at+Vector2i(x,y);var c:=C.cell(src,p.x,p.y)
   if not c.ok or not c.tile or c.code!=16 or c.corners!=[z+6,z+6,z+6,z+6]:return C.fail("Native furniture witness changed: expected solid six-unit tabletop.")
   var floor_ref:=W._ref(src,inv,1,int(src.tiles)+4*int(c.tile))
   if floor_ref.is_empty():return C.fail("Missing original tabletop material.")
   var walls:Dictionary={}
   for side in [1,2]:
    var expect:bool=y==size.y-1 if side==1 else x==size.x-1
    var off:=R.wall_offset(src,p.x,p.y,side==2)
    if expect:
     var wall:=W._ref(src,inv,2,off)
     if wall.is_empty():return C.fail("Missing original end or side panel.")
     walls[side]=wall
    elif off>=0:return C.fail("Unexpected internal furniture wall.")
   cells[Vector2i(x,y)]={"floor":floor_ref,"walls":walls}
 # Verify the ground outside the original structure, independent of its layout.
 for y in range(-1,size.y+1):
  for x in range(-1,size.x+1):
   if x>=0 and y>=0 and x<size.x and y<size.y:continue
   var c:=C.cell(src,at.x+x,at.y+y)
   if not c.ok or not c.tile or c.corners!=[z,z,z,z]:return C.fail("Furniture witness has no verified level perimeter.")
 var stock:Array=[];var seats:Array=[]
 for group in [f.stock,f.seat]:
  for off in group:
   var b:=A.source_billboard(src,off)
   if b.is_empty() or int(b.condition)!=0x4001:return C.fail("Missing static source furniture prop.")
   var c:=C.cell(src,b.anchor.x,b.anchor.y);var elevated:bool=group==f.stock
   if not c.ok or not c.tile or c.corners.min()!=c.corners.max() or float(c.corners[0])!=b.position.z or int(c.code)!=(16 if elevated else 0):return C.fail("Source prop does not occupy a verified support height.")
   if elevated:stock.append(b)
   else:seats.append(b)
 var result:={"ok":true,"name":f.name,"at":at,"size":size,"base":z,"axis":f.axis,"cells":cells,"stock":stock,"seats":seats,"area":src.area,"source_sha256":src.source_sha256}
 cache[src.source_sha256]=result;return result

static func _role(i:int,n:int,source_len:int)->int:
 if i==0:return 0
 if i==n-1:return source_len-1
 return 1+(i-1)%(source_len-2)

static func plan(at:Vector2i,length:int,style:Dictionary,stock:bool,seats:bool)->Dictionary:
 if not style.get("ok",false):return C.fail("Select a qualified source furniture family.")
 var axis:int=style.axis
 if axis==0:length=2
 elif length<3 or length>10:return C.fail("Choose a length from 3 to 10 cells.")
 var size:=Vector2i(length,2) if axis==1 else Vector2i(2,length) if axis==2 else Vector2i(2,2)
 var cells:Dictionary={};var props:Array=[];var seat_cells:Array[Vector2i]=[]
 for y in size.y:
  for x in size.x:
   var ref:=Vector2i(x,y)
   if axis==1:ref.x=_role(x,size.x,style.size.x)
   if axis==2:ref.y=_role(y,size.y,style.size.y)
   var role:Dictionary=style.cells[ref];var walls:Dictionary={}
   if y==size.y-1:walls[1]=role.walls[1]
   if x==size.x-1:walls[2]=role.walls[2]
   cells[at+Vector2i(x,y)]={"floor":role.floor,"walls":walls,"source_cell":ref}
 if stock:
  if axis==0:
   props.append({"at":at,"fragment":style.stock[0],"tabletop":true})
   props.append({"at":at+Vector2i(1,0),"fragment":style.stock[1],"tabletop":true})
  elif axis==1:
   for i in range(0,length,2):props.append({"at":at+Vector2i(i,int(i/2)%2),"fragment":style.stock[int(i/2)%style.stock.size()],"tabletop":true})
  else:
   for j in range(0,length):
    if j==0 or j%2==1:props.append({"at":at+Vector2i(0 if j==0 else 1,j),"fragment":style.stock[int((j+1)/2)%style.stock.size()],"tabletop":true})
 if seats and not style.seats.is_empty():
  if axis==0:
   props.append({"at":at+Vector2i(2,1),"fragment":style.seats[0],"tabletop":false})
   props.append({"at":at+Vector2i(1,2),"fragment":style.seats[1],"tabletop":false})
  elif axis==1:
   for i in range(0,length,2):
    props.append({"at":at+Vector2i(i,-1),"fragment":style.seats[0],"tabletop":false})
    props.append({"at":at+Vector2i(i,2),"fragment":style.seats[1],"tabletop":false})
 for pr in props:
  if not pr.tabletop:seat_cells.append(pr.at)
 return {"ok":true,"at":at,"size":size,"cells":cells,"props":props,"seats":seat_cells,"bounds":Rect2i(at,size).grow(1)}

static func _closures(p:Dictionary,z:int)->Array:
 var out:Array=[];var at:Vector2i=p.at;var size:Vector2i=p.size
 for x in size.x:
  var ref:Dictionary=p.cells[at+Vector2i(x,size.y-1)].walls[1]
  var a:=Vector3(at.x+x,at.y,z+6);var b:=Vector3(at.x+x+1,at.y,z+6)
  out.append(CB._face(at+Vector2i(x,-1),z,ref,CB._wall(b,a,z,z),true,"Authored table north closure"))
 for y in size.y:
  var ref:Dictionary=p.cells[at+Vector2i(size.x-1,y)].walls[2]
  var a:=Vector3(at.x,at.y+y,z+6);var b:=Vector3(at.x,at.y+y+1,z+6)
  out.append(CB._face(at+Vector2i(-1,y),z,ref,CB._wall(a,b,z,z),true,"Authored table west closure"))
 return out

static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,at:Vector2i,length:int,stock:bool=true,seats:bool=true,preserve:bool=true)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open an authored custom AREA200 draft.")
 var style:=learn(donor)
 if not style.ok:return style
 var p:=plan(at,length,style,stock,seats)
 if not p.ok:return p
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var l:=C.Blank.layout(doc,source);l.bundle=before.bundle
 var base:=C.cell(l,at.x,at.y)
 if not base.ok or not base.tile:return C.fail("Select painted level floor for furniture.")
 var z:int=base.corners[0]
 if z+6>127:return C.fail("Tabletop exceeds signed native height range.")
 var occupied:Dictionary=p.cells.duplicate()
 for pr in p.props:occupied[pr.at]=true
 if P._protected(doc,occupied):return C.fail("Furniture overlaps an existing protected object or navigation cell.")
 var sprites:Dictionary={};var scene:Array=[]
 for r in R.scan(l).records:
  if r.op==39:
   var f:=R.sprite(l,r)
   if not f.is_empty():sprites[Vector2i(floori(f.position.x),floori(f.position.y))]=true
  else:scene.append_array(R.quads(l,r))
 var bounds:Rect2i=p.bounds
 for y in range(bounds.position.y,bounds.end.y):
  for x in range(bounds.position.x,bounds.end.x):
   if x<1 or y<1 or x>=l.width-1 or y>=l.height-1:return C.fail("Keep furniture and its clearance inside the map.")
   var pt:=Vector2i(x,y);var c:=C.cell(l,x,y)
   if not c.ok or not c.tile or c.code!=0 or c.corners!=[z,z,z,z]:return C.fail("Furniture needs a clear level footprint and one-cell open perimeter.")
   if not occupied.has(pt):continue
   if sprites.has(pt):return C.fail("Furniture overlaps a native sprite.")
   var volume:=[Vector3(x+0.01,y+0.01,z),Vector3(x+0.99,y+0.99,z+24)]
   for q in scene:
    if SW._overlap(volume,SW._bounds(q.vertices)):return C.fail("Furniture intersects existing scenery.")
 var candidate:Dictionary=doc;var patch:Dictionary={};var groups:Dictionary={}
 for pt:Vector2i in p.cells:
  var off:int=p.cells[pt].floor.offset
  if not groups.has(off):groups[off]=[]
  groups[off].append(pt);patch[pt]={"corners":[z+6,z+6,z+6,z+6],"solid":1,"restore":false}
 for off in groups:
  var pts:Array[Vector2i]=[];pts.assign(groups[off])
  var painted:=C.paint_borrowed_tiles(candidate,source,pts,donor,off)
  if not painted.ok:return painted
  candidate=painted.document
 var relief:=C.Blank.set_cell_relief_patch(candidate,source,patch,true)
 if not relief.ok:return relief
 candidate=relief.document
 var walls:Dictionary={}
 for row in candidate.get("wall_tiles",[]):walls[Vector3i(row.x,row.y,row.side)]=row
 var count:=0
 for pt:Vector2i in p.cells:
  for side in p.cells[pt].walls:
   var ref:Dictionary=p.cells[pt].walls[side]
   walls[Vector3i(pt.x,pt.y,side)]={"x":pt.x,"y":pt.y,"side":side,"area":ref.area,"offset":ref.offset,"source_sha256":ref.source_sha256};count+=1
 candidate.wall_tiles=walls.values()
 var closed:=_closures(p,z);candidate.composites.append_array(closed)
 for pr in p.props:
  var f:Dictionary=pr.fragment;var t:=CG._template(donor,{"name":"Furniture prop","fragment":f})
  var storage:Vector2i=pr.at+f.cell-f.anchor
  if not bounds.has_point(storage):return C.fail("Prop storage requires the prepared clearance.")
  candidate.composites.append({"x":pr.at.x,"y":pr.at.y,"template":t})
 C.normalize_schema(candidate)
 var final:=C.materialize(candidate,source)
 if not final.ok:return final
 if final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams:return C.fail("Furniture introduces missing walls or unsafe seams.")
 if preserve and not CG._preserve_paths(before,final,l,p.bounds):return C.fail("Furniture would divide an existing walking route.")
 return {"ok":true,"document":C.Blank.canonical(candidate),"plan":p,"style":style,"base":z,"solid_cells":p.cells.size(),"native_links":count,"reverse_faces":closed.size(),"props":p.props.size(),"seats":p.seats.size()}
