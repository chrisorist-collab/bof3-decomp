extends RefCounted
## Retrofit repeated original 3x3 ground shade motifs beneath existing
## whole vegetation. Art changes only. Match crossed-pair op and actual sprite
## pixels, not merely the same name or texture word across AREAs.
const C:=preload("res://area_codec.gd")
const G:=preload("res://native_ground_palette.gd")
const T:=preload("res://native_tiles.gd")
const R:=preload("res://scene_records.gd")
const I:=preload("res://asset_inventory.gd")
const Grove:=preload("res://grove_source.gd")
const Protect:=preload("res://room_builder.gd")

static func signature(source:Dictionary,fragment:Dictionary,decoder:T)->String:
 if fragment.is_empty() or not C.Borrow.validate(source,int(fragment.preview_word)):return ""
 var size:Vector2i=fragment.preview_uv[3]-fragment.preview_uv[0]+Vector2i.ONE
 if size.x<64 or size.y<64:return ""
 var texture:=decoder.texture_word(int(fragment.preview_word),fragment.preview_uv,0,true)
 if texture==null:return ""
 var img:=texture.get_image()
 var digest:=HashingContext.new();digest.start(HashingContext.HASH_SHA256);digest.update(img.get_data())
 return "%d:%s:%s:%s"%[source.bundle[int(fragment.record)+3],str(size),str(img.get_size()),digest.finish().hex_encode()]

static func learn(source:Dictionary,family:int,ground:G=null)->Dictionary:
 var g:G=ground if ground!=null else G.new(source,T.new(source))
 if family<0 or family>=g.materials.size():return C.fail("Choose a native lawn material in Terrain autotiles.")
 var candidates:Dictionary={};var sites:Dictionary={}
 for r:Dictionary in R.scan(source).records:
  if not R.pair_type(int(r.op)):continue
  var f:=I.source_vegetation(source,int(r.offset))
  var sig:=signature(source,f,g.decoder)
  if sig.is_empty():continue
  var p:Vector2i=f.anchor
  if p.x<2 or p.y<2 or p.x>=source.width-2 or p.y>=source.height-2:continue
  if not sites.has(sig):sites[sig]={}
  sites[sig][p]=int(r.offset)
  var center:=C.cell(source,p.x,p.y);var z:int=center.corners[0]
  if not Grove._cap_ok(source,p,center,z):continue
  var offsets:Array=[];var lum:Array[float]=[];var valid:=true;var edge_total:=0;var edge_match:=0
  for y in range(-1,2):
   for x in range(-1,2):
    var q:=p+Vector2i(x,y);var c:=C.cell(source,q.x,q.y)
    if not Grove._cap_ok(source,q,c,z) or not g.tile_art.has(c.tile):valid=false;continue
    var art:Dictionary=g.arts[g.tile_art[c.tile]]
    if art.labels.size()!=4 or art.shadow_fraction>0.035 or art.deep_shadow_fraction>0.07:valid=false;continue
    for k in 4:
     var v:Vector2i=Vector2i(x,y)+G.CORNERS[k]
     if v.x in [-1,2] or v.y in [-1,2]:edge_total+=1;edge_match+=int(art.labels[k]==family)
    offsets.append(int(source.tiles)+4*int(c.tile));lum.append(g._luma(art.mean))
  if not valid or offsets.size()!=9 or edge_match*4<edge_total*3:continue
  var outer:float=0.0
  for i in [0,1,2,3,5,6,7,8]:outer+=lum[i]/8.0
  if outer-lum[4]<0.07:continue
  # Group exact source offsets by variant AND nine-cell motif. A one-off
  # observation or different sprite opcode/art never manufactures a motif.
  if not candidates.has(sig):candidates[sig]={}
  var key:=str(offsets);var row:Dictionary=candidates[sig].get(key,{"count":0,"offsets":offsets,"witness":p,"source_record":r.offset,"center_luma":lum[4],"outer_luma":outer,"positions":{}})
  if not row.positions.has(p):row.positions[p]=true;row.count+=1
  candidates[sig][key]=row
 var variants:Dictionary={};var observations:=0
 for sig:String in candidates:
  var best:Dictionary={};var ambiguous:=false
  for row:Dictionary in candidates[sig].values():
   if row.count<2:continue
   if best.is_empty() or row.count>best.count:best=row;ambiguous=false
   elif row.count==best.count:ambiguous=true
  if best.is_empty() or ambiguous:continue
  best.solid_count=0
  best.solid_witnesses=[]
  for p:Vector2i in best.positions:
   var solid:=true
   for y in range(-1,2):
    for x in range(-1,2):
     var code:int=C.cell(source,p.x+x,p.y+y).code
     if x==0 and y==0 and code in range(240,249):code=16
     if code!=16:solid=false
   if solid:best.solid_count+=1;best.solid_witnesses.append(p)
  variants[sig]=best;observations+=best.count
 if variants.is_empty():return C.fail("No repeated exact tree shade motif with this source lawn and actual vegetation variant.")
 return {"ok":true,"ground":g,"family":family,"variants":variants,"observations":observations,"partial":_partial_variants(source,family,g,variants,sites)}


