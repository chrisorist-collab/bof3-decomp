extends RefCounted
## Seeded native standing props and isolated ground details on exact open grades.
const C:=preload("res://area_codec.gd")
const G:=preload("res://native_ground_palette.gd")
const T:=preload("res://native_tiles.gd")
const R:=preload("res://scene_records.gd")
const I:=preload("res://asset_inventory.gd")
const D:=preload("res://composite_document.gd")
const P:=preload("res://room_builder.gd")
const DIRS:=[Vector2i.UP,Vector2i.DOWN,Vector2i.LEFT,Vector2i.RIGHT]
static func _profile(c:Dictionary)->String:
 return str(c.corners.map(func(v):return v-c.corners.min()))
static func _base(g:G,tile:int,family:int)->bool:
 return tile>0 and g._material_labels(tile)==[family,family,family,family]
static func _cap(d:Dictionary,c:Dictionary,p:Vector2i)->bool:
 return c.get("ok",false) and c.tile>0 and c.corners.max()-c.corners.min()<=3 and R.wall_offset(d,p.x,p.y,false)<0 and R.wall_offset(d,p.x,p.y,true)<0 and C.Borrow.validate(d,d.bundle.decode_u32(d.tiles+c.tile*4),true)
static func learn(d:Dictionary,family:int)->Dictionary:
 if not d.get("ok",false):return C.fail("Select original native outdoor terrain.")
 var g:=G.new(d,T.new(d));var billboards:Dictionary={};var details:Dictionary={};var variants:Dictionary={};var detail_families:Dictionary={};var source_rows:Array=[]
 if family<0 or family>=g.materials.size():return C.fail("Select a native ground family.")
 for r in R.scan(d).records:
  if r.op!=39:continue
  var f:=I.source_billboard(d,int(r.offset))
  if f.is_empty() or f.condition!=0x4001 or f.cell-f.anchor!=Vector2i.RIGHT or not C.Borrow.validate(d,int(f.word)):continue
  var p:Vector2i=f.anchor;var c:=C.cell(d,p.x,p.y);var st:=C.cell(d,f.cell.x,f.cell.y)
  if p.x<2 or p.y<2 or p.x>=d.width-2 or p.y>=d.height-2 or c.code!=16 or st.code!=0 or not _cap(d,c,p) or not st.tile:continue
  var labels:Array=g._material_labels(st.tile)
  if not labels.has(family):continue
  var key:=_profile(c)
  if not billboards.has(key):billboards[key]=[]
  billboards[key].append({"f":f,"cap":d.tiles+c.tile*4,"profile":key,"witness_z":c.corners[0],"corners":c.corners})
  variants[f.word]=int(variants.get(f.word,0))+1
 for y in range(1,d.height-1):
  for x in range(1,d.width-1):
   var p:=Vector2i(x,y);var c:=C.cell(d,x,y);var labels:Array=g._material_labels(c.tile)
   if c.code!=0 or labels.size()!=4 or labels[0]==family or not labels.all(func(v):return v==labels[0]) or not _cap(d,c,p):continue
   var good:=true
   for dir in DIRS:
    var q:Vector2i=p+dir;var n:=C.cell(d,q.x,q.y)
    if not _base(g,n.tile,family):good=false;break
   if not good:continue
   var f:int=labels[0];detail_families[f]=int(detail_families.get(f,0))+1
   source_rows.append({"p":p,"family":f,"cap":d.tiles+c.tile*4,"profile":_profile(c),"witness_z":c.corners[0],"corners":c.corners})
 for row in source_rows:
  if detail_families[row.family]<2:continue
  var key:String=row.profile
  if not details.has(key):details[key]=[]
  details[key].append(row)
 if billboards.is_empty() and details.is_empty():return C.fail("No native unconditional standing props or repeated isolated open ground details with this material.")
 return {"ok":true,"family":family,"ground":g,"billboards":billboards,"details":details,"variants":variants,"detail_families":detail_families}
