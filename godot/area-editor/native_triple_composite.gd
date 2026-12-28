extends RefCounted
## New custom three-source piece assembled only from two independently
## qualified opaque native binary contours. A third verified contour
## resolves overlaps between the two foregrounds. Native originals are not
## claimed to be separable. The complete result must fit the
## independently witnessed three-material corner topology.
const X:=preload("res://cross_area_blend.gd")
const S:=preload("res://native_triple_shape.gd")
const M:=preload("res://native_transition_mask.gd")
static var _media:=""
static var _cache:Dictionary={}
const J:=preload("res://native_triple_join.gd")
static func corner_mask(labels:Array,f:int)->int:return J.corner_mask(labels,f)
static func complete(bits:PackedByteArray,labels:Array)->bool:return J.complete(bits,labels)
static func join(one:PackedByteArray,two:PackedByteArray,labels:Array,divider:PackedByteArray=PackedByteArray())->PackedByteArray:return J.join(one,two,labels,divider)
static func candidates(media:String,labels:Array)->Array:
 if labels.size()!=4:return []
 var ids:Dictionary={}
 for f in labels:ids[int(f)]=true
 if ids.size()!=3 or not [0,1,2].all(func(v):return ids.has(v)):return []
 if _media!=media:_media=media;_cache.clear()
 var key:=str(labels.map(func(v):return int(v)))
 if _cache.has(key):return _cache[key]
 var bank:=X.library(media);var m1:=corner_mask(labels,1);var m2:=corner_mask(labels,2)
 var result:Array=[];var seen:Dictionary={}
 var dividers:Array=[]
 # Foreground-to-foreground contour must preserve both actual corner
 # identities. The background corners may use either native side.
 for mask in range(1,15):
  if (mask&m1)!=0 or (mask&m2)!=m2:continue
  dividers.append_array(bank.get(mask,[]))
 for a in bank.get(m1,[]):
  for b in bank.get(m2,[]):
   var overlap:=0
   for i in 256:overlap+=int(bool(a.bits[i]) and bool(b.bits[i]))
   var options:Array=dividers if overlap else [{"bits":PackedByteArray(),"shapes":[],"mask":0}]
   for split in options:
    var bits:=join(a.bits,b.bits,labels,split.bits)
    if bits.is_empty():continue
    var d:=X.C.sha256(bits)
    if seen.has(d):continue
    seen[d]=true
    result.append({"bits":bits,"first":a.shapes,"second":b.shapes,"divider":split.shapes,"divider_mask":int(split.mask),"overlap":overlap,"mask1":m1,"mask2":m2,"sha256":d})
 _cache[key]=result
 return result
static func error(actual:Image,target:Image)->float:
 if actual==null or target==null or actual.get_size()!=Vector2i(16,16) or target.get_size()!=Vector2i(16,16):return INF
 var total:=0.0
 for y in 16:
  for x in 16:
   var a:=actual.get_pixel(x,y);var b:=target.get_pixel(x,y)
   total+=Vector3(a.r-b.r,a.g-b.g,a.b-b.b).length()
 return total/256.0
static func best_two(media:String,sources:Array,labels:Array,native:Image)->Dictionary:
 var result:Dictionary={};var min_error:=INF;var bank:=X.library(media)
 for f in [1,2]:
  for row in bank.get(corner_mask(labels,f),[]):
   var im:=M.compose(sources[0],sources[f],row.bits)
   var err:=error(im,native)
   if err<min_error:min_error=err;result={"image":im,"error":err,"class":f}
 return result
static func best_three(media:String,sources:Array,labels:Array,native:Image)->Dictionary:
 var result:Dictionary={};var min_error:=INF;var rows:=candidates(media,labels)
 for row in rows:
  var im:=S.compose(sources,row.bits)
  var err:=error(im,native)
  if err<min_error:min_error=err;result={"image":im,"error":err,"shape":row,"choices":rows.size()}
 return result
