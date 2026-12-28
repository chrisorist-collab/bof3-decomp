extends RefCounted
## Original-observed, baked terrain shading around actual authored wall edges.
## No dynamic shadow claim; no dark overlay or copied source placement.
const C:=preload("res://area_codec.gd")
const G:=preload("res://native_ground_palette.gd")
const T:=preload("res://native_tiles.gd")
const CN:=preload("res://composite_native.gd")
const M:=preload("res://native_mesh.gd")
const Protect:=preload("res://room_builder.gd")

static func _mask(corners:Array)->int:
 var mask:=0
 for k:int in corners:mask|=1<<k
 return mask

static func _tall_edge(source:Dictionary,p:Vector2i,c:Dictionary,d:int)->bool:
 var q:Vector2i=p+G.DIRS[d];var n:=C.cell(source,q.x,q.y)
 if not n.tile or n.code!=16:return false
 var e:Array=G.EDGE_CORNERS[d];var o:Array=G.OPPOSITE_CORNERS[d]
 return mini(n.corners[o[0]]-c.corners[e[0]],n.corners[o[1]]-c.corners[e[1]])>=8

static func learn(source:Dictionary,family:int,ground:G=null)->Dictionary:
 var g:G=ground if ground!=null else G.new(source,T.new(source))
 if family<0 or family>=g.materials.size():return C.fail("Choose a native terrain material with verified shade variants.")
 var bright:float=g._luma(g.arts[g.materials[family].art].mean)
 var members:=g.shade_members(family);var darker:Array=[]
 for id:int in members:
  if g._luma(g.arts[g.materials[id].art].mean)<bright-0.05:darker.append(id)
 if darker.is_empty():return C.fail("No independently verified darker native shade groups for this selected material.")
 var rows:Dictionary={}
 for y in range(1,source.height-1):
  for x in range(1,source.width-1):
   var p:=Vector2i(x,y);var c:=C.cell(source,x,y)
   if not c.tile or c.code!=0 or not g.tile_art.has(c.tile):continue
   var art:Dictionary=g.arts[g.tile_art[c.tile]];var labels:Array=art.labels
   if labels.size()!=4 or not labels.all(func(v):return members.has(v)) or art.shadow_fraction>0.035 or art.deep_shadow_fraction>0.07:continue
   var mask:=0;var near:=0.0;var far:=0.0;var near_n:=0
   for k in 4:
    if darker.has(labels[k]):mask|=1<<k;near+=g._luma(art.corner[k]);near_n+=1
    else:far+=g._luma(art.corner[k])
   if near_n not in [1,2] or far/float(4-near_n)-near/near_n<0.05:continue
   var witnessed:=false
   if near_n==2:
    for d in 4:
     if mask==_mask(G.EDGE_CORNERS[d]) and _tall_edge(source,p,c,d):witnessed=true
   else:
    var k:=int(log(float(mask))/log(2.0));var q:=p+Vector2i(-1 if k%2==0 else 1,-1 if k<2 else 1)
    var diagonal:=C.cell(source,q.x,q.y);var a:=C.cell(source,q.x,p.y);var b:=C.cell(source,p.x,q.y)
    witnessed=diagonal.tile>0 and diagonal.code==16 and diagonal.corners[3-k]-c.corners[k]>=8 and a.code!=16 and b.code!=16
   if not witnessed:continue
   if not rows.has(mask):rows[mask]={}
   var record:Dictionary=rows[mask].get(c.tile,{"tile":c.tile,"count":0,"witness":p,"contrast":0.0})
   record.count+=1;record.contrast+=far/float(4-near_n)-near/near_n;rows[mask][c.tile]=record
 var patterns:Dictionary={};var count:=0
 for mask:int in rows:
  var verified:Array=[]
  for row:Dictionary in rows[mask].values():
   if row.count>=2:verified.append(row);count+=row.count
  if verified.is_empty():continue
  verified.sort_custom(func(a,b):return a.count>b.count if a.count!=b.count else a.tile<b.tile)
  patterns[mask]=verified
 if patterns.is_empty():return C.fail("No repeated native contact-edge shade was observed beside tall solid source terrain.")
 return {"ok":true,"ground":g,"family":family,"patterns":patterns,"observations":count,"shade_members":members}


