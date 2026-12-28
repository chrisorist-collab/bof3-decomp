extends RefCounted
## Native retaining-wall autotile for newly authored stepped terrain.
## Learns height profiles, material families and along-edge sequences from
## the owner's read-only native donor. No source coordinates or art payload.
const C:=preload("res://area_codec.gd")
const Tiles:=preload("res://native_tiles.gd")
const MeshSource:=preload("res://native_mesh.gd")
const CompositeNative:=preload("res://composite_native.gd")

static func profile(bytes:PackedByteArray,w:int,h:int,p:Vector2i,side:int)->Vector2i:
 var q:=p+(Vector2i.RIGHT if side==2 else Vector2i.DOWN)
 var k:=1 if side==2 else 2
 var j:=2 if side==2 else 1
 return Vector2i(int(C.Records.corner(bytes,w,h,p.x,p.y,k)-C.Records.corner(bytes,w,h,q.x,q.y,0)),int(C.Records.corner(bytes,w,h,p.x,p.y,3)-C.Records.corner(bytes,w,h,q.x,q.y,j)))

static func _style(word:int)->int:
 return word&0xbf000000

static func _samples(decoder:Tiles,word:int)->Dictionary:
 var t:=decoder.texture_word(word,[],0)
 if t==null:return {}
 var im:=t.get_image()
 if im==null or im.is_empty():return {}
 im.resize(16,16,Image.INTERPOLATE_BILINEAR)
 var avg:=Vector3.ZERO;var left:=Vector3.ZERO;var right:=Vector3.ZERO
 var count:=0
 for y in 16:
  for x in 16:
   var c:=im.get_pixel(x,y)
   if c.a<0.5:continue
   var v:=Vector3(c.r,c.g,c.b);avg+=v;count+=1
   if x<2:left+=v
   if x>=14:right+=v
 if count<230:return {}
 return {"mean":avg/float(count),"left":left/32.0,"right":right/32.0}

static func learn(donor:Dictionary,seed_offset:int)->Dictionary:
 if not donor.get("ok",false):return C.fail("Choose a source wall link from the asset palette.")
 var b:PackedByteArray=donor.bundle
 if seed_offset<0 or seed_offset+4>b.size():return C.fail("Invalid source wall link.")
 var seed:=b.decode_u32(seed_offset)
 var d:=Tiles.new(donor);var seed_sample:=_samples(d,seed)
 if seed_sample.is_empty():return C.fail("Choose a visible opaque native retaining-wall material.")
 var observed_seed:=false;var groups:Dictionary={};var adjacency:Dictionary={};var observed:Dictionary={};var art_cache:Dictionary={}
 var w:int=donor.width;var h:int=donor.height
 for y in range(1,h-1):
  for x in range(1,w-1):
   for side in [1,2]:
    var offset:=C.Records.wall_offset(donor,x,y,side==2)
    if offset<0:continue
    if offset==seed_offset:observed_seed=true
    var word:=b.decode_u32(offset)
    if _style(word)!=_style(seed):continue
    if not art_cache.has(word):
     if not C.Borrow.validate(donor,word):continue
     art_cache[word]=_samples(d,word)
    var colors:Dictionary=art_cache[word]
    if colors.is_empty() or colors.mean.distance_to(seed_sample.mean)>0.28:continue
    var p:=Vector2i(x,y);var delta:=profile(b,w,h,p,side)
    if delta.x<0 or delta.y<0 or delta==Vector2i.ZERO:continue
    var key:=Vector3i(side,delta.x,delta.y)
    if not groups.has(key):groups[key]={}
    if not groups[key].has(offset):groups[key][offset]={"offset":offset,"word":word,"count":0,"colors":colors}
    groups[key][offset].count+=1
    observed[Vector3i(x,y,side)]={"group":key,"offset":offset}
 if not observed_seed:return C.fail("Selected reference is not an actual source wall link.")
 for at:Vector3i in observed:
  var nx:=at+(Vector3i(1,0,0) if at.z==1 else Vector3i(0,1,0))
  if not observed.has(nx):continue
  var a:Dictionary=observed[at];var next:Dictionary=observed[nx]
  if a.group!=next.group:continue
  var pair:=Vector2i(a.offset,next.offset);adjacency[pair]=int(adjacency.get(pair,0))+1
 return {"ok":true,"groups":groups,"adjacency":adjacency,"seed":seed_offset,"observations":observed.size(),"area":donor.area,"source_sha256":donor.source_sha256}

static func uniform_drops(rules:Dictionary)->Array[int]:
 var drops:Array[int]=[]
 for key:Vector3i in rules.get("groups",{}):
  if key.x==1 and key.y>0 and key.y==key.z and rules.groups.has(Vector3i(2,key.y,key.z)):drops.append(key.y)
 drops.sort();return drops

