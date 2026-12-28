extends RefCounted
## Persistent semantic construction regions. The embedded mini-draft is a
## validated reference-only map, not a copied native AREA bundle.
const C:=preload("res://area_codec.gd")
const Intent:=preload("res://native_ground_intent.gd")
const D:=preload("res://composite_document.gd")
const M:=preload("res://native_mesh.gd")
const CN:=preload("res://composite_native.gd")
const R:=preload("res://scene_records.gd")
const WallTurn:=preload("res://prefab_wall_rotation.gd")
const FORMAT:="BOF3-CONSTRUCTION-PREFAB"
const EXTENSION:=".bof3prefab.json"
const ROWS=["blank_cells","borrowed_tiles","wall_tiles","corner_cells","composites","source_walk_cells","source_effect_refs"]
const OPTIONAL=["borrowed_tiles","wall_tiles","corner_cells","source_walk_cells","source_effect_refs","source_width_regions","native_steps","base_height","void_height"]

static func pos(row:Dictionary)->Vector2i:return Vector2i(int(row.x),int(row.y))
static func reverse_count(doc:Dictionary)->int:return doc.get("composites",[]).filter(WallTurn.is_generated).size()
static func relrow(row:Dictionary,delta:Vector2i)->Dictionary:
 var r:=row.duplicate(true);r.x=int(row.x)+delta.x;r.y=int(row.y)+delta.y;return r
static func rect_cells(rect:Rect2i)->Dictionary:
 var points:Dictionary={}
 for y in range(rect.position.y,rect.end.y):
  for x in range(rect.position.x,rect.end.x):points[Vector2i(x,y)]=true
 return points

static func footprint(row:Dictionary,media:String)->Dictionary:
 var t:Dictionary=row.template;var anchor:=pos(row);var facing:=int(t.facing)
 var valid:=D.validate(t,media)
 if not valid.ok:return valid
 var points:Dictionary={anchor:true}
 for p in CN.authored_cells(t):points[anchor+M.rotate_xy(p,facing)]=true
 for part in valid.resolved:
  if part.has("mesh_face"):
   var placed:=M.place_face(part.mesh_face,valid.mesh_layout,anchor,facing,0)
   if placed.is_empty():return C.fail("A selected structure has an invalid native face.")
   points[placed.cell]=true
   var low:=Vector2i(2147483647,2147483647);var high:=Vector2i(-2147483647,-2147483647)
   for v:Vector3i in placed.world:
    low=low.min(Vector2i(v.x,v.y));high=high.max(Vector2i(v.x,v.y))
   var first:=Vector2i(floori(float(low.x)/64),floori(float(low.y)/64))
   var last:=Vector2i(maxi(first.x,ceili(float(high.x)/64)-1),maxi(first.y,ceili(float(high.y)/64)-1))
   for y in range(first.y,last.y+1):
    for x in range(first.x,last.x+1):points[Vector2i(x,y)]=true
  elif t.get("vegetation",false):
   var fr:Dictionary=part.fragment;var old:Dictionary=part.source
   var storage:Vector2i=fr.get("cell",anchor+Vector2i.RIGHT)
   var origin:Vector2i=fr.get("anchor",storage)
   var op:int=old.bundle[int(part.piece.offset)+3]
   # Legacy palette plant cell is its physical anchor, not storage.
   var r:Dictionary={"op":op,"offset":int(part.piece.offset),"end":int(part.piece.offset)+4,"x":origin.x+1,"y":origin.y}
   points[anchor+Vector2i.RIGHT]=true
   for q in R.quads(old,r):
    var lo:=Vector2(INF,INF);var hi:=Vector2(-INF,-INF)
    for v:Vector3 in q.vertices:
     var xy:=Vector2(v.x-origin.x,v.y-origin.y);lo=lo.min(xy);hi=hi.max(xy)
    var first:=Vector2i(lo.floor());var last:=Vector2i(hi.ceil())-Vector2i.ONE;last=last.max(first)
    for y in range(first.y,last.y+1):
     for x in range(first.x,last.x+1):points[anchor+Vector2i(x,y)]=true
  elif t.has("native_billboard") or t.has("native_side") or t.has("native_vegetation"):
   points[anchor+Vector2i(part.fragment.cell)-Vector2i(part.fragment.anchor)]=true
  else:
   points[anchor+M.DIRECTIONS[facing]*(int(part.piece.x)-int(t.anchor_x))]=true
 return {"ok":true,"points":points}

