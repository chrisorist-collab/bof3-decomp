extends RefCounted
## Native repeated tree motifs on a flat cross-source transition. These
## substitutions keep the authored transition and do not extend a shadow
## onto an unrelated material whose actual sprite/ground motif is unknown.
const X:=preload("res://cross_area_blend.gd")
const C:=preload("res://area_codec.gd")
const G:=preload("res://native_ground_palette.gd")
const TS:=preload("res://tree_shade.gd")
const Protect:=preload("res://room_builder.gd")
var styles:Dictionary={}
var sprite_cache:Dictionary={}

func clear()->void:
 styles.clear();sprite_cache.clear()

static func source_delta(delta:Vector2i,turn:int)->Vector2i:
 var p:=delta
 for i in turn:p=Vector2i(p.y,-p.x)
 return p

func _source_motif(media:String,ref:Dictionary,sig:String,delta:Vector2i)->Dictionary:
 var g:G=X.model(media,int(ref.area))
 if g==null or g.source.source_sha256!=ref.source_sha256:return {}
 var tile:int=(int(ref.offset)-int(g.source.tiles))/4
 if tile<1 or int(ref.offset)!=int(g.source.tiles)+4*tile:return {}
 var labs:=g._material_labels(tile)
 if labs.size()!=4 or labs[0]<0 or not labs.all(func(v):return v==labs[0]):return {}
 var k:="%s:%d"%[g.source.source_sha256,labs[0]]
 if not styles.has(k):
  if styles.size()>=64:styles.clear()
  styles[k]=TS.learn(g.source,int(labs[0]),g)
 var style:Dictionary=styles[k]
 if not style.ok or not style.variants.has(sig):return {}
 var motif:Dictionary=style.variants[sig]
 var offset:int=motif.offsets[(delta.y+1)*3+delta.x+1]
 var shade:int=(offset-int(g.source.tiles))/4
 if shade==tile:return {}
 var word:int=g.source.bundle.decode_u32(offset)
 if not C.Borrow.validate(g.source,word,true) or C.Borrow.is_marker(word) or g.decoder.has_cycle(word):return {}
 return {"ground":g,"tile":shade,"word":word,"ref":{"area":int(g.source.area),"offset":offset,"source_sha256":g.source.source_sha256}}

static func visible_darkening(base:Image,shade:Image,bits:PackedByteArray,half:int)->bool:
 var count:=0;var dimmed:=0;var delta:=0.0;var brightened:=0
 for y in 16:
  for x in 16:
   if int(bits[y*16+x])!=half:continue
   var a:=base.get_pixel(x,y);var b:=shade.get_pixel(x,y)
   if a.a!=b.a:return false
   var diff:=Vector3(a.r-b.r,a.g-b.g,a.b-b.b).dot(Vector3(0.2126,0.7152,0.0722))
   count+=1;delta+=diff;dimmed+=int(diff>0.035);brightened+=int(diff< -0.055)
 # Preserve untouched terrain if the actual source motif is hidden by the
 # other material, or only adds a different bright texture variation.
 return count>=8 and dimmed>=8 and delta/count>=0.012 and brightened*3<=count

func blended_cell(media:String,r:Dictionary,sig:String,world_delta:Vector2i)->Dictionary:
 if not r.has("blend"):return {}
 var triple:bool=r.blend.format=="opaque-native-3"
 var bits:=X.triple_bits(media,r.blend) if triple else X.shape_bits(media,r.blend)
 if bits.size()!=256:return {}
 var delta:=source_delta(world_delta,int(r.blend.turn))
 var result:=r.duplicate(true);var halves:=0
 var parts:Array=[r,r.blend];var destinations:Array=[result,result.blend]
 if triple:parts.append(r.blend.third);destinations.append(result.blend.third)
 for half in parts.size():
  var part:Dictionary=parts[half]
  var matched:=_source_motif(media,part,sig,delta)
  if matched.is_empty():continue
  var base:=X.source_art(media,part);var shade:=X.source_art(media,matched.ref)
  if base==null or shade==null or not visible_darkening(base,shade,bits,half):continue
  var dest:Dictionary=destinations[half]
  if triple:
   var conflicts:=false
   for other in destinations.size():
    if other!=half and X.plain_ref(matched.ref)==X.plain_ref(destinations[other]):conflicts=true
   if conflicts:continue
  dest.offset=matched.ref.offset
  halves+=1
 if halves==0:return {}
 var im:=X.image(media,result)
 if im==null:return {}
 return {"blend":result,"texture":ImageTexture.create_from_image(im),"halves":halves}

