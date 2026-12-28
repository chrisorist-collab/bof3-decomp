extends RefCounted
## Read-only authoring and activation-readiness inspection. Never changes
## authored geometry or treats an artistic warning as a save prohibition.
const C:=preload("res://area_codec.gd")
const R:=preload("res://scene_records.gd")
const NO_CELL:=Vector2i(-1,-1)
static func row(rows:Array,kind:String,severity:String,p:Vector2i,message:String,fix:String)->void:
 rows.append({"kind":kind,"severity":severity,"cell":p,"message":message,"fix":fix})
static func point(v:Dictionary)->Vector2i:
 return Vector2i(int(v.get("x",-1)),int(v.get("y",-1)))
static func half_point(v:Dictionary)->Vector2i:
 return Vector2i(floori(float(v.get("x2",-2))/2),floori(float(v.get("y2",-2))/2))
static func reference_errors(doc:Dictionary,source:Dictionary,rows:Array)->void:
 var donors:Dictionary={};var inventory:Dictionary={}
 for key in ["borrowed_tiles","wall_tiles","source_actor_refs","source_effect_refs"]:
  var refs:Variant=doc.get(key,[])
  if not refs is Array:continue
  for ref in refs:
   if not ref is Dictionary:continue
   var p:=half_point(ref) if key=="source_actor_refs" else point(ref)
   var area:int=ref.get("area",-1)
   if area<0 or area>=200:
    row(rows,"source_reference","Error",p,"Invalid native source AREA.","Choose an original AREA000–199 reference.");continue
   if not donors.has(area):
    donors[area]=C.read_original(source.media_root,area)
   var donor:Dictionary=donors[area]
   if not donor.ok or str(donor.get("source_sha256",""))!=str(ref.get("source_sha256","")):
    row(rows,"source_reference","Error",p,"AREA%03d reference is missing or has a different fingerprint."%area,"Select compatible original media or replace this reference with a verified palette item.");continue
   if key not in ["borrowed_tiles","wall_tiles"]:continue
   if key=="borrowed_tiles" and ref.has("blend") and load("res://cross_area_blend.gd").image(source.media_root,ref)==null:
    row(rows,"source_reference","Error",p,"Opaque cross-AREA blend source or shape proof is invalid.","Clear the blend at this cell or choose verified original donor materials.");continue
   if not inventory.has(area):
    var inv:Dictionary={}
    for tile in C.Paint.inventory(donor):inv[Vector2i(1,int(donor.tiles)+4*int(tile))]=true
    for a:Dictionary in preload("res://asset_inventory.gd").build(donor):
     if int(a.category)==2:inv[Vector2i(2,int(a.offset))]=true
    inventory[area]=inv
   var category:=1 if key=="borrowed_tiles" else 2;var off:int=ref.get("offset",-1)
   if not inventory[area].has(Vector2i(category,off)) and not ref.get("suppressed",false):
    row(rows,"source_reference","Error",p,"AREA%03d descriptor 0x%X is not a verified %s reference."%[area,off,"floor" if category==1 else "wall"],"Repaint this cell or edge using the intended verified source material.")