static func effect_footprint(ref:Dictionary,media:String)->Dictionary:
 var donor:=C.read_original(media,int(ref.area))
 if not donor.ok or donor.source_sha256!=ref.source_sha256:return C.fail("Prefab effect source fingerprint changed.")
 var anchor:=pos(ref);var points:Dictionary={anchor:true}
 for r in R.scan(donor).records:
  if int(r.offset)!=int(ref.offset):continue
  var effect:=preload("res://scene_effects.gd").describe(donor,r)
  if not effect.ok:return effect
  if effect.kind=="flat":
   if int(effect.mask)&2:points[anchor+Vector2i.DOWN]=true
   if int(effect.mask)&4:points[anchor+Vector2i.RIGHT]=true
  elif effect.kind=="plume":points[anchor+Vector2i.LEFT]=true
  elif effect.kind=="rotation":
   # Opcode 34 is a native rotating model, not a Gouraud quad stream.
   # Preserve the union of exact full-cycle bounds and storage anchors.
   var model_rows:Array=[effect]
   if int(effect.period)==1:
    for group in preload("res://moving_fixture_builder.gd").static_list(donor):
     if group.members.any(func(member):return int(member.offset)==int(ref.offset)):
      model_rows=group.members;break
   for member in model_rows:
    var turn:=int(ref.get("turn",0));var dest:Vector2i=anchor+preload("res://native_rotation.gd").rotate_xy(member.cell-effect.cell,turn)
    points[dest]=true
    var adjusted:=preload("res://scene_effects.gd").oriented(member,turn)
    var low:=Vector2(dest)+Vector2(adjusted.low.x,adjusted.low.y)
    var high:=Vector2(dest)+Vector2(adjusted.high.x,adjusted.high.y)
    var first:=Vector2i(low.floor());var last:=(Vector2i(high.ceil())-Vector2i.ONE).max(first)
    for y in range(first.y,last.y+1):
     for x in range(first.x,last.x+1):points[Vector2i(x,y)]=true
  else:
   for at in range(int(r.offset)+4,int(r.end),32):
    var low:=Vector2(INF,INF);var high:=Vector2(-INF,-INF)
    for j in 4:
     var v:=R.vertex(donor.bundle,at+4*j,anchor.x+0.5,anchor.y+0.5)
     low=low.min(Vector2(v.x,v.y));high=high.max(Vector2(v.x,v.y))
    var first:=Vector2i(low.floor());var last:=Vector2i(high.ceil())-Vector2i.ONE;last=last.max(first)
    for y in range(first.y,last.y+1):
     for x in range(first.x,last.x+1):points[Vector2i(x,y)]=true
  return {"ok":true,"points":points,"kind":effect.kind}
 return C.fail("Prefab source effect record not found.")

