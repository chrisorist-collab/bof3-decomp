extends RefCounted
## Learn an open trail and its connected native lawn/earth transitions.
const C:=preload("res://area_codec.gd")
const G:=preload("res://native_ground_palette.gd")
const T:=preload("res://native_tiles.gd")
const V:=preload("res://cavern_source.gd")
static func oriented(grade:int)->Array:
 return [[grade,grade,0,0],[0,0,grade,grade],[grade,0,grade,0],[0,grade,0,grade]]
static func learn(donor:Dictionary,family:int)->Dictionary:
 if not donor.get("ok",false):return C.fail("Choose an original outdoor trail material.")
 var g:=G.new(donor,T.new(donor));var linked:=g.relief_style(family)
 if not linked.ok:return linked
 var earth:=-1;var count:=0
 for f in linked.families:
  if f==family:continue
  var n:int=linked.histogram.get(f,{}).get("steep_solid",0)
  if n>count:earth=f;count=n
 if count<20:return C.fail("No repeated native earth banks connected to this trail.")
 var lawn:=-1;var lawn_count:=0
 for f in g.materials.size():
  if f==earth or f==family:continue
  var s:=g.relief_style(f)
  if not s.ok or not s.families.has(earth):continue
  var n:int=s.histogram.get(f,{}).get("total",0)
  if n>lawn_count:lawn=f;lawn_count=n
 if lawn<0:return C.fail("No connected native open lawn family.")
 var rows:Dictionary={};var routes:Dictionary={};var grades:Dictionary={};var banks:Dictionary={};var lawn_flat:Dictionary={};var observed:=0
 for y in range(1,int(donor.height)-1):
  for x in range(1,int(donor.width)-1):
   var c:=C.cell(donor,x,y)
   if not c.tile or c.code not in [0,16] or C.Records.wall_offset(donor,x,y,false)>=0 or C.Records.wall_offset(donor,x,y,true)>=0:continue
   var labels:Array=g._material_labels(c.tile)
   if labels.size()!=4 or not labels.all(func(v):return v in [family,earth,lawn]):continue
   var z:Array=c.corners.map(func(v):return int(v)-int(c.corners.min()));var rise:int=z.max();var solid:bool=c.code==16
   var offset:int=donor.tiles+c.tile*4
   if not C.Borrow.validate(donor,donor.bundle.decode_u32(offset),true):continue
   var key:=str([solid,z,c.tile])
   if not rows.has(key):rows[key]={"solid":solid,"z":z,"labels":labels,"offset":offset,"art":g.tile_art[c.tile],"count":0,"witness":Vector2i(x,y),"witness_z":c.corners[0]}
   rows[key].count+=1;observed+=1
   if not solid and labels==[family,family,family,family]:
    routes[str(z)]=true
    if rise>0 and oriented(rise).has(z):grades[rise]=int(grades.get(rise,0))+1
   if solid and labels==[earth,earth,earth,earth] and rise>4 and oriented(rise).has(z):
    if not banks.has(rise):banks[rise]={}
    banks[rise][str(z)]=int(banks[rise].get(str(z),0))+1
   if not solid and rise==0 and labels==[lawn,lawn,lawn,lawn]:lawn_flat[offset]=int(lawn_flat.get(offset,0))+1
 var step:=0;var n:=0
 for grade:int in grades:
  if grade>4 or grades[grade]<=n or not oriented(grade).all(func(z):return routes.has(str(z))):continue
  step=grade;n=grades[grade]
 var bank:=0;n=0
 for grade:int in banks:
  if banks[grade].size()!=4:continue
  var total:int=0
  for k in banks[grade]:total+=int(banks[grade][k])
  if total>n:bank=grade;n=total
 if step==0 or bank==0 or not routes.has(str([0,0,0,0])) or lawn_flat.is_empty():return C.fail("Source lacks four oriented shallow trail grades, four earth grades or native lawn.")
 var lawn_offset:=0;n=0
 for k:int in lawn_flat:
  if lawn_flat[k]>n:lawn_offset=k;n=lawn_flat[k]
 return {"ok":true,"floor":family,"rock":earth,"lawn":lawn,"step":step,"outer":bank,"observations":observed,"lawn_offset":lawn_offset,"rows":rows.values(),"ground":g}
static func candidates(style:Dictionary,corners:Array,open:bool,desired:Array)->Array:
 var z:Array=corners.map(func(v):return int(v)-int(corners.min()))
 if open:
  var result:Array=[]
  for r in style.rows:
   if not r.solid and r.z==z and r.labels==[style.floor,style.floor,style.floor,style.floor]:
    var row:Dictionary=r.duplicate();row.error=0.0;row.mismatch=0;result.append(row)
  return result
 return V.candidates(style,corners,true,desired)
