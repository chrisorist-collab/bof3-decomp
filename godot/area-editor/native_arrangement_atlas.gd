extends RefCounted
## Source arrangement graph for verified shared terrain families.
## Every non-interior corner must be supported by a real same-height
## adjacent source corner, ultimately connected to an exact art anchor.
## No runtime map layout is copied and no new texture is synthesized.
const C:=preload("res://area_codec.gd")
const T:=preload("res://native_tiles.gd")
const SeedIndex:=preload("res://native_seed_identity.gd")
const GROUP:=[13,18,69]
const E:=[[0,1],[1,3],[2,3],[0,2]]
const O:=[[2,3],[0,2],[0,1],[1,3]]
var models:Dictionary={}
var atlases:Dictionary={}
var anchor_images:Dictionary={}
var fingerprints:Dictionary={}
var _orientations_ready:=false
var _shared_shades_ready:=false
var _shared_shades:Dictionary={}

var dynamic_enabled:=true
# Only the isolated audit enables discovery candidates that lack a receipt.
var candidate_mode:=false
var local_candidate_mode:=false
var _receipts:Array=[]
var _selected_group:Array[int]=[]
var _group_ready:=false
var _qualified_pairs:Dictionary={}

func group(primary)->Array[int]:
 if not _group_ready:
  _group_ready=true
  var area:int=primary.source.area
  if area in GROUP:_selected_group.assign(GROUP)
  elif dynamic_enabled and not primary.companions.possible(primary):
   _receipts=SeedIndex.qualified_pairs(primary)
   var local_receipts:=SeedIndex.qualified_pairs(primary,true)
   if not candidate_mode and not local_candidate_mode and _receipts.is_empty() and local_receipts.is_empty():return _selected_group
   var candidates:=SeedIndex.rank(primary)
   if not candidates.is_empty() and not local_candidate_mode:
    if not candidate_mode and _receipts.is_empty():return _selected_group
    _selected_group.append(area)
    for row:Dictionary in candidates.slice(0,SeedIndex.MAX_DONORS):_selected_group.append(int(row.area))
   elif candidates.is_empty() and (local_candidate_mode or not local_receipts.is_empty()):
    _receipts=local_receipts
    _selected_group.append(area)
 return _selected_group

func enabled(primary)->bool:
 return not group(primary).is_empty()

func use_family(primary,family:int)->bool:
 if int(primary.source.area) in GROUP:return true
 if not enabled(primary):return false
 if candidate_mode or local_candidate_mode:return true
 for pair:Vector2i in _receipts:
  if pair.x==family or pair.y==family:return true
 return false

## Local-only receipts must not change unrelated material combinations.
func local_label_allowed(primary,family:int,labels:Array)->bool:
 if group(primary).size()!=1:return true
 if local_candidate_mode:return true
 var ids:Array=[family]
 for f:int in labels:
  if not ids.has(f):ids.append(f)
 if ids.size()==1:return use_family(primary,family)
 if ids.size()!=2:return false
 ids.sort()
 return _receipts.has(Vector2i(ids[0],ids[1]))
func intentional_shade_pair(primary,labels:Array)->bool:
 # A shade palette can be painted explicitly; use the established local
 # shade transition rules rather than collapsing its distinct colors.
 if int(primary.source.area) in GROUP:return false
 for i in labels.size():
  for j in range(i+1,labels.size()):
   if labels[i]!=labels[j] and same_ground(primary,int(labels[i]),int(labels[j])):return true
 return false

func has_area(primary,area:int)->bool:
 return area in group(primary)

func donor(primary,area:int)->Dictionary:
 if area==int(primary.source.area):return {"source":primary.source,"decoder":primary.decoder,"model":primary}
 if models.has(area):return models[area]
 var s:=C.read_original(primary.source.media_root,area)
 if not s.ok:return {}
 if not int(primary.source.area) in GROUP and SeedIndex.source_sha(area)!=s.source_sha256:return {}
 var t:=T.new(s)
 models[area]={"source":s,"decoder":t,"model":load("res://native_ground_palette.gd").new(s,t)}
 return models[area]

func _anchor_images(primary)->void:
 if not anchor_images.is_empty():return
 for family in primary.materials.size():
  for aid:int in primary.materials[family].seeds:
   var tile:int=primary.arts[aid].floor
   if tile<0 or primary.arts[aid].occurrences<=0:continue
   var pix:PackedByteArray=primary.decoder.swatch(tile).get_image().get_data()
   var h:=hash(pix)
   if not anchor_images.has(h):anchor_images[h]=[]
   anchor_images[h].append({"family":family,"bytes":pix})

func _mapped(primary,model,decoder:T)->Dictionary:
 _anchor_images(primary)
 var direct:Dictionary={}
 for aid in model.arts.size():
  var art:Dictionary=model.arts[aid]
  if art.floor<0 or art.occurrences<=0:continue
  var pix:PackedByteArray=decoder.swatch(art.floor).get_image().get_data()
  var families:Dictionary={}
  for r in anchor_images.get(hash(pix),[]):
   if r.bytes==pix:families[r.family]=true
  if families.size()==1:direct[aid]=families.keys()[0]
 return direct

