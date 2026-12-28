extends RefCounted
## Reference-only custom AREA200 opaque floor composition. No stored art
## or binary masks: each shape is reconstructed from verified native evidence.
const C:=preload("res://area_codec.gd")
const T:=preload("res://native_tiles.gd")
const M:=preload("res://native_transition_mask.gd")
const G:=preload("res://native_ground_palette.gd")
const J:=preload("res://native_triple_join.gd")
const EVIDENCE:="res://native-cross-material-mask-evidence.json"
static var _media:=""
static var _sources:Dictionary={}
static var _models:Dictionary={}
static var _art:Dictionary={}
static var _library:Dictionary={}
static var _shapes:Dictionary={}
static var _images:Dictionary={}
static var _ready:=false
static func reset(media:String)->void:
 if _media==media:return
 _media=media;_sources.clear();_models.clear();_art.clear();_library.clear();_shapes.clear();_images.clear();_ready=false
static func donor(media:String,area:int)->Dictionary:
 reset(media)
 if not _sources.has(area):
  if _sources.size()>=16:
   var old:int=_sources.keys()[0];_sources.erase(old);_models.erase(old)
  var s:=C.read_original(media,area)
  if not s.ok:return {}
  _sources[area]={"source":s,"decoder":T.new(s),"inventory":C.Paint.inventory(s)}
 return _sources[area]
static func model(media:String,area:int):
 var d:=donor(media,area)
 if d.is_empty():return null
 if not _models.has(area):_models[area]=G.new(d.source,d.decoder)
 return _models[area]
static func sha(v:Variant)->bool:
 return v is String and v.length()==64 and v.is_valid_hex_number(false)
static func plain_ref(r:Dictionary)->Dictionary:
 return {"area":int(r.area),"offset":int(r.offset),"source_sha256":str(r.source_sha256)}
static func valid_ref(r:Dictionary)->bool:
 return r.has_all(["area","offset","source_sha256"]) and C.integer(r.area,0,199) and C.integer(r.offset,0,C.MAX_MAP_BYTES-4) and sha(r.source_sha256)
static func source_art(media:String,r:Dictionary)->Image:
 reset(media)
 if not valid_ref(r):return null
 var d:=donor(media,int(r.area))
 if d.is_empty() or d.source.source_sha256!=r.source_sha256:return null
 var key:=str(r.source_sha256)+":"+str(int(r.offset))
 if _art.has(key):return _art[key]
 var off:int=r.offset;var tile:int=(off-int(d.source.tiles))/4
 if off!=int(d.source.tiles)+4*tile or tile<1 or not (int(d.inventory.get(tile,0))&1) or off+4>d.source.bundle.size():return null
 var word:int=d.source.bundle.decode_u32(off)
 if not C.Borrow.validate(d.source,word,true) or C.Borrow.is_marker(word) or d.decoder.has_cycle(word) or word&0x8f00 or not C.CornerRecipe.flat_witness(d.source,tile):return null
 var tex:Texture2D=d.decoder.floor_texture_word(word)
 if tex==null:return null
 var im:=tex.get_image()
 if im.get_size()!=Vector2i(16,16):return null
 for y in 16:
  for x in 16:
   if im.get_pixel(x,y).a<0.99:return null
 if _art.size()>2048:_art.clear()
 _art[key]=im
 return im
static func shape_key(row:Array)->String:
 return JSON.stringify([int(row[0]),int(row[1]),str(row[2]),int(row[3]),int(row[4]),int(row[5])])
static func shape_valid(row:Variant)->bool:
 return row is Array and row.size()==6 and C.integer(row[0],0,199) and C.integer(row[1],0,C.MAX_MAP_BYTES-4) and sha(row[2]) and C.integer(row[3],0,3) and C.integer(row[4],0,1) and C.integer(row[5],0,1)
static func canonical(v:Dictionary)->Dictionary:
 var copy:=v.duplicate(true)
 for k in ["area","offset","mask","turn"]:copy[k]=int(copy[k])
 for i in copy.shapes.size():
  var r:Array=copy.shapes[i]
  copy.shapes[i]=[int(r[0]),int(r[1]),str(r[2]),int(r[3]),int(r[4]),int(r[5])]
 if copy.format=="opaque-native-3":
  copy.third=plain_ref(copy.third)
  for k in ["mask2","divider_mask"]:copy[k]=int(copy[k])
  copy.labels=copy.labels.map(func(v):return int(v))
  for k in ["shapes2","divider_shapes"]:
   for i in copy[k].size():
    var r:Array=copy[k][i]
    copy[k][i]=[int(r[0]),int(r[1]),str(r[2]),int(r[3]),int(r[4]),int(r[5])]
 return copy
