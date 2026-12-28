extends "res://native_ground_detail.gd"
## Sparse multi-cell ground details are enrolled from exact source witnesses.
## The map stores the original floor descriptors, never reconstructed pixels.
const INDEX_PATH:="res://native-ground-motif-catalog.json"
static var _index_loaded:=false
static var _index:Array=[]
static var _source_index:Dictionary={}

static func source_catalog()->Array:
 if _index_loaded:return _index
 _index_loaded=true
 if not FileAccess.file_exists(INDEX_PATH):return _index
 var data:Variant=JSON.parse_string(FileAccess.get_file_as_string(INDEX_PATH))
 if not data is Dictionary or data.get("format","")!="BOF3-NATIVE-GROUND-MOTIF-1" or not data.get("areas",[]) is Array:return _index
 _index=data.areas
 for row:Dictionary in _index:_source_index[int(row.area)]=row.sha
 return _index

static func supports_source(area:int,sha:String)->bool:
 source_catalog()
 return _source_index.get(area,"")==sha

var catalog:Array=source_catalog()

func _learn(g,family:int)->Dictionary:
 var style:Dictionary=super._learn(g,family)
 var record:Dictionary={}
 for r in catalog:
  if int(r.area)==int(g.source.area) and int(r.family)==family and r.sha==g.source.source_sha256:record=r;break
 if record.is_empty():return style
 var base_tile:int=record.base;var base_art:int=g.tile_art.get(base_tile,-1)
 if base_art<0 or (not style.is_empty() and int(style.primary)!=base_art):return style
 if g.arts[base_art].labels!=[family,family,family,family]:return style
 var motifs:Array=[]
 for m in record.motifs:
  var offsets:Dictionary={};var ring:Dictionary={};var valid:=true
  for r in m.motif:
   var p:=Vector2i(int(r[0]),int(r[1]));var tile:=int(r[2]);var aid:int=g.tile_art.get(tile,-1)
   if aid<0 or g.arts[aid].labels!=[family,family,family,family] or g.decoder.has_cycle(int(g.arts[aid].word)) or g.arts[aid].floor!=tile:valid=false;break
   offsets[p]=tile
  if not valid:continue
  for p in offsets:
   for dy in range(-1,2):
    for dx in range(-1,2):
     var q:Vector2i=p+Vector2i(dx,dy)
     if not offsets.has(q):ring[q]=true
  var sites:=0
  for r in m.sites:
   var origin:=Vector2i(int(r[0]),int(r[1]));var z:int=C.cell(g.source,origin.x,origin.y).corners[0];var good:=true
   for p in offsets.keys()+ring.keys():
    var q:Vector2i=origin+p
    var cell:=C.cell(g.source,q.x,q.y)
    if cell.code!=0 or cell.corners!=[z,z,z,z] or cell.tile!=int(offsets.get(p,base_tile)):good=false;break
   sites+=int(good)
  if sites<2:continue
  motifs.append({"offsets":offsets,"ring":ring,"count":sites,"density":float(sites)/maxf(1.0,float(record.total_cells))})
 if motifs.is_empty():return style
 if style.is_empty():style={"source_sha256":g.source.source_sha256,"area":int(g.source.area),"family":family,"primary":base_art,"base":base_tile,"details":[],"standalone_count":0,"density":0.0}
 style.motifs=motifs
 return style

func _motif_site(p:Vector2i,style:Dictionary,m:Dictionary)->bool:
 var salt:int=int(style.area)*997+int(style.family)*127+95573
 var v:=_random(p,salt);var threshold:=1.0-pow(maxf(0.001,1.0-49.0*minf(float(m.density),0.018)),1.0/49.0)
 if v>=threshold:return false
 for dy in range(-3,4):
  for dx in range(-3,4):
   if dx==0 and dy==0:continue
   if _random(p+Vector2i(dx,dy),salt)<=v:return false
 return true

func _anchor_candidates(touched:Dictionary)->Array:
 var keys:Dictionary={}
 for p:Vector2i in touched:
  for dy in range(-2,2):
   for dx in range(-2,2):keys[p+Vector2i(dx,dy)]=true
 var arr:=keys.keys();arr.sort_custom(func(x,y):return x.y<y.y or (x.y==y.y and x.x<y.x))
 return arr

func _good_cell(g,q:Vector2i,z:int)->bool:
 return g._interior(q) and not g._target_sloped(q) and (g._target_tile(q)<=0 or int(g._target_bytes[g._target_code+q.y*g._target_size.x+q.x])==0) and int(g._height(g._target_bytes,g._target_size.x,q,0))==z

