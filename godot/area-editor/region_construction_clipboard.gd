extends RefCounted
## Exact semantic construction clipboard; sparse masks are kept as masks.
## No native bundle or assets escape capture. All source references resolve
## again through the normal compiler on paste.
const C:=preload("res://area_codec.gd")
const PF:=preload("res://construction_prefab.gd")
const R:=preload("res://scene_records.gd")
const ROOM:=preload("res://room_builder.gd")
const ROWS:=["borrowed_tiles","wall_tiles","composites","source_effect_refs","source_walk_cells"]
const AXES:=[Vector2i.RIGHT,Vector2i.DOWN]

static func contains(points:Dictionary,footprint:Dictionary)->Dictionary:
 var hit:=false;var full:=true
 for p:Vector2i in footprint:
  hit=hit or points.has(p);full=full and points.has(p)
 return {"hit":hit,"full":full}

static func wall_points(row:Dictionary)->Dictionary:
 var p:=PF.pos(row)
 return {p:true,p+(Vector2i.RIGHT if int(row.side)==2 else Vector2i.DOWN):true}

static func width_points(row:Dictionary)->Dictionary:
 return PF.rect_cells(Rect2i(int(row.dx),int(row.dy),int(row.w),int(row.h)))

static func source_walk_groups(rows:Array)->Array:
 var by_position:Dictionary={};var visited:Dictionary={};var groups:Array=[]
 for row in rows:by_position[PF.pos(row)]=row
 for start in by_position:
  if visited.has(start):continue
  var queue:Array=[start];var group:Dictionary={};var first:Dictionary=by_position[start]
  var shift:Vector2i=start-Vector2i(first.sx,first.sy)
  while not queue.is_empty():
   var p:Vector2i=queue.pop_back()
   if visited.has(p):continue
   var row:Dictionary=by_position.get(p,{})
   if row.is_empty() or int(row.area)!=int(first.area) or row.source_sha256!=first.source_sha256 or int(row.z)!=int(first.z) or p-Vector2i(row.sx,row.sy)!=shift:continue
   visited[p]=true;group[p]=true
   for d in [Vector2i.LEFT,Vector2i.RIGHT,Vector2i.UP,Vector2i.DOWN]:queue.append(p+d)
  groups.append(group)
 return groups

static func edge(layout:Dictionary,p:Vector2i,east:bool)->bool:
 return R.edge(layout.bundle,int(layout.width),int(layout.height),p.x,p.y,east)