static func shape_record_valid(v:Variant)->bool:
 if not v is Dictionary or v.size()!=7 or not v.has_all(["area","offset","source_sha256","mask","shapes","turn","format"]) or v.format!="opaque-native-1" or not valid_ref(v):return false
 if not C.integer(v.mask,1,14) or not C.integer(v.turn,0,3) or not v.shapes is Array or v.shapes.size() not in [1,2]:return false
 return v.shapes.all(func(r):return shape_valid(r))
static func binary_record(ref:Dictionary,mask:int,shapes:Array)->Dictionary:
 var r:=plain_ref(ref)
 r.merge({"format":"opaque-native-1","mask":mask,"turn":0,"shapes":shapes})
 return r
static func recipe_valid(v:Variant)->bool:
 if shape_record_valid(v):return true
 if not v is Dictionary or v.size()!=13 or not v.has_all(["area","offset","source_sha256","mask","shapes","turn","format","third","mask2","shapes2","divider_mask","divider_shapes","labels"]) or v.format!="opaque-native-3" or not valid_ref(v):return false
 if not v.third is Dictionary or v.third.size()!=3 or not valid_ref(v.third) or plain_ref(v)==plain_ref(v.third):return false
 if not C.integer(v.turn,0,3) or not v.labels is Array or v.labels.size()!=4 or not v.labels.all(func(f):return C.integer(f,0,2)):return false
 var labs:Array=v.labels.map(func(f):return int(f))
 if not [0,1,2].all(func(f):return labs.has(f)):return false
 if not C.integer(v.mask,1,14) or not C.integer(v.mask2,1,14) or int(v.mask)!=J.corner_mask(labs,1) or int(v.mask2)!=J.corner_mask(labs,2):return false
 if not v.shapes is Array or not v.shapes2 is Array or not v.divider_shapes is Array or not C.integer(v.divider_mask,0,14):return false
 if not shape_record_valid(binary_record(v,int(v.mask),v.shapes)) or not shape_record_valid(binary_record(v.third,int(v.mask2),v.shapes2)):return false
 var dm:int=v.divider_mask
 if dm==0:return v.divider_shapes.is_empty()
 return (dm&int(v.mask))==0 and (dm&int(v.mask2))==int(v.mask2) and shape_record_valid(binary_record(v.third,dm,v.divider_shapes))
static func triple_bits(media:String,b:Dictionary)->PackedByteArray:
 if not recipe_valid(b) or b.format!="opaque-native-3":return PackedByteArray()
 var one:=shape_bits(media,binary_record(b,int(b.mask),b.shapes))
 var two:=shape_bits(media,binary_record(b.third,int(b.mask2),b.shapes2))
 var split:=PackedByteArray()
 if int(b.divider_mask)>0:
  split=shape_bits(media,binary_record(b.third,int(b.divider_mask),b.divider_shapes))
  if split.size()!=256:return PackedByteArray()
 return J.join(one,two,b.labels.map(func(f):return int(f)),split)
static func _corner_ok(bits:PackedByteArray,mask:int)->bool:
 for k in 4:
  var good:=0
  for y in 4:
   for x in 4:
    var index:=(15-y if k&2 else y)*16+(15-x if k&1 else x)
    good+=int(bits[index]==((mask>>k)&1))
  if good<12:return false
 return true
