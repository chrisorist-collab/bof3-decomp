extends RefCounted
## Native vessel cabin material/height witnesses, independent of authoring.
## The six axial courses contain the front window, paired porthole, roof,
## cap chimney and eight-unit raised side walk with a two-course descent.
const C:=preload("res://area_codec.gd")
const R:=preload("res://scene_records.gd")
const A:=preload("res://asset_inventory.gd")
const D:=preload("res://composite_document.gd")
const S:=preload("res://ship_source.gd")
const M:=preload("res://native_mesh.gd")
const T:=preload("res://native_tiles.gd")
const B:=preload("res://borrowed_material.gd")
static var cache:Dictionary={}

static func _art(src:Dictionary,inventory:Dictionary,decoder:T,category:int,off:int)->Dictionary:
 var key:=Vector2i(category,off)
 if not inventory.has(key):return {}
 var frag:Dictionary=inventory[key]
 if not B.validate(src,int(frag.word)) or decoder.has_cycle(int(frag.word)):return {}
 return D.ref(src,frag,0,0)

static func _floor(src:Dictionary,inventory:Dictionary,decoder:T,x:int,y:int)->Dictionary:
 var c:=C.cell(src,x,y)
 if not c.ok or not c.tile:return {}
 return _art(src,inventory,decoder,1,int(src.tiles)+int(c.tile)*4)

static func _wall(src:Dictionary,inventory:Dictionary,decoder:T,x:int,y:int,east:bool)->Dictionary:
 return _art(src,inventory,decoder,2,R.wall_offset(src,x,y,east))

static func _quad(src:Dictionary,inventory:Dictionary,decoder:T,face:Dictionary)->Dictionary:
 for fragment in inventory.values():
  if int(fragment.category)==3 and int(fragment.word)==int(face.word):return _art(src,inventory,decoder,3,int(fragment.offset))
 return {}

static func learn(src:Dictionary)->Dictionary:
 if not src.get("ok",false):return C.fail("Select a source vessel AREA.")
 if cache.has(src.source_sha256):return cache[src.source_sha256]
 var ship:=S.learn(src)
 if not ship.ok:return ship
 var inv:Dictionary={};var decoder:=T.new(src)
 for row in A.build(src):inv[Vector2i(int(row.category),int(row.offset))]=row
 var styles:Array=[]
 for vessel in ship.styles:
  var bow:Vector3i=vessel.origin;var deck:int=bow.z+12
  for x in range(bow.x+5,mini(bow.x+19,int(src.width)-7)):
   var y:int=bow.y-2;var core_ok:=true;var roof:Array=[];var facade:Array=[];var walk:Array=[];var chimney:Dictionary={}
   for i in 6:
    var z0:=22 if i==0 else 26;var z1:=22 if i==5 else 26
    var pair:Array=[]
    for j in 2:
     var c:=C.cell(src,x+i,y+j);var raised:=i==4 and j==0
     var expected:Array=[deck+36,deck+36,deck+36,deck+36] if raised else [deck+z0,deck+z1,deck+z0,deck+z1]
     if not c.ok or c.corners!=expected or c.code not in [16,161]:core_ok=false;break
     var f:=_floor(src,inv,decoder,x+i,y+j)
     if f.is_empty():core_ok=false;break
     if raised:
      var south:=_wall(src,inv,decoder,x+i,y+j,false);var east:=_wall(src,inv,decoder,x+i,y+j,true)
      if south.is_empty() or east.is_empty():core_ok=false;break
      chimney={"cap":f,"south":south,"east":east,"rise":10}
      # Adjacent flat source roof is visible under the new chimney.
      f=_floor(src,inv,decoder,x+i-1,y+j)
     pair.append(f)
    if not core_ok:break
    var wall:=_wall(src,inv,decoder,x+i,y+1,false)
    if wall.is_empty():core_ok=false;break
    roof.append(pair);facade.append(wall)
    var landing:=C.cell(src,x+i,y+2)
    var v0:int=[0,8,8,8,8,4][i];var v1:int=[0,8,8,8,4,0][i]
    if not landing.ok or landing.code!=0 or landing.corners!=[deck+v0,deck+v1,deck+v0,deck+v1]:core_ok=false;break
    var floor_ref:=_floor(src,inv,decoder,x+i,y+2)
    var wall_ref:=_wall(src,inv,decoder,x+i,y+2,false) if i>0 else {}
    if floor_ref.is_empty() or (i>0 and wall_ref.is_empty()):core_ok=false;break
    walk.append({"floor":floor_ref,"wall":wall_ref,"rise":[v0,v1,v0,v1]})
   if not core_ok or roof.size()!=6 or chimney.is_empty():continue
   var end_caps:Array=[]
   for j in 2:
    var ref:=_wall(src,inv,decoder,x+5,y+j,true)
    if ref.is_empty():break
    end_caps.append(ref)
   if end_caps.size()!=2:continue
   # Find source internal partitions and north face in their actual scene
   # records. The first two wood/window façade bays are transparent.
   var north:Dictionary={};var lining:Dictionary={};var north_witness:Dictionary={};var lining_witness:Dictionary={}
   for r in R.scan(src).records:
    if r.op!=0 or int(r.x)<x-1 or int(r.x)>x+1 or int(r.y)<y-1 or int(r.y)>y+1 or src.bundle.decode_u16(r.offset)!=0x4001:continue
    for q in R.quads(src,r):
     var v:Array=q.vertices
     if v==[Vector3(x,y,deck+22),Vector3(x+1,y,deck+26),Vector3(x,y,deck),Vector3(x+1,y,deck)]:
      north=_quad(src,inv,decoder,q);north_witness=q
     if v==[Vector3(x+0.5625,y+1,deck+12.5),Vector3(x+0.5625,y,deck+12.5),Vector3(x+0.5625,y+1,deck+4.5),Vector3(x+0.5625,y,deck+4.5)]:
      lining=_quad(src,inv,decoder,q);lining_witness=q
   if north.is_empty() or lining.is_empty():continue
   styles.append({"at":Vector2i(x,y),"base":deck,"area":src.area,"source_sha256":src.source_sha256,"roof":roof,"facade":facade,"east":end_caps,"chimney":chimney,"walk":walk,"north":north,"lining":lining,"north_witness":north_witness,"lining_witness":lining_witness})
 if styles.is_empty():return C.fail("No complete source vessel cabin and stairwalk witness.")
 var result:={"ok":true,"styles":styles,"observations":styles.size()}
 cache[src.source_sha256]=result
 return result