static func _choose(rules:Dictionary,key:Vector3i,previous:int,at:Vector2i)->int:
 if not rules.groups.has(key):return -1
 var rows:Dictionary=rules.groups[key];var best:=-1;var best_score:=-INF
 for offset:int in rows:
  var row:Dictionary=rows[offset]
  var score:=log(1.0+float(row.count))*0.2
  if previous>=0:
   score+=log(1.0+float(rules.adjacency.get(Vector2i(previous,offset),0)))*1.3
   if rows.has(previous):score-=rows[previous].colors.right.distance_to(row.colors.left)*2.0
  # Deterministic variation only among source-observed descriptors; no source layout.
  score+=float(posmod(at.x*97+at.y*59+offset*13,101))*0.004
  if score>best_score:best_score=score;best=offset
 return best

static func apply(doc:Dictionary,source:Dictionary,points:Array[Vector2i],height:int,donor:Dictionary,seed_offset:int)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Cliff terrace requires an authored custom AREA200.")
 if doc.has("source_width_regions"):return C.fail("Cliff terrace is for freely authored terrain, not an exact source-layout width proof.")
 if height< -128 or height>127:return C.fail("Cliff height is outside the signed native range.")
 var rules:=learn(donor,seed_offset)
 if not rules.ok:return rules
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var dims:=C.Blank.dimensions(doc,source)
 var layout:=C.Blank.layout(doc,source);layout.bundle=before.bundle
 var protected:Dictionary={}
 var spawn:Dictionary=doc.get("spawn",{})
 if not spawn.is_empty():
  for y in range(int(spawn.y2)/2,(int(spawn.y2)+1)/2+1):
   for x in range(int(spawn.x2)/2,(int(spawn.x2)+1)/2+1):protected[Vector2i(x,y)]=true
 for row in doc.get("new_exits",[]):protected[Vector2i(row.x,row.y)]=true
 for row in doc.get("interactions",[]):protected[Vector2i(row.x,row.y)]=true
 for row in doc.get("source_walk_cells",[]):protected[Vector2i(row.x,row.y)]=true
 for placed in doc.get("composites",[]):
  var t:Dictionary=placed.template
  for p:Vector2i in CompositeNative.authored_cells(t):protected[Vector2i(placed.x,placed.y)+MeshSource.rotate_xy(p,int(t.facing))]=true
 var patch:Dictionary={};var skipped:=0
 for p in points:
  if protected.has(p) or p.x<1 or p.y<1 or p.x>=dims.x-1 or p.y>=dims.y-1:skipped+=1;continue
  var c:=C.cell(layout,p.x,p.y)
  if not c.ok or not c.tile or c.code not in [0,16] or height<c.corners.max():skipped+=1;continue
  if c.corners==[height,height,height,height] and c.code==16:continue
  patch[p]={"corners":[height,height,height,height],"solid":1,"restore":false}
 if patch.is_empty():return C.fail("Select painted unprotected terrain below the target elevation.")
 var relief:=C.Blank.set_cell_relief_patch(doc,source,patch,true)
 if not relief.ok:return relief
 var candidate:Dictionary=relief.document
 var interim:=C.materialize(candidate,source)
 if not interim.ok:return interim
 layout.bundle=interim.bundle
 var refs:Dictionary={}
 for row in candidate.get("wall_tiles",[]):refs[Vector3i(row.x,row.y,row.side)]=row
 var needed:Array[Vector3i]=[];var affected:Dictionary={}
 for p:Vector2i in patch:
  for q in [p,p+Vector2i.LEFT,p+Vector2i.UP]:
   if q.x>=1 and q.y>=1 and q.x<dims.x-1 and q.y<dims.y-1:affected[q]=true
 for p:Vector2i in affected:
  if not C.cell(layout,p.x,p.y).tile:continue
  for side in [1,2]:
   if not C.Records.edge(interim.bundle,dims.x,dims.y,p.x,p.y,side==2):continue
   var delta:=profile(interim.bundle,dims.x,dims.y,p,side)
   var prior:=profile(before.bundle,dims.x,dims.y,p,side)
   var key:=Vector3i(p.x,p.y,side)
   if delta==prior and refs.has(key):continue
   needed.append(key)
 needed.sort_custom(func(a,b):
  if a.z!=b.z:return a.z<b.z
  return a.y<b.y or (a.y==b.y and a.x<b.x) if a.z==1 else a.x<b.x or (a.x==b.x and a.y<b.y)
 )
 var chosen:Dictionary={};var unavailable:Dictionary={}
 for edge in needed:
  var p:=Vector2i(edge.x,edge.y);var delta:=profile(interim.bundle,dims.x,dims.y,p,edge.z)
  var key:=Vector3i(edge.z,delta.x,delta.y)
  var previous_edge:Vector3i=edge-(Vector3i(1,0,0) if edge.z==1 else Vector3i(0,1,0))
  var previous:int=chosen.get(previous_edge,-1)
  var offset:=_choose(rules,key,previous,p)
  if offset<0:unavailable[key]=int(unavailable.get(key,0))+1;continue
  chosen[edge]=offset
  refs[edge]={"x":edge.x,"y":edge.y,"side":edge.z,"area":donor.area,"offset":offset,"source_sha256":donor.source_sha256}
 if not unavailable.is_empty():return C.fail("Selected native wall style has no exact observed side/drop profiles: "+str(unavailable)+". Choose another source wall or height.")
 if not refs.is_empty():candidate.wall_tiles=refs.values()
 var final:=C.materialize(candidate,source)
 if not final.ok:return final
 if final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams:return C.fail("Cliff would introduce an untextured or unsafe seam.")
 var variants:Dictionary={};var references:Dictionary={}
 for offset in chosen.values():references[offset]=true;variants[donor.bundle.decode_u32(offset)]=true
 return {"ok":true,"document":C.Blank.canonical(candidate),"bundle":final.bundle,"changed":patch.size(),"skipped":skipped,"edges":chosen.size(),"source_variants":variants.size(),"source_references":references.size(),"rules_observations":rules.observations,"choices":chosen}

