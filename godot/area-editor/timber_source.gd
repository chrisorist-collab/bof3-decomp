extends RefCounted
## Original timber cap/face pairs and deck edge roles. Source coordinates are
## witnesses only, never copied into a custom map layout.
const C:=preload("res://area_codec.gd")
const G:=preload("res://native_ground_palette.gd")
const T:=preload("res://native_tiles.gd")
const F:=preload("res://cliff_builder.gd")
const R:=preload("res://scene_records.gd")
static func _word(s:Dictionary,off:int)->int:return s.bundle.decode_u32(off) if off>=0 else -1
static func _part(s:Dictionary,p:Vector2i)->Dictionary:
 var c:=C.cell(s,p.x,p.y);var south:=R.wall_offset(s,p.x,p.y,false);var east:=R.wall_offset(s,p.x,p.y,true)
 return {"cap":s.tiles+c.tile*4,"south":south,"east":east,"s":F.profile(s.bundle,s.width,s.height,p,1) if south>=0 else Vector2i.ZERO,"e":F.profile(s.bundle,s.width,s.height,p,2) if east>=0 else Vector2i.ZERO,"xy":p,"z":c.corners[0],"code":c.code}
static func _warm(t:T,s:Dictionary,off:int,cache:Dictionary)->bool:
 if off<0:return false
 var word:=_word(s,off)
 if not cache.has(word):
  var sample:=F._samples(t,word)
  cache[word]=C.Borrow.validate(s,word) and not sample.is_empty() and sample.mean.x>sample.mean.z*1.3 and sample.mean.x>0.04
 return bool(cache[word])
static func _sig(s:Dictionary,row:Dictionary,side:int)->Vector2i:
 return Vector2i(_word(s,row.cap),_word(s,row.south if side==1 else row.east))
static func _sequence(s:Dictionary,rows:Dictionary,side:int)->Dictionary:
 var along:=Vector2i.RIGHT if side==1 else Vector2i.DOWN;var best:Dictionary={};var best_count:=0
 for p:Vector2i in rows:
  if rows.has(p-along):continue
  var run:Array=[];var q:=p
  while rows.has(q):
   run.append(rows[q]);q+=along
  for start in run.size():
   for period in range(1,mini(6,(run.size()-start)/2)+1):
    var n:=period
    while start+n<run.size() and _sig(s,run[start+n],side)==_sig(s,run[start+n%period],side):n+=1
    if n<period*2:continue
    # Prefer a genuinely varied repeated module when comparable runs exist.
    var score:=n+mini(period,3)
    if score>best_count:
     best_count=score;best={"parts":run.slice(start,start+period),"witness":run[start].xy,"observations":n,"period":period}
 return best
