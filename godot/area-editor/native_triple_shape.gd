extends RefCounted
## Source-only three-material segmentation. Each texel is assigned exactly
## one native material; output color is never used as classification input.
const M:=preload("res://native_blend_shape.gd")
const P:=preload("res://native_triple_position.gd")
static func extract(image:Image,labels:Array,samples:Array)->Dictionary:
 if image==null or image.get_size()!=Vector2i(16,16) or labels.size()!=4 or samples.size()!=3:return {}
 var ids:Dictionary={}
 for v in labels:ids[int(v)]=true
 if ids.size()!=3 or not [0,1,2].all(func(v):return ids.has(v)):return {}
 var scores:=PackedFloat32Array();scores.resize(768)
 var bits:=PackedByteArray();bits.resize(256)
 var locked:=PackedByteArray();locked.resize(256)
 var strong:=0;var unknown:=0;var shared:=0
 for y in 16:
  for x in 16:
   var p:=y*16+x;var c:=image.get_pixel(x,y)
   if c.a<0.99:return {}
   var k:=c.to_rgba32();var best:=-INF;var second:=-INF;var best_class:=0;var support:=0
   for f in 3:
    var pr:=M.probability(samples[f],k);support+=int(pr>0.0)
    var odds:=P.score(samples[f],k,p) if samples[f].has("pos") else log(pr+0.00025)
    if odds>best:second=best;best=odds;best_class=f
    elif odds>second:second=odds
    scores[p*3+f]=odds+0.85*M.prior(labels,f,x,y)
   unknown+=int(support==0);shared+=int(support>1)
   if best-second>2.25:
    strong+=1;locked[p]=1;bits[p]=best_class
   else:
    var top:=-INF
    for f in 3:
     if scores[p*3+f]>top:top=scores[p*3+f];bits[p]=f
 for pass_i in 4:
  var next:=bits.duplicate()
  for y in 16:
   for x in 16:
    var p:=y*16+x
    if locked[p]:continue
    var top:=-INF;var winner:=int(bits[p])
    for f in 3:
     var score:=scores[p*3+f]
     for d in [Vector2i.UP,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.LEFT]:
      var q:Vector2i=Vector2i(x,y)+d
      if q.x<0 or q.x>15 or q.y<0 or q.y>15:continue
      score+=0.76 if int(bits[q.y*16+q.x])==f else 0
     if score>top:top=score;winner=f
    next[p]=winner
  bits=next
 var corners:Array=[];var counts:=[0,0,0];var exact:=0;var boundary:=0
 for corner in 4:
  var count:=0
  for y in 4:
   for x in 4:
    var p:=(15-y if corner&2 else y)*16+(15-x if corner&1 else x)
    count+=int(int(bits[p])==int(labels[corner]))
  corners.append(count)
 for y in 16:
  for x in 16:
   var p:=y*16+x;var f:int=bits[p];counts[f]+=1
   exact+=int(samples[f].hist.has(image.get_pixel(x,y).to_rgba32()))
   if x<15:boundary+=int(bits[p]!=bits[p+1])
   if y<15:boundary+=int(bits[p]!=bits[p+16])
 return {"bits":bits,"strong":strong,"unknown":unknown,"shared":shared,"counts":counts,"corners":corners,"exact":exact,"boundary":boundary}
static func compose(sources:Array,bits:PackedByteArray)->Image:
 if sources.size()!=3 or bits.size()!=256 or sources.any(func(im):return im==null or im.get_size()!=Vector2i(16,16)):return null
 var out:=Image.create(16,16,false,Image.FORMAT_RGBA8)
 for y in 16:
  for x in 16:
   var f:int=bits[y*16+x]
   if f<0 or f>2:return null
   var c:Color=sources[f].get_pixel(x,y)
   if c.a<0.99:return null
   out.set_pixel(x,y,c)
 return out
static func transformed(bits:PackedByteArray,turns:int,mirror:bool,permutation:Array)->PackedByteArray:
 var out:=PackedByteArray();out.resize(256)
 for y in 16:
  for x in 16:
   var q:=Vector2i(x,y)
   for i in turns:q=Vector2i(q.y,15-q.x)
   if mirror:q.x=15-q.x
   out[y*16+x]=int(permutation[int(bits[q.y*16+q.x])])
 return out
static func transformed_labels(labels:Array,turns:int,mirror:bool,permutation:Array)->Array:
 var out:Array=[]
 for k in 4:
  var q:=Vector2i(k&1,k>>1)
  for i in turns:q=Vector2i(q.y,1-q.x)
  if mirror:q.x=1-q.x
  out.append(int(permutation[int(labels[q.x+2*q.y])]))
 return out