func plan(doc:Dictionary,target:Dictionary,layout:Dictionary,refs:Dictionary,index:int)->Dictionary:
 var placement:Dictionary=doc.composites[index]
 if not placement.template.get("vegetation",false):return {}
 var anchor:=Vector2i(placement.x,placement.y);var overlapping:=false
 for y in range(-1,2):
  for x in range(-1,2):
   if refs.get(anchor+Vector2i(x,y),{}).has("blend"):overlapping=true
 if not overlapping:return {}
 if sprite_cache.size()>12:sprite_cache.clear()
 var sig:=TS._placement_signature(doc,placement,target.media_root,sprite_cache)
 if sig.is_empty():return {}
 var root:=C.cell(layout,anchor.x,anchor.y)
 if not root.get("ok",false):return {}
 var z:int=root.corners[0]
 var rest:=doc.duplicate(false);rest.composites=doc.composites.duplicate();rest.composites.remove_at(index)
 # The same protected/flat footprint conditions as the native tree mapper.
 for y in range(-1,2):
  for x in range(-1,2):
   var p:=anchor+Vector2i(x,y)
   if p.x<1 or p.y<1 or p.x>=int(layout.width)-1 or p.y>=int(layout.height)-1:return {}
   var c:=C.cell(layout,p.x,p.y)
   var own_solid:bool=p==anchor or (placement.template.get("solid",false) and placement.template.has("native_vegetation") and int(placement.template.collision_width)==2 and p==anchor+Vector2i.RIGHT)
   if not c.get("ok",false) or not c.tile or c.corners!=[z,z,z,z] or (c.code!=0 and not (own_solid and c.code==16)) or Protect._protected(rest,{p:true}):return {}
   for other:Dictionary in rest.composites:
    if other.template.get("vegetation",false) and p in [Vector2i(other.x,other.y),Vector2i(other.x+1,other.y)]:return {}
 var changes:Dictionary={};var blended:=0
 for y in range(-1,2):
  for x in range(-1,2):
   var delta:=Vector2i(x,y);var p:=anchor+delta;var r:Dictionary=refs.get(p,{})
   if r.has("blend"):
    var patch:=blended_cell(target.media_root,r,sig,delta)
    if not patch.is_empty():changes[p]=patch;blended+=1
    continue
   if r.has("join"):continue
   if r.is_empty():r={"area":int(target.area),"source_sha256":target.source_sha256,"offset":int(target.tiles)+4*int(C.cell(layout,p.x,p.y).tile)}
   var turn:=0
   if r.has("orientation"):
    var original:=X.donor(target.media_root,int(r.area))
    if original.is_empty() or original.source.source_sha256!=r.source_sha256:continue
    var raw:int=original.source.bundle.decode_u32(int(r.offset))
    turn=-1
    for t in 4:
     if original.decoder.floor_orientation(raw,t)==int(r.orientation):turn=t;break
    if turn<0:continue
   var matched:=_source_motif(target.media_root,r,sig,source_delta(delta,turn))
   if matched.is_empty():continue
   var g:G=matched.ground
   var floor:=C.blank_floor_anchor(target,g.source,int(matched.ref.offset),true)
   if floor<=0 or g.decoder.floor_texture_word(matched.word)==null:continue
   if turn!=0:
    var raw:int=matched.word;var orientation:int=g.decoder.floor_orientation(raw,turn)
    if orientation<0:continue
    var word:=(raw&~0x70000)|(orientation<<16)
    if not C.Borrow.validate(g.source,word,true) or not g.decoder.verify_floor_turn(raw,word,turn):continue
    var tex:=g.decoder.floor_texture_word(word)
    if tex==null:continue
    var next:Dictionary=matched.ref.duplicate();next.x=p.x;next.y=p.y
    if word!=raw:next.orientation=orientation
    changes[p]={"direct_ref":next,"anchor":floor,"texture":tex}
    continue
   changes[p]={"ground":g,"tile":matched.tile,"anchor":floor,"foreign":true,"word":matched.word}
 # Leave the normal legacy shading behavior unchanged when no blend
 # constituent actually qualified. A partial tree footprint is intentional.
 return changes if blended>0 else {}