static func library(media:String)->Dictionary:
 reset(media)
 if _ready:return _library
 _ready=true
 var data:Variant=JSON.parse_string(FileAccess.get_file_as_string(EVIDENCE))
 if not data is Dictionary or data.get("format","")!="BOF3-CROSS-MATERIAL-MASK-1":return _library
 var proofs:Dictionary={};var profiles:Dictionary={}
 for r:Dictionary in data.sources:
  var area:int=r.area;var g=model(media,area)
  if g==null or g.source.source_sha256!=r.sha:continue
  var fa:int=r.families[0];var fb:int=r.families[1]
  if fa<0 or fb<0 or fa>=g.materials.size() or fb>=g.materials.size():continue
  var key:="%d:%d:%d"%[area,fa,fb]
  if not proofs.has(key):
   proofs[key]=M.source_rows(g,fa,fb);profiles[key]=[M.samples(g,fa),M.samples(g,fb)]
  var witness:Dictionary={}
  for w in proofs[key]:
   if int(w.tile)==int(r.tile) and int(w.offset)==int(r.offset) and w.labels.map(func(v):return int(v))==r.labels.map(func(v):return int(v)) and w.witness==Vector2i(int(r.witness[0]),int(r.witness[1])):witness=w;break
  if witness.is_empty():continue
  var t:Texture2D=g.decoder.swatch(int(r.tile))
  if t==null:continue
  var result:=M.extract(t.get_image(),witness.labels,fb,profiles[key][0],profiles[key][1])
  if result.is_empty() or C.sha256(result.bits)!=r.mask_sha256 or result.strong<125 or result.unknown>32 or result.corner_counts.min()<12:continue
  for variant in M.variants(result.bits):
   var mask:=M.transform_mask(int(r.mask),variant)
   if not _corner_ok(variant.bits,mask):continue
   var ref:Array=[area,int(r.offset),str(r.mask_sha256),int(variant.turns),int(variant.mirror),int(variant.inverse)]
   var shape:Dictionary={"bits":variant.bits,"mask":mask,"shapes":[ref]}
   _shapes[shape_key(ref)]=shape
   if not _library.has(mask):_library[mask]=[]
   if not _library[mask].any(func(v):return v.bits==shape.bits):_library[mask].append(shape)
 for mask in [6,9]:
  if _library.has(mask):continue
  var ones:Array=[]
  for k in 4:
   if mask&(1<<k):ones.append(1<<k)
  if not _library.has(ones[0]) or not _library.has(ones[1]):continue
  var joined:Array=[]
  for a in _library[ones[0]]:
   for b in _library[ones[1]]:
    var bits:=PackedByteArray();bits.resize(256)
    for i in 256:bits[i]=int(bool(a.bits[i]) or bool(b.bits[i]))
    if not _corner_ok(bits,mask) or joined.any(func(v):return v.bits==bits):continue
    joined.append({"bits":bits,"mask":mask,"shapes":[a.shapes[0],b.shapes[0]]})
  if not joined.is_empty():_library[mask]=joined
 return _library
static func shape_bits(media:String,b:Dictionary)->PackedByteArray:
 library(media)
 if not shape_record_valid(b):return PackedByteArray()
 var bits:=PackedByteArray();var mask:=0
 for ref in b.shapes:
  var shape:Dictionary=_shapes.get(shape_key(ref),{})
  if shape.is_empty():return PackedByteArray()
  if b.shapes.size()==2 and int(shape.mask) not in [1,2,4,8]:return PackedByteArray()
  mask|=int(shape.mask)
  if bits.is_empty():bits=shape.bits.duplicate()
  else:
   for i in 256:bits[i]=int(bool(bits[i]) or bool(shape.bits[i]))
 if mask!=int(b.mask) or (b.shapes.size()==2 and mask not in [6,9]) or not _corner_ok(bits,mask):return PackedByteArray()
 return bits
static func image(media:String,r:Dictionary)->Image:
 reset(media)
 if not r.has("blend") or not recipe_valid(r.blend) or not valid_ref(r) or int(r.area)==int(r.blend.area):return null
 var b:Dictionary=canonical(r.blend);var key:=JSON.stringify([plain_ref(r),b],"",true)
 if _images.has(key):return _images[key]
 var aa:=source_art(media,r);var bb:=source_art(media,b)
 if aa==null or bb==null:return null
 var im:Image=null
 if b.format=="opaque-native-3":
  if int(r.area)==int(b.third.area):return null
  var cc:=source_art(media,b.third)
  im=J.compose([aa,bb,cc],triple_bits(media,b))
 else:
  var bits:=shape_bits(media,b)
  if bits.size()!=256:return null
  im=M.compose(aa,bb,bits)
 if im==null:return null
 for i in int(b.turn):im.rotate_90(CLOCKWISE)
 if _images.size()>2048:_images.clear()
 _images[key]=im
 return im
