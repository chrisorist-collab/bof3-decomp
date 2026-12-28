extends RefCounted
## Rotate or reflect an observed native signed terrain profile together with
## its UV corners. Existing source descriptors and genuinely absent UV
## orientations are kept separate. Both require byte-identical source pixels.
## Transforms in authored documents carry only source identity and UV flags.
const C:=preload("res://area_codec.gd")
const PERMS:=[[0,1,2,3],[2,0,3,1],[3,2,1,0],[1,3,0,2],[1,0,3,2],[2,3,0,1],[0,2,1,3],[3,1,2,0]]
const PIXEL_CORNERS:=[Vector2i(0,0),Vector2i(15,0),Vector2i(0,15),Vector2i(15,15)]
var words:Dictionary={}
var art_cache:Dictionary={}
var profile_cache:Dictionary={}

static func perm(v:Array,p:Array)->Array:return [v[p[0]],v[p[1]],v[p[2]],v[p[3]]]

static func inverse(p:Array)->Array:
 var result:Array=[0,0,0,0]
 for i in 4:result[int(p[i])]=i
 return result

static func profile_key(z:Array,solid:int)->String:
 return "%d:%d,%d,%d,%d"%[solid,z[0],z[1],z[2],z[3]]

static func pixels_equal(a:Image,b:Image,permutation:Array)->bool:
 if a.get_size()!=Vector2i(16,16) or b.get_size()!=Vector2i(16,16):return false
 var points:=perm(PIXEL_CORNERS,permutation)
 for y in 16:
  for x in 16:
   var uv:Vector2i=points[0]+(points[1]-points[0])*x/15+(points[2]-points[0])*y/15
   if a.get_pixel(uv.x,uv.y)!=b.get_pixel(x,y):return false
 return true

func _index(g)->void:
 if not words.is_empty():return
 for i in g.arts.size():
  var row:Dictionary=g.arts[i]
  if row.floor>0 and row.occurrences>0 and not g.decoder.has_cycle(int(row.word)):words[int(row.word)]=i

func _rotated_art(g,aid:int,permutation:Array)->Dictionary:
 var ck:="%d:%s"%[aid,str(permutation)]
 if art_cache.has(ck):return art_cache[ck]
 _index(g)
 var src:Dictionary=g.arts[aid];var result:Dictionary={}
 if src.floor>0 and not g.decoder.has_cycle(int(src.word)):
  var original_uv:Array=g.decoder._uv(int(src.word))
  if original_uv.size()==4:
   var uv:=perm(original_uv,permutation)
   for i in 8:
    var word:=int(src.word)&~0x70000|i<<16
    if not words.has(word) or g.decoder._uv(word)!=uv:continue
    var next:int=words[word];var dest:Dictionary=g.arts[next]
    if dest.labels!=perm(src.labels,permutation) or not C.Borrow.validate(g.source,word,true):continue
    var a:Image=g.decoder.swatch(int(src.floor)).get_image();var b:Image=g.decoder.swatch(int(dest.floor)).get_image()
    if not pixels_equal(a,b,permutation):continue
    result={"tile":int(dest.floor),"art":next,"word":word,"source_pixel_sha256":C.sha256(a.get_data()),"rotated_pixel_sha256":C.sha256(b.get_data())}
    break
 art_cache[ck]=result
 return result

func rows(g,style:Dictionary,key:String)->Array:
 var cache_key:="%d:%s"%[int(style.base),key]
 if profile_cache.has(cache_key):return profile_cache[cache_key]
 var target:Dictionary=g._relief_profile(key);var result:Dictionary={}
 if target.rise==0:return []
 for p:Array in PERMS.slice(1):
  var source_key:=profile_key(perm(target.z,inverse(p)),int(target.solid))
  for row:Dictionary in style.profiles.get(source_key,{}).values():
   var transformed:=_rotated_art(g,int(row.art),p)
   if transformed.is_empty():continue
   var aid:int=transformed.art;var art:Dictionary=g.arts[aid]
   if not art.labels.all(func(v):return style.families.has(v)):continue
   var v:=transformed.duplicate()
   v.merge({"count":int(row.count),"exposure":float(art.labels.filter(func(f):return f!=int(style.base)).size())/4.0,"rotation_profile":source_key,"rotation_source_tile":int(row.tile),"rotation_perm":p.duplicate()})
   if not result.has(aid) or int(result[aid].count)<int(v.count):result[aid]=v
 var choices:Array=result.values()
 choices.sort_custom(func(a,b):return a.tile<b.tile)
 profile_cache[cache_key]=choices
 return choices

## Unobserved descriptor orientations, backed by an observed signed source profile.
## The derived colors and labels are transient solver evidence, never new source
## inventory members. The document stores only a source reference plus UV bits.
var all_floor_words:Dictionary={}
var virtual_cache:Dictionary={}
var virtual_profile_cache:Dictionary={}

func _virtual_art(g,aid:int,p:Array)->Dictionary:
 var key:="%d:%s"%[aid,str(p)]
 if virtual_cache.has(key):return virtual_cache[key]
 if all_floor_words.is_empty():
  for tile:int in g.known:
   all_floor_words[g.source.bundle.decode_u32(int(g.source.tiles)+4*tile)]=true
 var src:Dictionary=g.arts[aid]
 var result:Dictionary={}
 if src.floor>0 and src.occurrences>0 and src.labels.size()==4 and not g.decoder.has_cycle(int(src.word)):
  var transform:int=PERMS.find(p)
  var orientation:int=g.decoder.floor_orientation(int(src.word),transform)
  if orientation>=0:
   var word:int=(int(src.word)&~0x70000)|(orientation<<16)
   if not all_floor_words.has(word) and C.Borrow.validate(g.source,word,true):
    var a:Texture2D=g.decoder.swatch(int(src.floor))
    var b:Texture2D=g.decoder.floor_texture_word(word)
    if a!=null and b!=null and pixels_equal(a.get_image(),b.get_image(),p):
     var sample:Dictionary=g._sample_image(b.get_image())
     if not sample.is_empty():
      sample.labels=perm(src.labels,p)
      result={"tile":int(src.floor),"art":aid,"word":word,"orientation":orientation,"virtual_art":sample,"source_pixel_sha256":C.sha256(a.get_image().get_data()),"rotated_pixel_sha256":C.sha256(b.get_image().get_data())}
 virtual_cache[key]=result
 return result

func virtual_rows(g,style:Dictionary,key:String)->Array:
 var ck:="%d:%s"%[int(style.base),key]
 if virtual_profile_cache.has(ck):return virtual_profile_cache[ck]
 var target:Dictionary=g._relief_profile(key);var result:Dictionary={}
 if target.rise==0:return []
 for p:Array in PERMS.slice(1):
  var source_key:=profile_key(perm(target.z,inverse(p)),int(target.solid))
  for row:Dictionary in style.profiles.get(source_key,{}).values():
   var transformed:=_virtual_art(g,int(row.art),p)
   if transformed.is_empty():continue
   var labs:Array=transformed.virtual_art.labels
   if not labs.all(func(v):return style.families.has(v)):continue
   var v:=transformed.duplicate()
   v.merge({"count":int(row.count),"exposure":float(labs.filter(func(f):return f!=int(style.base)).size())/4.0,"rotation_profile":source_key,"rotation_source_tile":int(row.tile),"rotation_perm":p.duplicate()})
   if not result.has(v.word) or int(result[v.word].count)<int(v.count):result[v.word]=v
 var choices:Array=result.values()
 choices.sort_custom(func(a,b):return a.word<b.word)
 virtual_profile_cache[ck]=choices
 return choices