## Paint existing descending faces, including nonuniform end drops. The
## owning cells are selected; no heights, collision or traversal are changed.
static func retexture(doc:Dictionary,source:Dictionary,points:Array[Vector2i],donor:Dictionary,seed_offset:int)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Cliff wall retexture requires an authored custom AREA200.")
 var rules:=learn(donor,seed_offset)
 if not rules.ok:return rules
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var dims:=C.Blank.dimensions(doc,source)
 var layout:=C.Blank.layout(doc,source);layout.bundle=before.bundle
 var refs:Dictionary={}
 for row in doc.get("wall_tiles",[]):refs[Vector3i(row.x,row.y,row.side)]=row
 var selected:Dictionary={};var needed:Array[Vector3i]=[];var skipped:=0
 for p in points:
  if selected.has(p):continue
  selected[p]=true
  if p.x<1 or p.y<1 or p.x>=dims.x-1 or p.y>=dims.y-1 or not C.cell(layout,p.x,p.y).tile:skipped+=1;continue
  var found:=false
  for side in [1,2]:
   if not C.Records.edge(before.bundle,dims.x,dims.y,p.x,p.y,side==2):continue
   needed.append(Vector3i(p.x,p.y,side));found=true
  if not found:skipped+=1
 if needed.is_empty():return C.fail("Select the high-side cells of existing cliff or retaining-wall faces.")
 needed.sort_custom(func(a,b):
  if a.z!=b.z:return a.z<b.z
  return a.y<b.y or (a.y==b.y and a.x<b.x) if a.z==1 else a.x<b.x or (a.x==b.x and a.y<b.y)
 )
 var chosen:Dictionary={};var unavailable:Dictionary={};var changed:=0;var variants:Dictionary={}
 for edge in needed:
  var p:=Vector2i(edge.x,edge.y);var delta:=profile(before.bundle,dims.x,dims.y,p,edge.z)
  var key:=Vector3i(edge.z,delta.x,delta.y)
  var previous_edge:Vector3i=edge-(Vector3i(1,0,0) if edge.z==1 else Vector3i(0,1,0))
  var existing:Dictionary=refs.get(previous_edge,{})
  var previous:int=chosen.get(previous_edge,int(existing.get("offset",-1)) if existing.get("area",-1)==donor.area else -1)
  var offset:=_choose(rules,key,previous,p)
  if offset<0:unavailable[key]=int(unavailable.get(key,0))+1;continue
  chosen[edge]=offset;variants[donor.bundle.decode_u32(offset)]=true
  var replacement:={"x":edge.x,"y":edge.y,"side":edge.z,"area":donor.area,"offset":offset,"source_sha256":donor.source_sha256}
  if refs.get(edge,{})!=replacement:changed+=1
  refs[edge]=replacement
 if not unavailable.is_empty():return C.fail("No observed native wall style for selected side/drop profiles: "+str(unavailable)+". Choose another original wall style or a smaller selection.")
 var candidate:=doc.duplicate(true);candidate.wall_tiles=refs.values()
 var final:=C.materialize(candidate,source)
 if not final.ok:return final
 if final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams:return C.fail("Retexture would introduce a missing or unsafe seam.")
 # Prove the operation did not change authored geometry/collision metadata.
 var geometry_before:=doc.duplicate(true);geometry_before.erase("wall_tiles")
 var geometry_after:=candidate.duplicate(true);geometry_after.erase("wall_tiles")
 if geometry_before!=geometry_after:return C.fail("Unexpected non-material document change.")
 return {"ok":true,"document":C.Blank.canonical(candidate),"changed":changed,"edges":chosen.size(),"source_variants":variants.size(),"skipped":skipped,"choices":chosen}