static func _near(p:Vector2i,q:Vector2i,spacing:int)->bool:
 return maxi(absi(p.x-q.x),absi(p.y-q.y))<spacing
static func _shuffle(points:Array[Vector2i],rng:RandomNumberGenerator)->void:
 for i in range(points.size()-1,0,-1):
  var j:=rng.randi_range(0,i);var tmp:=points[i];points[i]=points[j];points[j]=tmp
static func plan(doc:Dictionary,source:Dictionary,donor:Dictionary,style:Dictionary,shape:Dictionary)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open an authored custom AREA200 draft.")
 if not style.get("ok",false):return C.fail("Select a source-qualified ground family.")
 var count:int=shape.get("objects",24);var detail_count:int=shape.get("details",40);var spacing:int=shape.get("spacing",4)
 if count<0 or detail_count<0 or count+detail_count<1 or count+detail_count>160 or spacing<3 or spacing>16:return C.fail("Use 1-160 details/objects and spacing 3-16.")
 if count>0 and style.billboards.is_empty():return C.fail("No compatible standing prop source; set object count to zero.")
 if detail_count>0 and style.details.is_empty():return C.fail("No repeated isolated ground detail source; set detail count to zero.")
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var layout:=C.Blank.layout(doc,source);layout.bundle=before.bundle
 var interior:=Rect2i(1,1,layout.width-2,layout.height-2)
 var region:Rect2i=shape.get("bounds",interior)
 if region.size.x<3 or region.size.y<3 or not interior.encloses(region):return C.fail("Select an interior region at least 3x3 cells.")
 var refs:Dictionary={};var reserved:Dictionary={};var existing:Array[Vector2i]=[];var g:G=style.ground
 for r in doc.get("borrowed_tiles",[]):refs[Vector2i(r.x,r.y)]=r
 for placed in doc.get("composites",[]):
  var p:=Vector2i(placed.x,placed.y);var t:Dictionary=placed.template
  if t.get("billboard",false) or t.get("vegetation",false):
   existing.append(p)
   # Protect the physical anchor and surrounding record storage, including other native types.
   for y in range(-1,2):
    for x in range(-1,2):reserved[p+Vector2i(x,y)]=true
 var ground:Dictionary={}
 for y in range(region.position.y,region.end.y):
  for x in range(region.position.x,region.end.x):
   var p:=Vector2i(x,y);var c:=C.cell(layout,x,y);var ref:Dictionary=refs.get(p,{})
   if reserved.has(p) or c.code!=0 or not c.tile or c.corners.max()-c.corners.min()>3:continue
   if int(ref.get("area",-1))!=int(donor.area) or str(ref.get("source_sha256",""))!=str(donor.source_sha256):continue
   if not _base(g,int((int(ref.offset)-int(donor.tiles))/4),style.family):continue
   if R.wall_offset(layout,x,y,false)>=0 or R.wall_offset(layout,x,y,true)>=0 or P._protected(doc,{p:true}):continue
   ground[p]={"corners":c.corners,"profile":_profile(c),"sloped":c.corners.max()!=c.corners.min()}
 var candidates:Array[Vector2i]=[]
 for y in range(region.position.y+1,region.end.y-1):
  for x in range(region.position.x+1,region.end.x-1):
   var p:=Vector2i(x,y)
   if not ground.has(p):continue
   candidates.append(p)
 var rng:=RandomNumberGenerator.new();rng.seed=int(shape.get("seed",37));_shuffle(candidates,rng)
 var order:Array[Vector2i]=candidates.duplicate()
 if bool(shape.get("prefer_slopes",false)):
  order.clear()
  for p in candidates:
   if ground[p].sloped:order.append(p)
  for p in candidates:
   if not ground[p].sloped:order.append(p)
 var anchors:Array[Vector2i]=[];var detail_points:Array[Vector2i]=[];var caps:Dictionary={};var patches:Dictionary={};var occupied:Dictionary={};var counts:Dictionary={};var placements:Array=[];var detail_rows:Dictionary={};var sloped_objects:=0;var sloped_details:=0
 for p in order:
  if anchors.size()>=count:break
  if anchors.any(func(q):return _near(p,q,spacing)) or existing.any(func(q):return _near(p,q,spacing)):continue
  var complete:=true
  # A full local open ring prevents blocking a narrow passage and guarantees a bypass.
  for y in range(-1,2):
   for x in range(-1,2):
    if not ground.has(p+Vector2i(x,y)):complete=false
  if not complete:continue
  var key:String=ground[p].profile
  if not style.billboards.has(key):continue
  var choices:Array=style.billboards[key];var row:Dictionary=choices[0]
  if bool(shape.get("balanced",true)):
   for option in choices:
    if int(counts.get(option.f.word,0))<int(counts.get(row.f.word,0)):row=option
  else:row=choices[rng.randi_range(0,choices.size()-1)]
  var f:Dictionary=row.f;counts[f.word]=int(counts.get(f.word,0))+1
  anchors.append(p);occupied[p]=true;occupied[p+Vector2i.RIGHT]=true
  caps[p]=row.cap;patches[p]={"corners":ground[p].corners,"solid":1,"restore":false}
  placements.append({"p":p,"row":row,"corners":ground[p].corners})
  sloped_objects+=int(ground[p].sloped)
 for p in order:
  if detail_points.size()>=detail_count:break
  if occupied.has(p) or DIRS.any(func(q):return occupied.has(p+q) or not ground.has(p+q)):continue
  var key:String=ground[p].profile
  if not style.details.has(key):continue
  var choices:Array=style.details[key];var row:Dictionary=choices[rng.randi_range(0,choices.size()-1)]
  occupied[p]=true;caps[p]=row.cap;detail_points.append(p);detail_rows[p]=row;sloped_details+=int(ground[p].sloped)
 if caps.is_empty():return C.fail("No open source-matched placement candidates in this region.")
 return {"ok":true,"objects":anchors,"details":detail_points,"caps":caps,"patches":patches,"occupied":occupied,"placements":placements,"detail_rows":detail_rows,"variants":counts,"sloped_objects":sloped_objects,"sloped_details":sloped_details,"requested":[count,detail_count],"candidates":candidates.size()}
