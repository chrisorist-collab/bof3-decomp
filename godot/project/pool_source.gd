extends RefCounted
## Learn enclosed architectural basin art separately from natural water-code
## channels. No source coordinates are exported; only observed roles.
const R:=preload("res://scene_records.gd")
const T:=preload("res://native_tiles.gd")
const A:=preload("res://asset_inventory.gd")
const B:=preload("res://borrowed_material.gd")
const CARD:=[Vector2i.UP,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.LEFT]
const DIAG:=[Vector2i(-1,-1),Vector2i(1,-1),Vector2i(1,1),Vector2i(-1,1)]
static var cache:Dictionary={}
static func fail(why:String)->Dictionary:return {"ok":false,"error":why}
static func cell(s:Dictionary,p:Vector2i)->Dictionary:
 if p.x<1 or p.y<1 or p.x>=s.width-1 or p.y>=s.height-1:return {}
 var i:int=p.y*s.width+p.x;var tile:int=s.bundle.decode_u16(s.grid+i*2)
 if tile==0:return {}
 var z:Array[int]=[]
 for k in 4:z.append(s.bundle.decode_s8(48+i*4+k))
 return {"floor":int(s.tiles)+tile*4,"z":z,"code":int(s.bundle[s.code+i])}
static func role(p:Vector2i,wet:Dictionary)->int:
 var mask:=0
 for i in 4:
  if wet.has(p+CARD[i]):mask|=1<<i
 if mask:return mask
 for i in 4:
  if wet.has(p+DIAG[i]):mask|=1<<(4+i)
 return mask
static func vote(hist:Dictionary,key:Variant)->void:hist[key]=int(hist.get(key,0))+1
static func best(hist:Dictionary)->int:
 var result:=-1;var n:=0
 for k in hist:
  if int(hist[k])>n or (int(hist[k])==n and int(k)<result):result=int(k);n=int(hist[k])
 return result
