extends RefCounted
## Vessel rails and dock material roles derived from independently verified
## native terrain and procedural scene records, never imported map layouts.
const C:=preload("res://area_codec.gd")
const S:=preload("res://ship_source.gd")
const R:=preload("res://scene_records.gd")
const A:=preload("res://asset_inventory.gd")
const D:=preload("res://composite_document.gd")
const F:=preload("res://fence_builder.gd")
const B:=preload("res://ship_builder.gd")
const W:=preload("res://ship_winch.gd")
const CN:=preload("res://composite_native.gd")
const M:=preload("res://native_mesh.gd")
static var cache:Dictionary={}

static func learn(src:Dictionary)->Dictionary:
 if not src.get("ok",false):return C.fail("Select a source vessel AREA.")
 if cache.has(src.source_sha256):return cache[src.source_sha256]
 var v:=S.learn(src)
 if not v.ok:return v
 var o:Vector3i=v.styles[0].origin;var witness:Dictionary={};var refs:Array=[]
 for r in R.scan(src).records:
  if r.op!=64 or int(r.x)<o.x+5 or int(r.x)>o.x+19 or int(r.y)-o.y not in [-3,2]:continue
  var q:=R.quads(src,r)
  if q.size()!=1:continue
  var x:int=r.x;var y:int=r.y;var z:=o.z+12
  if q[0].vertices!=[Vector3(x,y,z+8),Vector3(x+1,y,z+8),Vector3(x,y,z),Vector3(x+1,y,z)]:continue
  var ref:=A.source_side(src,r.offset)
  if ref.is_empty():continue
  if refs.is_empty():witness=q[0];witness.record=r.offset
  elif ref.word!=refs[0].word:continue
  refs.append(ref)
 if refs.size()<12:return C.fail("No repeated source deck railing witness.")
 var out:={"ok":true,"rail":refs[0],"rail_observations":refs.size(),"rail_witness":witness,"origin":o,"dock":{}}
 var art:Dictionary={}
 for row in A.build(src):art[Vector2i(row.category,row.offset)]=row
 var floors:Array=[];var threshold:Array=[];var valid:=true
 for j in 2:
  for x in [5,6]:
   var p:=Vector2i(o.x+x,o.y+2+j);var c:=C.cell(src,p.x,p.y)
   if not c.ok or not c.tile or c.corners!=[o.z+12,o.z+12,o.z+12,o.z+12]:valid=false;break
   var off:int=src.tiles+4*c.tile
   if not art.has(Vector2i(1,off)):valid=false;break
   var ref:=D.ref(src,art[Vector2i(1,off)],0,0)
   if j==0:threshold.append(ref)
   else:floors.append(ref)
  if not valid:break
 if valid:
  var e:=R.wall_offset(src,o.x+6,o.y+3,true)
  var t:=R.wall_offset(src,o.x+6,o.y+2,true)
  var south:Dictionary={};var south_pos:=Vector2i.ZERO
  # Select an original flat wharf terminal with wood fascia and exact
  # twelve-unit positive south height, away from the ship deck.
  for y in range(o.y+5,mini(o.y+25,int(src.height)-1)):
   for x in range(maxi(1,o.x),mini(o.x+25,int(src.width)-1)):
    var c:=C.cell(src,x,y)
    if not c.ok or not c.tile or c.code!=0 or c.corners!=[o.z+12,o.z+12,o.z+12,o.z+12]:continue
    var off:=R.wall_offset(src,x,y,false)
    if not art.has(Vector2i(2,off)):continue
    if R.corner(src.bundle,src.width,src.height,x,y+1,0)!=o.z or R.corner(src.bundle,src.width,src.height,x,y+1,1)!=o.z:continue
    if src.bundle.decode_u32(off)!=25166096:continue
    south=D.ref(src,art[Vector2i(2,off)],0,0);south_pos=Vector2i(x,y);break
   if not south.is_empty():break
  if art.has(Vector2i(2,e)) and art.has(Vector2i(2,t)) and not south.is_empty():
   out.dock={"threshold":threshold,"floor":floors,"east":D.ref(src,art[Vector2i(2,e)],0,0),"threshold_east":D.ref(src,art[Vector2i(2,t)],0,0),"south":south,"south_witness":south_pos,"deck":o.z+12}
 cache[src.source_sha256]=out
 return out

static func rail_edges(bow:Vector2i,length:int)->Array[Vector3i]:
 var r:Array[Vector3i]=[]
 if length<4 or length>24:return r
 for x in range(7,length+4):
  for y in [-3,2]:r.append(Vector3i(bow.x+x,bow.y+y,0))
 return r

