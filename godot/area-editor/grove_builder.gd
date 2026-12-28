extends RefCounted
## Seeded placement only on flat selected native lawn; preserve navigation,
## nearby authored objects, storage cells, and the entire terrain corner field.
const C:=preload("res://area_codec.gd")
const S:=preload("res://grove_source.gd")
const P:=preload("res://room_builder.gd")
const D:=preload("res://composite_document.gd")
static func _shuffle(points:Array[Vector2i],rng:RandomNumberGenerator)->void:
 points.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
 for i in range(points.size()-1,0,-1):
  var j:=rng.randi_range(0,i);var tmp:=points[i];points[i]=points[j];points[j]=tmp
static func _pick(rows:Array,index:int,balanced:bool,rng:RandomNumberGenerator)->Dictionary:
 if balanced:return rows[index%rows.size()]
 var total:=0
 for r in rows:total+=int(r.count)
 var n:=rng.randi_range(1,total)
 for r in rows:
  n-=int(r.count)
  if n<=0:return r
 return rows[-1]
static func _near(p:Vector2i,q:Vector2i,spacing:int)->bool:
 return maxi(absi(p.x-q.x),absi(p.y-q.y))<spacing
static func plan(doc:Dictionary,source:Dictionary,donor:Dictionary,style:Dictionary,shape:Dictionary)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open an authored custom AREA200 draft.")
 var count:int=shape.get("trees",24);var small_count:int=shape.get("understory",12);var spacing:int=shape.get("spacing",5)
 if count<0 or small_count<0 or count+small_count<1 or count+small_count>128 or spacing<3 or spacing>16:return C.fail("Use 1-128 plants and tree spacing 3-16 cells.")
 if small_count>0 and style.understory.is_empty():return C.fail("No verified small plant variants; set understory count to zero.")
 var mat:=C.materialize(doc,source)
 if not mat.ok:return mat
 var layout:=C.Blank.layout(doc,source);layout.bundle=mat.bundle
 var region:Rect2i=shape.get("bounds",Rect2i(1,1,layout.width-2,layout.height-2))
 if region.size.x<3 or region.size.y<3 or not Rect2i(1,1,layout.width-2,layout.height-2).encloses(region):return C.fail("Select an interior region at least 3×3 cells.")
 var lawn:Dictionary={};var existing:Dictionary={};var existing_anchors:Array[Vector2i]=[];var source_refs:Dictionary={}
 for r in doc.get("borrowed_tiles",[]):source_refs[Vector2i(r.x,r.y)]=r
 # Protection test is performed once per occupied candidate footprint below;
 # native plant records also occupy their eastern storage cell.
 for placed in doc.get("composites",[]):
  if placed.template.get("vegetation",false):
   var p:=Vector2i(placed.x,placed.y);existing_anchors.append(p);existing[p]=true;existing[p+Vector2i.RIGHT]=true
   # Protect the entire shade footprint of previous trees, including pure
   # lawn fringe tiles that would otherwise still be eligible.
   var is_small:=false
   if placed.template.has("native_vegetation") and not placed.template.pieces.is_empty():
    var piece:Dictionary=placed.template.pieces[0]
    if int(piece.area)==int(donor.area) and str(piece.source_sha256)==str(donor.source_sha256):
     is_small=style.understory.any(func(row):return int(row.fragment.record)==int(placed.template.native_vegetation))
   if not is_small:
    for dy in range(-1,2):
     for dx in range(-1,2):existing[p+Vector2i(dx,dy)]=true
 var g:RefCounted=style.ground
 for y in range(region.position.y,region.end.y):
  for x in range(region.position.x,region.end.x):
   var p:=Vector2i(x,y);var c:=C.cell(layout,x,y)
   if c.code!=0 or not c.tile or c.corners.min()!=c.corners.max() or existing.has(p):continue
   var ref:Dictionary=source_refs.get(p,{})
   if int(ref.get("area",-1))!=int(donor.area) or str(ref.get("source_sha256",""))!=str(donor.source_sha256):continue
   var tile:int=(int(ref.offset)-int(donor.tiles))/4
   if g._material_labels(tile)!=[style.family,style.family,style.family,style.family]:continue
   if C.Records.wall_offset(layout,x,y,false)>=0 or C.Records.wall_offset(layout,x,y,true)>=0:continue
   lawn[p]=int(c.corners[0])
 var candidates:Array[Vector2i]=[]
 for p:Vector2i in lawn:
  var footprint:Dictionary={};var ok:=true
  for y in range(-1,2):
   for x in range(-1,2):
    var q:=p+Vector2i(x,y);footprint[q]=true
    if not lawn.has(q) or lawn[q]!=lawn[p]:ok=false
  if ok and not P._protected(doc,footprint):candidates.append(p)
 var rng:=RandomNumberGenerator.new();rng.seed=int(shape.get("seed",53));_shuffle(candidates,rng)
 var placed:Array=[];var tree_points:Array[Vector2i]=[];var small_points:Array[Vector2i]=[];var caps:Dictionary={};var occupied:Dictionary={};var blocked:Dictionary={}
 for p in candidates:
  if tree_points.size()>=count:break
  if tree_points.any(func(q):return _near(p,q,spacing)):continue
  if existing_anchors.any(func(q):return _near(p,q,spacing)):continue
  tree_points.append(p)
  var row:=_pick(style.trees,tree_points.size()-1,bool(shape.get("balanced",false)),rng)
  placed.append({"p":p,"row":row,"z":lawn[p],"tree":true})
  if bool(shape.get("solid",true)):blocked[p]=true
  for y in range(-1,2):
   for x in range(-1,2):
    var q:=p+Vector2i(x,y);occupied[q]=true;caps[q]=style.shade[(y+1)*3+x+1]
 var small_candidates:Array[Vector2i]=[]
 for p:Vector2i in lawn:
  var q:=p+Vector2i.RIGHT
  if not lawn.has(q) or lawn[q]!=lawn[p] or occupied.has(p) or occupied.has(q):continue
  if P._protected(doc,{p:true,q:true}):continue
  small_candidates.append(p)
 _shuffle(small_candidates,rng)
 for p in small_candidates:
  if small_points.size()>=small_count:break
  var q:=p+Vector2i.RIGHT
  if occupied.has(p) or occupied.has(q) or small_points.any(func(at):return _near(p,at,3)):continue
  small_points.append(p);occupied[p]=true;occupied[q]=true
  var row:=_pick(style.understory,small_points.size()-1,bool(shape.get("balanced",false)),rng)
  placed.append({"p":p,"row":row,"z":lawn[p],"tree":false});caps[p]=row.cap
 if placed.is_empty():return C.fail("No suitable uncovered flat native lawn in the selected region.")
 return {"ok":true,"placed":placed,"trees":tree_points,"understory":small_points,"caps":caps,"occupied":occupied,"blocked":blocked,"candidates":candidates.size(),"requested":[count,small_count]}