static func _partial_variants(source:Dictionary,family:int,g:G,variants:Dictionary,sites:Dictionary)->Dictionary:
 # Only exact repeated source arrangements with the same center and native
 # shade cells. Distinct neighboring terrain remains completely untouched.
 var result:Dictionary={};var members:=g.shade_members(family)
 for sig:String in variants:
  var motif:Dictionary=variants[sig];var distinct:Dictionary={}
  for p:Vector2i in sites.get(sig,{}):
   var center:=C.cell(source,p.x,p.y);var z:int=center.corners[0]
   if not Grove._cap_ok(source,p,center,z):continue
   var valid:=true;var matches:Array[int]=[];var unmatched:Array[int]=[];var words:Array[int]=[];var classes:Array[int]=[]
   for y in range(-1,2):
    for x in range(-1,2):
     var q:=p+Vector2i(x,y);var c:=C.cell(source,q.x,q.y)
     if not Grove._cap_ok(source,q,c,z):valid=false;continue
     var index:=(y+1)*3+x+1;var offset:int=source.tiles+4*int(c.tile)
     var word:int=source.bundle.decode_u32(offset)
     if g.decoder.has_cycle(word) or C.Borrow.is_marker(word):valid=false;continue
     words.append(word)
     var code:int=c.code
     if index==4 and code in range(240,249):code=16
     if code not in [0,16]:valid=false;continue
     classes.append(code)
     if offset==int(motif.offsets[index]):matches.append(index)
     else:
      var labels:=g._material_labels(int(c.tile))
      if labels.size()!=4 or labels.has(-1):valid=false;continue
      if labels.all(func(label):return members.has(label)):valid=false;continue
      unmatched.append(index)
   if not valid or matches.size()<3 or not matches.has(4) or unmatched.is_empty() or words.size()!=9 or classes.size()!=9:continue
   var key:=str([words,classes]);var row:Dictionary=distinct.get(key,{"count":0,"words":words,"classes":classes,"matches":matches,"unmatched":unmatched,"witness":p,"source_record":sites[sig][p]})
   row.count+=1;distinct[key]=row
  for row:Dictionary in distinct.values():
   if row.count<2:continue
   if not result.has(sig):result[sig]=[]
   result[sig].append(row)
 return result

static func _partial_context(g:G,style:Dictionary,sig:String,anchor:Vector2i)->Dictionary:
 var selected:Dictionary={}
 for row:Dictionary in style.get("partial",{}).get(sig,[]):
  var valid:=true
  for i:int in row.unmatched:
   var p:=anchor+Vector2i(i%3-1,i/3-1)
   if not g._interior(p):valid=false;break
   var tile:=g._existing_tile(p)
   if tile<=0 or not g.known.has(tile) or g.source.bundle.decode_u32(int(g.source.tiles)+4*tile)!=int(row.words[i]):valid=false;break
  if not valid:continue
  # Exact unshaded base material or the exact already shaded motif at each
  # retained position; no painting across unrelated surfaces.
  for i:int in row.matches:
   var p:=anchor+Vector2i(i%3-1,i/3-1)
   if not g._interior(p):valid=false;break
   var old:=g._existing_tile(p)
   var tile:int=(int(style.variants[sig].offsets[i])-int(g.source.tiles))/4
   if old!=tile and g._material_labels(old)!=[style.family,style.family,style.family,style.family]:valid=false;break
  if not valid:continue
  if not selected.is_empty() and (selected.words!=row.words or selected.classes!=row.classes):return {}
  selected=row
 return selected

static func _placement_signature(doc:Dictionary,placement:Dictionary,media:String,cache:Dictionary)->String:
 var tpl:Dictionary=placement.template
 if not tpl.get("vegetation",false) or tpl.pieces.size()!=1 or tpl.facing!=0 or int(placement.get("condition",0x4001))!=0x4001:return ""
 var ref:Dictionary=tpl.pieces[0]
 if int(ref.category)!=6:return ""
 var area:int=ref.area
 if not cache.has(area):
  var src:=C.read_original(media,area)
  if not src.ok:return ""
  cache[area]={"source":src,"decoder":T.new(src)}
 var item:Dictionary=cache[area]
 if item.source.source_sha256!=ref.source_sha256:return ""
 var fragment:=I.source_vegetation(item.source,int(ref.offset))
 return signature(item.source,fragment,item.decoder)

