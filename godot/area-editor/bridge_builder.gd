extends RefCounted
## Independent bridge engineering from repeated original deck/rail/underlay art.
## The source is searched for a style, never copied as a map footprint.
const C:=preload("res://area_codec.gd")
const R:=preload("res://scene_records.gd")
const A:=preload("res://asset_inventory.gd")
const D:=preload("res://composite_document.gd")
const M:=preload("res://native_mesh.gd")
const CN:=preload("res://composite_native.gd")

static func learn(donor:Dictionary)->Dictionary:
 if not donor.get("ok",false):return C.fail("Select an original AREA containing a native bridge.")
 var scan:=R.scan(donor);var rail:Dictionary={};var water:Dictionary={};var words:Dictionary={}
 for ref in A.build(donor):
  if ref.category==3:words[int(ref.word)]=int(ref.offset)
 for r in scan.records:
  if r.op in [63,64,65,66] and r.end-r.offset==4:
   rail[Vector3i(r.x,r.y,(r.op-63)>>1)]=r
  elif r.op==0:
   for q in R.quads(donor,r):
    var v:Array=q.vertices
    if v.size()!=4 or not v.all(func(p):return is_equal_approx(p.z,v[0].z)) or not words.has(int(q.word)):continue
    var lo:=Vector2(INF,INF);var hi:=Vector2(-INF,-INF)
    for pt:Vector3 in v:lo=lo.min(Vector2(pt.x,pt.y));hi=hi.max(Vector2(pt.x,pt.y))
    if hi-lo!=Vector2.ONE or lo!=lo.floor() or v[0].z!=floorf(v[0].z):continue
    water[Vector3i(int(lo.x),int(lo.y),int(v[0].z))]=words[int(q.word)]
 var groups:Dictionary={}
 for key:Vector3i in rail:
  var cross:=Vector2i.RIGHT if key.z==1 else Vector2i.DOWN
  var forward:=Vector2i.DOWN if key.z==1 else Vector2i.RIGHT
  var p:=Vector2i(key.x,key.y)
  for width in range(3,9):
   var right:=p+cross*width
   var rk:=Vector3i(right.x,right.y,key.z)
   if not rail.has(rk):continue
   var lo_a:=C.cell(donor,p.x-cross.x,p.y-cross.y);var lo_b:=C.cell(donor,right.x,right.y);var hi:=C.cell(donor,p.x,p.y)
   if not lo_a.ok or not lo_b.ok or not hi.ok or not lo_a.tile or not lo_b.tile:continue
   var base:int=lo_a.corners[0];var deck:int=hi.corners[0]
   if deck<=base or deck-base>128 or lo_a.corners!=[base,base,base,base] or lo_b.corners!=lo_a.corners:continue
   var floors:Array[int]=[];var underneath:Array[int]=[];var valid:=true
   for col in width:
    var at:=p+cross*col;var c:=C.cell(donor,at.x,at.y)
    if not c.ok or not c.tile or c.corners!=[deck,deck,deck,deck] or not water.has(Vector3i(at.x,at.y,base)) or (col>0 and col<width-1 and c.code!=0):
     valid=false;break
    floors.append(int(donor.tiles)+4*int(c.tile));underneath.append(water[Vector3i(at.x,at.y,base)])
   if not valid:continue
   var e:=p+cross*(width-1);var wall:=R.wall_offset(donor,e.x,e.y,key.z==1)
   if wall<0:continue
   var left_ref:=A.source_side(donor,int(rail[key].offset));var right_ref:=A.source_side(donor,int(rail[rk].offset))
   if left_ref.is_empty() or right_ref.is_empty():continue
   var signature:=str([key.z,width,deck-base,floors,wall,rail[key].op,rail[rk].op])
   if not groups.has(signature):groups[signature]={"cross":cross,"forward":forward,"width":width,"rise":deck-base,"floors":floors,"underlay":[],"wall":wall,"side":2 if key.z==1 else 1,"left_rail":left_ref,"right_rail":right_ref,"observations":0,"source_row":p,"source_deck":deck,"source_water":base}
   var group:Dictionary=groups[signature];group.observations+=1
   if not group.underlay.has(underneath):group.underlay.append(underneath)
 var best:Dictionary={}
 for group:Dictionary in groups.values():
  if group.observations>=2 and (best.is_empty() or group.observations>best.observations):best=group
 if best.is_empty():return C.fail("No repeated flat raised deck with paired rails and source water underlay found in this AREA.")
 best.ok=true;best.area=donor.area;best.source_sha256=donor.source_sha256
 return best

