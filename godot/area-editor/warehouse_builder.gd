extends RefCounted
## Source-qualified timber warehouse with five roof courses, two-unit
## overlapping roof lips, a solid gable and optional lean-to. Source
## material roles only; the new footprint is generated from dimensions.
const C:=preload("res://area_codec.gd")
const S:=preload("res://ship_source.gd")
const R:=preload("res://scene_records.gd")
const A:=preload("res://asset_inventory.gd")
const D:=preload("res://composite_document.gd")
const W:=preload("res://ship_winch.gd")
const CB:=preload("res://ship_cabin_builder.gd")
const P:=preload("res://room_builder.gd")
const T:=preload("res://native_tiles.gd")
const PROFILE:=[[16,16,20,20],[22,22,24,24],[24,24,24,24],[24,24,22,22],[20,20,16,16],[16,16,12,12]]
static var cache:Dictionary={}

static func _ref(src:Dictionary,inventory:Dictionary,category:int,offset:int)->Dictionary:
 var k:=Vector2i(category,offset)
 if not inventory.has(k):return {}
 return D.ref(src,inventory[k],0,0)

static func learn(src:Dictionary)->Dictionary:
 if not src.get("ok",false):return C.fail("Select a source AREA containing a timber dock warehouse.")
 if cache.has(src.source_sha256):return cache[src.source_sha256]
 var learned:=S.learn(src)
 if not learned.ok:return C.fail("No source dock warehouse style here.")
 var bow:Vector3i=learned.styles[0].origin;var deck:=bow.z+12
 var inventory:Dictionary={}
 for art in A.build(src):inventory[Vector2i(art.category,art.offset)]=art
 # Search for the complete measured roof-section family and paired
 # optional extension near a verified native wharf.
 for y in range(bow.y+5,mini(bow.y+20,int(src.height)-7)):
  for x in range(maxi(2,bow.x+2),mini(bow.x+14,int(src.width)-5)):
   var rows:Array=[];var valid:=true
   for j in 6:
    var row:Array=[]
    for i in (2 if j==5 else 4):
     var p:=Vector2i(x+i,y+j);var c:=C.cell(src,p.x,p.y)
     if not c.ok or not c.tile or c.code not in [16,161] or c.corners!=PROFILE[j].map(func(v):return deck+v):valid=false;break
     var floor_ref:=_ref(src,inventory,1,int(src.tiles)+4*int(c.tile))
     if floor_ref.is_empty():valid=false;break
     var sides:Dictionary={}
     for side in [1,2]:
      var off:=R.wall_offset(src,p.x,p.y,side==2)
      if off<0:continue
      var ref:=_ref(src,inventory,2,off)
      if ref.is_empty():valid=false;break
      sides[side]=ref
     if not valid:break
     row.append({"floor":floor_ref,"walls":sides})
    if not valid:break
    rows.append(row)
   if not valid:continue
   var refs:=[rows[3][1].walls.get(1,{}),rows[4][2].walls.get(1,{}),rows[4][3].walls.get(1,{}),rows[5][0].walls.get(1,{}),rows[5][1].walls.get(1,{}),rows[5][1].walls.get(2,{})]
   for j in 5:refs.append(rows[j][3].walls.get(2,{}))
   if refs.any(func(r):return r.is_empty()):continue
   var result:={"ok":true,"at":Vector2i(x,y),"deck":deck,"rows":rows,"area":src.area,"source_sha256":src.source_sha256}
   cache[src.source_sha256]=result;return result
 return C.fail("No complete stepped timber warehouse and lean-to source witness.")

static func plan(at:Vector2i,width:int,extension:int,style:Dictionary)->Dictionary:
 if width<3 or width>8 or extension<0 or extension>=width:return C.fail("Choose width 3–8 and a lean-to narrower than the main warehouse.")
 var cells:Dictionary={}
 for y in 5:
  for x in width:
   var k:=0 if x==0 else 3 if x==width-1 else 1 if x<extension or y!=4 else 2
   var row:Dictionary=style.rows[y][k]
   var wall:Dictionary={}
   if x==width-1:wall[2]=style.rows[y][3].walls[2]
   if y==3:wall[1]=style.rows[3][k].walls[1]
   if y==4 and x>=extension:wall[1]=style.rows[4][3 if x==width-1 else 2].walls[1]
   cells[at+Vector2i(x,y)]={"rise":PROFILE[y],"floor":row.floor,"walls":wall,"row":y}
 for x in extension:
  var k:=0 if x==0 else 1;var row:Dictionary=style.rows[5][k]
  var wall:Dictionary={1:row.walls[1]}
  if x==extension-1:wall[2]=style.rows[5][1].walls[2]
  cells[at+Vector2i(x,5)]={"rise":PROFILE[5],"floor":row.floor,"walls":wall,"row":5}
 return {"ok":true,"cells":cells,"width":width,"extension":extension,"at":at}

