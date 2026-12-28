extends RefCounted
## Preserve authored material intent when a native reference is only an
## approximate interpretation of the requested corner mask. Art labels
## remain independently inferred and are still used for source seam proof.
const C:=preload("res://area_codec.gd")
var state:Dictionary={}
var snapshots:Dictionary={}
var current_digest:=""
static func digest(doc:Dictionary)->String:
 return C.sha256(JSON.stringify(C.canonical(doc),"",true,true).to_utf8_buffer())
static func rows(doc:Dictionary,field:String)->Dictionary:
 var result:Dictionary={}
 for row:Dictionary in doc.get(field,[]):result[Vector2i(row.x,row.y)]=row
 return result
static func identity(cells:Dictionary,refs:Dictionary,layout:Dictionary,bytes:PackedByteArray,p:Vector2i)->Dictionary:
 if not cells.has(p) or p.x<1 or p.y<1 or p.x>=int(layout.width)-1 or p.y>=int(layout.height)-1:return {}
 var idx:int=p.y*int(layout.width)+p.x
 return {"tile":int(cells[p].tile),"ref":refs.get(p,{}).duplicate(true),"height":Array(bytes.slice(48+idx*4,48+idx*4+4)),"code":int(bytes[int(layout.code)+idx])}
func clear()->void:
 state.clear();snapshots.clear();current_digest=""
func valid(doc:Dictionary,target:Dictionary,bytes:PackedByteArray,former:Dictionary)->Dictionary:
 var result:Dictionary={}
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return result
 var cells:=rows(doc,"blank_cells");var refs:=rows(doc,"borrowed_tiles");var layout:=C.Blank.layout(doc,target)
 for p:Vector2i in former:
  var r:Dictionary=former[p]
  if identity(cells,refs,layout,bytes,p)==r.get("applied",{}) and not r.get("applied",{}).is_empty():result[p]=r.duplicate(true)
 return result
func remember(doc:Dictionary,records:Dictionary)->void:
 current_digest=digest(doc);state=records
 if snapshots.size()>=128 and not snapshots.has(current_digest):snapshots.erase(snapshots.keys()[0])
 snapshots[current_digest]=state.duplicate(true)
func sync(doc:Dictionary,target:Dictionary,bytes:PackedByteArray)->void:
 var h:=digest(doc)
 if h==current_digest:return
 var former:Dictionary=snapshots.get(h,state)
 remember(doc,valid(doc,target,bytes,former))
func labels_for(g,p:Vector2i)->Array:
 var r:Dictionary=state.get(p,{})
 if r.get("source_sha256","")!=g.source.source_sha256 or int(r.get("area",-1))!=int(g.source.area):return []
 var labels:Array=r.get("labels",[])
 if labels.size()!=4 or labels.any(func(f):return int(f)<0 or int(f)>=g.materials.size()):return []
 return labels.duplicate()
func apply(g,doc:Dictionary,target:Dictionary,bytes:PackedByteArray,result:Dictionary)->void:
 var records:=valid(doc,target,bytes,state)
 var authored:Dictionary=result.get("authored_intent",{})
 if authored.is_empty():remember(doc,records);return
 var cells:=rows(doc,"blank_cells");var refs:=rows(doc,"borrowed_tiles");var layout:=C.Blank.layout(doc,target)
 for p:Vector2i in result.patch:
  if not authored.has(p) or result.get("missing",{}).has(p):continue
  # Deliberate source-proven arrangement repairs and derived art already
  # have their own verified semantic mask. Only the legacy inferred local
  # artwork needs an independent intent record.
  if result.get("arrangement_refs",{}).has(p) or result.get("companion_refs",{}).has(p) or result.get("transformed_refs",{}).has(p):
   records.erase(p);continue
  var want:Array=authored[p]
  if not g._flat_open_surface(p) or not g._interior(p):continue
  var actual:Array=g._labels_at(p,int(result.intent_family))
  if want==actual:
   records.erase(p);continue
  var id:=identity(cells,refs,layout,bytes,p)
  if not id.is_empty():records[p]={"area":int(g.source.area),"source_sha256":g.source.source_sha256,"labels":want.duplicate(),"applied":id}
 remember(doc,records)

func export_rows()->Array:
 return serialize(state)

static func serialize(records:Dictionary)->Array:
 var result:Array=[]
 var positions:=records.keys()
 positions.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
 for p:Vector2i in positions:
  var row:Dictionary=records[p].duplicate(true)
  row.x=p.x;row.y=p.y;result.append(row)
 return result