static func corner_samples(tex:Image)->Array:
 var result:Array=[]
 for k in 4:
  var mean:=Vector3.ZERO
  for x in 2:
   for y in 2:
    var c:=tex.get_pixel(15-x if k&1 else x,15-y if k&2 else y)
    mean+=Vector3(c.r,c.g,c.b)/4.0
  result.append(mean)
 return result

static func _near_family(sample:Vector3,mean:Vector3,means:Dictionary)->bool:
 var cost:=sample.distance_to(mean)
 if cost>0.16:return false
 # Color is a rejection check, not a source of positive material labels.
 for other:Vector3 in means.values():
  if sample.distance_to(other)+0.045<cost:return false
 return true

# Diagonal cells sharing a welded native vertex are independent witnesses
# for the corner. Side-neighbor-only propagation misses the small corner
# of a path when its only matching interior occurs diagonally.
func _diagonal_links(model)->Array:
 var links:Array=[]
 for aid in model.arts.size():links.append([{}, {}, {}, {}])
 var bytes:PackedByteArray=model.source.bundle
 var w:int=model.source.width;var h:int=model.source.height
 for y in range(1,h):
  for x in range(1,w):
   var vertex:=Vector2i(x,y)
   var art:Array=[];var height:Array=[]
   for k in 4:
    var p:Vector2i=vertex-model.CORNERS[k]
    art.append(int(model.tile_art.get(model._native_tile(bytes,w,p),-1)))
    height.append(model._height(bytes,w,p,k))
   for k in [0,1]:
    var j:int=3-k
    if art[k]<0 or art[j]<0 or height[k]!=height[j]:continue
    var a:int=art[k];var b:int=art[j]
    var ab:int=b*4+j;var ba:int=a*4+k
    links[a][k][ab]=int(links[a][k].get(ab,0))+1
    links[b][j][ba]=int(links[b][j].get(ba,0))+1
 return links


func _base_atlas(primary,area:int)->Dictionary:
 if atlases.has(area):return atlases[area]
 var d:=donor(primary,area)
 if d.is_empty():return {}
 var model=d.model
 var exact:=_mapped(primary,model,d.decoder)
 var diagonal:=_diagonal_links(model)
 var means:Dictionary={}
 for family:int in exact.values():means[family]=primary.arts[primary.materials[family].art].mean
 var colors:Array=[];var labels:Array=[];var proof:Array=[];var anchors:Dictionary={}
 for aid in model.arts.size():
  var art:Dictionary=model.arts[aid]
  colors.append(corner_samples(d.decoder.swatch(art.representative).get_image()))
  labels.append([-1,-1,-1,-1]);proof.append([0,0,0,0])
  if not exact.has(aid):continue
  var family:int=exact[aid];var good:=true
  for k in 4:
   if not _near_family(colors[aid][k],means[family],means):good=false;break
  if good:
   labels[aid]=[family,family,family,family];anchors[aid]=family
 # Anchor votes and bounded transitive links from actual original neighbors.
 # An ambiguity stays unresolved, rather than picking a close-looking tile.
 for pass_index in 5:
  var next:Array=labels.duplicate(true);var changed:=0
  for aid in model.arts.size():
   if anchors.has(aid) or model.arts[aid].occurrences<=0:continue
   var votes:Array=[{},{},{},{}]
   for k:int in model._observed[aid]:
    var bid:int=k/4;var dir:int=k%4;var count:int=model._observed[aid][k]
    for i in 2:
     var a:int=E[dir][i];var b:int=O[dir][i]
     var family:int=labels[bid][b]
     if family<0 or colors[aid][a].distance_to(colors[bid][b])>0.13 or not _near_family(colors[aid][a],means[family],means):continue
     votes[a][family]=int(votes[a].get(family,0))+count
   for i in 4:
    for edge:int in diagonal[aid][i]:
     var bid:int=edge/4;var j:int=edge%4
     var family:int=labels[bid][j]
     if family<0 or colors[aid][i].distance_to(colors[bid][j])>0.13 or not _near_family(colors[aid][i],means[family],means):continue
     votes[i][family]=int(votes[i].get(family,0))+int(diagonal[aid][i][edge])
    var top:=-1;var best:=0;var second:=0
    for family:int in votes[i]:
     var n:int=votes[i][family]
     if n>best:second=best;best=n;top=family
     elif n>second:second=n
    if top<0 or (second>0 and best<2*second):continue
    if labels[aid][i]!=top:next[aid][i]=top;changed+=1
    proof[aid][i]=best
  labels=next
  if changed==0:break
 var patterns:Dictionary={};var offsets:Dictionary={};var native_links:=0
 for aid in model.arts.size():
  var art:Dictionary=model.arts[aid]
  var l:Array=labels[aid]
  if l.has(-1) or art.occurrences<=0 or not C.Borrow.validate(d.source,art.word,true) or C.Borrow.is_marker(art.word) or d.decoder.has_cycle(art.word):continue
  var distinct:Dictionary={}
  for v:int in l:distinct[v]=true
  var mixed:=distinct.size()>1
  if mixed and (proof[aid].has(0) or art.shadow_fraction>0.035 or art.deep_shadow_fraction>0.07):continue
  if not mixed and not anchors.has(aid):continue
  var key:String=primary._pattern(l)
  if not patterns.has(key):patterns[key]=[]
  var quality:=0.0
  for k in 4:quality+=colors[aid][k].distance_to(means[l[k]])
  for tile:int in art.tiles:
   var r={"area":area,"tile":tile,"offset":int(d.source.tiles)+4*tile,"source_sha256":d.source.source_sha256,"word":art.word,"labels":l.duplicate(),"quality":quality,"proof":proof[aid].duplicate(),"edges":art.edges,"strips":art.edge_strips,"occ":art.occurrences,"flat_open":art.flat_open,"flat_solid":art.flat_solid,"relief_open":art.relief_open,"relief_solid":art.relief_solid,"slope_profiles":art.slope_profiles,"art":aid,"mixed":mixed}
   patterns[key].append(r);offsets[int(r.offset)]=r
  if mixed:native_links+=1
 var result:Dictionary={"patterns":patterns,"offsets":offsets,"mapped_families":means.keys(),"exact_anchors":anchors.size(),"mixed_arts":native_links}
 atlases[area]=result;return result