static func plan(doc:Dictionary,target:Dictionary,style:Dictionary,indices:Array[int],base_materialized:Dictionary={})->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open an authored custom AREA200 draft.")
 if not style.get("ok",false):return style
 var mat:Dictionary=base_materialized if not base_materialized.is_empty() else C.materialize(doc,target);if not mat.ok:return mat
 var layout:=C.Blank.layout(doc,target);layout.bundle=mat.bundle
 var g:G=style.ground;g._prepare_target(target,doc,mat.bundle)
 var cache:Dictionary={int(g.source.area):{"source":g.source,"decoder":g.decoder}}
 var patch:Dictionary={};var preview_tiles:Dictionary={};var claimed:Dictionary={};var exact:Dictionary={}
 var trees:=0;var skipped:=0;var incompatible:=0;var protected:=0;var relief:=0;var already:=0
 for index in indices:
  if index<0 or index>=doc.composites.size():continue
  var placement:Dictionary=doc.composites[index]
  if not placement.template.get("vegetation",false):continue
  var sig:=_placement_signature(doc,placement,target.media_root,cache)
  if not style.variants.has(sig):incompatible+=1;continue
  var row:Dictionary=style.variants[sig];var anchor:=Vector2i(placement.x,placement.y)
  var root:=C.cell(layout,anchor.x,anchor.y);var z:int=root.corners[0]
  var partial:=_partial_context(g,style,sig,anchor)
  var solid_bed:bool=int(row.get("solid_count",0))>=2
  if solid_bed:
   for y in range(-1,2):
    for x in range(-1,2):
     var q:=anchor+Vector2i(x,y);var c:=C.cell(layout,q.x,q.y)
     if not c.get("ok",false) or c.code!=16 or c.corners!=[z,z,z,z]:solid_bed=false
  var footprint:Dictionary={};var local_patch:Dictionary={};var valid:=true;var reason:=""
  # Ignore the selected tree itself when testing protected placements.
  var rest:=doc.duplicate(false);rest.composites=doc.composites.duplicate();rest.composites.remove_at(index)
  for y in range(-1,2):
   for x in range(-1,2):
    var p:=anchor+Vector2i(x,y);footprint[p]=true
    if not g._interior(p):valid=false;reason="relief";continue
    var c:=C.cell(layout,p.x,p.y)
    if c.tile==0 or c.corners!=[z,z,z,z]:valid=false;reason="relief";continue
    var own_solid:bool=p==anchor or (placement.template.get("solid",false) and placement.template.has("native_vegetation") and int(placement.template.collision_width)==2 and p==anchor+Vector2i.RIGHT)
    var motif_index:=(y+1)*3+x+1
    if not partial.is_empty():
     if int(c.code)!=int(partial.classes[motif_index]):valid=false;reason="protected";continue
    elif not solid_bed and c.code!=0 and not (own_solid and c.code==16):valid=false;reason="protected";continue
    if claimed.has(p) or Protect._protected(rest,{p:true}):valid=false;reason="protected";continue
    for other:Dictionary in rest.composites:
     if other.template.get("vegetation",false) and (p==Vector2i(other.x,other.y) or p==Vector2i(other.x+1,other.y)):valid=false;reason="protected"
    if not partial.is_empty() and partial.unmatched.has(motif_index):continue
    var tile:int=(int(row.offsets[motif_index])-int(g.source.tiles))/4
    var old:=g._existing_tile(p)
    # Match same verified selected native lawn only, or that exact already
    # painted shade tile. Never replace a path, different-area art or
    # independent artistic shading.
    if old!=tile and g._material_labels(old)!=[style.family,style.family,style.family,style.family]:valid=false;reason="protected";continue
    if not g._compatible(p,tile):valid=false;reason="protected";continue
    local_patch[p]=tile
  if not valid or local_patch.size()!=(9 if partial.is_empty() else partial.matches.size()):
   skipped+=1
   if reason=="relief":relief+=1
   else:protected+=1
   continue
  trees+=1;claimed.merge(footprint);var changed:=0
  for p:Vector2i in local_patch:
   var tile:int=local_patch[p];exact[p]=tile
   if tile==g._existing_tile(p):continue
   patch[p]=tile;preview_tiles[p]=g._recipient_anchor(tile);changed+=1
  if changed==0:already+=1
 return {"ok":true,"patch":patch,"preview_tiles":preview_tiles,"foreign":g._foreign,"missing":{},"skipped":skipped+incompatible,"warning":"Exact native tree shade; unmatched or protected trees left alone.","exact":exact,"trees":trees,"incompatible":incompatible,"protected":protected,"relief":relief,"already":already}