static func collect(doc:Dictionary,source:Dictionary,compiled:Dictionary,marks:Dictionary={})->Dictionary:
 var rows:Array=[];var budgets:Array=[];var blank:bool=int(doc.get("version",0))>=7
 if not compiled.get("ok",false):
  row(rows,"compile","Error",NO_CELL,str(compiled.get("error","Native authoring validation failed.")),"Correct the incompatible document or source reference; no changes were made.")
  if source.get("ok",false):reference_errors(doc,source,rows)
  return {"ok":false,"rows":rows,"budgets":budgets,"summary":"Authoring validation failed. Inspect the error details."}
 var layout:=C.Blank.layout(doc,source) if blank else source.duplicate()
 layout.bundle=compiled.bundle
 var w:int=layout.width;var h:int=layout.height
 budgets.append("Map: %d × %d (%d cells%s)"%[w,h,w*h," / %d"%C.Blank.max_cells(doc,source) if blank else ""])
 budgets.append("Native map bytes: %d / %d"%[compiled.bundle.size(),C.MAX_MAP_BYTES])
 var materials:int=compiled.get("borrowed",[]).size()
 budgets.append("Borrowed material IDs: %d / %d"%[materials,C.Blank.IDs.material_capacity(int(doc.target_area))])
 if blank:
  budgets.append("Source surfaces: %d / %d"%[compiled.get("borrowed_floors",[]).size(),mini(3*w*h,C.MAX_CUSTOM_SURFACES if int(doc.target_area)==200 else C.MAX_BORROWED_FLOORS)])
  budgets.append("Placed structures/effects: %d / %d"%[doc.get("composites",[]).size()+doc.get("source_effect_refs",[]).size(),C.Blank.max_objects(doc)])
  budgets.append("Floors: %d | Exits: %d | Actor refs: %d"%[doc.blank_cells.size(),doc.new_exits.size(),doc.get("source_actor_refs",[]).size()])
 for p:Vector2i in marks:
  var msg:String=str(marks[p])
  var fix:="Review the cell, or keep your intended design."
  if msg.contains("Steep"):fix="Consider a graded ramp or mark the land as solid; intentional source-style relief may be kept."
  elif msg.contains("seam"):fix="Inspect neighboring corner heights; weld or use a retaining transition if needed."
  elif msg.contains("Overlapping"):fix="Inspect the placed objects and their footprints; overlap may be intentional."
  elif msg.contains("foundation"):fix="Use Level ground & place, or preserve the authored slope."
  elif msg.contains("spawn"):fix="Choose an open painted spawn cell and set spawn again."
  row(rows,"construction","Advisory",p,msg,fix)
 if blank:
  var refs:Dictionary={}
  for r:Dictionary in doc.get("wall_tiles",[]):refs[Vector3i(r.x,r.y,r.side)]=true
  var walls:=0;var bytes:PackedByteArray=compiled.bundle
  for y in range(1,h-1):
   for x in range(1,w-1):
    if not bytes.decode_u16(int(layout.grid)+2*(y*w+x)):continue
    for side in [1,2]:
     if R.edge(bytes,w,h,x,y,side==2) and not refs.has(Vector3i(x,y,side)):
      walls+=1
      row(rows,"missing_wall","Advisory",Vector2i(x,y),"Untextured %s descending edge."%("south" if side==1 else "east"),"Use the native wall/cliff texture tool or intentionally retain the untextured edge.")
  if walls!=int(compiled.get("wall_missing",0)):
   row(rows,"missing_wall","Advisory",NO_CELL,"Compiler reports %d missing wall sides; %d interior edges located."%[compiled.get("wall_missing",0),walls],"Review the boundary profiles and native wall references.")
  if int(compiled.get("relief_unsafe_seams",0))>0:
   row(rows,"seams","Advisory",NO_CELL,"%d unresolved walkable relief seams reported by the compiler."%compiled.relief_unsafe_seams,"Review the highlighted terrain seams; native runtime entry qualification is separate.")
  var width:PackedByteArray=compiled.get("width_table",PackedByteArray())
  if doc.spawn.is_empty():
   row(rows,"spawn","Readiness",NO_CELL,"No authored spawn yet.","Choose an open floor using Set blank spawn. A draft may be saved without it.")
  else:
   var p:=half_point(doc.spawn)
   if not C.exit_destination(bytes,int(doc.spawn.x2),int(doc.spawn.y2)):
    row(rows,"spawn","Readiness",p,"Spawn footprint is not entirely open floor.","Move spawn to an open, painted location before native entry.")
   elif not width.is_empty() and not C.Blank.reach_zero(width,w,h,int(doc.spawn.x2),int(doc.spawn.y2)):
    row(rows,"spawn","Readiness",p,"Spawn has no verified native reach-width clearance.","Review its surrounding collision and exact entry footprint.")
  if doc.new_exits.is_empty():row(rows,"exits","Readiness",NO_CELL,"No authored exit yet.","Use Set blank exit to associate an open approach with a native destination, if this map needs travel.")
  if int(compiled.get("pending_self_gates",0))>0:
   var pending:=0
   for r in doc.new_exits:
    for link:Dictionary in C.Blank.exit_destinations(r):
     if int(link.area)==int(doc.target_area) and link.get("gate",{}).has("source_exit"):
      var proof:=C.source_gate_row(source.media_root,link)
      if not proof.ok:continue
      var original_open:=C.exit_destination(proof.source.bundle,int(link.x2),int(link.y2))
      var outward:=Vector2i(link.x2,link.y2)
      if not original_open:outward+=2*[Vector2i.UP,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.LEFT][(int(link.facing)&7)/2]
      if original_open!=C.exit_destination(bytes,int(link.x2),int(link.y2)) or not C.original_exit_destination(source.media_root,link,bytes) or not C.source_gate_arrival_reach(bytes,width,w,h,outward,int(link.facing)&7,not original_open):
       pending+=1
       row(rows,"self_gate","Readiness",half_point(link),"Source self-gate arrival needs review.","Inspect original source arrival and outward clearance; exact activation is a separate native qualification.")
   if pending!=int(compiled.pending_self_gates):
    row(rows,"self_gate","Readiness",NO_CELL,"%d source self-gates pending; %d locations identified."%[compiled.pending_self_gates,pending],"Inspect verified source gate arrivals and clearance.")
  # An intentional room island is allowed. This is a conservative simple
  # geometric graph of ordinary C0/00 floor, not native pathfinding.
  var groups:=components(layout)
  if groups.size()>1:
   var largest:int=groups[0].cells
   for g:Dictionary in groups.slice(1):
    row(rows,"floor_island","Advisory",g.cell,"%d ordinary-floor cells lie outside the largest geometric island (%d cells)."%[g.cells,largest],"Check intended access by paths, gates or ladders. This diagnostic is not a native movement verdict.")
  if compiled.get("custom_blends",false):row(rows,"custom_blends","Info",NO_CELL,"Opaque cross-AREA terrain uses custom-only native rendering.","Original AREA rendering stays unchanged. Native contact and tree shade are supported when witnessed.")
  if compiled.get("editor_only_triple",false):row(rows,"custom_triple","Info",NO_CELL,"Three-source opaque terrain has custom-only native rendering.","Native contact and tree shade substitute only verified source colors; unsupported shade leaves the original art unchanged.")
  var unsupported:=[["editor_only_construction","Custom authored mesh"],["editor_only_rotation","Rotating source geometry"],["editor_only_height_layer","Secondary height layer"],["editor_only_actors","Source actor placements"]]
  for item in unsupported:
   if compiled.get(item[0],false):
    row(rows,"runtime_feature","Readiness",NO_CELL,item[1]+" is currently standalone-editor-qualified only.","Save the design normally. Native runtime activation of this feature needs its own qualification.")
  if doc.get("artistic_override",false):
   row(rows,"artistic","Info",NO_CELL,"Artistic override is enabled for this draft.","Warnings remain advisory. This scan will not alter or restrict your design.")
 else:
  row(rows,"retail","Info",NO_CELL,"Original source records remain source-owned.","Use the flag and native reference views to inspect original behavior; this scan is not a complete scenario simulation.")
  if compiled.get("editor_only_paint",false):row(rows,"runtime_feature","Readiness",NO_CELL,"Manual terrain art is standalone-editor-qualified only.","Save the design normally. Native runtime activation needs separate qualification.")
 var ordered:=[ "Error","Readiness","Advisory","Info" ]
 rows.sort_custom(func(a,b):
  var ar:int=ordered.find(a.severity);var br:int=ordered.find(b.severity)
  if ar!=br:return ar<br
  if a.kind!=b.kind:return a.kind<b.kind
  return a.cell.y<b.cell.y or (a.cell.y==b.cell.y and a.cell.x<b.cell.x))
 return {"ok":true,"rows":rows,"budgets":budgets,"summary":"Reference-only authoring is valid. Native activation and multiplayer playability are separate."}