static func material_choice(source:Dictionary,swatch:Dictionary)->Dictionary:
 if not source.get("ok",false) or swatch.get("kind","")!="ground_material" or not str(swatch.get("fixture_role","")).is_empty() or int(swatch.get("source_context",{}).get("flat_open",0))<1:return {}
 return {"area":int(source.area),"source_sha256":str(source.source_sha256),"family":int(swatch.family),"label":str(swatch.name)}
static func eligible(media:String,r:Dictionary,choice:Dictionary)->bool:
 if r.is_empty() or choice.is_empty() or int(r.area)!=int(choice.area) or r.source_sha256!=choice.source_sha256 or r.has("orientation") or r.has("join"):return false
 var g=model(media,int(r.area))
 if g==null or g.source.source_sha256!=choice.source_sha256:return false
 var tile:int=(int(r.offset)-int(g.source.tiles))/4
 var art:int=g.tile_art.get(tile,-1)
 if art<0 or int(choice.family)>=g.materials.size() or int(choice.family)<0:return false
 # Native four-corner material identity and flat source witness. Preserve
 # the actual authored variation (which need not be the canonical seed).
 var labels:Array=g._material_labels(tile)
 if labels.size()!=4 or not labels.all(func(v):return int(v)==int(choice.family)) or int(g.arts[art].flat_open)<1:return false
 return source_art(media,r)!=null
static func point(r:Dictionary)->Vector2i:return Vector2i(int(r.x),int(r.y))
static func edge_gap(a:Image,b:Image,d:int)->float:
 var gap:=0.0
 for i in 16:
  var c:Color=a.get_pixel(15,i) if d==1 else a.get_pixel(i,15) if d==2 else a.get_pixel(0,i) if d==3 else a.get_pixel(i,0)
  var e:Color=b.get_pixel(0,i) if d==1 else b.get_pixel(i,0) if d==2 else b.get_pixel(15,i) if d==3 else b.get_pixel(i,15)
  gap+=Vector3(c.r-e.r,c.g-e.g,c.b-e.b).length()/16.0
 return gap
static func local_ref(target:Dictionary,row:Dictionary)->Dictionary:
 return {"x":int(row.x),"y":int(row.y),"area":int(target.area),"offset":int(target.tiles)+4*int(row.tile),"source_sha256":target.source_sha256}
static func redundant_local(target:Dictionary,cell:Dictionary,r:Dictionary)->bool:
 return not cell.is_empty() and int(r.area)==int(target.area) and r.source_sha256==target.source_sha256 and int(r.offset)==int(target.tiles)+4*int(cell.tile)

