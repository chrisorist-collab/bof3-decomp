extends RefCounted
## Learn a periodic native cutaway-room style from repeated art roles and
## source elevations. The room boundaries are only observations; authored
## templates contain no original coordinates or event/trigger codes.
const C:=preload("res://area_codec.gd")
const R:=preload("res://scene_records.gd")
static var cache:Dictionary={}
static func _floor(s:Dictionary,p:Vector2i,z:int)->bool:
 var c:=C.cell(s,p.x,p.y)
 return c.ok and c.tile!=0 and c.corners==[z,z,z,z] and c.code in [0,192]
static func _wall(s:Dictionary,p:Vector2i,z:int)->bool:
 var c:=C.cell(s,p.x,p.y)
 return c.ok and c.tile!=0 and c.corners==[z,z,z,z] and c.code==16
static func _part(s:Dictionary,p:Vector2i)->Dictionary:
 var c:=C.cell(s,p.x,p.y)
 return {"cap":int(s.tiles)+c.tile*4,"south":R.wall_offset(s,p.x,p.y,false),"east":R.wall_offset(s,p.x,p.y,true)}
static func _word(s:Dictionary,offset:int)->int:
 return int(s.bundle.decode_u32(offset)) if offset>=0 else -1
static func _part_match(s:Dictionary,a:Dictionary,b:Dictionary,axis:String)->bool:
 return _word(s,a.cap)==_word(s,b.cap) and (axis.is_empty() or _word(s,a[axis])==_word(s,b[axis]))
static func _sequence(s:Dictionary,points:Array[Vector2i],axis:String,max_period:int)->Array:
 for period in range(1,max_period+1):
  if points.size()<period*2:continue
  var rows:Array=[]
  for i in period:rows.append(_part(s,points[i]))
  var same:=true
  for i in range(period,points.size()):
   if not _part_match(s,rows[i%period],_part(s,points[i]),axis):same=false;break
  if same:return rows
 return []
static func learn(s:Dictionary)->Dictionary:
 if not s.get("ok",false):return C.fail("Select an original AREA with native cutaway rooms.")
 var digest:String=s.source_sha256
 if cache.has(digest):return cache[digest]
 if int(s.area) in [117,118]:
  var industrial:=preload("res://industrial_room_source.gd").learn(s)
  cache[digest]=industrial;return industrial
 var found:=C.fail("No repeated rectangular cutaway-room style with patterned flooring and solid north/west walls was found.")
 for y in range(2,s.height-5):
  for x in range(2,s.width-5):
   var p:=Vector2i(x,y);var c:=C.cell(s,x,y)
   if c.code!=0 or not c.tile or c.corners.min()!=c.corners.max():continue
   var base:int=c.corners[0];var up:=C.cell(s,x,y-1);var left:=C.cell(s,x-1,y)
   if up.code!=16 or left.code!=16 or not up.tile or not left.tile or up.corners.min()!=up.corners.max() or left.corners!=up.corners:continue
   var high:int=up.corners[0]
   if high-base<12 or high-base>48 or not _wall(s,p-Vector2i.ONE,high):continue
   var w:=0;var h:=0
   while _floor(s,p+Vector2i(w,0),base) and w<32:w+=1
   while _floor(s,p+Vector2i(0,h),base) and h<32:h+=1
   if w<8 or h<8 or w%2 or h%2:continue
   var valid:=true
   for yy in h:
    for xx in w:
     if not _floor(s,p+Vector2i(xx,yy),base):valid=false;break
    if not valid:break
   if not valid:continue
   for xx in w:
    if not _wall(s,p+Vector2i(xx,-1),high):valid=false;break
   for yy in h:
    if not _wall(s,p+Vector2i(-1,yy),high):valid=false;break
   if not valid:continue
   var interior:Array=[]
   for dy in 2:
    for dx in 2:interior.append(_part(s,p+Vector2i(1+dx,1+dy)))
   var n:=0
   for yy in range(1,h-1):
    for xx in range(1,w-1):
     if not _part_match(s,interior[(yy-1)%2*2+(xx-1)%2],_part(s,p+Vector2i(xx,yy)),""):valid=false;break
     n+=1
    if not valid:break
   if not valid or n<36:continue
   var north:Array[Vector2i]=[];var west:Array[Vector2i]=[];var south:Array[Vector2i]=[];var east:Array[Vector2i]=[]
   var nwall:Array[Vector2i]=[];var wwall:Array[Vector2i]=[]
   for xx in range(1,w-1):
    north.append(p+Vector2i(xx,0));south.append(p+Vector2i(xx,h-1))
   for yy in range(1,h-1):
    west.append(p+Vector2i(0,yy));east.append(p+Vector2i(w-1,yy))
   for xx in range(0,w-1):nwall.append(p+Vector2i(xx,-1))
   for yy in range(0,h-1):wwall.append(p+Vector2i(-1,yy))
   var nt:=_sequence(s,north,"",2);var wt:=_sequence(s,west,"",2)
   # Threshold cells can interrupt one edge. Learn the repeated native
   # straight segment from the remaining contiguous clean edge sample.
   var st:=_sequence(s,south,"south",2)
   var clean_east:Array[Vector2i]=[]
   var run:Array[Vector2i]=[]
   for q in east:
    if C.cell(s,q.x,q.y).code==0:run.append(q)
    else:
     if run.size()>clean_east.size():clean_east=run.duplicate()
     run.clear()
   if run.size()>clean_east.size():clean_east=run
   var et:=_sequence(s,clean_east,"east",2)
   var nw:=_sequence(s,nwall,"south",4);var ww:=_sequence(s,wwall,"east",4)
   if nt.is_empty() or wt.is_empty() or st.is_empty() or et.is_empty() or nw.is_empty() or ww.is_empty():continue
   # Align the east repeating phase with the first interior row.
   if et.size()>1 and (clean_east[0].y-p.y-1)%et.size()!=0:et.push_front(et.pop_back())
   var corners:={"nw":_part(s,p),"ne":_part(s,p+Vector2i(w-1,0)),"sw":_part(s,p+Vector2i(0,h-1)),"se":_part(s,p+Vector2i(w-1,h-1))}
   var wall_corners:={"nw":_part(s,p-Vector2i.ONE),"north_end":_part(s,p+Vector2i(w-1,-1)),"west_end":_part(s,p+Vector2i(-1,h-1))}
   if wall_corners.north_end.east<0 or wall_corners.west_end.south<0 or corners.se.east<0 or corners.se.south<0:continue
   found={"ok":true,"source_sha256":digest,"area":s.area,"floor_z":base,"wall_height":high-base,"interior":interior,"north":nt,"west":wt,"south":st,"east":et,"north_wall":nw,"west_wall":ww,"corners":corners,"wall_corners":wall_corners,"observed_floor_cells":n,"observed_wall_cells":w+h}
   break
  if found.ok:break
 if cache.size()>16:cache.clear()
 cache[digest]=found;return found
