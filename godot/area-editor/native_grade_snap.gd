extends RefCounted
## Fit a newly raised mountain's welded vertices to observed original
## signed terrain profiles. Small local height edits are optional and
## occur before texturing, never modify code/collision or a flat plateau.
## First release supports the shared-vertex elevation representation.
const C:=preload("res://area_codec.gd")
const G:=preload("res://native_ground_palette.gd")
const R:=preload("res://sculpt_texture.gd")
const CORNERS:=[Vector2i.ZERO,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.ONE]
var cost_cache:Dictionary={}

func _shape(row:Dictionary,heights:Dictionary)->Array:
 var z:Array=[]
 for v:Vector2i in row.vertices:z.append(int(heights[v]))
 return z

func _key(z:Array,solid:bool)->String:
 var lo:int=z.min()
 return "%d:%d,%d,%d,%d"%[int(solid),z[0]-lo,z[1]-lo,z[2]-lo,z[3]-lo]

func _profile_cost(row:Dictionary,z:Array)->float:
 var g:G=row.g;var style:Dictionary=row.style;var profile:=_key(z,row.solid)
 var cache_key:="%s:%d:%s"%[g.source.source_sha256,int(style.base),profile]
 if cost_cache.has(cache_key):return float(cost_cache[cache_key])
 var rise:int=z.max()-z.min();var pool:Dictionary=style.profiles.get(profile,{})
 var score:=0.0
 if rise>0:
  var steep:bool=row.solid and rise>4
  var native_count:=0;var rock_count:=0
  for r:Dictionary in pool.values():
   native_count+=int(r.count)
   if float(r.exposure)>=0.5:rock_count+=int(r.count)
  if native_count>0 and (not steep or rock_count>0):
   score=-0.025*log(float(native_count)+1.0)
  else:
   var rotated:Array=g.relief_orientation.rows(g,style,profile)
   if not rotated.is_empty() and (not steep or rotated.any(func(v):return float(v.exposure)>=0.5)):score=0.75
   elif native_count>0:score=2.0
   else:score=4.0 if steep else 2.0
 if cost_cache.size()>=8192:cost_cache.clear()
 cost_cache[cache_key]=score
 return score

func _local_cost(touch:Array,heights:Dictionary)->float:
 var result:=0.0
 for row:Dictionary in touch:
  var z:=_shape(row,heights);var rise:int=z.max()-z.min()
  if rise>int(row.limit):return INF
  # Never turn a shaped, solid exposed rock face into shallow soil just
  # to obtain a more common native profile.
  if row.solid and row.rise>4 and rise<=4:return INF
  if row.has("g"):result+=_profile_cost(row,z)
 return result

func apply(before:Dictionary,sculpt:Dictionary,target:Dictionary,texture:R)->Dictionary:
 if not sculpt.get("ok",false) or int(before.get("target_area",-1))!=200 or sculpt.changed==0:return sculpt
 var raw:Dictionary=sculpt.document
 if raw.has("corner_cells") or raw.has("terraces") or raw.has("wall_tiles") or raw.has("source_walk_cells") or raw.has("source_width_regions"):
  sculpt.native_grade_notice="Native grades currently fit shared-vertex terrain; original sculpt retained."
  return sculpt
 var b:=C.materialize(before,target);var a:=C.materialize(raw,target)
 if not b.ok or not a.ok:return sculpt
 var layout:=C.Blank.layout(raw,target);var w:int=layout.width;var h:int=layout.height
 var touched:Dictionary={};var raw_heights:Dictionary={};var old_heights:Dictionary={};var cells:=R.rows(raw,"blank_cells");var refs:=R.rows(raw,"borrowed_tiles")
 var prior:=texture._valid(before,texture.ownership)
 for p:Vector2i in cells:
  var i:=p.y*w+p.x;var code:int=a.bundle[layout.code+i]
  var z:Array=[];var old_z:Array=[];var vertices:Array[Vector2i]=[]
  var changed:bool=code!=b.bundle[layout.code+i]
  for k in 4:
   var v:Vector2i=p+CORNERS[k]
   var height:int=a.bundle.decode_s8(48+4*i+k);var old:int=b.bundle.decode_s8(48+4*i+k)
   if raw_heights.has(v) and raw_heights[v]!=height:return sculpt
   raw_heights[v]=height;old_heights[v]=old;vertices.append(v);z.append(height);old_z.append(old)
   changed=changed or old!=height
  var solid:bool=cells[p].solid;var rise:int=z.max()-z.min()
  var row:Dictionary={"p":p,"vertices":vertices,"solid":solid,"limit":8 if solid else 2,"rise":rise,"changed":changed,"flat":rise==0,"code":code}
  var ctx:=texture._pure(target,texture._authored_identity(cells,refs,prior,p))
  if not ctx.is_empty() and code in [0,16]:
   var g:G=ctx.ground;var style:=g.relief_style(int(ctx.family))
   if style.ok:row.g=g;row.style=style
  for v:Vector2i in vertices:
   if not touched.has(v):touched[v]=[]
   touched[v].append(row)
 var vertices:Array[Vector2i]=[]
 for v:Vector2i in touched:
  # All four cells must have been changed by this actual sculpt and be
  # safe to adjust together. Unchanged boundaries/foundations stay locked.
  if touched[v].size()!=4 or int(raw_heights[v])<=int(old_heights[v]):continue
  if not touched[v].all(func(r):return r.changed and not r.flat and r.code in [0,16]):continue
  if not touched[v].any(func(r):return r.solid and r.rise>0 and r.has("g")):continue
  vertices.append(v)
 if vertices.is_empty():return sculpt
 vertices.sort_custom(func(x,y):return x.y<y.y or (x.y==y.y and x.x<y.x))
 var heights:=raw_heights.duplicate()
 var adjusted:=0
 for pass_index in 6:
  var order:=vertices.duplicate()
  if pass_index&1:order.reverse()
  var moves:=0
  for v:Vector2i in order:
   var raw_z:int=raw_heights[v];var old_z:int=old_heights[v];var current:int=heights[v]
   var best:=current;var best_cost:=_local_cost(touched[v],heights)+0.16*pow(float(current-raw_z),2)
   for z:int in range(maxi(old_z,maxi(-128,raw_z-2)),mini(127,raw_z+2)+1):
    if z==current:continue
    heights[v]=z
    var score:=_local_cost(touched[v],heights)+0.16*pow(float(z-raw_z),2)
    if score<best_cost-0.001:best_cost=score;best=z
   heights[v]=best;moves+=int(best!=current)
  if moves==0:break
 for v:Vector2i in vertices:adjusted+=int(heights[v]!=raw_heights[v])
 if adjusted==0:return sculpt
 var candidate:=raw.duplicate(true);var rows:Array=[];var base:int=raw.get("base_height",0)
 for v:Vector2i in heights:
  var z:int=heights[v]
  if z!=base:rows.append({"x":v.x,"y":v.y,"z":z})
 if rows.is_empty():candidate.erase("elevations")
 else:candidate.elevations=rows
 C.normalize_schema(candidate)
 var checked:=C.materialize(candidate,target)
 if not checked.ok:return sculpt
 var n:=w*h
 if checked.bundle.slice(layout.code,layout.code+n)!=a.bundle.slice(layout.code,layout.code+n):return sculpt
 sculpt.document=C.canonical(candidate);sculpt.bundle=checked.bundle;sculpt.native_grade_vertices=adjusted
 return sculpt
