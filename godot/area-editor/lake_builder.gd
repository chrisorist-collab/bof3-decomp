extends RefCounted
## Independent polygonal lake, optional island and open dry causeway.
const C:=preload("res://area_codec.gd")
const W:=preload("res://water_builder.gd")
const ADJ:=[Vector2i.RIGHT,Vector2i.LEFT,Vector2i.UP,Vector2i.DOWN]

static func _orientation(a:Vector2i,b:Vector2i,c:Vector2i)->int:
 return (b.x-a.x)*(c.y-a.y)-(b.y-a.y)*(c.x-a.x)

static func _on_segment(a:Vector2i,b:Vector2i,c:Vector2i)->bool:
 return _orientation(a,b,c)==0 and c.x>=mini(a.x,b.x) and c.x<=maxi(a.x,b.x) and c.y>=mini(a.y,b.y) and c.y<=maxi(a.y,b.y)

static func _intersect(a:Vector2i,b:Vector2i,c:Vector2i,d:Vector2i)->bool:
 var o1:=_orientation(a,b,c);var o2:=_orientation(a,b,d);var o3:=_orientation(c,d,a);var o4:=_orientation(c,d,b)
 return (o1*o2<0 and o3*o4<0) or _on_segment(a,b,c) or _on_segment(a,b,d) or _on_segment(c,d,a) or _on_segment(c,d,b)

static func _polygon(points:Array[Vector2i],size:Vector2i)->Dictionary:
 if points.size()<3 or points.size()>65:return C.fail("Use 3-65 distinct polygon corners.")
 var used:Dictionary={};var poly:=PackedVector2Array();var area:=0
 for i in points.size():
  var a:=points[i];var b:=points[(i+1)%points.size()]
  if used.has(a) or a.x<2 or a.y<2 or a.x>size.x-2 or a.y>size.y-2:return C.fail("Keep distinct polygon corners inside the bank border.")
  used[a]=true;poly.append(Vector2(a));area+=a.x*b.y-a.y*b.x
  for j in range(i+2,points.size()):
   if i==0 and j==points.size()-1:continue
   if _intersect(a,b,points[j],points[(j+1)%points.size()]):return C.fail("Polygon edges must not cross or touch.")
 if area==0:return C.fail("Polygon has no enclosed area.")
 var cells:Dictionary={}
 for y in range(1,size.y-1):
  for x in range(1,size.x-1):
   var p:=Vector2i(x,y)
   if Geometry2D.is_point_in_polygon(Vector2(p)+Vector2(.5,.5),poly):cells[p]=true
 if cells.is_empty():return C.fail("Polygon does not enclose terrain cells.")
 return {"ok":true,"cells":cells}

static func _reach(cells:Dictionary,start:Vector2i)->Dictionary:
 var seen:Dictionary={};var todo:Array[Vector2i]=[start]
 while not todo.is_empty():
  var p:Vector2i=todo.pop_back()
  if seen.has(p) or not cells.has(p):continue
  seen[p]=true
  for d:Vector2i in ADJ:
   if cells.has(p+d) and not seen.has(p+d):todo.append(p+d)
 return seen

static func footprint(size:Vector2i,outer:Array[Vector2i],island:Array[Vector2i],causeway:Array[Vector2i],half_width:int)->Dictionary:
 var shape:=_polygon(outer,size)
 if not shape.ok:return shape
 var wet:Dictionary=shape.cells.duplicate();var land:Dictionary={};var island_cells:Dictionary={};var corridor:Dictionary={}
 if not island.is_empty():
  var inner:=_polygon(island,size)
  if not inner.ok:return inner
  for p:Vector2i in inner.cells:
   for y in range(-1,2):
    for x in range(-1,2):
     if not wet.has(p+Vector2i(x,y)):return C.fail("Island must be surrounded by the lake before adding a causeway.")
  island_cells=inner.cells
  for p in island_cells:wet.erase(p);land[p]=true
 if not causeway.is_empty():
  if island_cells.is_empty() or causeway.size()!=2 or half_width<1 or half_width>3:return C.fail("Causeway requires an island, two anchors, and width 3, 5 or 7.")
  var a:=causeway[0];var b:=causeway[1];var delta:=b-a
  if shape.cells.has(a) or not island_cells.has(b) or (delta.x!=0 and delta.y!=0) or delta==Vector2i.ZERO:return C.fail("Draw a straight cardinal causeway from outside the lake to the island.")
  var dir:=Vector2i(signi(delta.x),signi(delta.y));var side:=Vector2i(dir.y,dir.x)
  for step in range(absi(delta.x)+absi(delta.y)+1):
   for offset in range(-half_width,half_width+1):
    var p:=a+dir*step+side*offset
    if p.x<1 or p.y<1 or p.x>=size.x-1 or p.y>=size.y-1:return C.fail("Causeway leaves the painted map border.")
    corridor[p]=true
    if wet.has(p):wet.erase(p);land[p]=true
 if wet.is_empty() or wet.size()>256:return C.fail("Build 1-256 water cells per lake stroke.")
 if _reach(wet,wet.keys()[0]).size()!=wet.size():return C.fail("Lake must remain one connected water body.")
 var bank:Dictionary={}
 for p:Vector2i in wet:
  for y in range(-1,2):
   for x in range(-1,2):
    var q:=p+Vector2i(x,y)
    if not wet.has(q):bank[q]=true
 var core:Dictionary={};var island_core:Dictionary={}
 for p in land:
  if not bank.has(p):core[p]=true
 for p in island_cells:
  if core.has(p):island_core[p]=true
 if not island_cells.is_empty() and island_core.is_empty():return C.fail("Island has no dry core after shoreline grading.")
 if not island_core.is_empty() and _reach(island_core,island_core.keys()[0]).size()!=island_core.size():return C.fail("Island dry core is disconnected.")
 if not causeway.is_empty():
  var open:Dictionary=core.duplicate()
  for p in corridor:
   if not bank.has(p) and not wet.has(p):open[p]=true
  var reached:=_reach(open,causeway[0])
  if not reached.has(causeway[1]) or not island_core.keys().all(func(p):return reached.has(p)):return C.fail("Causeway has no continuous dry lane; widen it or move its anchors.")
 return {"ok":true,"wet":wet,"bank":bank,"core":core,"island_core":island_core,"corridor":corridor,"causeway":causeway}

static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,family:int,outer:Array[Vector2i],island:Array[Vector2i],causeway:Array[Vector2i],half_width:int)->Dictionary:
 var layout:=C.Blank.layout(doc,source)
 var plan:=footprint(Vector2i(layout.width,layout.height),outer,island,causeway,half_width)
 if not plan.ok:return plan
 var result:=W.apply_route(doc,source,donor,family,plan,plan.wet.keys()[0])
 if not result.ok:return result
 if result.bank_missing>0:return C.fail("Native shoreline material is missing for this outline.")
 var mat:=C.materialize(result.document,source)
 if not mat.ok:return mat
 var final:=C.Blank.layout(result.document,source);final.bundle=mat.bundle
 var dry:Dictionary=plan.core.duplicate()
 for p in plan.corridor:
  if not plan.bank.has(p) and not plan.wet.has(p):dry[p]=true
 for p:Vector2i in dry:
  var cell:=C.cell(final,p.x,p.y)
  if not cell.ok or cell.tile==0 or cell.code!=0 or cell.corners!=[result.water_level+result.style.bank_rise,result.water_level+result.style.bank_rise,result.water_level+result.style.bank_rise,result.water_level+result.style.bank_rise]:return C.fail("Island/route requires level walkable painted ground.")
 result.plan=plan
 return result