## Native source meshes can shade only a measured original complete wall bay
## with actual shaded ground in the original map. No collision bounds or
## user-added solidity are used as evidence of a wall.
static func native_source_edges(validated:Dictionary)->Dictionary:
 if not validated.get("ok",false) or not validated.has("mesh_layout") or validated.resolved.is_empty():return {}
 var lay:Dictionary=validated.mesh_layout
 var src:Dictionary=validated.resolved[0].source
 var t:=T.new(src);var foot:Dictionary={};var covered:Dictionary={};var opaque:Dictionary={}
 for p:Vector2i in lay.blocked:
  var at:Vector2i=p+lay.anchor
  if C.cell(src,at.x,at.y).code==16:foot[at]=true
 if foot.is_empty():return {}
 var low:=roundi(float(lay.low.z)*16)
 for row:Dictionary in validated.resolved:
  var f:Dictionary=row.mesh_face
  if int(f.tag)!=0x4001 or int(f.get("op",0))!=0 or not f.animation.is_empty():continue
  var xs:Array=[];var ys:Array=[];var zs:Array=[]
  for v:Vector3 in f.vertices:xs.append(roundi(v.x*64));ys.append(roundi(v.y*64));zs.append(roundi(v.z*16))
  if zs.min()!=low or zs.filter(func(z):return z==low).size()!=2 or zs.filter(func(z):return z>=low+128).size()!=2:continue
  var vx:bool=xs.min()==xs.max() and int(xs[0])%64==0
  var vy:bool=ys.min()==ys.max() and int(ys[0])%64==0
  if vx==vy:continue
  var word:int=f.word
  if not opaque.has(word):
   opaque[word]=false
   if C.Borrow.validate(src,word) and not C.Borrow.is_marker(word) and not t.has_cycle(word):
    var tx:=t.texture_word(word,[],0,true)
    opaque[word]=tx!=null and tx.get_image().detect_alpha()==Image.ALPHA_NONE
  if not opaque[word]:continue
  var fixed:int=int(xs[0])/64 if vx else int(ys[0])/64
  var run:Array=ys if vx else xs
  var lower:Array=[];var upper:Array=[]
  for i in 4:
   if zs[i]==low:lower.append(run[i])
   else:upper.append(run[i])
  lower.sort();upper.sort()
  if lower!=upper:continue
  for u in range(int(run.min()),int(run.max())):
   var along:=floori(float(u)/64.0)
   var a:=Vector2i(fixed-1,along) if vx else Vector2i(along,fixed-1)
   var b:=a+(Vector2i.RIGHT if vx else Vector2i.DOWN)
   if foot.has(a)==foot.has(b):continue
   var outside:=b if foot.has(a) else a;var inside:=a if foot.has(a) else b
   var c:=C.cell(src,outside.x,outside.y)
   if not c.get("ok",false) or c.code!=0 or not c.tile or c.corners.min()!=c.corners.max() or c.corners[0]*16!=low:continue
   var k:=Vector3i(outside.x,outside.y,G.DIRS.find(inside-outside))
   covered[k]=int(covered.get(k,0))|(1<<posmod(u,64))
 var edges:Dictionary={}
 for k:Vector3i in covered:
  if int(covered[k])==-1:edges[Vector2i(k.x,k.y)]=int(edges.get(Vector2i(k.x,k.y),0))|_mask(G.EDGE_CORNERS[k.z])
 if edges.is_empty():return {}
 var g:=G.new(src,t);var styles:Dictionary={};var result:Dictionary={}
 for p:Vector2i in edges:
  var mask:int=edges[p]
  if mask not in [3,5,10,12]:continue
  var c:=C.cell(src,p.x,p.y);var labs:=g._material_labels(c.tile)
  if labs.size()!=4:continue
  for family in g.materials.size():
   var members:=g.shade_members(family)
   if not labs.all(func(v):return members.has(v)):continue
   if not styles.has(family):styles[family]=learn(src,family,g)
   var style:Dictionary=styles[family]
   if not style.ok:continue
   if style.patterns.get(mask,[]).any(func(r):return int(r.tile)==int(c.tile)):
    var dir:Vector2i=G.DIRS[[3,10,12,5].find(mask)]
    # G.DIRS and EDGE_CORNERS define exact orientation, not a camera side.
    result[p-lay.anchor]={"mask":mask,"direction":dir,"source_tile":int(c.tile),"family":family,"area":int(src.area),"source_sha256":src.source_sha256}
    break
 return result

