extends RefCounted
## Source-learned solid pattern platforms. Observations establish part
## roles and actual adjacent fascia words, never native room coordinates.
const C:=preload("res://area_codec.gd")
const B:=preload("res://pattern_border_source.gd")
const F:=preload("res://cliff_builder.gd")
const R:=preload("res://scene_records.gd")
const DIRS:=[Vector2i.UP,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.LEFT]
const KEYS:=["NW","N0","N1","NE","W0","W1","E0","E1","SW","S0","S1","SE"]

static func _word(s:Dictionary,offset:int)->int:
 return int(s.bundle.decode_u32(offset)) if offset>=0 else -1

static func _hash(g,cap:int,cache:Dictionary)->String:
 var word:=_word(g.source,cap)
 if word<0 or not C.Borrow.validate(g.source,word,true) or g.decoder.has_cycle(word):return ""
 if not cache.has(word):
  var t:Texture2D=g.decoder.floor_texture_word(word)
  cache[word]=t.get_image().get_data().hex_encode().sha256_text() if t!=null else ""
 return str(cache[word])

static func _part(g,p:Vector2i,z:int,cache:Dictionary)->Dictionary:
 var s:Dictionary=g.source;var c:=C.cell(s,p.x,p.y)
 if not c.ok or c.tile==0 or c.corners!=[z,z,z,z] or c.code not in [16,33]:return {}
 var cap:int=int(s.tiles)+4*int(c.tile)
 if not g.known.has(int(c.tile)):return {}
 var key:=_hash(g,cap,cache)
 if key.is_empty():return {}
 var south:=R.wall_offset(s,p.x,p.y,false);var east:=R.wall_offset(s,p.x,p.y,true)
 return {"cap":cap,"key":key,"south":south,"east":east}

static func _face_valid(g,p:Vector2i,part:Dictionary,axis:int,rise:int)->bool:
 var s:Dictionary=g.source;var off:int=part.south if axis==1 else part.east
 if off<0 or F.profile(s.bundle,s.width,s.height,p,axis)!=Vector2i(rise,rise):return false
 var word:=_word(s,off)
 return C.Borrow.validate(s,word,axis==1) and not g.decoder.has_cycle(word)

static func _component(g,phase:Dictionary,cells:Dictionary,lo:Vector2i,hi:Vector2i,z:int,cache:Dictionary)->Dictionary:
 var size:=hi-lo+Vector2i.ONE;var s:Dictionary=g.source
 if size.x<4 or size.y<4 or size.x%2 or size.y%2 or cells.size()!=size.x*size.y:return {}
 if lo.x<2 or lo.y<2 or hi.x>=s.width-2 or hi.y>=s.height-2:return {}
 var field:Array=[]
 for i in 4:
  var q:=lo+Vector2i(i%2,i/2)
  field.append(int(phase.phase_tiles[posmod(q.x,2)+2*posmod(q.y,2)]))
 for p:Vector2i in cells:
  var q:=p-lo;var c:=C.cell(s,p.x,p.y)
  if int(g.tile_art.get(int(c.tile),-1))!=int(g.tile_art.get(int(field[posmod(q.x,2)+2*posmod(q.y,2)]),-2)):return {}
 var rim:Dictionary={};var rise:=-1;var solid_lower:=true
 for y in range(-1,size.y+1):
  for x in range(-1,size.x+1):
   var q:=Vector2i(x,y);var role:=B.role(q,size)
   if role.is_empty():continue
   var p:=lo+q;var part:=_part(g,p,z,cache)
   if part.is_empty():return {}
   # Only complete positive native fascia runs qualify. Interrupted
   # overlapping blocks do not define the side of a standalone block.
   for side in [1,2]:
    var need:bool=y==size.y if side==1 else x==size.x
    var has:bool=R.edge(s.bundle,s.width,s.height,p.x,p.y,side==2)
    if need!=has:return {}
    if not need:continue
    var delta:=F.profile(s.bundle,s.width,s.height,p,side)
    if delta.x!=delta.y or delta.x<=0:return {}
    if rise<0:rise=delta.x
    if delta.x!=rise or not _face_valid(g,p,part,side,rise):return {}
    var lower:=C.cell(s,p.x+int(side==2),p.y+int(side==1))
    if lower.code not in [16,33] or lower.corners!=[z-rise,z-rise,z-rise,z-rise]:solid_lower=false
   part.role=role;rim[q]=part
 if rise<1:return {}
 return {"size":size,"field":field,"rim":rim,"rise":rise,"z":z,"cells":cells.size(),"solid_lower":solid_lower}