static func _rail_template(donor:Dictionary,ref:Dictionary)->Dictionary:
 var t:=D.new_document();t.name="Native terrain-following bridge rail";t.width=1;t.height=1;t.anchor_x=0;t.anchor_y=0;t.native_side=int(ref.offset);t.pieces=[D.ref(donor,ref,0,0)]
 return t

static func _underlay_template(donor:Dictionary,style:Dictionary,length:int)->Dictionary:
 var t:=D.new_document();t.name="Independent bridge water underlay";t.width=16;t.height=8;t.anchor_x=0;t.anchor_y=0;t.elevation=-int(style.rise)
 var cross:Vector2i=style.cross;var forward:Vector2i=style.forward
 t.collision_width=style.width if cross.x else length;t.collision_height=length if cross.x else style.width
 t.authored_mesh=[];var n:=0
 for row in length:
  for col in int(style.width):
   var p:=cross*col+forward*row
   var pattern:Array=style.underlay[row%style.underlay.size()]
   var art:int=pattern[col%pattern.size()]
   t.pieces.append(D.ref(donor,{"offset":art,"category":3},n%16,n/16));n+=1
   var x:=p.x*64;var y:=p.y*64
   t.authored_mesh.append([[x,y,0],[x+64,y,0],[x,y+64,0],[x+64,y+64,0]])
 return t

static func footprint(anchor:Vector2i,style:Dictionary,length:int)->Array[Vector2i]:
 var out:Array[Vector2i]=[]
 if not style.get("ok",false):return out
 for row in length:
  for col in int(style.width):out.append(anchor+style.forward*row+style.cross*col)
 return out

