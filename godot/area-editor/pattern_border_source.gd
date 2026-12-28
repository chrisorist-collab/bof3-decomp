extends RefCounted
## Learns a rectangular floor's local 2x2 phase and independent border roles.
## No native room dimensions, positions, gates, or geometry are imported.
const C:=preload("res://area_codec.gd")
const DIRS:=[Vector2i.UP,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.LEFT]
const ROLES:=["NW","N0","N1","NE","W0","W1","E0","E1","SW","S0","S1","SE"]
const SIDES:=["N","E","S","W"]

static func role(p:Vector2i,size:Vector2i)->String:
 if p.x<0:return "NW" if p.y<0 else ("SW" if p.y>=size.y else "W%d"%posmod(p.y,2))
 if p.x>=size.x:return "NE" if p.y<0 else ("SE" if p.y>=size.y else "E%d"%posmod(p.y,2))
 if p.y<0:return "N%d"%posmod(p.x,2)
 if p.y>=size.y:return "S%d"%posmod(p.x,2)
 return ""

static func side_point(side:String,i:int,size:Vector2i)->Vector2i:
 match side:
  "N":return Vector2i(i,-1)
  "S":return Vector2i(i,size.y)
  "E":return Vector2i(size.x,i)
  _:return Vector2i(-1,i)

static func _floor(g,c:Dictionary)->int:
 if not c.get("ok",false):return -1
 var aid:int=g.tile_art.get(int(c.tile),-1)
 if aid<0:return -1
 var art:Dictionary=g.arts[aid]
 var tile:int=art.floor if int(art.floor)>0 else int(c.tile)
 if tile<1 or not g.known.has(tile) or not C.Borrow.validate(g.source,int(art.word),true) or g.decoder.has_cycle(int(art.word)):return -1
 return tile

static func learn(g,family:int)->Dictionary:
 var phase:Dictionary=g.native_detail.learn(g,family)
 if int(phase.get("phase_count",0))!=4:return C.fail("Choose a native four-piece Pattern terrain swatch with observed room borders.")
 var s:Dictionary=g.source;var pending:Dictionary={}
 for y in range(1,int(s.height)-1):
  for x in range(1,int(s.width)-1):
   var c:=C.cell(s,x,y)
   if c.code==0 and c.corners.min()==c.corners.max() and phase.phase_arts.has(g.tile_art.get(int(c.tile),-1)):pending[Vector2i(x,y)]=true
 var votes:Dictionary={};var thresholds:Dictionary={};var components:Array=[];var field:Array=[]
 while not pending.is_empty():
  var seed:Vector2i=pending.keys()[0];var work:Array=[seed];var cells:Dictionary={}
  var lo:=seed;var hi:=seed;var z:int=C.cell(s,seed.x,seed.y).corners[0]
  while not work.is_empty():
   var p:Vector2i=work.pop_back()
   if not pending.has(p):continue
   pending.erase(p);cells[p]=true;lo=lo.min(p);hi=hi.max(p)
   for d:Vector2i in DIRS:
    var q:=p+d
    if pending.has(q) and C.cell(s,q.x,q.y).corners[0]==z:work.append(q)
  var size:=hi-lo+Vector2i.ONE
  if size.x<4 or size.y<4 or size.x%2 or size.y%2 or cells.size()*10<9*size.x*size.y:continue
  if lo.x<2 or lo.y<2 or hi.x>=s.width-2 or hi.y>=s.height-2:continue
  var local:Array=[]
  for y in 2:
   for x in 2:local.append(int(phase.phase_tiles[posmod(lo.x+x,2)+2*posmod(lo.y+y,2)]))
  var correct:=true
  for p:Vector2i in cells:
   var q:=p-lo
   if _floor(g,C.cell(s,p.x,p.y))!=local[posmod(q.x,2)+2*posmod(q.y,2)]:correct=false;break
  if not correct or (not field.is_empty() and local!=field):continue
  # Each component must independently witness every ordinary border role.
  var evidence:Dictionary={}
  for y in range(-1,size.y+1):
   for x in range(-1,size.x+1):
    var q:=Vector2i(x,y);var k:=role(q,size)
    if k.is_empty():continue
    var p:=lo+q;var c:=C.cell(s,p.x,p.y)
    if c.code!=0 or c.corners!=[z,z,z,z]:continue
    var t:=_floor(g,c)
    if t<1 or local.has(t):continue
    if not evidence.has(k):evidence[k]={}
    evidence[k][t]=int(evidence[k].get(t,0))+1
  if not evidence.has_all(ROLES) or evidence.values().any(func(v):return v.size()!=1):continue
  # Conflicting ordinary border art invalidates the source, not a layout guess.
  for k:String in ROLES:
   var t:int=evidence[k].keys()[0]
   if votes.has(k) and not votes[k].has(t):return C.fail("Native room components disagree on their border role.")
  for k:String in ROLES:
   var t:int=evidence[k].keys()[0]
   if not votes.has(k):votes[k]={}
   votes[k][t]=int(votes[k].get(t,0))+int(evidence[k][t])
  field=local
  components.append({"size":size,"cells":cells.size(),"height":z})
  # Native gate-art pairs are optional cosmetic thresholds. Only the floor
  # descriptors are retained; neither action codes nor destinations travel.
  for side:String in SIDES:
   var length:=size.x if side in ["N","S"] else size.y
   for i in range(length-1):
    var p:=lo+side_point(side,i,size);var q:=lo+side_point(side,i+1,size)
    var a:=C.cell(s,p.x,p.y);var b:=C.cell(s,q.x,q.y)
    if a.code!=192 or b.code!=192 or a.corners!=[z,z,z,z] or b.corners!=[z,z,z,z]:continue
    var ta:=_floor(g,a);var tb:=_floor(g,b)
    if ta<1 or tb<1:continue
    var ordinary_a:int=evidence[side+str(i%2)].keys()[0];var ordinary_b:int=evidence[side+str((i+1)%2)].keys()[0]
    if ta==ordinary_a and tb==ordinary_b:continue
    var key:="%d:%d:%d"%[i%2,ta,tb]
    if not thresholds.has(side):thresholds[side]={}
    thresholds[side][key]=int(thresholds[side].get(key,0))+1
 if components.size()<2:return C.fail("No two independently witnessed rectangular rooms with complete native trim.")
 var trim:Dictionary={};var counts:Dictionary={};var gate:Dictionary={}
 for k:String in ROLES:
  var t:int=votes[k].keys()[0]
  if int(votes[k][t])<2:return C.fail("Insufficient independent native border witnesses.")
  trim[k]=t;counts[k]=int(votes[k][t])
 for side:String in thresholds:
  if thresholds[side].size()!=1:continue
  var k:String=thresholds[side].keys()[0];var values:=k.split(":")
  gate[side]={"phase":int(values[0]),"tiles":[int(values[1]),int(values[2])],"witnesses":int(thresholds[side][k])}
 return {"ok":true,"area":int(s.area),"sha":s.source_sha256,"family":family,"field":field,"trim":trim,"counts":counts,"components":components,"thresholds":gate}