static func capture(doc:Dictionary,source:Dictionary,selected:Array[Vector2i],name:String,authored_intent:Dictionary={})->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Select a construction region in an authored custom AREA200 draft.")
 if selected.is_empty():return C.fail("Select an entire rectangular construction region.")
 var low:=selected[0];var high:=selected[0];var mask:Dictionary={}
 for p in selected:low=low.min(p);high=high.max(p);mask[p]=true
 var size:=high-low+Vector2i.ONE;var rect:=Rect2i(low,size);var dims:=C.Blank.dimensions(doc,source)
 if mask.size()!=size.x*size.y:return C.fail("Use a rectangular region for a reusable prefab. Copy region remains available for sparse selections.")
 if low.x<1 or low.y<1 or high.x>=dims.x-1 or high.y>=dims.y-1:return C.fail("Prefab selection must stay inside the native border.")
 var md:=Vector2i(maxi(10,size.x+2),maxi(10,size.y+2))
 if md.x>250 or md.y>250 or md.x*md.y>C.Blank.CUSTOM_MAX_CELLS:return C.fail("Selection exceeds the native custom-map budget.")
 var original:=C.materialize(doc,source)
 if not original.ok:return original
 var layout:=C.Blank.layout(doc,source);layout.bundle=original.bundle
 var mini:=C.Blank.new_document(source,200);mini.dimensions={"width":md.x,"height":md.y}
 for field in ["base_height","void_height"]:
  if doc.has(field):mini[field]=doc[field]
 var shift:=Vector2i.ONE-low
 var floors:Dictionary={}
 for row in doc.blank_cells:
  if rect.has_point(pos(row)):mini.blank_cells.append(relrow(row,shift));floors[pos(row)]=true
 if floors.is_empty():return C.fail("Prefab must contain rendered floors.")
 for field in ["borrowed_tiles","wall_tiles","source_walk_cells","source_effect_refs"]:
  var rows:Array=[]
  for row in doc.get(field,[]):
   var p:=pos(row)
   if field=="source_effect_refs":
    var f:=effect_footprint(row,source.media_root)
    if not f.ok:return f
    var hit:=false;var full:=true
    for at:Vector2i in f.points:hit=hit or rect.has_point(at);full=full and rect.has_point(at)
    if hit and not full:return C.fail("Include the complete source effect or native model sweep footprint.")
   if field=="wall_tiles":
    var next:=p+(Vector2i.DOWN if int(row.side)==1 else Vector2i.RIGHT)
    if rect.has_point(p)!=rect.has_point(next):return C.fail("Include both sides of each retaining edge in the prefab.")
   if rect.has_point(p):rows.append(relrow(row,shift))
  if not rows.is_empty():mini[field]=rows
 var relief:Array=[];var ground:=int(doc.get("base_height",0));var void_z:=int(doc.get("void_height",ground))
 for p:Vector2i in mask:
  var c:=C.cell(layout,p.x,p.y);var z:int=ground if floors.has(p) else void_z
  if c.corners!=[z,z,z,z]:relief.append({"x":p.x+shift.x,"y":p.y+shift.y,"corners":c.corners})
 if not relief.is_empty():
  mini.corner_cells=relief
  if doc.get("native_steps",false):mini.native_steps=true
 for row in doc.composites:
  var f:=footprint(row,source.media_root)
  if not f.ok:return f
  var hit:=false;var complete:=true
  for p:Vector2i in f.points:
   hit=hit or rect.has_point(p);complete=complete and rect.has_point(p)
  if not hit:continue
  if not complete:return C.fail("Include the entire object footprint: "+str(row.template.name))
  mini.composites.append(relrow(row,shift))
 for ref in doc.get("source_width_regions",[]):
  var region:=Rect2i(int(ref.dx),int(ref.dy),int(ref.w),int(ref.h))
  if not rect.intersects(region):continue
  if not rect.encloses(region):return C.fail("Include the full native width reference region.")
  var r:Dictionary=ref.duplicate(true);r.dx=int(ref.dx)+shift.x;r.dy=int(ref.dy)+shift.y
  if not mini.has("source_width_regions"):mini.source_width_regions=[]
  mini.source_width_regions.append(r)
 C.normalize_schema(mini)
 var object:Dictionary={"format":FORMAT,"version":1,"name":name.strip_edges(),"width":size.x,"height":size.y,"document":C.canonical(mini)}
 var checked:=validate(object,source)
 if not checked.ok:return checked
 if not authored_intent.is_empty():
  var transferred:Dictionary={};var verified:=Intent.new().valid(doc,source,original.bundle,authored_intent)
  var cells:=Intent.rows(mini,"blank_cells");var refs:=Intent.rows(mini,"borrowed_tiles");var ml:=C.Blank.layout(mini,source)
  for p:Vector2i in verified:
   if not rect.has_point(p):continue
   var r:=Intent.shifted_record(verified[p],shift);var id:=Intent.identity(cells,refs,ml,checked.materialized.bundle,p+shift)
   if not id.is_empty() and r.applied==id:transferred[p+shift]=r
  _set_intent(object,transferred)
 return {"ok":true,"prefab":object,"floors":mini.blank_cells.size(),"walls":mini.get("wall_tiles",[]).size(),"objects":mini.composites.size()}

static func validate(prefab:Dictionary,source:Dictionary)->Dictionary:
 var fields:=["format","version","name","width","height","document"]
 if not prefab.has_all(fields) or not prefab.keys().all(func(k):return k in fields or k=="terrain_intent") or prefab.format!=FORMAT or prefab.version!=1:return C.fail("Invalid construction prefab schema.")
 if not prefab.name is String or prefab.name.strip_edges().is_empty() or prefab.name.length()>100 or not C.integer(prefab.width,1,248) or not C.integer(prefab.height,1,248) or not prefab.document is Dictionary:return C.fail("Invalid prefab name or dimensions.")
 var doc:Dictionary=prefab.document
 var required:Array=["format","version","serial","target_area","base_area","source_sha256","edits","blank_cells","spawn","new_exits","composites","dimensions"]
 if not doc.has_all(required) or not doc.keys().all(func(key):return key in required or key in OPTIONAL):return C.fail("Prefab may contain only authored construction references, not navigation, actors or scripts.")
 if doc.target_area!=200 or not doc.spawn is Dictionary or not doc.spawn.is_empty() or not doc.new_exits is Array or not doc.new_exits.is_empty() or not doc.edits is Array or not doc.edits.is_empty():return C.fail("Prefab cannot contain spawn, exits or original edits.")
 var rect:=Rect2i(1,1,int(prefab.width),int(prefab.height))
 var dimensions:=C.Blank.dimensions(doc,source)
 if dimensions!=Vector2i(maxi(10,rect.size.x+2),maxi(10,rect.size.y+2)):return C.fail("Invalid prefab mini-draft size.")
 for field in ROWS:
  if doc.has(field):
   if not doc[field] is Array:return C.fail("Invalid prefab record collection.")
   for row in doc[field]:
    if not row is Dictionary or not row.has_all(["x","y"]) or not C.integer(row.x,1,rect.size.x) or not C.integer(row.y,1,rect.size.y):return C.fail("Prefab record lies outside its selection.")
 if doc.blank_cells.is_empty():return C.fail("Prefab contains no painted ground.")
 # Use the normal, authoritative map and composite validators to resolve
 # every source material, object and wall reference from the selected media.
 var merged:=C.materialize(doc,source)
 if not merged.ok:return merged
 if merged.wall_missing>0 or merged.relief_unsafe_seams>0:return C.fail("Prefab has an incomplete retaining edge or unsafe terrain seam. Include a level surrounding margin.")
 for row in doc.get("wall_tiles",[]):
  var next:=pos(row)+(Vector2i.DOWN if int(row.side)==1 else Vector2i.RIGHT)
  if not rect.has_point(next):return C.fail("Prefab does not include both sides of a retaining edge.")
 for row in doc.composites:
  var f:=footprint(row,source.media_root)
  if not f.ok:return f
  for p in f.points:
   if not rect.has_point(p):return C.fail("Prefab contains a partial object footprint.")
 for ref in doc.get("source_effect_refs",[]):
  var f:=effect_footprint(ref,source.media_root)
  if not f.ok:return f
  for p in f.points:
   if not rect.has_point(p):return C.fail("Prefab contains a partial source effect.")
 for ref in doc.get("source_width_regions",[]):
  if not rect.encloses(Rect2i(int(ref.dx),int(ref.dy),int(ref.w),int(ref.h))):return C.fail("Prefab width region exceeds its footprint.")
 var intent:=Intent.recover_verified(doc,source,merged.bundle,prefab.get("terrain_intent",[]))
 for p in intent.keys():
  if not rect.has_point(p):intent.erase(p)
 return {"ok":true,"materialized":merged,"intent":intent}

