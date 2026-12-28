extends "res://native_ground_motif.gd"
## Source-proven phase for intentional two-by-two floor materials.
## Unlike organic accents, a periodic architectural floor must not be randomized.
const Inset:=preload("res://pattern_inset_source.gd")
const LocalPhase:=preload("res://native_ground_local_phase.gd")
const PATTERN_INDEX:="res://native-ground-phase-catalog.json"
static var _phase_loaded:=false
static var _phase_rows:Array=[]
static func phases()->Array:
 if _phase_loaded:return _phase_rows
 _phase_loaded=true
 if not FileAccess.file_exists(PATTERN_INDEX):return _phase_rows
 var data:Variant=JSON.parse_string(FileAccess.get_file_as_string(PATTERN_INDEX))
 if data is Dictionary and data.get("format","")=="BOF3-NATIVE-GROUND-PHASE-1" and data.get("areas",[]) is Array:_phase_rows=data.areas
 return _phase_rows
func _learn(g,family:int)->Dictionary:
 var style:Dictionary=super._learn(g,family)
 for r:Dictionary in phases():
  if int(r.area)!=int(g.source.area) or int(r.family)!=family or r.sha!=g.source.source_sha256:continue
  var tiles:Array=r.pattern.map(func(v):return int(v))
  if tiles.size()!=4 or int(r.hits)!=int(r.interior):continue
  var unique:Dictionary={}
  for tile:int in tiles:unique[tile]=true
  var checker:bool=unique.size()==2 and tiles[0]==tiles[3] and tiles[1]==tiles[2]
  if not checker and unique.size()!=4:continue
  var ids:Array=[];var valid:=true
  for tile:int in unique:
   var aid:int=g.tile_art.get(tile,-1)
   if aid<0 or g.arts[aid].labels!=[family,family,family,family] or g.decoder.has_cycle(int(g.arts[aid].word)):valid=false;break
   ids.append(aid)
  if not valid or ids.size()!=unique.size():continue
  # Recheck all source interior evidence directly using only the native cells.
  var source:Dictionary=g.source;var verified:=0;var misses:=0
  # Four-art fields use the stricter arrangement-atlas roles: structural
  # border and inset panels that happen to look like the floor are not
  # native field witnesses. Recompute those roles from the same disc.
  if not checker:
   var atlas:Dictionary=g.arrangement._base_atlas(g,int(source.area))
   if atlas.is_empty() or g.contact_family.roles.has(family) or g.materials[family].get("isolated_relief",false):continue
   var flat:Dictionary={}
   for y in range(1,int(source.height)-1):
    for x in range(1,int(source.width)-1):
     var c:=C.cell(source,x,y)
     if c.code!=0 or c.corners.min()!=c.corners.max():continue
     var row:Dictionary=atlas.offsets.get(int(source.tiles)+4*int(c.tile),{})
     if row.is_empty() or int(row.flat_open)<1 or row.labels!=[family,family,family,family] or g.decoder.has_cycle(int(row.word)):continue
     flat[Vector2i(x,y)]={"z":c.corners[0],"tile":int(g.arts[int(row.art)].floor)}
   for p:Vector2i in flat:
    if not g.DIRS.all(func(d):return flat.has(p+d) and flat[p+d].z==flat[p].z):continue
    verified+=1
    if flat[p].tile!=tiles[posmod(p.x,2)+2*posmod(p.y,2)]:misses+=1
   if verified!=int(r.interior) or misses!=0:continue
  else:
   for y in range(1,int(source.height)-1):
    for x in range(1,int(source.width)-1):
     var p:=Vector2i(x,y);var c:=C.cell(source,x,y)
     if c.code!=0 or c.corners.min()!=c.corners.max():continue
     var aid:int=g.tile_art.get(int(c.tile),-1)
     if aid<0 or g.arts[aid].labels!=[family,family,family,family]:continue
     var all:=true
     for d:Vector2i in g.DIRS:
      var q:=p+d;var nc:=C.cell(source,q.x,q.y);var nar:int=g.tile_art.get(int(nc.tile),-1)
      if nc.code!=0 or nc.corners!=c.corners or nar<0 or g.arts[nar].labels!=[family,family,family,family]:all=false;break
     if not all:continue
     verified+=1
     if aid!=g.tile_art.get(tiles[posmod(p.x,2)+2*posmod(p.y,2)],-2):misses+=1
  if verified<int(r.interior) or misses!=0:continue
  # A fully evidenced phase supersedes random standalone details.
  style={"source_sha256":g.source.source_sha256,"area":int(g.source.area),"family":family,"primary":ids[0],"base":tiles[0],"details":[],"standalone_count":0,"density":0.0,"phase_tiles":tiles,"phase_arts":ids,"phase_count":2 if checker else 4,"phase_witnesses":verified}
  if Inset.supports_source(int(g.source.area),str(g.source.source_sha256)):style.manual_insets=Inset.learn(g,style)
  return style
 var connected:=LocalPhase.learn(g,family)
 if not connected.is_empty() and Inset.supports_source(int(g.source.area),str(g.source.source_sha256)):connected.manual_insets=Inset.learn(g,connected)
 return connected if not connected.is_empty() else style