static func capture(doc:Dictionary,source:Dictionary,selected:Array[Vector2i])->Dictionary:
 if selected.is_empty() or selected.size()>4096:return C.fail("Select up to 4096 cells.")
 var m:=C.materialize(doc,source)
 if not m.ok:return m
 var layout:=C.Blank.layout(doc,source);layout.bundle=m.bundle
 var points:Dictionary={};var low:=selected[0]
 for p in selected:
  if p.x<1 or p.y<1 or p.x>=int(layout.width)-1 or p.y>=int(layout.height)-1:return C.fail("Selection crosses the native interior border.")
  points[p]=true;low=low.min(p)
 var exported:Dictionary={};var props:Array=[];var effects:Array=[]
 for row in doc.composites:
  var proof:=PF.footprint(row,source.media_root)
  if not proof.ok:return proof
  var hit:=contains(points,proof.points)
  if hit.hit and not hit.full:return C.fail("Select the complete object footprint: "+str(row.template.name))
  if hit.hit:props.append(PF.relrow(row,-low))
 for row in doc.get("source_effect_refs",[]):
  var proof:=PF.effect_footprint(row,source.media_root)
  if not proof.ok:return proof
  var hit:=contains(points,proof.points)
  if hit.hit and not hit.full:return C.fail("Select the complete source effect/native model sweep.")
  if hit.hit:effects.append(PF.relrow(row,-low))
 exported.composites=props;exported.source_effect_refs=effects
 for row in doc.get("wall_tiles",[]):
  var hit:=contains(points,wall_points(row))
  if hit.hit and not hit.full:return C.fail("Select both sides of the native retaining edge.")
  if hit.hit:
   if not exported.has("wall_tiles"):exported.wall_tiles=[]
   exported.wall_tiles.append(PF.relrow(row,-low))
 for group in source_walk_groups(doc.get("source_walk_cells",[])):
  var hit:=contains(points,group)
  if hit.hit and not hit.full:return C.fail("Select the complete connected source traversal group.")
 for row in doc.get("source_walk_cells",[]):
  if points.has(PF.pos(row)):
   if not exported.has("source_walk_cells"):exported.source_walk_cells=[]
   exported.source_walk_cells.append(PF.relrow(row,-low))
 for row in doc.get("source_width_regions",[]):
  var hit:=contains(points,width_points(row))
  if hit.hit and not hit.full:return C.fail("Select the full source collision-width region.")
  if hit.hit:
   if not exported.has("source_width_regions"):exported.source_width_regions=[]
   var ref:Dictionary=row.duplicate(true);ref.dx=int(ref.dx)-low.x;ref.dy=int(ref.dy)-low.y;exported.source_width_regions.append(ref)
 # Rendered height edges are indivisible even if an author has not yet
 # assigned the wall art. A selection cannot silently clip the high face.
 for p:Vector2i in points:
  for d:Vector2i in AXES:
   var east:=d==Vector2i.RIGHT
   if edge(layout,p,east) and not points.has(p+d):return C.fail("Select both sides of the rendered retaining edge.")
   if edge(layout,p-d,east) and not points.has(p-d):return C.fail("Select both sides of the rendered retaining edge.")
 # Gameplay/navigation is not copied; do not misrepresent special native
 # trigger codes as ordinary open ground.
 for row in doc.get("new_exits",[]):
  if points.has(PF.pos(row)):return C.fail("Exclude authored exit triggers from the copied construction.")
 for row in doc.get("interactions",[]):
  if points.has(PF.pos(row)):return C.fail("Exclude authored interactions from the copied construction.")
 var authored:Dictionary={};var borrowed:Dictionary={}
 for row in doc.blank_cells:authored[PF.pos(row)]=row
 for row in doc.get("borrowed_tiles",[]):borrowed[PF.pos(row)]=row
 var cells:Array=[];var terrain:Array=[];var walk:Array=exported.get("source_walk_cells",[])
 for p:Vector2i in points:
  var c:=C.cell(layout,p.x,p.y)
  var floor:Dictionary=authored.get(p,{})
  if bool(c.tile)!=not floor.is_empty():return C.fail("Selected rendered floor has no authored terrain record.")
  if int(c.code) not in [0,0x10,0x40] and not walk.any(func(row):return PF.pos(row)==p-low):return C.fail("Selected special collision needs its complete source traversal proof.")
  var snap:Dictionary={"rel":p-low,"corners":c.corners,"code":int(c.code),"edges":[edge(layout,p,false),edge(layout,p,true)],"floor":{}}
  if not floor.is_empty():
   snap.floor=PF.relrow(floor,-low)
   if borrowed.has(p):snap.borrow=PF.relrow(borrowed[p],-low)
   cells.append(snap)
  terrain.append(snap)
 if cells.is_empty():return C.fail("Selection contains no rendered floors.")
 return {"ok":true,"construction":true,"source_area":source.area,"source_sha256":source.source_sha256,"cells":cells,"terrain":terrain,"props":props,"records":exported,"native_steps":doc.get("native_steps",false),"effects":effects.size(),"walls":exported.get("wall_tiles",[]).size(),"walk":walk.size(),"width":exported.get("source_width_regions",[]).size()}

static func protect(doc:Dictionary,source:Dictionary,points:Dictionary)->Dictionary:
 if ROOM._protected(doc,points):return C.fail("Paste overlaps existing construction, navigation, actor or interaction.")
 for row in doc.composites:
  var f:=PF.footprint(row,source.media_root)
  if not f.ok:return f
  if not doc.get("design_override",false) and contains(points,f.points).hit:return C.fail("Paste overlaps an existing whole object.")
 for row in doc.get("source_effect_refs",[]):
  var f:=PF.effect_footprint(row,source.media_root)
  if not f.ok:return f
  if contains(points,f.points).hit:return C.fail("Paste overlaps an existing complete source effect or model sweep.")
 for row in doc.get("wall_tiles",[]):
  if contains(points,wall_points(row)).hit:return C.fail("Paste overlaps an existing retaining edge.")
 return {"ok":true}