func restore(doc:Dictionary,target:Dictionary,saved:Array)->void:
 clear()
 if saved.is_empty() or int(doc.get("target_area",-1))!=200:return
 var merged:=C.materialize(doc,target)
 if not merged.ok:return
 remember(doc,recover_verified(doc,target,merged.bundle,saved))

## Validate optional portable metadata against a document already compiled by
## the authoritative native validators. Invalid rows are ignored, not errors.
static func recover_verified(doc:Dictionary,target:Dictionary,bytes:PackedByteArray,saved:Variant)->Dictionary:
 if not saved is Array or int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return {}
 var cells:=rows(doc,"blank_cells");var refs:=rows(doc,"borrowed_tiles");var layout:=C.Blank.layout(doc,target)
 var recovered:Dictionary={}
 for value in saved:
  if not value is Dictionary or not value.has_all(["x","y","area","source_sha256","labels","applied"]):continue
  if not C.integer(value.x,1,254) or not C.integer(value.y,1,254) or not C.integer(value.area,0,199):continue
  if not value.source_sha256 is String or value.source_sha256.length()!=64 or not value.labels is Array or value.labels.size()!=4 or not value.labels.all(func(f):return C.integer(f,0,65535)):continue
  if not value.applied is Dictionary or not value.applied.has_all(["tile","ref","height","code"]):continue
  var p:=Vector2i(int(value.x),int(value.y))
  var id:=identity(cells,refs,layout,bytes,p)
  if id.is_empty() or not C.integer(value.applied.tile,id.tile,id.tile) or not C.integer(value.applied.code,id.code,id.code):continue
  if not value.applied.height is Array or value.applied.height.size()!=4 or not value.applied.height.all(func(v):return C.integer(v,0,255)) or value.applied.height.map(func(v):return int(v))!=id.height:continue
  if not value.applied.ref is Dictionary or value.applied.ref.size()!=id.ref.size():continue
  var ref_matches:=true
  for key in id.ref:
   if not value.applied.ref.has(key):ref_matches=false;break
   if id.ref[key] is int:
    if not C.integer(value.applied.ref[key],int(id.ref[key]),int(id.ref[key])):ref_matches=false;break
   elif value.applied.ref[key]!=id.ref[key]:ref_matches=false;break
  if not ref_matches:continue
  recovered[p]={"area":int(value.area),"source_sha256":value.source_sha256,"labels":value.labels.map(func(f):return int(f)),"applied":id}
 return recovered

## A document digest is not a complete undo key: two identical native
## reference documents can have different authored material intent.
func history_records(doc:Dictionary)->Dictionary:
 var h:=digest(doc)
 return (state if h==current_digest else snapshots.get(h,{})).duplicate(true)

static func shifted_record(row:Dictionary,delta:Vector2i)->Dictionary:
 var r:=row.duplicate(true)
 var ref:Dictionary=r.applied.ref
 if not ref.is_empty():
  ref.x=int(ref.x)+delta.x;ref.y=int(ref.y)+delta.y
 return r

## In-memory construction clip metadata. Capture every destination-relative
## point, including cells without intent, so replacement clears old intent
## even if the visible art happens to be identical.
func capture_region(doc:Dictionary,target:Dictionary,clip:Dictionary,origin:Vector2i)->Dictionary:
 var points:Array[Vector2i]=[];var records:Dictionary={};var proven:Dictionary={}
 if not state.is_empty():
  var m:=C.materialize(doc,target)
  if m.ok:proven=valid(doc,target,m.bundle,state)
 for row:Dictionary in clip.get("terrain",clip.get("cells",[])):
  var relative:Vector2i=row.rel;points.append(relative)
  if proven.has(origin+relative):records[relative]=shifted_record(proven[origin+relative],-origin)
 return {"points":points,"records":records}

## Verify the pasted reference/height/code again, after the normal native
## construction compiler. A failed metadata proof never blocks placement.
func transfer_records(doc:Dictionary,target:Dictionary,bytes:PackedByteArray,transfer:Dictionary,anchor:Vector2i,removed:Array=[])->Dictionary:
 var records:=valid(doc,target,bytes,state)
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return records
 for p:Vector2i in removed:records.erase(p)
 var cells:=rows(doc,"blank_cells");var refs:=rows(doc,"borrowed_tiles");var layout:=C.Blank.layout(doc,target)
 for relative:Vector2i in transfer.get("points",[]):
  var p:=anchor+relative;records.erase(p)
  var incoming:Dictionary=transfer.get("records",{}).get(relative,{})
  if incoming.is_empty():continue
  incoming=shifted_record(incoming,anchor)
  var id:=identity(cells,refs,layout,bytes,p)
  if not id.is_empty() and id==incoming.applied:records[p]=incoming
 return records