## The native descriptor format has orientation flags, but custom maps
## only store references to actual original descriptors. Recover a mask
## in a missing orientation only if its complete transformed native
## swatch matches a real flat-used source descriptor byte-for-byte.
func _complete_orientations(primary)->void:
 if _orientations_ready:return
 _orientations_ready=true
 var image_index:Dictionary={};var witnesses:Array=[]
 for area in group(primary):
  var a:=_base_atlas(primary,area);var d:=donor(primary,area)
  if a.is_empty() or d.is_empty():continue
  var seen:Dictionary={}
  for rows in a.patterns.values():
   for row:Dictionary in rows:
    if row.mixed and not seen.has(row.art):
     seen[row.art]=true;witnesses.append(row)
  for aid in d.model.arts.size():
   var art:Dictionary=d.model.arts[aid]
   if art.floor<0 or art.flat_open<1 or not C.Borrow.validate(d.source,art.word,true) or C.Borrow.is_marker(art.word) or d.decoder.has_cycle(art.word):continue
   var pixels:PackedByteArray=d.decoder.swatch(art.floor).get_image().get_data()
   var key:=hash(pixels)
   if not image_index.has(key):image_index[key]=[]
   image_index[key].append({"area":area,"art":aid,"pixels":pixels})
 var proposed:Dictionary={};var ambiguous:Dictionary={}
 for witness:Dictionary in witnesses:
  var d:=donor(primary,int(witness.area))
  for flip in 2:
   var img:Image=d.decoder.swatch(witness.tile).get_image().duplicate()
   var labels:Array=witness.labels.duplicate();var proof:Array=witness.proof.duplicate()
   if flip==1:
    img.flip_x();labels=[labels[1],labels[0],labels[3],labels[2]];proof=[proof[1],proof[0],proof[3],proof[2]]
   for turn in 4:
    var pixels:=img.get_data()
    for hit:Dictionary in image_index.get(hash(pixels),[]):
     if pixels!=hit.pixels:continue
     var key:=Vector2i(hit.area,hit.art)
     if ambiguous.has(key):continue
     var dst:=donor(primary,int(hit.area));var art:Dictionary=dst.model.arts[hit.art]
     var existing:Dictionary=atlases[hit.area].offsets.get(int(dst.source.tiles)+4*int(art.floor),{})
     # An independently inferred conflicting label is not overridden.
     if not existing.is_empty():continue
     if proposed.has(key):
      if not equivalent(primary,proposed[key].labels,labels):
       proposed.erase(key);ambiguous[key]=true
      continue
     proposed[key]={"labels":labels.duplicate(),"proof":proof.duplicate(),"witness":{"area":witness.area,"tile":witness.tile,"offset":witness.offset,"source_sha256":witness.source_sha256,"turn":turn,"mirror":bool(flip)}}
    img.rotate_90(CLOCKWISE);labels=[labels[2],labels[0],labels[3],labels[1]];proof=[proof[2],proof[0],proof[3],proof[1]]
 for key:Vector2i in proposed:
  var data:Dictionary=proposed[key];var d:=donor(primary,key.x);var art:Dictionary=d.model.arts[key.y]
  var a:Dictionary=atlases[key.x];var pattern:String=primary._pattern(data.labels)
  if not a.patterns.has(pattern):a.patterns[pattern]=[]
  for tile:int in art.tiles:
   var r:Dictionary={"area":key.x,"tile":tile,"offset":int(d.source.tiles)+4*tile,"source_sha256":d.source.source_sha256,"word":art.word,"labels":data.labels.duplicate(),"quality":0.1,"proof":data.proof.duplicate(),"edges":art.edges,"strips":art.edge_strips,"occ":art.occurrences,"flat_open":art.flat_open,"flat_solid":art.flat_solid,"relief_open":art.relief_open,"relief_solid":art.relief_solid,"slope_profiles":art.slope_profiles,"art":key.y,"mixed":true,"orientation_witness":data.witness}
   a.patterns[pattern].append(r);a.offsets[int(r.offset)]=r
  a["orientation_arts"]=int(a.get("orientation_arts",0))+1

