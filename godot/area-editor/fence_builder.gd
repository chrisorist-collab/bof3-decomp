extends RefCounted
## New independently authored cardinal fence paths. The source supplies the
## verified single- and double-side procedural art/record family; target vertices sample
## the target map's native signed corner heights, never source positions.
const C:=preload("res://area_codec.gd")
const R:=preload("res://scene_records.gd")
const A:=preload("res://asset_inventory.gd")
const D:=preload("res://composite_document.gd")

static func learn(donor:Dictionary)->Dictionary:
 if not donor.get("ok",false):return C.fail("Choose an original AREA containing native fence/rail art.")
 var groups:Dictionary={};var w:int=donor.width;var h:int=donor.height
 for r in R.scan(donor).records:
  if r.op<63 or r.op>70 or r.end-r.offset!=4 or r.x<1 or r.y<1 or r.x>=w-1 or r.y>=h-1:continue
  var cell:=C.cell(donor,r.x,r.y)
  if not cell.ok or not cell.tile:continue
  var typ:int=(r.op-63)>>1;var family:int=typ>>1;var axis:int=typ&1
  var faces:=R.quads(donor,r)
  if faces.size()!=1 or not C.Borrow.validate(donor,int(faces[0].word)):continue
  if not groups.has(family):groups[family]={"family":family,"axes":{}}
  var axes:Dictionary=groups[family].axes
  if not axes.has(axis):axes[axis]={"count":0,"slopes":0,"variants":{}}
  var entry:Dictionary=axes[axis];entry.count+=1
  if faces[0].vertices[2].z!=faces[0].vertices[3].z:entry.slopes+=1
  if not entry.variants.has(r.op):entry.variants[r.op]={"count":0,"record":r.offset}
  entry.variants[r.op].count+=1
 var corners:Dictionary={}
 for r in R.scan(donor).records:
  if r.op<71 or r.op>74 or r.end-r.offset!=4 or r.x<1 or r.y<1 or r.x>=w-1 or r.y>=h-1:continue
  if not C.cell(donor,r.x,r.y).tile:continue
  var family:int=(r.op-71)>>1
  if not groups.has(family):continue
  var faces:=R.quads(donor,r)
  if faces.size()!=2 or not faces.all(func(q):return C.Borrow.validate(donor,int(q.word))):continue
  if not corners.has(family):corners[family]=[]
  corners[family].append(r)
 var styles:Array=[]
 for family in groups:
  var style:Dictionary=groups[family]
  for axis in style.axes:
   var found:Dictionary=style.axes[axis];var best:Dictionary={}
   for variant in found.variants.values():
    if best.is_empty() or variant.count>best.count:best=variant
   var ref:=A.source_side(donor,int(best.record))
   if ref.is_empty():return C.fail("Native side reference validation failed.")
   found.ref=ref;found.erase("variants")
  style.corner={}
  if style.axes.has_all([0,1]):
   var words:Array=[style.axes[0].ref.word,style.axes[1].ref.word]
   var matches:Array=[]
   for r in corners.get(family,[]):
    var ref:=A.source_side(donor,int(r.offset))
    if not ref.is_empty() and ref.words==words:matches.append(ref)
   if not matches.is_empty():style.corner={"ref":matches[0],"count":matches.size()}
  style.area=donor.area;style.source_sha256=donor.source_sha256;styles.append(style)
 if styles.is_empty():return C.fail("No portable native single-side fence records found in this AREA.")
 styles.sort_custom(func(a,b):return a.family<b.family)
 return {"ok":true,"styles":styles}

static func parse_path(value:String)->Dictionary:
 var points:Array[Vector2i]=[]
 for item in value.split(";",false):
  var parts:=item.strip_edges().split(",",false)
  if parts.size()!=2 or not parts[0].strip_edges().is_valid_int() or not parts[1].strip_edges().is_valid_int():return C.fail("Enter grid corners as x,y; x,y; ...")
  points.append(Vector2i(int(parts[0]),int(parts[1])))
 if points.size()<2:return C.fail("Add at least two grid corners.")
 return {"ok":true,"points":points}

static func plan(points:Array[Vector2i],gap_start:int=0,gap_length:int=0)->Dictionary:
 if points.size()<2 or points.size()>65:return C.fail("Choose 2-65 fence path corners.")
 var edges:Array[Dictionary]=[];var used:Dictionary={}
 for i in range(1,points.size()):
  var a:Vector2i=points[i-1];var b:Vector2i=points[i];var diff:=b-a
  if (diff.x!=0 and diff.y!=0) or diff==Vector2i.ZERO:return C.fail("Connect distinct cardinal grid corners; add a corner to change direction.")
  var axis:=0 if diff.x else 1;var length:=absi(diff.x)+absi(diff.y)
  if edges.size()+length>128:return C.fail("Fence path is limited to 128 segments per stroke.")
  var delta:=Vector2i(signi(diff.x),signi(diff.y))
  for step in length:
   var p:=a+delta*step;var q:=p+delta;var at:=p.min(q);var key:=Vector3i(at.x,at.y,axis)
   if used.has(key):return C.fail("The path retraces a fence edge.")
   used[key]=true;edges.append({"edge":key,"gap":false})
 if gap_start<0 or gap_length<0 or gap_start+gap_length>edges.size() or gap_length>=edges.size():return C.fail("Gate gap must leave at least one fence segment.")
 for i in range(gap_start,gap_start+gap_length):edges[i].gap=true
 return {"ok":true,"edges":edges,"count":edges.size()-gap_length,"gap":gap_length}