static func apply(doc:Dictionary,source:Dictionary,anchor:Vector2i,donor:Dictionary,length:int,dock_depth:int=0,dock_margin:int=0)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Bridge construction requires a custom AREA200.")
 var style:=learn(donor)
 if not style.ok:return style
 if length<2 or length>mini(24,128/int(style.width)):return C.fail("Choose a bridge length from 2 to "+str(mini(24,128/int(style.width)))+" cells.")
 if dock_depth<0 or dock_depth>8 or dock_margin<0 or dock_margin>4 or (int(style.width)+2*dock_margin)*dock_depth>128:return C.fail("Dock underlay bounds exceed the native preview footprint.")
 var dims:=C.Blank.dimensions(doc,source);var before:=C.materialize(doc,source)
 if not before.ok:return before
 var layout:=C.Blank.layout(doc,source);layout.bundle=before.bundle
 var initial:=C.cell(layout,anchor.x,anchor.y)
 if not initial.ok:return initial
 var base:int=initial.corners[0];var deck:=base+int(style.rise)
 if deck>127:return C.fail("Bridge deck height exceeds native signed height range.")
 var cross:Vector2i=style.cross;var forward:Vector2i=style.forward
 var positions:=footprint(anchor,style,length);var reserved:Dictionary={}
 for p in positions:reserved[p]=true
 for row in doc.get("new_exits",[]):
  if reserved.has(Vector2i(row.x,row.y)):return C.fail("Bridge cannot replace an authored exit.")
 for row in doc.get("source_walk_cells",[]):
  if reserved.has(Vector2i(row.x,row.y)):return C.fail("Bridge cannot replace source traversal data.")
 for row in doc.get("interactions",[]):
  if reserved.has(Vector2i(row.x,row.y)):return C.fail("Bridge cannot replace a sign.")
 for placed in doc.get("composites",[]):
  for p:Vector2i in CN.authored_cells(placed.template):
   if reserved.has(Vector2i(placed.x,placed.y)+M.rotate_xy(p,int(placed.template.facing))):return C.fail("Bridge overlaps an existing authored object.")
 for p in positions:
  var c:=C.cell(layout,p.x,p.y)
  if p.x<1 or p.y<1 or p.x>=dims.x-1 or p.y>=dims.y-1 or not c.ok or not c.tile or c.code!=16 or c.corners!=[base,base,base,base]:return C.fail("Bridge span must cover level, painted blocked water.")
 # The open center meets both existing level landings; no special codes are copied.
 for row in [-1,length]:
  for col in int(style.width):
   var p:Vector2i=anchor+forward*row+cross*int(col);var c:=C.cell(layout,p.x,p.y)
   if not c.ok or not c.tile or c.corners!=[deck,deck,deck,deck] or (col>0 and col<style.width-1 and c.code!=0):return C.fail("Prepare level landings at height "+str(deck)+" at both bridge ends, with open center lanes.")
 for row in length:
  for col in [-1,style.width]:
   var p:Vector2i=anchor+forward*row+cross*int(col);var c:=C.cell(layout,p.x,p.y)
   if not c.ok or not c.tile or c.corners!=[base,base,base,base] or c.code!=16 or p.x<1 or p.y<1 or p.x>=dims.x-1 or p.y>=dims.y-1:return C.fail("Keep one level blocked water cell on each side for the rail/water structure.")
 var candidate:=doc.duplicate(true)
 for col in int(style.width):
  var cells:Array[Vector2i]=[]
  for row in length:cells.append(anchor+forward*row+cross*col)
  var painted:=C.paint_borrowed_tiles(candidate,source,cells,donor,int(style.floors[col]))
  if not painted.ok:return painted
  candidate=painted.document
 var patch:Dictionary={}
 for row in length:
  for col in int(style.width):patch[anchor+forward*row+cross*col]={"corners":[deck,deck,deck,deck],"solid":int(col==0 or col==style.width-1),"restore":false}
 var relief:=C.Blank.set_cell_relief_patch(candidate,source,patch,true)
 if not relief.ok:return relief
 candidate=relief.document
 var old_refs:Dictionary={}
 for ref in candidate.get("wall_tiles",[]):old_refs[Vector3i(ref.x,ref.y,ref.side)]=ref
 for row in length:
  var p:Vector2i=anchor+forward*row+cross*(int(style.width)-1)
  old_refs[Vector3i(p.x,p.y,int(style.side))]={"x":p.x,"y":p.y,"side":style.side,"area":donor.area,"offset":style.wall,"source_sha256":donor.source_sha256}
 candidate.wall_tiles=old_refs.values()
 candidate.composites.append({"x":anchor.x,"y":anchor.y,"template":_underlay_template(donor,style,length)})
 var underlay_count:=positions.size()
 if dock_depth>0:
  var dock_style:=style.duplicate(true);dock_style.width=int(style.width)+2*dock_margin
  for row in [-dock_depth,length]:
   var at:Vector2i=anchor+forward*int(row)-cross*dock_margin
   for p in footprint(at,dock_style,dock_depth):
    var c:=C.cell(layout,p.x,p.y)
    if not c.ok or not c.tile or c.corners!=[deck,deck,deck,deck]:return C.fail("Dock underlay requires a matching flat elevated landing rectangle.")
   var dock:=_underlay_template(donor,dock_style,dock_depth);dock.name="Independent dock water underlay"
   candidate.composites.append({"x":at.x,"y":at.y,"template":dock});underlay_count+=dock_depth*int(dock_style.width)
 for row in length:
  var p:=anchor+forward*row
  candidate.composites.append({"x":p.x,"y":p.y,"template":_rail_template(donor,style.left_rail)})
  p+=cross*style.width
  candidate.composites.append({"x":p.x,"y":p.y,"template":_rail_template(donor,style.right_rail)})
 var final:=C.materialize(candidate,source)
 if not final.ok:return final
 if final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams:return C.fail("Bridge would introduce a missing or unsafe terrain edge.")
 return {"ok":true,"document":C.Blank.canonical(candidate),"style":style,"deck":deck,"cells":positions.size(),"rails":length*2,"underlay":underlay_count,"edges":length}