func atlas(primary,area:int)->Dictionary:
 if not enabled(primary) or not has_area(primary,area):return {}
 _complete_orientations(primary)
 return atlases.get(area,{})


func for_ref(primary,row:Dictionary)->Dictionary:
 var cross:=cross_for_ref(primary,row)
 if not cross.is_empty():return cross
 if not enabled(primary) or not has_area(primary,int(row.area)):return {}
 var d:=donor(primary,int(row.area))
 if d.is_empty() or row.source_sha256!=d.source.source_sha256:return {}
 return atlas(primary,int(row.area)).get("offsets",{}).get(int(row.offset),{})

func local(primary,tile:int)->Dictionary:
 return atlas(primary,int(primary.source.area)).get("offsets",{}).get(int(primary.source.tiles)+4*tile,{})

func _edge_score(primary,entry:Dictionary,p:Vector2i,local_selected:Dictionary,external:Dictionary)->float:
 var cost:float=0.12*float(entry.quality)-0.025*log(float(entry.occ)+1.0)
 var own:=donor(primary,int(entry.area));var own_model=own.model
 for dir in 4:
  var q:Vector2i=p+primary.DIRS[dir]
  if not primary._interior(q) or not primary._same_edge(primary._target_bytes,primary._target_size.x,p,q,dir):continue
  var r:Dictionary={}
  if external.has(q):r=external[q]
  elif primary._existing_external.has(q) and not local_selected.has(q):r=for_ref(primary,primary._existing_external[q])
  else:
   var tile:int=local_selected.get(q,primary._existing_tile(q))
   r=local(primary,tile)
   if r.is_empty():
    var aid:int=primary.tile_art.get(tile,-1)
    if aid>=0:r={"area":int(primary.source.area),"art":aid,"strips":primary.arts[aid].edge_strips}
  if r.is_empty():continue
  for k in 4:cost+=0.35*entry.strips[dir][k].distance_to(r.strips[(dir+2)%4][k])
  if int(r.area)==int(entry.area) and r.has("art"):
   cost-=0.095*log(float(own_model._observed[int(entry.art)].get(int(r.art)*4+dir,0))+1.0)
 cost+=0.003*float(posmod(p.x*73+p.y*151+int(entry.tile)*31,101))/100.0
 return cost

## A shade relationship can be visible in one native map but not another
## sharing the exact same ground art. Transfer only mutually confirmed
## donor relationships whose two seed families each match a single
## primary family by exact swatch pixels. Pure brush context is unchanged.
func _learn_shared_shades(primary)->void:
 if _shared_shades_ready:return
 _shared_shades_ready=true
 for area in group(primary):
  var d:=donor(primary,area)
  if d.is_empty():continue
  var model=d.model;var exact:=_mapped(primary,model,d.decoder);var seed_matches:Dictionary={}
  for aid:int in exact:
   var seed:int=model.arts[aid].seed
   if seed<0:continue
   if not seed_matches.has(seed):seed_matches[seed]={}
   seed_matches[seed][int(exact[aid])]=true
  for seed:int in seed_matches:
   if seed_matches[seed].size()!=1:continue
   var a:int=seed_matches[seed].keys()[0]
   for peer:int in model.shade_members(seed):
    if peer==seed or not seed_matches.has(peer) or seed_matches[peer].size()!=1 or not model.shade_members(peer).has(seed):continue
    var b:int=seed_matches[peer].keys()[0]
    if a==b:continue
    _shared_shades[Vector2i(a,b)]=area
    _shared_shades[Vector2i(b,a)]=area


func same_ground(primary,a:int,b:int)->bool:
 # A linked color label is only an interpretation of a mixed corner.
 # Actual chosen art must independently pass the target surface check.
 if a==b:return true
 if a<0 or b<0:return false
 if primary.shade_members(a).has(b) and primary.shade_members(b).has(a):return true
 _learn_shared_shades(primary)
 return _shared_shades.has(Vector2i(a,b))

## A stroke can intentionally paint a darker native shade as a separate
## material. Never collapse its boundary into the existing lighter shade.
func _corner_matches(primary,actual:int,desired:Array,k:int)->bool:
 var wanted:int=desired[k]
 if actual==wanted:return true
 if not same_ground(primary,actual,wanted):return false
 if int(primary.source.area) in GROUP:return true
 for other:int in desired:
  if other!=wanted and (same_ground(primary,other,wanted) or same_ground(primary,actual,other)):return false
 return true