static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,style:Dictionary,shape:Dictionary)->Dictionary:
 var chosen:=plan(doc,source,donor,style,shape)
 if not chosen.ok:return chosen
 var out:=doc.duplicate(true);var batches:Dictionary={};var patch:Dictionary={}
 for p:Vector2i in chosen.caps:
  var offset:int=chosen.caps[p]
  if not batches.has(offset):batches[offset]=[]
  batches[offset].append(p)
 for offset in batches:
  var batch:Array[Vector2i]=[];batch.assign(batches[offset])
  var painted:=C.paint_borrowed_tiles(out,source,batch,donor,int(offset))
  if not painted.ok:return painted
  out=painted.document
 for row in chosen.placed:
  var p:Vector2i=row.p;var f:Dictionary=row.row.fragment;var t:=D.new_document()
  t.name="Native grove %s %d"%["tree" if row.tree else "understory",row.row.op];t.width=1;t.height=1;t.anchor_x=0;t.anchor_y=0;t.vegetation=true;t.native_vegetation=f.record;t.pieces=[D.ref(donor,f,0,0)]
  out.composites.append({"x":p.x,"y":p.y,"template":t})
  if chosen.blocked.has(p):patch[p]={"corners":[row.z,row.z,row.z,row.z],"solid":1,"restore":false}
 if not patch.is_empty():
  var shaped:=C.Blank.set_cell_relief_patch(out,source,patch,true)
  if not shaped.ok:return shaped
  out=shaped.document
 var before:=C.materialize(doc,source);var final:=C.materialize(out,source)
 if not final.ok:return final
 if final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams:return C.fail("Vegetation would introduce a missing wall or unsafe seam.")
 return {"ok":true,"document":C.Blank.canonical(out),"plan":chosen,"trees":chosen.trees.size(),"understory":chosen.understory.size(),"shade":chosen.trees.size()*9}
