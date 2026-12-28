extends RefCounted
## Pure opaque three-material contour join, shared by editor and runtime.
static func corner_mask(labels:Array,f:int)->int:
 var out:=0
 for i in 4:
  if int(labels[i])==f:out|=1<<i
 return out
static func complete(bits:PackedByteArray,labels:Array)->bool:
 if bits.size()!=256 or labels.size()!=4 or labels.any(func(v):return int(v) not in [0,1,2]):return false
 if not [0,1,2].all(func(v):return labels.has(v)):return false
 for k in 4:
  var good:=0
  for y in 4:
   for x in 4:
    var p:=(15-y if k&2 else y)*16+(15-x if k&1 else x)
    good+=int(int(bits[p])==int(labels[k]))
  if good<12:return false
 var counts:=[bits.count(0),bits.count(1),bits.count(2)]
 if counts.min()<12:return false
 # Each native corner edge connects its observed endpoint classes.
 # A third material must not interrupt a two-material shared edge.
 for e in [[0,1],[0,2],[1,3],[2,3]]:
  var a:int=labels[e[0]];var b:int=labels[e[1]]
  var sequence:Array=[]
  for i in 16:
   var p:int=i if e==[0,1] else i*16 if e==[0,2] else i*16+15 if e==[1,3] else 240+i
   sequence.append(int(bits[p]))
  if a==b:
   if sequence.count(a)<12:return false
  else:
   var wrong:=16-sequence.count(a)-sequence.count(b)
   if wrong>2 or not sequence.has(a) or not sequence.has(b):return false
   var direct:=false
   for i in 15:
    if [sequence[i],sequence[i+1]] in [[a,b],[b,a]]:direct=true
   if not direct:return false
 return true
static func join(one:PackedByteArray,two:PackedByteArray,labels:Array,divider:PackedByteArray=PackedByteArray())->PackedByteArray:
 if one.size()!=256 or two.size()!=256:return PackedByteArray()
 var overlap:=false
 for i in 256:
  if one[i]>1 or two[i]>1:return PackedByteArray()
  overlap=overlap or (one[i]!=0 and two[i]!=0)
 if (overlap and divider.size()!=256) or (not overlap and not divider.is_empty()):return PackedByteArray()
 for v in divider:
  if v>1:return PackedByteArray()
 var bits:=PackedByteArray();bits.resize(256)
 for i in 256:
  if one[i] and two[i]:
   if divider.size()!=256:return PackedByteArray()
   bits[i]=2 if divider[i] else 1
  else:bits[i]=1 if one[i] else 2 if two[i] else 0
 return bits if complete(bits,labels) else PackedByteArray()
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