static func _best_role(votes:Dictionary)->String:
 var best:="";var score:=-1
 for key:String in votes:
  var r:Dictionary=votes[key]
  var current:int=r.components.size()*100000+int(r.count)
  if current>score or (current==score and key<best):best=key;score=current
 return best if not best.is_empty() and votes[best].components.size()>=2 else ""

static func _part_key(s:Dictionary,r:Dictionary)->String:
 return "%d:%d:%d"%[_word(s,r.cap),_word(s,r.south),_word(s,r.east)]

static func _best_part(s:Dictionary,rows:Array)->Dictionary:
 var counts:Dictionary={};var variants:Dictionary={}
 for r:Dictionary in rows:
  var key:=_part_key(s,r);counts[key]=int(counts.get(key,0))+1
  if not variants.has(key) or int(r.cap)<int(variants[key].cap):variants[key]=r
 var best:="";var n:=-1
 for key:String in counts:
  if int(counts[key])>n or (int(counts[key])==n and key<best):best=key;n=counts[key]
 return variants.get(best,{})

static func _run(component:Dictionary,side:int)->Array:
 var size:Vector2i=component.size;var out:Array=[]
 if side==1:
  for x in range(-1,size.x+1):out.append(component.rim[Vector2i(x,size.y)])
 else:
  for y in range(-1,size.y+1):out.append(component.rim[Vector2i(size.x,y)])
 return out

static func _wall_word(s:Dictionary,r:Dictionary,side:int)->int:
 return _word(s,r.south if side==1 else r.east)

static func _learn_run(s:Dictionary,components:Array,keys:Dictionary,corners:Dictionary,side:int)->Dictionary:
 var variants:Dictionary={};var transitions:Dictionary={}
 var observed_runs:=0
 for c:Dictionary in components:
  var run:=_run(c,side);observed_runs+=1
  for i in range(1,run.size()-1):
   var r:Dictionary=run[i];var role:String=r.role
   if str(r.key)!=str(keys[role]):continue
   var word:=_wall_word(s,r,side)
   if not variants.has(role):variants[role]={}
   if not variants[role].has(word):variants[role][word]=[]
   variants[role][word].append(r)
  for i in range(run.size()-1):
   var a:Dictionary=run[i];var b:Dictionary=run[i+1]
   if a.key!=keys[a.role] or b.key!=keys[b.role]:continue
   var key:=Vector2i(_wall_word(s,a,side),_wall_word(s,b,side))
   transitions[key]=int(transitions.get(key,0))+1
 var roles:=["S0","S1"] if side==1 else ["E0","E1"]
 if not variants.has_all(roles):return {}
 var parts:Dictionary={}
 for role:String in roles:
  parts[role]={}
  for word:int in variants[role]:parts[role][word]=_best_part(s,variants[role][word])
 var start:Dictionary=corners["SW" if side==1 else "NE"];var end:Dictionary=corners.SE
 return {"parts":parts,"roles":roles,"start":_wall_word(s,start,side),"end":_wall_word(s,end,side),"links":transitions,"runs":observed_runs}

static func sequence(run:Dictionary,length:int)->Array:
 if length<4 or length%2:return []
 # Dynamic programming over observed ordered wall word pairs. An
 # impossible corner-to-corner sequence is rejected, never guessed.
 var states:Dictionary={int(run.start):{"score":0.0,"parts":[]}}
 for i in length:
  var next:Dictionary={};var role:String=run.roles[i%2]
  var words:Array=run.parts[role].keys();words.sort()
  for word:int in words:
   for prev:int in states:
    var n:int=run.links.get(Vector2i(prev,word),0)
    if n<1:continue
    var score:float=float(states[prev].score)+log(1.0+n)
    if next.has(word) and float(next[word].score)>=score:continue
    var parts:Array=states[prev].parts.duplicate();parts.append(run.parts[role][word])
    next[word]={"score":score,"parts":parts}
  states=next
  if states.is_empty():return []
 var best:Dictionary={};var best_score:=-INF
 for prev:int in states:
  var n:int=run.links.get(Vector2i(prev,int(run.end)),0)
  if n<1:continue
  var score:float=float(states[prev].score)+log(1.0+n)
  if score>best_score:best_score=score;best=states[prev]
 return best.get("parts",[])

