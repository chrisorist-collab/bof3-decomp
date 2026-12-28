extends RefCounted
## Repeated three-cell industrial duct lanes with open lower terrain.
const C:=preload("res://area_codec.gd")
const R:=preload("res://scene_records.gd")
static func learn(s:Dictionary)->Dictionary:
 if not s.get("ok",false):return C.fail("Choose a native industrial crossing source.")
 var caps:Dictionary={};var fascia:Dictionary={}
 for r:Dictionary in R.scan(s).records:
  if r.op!=0 or s.bundle.decode_u16(r.offset)!=0x4001:continue
  for q:Dictionary in R.quads(s,r):
   var v:Array=q.vertices;var p:=Vector2i(floori(v[0].x),floori(v[0].y))
   if not C.Borrow.validate(s,int(q.word),true):continue
   if v==[Vector3(p.x,p.y,v[0].z),Vector3(p.x+1,p.y,v[0].z),Vector3(p.x,p.y+1,v[0].z),Vector3(p.x+1,p.y+1,v[0].z)]:
    if p.x<1 or p.y<1 or p.x>=s.width-1 or p.y>=s.height-1:continue
    var c:=C.cell(s,p.x,p.y);var lift:=C.height_lift(s,p.x,p.y)
    if c.code==0 and c.tile>0 and lift>0 and c.corners.all(func(z):return float(z+lift)==v[0].z):
     caps[p]={"offset":int(q.offset)+16,"word":q.word,"z":v[0].z,"rise":lift}
   elif v==[Vector3(p.x,p.y,v[0].z),Vector3(p.x,p.y-1,v[0].z),Vector3(p.x,p.y,v[2].z),Vector3(p.x,p.y-1,v[2].z)] and v[0].z>v[2].z:
    fascia[p-Vector2i.DOWN]={"offset":int(q.offset)+16,"word":q.word,"z":v[0].z,"depth":int(v[0].z-v[2].z)}
 var rows:Dictionary={}
 for p:Vector2i in caps:
  if caps.has(p+Vector2i.LEFT) or not caps.has(p+Vector2i.RIGHT) or not caps.has(p+Vector2i(2,0)) or caps.has(p+Vector2i(3,0)):continue
  var first:Dictionary=caps[p];var side:Dictionary=fascia.get(p+Vector2i(3,0),{})
  if side.is_empty() or side.z!=first.z or side.depth>=first.rise:continue
  var words:Array=[];var offsets:Array=[]
  for x in 3:
   var cap:Dictionary=caps[p+Vector2i(x,0)]
   if cap.z!=first.z or cap.rise!=first.rise:break
   words.append(cap.word);offsets.append(cap.offset)
  if words.size()!=3:continue
  words.append(side.word);offsets.append(side.offset)
  rows[p]={"words":words,"offsets":offsets,"rise":first.rise,"z":first.z,"depth":side.depth}
 for p:Vector2i in rows:
  var a:Dictionary=rows[p];var b:Dictionary=rows.get(p+Vector2i.DOWN,{});var c:Dictionary=rows.get(p+Vector2i(0,2),{});var d:Dictionary=rows.get(p+Vector2i(0,3),{})
  if b.is_empty() or c.is_empty() or d.is_empty() or a.words==b.words or a.words!=c.words or b.words!=d.words:continue
  if not [b,c,d].all(func(row):return row.rise==a.rise and row.z==a.z and row.depth==a.depth):continue
  return {"ok":true,"layered":true,"industrial":true,"area":s.area,"source_sha256":s.source_sha256,"witness":p,"observations":4,"width":3,"rise":a.rise,"deck_z":a.z,"depth":a.depth,"forward":Vector2i.DOWN,"cross":Vector2i.RIGHT,"bays":[a.offsets,b.offsets]}
 return C.fail("No repeated three-lane industrial duct with matching secondary height and fascia was found.")