func _motif_valid(g,p:Vector2i,style:Dictionary,m:Dictionary,local_patch:Dictionary,external:Dictionary,want_existing:bool)->bool:
 if not g._interior(p):return false
 var z:int=g._height(g._target_bytes,g._target_size.x,p,0)
 for k:Vector2i in m.offsets.keys()+m.ring.keys():
  var q:=p+k
  if not _good_cell(g,q,z) or external.has(q):return false
  var tile:int=m.offsets.get(k,style.base) if want_existing else style.base
  if _final_art(g,q,local_patch,external)!=int(g.tile_art.get(tile,-1)):return false
 return true

func _previous_motif(g,p:Vector2i,m:Dictionary)->bool:
 for k:Vector2i in m.offsets:
  var q:=p+k
  if not g._interior(q) or g._existing_tile(q)!=int(m.offsets[k]):return false
 return true

func _restore(g,q:Vector2i,style:Dictionary,patch:Dictionary,local_patch:Dictionary,preview:Dictionary,restored:Dictionary)->void:
 var tile:int=style.base;var anchor:int=g._recipient_anchor(tile)
 if anchor<1 or not g._compatible(q,tile) or not g._paint_context_allowed(q,g.arts[g.tile_art[tile]]):return
 patch[q]=tile;local_patch[q]=tile;preview[q]=anchor;restored[q]=tile

func reconcile(g,patch:Dictionary,local_patch:Dictionary,preview:Dictionary,external:Dictionary)->Dictionary:
 var touched:Dictionary={}
 for p:Vector2i in patch:
  for dy in range(-1,2):
   for dx in range(-1,2):touched[p+Vector2i(dx,dy)]=true
 var candidates:=_anchor_candidates(touched);var restored:Dictionary={};var protected:Dictionary={}
 for r in catalog:
  if int(r.area)!=int(g.source.area) or r.sha!=g.source.source_sha256:continue
  var style:=learn(g,int(r.family))
  for motif in style.get("motifs",[]):
   for p:Vector2i in candidates:
    # Recognition follows exact native pieces even after a region is moved.
    if _motif_valid(g,p,style,motif,local_patch,external,true):
     for k:Vector2i in motif.offsets:protected[p+k]=true
     continue
    if not _previous_motif(g,p,motif):continue
    # Only a previously whole motif is dismantled; solitary valid variants stay independent.
    for k:Vector2i in motif.offsets:
     var q:=p+k
     if not g._interior(q) or g._target_sloped(q) or external.has(q) or _final_art(g,q,local_patch,external)!=int(g.tile_art.get(int(motif.offsets[k]),-1)):continue
     _restore(g,q,style,patch,local_patch,preview,restored)
 # Existing standalone detail rule, excluding the verified intact motifs.
 for p:Vector2i in touched:
  if protected.has(p) or not g._interior(p) or g._target_sloped(p) or external.has(p):continue
  var aid:=_final_art(g,p,local_patch,external)
  if aid<0:continue
  var family:int=g.arts[aid].seed
  if family<0 or family>=g.materials.size():continue
  var old_style:=learn(g,family)
  if old_style.is_empty() or not old_style.details.any(func(row):return int(row.art)==aid) or _ring(g,p,old_style,local_patch,external):continue
  _restore(g,p,old_style,patch,local_patch,preview,restored)
 return restored


func apply(g,style:Dictionary,core:Dictionary,desired:Dictionary,patch:Dictionary,local_patch:Dictionary,preview:Dictionary,external:Dictionary)->Dictionary:
 var applied:Dictionary=super.apply(g,style,core,desired,patch,local_patch,preview,external)
 if style.is_empty():return applied
 for motif in style.get("motifs",[]):
  for p:Vector2i in _anchor_candidates(core):
   if not _motif_site(p,style,motif) or not _motif_valid(g,p,style,motif,local_patch,external,false):continue
   var placements:Dictionary={};var valid:=true
   for k:Vector2i in motif.offsets:
    var q:=p+k;var tile:int=motif.offsets[k]
    if desired.has(q) and desired[q]!=[style.family,style.family,style.family,style.family]:valid=false;break
    var anchor:int=g._recipient_anchor(tile)
    if anchor<1 or not g._compatible(q,tile) or not g._paint_context_allowed(q,g.arts[g.tile_art[tile]]):valid=false;break
    placements[q]={"tile":tile,"anchor":anchor}
   if not valid:continue
   for q:Vector2i in placements:
    patch[q]=placements[q].tile;local_patch[q]=placements[q].tile;preview[q]=placements[q].anchor;applied[q]=placements[q].tile
 return applied