static func _set_intent(prefab:Dictionary,records:Dictionary)->void:
 if records.is_empty():prefab.erase("terrain_intent")
 else:prefab.terrain_intent=Intent.serialize(records)

## Rotate a cell index about the selection's bounding rectangle. Quarter
## turns are clockwise in the native x/y plane, independent of view orbit.
static func rotate_cell(p:Vector2i,size:Vector2i,turn:int)->Vector2i:
 var q:=p-Vector2i.ONE
 match turn:
  1:q=Vector2i(size.y-1-q.y,q.x)
  2:q=size-Vector2i.ONE-q
  3:q=Vector2i(q.y,size.x-1-q.x)
 return q+Vector2i.ONE

static func rotate_corners(values:Array,turn:int)->Array:
 var result:=values.duplicate()
 for i in turn:result=[result[2],result[0],result[3],result[1]]
 return result

## Use an observed floor descriptor with identical native page, palette,
## brightness, ordering and the desired UV corner permutation. An unchanged
## static image is also valid when its pixels are exactly rotation-symmetric.
static func rotated_floor(donor:Dictionary,offset:int,turn:int,cache:Dictionary)->int:
 var area:=int(donor.area);var key:=Vector3i(area,offset,turn)
 if cache.has(key):return int(cache[key])
 var decoder:Variant=cache.get("decoder"+str(area))
 if decoder==null:
  decoder=preload("res://native_tiles.gd").new(donor);cache["decoder"+str(area)]=decoder
 var inventory:Dictionary=cache.get("inventory"+str(area),{})
 if inventory.is_empty():
  inventory=C.Paint.inventory(donor);cache["inventory"+str(area)]=inventory
 var b:PackedByteArray=donor.bundle;var word:=b.decode_u32(offset)
 # Never substitute a descriptor based on one animation frame. The exact
 # original cap and its palette cycle travel with the UV transform.
 if decoder.has_cycle(word):cache[key]=-1;return -1
 var uv:Array=decoder._uv(word)
 if uv.size()!=4:cache[key]=-1;return -1
 if turn%2 and uv[0]+uv[3]!=uv[1]+uv[2]:cache[key]=-1;return -1
 var wanted:=rotate_corners(uv,turn);var match_offset:=-1
 for tile in inventory:
  var at:int=int(donor.tiles)+4*int(tile);var candidate:=b.decode_u32(at)
  if (candidate&~0x70fff)!=(word&~0x70fff) or decoder._uv(candidate)!=wanted or not C.Borrow.validate(donor,candidate,true):continue
  if match_offset<0 or at<match_offset:match_offset=at
  if at==offset:break
 if match_offset<0 and not decoder.has_cycle(word):
  var tex:Texture2D=decoder.floor_texture_word(word,0)
  if tex!=null:
   var original:=tex.get_image();var rotated:=original.duplicate() as Image
   for i in turn:rotated.rotate_90(CLOCKWISE)
   if rotated.get_size()==original.get_size() and rotated.get_data()==original.get_data():match_offset=offset
 cache[key]=match_offset
 return match_offset