func palette_preview(g,family:int)->Texture2D:
 # A two-by-two swatch communicates the actual native pattern.
 # Generated solely for the editor preview; the AREA stores source refs.
 if not phases().any(func(r):return int(r.area)==int(g.source.area) and int(r.family)==family and r.sha==g.source.source_sha256) and LocalPhase.lookup(g,family).is_empty():return null
 var style:=learn(g,family)
 if not style.has("phase_tiles"):return null
 var swatch:=Image.create(32,32,false,Image.FORMAT_RGBA8)
 for y in 2:
  for x in 2:
   var texture:Texture2D=g.decoder.swatch(int(style.phase_tiles[x+2*y]))
   if texture==null or texture.get_image().get_size()!=Vector2i(16,16):return null
   swatch.blit_rect(texture.get_image(),Rect2i(0,0,16,16),Vector2i(x*16,y*16))
 return ImageTexture.create_from_image(swatch)


func _phase_tile(p:Vector2i,style:Dictionary,phase:int)->int:
 return int(style.phase_tiles[posmod(p.x+(phase&1),2)+2*posmod(p.y+((phase>>1)&1),2)])
func apply(g,style:Dictionary,core:Dictionary,desired:Dictionary,patch:Dictionary,local_patch:Dictionary,preview:Dictionary,external:Dictionary)->Dictionary:
 if not style.has("phase_tiles"):return super.apply(g,style,core,desired,patch,local_patch,preview,external)
 var candidates:Dictionary={}
 for p:Vector2i in core:
  if not g._interior(p) or g._target_sloped(p) or external.has(p):continue
  if g._target_tile(p)>0 and int(g._target_bytes[g._target_code+p.y*g._target_size.x+p.x])!=0:continue
  if desired.has(p) and desired[p]!=[style.family,style.family,style.family,style.family]:continue
  var aid:=_final_art(g,p,local_patch,external)
  if style.phase_arts.has(aid):candidates[p]=true
 # An interrupted or rectangular brush may reach two separate copied
 # rooms. Each connected floor follows its own neighboring native phase.
 var remaining:=candidates.duplicate();var applied:Dictionary={}
 while not remaining.is_empty():
  var component:Dictionary={};var context:Dictionary={};var pending:Array=[remaining.keys()[0]]
  while not pending.is_empty():
   var p:Vector2i=pending.pop_back()
   if not remaining.has(p):continue
   remaining.erase(p);component[p]=true;context[p]=true
   for d:Vector2i in g.DIRS:
    var q:=p+d;context[q]=true
    if remaining.has(q):pending.append(q)
  var count:int=style.phase_count
  var votes:Array[int]=[];votes.resize(count);votes.fill(0)
  for p:Vector2i in context:
   if not g._interior(p) or g._target_sloped(p):continue
   var previous:int=g._existing_tile(p);var aid:int=g.tile_art.get(previous,-1)
   if not style.phase_arts.has(aid):continue
   for phase in count:
    if aid==int(g.tile_art.get(_phase_tile(p,style,phase),-2)):votes[phase]+=1
  var phase:=0
  for candidate in range(1,count):
   if votes[candidate]>votes[phase]:phase=candidate
  for p:Vector2i in component:
   var aid:=_final_art(g,p,local_patch,external);var tile:=_phase_tile(p,style,phase)
   if aid==int(g.tile_art.get(tile,-2)) or not g._compatible(p,tile) or not g._paint_context_allowed(p,g.arts[g.tile_art[tile]]):continue
   var anchor:int=g._recipient_anchor(tile)
   if anchor<1:continue
   patch[p]=tile;local_patch[p]=tile;preview[p]=anchor;applied[p]=tile
 _automatic_local_insets(g,style,core,desired,patch,local_patch,preview,external,applied)
 return applied