func equivalent(primary,a:Array,b:Array)->bool:
 if a.size()!=4 or b.size()!=4:return false
 for k in 4:
  if not _corner_matches(primary,int(a[k]),b,k):return false
 return true

func _variant_penalty(primary,actual:Array,desired:Array)->float:
 var cost:=0.0
 for k in 4:
  if actual[k]==desired[k]:continue
  if not _corner_matches(primary,int(actual[k]),desired,k):return INF
  cost+=0.10
 return cost
func pick(primary,labels:Array,p:Vector2i,local_selected:Dictionary,external:Dictionary)->Dictionary:
 if not enabled(primary):return {}
 var best:Dictionary={};var cost:=INF
 # Prefer the exact native corner arrangement. If absent, admit only a
 # genuine source pattern with a linked shade of the SAME ground family at
 # each corner. This folds native baked shading into the terrain topology.
 for pass_index in 2:
  for area in group(primary):
   if area==int(primary._target.area) and area!=int(primary.source.area):continue
   var a:=atlas(primary,area)
   var patterns:Dictionary=a.get("patterns",{})
   var keys:Array=[primary._pattern(labels)] if pass_index==0 else patterns.keys()
   for key:String in keys:
    var rows:Array=patterns.get(key,[])
    if rows.is_empty():continue
    var penalty:=_variant_penalty(primary,rows[0].labels,labels)
    if penalty==INF or (pass_index==1 and penalty==0.0):continue
    for r in rows:
     if not r.mixed or not primary._paint_context_allowed(p,r):continue
     if area==int(primary.source.area):
      if not primary._compatible(p,int(r.tile)):continue
     elif primary._recipient_anchor_word(int(r.word))<1:continue
     var score:=penalty+_edge_score(primary,r,p,local_selected,external)
     if score<cost:cost=score;best=r.duplicate();best["shade_substitution"]=penalty>0
  if not best.is_empty():return best
 return best
## Fit an unsupported brush fringe to the native mask vocabulary.
## Core vertices stay fixed. A one-vertex repair can only change four
## adjacent flat open cells, within one additional fringe cell.
## Every accepted change must reduce the number of unsupported masks.
## Compare the source-evidenced mixed mask vocabulary against the
## existing local flat brush before enabling a newly discovered pair.
## This avoids making another material worse merely because its AREA
## shares two unrelated fingerprints with a donor.
func pair_eligible(primary,p:Vector2i,labels:Array)->bool:
 if int(primary.source.area) in GROUP:return true
 if not _flat_open(primary,p) or intentional_shade_pair(primary,labels):return false
 var families:Array=[]
 for f:int in labels:
  if not families.has(f):families.append(f)
 families.sort()
 if families.size()!=2:return false
 var key:=Vector2i(families[0],families[1])
 if not candidate_mode and not local_candidate_mode and not _receipts.has(key):return false
 if _qualified_pairs.has(key):return _qualified_pairs[key]
 var local_count:=0;var verified_count:=0;var lost:=0;var cache:Dictionary={}
 for bits in range(1,15):
  var l:Array=[]
  for k in 4:l.append(families[1] if bits&(1<<k) else families[0])
  var old:bool=primary._pick(p,l,{})>=0
  var native:=_shape_exists(primary,p,l,cache)
  local_count+=int(old);verified_count+=int(native);lost+=int(old and not native)
 var approved:=lost==0 and verified_count>=local_count and verified_count>0
 _qualified_pairs[key]=approved
 return approved


# A separate exact-mask gate: no unobserved three/four-family blend or
# approximate shade interpretation is admitted as a native junction.
var junction_candidate_mode:=false
var junction_enabled:=true
var _junction_masks:Dictionary={}
var _junction_ready:=false


# Outside the pair-repair donor group: only explicit source-proven junction
# references may be used. Never enable unrelated two-material donor repair.
var cross_junction_candidate_mode:=false
var _cross_ready:=false
var _cross_masks:Dictionary={}
var _cross_verified:Dictionary={}
func _load_cross(primary)->void:
 if _cross_ready:return
 _cross_ready=true
 var path:="res://native-cross-junction-census.json" if cross_junction_candidate_mode else "res://native-cross-junction-qualification.json"
 if not FileAccess.file_exists(path):return
 var d:Variant=JSON.parse_string(FileAccess.get_file_as_string(path))
 if not d is Dictionary or not d.get("rows") is Array:return
 if d.get("format","")!=("BOF3-CROSS-JUNCTION-CENSUS-1" if cross_junction_candidate_mode else "BOF3-CROSS-JUNCTION-QUALIFICATION-1"):return
 for row:Dictionary in d.rows:
  if int(row.area)!=int(primary.source.area) or row.source_sha256!=primary.source.source_sha256:continue
  if not cross_junction_candidate_mode and not row.get("production_verified",false):continue
  for key:String in row.masks:
   var labels:Array=Array(key.split(",")).map(func(x):return int(x))
   if labels.size()!=4:continue
   var distinct:Dictionary={}
   for f:int in labels:distinct[f]=true
   if distinct.size()<3 or distinct.keys().any(func(f):return f<0 or f>=primary.materials.size() or primary.materials[f].source_context.flat_open<1):continue
   for ref:Dictionary in row.masks[key]:
    if int(ref.area)==int(primary.source.area) or int(ref.area)<0 or int(ref.area)>199 or int(ref.flat_open)<1:continue
    if not _cross_masks.has(key):_cross_masks[key]=[]
    _cross_masks[key].append(ref)