static func learn(s:Dictionary)->Dictionary:
 if not s.get("ok",false):return fail("Select an original AREA with an enclosed animated stone pool.")
 var hash_:String=s.source_sha256
 if cache.has(hash_):return cache[hash_]
 var t:=T.new(s);var refs:Dictionary={};var groups:Dictionary={};var opacity:Dictionary={}
 for ref in A.build(s):
  if ref.category==3:refs[int(ref.word)]=int(ref.offset)
 for r in R.scan(s).records:
  if r.op!=0:continue
  for q in R.quads(s,r):
   var word:int=q.word
   if not refs.has(word) or not B.validate(s,word) or not t.has_cycle(word):continue
   var a:Vector3=q.vertices[0];var b:Vector3=q.vertices[1];var c:Vector3=q.vertices[2];var d:Vector3=q.vertices[3]
   if a.x!=floorf(a.x) or a.y!=floorf(a.y) or a.z!=floorf(a.z) or b!=a+Vector3(2,0,0) or c!=a+Vector3(0,2,0) or d!=a+Vector3(2,2,0):continue
   if not opacity.has(word):
    var tex:=t.texture_word(word,[],0)
    var clean:=tex!=null
    if clean:
     var im:=tex.get_image();clean=im.detect_alpha()==Image.ALPHA_NONE
     if clean:
      for y in im.get_height():
       for x in im.get_width():
        var v:=im.get_pixel(x,y)
        if v.r+v.g+v.b<0.05:clean=false;break
       if not clean:break
    opacity[word]=clean
   if not opacity[word]:continue
   var origin:=Vector2i(a.x,a.y);var cells:Dictionary={};var ok:=true
   for y in 2:
    for x in 2:
     var p:=origin+Vector2i(x,y);var info:=cell(s,p)
     if info.is_empty() or info.code==64 or info.z.max()>=a.z:ok=false;break
     cells[p]=info
    if not ok:break
   if not ok:continue
   var key:=Vector2i(word,int(a.z))
   if not groups.has(key):groups[key]={"wet":{},"n":0,"word":word,"offset":refs[word],"level":int(a.z)}
   var g:Dictionary=groups[key];g.wet.merge(cells);g.n+=1
 var result:=fail("No source-qualified architectural pool with repeated submerged planes and stone edging was found.")
 var highest:=0
 for g:Dictionary in groups.values():
  if g.n<4 or g.wet.size()<16:continue
  var heights:Dictionary={};var beds:Dictionary={};var rim_cells:Dictionary={};var ring_rises:Dictionary={}
  for p:Vector2i in g.wet:
   var row:Dictionary=g.wet[p]
   if row.z.min()==row.z.max() and row.z[0]<g.level:vote(heights,row.z[0])
   for dy in range(-1,2):
    for dx in range(-1,2):
     var at:=p+Vector2i(dx,dy)
     if g.wet.has(at) or rim_cells.has(at):continue
     var c:=cell(s,at)
     if c.is_empty() or c.code!=16 or c.z.min()!=c.z.max() or c.z[0]<=g.level:continue
     if c.z[0]-g.level>12:continue
     rim_cells[at]=c;vote(ring_rises,c.z[0]-g.level)
  var bed_z:=best(heights);var rise:=best(ring_rises)
  if heights.is_empty() or rise<1 or g.level-bed_z<2 or rim_cells.size()<8:continue
  for p in g.wet:
   var row:Dictionary=g.wet[p]
   if row.z==[bed_z,bed_z,bed_z,bed_z]:vote(beds,row.floor)
  var caps:Dictionary={};var walls:Dictionary={};var level_neighbors:=0;var exact_rim:=0
  for p:Vector2i in rim_cells:
   var row:Dictionary=rim_cells[p]
   if row.z[0]!=g.level+rise:continue
   var key:=role(p,g.wet)
   if key==0:continue
   if not caps.has(key):caps[key]={}
   vote(caps[key],row.floor);exact_rim+=1
   for dir:Vector2i in CARD:
    var other:=cell(s,p+dir)
    if not other.is_empty() and not g.wet.has(p+dir) and other.z==[g.level,g.level,g.level,g.level] and other.code!=16:level_neighbors+=1
   for side in [1,2]:
    var neighbor:=cell(s,p+(Vector2i.DOWN if side==1 else Vector2i.RIGHT))
    if neighbor.is_empty() or neighbor.z.min()!=neighbor.z.max():continue
    var drop:int=row.z[0]-neighbor.z[0]
    if drop not in [rise,g.level-bed_z+rise]:continue
    var offset:=R.wall_offset(s,p.x,p.y,side==2)
    if offset<0 or not B.validate(s,s.bundle.decode_u32(offset),true):continue
    var wall_key:=Vector2i(side,drop)
    if not walls.has(wall_key):walls[wall_key]={}
    vote(walls[wall_key],offset)
  var complete:=true
  for key in [1,2,4,8,16,32,64,128]:
   if not caps.has(key):complete=false
  for key in [Vector2i(1,rise),Vector2i(2,rise),Vector2i(1,g.level-bed_z+rise),Vector2i(2,g.level-bed_z+rise)]:
   if not walls.has(key):complete=false
  if not complete or level_neighbors<4 or beds.is_empty() or g.n<=highest:continue
  var cap_refs:Dictionary={};var wall_refs:Dictionary={}
  for k in caps:cap_refs[k]=best(caps[k])
  for k in walls:wall_refs[k]=best(walls[k])
  result={"ok":true,"area":s.area,"source_sha256":hash_,"observations":g.n,"rim_observations":exact_rim,"depth":g.level-bed_z,"rim_rise":rise,"bed_offset":best(beds),"plane_offset":g.offset,"caps":cap_refs,"walls":wall_refs,"level":g.level};highest=g.n
 if cache.size()>16:cache.clear()
 cache[hash_]=result;return result