static func learn(s:Dictionary,family:int)->Dictionary:
 if not s.get("ok",false):return C.fail("Choose an original timber ground material.")
 var t:=T.new(s);var g:=G.new(s,t)
 if family<0 or family>=g.materials.size():return C.fail("Choose a terrain autotile swatch.")
 var dark:=-1;var lum:=INF
 for f in g.materials.size():
  var value:=g._luma(g.arts[g.materials[f].art].mean)
  if value<lum:dark=f;lum=value
 var brown:Dictionary={};var wall_groups:Dictionary={};var deck_rows:Array=[];var flat_count:=0;var wall_faces:Dictionary={};var black:=-1;var dark_cache:Dictionary={}
 for y in range(1,int(s.height)-1):
  for x in range(1,int(s.width)-1):
   var c:=C.cell(s,x,y);if not c.tile:continue
   var p:=Vector2i(x,y);var r:=_part(s,p);var labels:Array=g._material_labels(c.tile)
   for side in [1,2]:
    var off:int=r.south if side==1 else r.east;var profile:Vector2i=r.s if side==1 else r.e
    if off<0 or profile.x<0 or profile.y<0 or profile==Vector2i.ZERO or not C.Borrow.validate(s,_word(s,off)):continue
    var key:=Vector3i(side,profile.x,profile.y)
    if not wall_faces.has(key):wall_faces[key]=[]
    wall_faces[key].append({"offset":off,"brown":_warm(t,s,off,brown),"code":c.code})
   if c.corners.min()!=c.corners.max() or c.code not in [0,16]:continue
   if not C.Borrow.validate(s,_word(s,r.cap),true):continue
   if c.code==0 and labels.count(family)>=2:
    if r.south<0 and r.east<0 and labels.count(family)==4:flat_count+=1
    var valid:bool=(r.south<0 or _warm(t,s,r.south,brown)) and (r.east<0 or _warm(t,s,r.east,brown))
    if valid:
     r.pure=labels.count(family)==4;r.labels=labels;deck_rows.append(r)
   if c.code!=16:continue
   if labels.size()!=4 and black<0:
    if not dark_cache.has(c.tile):
     var tex:=t.swatch(c.tile);var pure:=tex!=null
     if pure:
      var im:=tex.get_image()
      for iy in im.get_height():
       for ix in im.get_width():
        var col:=im.get_pixel(ix,iy)
        if col.a<0.95 or col.r+col.g+col.b>0.01:pure=false
     dark_cache[c.tile]=pure
    if dark_cache[c.tile]:black=r.cap
   if labels.count(dark)<2:continue
   for side in [1,2]:
    var off:int=r.south if side==1 else r.east;var profile:Vector2i=r.s if side==1 else r.e
    if profile.x!=profile.y or profile.x<8 or profile.x>40 or not _warm(t,s,off,brown):continue
    var q:=p+(Vector2i.DOWN if side==1 else Vector2i.RIGHT);var foot:=C.cell(s,q.x,q.y)
    # Learn the real cap/front module even over sloped banks. Borrow foot trim only when a flat open source witness exists.
    if not foot.tile:continue
    var key:=Vector2i(side,profile.x)
    if not wall_groups.has(key):wall_groups[key]={}
    var part:=r.duplicate();part.foot=s.tiles+foot.tile*4 if foot.code==0 and foot.corners.min()==foot.corners.max() else -1
    wall_groups[key][p]=part
 if flat_count<20:return C.fail("Selected material has no repeated native timber floor.")
 var decks:Dictionary={};var height_candidates:Dictionary={}
 for r in deck_rows:
  for profile in [r.s,r.e]:
   if profile.x==profile.y and profile.x>0:height_candidates[profile.x]=true
 for height in height_candidates:
  var roles:Dictionary={0:[],1:[],2:[],3:[]}
  for r in deck_rows:
   var side:=int(r.south>=0)+2*int(r.east>=0)
   if (r.south>=0 and r.s!=Vector2i(height,height)) or (r.east>=0 and r.e!=Vector2i(height,height)):continue
   roles[side].append(r)
  if roles.values().all(func(v):return not v.is_empty()):
   for key in roles:
    var group:Array=roles[key];group.sort_custom(func(a,b):return int(a.pure)>int(b.pure) if a.pure!=b.pure else a.cap<b.cap)
   decks[height]=roles
 if decks.is_empty():return C.fail("No source timber deck style has complete repeated floor/edge/corner roles.")
 var height:=-1;var max_count:=0
 for h in range(8,41):
  var a:Dictionary=wall_groups.get(Vector2i(1,h),{});var b:Dictionary=wall_groups.get(Vector2i(2,h),{})
  var n:=mini(a.size(),b.size())
  if n>max_count:height=h;max_count=n
 if height<0 or max_count<3 or black<0:return C.fail("No matching native timber retaining style with a verified dark backing cap.")
 var panels:Dictionary={};var source_panels:Dictionary={}
 for side in [1,2]:
  var group:Dictionary=wall_groups[Vector2i(side,height)];source_panels[side]=group.size()
  var seq:=_sequence(s,group,side)
  if seq.is_empty():
   # A repeatedly observed oriented cap/face is sufficient for a straight
   # single-module strip, but we do not invent an alternating sequence.
   var counts:Dictionary={};var best:Dictionary={};var n:=0
   for r in group.values():
    var key:=_sig(s,r,side)
    if not counts.has(key):counts[key]={"count":0,"part":r}
    counts[key].count+=1
    if counts[key].count>n:n=counts[key].count;best=counts[key].part
   if n<2:return C.fail("Native timber side lacks a repeated cap/face module.")
   seq={"parts":[best],"witness":best.xy,"observations":n,"period":1}
  for part in seq.parts:
   if part.foot>=0:continue
   for other in group.values():
    if other.foot>=0 and _sig(s,other,side)==_sig(s,part,side):part.foot=other.foot;break
  panels[side]=seq
 return {"ok":true,"family":family,"height":height,"panels":panels,"panel_observations":source_panels,"decks":decks,"flat_count":flat_count,"black":black,"wall_faces":wall_faces}
static func edge_ref(style:Dictionary,side:int,delta:Vector2i,warm:bool)->int:
 var choices:Array=style.wall_faces.get(Vector3i(side,delta.x,delta.y),[])
 for r in choices:
  if r.brown==warm and r.code==16:return r.offset
 for r in choices:
  if r.brown==warm:return r.offset
 return -1