static func rotated(prefab:Dictionary,source:Dictionary,turn:int,fixed_ground:bool=false)->Dictionary:
 var checked:=validate(prefab,source)
 if not checked.ok:return checked
 if turn<0 or turn>3:return C.fail("Choose a quarter-turn orientation.")
 var result:=prefab.duplicate(true)
 if turn==0:
  _set_intent(result,checked.intent)
  return {"ok":true,"prefab":result}
 result.erase("terrain_intent")
 var part:Dictionary=result.document
 if part.has("source_walk_cells") or part.has("source_width_regions"):
  return C.fail("Original traversal or width records are direction-bound. Use their saved orientation.")
 for ref in part.get("source_effect_refs",[]):
  var f:=effect_footprint(ref,source.media_root)
  if not f.ok:return f
  if f.kind!="rotation":return C.fail("Original shading or plume records are direction-bound. Use their saved orientation.")
 var size:=Vector2i(int(prefab.width),int(prefab.height));var next_size:=Vector2i(size.y,size.x) if turn%2 else size
 result.width=next_size.x;result.height=next_size.y
 part.dimensions={"width":maxi(10,next_size.x+2),"height":maxi(10,next_size.y+2)}
 for ref in part.get("source_effect_refs",[]):
  var next:=rotate_cell(pos(ref),size,turn);ref.x=next.x;ref.y=next.y
  ref.turn=posmod(int(ref.get("turn",0))+turn,4)
 var donors:Dictionary={int(source.area):source};var cache:Dictionary={};var refs:Dictionary={}
 for row in part.get("borrowed_tiles",[]):refs[pos(row)]=row.duplicate(true)
 var new_refs:Array=[]
 for row in part.blank_cells:
  var before:=pos(row);var next:=rotate_cell(before,size,turn)
  var ref:Dictionary=refs.get(before,{})
  if not fixed_ground and ref.has("blend"):
   ref.blend=ref.blend.duplicate(true);ref.blend.turn=(int(ref.blend.turn)+turn)%4
  elif not fixed_ground and ref.has("join"):
   ref.join=ref.join.duplicate();ref.join[3]=(int(ref.join[3])+turn)%4
  elif not fixed_ground:
   var area:=int(ref.get("area",source.area))
   if not donors.has(area):
    var donor:=C.read_original(source.media_root,area)
    if not donor.ok:return donor
    donors[area]=donor
   var donor:Dictionary=donors[area]
   var offset:int=int(ref.get("offset",int(source.tiles)+4*int(row.tile)))
   var at:=-1 if ref.has("orientation") else rotated_floor(donor,offset,turn,cache)
   if at<0:
    # Explicit missing UV art: compose the turn with its current orientation.
    # No inferred artwork geometry; require exact local transformed pixels.
    var tile:int=(offset-int(donor.tiles))/4
    var raw:int=donor.bundle.decode_u32(offset)
    var current:int=(raw&~0x70000)|(int(ref.orientation)<<16) if ref.has("orientation") else raw
    var decoder=cache.get("decoder"+str(area))
    if decoder==null:decoder=preload("res://native_tiles.gd").new(donor);cache["decoder"+str(area)]=decoder
    var inventory:Dictionary=cache.get("inventory"+str(area),{})
    if inventory.is_empty():inventory=C.Paint.inventory(donor);cache["inventory"+str(area)]=inventory
    # A link-bearing donor descriptor still supplies a genuine
    # independent cap. In a custom blank, the verified local
    # floor-only carrier owns geometry and wall refs are separate.
    if not inventory.has(tile) or C.blank_floor_anchor(source,donor,offset,true)<0:return C.fail("AREA%03d floor %04X is not qualified native cap art."%[area,offset])
    var orientation:int=decoder.floor_orientation(current,turn)
    if orientation<0:return C.fail("No verified UV turn; keep ground direction.")
    var word:int=(raw&~0x70000)|(orientation<<16)
    if not C.Borrow.validate(donor,word,true):return C.fail("Rotated source page or palette is unavailable.")
    var proof_key:="floor_turn:%d:%d:%d:%d"%[area,offset,current,turn]
    if not cache.has(proof_key):cache[proof_key]=decoder.verify_floor_turn(current,word,turn)
    if not cache[proof_key]:return C.fail("AREA%03d floor %04X source UV turn is not pixel exact across its source palette states; keep ground direction."%[area,offset])
    ref={"area":area,"offset":offset,"source_sha256":donor.source_sha256,"x":next.x,"y":next.y}
    if word!=raw:ref.orientation=orientation
   elif not ref.is_empty() or at!=offset:
    ref={"area":area,"offset":at,"source_sha256":donor.source_sha256,"x":next.x,"y":next.y}
  if not ref.is_empty():
   ref.x=next.x;ref.y=next.y;new_refs.append(ref)
  row.x=next.x;row.y=next.y
 if new_refs.is_empty():part.erase("borrowed_tiles")
 else:part.borrowed_tiles=new_refs
 for row in part.get("corner_cells",[]):
  var next:=rotate_cell(pos(row),size,turn);row.x=next.x;row.y=next.y
  row.corners=rotate_corners(row.corners,turn)
 var complete:bool=part.composites.any(WallTurn.is_generated)
 var wall_plan:Dictionary={}
 if complete:
  var original_layout:=C.Blank.layout(prefab.document,source);original_layout.bundle=checked.materialized.bundle
  wall_plan=WallTurn.convert(prefab.document,part,original_layout,source,size,turn)
  if not wall_plan.ok:return wall_plan
  if wall_plan.walls.is_empty():part.erase("wall_tiles")
  else:part.wall_tiles=wall_plan.walls
  part.composites=part.composites.filter(func(r):return not WallTurn.is_generated(r))
 else:
  for row in part.get("wall_tiles",[]):
   if row.get("suppressed",false):return C.fail("An original suppressed east wall is direction-bound.")
   var direction:=M.rotate_xy(Vector2i.RIGHT if int(row.side)==2 else Vector2i.DOWN,turn)
   # Native descending tile links have only east/south slots. A negative
   # direction must never be silently removed or assigned to a low cell.
   if direction not in [Vector2i.RIGHT,Vector2i.DOWN]:
    return C.fail("A retaining face would rotate into a north/west slot. Complete the enclosure with Native reverse retaining faces before turning it.")
   # East south-to-north and south west-to-east vertex orders are equivalent
   # after the supported 90/270 degree turn, retaining exact donor UV order.
   var next:=rotate_cell(pos(row),size,turn);row.x=next.x;row.y=next.y;row.side=2 if direction==Vector2i.RIGHT else 1
 for row in part.composites:
  var t:Dictionary=row.template
  if t.get("vegetation",false) and t.has("native_vegetation") and (not t.get("solid",false) or int(t.get("collision_width",0))==1):
   # Native crossed sprites keep their source-facing art and east storage
   # record; only their physical root moves with the rotated region. The
   # normal compiler and exact collision check below verify the new pair.
   var root_next:=rotate_cell(pos(row),size,turn);row.x=root_next.x;row.y=root_next.y
   continue
  if t.has("native_side") or t.has("native_billboard") or t.get("vegetation",false) or t.has("authored_surface"):
   return C.fail("Direction-bound native object '%s' cannot be rotated as a generic mesh."%str(t.name))
  var next:=rotate_cell(pos(row),size,turn);row.x=next.x;row.y=next.y
  # A legacy camera-facing billboard remains billboard-facing, not a quad.
  if not t.get("billboard",false):t.facing=posmod(int(t.facing)+turn,4)
 if complete:part.composites.append_array(wall_plan.meshes)
 C.normalize_schema(part);result.document=C.canonical(part)
 var verified:=validate(result,source)
 if not verified.ok:return C.fail("Rotated prefab is not source-compatible: "+str(verified.error))
 var before:=C.Blank.layout(prefab.document,source);before.bundle=checked.materialized.bundle
 var after:=C.Blank.layout(result.document,source);after.bundle=verified.materialized.bundle
 if complete:
  var proof:=WallTurn.verify(result.document,after,source,verified.materialized,wall_plan.expected)
  if not proof.ok:return proof
 for y in range(1,size.y+1):
  for x in range(1,size.x+1):
   var next:=rotate_cell(Vector2i(x,y),size,turn);var a:=C.cell(before,x,y);var b:=C.cell(after,next.x,next.y)
   if turn%2 and a.tile and int(a.corners[0])+int(a.corners[3])!=int(a.corners[1])+int(a.corners[2]):return C.fail("Quarter-turn would change a nonplanar native floor triangle diagonal.")
   if rotate_corners(a.corners,turn)!=b.corners or bool(a.tile)!=bool(b.tile) or int(a.code)!=int(b.code):
    return C.fail("Rotated prefab changes native geometry or collision.")
 # Original intent has already been validated, and the floor rotation above
 # resolved exact native art and checked its geometry/collision. Rebind each
 # rotated semantic row to that actual verified destination descriptor.
 var moved:Dictionary={};var cells:=Intent.rows(result.document,"blank_cells");var borrowed:=Intent.rows(result.document,"borrowed_tiles")
 for p:Vector2i in checked.intent:
  var next:=rotate_cell(p,size,turn);var id:=Intent.identity(cells,borrowed,after,verified.materialized.bundle,next)
  if id.is_empty():continue
  var row:Dictionary=checked.intent[p].duplicate(true)
  if not fixed_ground:row.labels=rotate_corners(row.labels,turn)
  row.applied=id;moved[next]=row
 _set_intent(result,moved)
 return {"ok":true,"prefab":result}