static func native_wall_edges(placement:Dictionary,layout:Dictionary,media:String,cache:Dictionary,preferred:Dictionary={})->Dictionary:
 var tpl:Dictionary=placement.template
 if media.is_empty() or layout.is_empty() or float(tpl.elevation)!=0 or int(placement.get("condition",0x4001))!=0x4001:return {}
 var key_tpl:=tpl.duplicate(true);key_tpl.facing=0;key_tpl.elevation=0
 var key:=media+":"+C.sha256(JSON.stringify(key_tpl,"",true,true).to_utf8_buffer())
 if not cache.has(key):
  if cache.size()>=64:cache.clear()
  var validated:=preload("res://composite_document.gd").validate(key_tpl,media)
  cache[key]=native_source_edges(validated)
 var source_edges:Dictionary=cache[key]
 if source_edges.is_empty():return {}
 var anchor:=Vector2i(placement.x,placement.y);var facing:int=tpl.facing
 var root:=C.cell(layout,anchor.x,anchor.y)
 if not root.get("ok",false) or not root.tile:return {}
 var height:float=(root.corners[1]+root.corners[2])*0.5
 var result:Dictionary={}
 for p:Vector2i in source_edges:
  var data:Dictionary=source_edges[p]
  var outside:=anchor+M.rotate_xy(p,facing)
  var direction:=M.rotate_xy(data.direction,facing)
  var inside:=outside+direction
  var a:=C.cell(layout,outside.x,outside.y);var b:=C.cell(layout,inside.x,inside.y)
  if not a.get("ok",false) or not b.get("ok",false) or not a.tile or not b.tile or a.code!=0 or b.code!=16:continue
  if not a.corners.all(func(z):return z==height) or not b.corners.all(func(z):return z==height):continue
  var mask:=_mask(G.EDGE_CORNERS[G.DIRS.find(direction)])
  result[outside]=int(result.get(outside,0))|mask
  if facing==0:
   if not preferred.has(outside):preferred[outside]=data
   elif preferred[outside]!=data:preferred[outside]={}
 return result

## Derive true ground-reaching wall coverage from signed authored face
## vertices; never assume every footprint edge (e.g. open tent) has a wall.
static func wall_edges(placement:Dictionary,layout:Dictionary={},media:String="",cache:Dictionary={},preferred:Dictionary={})->Dictionary:
 var tpl:Dictionary=placement.template
 if not tpl.get("solid",false) or float(tpl.elevation)!=0 or tpl.has("authored_surface"):return {}
 if tpl.has("native_mesh"):return native_wall_edges(placement,layout,media,cache,preferred)
 if not tpl.has("authored_mesh"):return {}
 var foot:Dictionary={}
 for p:Vector2i in CN.authored_cells(tpl):foot[p]=true
 var covered:Dictionary={}
 for face:Array in tpl.authored_mesh:
  if face.size()!=4:continue
  var xs:Array=face.map(func(v):return int(v[0]));var ys:Array=face.map(func(v):return int(v[1]));var zs:Array=face.map(func(v):return int(v[2]))
  if zs.min()!=0 or zs.max()<8*16 or zs.filter(func(v):return v==0).size()!=2:continue
  var vertical_x:bool=xs.min()==xs.max() and int(xs[0])%64==0
  var vertical_y:bool=ys.min()==ys.max() and int(ys[0])%64==0
  if vertical_x==vertical_y:continue
  var fixed:int=int(xs[0])/64 if vertical_x else int(ys[0])/64
  var run:Array=ys if vertical_x else xs
  # A qualifying wall must reach at least eight height units at both ends.
  if zs.filter(func(v):return v>=8*16).size()!=2:continue
  for u in range(int(run.min()),int(run.max())):
   var along:=floori(float(u)/64.0)
   var a:=Vector2i(fixed-1,along) if vertical_x else Vector2i(along,fixed-1)
   var b:=a+(Vector2i.RIGHT if vertical_x else Vector2i.DOWN)
   if foot.has(a)==foot.has(b):continue
   var outside:=b if foot.has(a) else a
   var inside:=a if foot.has(a) else b
   var direction:Vector2i=inside-outside
   var key:=Vector3i(outside.x,outside.y,G.DIRS.find(direction))
   covered[key]=int(covered.get(key,0))|(1<<posmod(u,64))
 var result:Dictionary={};var anchor:=Vector2i(placement.x,placement.y);var facing:int=tpl.facing
 for key:Vector3i in covered:
  if covered[key]!=-1:continue
  var p:=anchor+M.rotate_xy(Vector2i(key.x,key.y),facing)
  var dir:=M.rotate_xy(G.DIRS[key.z],facing)
  var mask:=_mask(G.EDGE_CORNERS[G.DIRS.find(dir)])
  result[p]=int(result.get(p,0))|mask
 return result