static func rails(doc:Dictionary,source:Dictionary,donor:Dictionary,bow:Vector2i,length:int)->Dictionary:
 if doc.get("target_area",-1)!=200:return C.fail("Open an authored AREA200.")
 var sty:=learn(donor)
 if not sty.ok:return sty
 var edges:=rail_edges(bow,length)
 if edges.is_empty():return C.fail("Choose a valid main deck length.")
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var l:=C.Blank.layout(doc,source);l.bundle=before.bundle
 var old:=F._existing(l);var candidate:=doc.duplicate(true)
 var base:=C.cell(l,bow.x+5,bow.y)
 if not base.ok or base.code!=0:return C.fail("Select the bow of a completed vessel.")
 var deck:int=base.corners[0]
 for edge in edges:
  if old.has(edge):return C.fail("A selected native deck rail already exists.")
  var high_y:=edge.y if edge.y==bow.y-3 else edge.y-1
  var low_y:=edge.y-1 if edge.y==bow.y-3 else edge.y
  var high:=C.cell(l,edge.x,high_y);var low:=C.cell(l,edge.x,low_y)
  if edge.x<1 or edge.x>=l.width-1 or low_y<1 or low_y>=l.height-1 or not high.ok or not low.ok or not high.tile or not low.tile or high.corners!=[deck,deck,deck,deck] or low.corners!=[deck-12,deck-12,deck-12,deck-12]:return C.fail("Rail span needs the unbroken raised vessel lip and low sea.")
  var bounds:=[Vector3(edge.x,edge.y-0.02,deck),Vector3(edge.x+1,edge.y+0.02,deck+8)]
  for row in R.scan(l).records:
   for q in R.quads(l,row):
    if W._overlap(bounds,W._bounds(q.vertices)):return C.fail("Rail intersects an existing scene face.")
  candidate.composites.append({"x":edge.x,"y":edge.y,"template":F._template(donor,sty.rail)})
 var checked:=C.materialize(candidate,source)
 if not checked.ok:return checked
 l.bundle=checked.bundle;var existing:=F._existing(l)
 for edge in edges:
  if not existing.has(edge):return C.fail("Native rail geometry did not compile at the intended edge.")
 if checked.wall_missing!=before.wall_missing or checked.relief_unsafe_seams!=before.relief_unsafe_seams:return C.fail("Rail placement changed terrain validation.")
 return {"ok":true,"document":C.Blank.canonical(candidate),"edges":edges,"style":sty}

static func dock_plan(bow:Vector2i,length:int,width:int,depth:int)->Dictionary:
 if length<2 or length>8 or width<4 or width>16 or depth<2 or depth>12:return C.fail("Choose gangway 2–8, wharf width 4–16, depth 2–12.")
 var p:=bow+Vector2i(5,2);var out:Dictionary={}
 for y in length:
  for x in 2:out[p+Vector2i(x,y)]="threshold" if y==0 else "gangway"
 var start:=p+Vector2i(-int((width-2)/2),length)
 for y in depth:
  for x in width:out[start+Vector2i(x,y)]="wharf"
 return {"ok":true,"cells":out,"entry":[p-Vector2i.DOWN,p+Vector2i(1,-1)],"p":p,"wharf":start,"length":length,"width":width,"depth":depth}

