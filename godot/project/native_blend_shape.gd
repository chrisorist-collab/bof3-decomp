extends RefCounted
## Pure native mask extraction and exact orientation math; shared by editor and game verifier.
static func probability(s:Dictionary,k:int)->float:
 return float(s.hist.get(k,0))/maxi(1,s.count)
static func prior(labels:Array,f:int,x:int,y:int)->float:
 var u:=float(x)/15.0;var v:=float(y)/15.0
 var weights:=[(1-u)*(1-v),u*(1-v),(1-u)*v,u*v]
 var result:=0.0
 for i in 4:result+=weights[i]*(1.0 if int(labels[i])==f else -1.0)
 return result
static func extract(image:Image,labels:Array,foreground:int,a:Dictionary,b:Dictionary)->Dictionary:
 if image.get_size()!=Vector2i(16,16) or labels.size()!=4 or labels.count(foreground) in [0,4]:return {}
 var scores:=PackedFloat32Array();scores.resize(256)
 var bits:=PackedByteArray();bits.resize(256);var strong:=0;var unknown:=0;var locked:=PackedByteArray();locked.resize(256)
 for y in 16:
  for x in 16:
   var p:=y*16+x;var c:=image.get_pixel(x,y)
   if c.a<0.99:return {}
   var k:=c.to_rgba32();var pa:=probability(a,k);var pb:=probability(b,k)
   var odds:=log((pb+0.00025)/(pa+0.00025))
   if pa==0.0 and pb==0.0:unknown+=1
   scores[p]=odds+0.85*prior(labels,foreground,x,y)
   bits[p]=int(scores[p]>0.0)
   if absf(odds)>2.25:
    locked[p]=1;strong+=1
 # Resolve shared colors by neighboring observed classes; never change a
 # strongly source-supported pixel. No output image is used for inference.
 for pass_i in 4:
  var next:=bits.duplicate()
  for y in 16:
   for x in 16:
    var p:=y*16+x
    if locked[p]:continue
    var score:=scores[p]
    for d in [Vector2i.UP,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.LEFT]:
     var q:Vector2i=Vector2i(x,y)+d
     if q.x<0 or q.x>15 or q.y<0 or q.y>15:continue
     score+=0.38*(1 if bits[q.y*16+q.x] else -1)
    next[p]=int(score>0)
  bits=next
 var agreement:=0;var corner_counts:Array=[]
 for corner in 4:
  var expected:=int(int(labels[corner])==foreground)
  var count:=0
  for y in 4:
   for x in 4:
    var p:=(15-y if corner&2 else y)*16+(15-x if corner&1 else x)
    count+=int(bits[p]==expected)
  agreement+=count;corner_counts.append(count)
 var boundary:=0
 for y in 16:
  for x in 16:
   if x<15:boundary+=int(bits[y*16+x]!=bits[y*16+x+1])
   if y<15:boundary+=int(bits[y*16+x]!=bits[(y+1)*16+x])
 return {"bits":bits,"strong":strong,"unknown":unknown,"corners":agreement,"corner_counts":corner_counts,"boundary":boundary,"foreground":bits.count(1)}
static func compose(a:Image,b:Image,bits:PackedByteArray)->Image:
 if a.get_size()!=Vector2i(16,16) or b.get_size()!=Vector2i(16,16) or bits.size()!=256:return null
 var im:=Image.create(16,16,false,Image.FORMAT_RGBA8)
 for y in 16:
  for x in 16:
   var c:=b.get_pixel(x,y) if bits[y*16+x] else a.get_pixel(x,y)
   if c.a<0.99:return null
   im.set_pixel(x,y,c)
 return im

static func variants(bits:PackedByteArray)->Array:
 var result:Array=[]
 for inverse in 2:
  for mirror in 2:
   for turns in 4:
    var out:=PackedByteArray();out.resize(256)
    for y in 16:
     for x in 16:
      var q:=Vector2i(x,y)
      # Destination -> original, reverse each clockwise turn.
      for i in turns:q=Vector2i(q.y,15-q.x)
      if mirror:q.x=15-q.x
      out[y*16+x]=bits[q.y*16+q.x]^inverse
    result.append({"bits":out,"inverse":inverse,"mirror":mirror,"turns":turns})
 return result
static func transform_mask(mask:int,transform:Dictionary)->int:
 var result:=0
 for k in 4:
  var q:=Vector2i(k&1,k>>1)
  for i in int(transform.turns):q=Vector2i(q.y,1-q.x)
  if transform.mirror:q.x=1-q.x
  var v:=((mask>>(q.x+2*q.y))&1)^int(transform.inverse)
  result|=v<<k
 return result