## Repaint an explicitly selected former tree anchor, never an automatic
## whole-map sweep. Require the complete original motif and a flat, empty
## 5x5 context. Only the actual surrounding pure lawn variants may be used.
## This is a new native material repaint, not a claim to recover unknown
## pre-shade pixels. No metadata or native runtime format change required.
static func orphan_plan(doc:Dictionary,target:Dictionary,style:Dictionary,anchor:Vector2i)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open an authored custom AREA200 draft.")
 if not style.get("ok",false):return style
 var mat:=C.materialize(doc,target);if not mat.ok:return mat
 var layout:=C.Blank.layout(doc,target);layout.bundle=mat.bundle
 var g:G=style.ground;g._prepare_target(target,doc,mat.bundle)
 if not g._interior(anchor-Vector2i(2,2)) or not g._interior(anchor+Vector2i(2,2)):return C.fail("Select a former tree anchor with a complete two-cell lawn border.")
 var z:int=C.cell(layout,anchor.x,anchor.y).corners[0]
 var points:Dictionary={};var offsets:Array=[];var ring:Dictionary={};var core:Dictionary={}
 for y in range(-2,3):
  for x in range(-2,3):
   var p:=anchor+Vector2i(x,y);points[p]=true
   var c:=C.cell(layout,p.x,p.y)
   if c.tile==0 or c.code!=0 or c.corners!=[z,z,z,z]:return C.fail("Former shade and its border must be flat, open painted lawn.")
   var tile:=g._existing_tile(p)
   if tile<0 or not g.tile_art.has(tile):return C.fail("The selected area includes unrelated or unverified ground art.")
   if maxi(absi(x),absi(y))<=1:
    offsets.append(int(g.source.tiles)+4*tile);core[p]=true
   else:
    if g._material_labels(tile)!=[style.family,style.family,style.family,style.family]:return C.fail("Surrounding lawn is mixed with another material. No cells changed.")
    ring[tile]=int(ring.get(tile,0))+1
 if Protect._protected(doc,points):return C.fail("Existing object, route or interaction occupies the former tree site.")
 for placement:Dictionary in doc.composites:
  if placement.template.get("vegetation",false) and (points.has(Vector2i(placement.x,placement.y)) or points.has(Vector2i(placement.x+1,placement.y))):return C.fail("A tree or plant still occupies this area.")
 var witness:Dictionary={}
 for row:Dictionary in style.variants.values():
  if row.offsets==offsets:
   witness=row;break
 if witness.is_empty():return C.fail("No complete verified orphan shade motif at the selected anchor. No cells changed.")
 var choices:Array=[];var seed:=-1;var count:=0
 for tile:int in ring:
  var aid:int=g.tile_art[tile];var art:Dictionary=g.arts[aid]
  if int(g.source.tiles)+4*tile in witness.offsets or g._luma(art.mean)<float(witness.center_luma)+0.07 or art.shadow_fraction>0.035 or art.deep_shadow_fraction>0.07:return C.fail("Border contains shaded art, not a clean matching lawn. No cells changed.")
  choices.append({"tile":tile,"art":aid,"quality":0.0})
  if int(ring[tile])>count or (int(ring[tile])==count and tile<seed):seed=tile;count=ring[tile]
 var selection:Dictionary={}
 for p:Vector2i in core:selection[p]=seed
 # Two deterministic native edge-scoring sweeps, constrained to the
 # existing clean surrounding art variants, never shade or other material.
 for sweep in 2:
  var ordered:=core.keys()
  if sweep==1:ordered.reverse()
  for p:Vector2i in ordered:
   var tile:=g._pick_rows(p,choices,selection)
   if tile<0:return C.fail("No compatible surrounding native lawn swatch.")
   selection[p]=tile
 var previews:Dictionary={}
 for p:Vector2i in selection:previews[p]=g._recipient_anchor(selection[p])
 return {"ok":true,"patch":selection,"preview_tiles":previews,"foreign":g._foreign,"missing":{},"skipped":0,"warning":"Repaint using verified surrounding native lawn; this does not recover unknown previous artwork.","variants":ring.size()}