static func dock(doc:Dictionary,source:Dictionary,donor:Dictionary,bow:Vector2i,length:int,width:int,depth:int)->Dictionary:
 if doc.get("target_area",-1)!=200:return C.fail("Open an authored AREA200.")
 var sty:=learn(donor)
 if not sty.ok:return sty
 if sty.dock.is_empty():return C.fail("Select a verified boarding dock source (AREA101 or AREA130).")
 var p:=dock_plan(bow,length,width,depth)
 if not p.ok:return p
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var l:=C.Blank.layout(doc,source);l.bundle=before.bundle
 var base:=C.cell(l,bow.x+5,bow.y)
 if not base.ok or base.code!=0:return C.fail("Select bow of completed vessel with clear foredeck.")
 var deck:int=base.corners[0];var sea:=deck-12;var all:Dictionary=p.cells.duplicate()
 for pt:Vector2i in p.entry:
  var c:=C.cell(l,pt.x,pt.y);var approach:=C.cell(l,pt.x,pt.y-1)
  if not c.ok or not approach.ok or c.code!=16 or approach.code!=0 or c.corners!=[deck,deck,deck,deck] or approach.corners!=[deck,deck,deck,deck]:return C.fail("Gangway needs two clear solid deck lip cells beside the open foredeck.")
  all[pt]="opening"
 var old:=F._existing(l)
 for pt:Vector2i in p.entry:
  if old.has(Vector3i(pt.x,pt.y+1,0)):return C.fail("A rail blocks the proposed boarding opening.")
 for pt:Vector2i in p.cells:
  var c:=C.cell(l,pt.x,pt.y)
  if pt.x<2 or pt.y<2 or pt.x>=l.width-2 or pt.y>=l.height-2 or not c.ok or not c.tile or c.code!=16 or c.corners!=[sea,sea,sea,sea]:return C.fail("Gangway and wharf need clear blocked level sea.")
 for row in doc.get("new_exits",[])+doc.get("source_walk_cells",[])+doc.get("interactions",[])+doc.get("source_effect_refs",[]):
  if all.has(Vector2i(row.x,row.y)):return C.fail("Dock overlaps protected navigation or scene effects.")
 for row in doc.get("source_actor_refs",[])+doc.get("inbound_links",[])+([doc.spawn] if not doc.get("spawn",{}).is_empty() else []):
  var pt:=Vector2i(int(row.x2)/2,int(row.y2)/2)
  if all.has(pt) or all.has(pt+Vector2i.RIGHT):return C.fail("Dock overlaps protected actor or spawn.")
 for row in doc.get("source_width_regions",[]):
  for pt in all:
   if Rect2i(row.dx,row.dy,row.w,row.h).has_point(pt):return C.fail("Dock overlaps retained traversal.")
 for placement in doc.get("composites",[]):
  if placement.template.has("authored_mesh") or placement.template.has("native_mesh"):continue
  for pt:Vector2i in CN.authored_cells(placement.template):
   if all.has(Vector2i(placement.x,placement.y)+M.rotate_xy(pt,int(placement.template.facing))):return C.fail("Dock overlaps a placed object.")
 var shape:Dictionary=sty.dock;var patch:Dictionary={};var groups:Dictionary={};var result:Dictionary=doc
 for pt:Vector2i in all:
  patch[pt]={"corners":[deck,deck,deck,deck],"solid":0,"restore":false}
  if p.entry.has(pt):continue
  var bounds:=[Vector3(pt.x,pt.y,sea),Vector3(pt.x+1,pt.y+1,deck)]
  for r in R.scan(l).records:
   for q in R.quads(l,r):
    if W._overlap(bounds,W._bounds(q.vertices)):return C.fail("Dock intersects existing scene geometry.")
  var relative:Vector2i=pt-p.p
  var ref:Dictionary=shape.threshold[relative.x] if p.cells[pt]=="threshold" else shape.floor[posmod(relative.x+relative.y-1,2)]
  var off:int=ref.offset
  if not groups.has(off):groups[off]=[]
  groups[off].append(pt)
 for off in groups:
  var points:Array[Vector2i]=[];points.assign(groups[off])
  var paint:=C.paint_borrowed_tiles(result,source,points,donor,off)
  if not paint.ok:return paint
  result=paint.document
 var relief:=C.Blank.set_cell_relief_patch(result,source,patch,true)
 if not relief.ok:return relief
 result=relief.document
 var m:=C.materialize(result,source)
 if not m.ok:return m
 var walls:Dictionary={}
 for row in result.get("wall_tiles",[]):walls[Vector3i(row.x,row.y,row.side)]=row
 var reverse:Array=[];var links:=0
 for pt:Vector2i in p.cells:
  for side in [1,2]:
   if not R.edge(m.bundle,l.width,l.height,pt.x,pt.y,side==2):continue
   var ref:Dictionary=shape.south if side==1 else shape.threshold_east if p.cells[pt]=="threshold" else shape.east
   walls[Vector3i(pt.x,pt.y,side)]={"x":pt.x,"y":pt.y,"side":side,"area":ref.area,"offset":ref.offset,"source_sha256":ref.source_sha256}
   links+=1
  for delta in [Vector2i.LEFT,Vector2i.UP]:
   var n:Vector2i=pt+delta
   if all.has(n):continue
   var c:=C.cell(l,n.x,n.y)
   if not c.ok or not c.tile or c.corners!=[sea,sea,sea,sea] or c.code!=16:return C.fail("Dock reverse edge needs clear low sea.")
   var a:=Vector3(pt.x,pt.y,12);var b:=Vector3(pt.x+int(delta.y!=0),pt.y+int(delta.x!=0),12)
   var v:=B._wall(b,a) if delta.y else B._wall(a,b)
   reverse.append(B._placement(n,[{"ref":shape.south if delta.y else shape.east,"vertices":v}],"Independent wharf reverse fascia"))
 result.wall_tiles=walls.values()
 result.composites.append_array(reverse);C.normalize_schema(result)
 var final:=C.materialize(result,source)
 if not final.ok:return final
 if final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams:return C.fail("Dock introduces missing wall or unsafe walking seam.")
 # Validate a continuous legal native half-cell route along the two-cell
 # boarding centerline, through the wharf interior to its final row.
 for y in range(-2,length+depth):
  var pt:Vector2i=p.p+Vector2i(0,y)
  if not C.Blank.reach_zero(final.width_table,l.width,l.height,pt.x*2+1,pt.y*2+int(y<length+depth-1)):return C.fail("Dock route is not wide enough for native field traversal.")
 return {"ok":true,"document":C.Blank.canonical(result),"plan":p,"style":sty,"deck":deck,"walls":links,"reverse_faces":reverse.size()}