## Shift the whole reference-only mini-map, including source traversal proofs.
static func translated(prefab:Dictionary,offset:int)->Dictionary:
 var copy:=prefab.duplicate(true);var part:Dictionary=copy.document
 if offset==0:return {"ok":true,"prefab":copy}
 var base:=int(part.get("base_height",0))+offset
 if not C.integer(base,-128,127):return C.fail("Prefab base would exceed signed native height.")
 if base==0:part.erase("base_height")
 else:part.base_height=base
 if part.has("void_height"):
  part.void_height=int(part.void_height)+offset
  if not C.integer(part.void_height,-128,127):return C.fail("Prefab void would exceed signed native height.")
 for row in part.get("corner_cells",[]):
  for i in 4:
   row.corners[i]=int(row.corners[i])+offset
   if not C.integer(row.corners[i],-128,127):return C.fail("Prefab relief would exceed signed native height.")
 for key in ["source_walk_cells","source_width_regions"]:
  for row in part.get(key,[]):
   row.z=int(row.z)+offset
   if not C.integer(row.z,-255,255):return C.fail("Prefab source-height proof would exceed range.")
 copy.document=C.canonical(part)
 var rows:Variant=copy.get("terrain_intent",[]);var shifted:Array=[]
 if rows is Array:
  for value in rows:
   if not value is Dictionary or not value.has("applied") or not value.applied is Dictionary:continue
   var h:Variant=value.applied.get("height",[])
   if not h is Array or h.size()!=4 or not h.all(func(v):return C.integer(v,0,255)):continue
   value.applied.height=h.map(func(v):return posmod(int(v)+offset,256));shifted.append(value)
 if shifted.is_empty():copy.erase("terrain_intent")
 else:copy.terrain_intent=shifted
 return {"ok":true,"prefab":copy}
