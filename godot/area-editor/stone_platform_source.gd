extends RefCounted
## Raised stone deck and access slope evidence, derived from native material
## roles and continuous grades. Collision/event codes are not copied.
const C:=preload("res://area_codec.gd")
const G:=preload("res://native_ground_palette.gd")
const T:=preload("res://native_tiles.gd")
const W:=preload("res://timber_source.gd")
const H:=preload("res://hedge_source.gd")
static func _valid(s:Dictionary,r:Dictionary)->bool:
 return C.Borrow.validate(s,W._word(s,r.cap),true) and (r.south<0 or C.Borrow.validate(s,W._word(s,r.south))) and (r.east<0 or C.Borrow.validate(s,W._word(s,r.east)))
static func learn(s:Dictionary,family:int)->Dictionary:
 var wall:=H.learn(s,family,"stone")
 if not wall.ok:return wall
 var g:=G.new(s,T.new(s));var height:int=wall.height;var base:int=wall.source_base;var top:int=wall.source_top
 var roles:Dictionary={0:[],1:[],2:[],3:[]};var by_family:Dictionary={};var slopes:Dictionary={};var north:Dictionary={};var ledges:=0
 for y in range(1,int(s.height)-1):
  for x in range(1,int(s.width)-1):
   var c:=C.cell(s,x,y)
   if not c.tile:continue
   var labels:Array=g._material_labels(c.tile)
   var p:=Vector2i(x,y);var r:=W._part(s,p)
   if c.corners==[top,top,top,top] and labels.size()==4 and labels[0]>=0 and labels.count(labels[0])==4 and _valid(s,r):
    if c.code==0x70:
     if labels[0]==family:ledges+=1
     continue
    if c.code!=0 and (c.code&0xf0)!=0x20:continue
    var role:=int(r.south>=0)+2*int(r.east>=0)
    if (r.south>=0 and r.s!=Vector2i(height,height)) or (r.east>=0 and r.e!=Vector2i(height,height)):continue
    r.pure=true
    if labels[0]==family:roles[role].append(r)
    if not by_family.has(labels[0]):by_family[labels[0]]={0:[],1:[],2:[],3:[]}
    by_family[labels[0]][role].append(r)
   if c.code!=0 or labels.size()!=4 or labels[0]<0 or labels.count(labels[0])!=4 or not _valid(s,r):continue
   # North-descending ramp: native east face, source west interior at
   # same relief, open lower apron. Learn independently from east descent.
   var nh:int=c.corners[2];var nl:int=c.corners[0];var ng:=nh-nl
   if ng>=1 and ng<=8 and c.corners==[nl,nl,nh,nh] and nl>=base and nh<=top and r.east>=0 and r.south<0 and r.e==Vector2i(nl-base,nh-base):
    var nc:=C.cell(s,x-1,y);var nr2:=W._part(s,p+Vector2i.LEFT);var foot2:=C.cell(s,x+1,y)
    if nc.tile and nc.corners==c.corners and (nc.code==0 or (nc.code&0xf0)==0x20) and nr2.south<0 and nr2.east<0 and g._material_labels(nc.tile)==labels and _valid(s,nr2) and foot2.tile and foot2.code==0 and foot2.corners==[base,base,base,base]:
     var nramp:=r.duplicate(true);nramp.interior=nr2;nramp.grade=ng;nramp.low=nl;nramp.high=nh;nramp.family=labels[0];north[p]=nramp
   var high:int=c.corners[0];var low:int=c.corners[1];var grade:=high-low
   if grade<1 or grade>8 or c.corners!=[high,low,high,low] or low<base or high>top or r.south<0 or r.east>=0 or r.s!=Vector2i(high-base,low-base):continue
   var n:=C.cell(s,x,y-1);var nr:=W._part(s,p+Vector2i.UP)
   if not n.tile or n.corners!=c.corners or (n.code!=0 and (n.code&0xf0)!=0x20) or nr.south>=0 or nr.east>=0 or g._material_labels(n.tile)!=labels or not _valid(s,nr):continue
   var foot:=C.cell(s,x,y+1)
   if not foot.tile or foot.code!=0 or foot.corners!=[base,base,base,base]:continue
   r.interior=nr;r.grade=grade;r.low=low;r.high=high;r.family=labels[0];slopes[p]=r
 if not roles.values().all(func(a):return not a.is_empty()):return C.fail("Selected stone lacks verified flat platform cap and all retaining roles.")
 var runs:=_runs(s,slopes,Vector2i.RIGHT,height,base,top)
 if runs.is_empty():return C.fail("No continuous native east access slope with exact measured side walls.")
 var nruns:=_runs(s,north,Vector2i.UP,height,base,top)
 var ramps:Dictionary={0:runs[0]}
 if not nruns.is_empty():ramps[1]=nruns[0]
 # A paved deck is qualified only when its pure native material occurs
 # on the actual upper landing and has all four complete fascia roles.
 # Do not put a foreign floor over the existing stone cap or invent
 # a mixed rim transition where the original never used one.
 var paved_roles:Dictionary={};var paved_families:Dictionary={}
 for direction in ramps:
  var ramp:Dictionary=ramps[direction];var pf:int=ramp.family
  var upper:Vector2i=ramp.witness-(Vector2i.RIGHT if direction==0 else Vector2i.UP)
  var landing:=C.cell(s,upper.x,upper.y)
  if pf==family or g._material_labels(landing.tile)!=[pf,pf,pf,pf] or not by_family.has(pf):continue
  var ar:Dictionary=by_family[pf]
  if not ar.values().all(func(a):return not a.is_empty()):continue
  paved_roles[direction]=ar;paved_families[direction]=pf
 return {"ok":true,"paved_roles":paved_roles,"paved_families":paved_families,"wall":wall,"height":height,"roles":roles,"ramp":runs[0],"ramp_runs":runs.size(),"ramps":ramps,"north_runs":nruns.size(),"ledge_witnesses":ledges}
static func _runs(s:Dictionary,slopes:Dictionary,direction:Vector2i,height:int,base:int,top:int)->Array:
 var runs:Array=[]
 for p:Vector2i in slopes:
  var first:Dictionary=slopes[p]
  if first.high!=top or height%first.grade:continue
  var n:int=height/first.grade;var parts:Array=[]
  for i in n:
   var q:=p+direction*i;var r:Dictionary=slopes.get(q,{})
   if r.is_empty() or r.grade!=first.grade or r.family!=first.family or r.high!=top-i*first.grade:break
   parts.append(r)
  if parts.size()!=n:continue
  var u:=p-direction;var l:=p+direction*n;var upper:=C.cell(s,u.x,u.y);var lower:=C.cell(s,l.x,l.y)
  if upper.code!=0 or lower.code!=0 or upper.corners!=[top,top,top,top] or lower.corners!=[base,base,base,base]:continue
  runs.append({"parts":parts,"grade":first.grade,"family":first.family,"witness":p})
 runs.sort_custom(func(a,b):return a.grade>b.grade if a.grade!=b.grade else (a.witness.y<b.witness.y if a.witness.y!=b.witness.y else a.witness.x<b.witness.x))
 return runs
static func part(rows:Array,index:int,s:Dictionary)->Dictionary:
 # Prefer genuine open-deck samples. A split edge may supply art only,
 # never its native behavioral code; use it where no ordinary sample exists.
 var preferred:Array=rows.filter(func(r):return r.code==0)
 if preferred.is_empty():preferred=rows
 return preload("res://timber_builder.gd")._pick_deck(preferred,index,s)