static func _closures(p:Dictionary,z:int,style:Dictionary)->Array:
 var at:Vector2i=p.at;var out:Array=[];var eave:Dictionary=style.rows[4][2].walls[1]
 # North wall, west gable and extension side. These are authored reverse
 # walls, using native wood panels but not claiming native geometry.
 for x in p.width:
  var a:=Vector3(at.x+x,at.y,z+16);var b:=Vector3(at.x+x+1,at.y,z+16)
  out.append(CB._face(at+Vector2i(x,-1),z,eave,CB._wall(b,a,z,z),true,"New warehouse north eave wall"))
 for y in (6 if p.extension>0 else 5):
  var a:=Vector3(at.x,at.y+y,z+PROFILE[y][0]);var b:=Vector3(at.x,at.y+y+1,z+PROFILE[y][2])
  var ref:Dictionary=style.rows[y][3].walls[2] if y<5 else style.rows[5][1].walls[2]
  out.append(CB._face(at+Vector2i(-1,y),z,ref,CB._wall(a,b,z,z),true,"New timber west gable"))
 for x in p.width:
  # The low roof ends at +20, next course starts +22. Anchor the
  # two-unit reverse lip on the level +24 ridge, offset down four.
  var a:=Vector3(at.x+x,at.y+1,z+22);var b:=Vector3(at.x+x+1,at.y+1,z+22)
  var part:=CB._face(at+Vector2i(x,2),z+20,style.rows[3][1].walls[1],CB._wall(b,a,z+20,z+20),true,"New warehouse overlapping roof lip")
  part.template.elevation=-4;out.append(part)
 return out

static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,at:Vector2i,width:int,extension:int)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open an authored custom AREA200 draft.")
 var style:=learn(donor)
 if not style.ok:return style
 var p:=plan(at,width,extension,style)
 if not p.ok:return p
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var l:=C.Blank.layout(doc,source);l.bundle=before.bundle
 var base:=C.cell(l,at.x,at.y)
 if not base.ok or not base.tile:return C.fail("Select clear level painted wharf or ground.")
 var z:int=base.corners[0]
 if z+24>127:return C.fail("Warehouse exceeds native signed height range.")
 if P._protected(doc,p.cells):return C.fail("Warehouse overlaps protected map content.")
 var ring:Dictionary={}
 for pt:Vector2i in p.cells:
  if pt.x<2 or pt.y<2 or pt.x>=l.width-2 or pt.y>=l.height-2:return C.fail("Keep the footprint and perimeter inside the map.")
  var c:=C.cell(l,pt.x,pt.y)
  if not c.ok or not c.tile or c.code!=0 or c.corners!=[z,z,z,z]:return C.fail("Warehouse needs a clear level walkable footprint.")
  for delta:Vector2i in [Vector2i.LEFT,Vector2i.RIGHT,Vector2i.UP,Vector2i.DOWN]:
   if not p.cells.has(pt+delta):ring[pt+delta]=true
 for pt:Vector2i in ring:
  var c:=C.cell(l,pt.x,pt.y)
  if not c.ok or not c.tile or c.code!=0 or c.corners!=[z,z,z,z]:return C.fail("Keep one open level cell around the warehouse.")
 var scene:Array=[]
 for r in R.scan(l).records:scene.append_array(R.quads(l,r))
 for pt:Vector2i in p.cells:
  var volume:=[Vector3(pt.x,pt.y,z),Vector3(pt.x+1,pt.y+1,z+24)]
  for q in scene:
   if W._overlap(volume,W._bounds(q.vertices)):return C.fail("Warehouse intersects an existing scene face.")
 var patches:Dictionary={};var groups:Dictionary={};var candidate:Dictionary=doc
 for pt:Vector2i in p.cells:
  var cell:Dictionary=p.cells[pt];var off:int=cell.floor.offset
  if not groups.has(off):groups[off]=[]
  groups[off].append(pt);patches[pt]={"corners":cell.rise.map(func(v):return z+int(v)),"solid":1,"restore":false}
 for off in groups:
  var points:Array[Vector2i]=[];points.assign(groups[off])
  var painted:=C.paint_borrowed_tiles(candidate,source,points,donor,off)
  if not painted.ok:return painted
  candidate=painted.document
 var relief:=C.Blank.set_cell_relief_patch(candidate,source,patches,true)
 if not relief.ok:return relief
 candidate=relief.document
 var mid:=C.materialize(candidate,source)
 if not mid.ok:return mid
 var walls:Dictionary={}
 for row in candidate.get("wall_tiles",[]):walls[Vector3i(row.x,row.y,row.side)]=row
 var links:=0
 for pt:Vector2i in p.cells:
  for side in [1,2]:
   if not R.edge(mid.bundle,l.width,l.height,pt.x,pt.y,side==2):continue
   var ref:Dictionary=p.cells[pt].walls.get(side,{})
   if ref.is_empty():return C.fail("Unqualified warehouse wall at "+str(pt)+" side "+str(side))
   walls[Vector3i(pt.x,pt.y,side)]={"x":pt.x,"y":pt.y,"side":side,"area":ref.area,"offset":ref.offset,"source_sha256":ref.source_sha256};links+=1
 candidate.wall_tiles=walls.values()
 var reverse:=_closures(p,z,style)
 candidate.composites.append_array(reverse);C.normalize_schema(candidate)
 var final:=C.materialize(candidate,source)
 if not final.ok:return final
 if final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams:return C.fail("Warehouse introduces missing walls or unsafe terrain seams.")
 return {"ok":true,"document":C.Blank.canonical(candidate),"plan":p,"style":style,"deck":z,"native_links":links,"reverse_faces":reverse.size(),"solid_cells":p.cells.size(),"perimeter":ring}