static func plan(doc:Dictionary,target:Dictionary,a:Dictionary,b:Dictionary,region:Array=[],prior:Dictionary={})->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Cross-AREA blends are for authored custom AREA200 only.")
 if a.is_empty() or b.is_empty() or int(a.area)==int(b.area):return C.fail("Capture two different native Terrain autotile sources.")
 var media:String=target.media_root;var masks:=library(media)
 if masks.size()!=14:return C.fail("The qualified native shape sources are not available on this media; existing ground unchanged.")
 var compiled:=C.materialize(doc,target)
 if not compiled.ok:return compiled
 var l:=C.Blank.layout(doc,target);l.bundle=compiled.bundle
 var refs:Dictionary={};var map:Dictionary={};var images:Dictionary={};var a_cells:Dictionary={};var b_cells:Dictionary={}
 var selected:Dictionary={};var halo:Dictionary={}
 for p in region:selected[p]=true
 for p:Vector2i in selected:
  for y in range(-1,2):
   for x in range(-1,2):halo[p+Vector2i(x,y)]=true
 var local_cells:Dictionary={}
 for r:Dictionary in doc.get("borrowed_tiles",[]):refs[point(r)]=r
 var working:=refs.duplicate(false)
 for cell:Dictionary in doc.get("blank_cells",[]):
  var p:=point(cell);local_cells[p]=cell
  if int(target.area) in [int(a.area),int(b.area)] and not working.has(p) and (halo.is_empty() or halo.has(p)):working[p]=local_ref(target,cell)
 for p:Vector2i in working:
  var r:Dictionary=working[p]
  if not halo.is_empty() and not halo.has(p):continue
  var c:=C.cell(l,p.x,p.y)
  if c.code!=0 or c.corners.min()!=c.corners.max():continue
  var belongs:bool=r.has("blend") and r.blend.format=="opaque-native-1" and eligible(media,r,a) and eligible(media,r.blend,b)
  # Existing blends for another pair are never treated as pure donors or
  # overwritten; their actual rendered edge remains part of the context.
  if r.has("blend") and not belongs:
   var other:=image(media,r)
   if other!=null:images[p]=other;map[p]=int(c.corners[0])
   continue
  if eligible(media,r,a):a_cells[p]=r
  elif not r.has("blend") and eligible(media,r,b):b_cells[p]=r
  else:continue
  var im:=image(media,r) if belongs and not selected.is_empty() and not selected.has(p) else source_art(media,r)
  if im!=null:images[p]=im;map[p]=int(c.corners[0])
 var candidate:=doc.duplicate(true);var next_refs:Dictionary=refs.duplicate(true)
 var pending:Dictionary={};var context:Dictionary={};var skipped:=0
 for p:Vector2i in a_cells:
  if not selected.is_empty() and not selected.has(p):continue
  # All four vertices are evaluated against actual adjacent pure foreground
  # cells at the same signed height, not a guessed global color identity.
  var mask:=0;var bs:Dictionary={}
  for k in 4:
   var v:Vector2i=p+G.CORNERS[k]
   for qk in 4:
    var q:Vector2i=v-G.CORNERS[qk]
    if b_cells.has(q) and map[q]==map[p]:mask|=1<<k;bs[q]=b_cells[q]
  var old:Dictionary=next_refs.get(p,a_cells[p].duplicate(true))
  if old.has("blend") and eligible(media,old.blend,b):
   old.erase("blend")
   if redundant_local(target,local_cells.get(p,{}),old):next_refs.erase(p)
   else:next_refs[p]=old
  if mask<1 or mask>14:
   if mask==15:skipped+=1
   continue
  var candidates:Array=[]
  # Prefer nearest actual painted foreground donor; ties consider existing
  # varied seed textures and fit the boundary. Never replace either base.
  var nearest:=INF
  for q:Vector2i in bs:nearest=minf(nearest,p.distance_squared_to(q))
  var old_ref:Dictionary=prior.get(p,{})
  if old_ref.has("blend") and old_ref.blend.format=="opaque-native-1" and plain_ref(old_ref)==plain_ref(old) and eligible(media,old_ref.blend,b):
   var world_mask:int=M.transform_mask(int(old_ref.blend.mask),{"turns":int(old_ref.blend.turn),"mirror":0,"inverse":0})
   var donor_still_here:=bs.keys().any(func(q):return p.distance_squared_to(q)==nearest and plain_ref(bs[q])==plain_ref(old_ref.blend))
   if world_mask==mask and donor_still_here:
    var old_image:=image(media,old_ref)
    if old_image!=null:
     old.blend=old_ref.blend.duplicate(true);next_refs[p]=old;images[p]=old_image;continue
  for q:Vector2i in bs:
   if p.distance_squared_to(q)>nearest:continue
   var foreground:Dictionary=plain_ref(bs[q]);var base:Image=images[p];var fg:Image=images[q]
   for shape in masks[mask]:
    var blend:Dictionary=foreground.duplicate(true)
    blend.merge({"format":"opaque-native-1","mask":mask,"turn":0,"shapes":shape.shapes.duplicate(true)})
    var tex:=M.compose(base,fg,shape.bits)
    if tex!=null:candidates.append({"blend":blend,"image":tex})
  if candidates.is_empty():skipped+=1;continue
  pending[p]=candidates;context[p]=images[p];images[p]=candidates[0].image
 # Fit exact touched edge pixels to local neighbor art over multiple sweeps.
 var points:=pending.keys();points.sort_custom(func(x,y):return x.y<y.y or (x.y==y.y and x.x<y.x))
 var chosen:Dictionary={}
 for sweep in 3:
  for p:Vector2i in points:
   var best:=INF;var row:Dictionary={}
   for trial:Dictionary in pending[p]:
    var cost:=0.0
    for d in 4:
     var q:Vector2i=p+G.DIRS[d]
     if images.has(q) and map.get(q,-999)==map[p]:cost+=edge_gap(trial.image,images[q],d)
    if cost<best:best=cost;row=trial
   if not row.is_empty():chosen[p]=row;images[p]=row.image
 for p:Vector2i in chosen:
  var row:Dictionary=next_refs.get(p,a_cells[p].duplicate(true));row.blend=chosen[p].blend;next_refs[p]=row
 candidate.borrowed_tiles=next_refs.values();candidate=C.canonical(candidate)
 if candidate==doc:return {"ok":true,"document":doc,"bundle":compiled.bundle,"blended":chosen.size(),"skipped":skipped,"changed":false}
 var checked:=C.materialize(candidate,target)
 if not checked.ok:return checked
 if checked.bundle!=compiled.bundle or checked.width_table!=compiled.width_table:return C.fail("Blend authoring must preserve original geometry and collision.")
 return {"ok":true,"document":candidate,"bundle":checked.bundle,"blended":chosen.size(),"skipped":skipped,"changed":candidate!=doc}