static func _eligible(doc:Dictionary,layout:Dictionary,g:G,style:Dictionary,p:Vector2i,mask:int)->bool:
 if not g._interior(p):return false
 var c:=C.cell(layout,p.x,p.y)
 if c.code!=0 or not c.tile or not style.patterns.has(mask) or Protect._protected(doc,{p:true}):return false
 # Avoid tree shade motifs even if their outer corners are pure lawn.
 for placement:Dictionary in doc.composites:
  if placement.template.get("vegetation",false) and maxi(absi(p.x-int(placement.x)),absi(p.y-int(placement.y)))<=1:return false
 var tile:=g._existing_tile(p)
 if g._material_labels(tile)==[style.family,style.family,style.family,style.family]:return true
 return style.patterns[mask].any(func(row):return int(row.tile)==tile)

static func plan(doc:Dictionary,target:Dictionary,style:Dictionary,indices:Array[int],base_materialized:Dictionary={},terrain_masks:Dictionary={},wall_cache:Dictionary={})->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open an authored custom AREA200 draft.")
 if not style.get("ok",false):return style
 var mat:Dictionary=base_materialized if not base_materialized.is_empty() else C.materialize(doc,target);if not mat.ok:return mat
 var layout:=C.Blank.layout(doc,target);layout.bundle=mat.bundle
 var g:G=style.ground;g._prepare_target(target,doc,mat.bundle)
 var masks:Dictionary=terrain_masks.duplicate();var native_preferred:Dictionary={};var structure_count:=int(not terrain_masks.is_empty())
 for i in indices:
  if i<0 or i>=doc.composites.size():continue
  var edges:=wall_edges(doc.composites[i],layout,target.media_root,wall_cache,native_preferred);if edges.is_empty():continue
  structure_count+=1
  for p:Vector2i in edges:masks[p]=int(masks.get(p,0))|int(edges[p])
 if structure_count==0:return C.fail("Choose a solid authored building with complete ground-reaching wall bays.")
 var eligible:Dictionary={};var shared:Dictionary={};var skipped:=0
 for p:Vector2i in masks:
  var mask:int=masks[p]
  if not _eligible(doc,layout,g,style,p,mask):skipped+=1;continue
  eligible[p]=mask
  for k in 4:
   if mask&(1<<k):
    var vertex:Vector2i=p+G.CORNERS[k]
    shared[vertex]=int(shared.get(vertex,0))+1
 # Only an actual intersection of two shaded wall edges may contribute
 # a diagonal corner; do not extend through a road or unsupported edge.
 for vertex:Vector2i in shared:
  if shared[vertex]<2:continue
  for k in 4:
   var p:Vector2i=vertex-G.CORNERS[k]
   if masks.has(p) or eligible.has(p):continue
   if _eligible(doc,layout,g,style,p,1<<k):eligible[p]=1<<k
 var patch:Dictionary={};var preview_tiles:Dictionary={};var exact:Dictionary={};var luma_delta:=0.0
 for p:Vector2i in eligible:
  var mask:int=eligible[p];var old:=g._existing_tile(p)
  var rows:Array=style.patterns[mask];var best:Dictionary={}
  var pref:Dictionary=native_preferred.get(p,{})
  if not pref.is_empty() and int(pref.area)==int(g.source.area) and pref.source_sha256==g.source.source_sha256 and int(pref.mask)==mask:
   for row:Dictionary in rows:
    if int(row.tile)==int(pref.source_tile) and g._compatible(p,int(row.tile)):best=row;break
  for row:Dictionary in rows:
   if not best.is_empty():break
   if g._compatible(p,int(row.tile)):
    best=row;break
  if best.is_empty():skipped+=1;continue
  exact[p]=int(best.tile)
  if int(best.tile)==old:continue
  patch[p]=int(best.tile)
  preview_tiles[p]=g._recipient_anchor(int(best.tile))
  luma_delta+=g._luma(g.arts[g.tile_art[old]].mean)-g._luma(g.arts[g.tile_art[best.tile]].mean)
 return {"ok":true,"patch":patch,"preview_tiles":preview_tiles,"foreign":g._foreign,"missing":{},"skipped":skipped,"warning":"Native contact shade; unqualified terrain left unchanged.","exact":exact,"structures":structure_count,"luma_delta":luma_delta}
