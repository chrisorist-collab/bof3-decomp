extends RefCounted
## Learn a freestanding native terrain pillar's measured height and three
## material roles from the selected cap descriptor, not its source placement.
const C:=preload("res://area_codec.gd")
const R:=preload("res://scene_records.gd")
const D:=preload("res://composite_document.gd")
static func learn(source:Dictionary,cap:int)->Dictionary:
 if not source.get("ok",false) or cap<int(source.tiles) or (cap-int(source.tiles))%4!=0 or cap+4>source.bundle.size():return C.fail("Pick an actual native floor cap descriptor.")
 var tile:=int((cap-int(source.tiles))/4);var groups:Dictionary={}
 for y in range(2,source.height-2):
  for x in range(2,source.width-2):
   var c:=C.cell(source,x,y)
   if c.tile!=tile or c.code!=16 or c.corners.max()!=c.corners.min():continue
   var top:int=c.corners[0];var ground:=999;var clean:=true
   for dir:Vector2i in [Vector2i.UP,Vector2i.DOWN,Vector2i.LEFT,Vector2i.RIGHT]:
    var other:=C.cell(source,x+dir.x,y+dir.y)
    if not other.tile or other.code!=0 or other.corners.max()!=other.corners.min() or other.corners[0]>=top:clean=false;break
    if ground==999:ground=int(other.corners[0])
    elif ground!=int(other.corners[0]):clean=false;break
   if not clean or top-ground<8 or top-ground>64:continue
   var south:=R.wall_offset(source,x,y,false);var east:=R.wall_offset(source,x,y,true)
   if south<0 or east<0 or not C.Borrow.validate(source,source.bundle.decode_u32(south),true) or not C.Borrow.validate(source,source.bundle.decode_u32(east),true):continue
   var key:=Vector3i(top-ground,south,east)
   if not groups.has(key):groups[key]={"height":top-ground,"south":south,"east":east,"count":0,"witness":Vector2i(x,y),"base":ground}
   groups[key].count+=1
 if groups.is_empty():return C.fail("No isolated raised native pillar with four level open neighboring cells uses this cap.")
 var best:Dictionary={}
 for row:Dictionary in groups.values():
  if best.is_empty() or row.count>best.count:best=row
 return {"ok":true,"height":best.height,"source_count":best.count,"witness":best.witness,"base":best.base,"materials":{"masonry_column_top":D.ref(source,{"offset":cap,"category":1},0,0),"masonry_column_south":D.ref(source,{"offset":best.south,"category":2},0,0),"masonry_column_east":D.ref(source,{"offset":best.east,"category":2},0,0)}}