func _cross_rows(primary,key:String)->Array:
 _load_cross(primary)
 if not _cross_masks.has(key):return []
 if _cross_verified.has(key):return _cross_verified[key]
 var result:Array=[]
 for ref:Dictionary in _cross_masks[key]:
  var d:=donor(primary,int(ref.area))
  if d.is_empty() or d.source.source_sha256!=ref.source_sha256:continue
  var a:=_base_atlas(primary,int(ref.area));var row:Dictionary=a.get("offsets",{}).get(int(ref.offset),{})
  if row.is_empty() or not row.mixed or row.flat_open<1 or row.proof.has(0) or primary._pattern(row.labels)!=key:continue
  if row.proof.size()!=4 or ref.proof.size()!=4 or row.proof!=ref.proof.map(func(v):return int(v)):continue
  # The live atlas starts only from uniquely matched byte-identical seed art
  # and true same-height native corner links. A receipt is not art or proof.
  if int(row.flat_open)!=int(ref.flat_open):continue
  var entry:=row.duplicate();entry["junction"]=true;entry["cross_junction"]=true
  result.append(entry)
 _cross_verified[key]=result
 return result

func cross_for_ref(primary,ref:Dictionary)->Dictionary:
 if not junction_enabled:return {}
 _load_cross(primary)
 for key:String in _cross_masks:
  var admitted:=false
  for candidate:Dictionary in _cross_masks[key]:
   if int(candidate.area)==int(ref.area) and int(candidate.offset)==int(ref.offset) and candidate.source_sha256==ref.source_sha256:admitted=true;break
  if not admitted:continue
  for row:Dictionary in _cross_rows(primary,key):
   if int(row.area)==int(ref.area) and int(row.offset)==int(ref.offset) and row.source_sha256==ref.source_sha256:return row
 return {}


## The raw donor reference alone is not semantic ownership: a legacy
## two-material companion may select the same art. Interpret it as a
## junction only when every actual welded diagonal interior corroborates
## its exact corner family before the new stroke.
func cross_existing(primary,p:Vector2i)->Dictionary:
 if not _flat_open(primary,p) or not primary._existing_external.has(p):return {}
 var row:=cross_for_ref(primary,primary._existing_external[p])
 if row.is_empty():return {}
 for k in 4:
  var v:Vector2i=p+primary.CORNERS[k];var opposite:=3-k
  var q:Vector2i=v-primary.CORNERS[opposite]
  if not _flat_open(primary,q) or primary._height(primary._target_bytes,primary._target_size.x,q,opposite)!=primary._height(primary._target_bytes,primary._target_size.x,p,k):return {}
  var area:int=primary.source.area;var offset:int=int(primary.source.tiles)+4*primary._existing_tile(q)
  if primary._existing_external.has(q):
   var ref:Dictionary=primary._existing_external[q];area=int(ref.area);offset=int(ref.offset)
   if not area in _junction_groups(primary):return {}
   var d:=donor(primary,area)
   if d.is_empty() or ref.source_sha256!=d.source.source_sha256:return {}
  var atlas_row:Dictionary=_junction_atlas(primary,area).get("offsets",{}).get(offset,{})
  if atlas_row.is_empty() or atlas_row.mixed or atlas_row.flat_open<1 or not atlas_row.labels.all(func(f):return f==row.labels[k]):return {}
 return row

func _junction_allowed(primary,labels:Array)->bool:
 if not junction_enabled:return false
 var distinct:Dictionary={}
 for label:int in labels:
  if label<0:return false
  distinct[label]=true
 if distinct.size()<3:return false
 if not _junction_ready:
  _junction_ready=true
  _junction_masks=SeedIndex.junction_masks(primary)
 _load_cross(primary)
 if not junction_candidate_mode and not _junction_masks.has(primary._pattern(labels)) and not _cross_masks.has(primary._pattern(labels)):return false
 return not intentional_shade_pair(primary,labels)

func _junction_groups(primary)->Array:
 var selected:=group(primary)
 return [int(primary.source.area)] if selected.is_empty() else selected

func _junction_atlas(primary,area:int)->Dictionary:
 return atlas(primary,area) if enabled(primary) else _base_atlas(primary,area)