static func heights(bytes:PackedByteArray,w:int,h:int,edge:Vector3i)->Vector2:
 var left:bool=edge.z==1
 var a:=R.corner(bytes,w,h,edge.x,edge.y,0)
 var c:=R.corner(bytes,w,h,edge.x,edge.y,2 if left else 1)
 var na:=R.corner(bytes,w,h,edge.x-int(left),edge.y-int(not left),1 if left else 2)
 var nc:=R.corner(bytes,w,h,edge.x-int(left),edge.y-int(not left),3)
 if na>a or nc>c:a=na;c=nc
 return Vector2(a,c)

static func _existing(src:Dictionary)->Dictionary:
 var out:Dictionary={}
 for r in R.scan(src).records:
  if r.op<63 or r.op>74:continue
  for q in R.quads(src,r):
   var v:Array=q.vertices
   if v.size()!=4:continue
   var a:=Vector2i(roundi(v[2].x),roundi(v[2].y));var b:=Vector2i(roundi(v[3].x),roundi(v[3].y))
   var delta:=b-a
   if absi(delta.x)+absi(delta.y)!=1:continue
   var p:=a.min(b);out[Vector3i(p.x,p.y,0 if delta.x else 1)]=true
 return out

static func _template(donor:Dictionary,ref:Dictionary)->Dictionary:
 var t:=D.new_document();t.name="Native terrain-following fence";t.width=1;t.height=1;t.anchor_x=0;t.anchor_y=0;t["native_side"]=int(ref.offset);t.pieces=[D.ref(donor,ref,0,0)]
 return t

static func apply(doc:Dictionary,source:Dictionary,points:Array[Vector2i],donor:Dictionary,family:int,gap_start:int=0,gap_length:int=0,merge_corners:bool=false)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Fence construction requires an authored custom AREA200.")
 var learned:=learn(donor)
 if not learned.ok:return learned
 var style:Dictionary={}
 for row in learned.styles:
  if int(row.family)==family:style=row;break
 if style.is_empty():return C.fail("The selected native side art family is not observed in this AREA.")
 var route:=plan(points,gap_start,gap_length)
 if not route.ok:return route
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var dims:=C.Blank.dimensions(doc,source);var layout:=C.Blank.layout(doc,source);layout.bundle=before.bundle
 var old:=_existing(layout);var candidate:=doc.duplicate(true);var created:Array[Vector3i]=[];var skipped:=0;var slope_count:=0
 for row in route.edges:
  var edge:Vector3i=row.edge
  if edge.x<1 or edge.y<1 or edge.x>=dims.x-1 or edge.y>=dims.y-1:return C.fail("Fence storage cells must remain in the painted interior.")
  if row.gap:
   if old.has(edge):return C.fail("Gate gap contains an existing fence; remove it first.")
   continue
  if not style.axes.has(edge.z):return C.fail("Native style has no observed "+("X" if edge.z==0 else "Y")+"-axis rail reference.")
  if not C.cell(layout,edge.x,edge.y).tile:return C.fail("Fence edge owner needs a painted floor cell.")
  if old.has(edge):skipped+=1;continue
  var ends:=heights(before.bundle,dims.x,dims.y,edge)
  if ends.x+8>127 or ends.y+8>127:return C.fail("Fence top exceeds native signed height range.")
  if ends.x!=ends.y:slope_count+=1
  created.append(edge)
 if created.is_empty():return C.fail("All selected fence edges already exist.")
 var pending:Dictionary={}
 for edge in created:pending[edge]=true
 var emitted:=0;var merged:=0
 for edge in created:
  if not pending.has(edge):continue
  var other:=Vector3i(edge.x,edge.y,1-edge.z)
  var paired:bool=merge_corners and not style.corner.is_empty() and pending.has(other)
  var ref:Dictionary=style.corner.ref if paired else style.axes[edge.z].ref
  candidate.composites.append({"x":edge.x,"y":edge.y,"template":_template(donor,ref)})
  pending.erase(edge);emitted+=1
  if paired:pending.erase(other);merged+=1
 var checked:=C.materialize(candidate,source)
 if not checked.ok:return checked
 layout.bundle=checked.bundle;var existing:=_existing(layout)
 for edge in created:
  if not existing.has(edge):return C.fail("Compiled native side geometry did not match the independent fence edge.")
 for row in route.edges:
  if row.gap and existing.has(row.edge):return C.fail("Compiled fence unexpectedly closed the gate gap.")
 var a:=doc.duplicate(true);a.erase("composites");var b:=candidate.duplicate(true);b.erase("composites")
 if a!=b:return C.fail("Unexpected terrain/collision mutation.")
 return {"ok":true,"document":C.Blank.canonical(candidate),"segments":created.size(),"slopes":slope_count,"gap":route.gap,"skipped":skipped,"created":created,"style":style,"records":emitted,"merged_corners":merged}