static func paste(doc:Dictionary,source:Dictionary,prefab:Dictionary,anchor:Vector2i,height_offset:int=0)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Prefab placement needs a custom AREA200 draft.")
 var check:=validate(prefab,source)
 if not check.ok:return check
 if height_offset!=0:
  prefab=prefab.duplicate(true);_set_intent(prefab,check.intent)
  var shift_result:=translated(prefab,height_offset)
  if not shift_result.ok:return shift_result
  prefab=shift_result.prefab
  check=validate(prefab,source)
  if not check.ok:return check
 var part:Dictionary=prefab.document;var rect:=Rect2i(anchor,Vector2i(int(prefab.width),int(prefab.height)));var dims:=C.Blank.dimensions(doc,source)
 if anchor.x<1 or anchor.y<1 or rect.end.x>dims.x-1 or rect.end.y>dims.y-1:return C.fail("Prefab would cross the native map border.")
 var points:=rect_cells(rect)
 if not doc.get("design_override",false) and preload("res://room_builder.gd")._protected(doc,points):return C.fail("Place away from existing structures, spawn, actors, interactions or navigation.")
 for row in doc.composites:
  var f:=footprint(row,source.media_root)
  if not f.ok:return f
  for p in f.points:
   if not doc.get("design_override",false) and points.has(p):return C.fail("Prefab overlaps an existing complete object.")
 for ref in doc.get("source_effect_refs",[]):
  var f:=effect_footprint(ref,source.media_root)
  if not f.ok:return f
  for p in f.points:
   if points.has(p):return C.fail("Prefab overlaps an existing complete source effect.")
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var old:=C.Blank.layout(doc,source);old.bundle=before.bundle
 var mini:=C.Blank.layout(part,source);mini.bundle=check.materialized.bundle
 var shift:=anchor-Vector2i.ONE
 var candidate:=doc.duplicate(true)
 var relief:Dictionary={};var base:=int(doc.get("base_height",0));var void_z:=int(doc.get("void_height",base))
 for row in doc.get("corner_cells",[]):relief[pos(row)]=row.duplicate(true)
 if doc.has("elevations") or doc.has("terraces"):
  for y in range(1,dims.y-1):
   for x in range(1,dims.x-1):
    var c:=C.cell(old,x,y);var z:int=base if c.tile else void_z
    if c.corners!=[z,z,z,z]:relief[Vector2i(x,y)]={"x":x,"y":y,"corners":c.corners}
 candidate.erase("elevations");candidate.erase("terraces")
 var floors:Dictionary={}
 for row in part.blank_cells:floors[pos(row)]=true
 for p:Vector2i in points:
  var q:=p-shift;var cell:=C.cell(mini,q.x,q.y);var existing:=C.cell(old,p.x,p.y)
  if not floors.has(q) and existing.tile:return C.fail("Prefab needs an empty destination for selected void cells.")
  var z:int=base if floors.has(q) else void_z
  if cell.corners==[z,z,z,z]:relief.erase(p)
  else:relief[p]={"x":p.x,"y":p.y,"corners":cell.corners}
 for field in ["blank_cells","borrowed_tiles","wall_tiles"]:
  var rows:Array=candidate.get(field,[]).filter(func(r):return not points.has(pos(r)))
  for row in part.get(field,[]):rows.append(relrow(row,shift))
  if not rows.is_empty() or field=="blank_cells":candidate[field]=rows
  else:candidate.erase(field)
 for field in ["composites","source_walk_cells","source_effect_refs"]:
  var rows:Array=candidate.get(field,[]).duplicate(true)
  for row in part.get(field,[]):rows.append(relrow(row,shift))
  if not rows.is_empty() or field=="composites":candidate[field]=rows
 for ref in part.get("source_width_regions",[]):
  var r:Dictionary=ref.duplicate(true);r.dx=int(ref.dx)+shift.x;r.dy=int(ref.dy)+shift.y
  if not candidate.has("source_width_regions"):candidate.source_width_regions=[]
  candidate.source_width_regions.append(r)
 if relief.is_empty():candidate.erase("corner_cells");candidate.erase("native_steps")
 else:
  candidate.corner_cells=relief.values()
  if part.get("native_steps",false) or doc.get("native_steps",false):candidate.native_steps=true
 C.normalize_schema(candidate);candidate=C.canonical(candidate)
 var merged:=C.materialize(candidate,source)
 if not merged.ok:return merged
 if merged.wall_missing>before.wall_missing or merged.relief_unsafe_seams>before.relief_unsafe_seams:return C.fail("Prefab would create an unsourced retaining wall or unsafe seam. Prepare matching perimeter terrain.")
 var target:=C.Blank.layout(candidate,source);target.bundle=merged.bundle
 var wall_count:int=part.get("wall_tiles",[]).size()
 for p:Vector2i in points:
  var q:=p-shift;var a:=C.cell(mini,q.x,q.y);var b:=C.cell(target,p.x,p.y)
  if a.corners!=b.corners or bool(a.tile)!=bool(b.tile) or int(a.code)!=int(b.code):return C.fail("Prefab placement could not preserve terrain relief or collision exactly.")
  for east in [false,true]:
   if R.edge(mini.bundle,mini.width,mini.height,q.x,q.y,east)!=R.edge(target.bundle,target.width,target.height,p.x,p.y,east):return C.fail("Prefab boundary would change its original retaining edges.")
 for p:Vector2i in points:
  for delta in [Vector2i.UP,Vector2i.LEFT]:
   var outside:Vector2i=p+delta
   if points.has(outside) or outside.x<=0 or outside.y<=0:continue
   var east:bool=delta==Vector2i.LEFT
   if R.edge(old.bundle,old.width,old.height,outside.x,outside.y,east)!=R.edge(target.bundle,target.width,target.height,outside.x,outside.y,east):return C.fail("Prefab would alter an outside retaining edge.")
 var relative_points:Array[Vector2i]=[];var relative_intent:Dictionary={}
 for p:Vector2i in points:relative_points.append(p-anchor)
 for p:Vector2i in check.intent:relative_intent[p-Vector2i.ONE]=Intent.shifted_record(check.intent[p],-Vector2i.ONE)
 return {"ok":true,"document":candidate,"floors":part.blank_cells.size(),"walls":wall_count,"objects":part.composites.size(),"reverse_walls":reverse_count(part),"terrain_transfer":{"anchor":anchor,"clip":{"points":relative_points,"records":relative_intent}}}