static func components(layout:Dictionary)->Array:
 var bytes:PackedByteArray=layout.bundle;var w:int=layout.width;var h:int=layout.height
 var remain:Dictionary={}
 for y in range(1,h-1):
  for x in range(1,w-1):
   var i:=y*w+x
   if bytes.decode_u16(int(layout.grid)+2*i) and bytes[int(layout.code)+i] in [0,0xc0]:remain[Vector2i(x,y)]=true
 var result:Array=[]
 for first:Vector2i in remain.keys():
  if not remain.has(first):continue
  remain.erase(first);var queue:Array[Vector2i]=[first];var index:=0
  while index<queue.size():
   var p:Vector2i=queue[index];index+=1
   for d:Vector2i in [Vector2i.RIGHT,Vector2i.DOWN,Vector2i.LEFT,Vector2i.UP]:
    var q:=p+d
    if not remain.has(q):continue
    var a:=p;var b:=q
    if d.x<0 or d.y<0:a=q;b=p
    var i:=a.y*w+a.x;var j:=b.y*w+b.x
    var ks:Array=[1,3] if d.x else [2,3]
    if absi(bytes.decode_s8(48+4*i+ks[0])-bytes.decode_s8(48+4*j))>8 or absi(bytes.decode_s8(48+4*i+ks[1])-bytes.decode_s8(48+4*j+(2 if d.x else 1)))>8:continue
    remain.erase(q);queue.append(q)
  result.append({"cell":first,"cells":queue.size()})
 result.sort_custom(func(a,b):return a.cells>b.cells)
 return result