static func paste(doc:Dictionary,source:Dictionary,clip:Dictionary,anchor:Vector2i)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Construction clipboard requires an authored custom AREA200 draft.")
 if clip.source_sha256!=source.source_sha256:return C.fail("Clipboard carrier media fingerprint changed.")
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var old:=C.Blank.layout(doc,source);old.bundle=before.bundle
 var points:Dictionary={}
 for row in clip.terrain:
  var p:Vector2i=anchor+row.rel
  if p.x<1 or p.y<1 or p.x>=int(old.width)-1 or p.y>=int(old.height)-1 or points.has(p):return C.fail("Clipboard would cross the native border or contain a duplicate cell.")
  points[p]=true
 var guarded:=protect(doc,source,points)
 if not guarded.ok:return guarded
 var terrain_only:=true
 for field in ["wall_tiles","composites","source_effect_refs","source_walk_cells","source_width_regions"]:
  if not clip.records.get(field,[]).is_empty():terrain_only=false
 var candidate:=doc.duplicate(true)
 var cells:Dictionary={};var floors:Dictionary={};var relief:Dictionary={}
 for row in candidate.blank_cells:cells[PF.pos(row)]=row
 for row in candidate.get("borrowed_tiles",[]):floors[PF.pos(row)]=row
 for row in candidate.get("corner_cells",[]):relief[PF.pos(row)]=row
 var base:=int(doc.get("base_height",0));var void_z:=int(doc.get("void_height",base))
 if doc.has("elevations") or doc.has("terraces"):
  for y in range(1,int(old.height)-1):
   for x in range(1,int(old.width)-1):
    var c:=C.cell(old,x,y);var z:int=base if c.tile else void_z
    if c.corners!=[z,z,z,z]:relief[Vector2i(x,y)]={"x":x,"y":y,"corners":c.corners}
 candidate.erase("elevations");candidate.erase("terraces")
 for row in clip.terrain:
  var p:Vector2i=anchor+row.rel
  if row.floor.is_empty() and cells.has(p):return C.fail("Selected void needs an empty destination; no existing floor is silently removed.")
  if not row.floor.is_empty():cells[p]=PF.relrow(row.floor,anchor)
  else:cells.erase(p)
  if row.has("borrow"):floors[p]=PF.relrow(row.borrow,anchor)
  else:floors.erase(p)
  var z:int=base if not row.floor.is_empty() else void_z
  if row.corners==[z,z,z,z]:relief.erase(p)
  else:relief[p]={"x":p.x,"y":p.y,"corners":row.corners.duplicate()}
 candidate.blank_cells=cells.values()
 if floors.is_empty():candidate.erase("borrowed_tiles")
 else:candidate.borrowed_tiles=floors.values()
 for field in ["wall_tiles","composites","source_effect_refs","source_walk_cells"]:
  var rows:Array=candidate.get(field,[]).duplicate(true)
  for row in clip.records.get(field,[]):
   if not points.has(anchor+PF.pos(row)):return C.fail("Clipboard contains a record outside its selected cells.")
   var translated:=PF.relrow(row,anchor)
   if field=="wall_tiles" and not contains(points,wall_points(translated)).full:return C.fail("Clipboard contains a clipped retaining edge.")
   rows.append(translated)
  if not rows.is_empty() or field=="composites":candidate[field]=rows
  else:candidate.erase(field)
 for row in clip.records.get("source_width_regions",[]):
  var ref:Dictionary=row.duplicate(true);ref.dx=int(ref.dx)+anchor.x;ref.dy=int(ref.dy)+anchor.y
  if not contains(points,width_points(ref)).full:return C.fail("Clipboard contains a clipped width region.")
  if not candidate.has("source_width_regions"):candidate.source_width_regions=[]
  candidate.source_width_regions.append(ref)
 if relief.is_empty():candidate.erase("corner_cells");candidate.erase("native_steps")
 else:
  candidate.corner_cells=relief.values()
  if clip.native_steps or doc.get("native_steps",false):candidate.native_steps=true
 C.normalize_schema(candidate)
 var merged:=C.materialize(candidate,source)
 if not merged.ok:return merged
 var new_walls:=maxi(0,int(merged.wall_missing)-int(before.wall_missing))
 var new_seams:=maxi(0,int(merged.relief_unsafe_seams)-int(before.relief_unsafe_seams))
 if not terrain_only and (new_walls>0 or new_seams>0):return C.fail("Paste would introduce unsupported retaining walls or unsafe relief seams. Select a complete surrounding margin.")
 var warning:=""
 if terrain_only and (new_walls>0 or new_seams>0):warning="Draft needs finishing: %d additional unpainted wall edges, %d additional unsafe relief seams."%[new_walls,new_seams]
 var after:=C.Blank.layout(candidate,source);after.bundle=merged.bundle
 for row in clip.terrain:
  var p:Vector2i=anchor+row.rel;var c:=C.cell(after,p.x,p.y)
  if c.corners!=row.corners or int(c.code)!=row.code or bool(c.tile)!=not row.floor.is_empty():return C.fail("Paste could not preserve selected terrain and collision exactly.")
  if not terrain_only and [edge(after,p,false),edge(after,p,true)]!=row.edges:return C.fail("Paste would change the selected retaining-edge geometry.")
  for d:Vector2i in AXES:
   var outside:=p-d
   if not terrain_only and not points.has(outside) and outside.x>=0 and outside.y>=0 and edge(old,outside,d==Vector2i.RIGHT)!=edge(after,outside,d==Vector2i.RIGHT):return C.fail("Paste would alter an outside retaining edge.")
 # Verify complete resulting object and effect footprints stay within the mask,
 # including all native model sweeps and static grouped references.
 for row in clip.records.get("composites",[]):
  var f:=PF.footprint(PF.relrow(row,anchor),source.media_root)
  if not f.ok or not contains(points,f.points).full:return C.fail("Clipboard contains a clipped whole object.")
 for row in clip.records.get("source_effect_refs",[]):
  var f:=PF.effect_footprint(PF.relrow(row,anchor),source.media_root)
  if not f.ok or not contains(points,f.points).full:return C.fail("Clipboard contains a clipped source effect.")
 if not candidate.spawn.is_empty():
  var x2:=int(candidate.spawn.x2);var y2:=int(candidate.spawn.y2)
  if not C.Blank.reach_zero(merged.width_table,merged.bundle[0],merged.bundle[1],x2,y2) or not C.Blank.reach_zero(merged.width_table,merged.bundle[0],merged.bundle[1],x2+2,y2):return C.fail("Paste blocks an ONLINE spawn position.")
 return {"ok":true,"warning":warning,"document":C.canonical(candidate),"bundle":merged.bundle,"cells":clip.cells.size(),"props":clip.records.get("composites",[]).size(),"effects":clip.records.get("source_effect_refs",[]).size(),"walls":clip.records.get("wall_tiles",[]).size(),"walk":clip.records.get("source_walk_cells",[]).size(),"width":clip.records.get("source_width_regions",[]).size()}