static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,style:Dictionary,shape:Dictionary)->Dictionary:
 var chosen:=plan(doc,source,donor,style,shape)
 if not chosen.ok:return chosen
 var out:=doc.duplicate(true);var batches:Dictionary={}
 for p in chosen.caps:
  var off:int=chosen.caps[p]
  if not batches.has(off):batches[off]=[]
  batches[off].append(p)
 for off in batches:
  var batch:Array[Vector2i]=[];batch.assign(batches[off]);var ink:=C.paint_borrowed_tiles(out,source,batch,donor,int(off))
  if not ink.ok:return ink
  out=ink.document
 for row in chosen.placements:
  var p:Vector2i=row.p;var f:Dictionary=row.row.f;var t:=D.new_document()
  t.name="Native standing desert prop";t.width=1;t.height=1;t.anchor_x=0;t.anchor_y=0;t.billboard=true;t.native_billboard=f.record;t.pieces=[D.ref(donor,f,0,0)]
  out.composites.append({"x":p.x,"y":p.y,"template":t})
 if not chosen.patches.is_empty():
  var shaped:=C.Blank.set_cell_relief_patch(out,source,chosen.patches,true)
  if not shaped.ok:return shaped
  out=shaped.document
 var before:=C.materialize(doc,source);var final:=C.materialize(out,source)
 if not final.ok:return final
 if final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams:return C.fail("Dressing would introduce a missing wall or unsafe seam.")
 return {"ok":true,"document":C.Blank.canonical(out),"plan":chosen,"objects":chosen.objects.size(),"details":chosen.details.size()}
