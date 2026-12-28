extends RefCounted
## Editor-only references to genuine original moving model packets.
const C:=preload("res://area_codec.gd")
const R:=preload("res://scene_records.gd")
const E:=preload("res://scene_effects.gd")
const V:=preload("res://native_rotation.gd")

static func list(source:Dictionary)->Array:
 var rows:Array=[]
 if not source.get("ok",false):return rows
 for r in R.scan(source).records:
  if r.op!=34:continue
  var data:=E.describe_rotation(source,r)
  if not data.ok:continue
  var row:=data.duplicate(true);row.offset=int(r.offset);row.area=int(source.area);row.source_sha256=source.source_sha256;row.record=r
  rows.append(row)
 return rows

## Group static records sharing the exact native horizontal pivot.
static func static_list(source:Dictionary)->Array:
 var rows:Array=[];var groups:Dictionary={}
 if not source.get("ok",false):return rows
 for r in R.scan(source).records:
  if r.op!=34:continue
  var data:=E.describe_static(source,r)
  if not data.ok:continue
  var row:=data.duplicate(true);row.offset=int(r.offset);row.area=int(source.area);row.source_sha256=source.source_sha256;row.record=r
  var pivot:Vector3=Vector3(row.cell.x,row.cell.y,row.base)+row.pivot
  var key:=Vector2(pivot.x,pivot.y)
  if not groups.has(key):groups[key]=[]
  groups[key].append(row)
 for group in groups.values():
  var first:Dictionary=group[0].duplicate(true);first.members=group;first.records=[];first.parts=0
  for member in group:
   var diff:=Vector3(member.cell.x-first.cell.x,member.cell.y-first.cell.y,member.base-first.base)
   first.low=first.low.min(member.low+diff);first.high=first.high.max(member.high+diff)
   first.parts+=member.parts;first.records.append(member.record)
  rows.append(first)
 return rows

static func all_models(source:Dictionary)->Array:
 return list(source)+static_list(source)

static func source_row(donor:Dictionary,offset:int)->Dictionary:
 for row in all_models(donor):
  if row.offset==offset:return row
 return C.fail("Select an original verified moving fixture.")

static func _result(doc:Dictionary,source:Dictionary,candidate:Dictionary,expect_rotation:bool)->Dictionary:
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 C.normalize_schema(candidate)
 var after:=C.materialize(candidate,source)
 if not after.ok:return after
 if after.width_table!=before.width_table or after.wall_missing!=before.wall_missing or after.relief_unsafe_seams!=before.relief_unsafe_seams:return C.fail("Moving fixture would change unrelated terrain or collision.")
 if expect_rotation and not after.get("editor_only_rotation",false):return C.fail("Moving fixture did not compile to an editor-only rotating packet.")
 return {"ok":true,"document":C.Blank.canonical(candidate),"editor_only_rotation":after.get("editor_only_rotation",false)}

static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,offset:int,at:Vector2i,lift:int=0,turn:int=0)->Dictionary:
 if turn<0 or turn>3:return C.fail("Choose a quarter-turn orientation.")
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open an authored custom AREA200 draft.")
 var row:=source_row(donor,offset)
 if not row.ok:return row
 if lift< -64 or lift>64:return C.fail("Height adjustment must be -64..64.")
 var candidate:=doc.duplicate(true)
 if not candidate.has("source_effect_refs"):candidate.source_effect_refs=[]
 var terrain:=C.materialize(doc,source)
 if not terrain.ok:return terrain
 var base_layout:=C.Blank.layout(doc,source);base_layout.bundle=terrain.bundle
 var origin:=C.cell(base_layout,at.x,at.y)
 if not origin.ok or not origin.tile:return C.fail("Choose painted support ground.")
 for member in row.get("members",[row]):
  var dest:Vector2i=at+V.rotate_xy(member.cell-row.cell,turn)
  var support:=C.cell(base_layout,dest.x,dest.y)
  if not support.ok or not support.tile or int(support.corners[0])-int(origin.corners[0])!=int(E.oriented(member,turn).base)-int(E.oriented(row,turn).base):return C.fail("Complete fixture requires matching relative support heights.")
  for e in candidate.source_effect_refs:
   if int(e.area)==row.area and int(e.offset)==member.offset and Vector2i(e.x,e.y)==dest:return C.fail("This native fixture already occupies the selected anchor.")
  var ref:Dictionary={"area":row.area,"source_sha256":row.source_sha256,"offset":member.offset,"x":dest.x,"y":dest.y}
  if lift!=0:ref.lift=lift
  if turn!=0:ref.turn=turn
  candidate.source_effect_refs.append(ref)
 return _result(doc,source,candidate,true)

static func placed(doc:Dictionary,media:String)->Array:
 var rows:Array=[];var donors:Dictionary={}
 for i in doc.get("source_effect_refs",[]).size():
  var e:Dictionary=doc.source_effect_refs[i];var area:int=e.area
  if not donors.has(area):donors[area]=C.read_original(media,area)
  var src:Dictionary=donors[area]
  if not src.ok or src.source_sha256!=e.source_sha256:continue
  var row:=source_row(src,int(e.offset))
  if row.ok:
   var indices:Array=[]
   var at:=Vector2i(e.x,e.y);var lift:=int(e.get("lift",0));var turn:=int(e.get("turn",0))
   for member in row.get("members",[row]):
    var dest:Vector2i=at+V.rotate_xy(member.cell-row.cell,turn)
    for j in doc.source_effect_refs.size():
     var other:Dictionary=doc.source_effect_refs[j]
     if int(other.area)==area and int(other.offset)==member.offset and Vector2i(other.x,other.y)==dest and int(other.get("lift",0))==lift and int(other.get("turn",0))==turn and other.source_sha256==e.source_sha256:
      indices.append(j);break
   if indices.size()==row.get("members",[row]).size():
    rows.append({"index":i,"indices":indices,"area":area,"offset":int(e.offset),"at":at,"lift":lift,"turn":turn,"period":row.period})
 return rows

static func move(doc:Dictionary,source:Dictionary,index:int,at:Vector2i,lift:int,turn:int=-1)->Dictionary:
 if lift< -64 or lift>64:return C.fail("Height adjustment must be -64..64.")
 for row in placed(doc,source.media_root):
  if row.index!=index:continue
  var donor:=C.read_original(source.media_root,row.area)
  var candidate:=doc.duplicate(true);var indices:Array=row.indices.duplicate();indices.sort();indices.reverse()
  for i in indices:candidate.source_effect_refs.remove_at(i)
  if candidate.source_effect_refs.is_empty():candidate.erase("source_effect_refs")
  return apply(candidate,source,donor,row.offset,at,lift,int(row.turn) if turn<0 else turn)
 return C.fail("Select an existing complete native fixture.")

static func remove(doc:Dictionary,source:Dictionary,index:int)->Dictionary:
 for row in placed(doc,source.media_root):
  if row.index!=index:continue
  var candidate:=doc.duplicate(true);var indices:Array=row.indices.duplicate();indices.sort();indices.reverse()
  for i in indices:candidate.source_effect_refs.remove_at(i)
  if candidate.source_effect_refs.is_empty():candidate.erase("source_effect_refs")
  return _result(doc,source,candidate,false)
 return C.fail("Select an existing complete native fixture.")