## Organic whole motifs use the existing native deterministic sparse-site
## selector, but only where the *actual* four-cell phase and full ring fit.
## Unlike the decorative architectural insets, the source receipt explicitly
## identifies these motifs as natural ground and supplies their density.
func _automatic_local_insets(g,style:Dictionary,core:Dictionary,desired:Dictionary,patch:Dictionary,local_patch:Dictionary,preview:Dictionary,external:Dictionary,applied:Dictionary)->void:
 var pure:=[style.family,style.family,style.family,style.family]
 for m:Dictionary in style.get("manual_insets",[]):
  if float(m.get("automatic_density",0.0))<=0.0:continue
  var site:Dictionary={"density":m.automatic_density}
  for p:Vector2i in _anchor_candidates(core):
   if not g._interior(p) or not _motif_site(p,style,site):continue
   var z:int=g._height(g._target_bytes,g._target_size.x,p,0);var valid:=true
   for k:Vector2i in m.offsets.keys()+m.ring.keys():
    var q:=p+k
    if not _good_cell(g,q,z) or external.has(q) or (desired.has(q) and desired[q]!=pure) or _final_art(g,q,local_patch,external)!=int(g.tile_art.get(Inset.base_at(m,k),-1)):
     valid=false;break
   if not valid:continue
   for k:Vector2i in m.offsets:
    var q:=p+k;var tile:int=m.offsets[k]
    if not g._compatible(q,tile) or not g._paint_context_allowed(q,g.arts[g.tile_art[tile]]) or g._recipient_anchor(tile)<1:valid=false;break
   if not valid:continue
   for k:Vector2i in m.offsets:
    var q:=p+k;var tile:int=m.offsets[k]
    patch[q]=tile;local_patch[q]=tile;preview[q]=g._recipient_anchor(tile);applied[q]=tile

## Preserve explicit whole insets on a same-source brush. If a stroke
## overwrites only part of an inset, restore the untouched pieces to the
## correct local phase, not a single generic floor tile.
func reconcile(g,patch:Dictionary,local_patch:Dictionary,preview:Dictionary,external:Dictionary)->Dictionary:
 var restored:Dictionary=super.reconcile(g,patch,local_patch,preview,external)
 if not Inset.supports_source(int(g.source.area),str(g.source.source_sha256)):return restored
 var touched:Dictionary=patch.duplicate()
 for r:Dictionary in Inset.catalog():
  if int(r.area)!=int(g.source.area) or str(r.sha)!=g.source.source_sha256:continue
  var style:=learn(g,int(r.family))
  for m:Dictionary in style.get("manual_insets",[]):
   var anchors:Dictionary={}
   for p:Vector2i in touched:
    for k:Vector2i in m.offsets:
     var a:=p-k
     if _previous_motif(g,a,m):anchors[a]=true
   for a:Vector2i in anchors:
    var complete:=true
    for k:Vector2i in m.offsets:
     var q:=a+k
     if external.has(q) or _final_art(g,q,local_patch,external)!=int(g.tile_art.get(int(m.offsets[k]),-1)):complete=false;break
    if complete:continue
    for k:Vector2i in m.offsets:
     var q:=a+k
     if external.has(q) or _final_art(g,q,local_patch,external)!=int(g.tile_art.get(int(m.offsets[k]),-1)):continue
     var tile:=Inset.base_at(m,k);var anchor:int=g._recipient_anchor(tile)
     if anchor<1 or not g._compatible(q,tile) or not g._paint_context_allowed(q,g.arts[g.tile_art[tile]]):continue
     patch[q]=tile;local_patch[q]=tile;preview[q]=anchor;restored[q]=tile
 return restored
