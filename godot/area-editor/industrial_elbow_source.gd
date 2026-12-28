extends RefCounted
## Native three-lane north-to-east duct elbow. The original topology of
## a local reusable connector, not the containing room, supplies witnesses.
const C:=preload("res://area_codec.gd")
const R:=preload("res://scene_records.gd")
static func learn(s:Dictionary)->Dictionary:
 var straight:=preload("res://industrial_crossing_source.gd").learn(s)
 if not straight.ok:return straight
 var caps:Dictionary={};var east:Dictionary={};var south:Dictionary={}
 for r:Dictionary in R.scan(s).records:
  if r.op!=0 or s.bundle.decode_u16(r.offset)!=0x4001:continue
  for q:Dictionary in R.quads(s,r):
   var v:Array=q.vertices;var p:=Vector2i(floori(v[0].x),floori(v[0].y));var z:float=v[0].z
   if v==[Vector3(p.x,p.y,z),Vector3(p.x+1,p.y,z),Vector3(p.x,p.y+1,z),Vector3(p.x+1,p.y+1,z)]:
    if p.x<1 or p.y<1 or p.x>=s.width-1 or p.y>=s.height-1:continue
    var c:=C.cell(s,p.x,p.y);var lift:=C.height_lift(s,p.x,p.y)
    if c.code!=0 or c.tile==0 or lift!=straight.rise or not c.corners.all(func(h):return float(h+lift)==z):continue
    caps[p]={"offset":int(q.offset)+16,"word":q.word,"z":z}
   elif v==[Vector3(p.x,p.y,z),Vector3(p.x,p.y-1,z),Vector3(p.x,p.y,z-straight.depth),Vector3(p.x,p.y-1,z-straight.depth)]:
    east[p-Vector2i.ONE]={"offset":int(q.offset)+16,"word":q.word,"z":z}
   elif v==[Vector3(p.x,p.y,z),Vector3(p.x+1,p.y,z),Vector3(p.x,p.y,z-straight.depth),Vector3(p.x+1,p.y,z-straight.depth)]:
    south[p-Vector2i.DOWN]={"offset":int(q.offset)+16,"word":q.word,"z":z}
 for p:Vector2i in caps:
  if not caps.has(p+Vector2i.UP) or caps.has(p+Vector2i.LEFT) or caps.has(p+Vector2i(3,0)) or not east.has(p+Vector2i(2,0)):continue
  var z:float=caps[p].z;var art:Dictionary={};var sides:Dictionary={};var good:=true
  for y in 4:
   for x in (3 if y==0 else 5):
    var q:=Vector2i(x,y);var cap:Dictionary=caps.get(p+q,{})
    if cap.is_empty() or cap.z!=z or not C.Borrow.validate(s,int(cap.word),true):good=false;break
    art[q]=cap.offset
   if not good:break
  if not good:continue
  for x in 5:
   var q:=Vector2i(x,3);var side:Dictionary=south.get(p+q,{})
   if side.is_empty() or side.z!=z or not C.Borrow.validate(s,int(side.word),true):good=false;break
   sides[q]=side.offset
  var flank:Dictionary=east[p+Vector2i(2,0)]
  if not good or flank.z!=z or not C.Borrow.validate(s,int(flank.word),true):continue
  # True outer edge only: the southern edge has no raised continuation,
  # while the east outlet is open for connecting another module.
  if caps.has(p+Vector2i(0,4)) or caps.has(p+Vector2i(2,4)):continue
  return {"ok":true,"area":s.area,"source_sha256":s.source_sha256,"witness":p,"deck_z":z,"rise":straight.rise,"depth":straight.depth,"art":art,"south":sides,"east":flank.offset,"straight":straight}
 return C.fail("No verified north-to-east industrial duct elbow in selected source.")