func junction_pick(primary,labels:Array,p:Vector2i,local_selected:Dictionary,external:Dictionary)->Dictionary:
 if not _junction_allowed(primary,labels) or not _flat_open(primary,p):return {}
 var key:String=primary._pattern(labels)
 var best:Dictionary={};var cost:=INF
 var normal:Array=_junction_groups(primary) if junction_candidate_mode or _junction_masks.has(key) else []
 for area:int in normal:
  if area==int(primary._target.area) and area!=int(primary.source.area):continue
  var a:=_junction_atlas(primary,area)
  for row:Dictionary in a.get("patterns",{}).get(key,[]):
   if not row.mixed or row.flat_open<1 or row.proof.has(0):continue
   if not primary._paint_context_allowed(p,row):continue
   if area==int(primary.source.area):
    if not primary._compatible(p,int(row.tile)):continue
   elif primary._recipient_anchor_word(int(row.word))<1:continue
   var score:=_edge_score(primary,row,p,local_selected,external)
   if score<cost:cost=score;best=row.duplicate()
 for row:Dictionary in _cross_rows(primary,key):
  if int(row.area)==int(primary._target.area) or not primary._paint_context_allowed(p,row) or primary._recipient_anchor_word(int(row.word))<1:continue
  var score:=_edge_score(primary,row,p,local_selected,external)
  if score<cost:cost=score;best=row.duplicate()
 if not best.is_empty():best["junction"]=true
 return best

## Recover a junction corner from the actual painted diagonal interior
## across the same welded vertex. All four corners must be witnessed by
## either the current stroke or a genuine flat-open pure native anchor.
## This recovers intent even if a previous incomplete two-material seam
## had to retain its old center descriptor. Only an exact native 3/4-way
## mask can be emitted; no two-way mask or geometry is changed.
func junction_reconcile(primary,p:Vector2i,labels:Array,vertices:Dictionary)->Array:
 if not junction_enabled or not _flat_open(primary,p):return labels
 if not _junction_ready:
  _junction_ready=true;_junction_masks=SeedIndex.junction_masks(primary)
 _load_cross(primary)
 if not junction_candidate_mode and _junction_masks.is_empty() and _cross_masks.is_empty():return labels
 var proposed:=labels.duplicate()
 for k in 4:
  var v:Vector2i=p+primary.CORNERS[k]
  var z:int=primary._height(primary._target_bytes,primary._target_size.x,p,k)
  if vertices.has(Vector3i(v.x,v.y,z)):continue
  var opposite:=3-k
  var q:Vector2i=v-primary.CORNERS[opposite]
  if not _flat_open(primary,q) or primary._height(primary._target_bytes,primary._target_size.x,q,opposite)!=z:return labels
  var area:int=primary.source.area;var offset:int=int(primary.source.tiles)+4*primary._existing_tile(q)
  if primary._existing_external.has(q):
   var ref:Dictionary=primary._existing_external[q];area=int(ref.area);offset=int(ref.offset)
   if not area in _junction_groups(primary):return labels
   var d:=donor(primary,area)
   if d.is_empty() or ref.source_sha256!=d.source.source_sha256:return labels
  var a:=_junction_atlas(primary,area)
  var row:Dictionary=a.get("offsets",{}).get(offset,{})
  if row.is_empty() or row.flat_open<1 or row.mixed or row.labels.size()!=4:return labels
  proposed[k]=int(row.labels[opposite])
 if proposed==labels or not _junction_allowed(primary,proposed):return labels
 if junction_pick(primary,proposed,p,{},{}).is_empty():return labels
 return proposed
func junction_existing(primary,p:Vector2i,family:int)->Dictionary:
 if not junction_enabled:return {}
 if not _junction_ready:
  _junction_ready=true;_junction_masks=SeedIndex.junction_masks(primary)
 _load_cross(primary)
 if primary._existing_external.has(p):
  var cross:=cross_existing(primary,p)
  if not cross.is_empty() and cross.labels.has(family):return cross
 if not junction_candidate_mode and _junction_masks.is_empty():return {}
 var area:int=primary.source.area;var offset:int=int(primary.source.tiles)+4*primary._existing_tile(p)
 if primary._existing_external.has(p):
  var ref:Dictionary=primary._existing_external[p];area=int(ref.area);offset=int(ref.offset)
  if not area in _junction_groups(primary):return {}
  var d:=donor(primary,area)
  if d.is_empty() or ref.source_sha256!=d.source.source_sha256:return {}
 var a:=_junction_atlas(primary,area)
 var row:Dictionary=a.get("offsets",{}).get(offset,{})
 if row.is_empty() or not row.labels.has(family) or row.flat_open<1 or not _junction_allowed(primary,row.labels) or (not junction_candidate_mode and not _junction_masks.has(primary._pattern(row.labels))):return {}
 return row
func _shape_exists(primary,p:Vector2i,labels:Array,cache:Dictionary)->bool:
 var key:String=primary._pattern(labels)
 if cache.has(key):return cache[key]
 var result:=false
 if labels.all(func(v):return v==labels[0]):
  result=primary._pick(p,labels,{})>=0
 else:
  for area in group(primary):
   if area==int(primary._target.area) and area!=int(primary.source.area):continue
   var a:=atlas(primary,area)
   for rows in a.patterns.values():
    if rows.is_empty() or not rows[0].mixed or not equivalent(primary,rows[0].labels,labels):continue
    for r:Dictionary in rows:
     if not primary._paint_context_allowed(p,r):continue
     if area==int(primary.source.area):
      if not primary._compatible(p,int(r.tile)):continue
     elif primary._recipient_anchor_word(int(r.word))<1:continue
     result=true;break
    if result:break
   if result:break
 cache[key]=result
 return result