# Remove the exact selected mask from an authored draft. Capture first, so
# partial walls, swept models and source traversal regions cannot be cut.
# No world/session data is copied or removed.
static func extract(doc:Dictionary,source:Dictionary,selected:Array[Vector2i])->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Region cut, move and delete require an authored custom AREA200 draft.")
 var clip:=capture(doc,source,selected)
 if not clip.ok:return clip
 var points:Dictionary={}
 for p in selected:points[p]=true
 var low:=selected[0]
 for p in selected:low=low.min(p)
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var old:=C.Blank.layout(doc,source);old.bundle=before.bundle
 var candidate:=doc.duplicate(true)
 # Only records proven wholly contained by capture can disappear.
 for field in ["wall_tiles","composites","source_effect_refs","source_walk_cells"]:
  var rows:Array=candidate.get(field,[]).duplicate(true)
  for row in clip.records.get(field,[]):
   var absolute:=PF.relrow(row,low)
   if not rows.has(absolute):return C.fail("Selected construction changed before extraction.")
   rows.erase(absolute)
  if not rows.is_empty() or field=="composites":candidate[field]=rows
  else:candidate.erase(field)
 var widths:Array=candidate.get("source_width_regions",[]).duplicate(true)
 for row in clip.records.get("source_width_regions",[]):
  var ref:Dictionary=row.duplicate(true);ref.dx=int(ref.dx)+low.x;ref.dy=int(ref.dy)+low.y
  if not widths.has(ref):return C.fail("Selected collision-width proof changed before extraction.")
  widths.erase(ref)
 if widths.is_empty():candidate.erase("source_width_regions")
 else:candidate.source_width_regions=widths
 var guard:=protect(candidate,source,points)
 if not guard.ok:return C.fail("Selection overlaps protected navigation, actor, spawn or remaining construction.")
 # Freeze all other relief before removing any legacy shared elevations.
 var base:=int(doc.get("base_height",0));var void_z:=int(doc.get("void_height",base))
 var relief:Dictionary={}
 for row in candidate.get("corner_cells",[]):relief[PF.pos(row)]=row
 if doc.has("elevations") or doc.has("terraces"):
  for y in range(1,int(old.height)-1):
   for x in range(1,int(old.width)-1):
    var c:=C.cell(old,x,y);var z:int=base if c.tile else void_z
    if c.corners!=[z,z,z,z]:relief[Vector2i(x,y)]={"x":x,"y":y,"corners":c.corners}
 candidate.erase("elevations");candidate.erase("terraces")
 for p in points:relief.erase(p)
 if relief.is_empty():candidate.erase("corner_cells");candidate.erase("native_steps")
 else:candidate.corner_cells=relief.values()
 for field in ["blank_cells","borrowed_tiles"]:
  var rows:Array=candidate.get(field,[]).filter(func(row):return not points.has(PF.pos(row)))
  if not rows.is_empty() or field=="blank_cells":candidate[field]=rows
  else:candidate.erase(field)
 C.normalize_schema(candidate)
 var merged:=C.materialize(candidate,source)
 if not merged.ok:return merged
 var after:=C.Blank.layout(candidate,source);after.bundle=merged.bundle
 for y in range(int(old.height)):
  for x in range(int(old.width)):
   var p:=Vector2i(x,y);var c:=C.cell(after,x,y)
   if points.has(p):
    if c.tile or c.code!=0x10 or c.corners!=[void_z,void_z,void_z,void_z]:return C.fail("Selected cells did not become empty nonwalkable space.")
   else:
    var a:=C.cell(old,x,y)
    if bool(a.tile)!=bool(c.tile) or a.corners!=c.corners or a.code!=c.code:return C.fail("Extraction would change unrelated terrain or navigation.")
 if not candidate.spawn.is_empty():
  var sx:=int(candidate.spawn.x2);var sy:=int(candidate.spawn.y2)
  if not C.Blank.reach_zero(merged.width_table,merged.bundle[0],merged.bundle[1],sx,sy) or not C.Blank.reach_zero(merged.width_table,merged.bundle[0],merged.bundle[1],sx+2,sy):return C.fail("Extraction blocks an ONLINE spawn position.")
 var new_walls:=maxi(0,int(merged.wall_missing)-int(before.wall_missing))
 var new_seams:=maxi(0,int(merged.relief_unsafe_seams)-int(before.relief_unsafe_seams))
 var warning:=""
 if new_walls>0 or new_seams>0:warning="Draft needs finishing: %d additional unpainted wall edges, %d additional unsafe relief seams."%[new_walls,new_seams]
 return {"ok":true,"document":C.canonical(candidate),"bundle":merged.bundle,"clip":clip,"anchor":low,"warning":warning,"cells":clip.cells.size(),"props":clip.props.size(),"walls":clip.walls,"effects":clip.effects,"walk":clip.walk,"width":clip.width}

static func move_region(doc:Dictionary,source:Dictionary,selected:Array[Vector2i],anchor:Vector2i)->Dictionary:
 var cut:=extract(doc,source,selected)
 if not cut.ok:return cut
 if anchor==cut.anchor:return {"ok":true,"document":doc,"warning":"","cells":cut.cells,"props":cut.props,"walls":cut.walls,"effects":cut.effects}
 var placed:=paste(cut.document,source,cut.clip,anchor)
 if not placed.ok:return placed
 var warnings:Array=[]
 for warning in [cut.warning,placed.warning]:
  if not str(warning).is_empty():warnings.append(warning)
 placed.warning=" ".join(warnings)
 return placed