static func load_file(path:String,source:Dictionary)->Dictionary:
 var file:=FileAccess.open(path,FileAccess.READ)
 if file==null or file.get_length()>8*1024*1024:return C.fail("Prefab is missing, too large or unreadable.")
 var value:Variant=JSON.parse_string(file.get_as_text());file.close()
 if not value is Dictionary:return C.fail("Invalid prefab JSON.")
 var checked:=validate(value,source)
 if not checked.ok:return checked
 value.document=C.canonical(value.document)
 value.width=int(value.width);value.height=int(value.height);value.version=int(value.version)
 _set_intent(value,checked.intent)
 return {"ok":true,"prefab":value}

static func save_file(prefab:Dictionary,source:Dictionary,path:String)->Dictionary:
 var check:=validate(prefab,source)
 if not check.ok:return check
 var full:=ProjectSettings.globalize_path(path).replace("\\","/").simplify_path()
 var media:=str(source.media_root).replace("\\","/").simplify_path().trim_suffix("/")
 if not full.to_lower().ends_with(EXTENSION) or full.to_lower().begins_with(media.to_lower()+"/"):return C.fail("Save .bof3prefab.json in a separate authoring library, not original media.")
 if FileAccess.file_exists(full) and not load_file(full,source).ok:return C.fail("Refusing to overwrite an invalid or unverified prefab.")
 var temp:=full+".tmp."+str(Time.get_ticks_usec())
 var f:=FileAccess.open(temp,FileAccess.WRITE)
 if f==null:return C.fail("Cannot write prefab file.")
 var clean:=prefab.duplicate(true);_set_intent(clean,check.intent)
 f.store_string(JSON.stringify(clean,"  ")+"\n");f.flush();f.close()
 var err:=DirAccess.rename_absolute(temp,full)
 if err!=OK:DirAccess.remove_absolute(temp);return C.fail("Cannot save prefab: "+error_string(err))
 return {"ok":true}