func _flat_open(primary,p:Vector2i)->bool:
 if not primary._interior(p) or primary._target_tile(p)==0:return false
 if not primary._target_bytes[primary._target_code+p.y*primary._target_size.x+p.x] in [0,0xc0]:return false
 var z:int=primary._height(primary._target_bytes,primary._target_size.x,p,0)
 for k in range(1,4):
  if primary._height(primary._target_bytes,primary._target_size.x,p,k)!=z:return false
 return true

func _vertex_repair(primary,v:Vector2i,z:int,next:int,desired:Dictionary,original:Dictionary,core:Dictionary,vertices:Dictionary,family:int,other:int)->Dictionary:
 if vertices.has(Vector3i(v.x,v.y,z)):return {}
 var rows:Dictionary={}
 for j in 4:
  var q:Vector2i=v-primary.CORNERS[j]
  if core.has(q) or not _flat_open(primary,q) or primary._height(primary._target_bytes,primary._target_size.x,q,0)!=z:return {}
  if not original.has(q):
   var near:=false
   for d:Vector2i in primary.DIRS:
    if original.has(q+d):near=true;break
   if not near:return {}
  var old:Array=desired.get(q,primary._labels_at(q,family))
  if old.size()!=4 or old.has(-1) or not old.all(func(f):return same_ground(primary,f,family) or same_ground(primary,f,other)):return {}
  rows[q]={"corner":j,"value":next}
 return rows

func _repair_score(primary,moves:Array,desired:Dictionary,cache:Dictionary,family:int)->Dictionary:
 var rows:Dictionary={}
 for move:Dictionary in moves:
  for q:Vector2i in move:
   if not rows.has(q):
    var old:Array=desired.get(q,primary._labels_at(q,family))
    rows[q]=old.duplicate()
   rows[q][move[q].corner]=move[q].value
 var before:=0;var after:=0
 for q:Vector2i in rows:
  var old:Array=desired.get(q,primary._labels_at(q,family))
  before+=int(not _shape_exists(primary,q,old,cache))
  after+=int(not _shape_exists(primary,q,rows[q],cache))
 return {"gain":before-after,"remaining":after,"rows":rows}

func repair_fringe(primary,desired:Dictionary,core:Dictionary,vertices:Dictionary,family:int)->Dictionary:
 var changed:=0;var cache:Dictionary={};var original:Dictionary=desired.duplicate()
 for sweep in 4:
  var missing:Array=[]
  for p:Vector2i in desired:
   if _flat_open(primary,p) and pair_eligible(primary,p,desired[p]) and not _shape_exists(primary,p,desired[p],cache):missing.append(p)
  if missing.is_empty():break
  var progress:=0
  for p:Vector2i in missing:
   if _shape_exists(primary,p,desired[p],cache):continue
   var l:Array=desired[p]
   var other:=-1
   for f:int in l:
    if same_ground(primary,f,family):continue
    if other<0:other=f
    elif not same_ground(primary,f,other):other=-2;break
   if other<0:continue
   var best:Dictionary={};var gain:=0;var moves_count:=0
   var z:int=primary._height(primary._target_bytes,primary._target_size.x,p,0)
   var first:Array=[];var nearby:Array=[]
   for y in range(-1,3):
    for x in range(-1,3):
     var v:=p+Vector2i(x,y)
     for label in [family,other]:
      var move:=_vertex_repair(primary,v,z,label,desired,original,core,vertices,family,other)
      if move.is_empty():continue
      nearby.append({"v":v,"move":move})
      if x>=0 and x<=1 and y>=0 and y<=1:
       first.append({"v":v,"move":move})
       var result:=_repair_score(primary,[move],desired,cache,family)
       if result.remaining==0 and result.gain>gain:gain=result.gain;best=result.rows;moves_count=1
   # A single native corner can be missing because a neighboring inside
   # turn is missing as well. Evaluate the adjacent pair atomically.
   if gain==0:
    for a:Dictionary in first:
     for b:Dictionary in nearby:
      if a.v==b.v:continue
      var result:=_repair_score(primary,[a.move,b.move],desired,cache,family)
      if result.remaining==0 and result.gain>gain:gain=result.gain;best=result.rows;moves_count=2
   if gain>0:
    for q in best:desired[q]=best[q]
    changed+=moves_count;progress+=1
  if progress==0:break
 return {"changed_vertices":changed}


func texture(primary,row:Dictionary)->Texture2D:
 var d:=donor(primary,int(row.area))
 return d.decoder.swatch(int(row.tile)) if not d.is_empty() else null