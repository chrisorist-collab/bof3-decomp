extends RefCounted
## Derived contact shade for a reference-only cross-AREA blend. Keep the
## native mask and all material identities, substituting actual witnessed
## shaded source caps only where their material is visible on the wall side.
const X:=preload("res://cross_area_blend.gd")
const C:=preload("res://area_codec.gd")
const G:=preload("res://native_ground_palette.gd")
const WS:=preload("res://contact_shade.gd")
const MS:=preload("res://mixed_contact_shade.gd")
var styles:Dictionary={}
var choices:Dictionary={}

func clear()->void:
 styles.clear();choices.clear()

static func local_mask(mask:int,turn:int)->int:
 # Maps a world-facing corner mask back into the original source UV frame.
 var permutation:=[1,3,0,2]
 var result:=0
 for k in 4:
  var dest:int=k
  for i in turn:dest=permutation[dest]
  if mask&(1<<dest):result|=1<<k
 return result

static func visible_metrics(base:Image,shade:Image,bits:PackedByteArray,half:int,mask:int)->Dictionary:
 var near:=0;var far:=0;var delta:=0.0;var distant:=0.0
 var increases:=0
 for y in 16:
  for x in 16:
   if int(bits[y*16+x])!=half:continue
   var k:=int(x>=8)+2*int(y>=8)
   var b:=base.get_pixel(x,y);var s:=shade.get_pixel(x,y)
   if b.a!=s.a:return {}
   var v:=Vector3(b.r-s.r,b.g-s.g,b.b-s.b)
   if mask&(1<<k):
    near+=1;delta+=v.dot(Vector3(0.2126,0.7152,0.0722))
    if v.dot(Vector3(0.2126,0.7152,0.0722))< -0.035:increases+=1
   else:far+=1;distant+=v.length()
 if near<8:return {}
 # A repeated native shade tile can contain different natural grass details.
 # Reject unrelated bright-side art or any weak/non-directional darkening.
 var light_drop:=delta/near;var far_gap:=distant/maxi(1,far)
 if light_drop<0.025 or far_gap>0.12 or increases*4>near:return {}
 return {"near":near,"far":far,"drop":light_drop,"far_gap":far_gap}

func _options(media:String,r:Dictionary,mask:int,matcher:MS)->Array:
 var g:G=X.model(media,int(r.area))
 if g==null or g.source.source_sha256!=r.source_sha256:return []
 var tile:int=(int(r.offset)-int(g.source.tiles))/4
 if int(r.offset)!=int(g.source.tiles)+4*tile:return []
 var key:=str(r.source_sha256)+":"+str(int(r.offset))+":"+str(mask)
 if choices.has(key):return choices[key]
 if choices.size()>=512:choices.clear()
 var result:Array=[]
 # A pixel-exact local/cross-source shade receipt has priority.
 var exact:=matcher.find_pair(g,tile,mask)
 if not exact.is_empty():
  var dg:G=exact.get("ground",g)
  var ref:={"area":int(dg.source.area),"source_sha256":dg.source.source_sha256,"offset":int(dg.source.tiles)+4*int(exact.tile)}
  if X.source_art(media,ref)!=null:result.append({"ref":ref,"exact":true})
 # Ordinary native lawn families also have repeated measured contact forms.
 # These are deliberately selected only from the same shade-member family.
 var labs:=g._material_labels(tile)
 if labs.size()==4 and labs[0]>=0 and labs.all(func(v):return v==labs[0]):
  var style_key:="%s:%d"%[g.source.source_sha256,labs[0]]
  if not styles.has(style_key):
   if styles.size()>=64:styles.clear()
   styles[style_key]=WS.learn(g.source,int(labs[0]),g)
  var style:Dictionary=styles[style_key]
  if style.ok:
   for row:Dictionary in style.patterns.get(mask,[]):
    var ref:={"area":int(g.source.area),"source_sha256":g.source.source_sha256,"offset":int(g.source.tiles)+4*int(row.tile)}
    if X.source_art(media,ref)!=null and not result.any(func(v):return v.ref==ref):result.append({"ref":ref,"exact":false})
 choices[key]=result
 return result

func derive(media:String,r:Dictionary,world_mask:int,matcher:MS)->Dictionary:
 if not r.has("blend") or not world_mask in [3,5,10,12]:return {}
 var triple:bool=r.blend.format=="opaque-native-3"
 var bits:=X.triple_bits(media,r.blend) if triple else X.shape_bits(media,r.blend)
 if bits.size()!=256:return {}
 var mask:=local_mask(world_mask,int(r.blend.turn))
 var result:=r.duplicate(true);var count:=0
 var parts:Array=[r,r.blend];var destinations:Array=[result,result.blend]
 if triple:parts.append(r.blend.third);destinations.append(result.blend.third)
 for half in parts.size():
  var part:Dictionary=parts[half]
  var base:=X.source_art(media,part)
  if base==null:return {}
  var best:Dictionary={};var score:=INF
  for option:Dictionary in _options(media,part,mask,matcher):
   var ref:Dictionary=option.ref
   var conflicts:=false
   for other in destinations.size():
    if other==half:continue
    if (half==0 or other==0) and int(ref.area)==int(destinations[other].area):conflicts=true
    if X.plain_ref(ref)==X.plain_ref(destinations[other]):conflicts=true
   if conflicts:continue
   var shade:=X.source_art(media,ref)
   if shade==null:continue
   var proof:=visible_metrics(base,shade,bits,half,mask)
   if proof.is_empty():continue
   var cost:float=proof.far_gap-float(proof.drop)*0.1-(1.0 if option.exact else 0.0)
   if cost<score:score=cost;best=ref
  if best.is_empty():continue
  var dest:Dictionary=destinations[half]
  for k in ["area","offset","source_sha256"]:dest[k]=best[k]
  count+=1
 if count==0:return {}
 var composed:=X.image(media,result)
 if composed==null:return {}
 return {"ref":result,"image":composed,"halves":count}