static func clear(doc:Dictionary,target:Dictionary,region:Array=[])->Dictionary:
 if int(doc.get("target_area",-1))!=200:return C.fail("Cross-AREA blends are custom AREA200 only.")
 var selected:Dictionary={};for p in region:selected[p]=true
 var candidate:=doc.duplicate(true);var n:=0;var kept:Array=[];var cells:Dictionary={}
 for cell in candidate.get("blank_cells",[]):cells[point(cell)]=cell
 for r in candidate.get("borrowed_tiles",[]):
  if r.has("blend") and (selected.is_empty() or selected.has(point(r))):
   r.erase("blend");n+=1
   if redundant_local(target,cells.get(point(r),{}),r):continue
  kept.append(r)
 candidate.borrowed_tiles=kept;C.normalize_schema(candidate)
 var checked:=C.materialize(candidate,target)
 return {"ok":true,"document":C.canonical(candidate),"bundle":checked.bundle,"changed":n} if checked.ok else checked

## Local live reflow: a user stroke can change fringe cells outside its
## explicit brush centers. Compare actual before/after floor identities,
## then include every shared corner (a one-cell halo). No unrelated edit
## forces a whole-map refresh or changes a different material pair.
static func live_reflow(before:Dictionary,after:Dictionary,target:Dictionary,a:Dictionary,b:Dictionary)->Dictionary:
 var untouched:Dictionary={"ok":true,"document":after,"changed":false,"ref_changes":0}
 if before==after or int(after.get("target_area",-1))!=200 or a.is_empty() or b.is_empty() or int(a.area)==int(b.area):return untouched
 var old_refs:Dictionary={};var new_refs:Dictionary={};var old_cells:Dictionary={};var new_cells:Dictionary={}
 for r in before.get("borrowed_tiles",[]):old_refs[point(r)]=r
 for r in after.get("borrowed_tiles",[]):new_refs[point(r)]=r
 for r in before.get("blank_cells",[]):old_cells[point(r)]=r
 for r in after.get("blank_cells",[]):new_cells[point(r)]=r
 var changed:Dictionary={};var region:Dictionary={}
 for maps in [[old_refs,new_refs],[old_cells,new_cells]]:
  for p in maps[0]:
   if maps[0][p]!=maps[1].get(p,{}):changed[p]=true
  for p in maps[1]:
   if maps[1][p]!=maps[0].get(p,{}):changed[p]=true
 var has_a:=false;var has_b:=false;var prior_pair:=false
 for p:Vector2i in changed:
  for y in range(-1,2):
   for x in range(-1,2):
    var q:=p+Vector2i(x,y);region[q]=true
    var r:Dictionary=new_refs.get(q,{})
    if r.is_empty() and new_cells.has(q):r=local_ref(target,new_cells[q])
    has_a=has_a or int(r.get("area",-1))==int(a.area)
    has_b=has_b or int(r.get("area",-1))==int(b.area)
    var previous:Dictionary=old_refs.get(q,{})
    prior_pair=prior_pair or (previous.has("blend") and int(previous.area)==int(a.area) and int(previous.blend.area)==int(b.area))
 if region.is_empty() or (not (has_a and has_b) and not prior_pair):return untouched
 var adjusted:=plan(after,target,a,b,region.keys(),old_refs)
 if not adjusted.ok:return adjusted
 var n:=0
 var final_refs:Dictionary={}
 for r in adjusted.document.get("borrowed_tiles",[]):
  final_refs[point(r)]=r
  if r!=new_refs.get(point(r),{}):n+=1
 for p in new_refs:
  if not final_refs.has(p):n+=1
 adjusted.ref_changes=n
 return adjusted