static func learn(g,family:int)->Dictionary:
 var phase:Dictionary=g.native_detail.learn(g,family)
 if int(phase.get("phase_count",0))!=4:return C.fail("Select a native four-piece pattern used by solid raised blocks.")
 var s:Dictionary=g.source;var pending:Dictionary={};var cache:Dictionary={}
 for y in range(1,int(s.height)-1):
  for x in range(1,int(s.width)-1):
   var c:=C.cell(s,x,y)
   if c.code==16 and c.corners.min()==c.corners.max() and phase.phase_arts.has(g.tile_art.get(int(c.tile),-1)):pending[Vector2i(x,y)]=true
 var valid:Array=[]
 while not pending.is_empty():
  var first:Vector2i=pending.keys()[0];var todo:Array=[first];var cells:Dictionary={};var lo:=first;var hi:=first;var z:int=C.cell(s,first.x,first.y).corners[0]
  while not todo.is_empty():
   var p:Vector2i=todo.pop_back()
   if not pending.has(p):continue
   pending.erase(p);cells[p]=true;lo=lo.min(p);hi=hi.max(p)
   for d:Vector2i in DIRS:
    var q:=p+d
    if pending.has(q) and C.cell(s,q.x,q.y).corners[0]==z:todo.append(q)
  var c:=_component(g,phase,cells,lo,hi,z,cache)
  if not c.is_empty():valid.append(c)
 # Group by actual uniform measured rise and field phase; the largest
 # pair of independently complete observations defines a reusable style.
 var groups:Dictionary={}
 for c:Dictionary in valid:
  var key:="%d:%s"%[int(c.rise),str(c.field)]
  if not groups.has(key):groups[key]=[]
  groups[key].append(c)
 var components:Array=[]
 for key:String in groups:
  if groups[key].size()>components.size():components=groups[key]
 if components.size()<2:return C.fail("No two complete same-phase native raised blocks with uniform fascia were witnessed.")
 var votes:Dictionary={}
 for i in components.size():
  var c:Dictionary=components[i]
  for r:Dictionary in c.rim.values():
   if not votes.has(r.role):votes[r.role]={}
   if not votes[r.role].has(r.key):votes[r.role][r.key]={"components":{},"count":0,"parts":[]}
   var row:Dictionary=votes[r.role][r.key];row.components[i]=true;row.count+=1;row.parts.append(r)
 var keys:Dictionary={};var caps:Dictionary={};var counts:Dictionary={}
 for role:String in KEYS:
  if not votes.has(role):return C.fail("Native block lacks a rim role.")
  var key:=_best_role(votes[role])
  if key.is_empty():return C.fail("Native block rim art lacks independent witnesses: "+role)
  keys[role]=key;caps[role]=_best_part(s,votes[role][key].parts);counts[role]=votes[role][key].components.size()
 var south:=_learn_run(s,components,keys,caps,1);var east:=_learn_run(s,components,keys,caps,2)
 if south.is_empty() or east.is_empty():return C.fail("Native block lacks a feasible source fascia sequence.")
 var widths:Array=[];var depths:Array=[]
 for n in range(4,25,2):
  if not sequence(south,n).is_empty():widths.append(n)
  if not sequence(east,n).is_empty():depths.append(n)
 if widths.is_empty() or depths.is_empty():return C.fail("No independently sized native fascia sequences fit.")
 return {"ok":true,"area":int(s.area),"sha":s.source_sha256,"family":family,"rise":int(components[0].rise),"field":components[0].field,"caps":caps,"keys":keys,"counts":counts,"components":components.size(),"south":south,"east":east,"widths":widths,"depths":depths,"stack_witnesses":components.filter(func(c):return c.solid_lower).size()}
