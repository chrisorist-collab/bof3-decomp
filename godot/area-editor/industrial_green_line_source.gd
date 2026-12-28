extends RefCounted
## The green floor circuit is inlaid into the ordinary native floor.
## Only observed art, phase, and directional pairs are used.
const C:=preload("res://area_codec.gd")
const Inset:=preload("res://pattern_inset_source.gd")
const T:=preload("res://native_tiles.gd")
const SHA:="474c1d0aa6e0937f3a64ec5dcbf315bf5a644fa5bbc22b6b87200c023b0cb547"
const BASE:=[9,154,87,39]
const ARTS:=[286,599,600,601,602,625,626,627,480]
const DIRS:=[Vector2i.UP,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.LEFT]
const UNDER:={286:87,599:9,600:39,601:9,602:154,625:154,626:9,627:154,480:154}
# N E S W bits; the line itself is offset within the native tile.
const PORTS:={286:5,599:6,600:5,601:5,602:5,625:10,626:10,627:11,480:10}
static func base_at(q:Vector2i,phase:int)->int:
 return BASE[posmod(q.x+(phase&1),2)+2*posmod(q.y+((phase>>1)&1),2)]

static func supports(area:int,sha:String)->bool:
 return area==119 and sha==SHA

static func tile(ref:Dictionary,donor:Dictionary)->int:
 if ref.is_empty() or not supports(int(ref.get("area",-1)),str(ref.get("source_sha256",""))) or str(donor.source_sha256)!=SHA or ref.has("orientation") or ref.has("join"):return -1
 return (int(ref.offset)-int(donor.tiles))/4

static func rotate_vector(q:Vector2i,turn:int)->Vector2i:
 match posmod(turn,4):
  1:return Vector2i(-q.y,q.x)
  2:return -q
  3:return Vector2i(q.y,-q.x)
 return q

static func _rotated_base(q:Vector2i,phase:int,turn:int)->int:
 return base_at(rotate_vector(q,-turn),phase)

static func _layout(path:Dictionary,phase:int,turn:int=0)->Dictionary:
 var ring:Dictionary={};var contacts:Dictionary={};var base:Dictionary={}
 for p:Vector2i in path:
  base[p]=_rotated_base(p,phase,turn)
  for side in 4:
   var q:=p+Vector2i(DIRS[side])
   if path.has(q):continue
   if int(PORTS[path[p]])&(1<<posmod(side-turn,4)):contacts[q]=true
   else:ring[q]=_rotated_base(q,phase,turn);base[q]=ring[q]
 for q in contacts:ring.erase(q);base.erase(q)
 return {"ok":true,"path":path,"contacts":contacts,"ring":ring,"base":base,"phase":phase,"turn":turn}

## Style: 0 even-column south, 1 odd-column south, 2 east,
## 3 east/south elbow, 4 elbow with an independently sized north branch.
static func plan(style:int,length:int,depth:int=4,tee:int=3,turn:int=0)->Dictionary:
 if turn not in [0,1,2,3]:return C.fail("Choose one of four quarter turns.")
 if style<0 or style>4 or length<2 or length>254 or depth<1 or depth>254:return C.fail("Choose a route with 2-254 cells and 1-254 branch cells.")
 if style>=3 and length<4:return C.fail("An elbow needs at least four horizontal cells.")
 if style==4 and (tee<3 or tee>=length-1 or tee%2==0):return C.fail("Set the T-junction at an odd distance, at least three cells from the elbow and before the end.")
 var path:Dictionary={};var phase:=0
 if style in [0,1]:
  phase=style
  for i in length:path[Vector2i(0,i)]=([601,286] if style==0 else [602,600])[i%2]
 elif style==2:
  phase=1
  for i in length:path[Vector2i(i,0)]=[480,626][i%2]
 else:
  path[Vector2i.ZERO]=599
  for i in range(1,length):path[Vector2i(i,0)]=625 if i==1 else 626 if i%2==0 else 480
  for i in range(1,depth+1):path[Vector2i(0,i)]=286 if i%2 else 601
  if style==4:
   path[Vector2i(tee,0)]=627
   for i in range(1,depth+1):path[Vector2i(tee,-i)]=600 if i%2 else 602
 if turn==0:return _layout(path,phase)
 var turned:Dictionary={}
 for p:Vector2i in path:turned[rotate_vector(p,turn)]=path[p]
 return _layout(turned,phase,turn)

static var _learned:Dictionary={}
static func learn(g,family:int)->Dictionary:
 var s:Dictionary=g.source
 if not supports(int(s.area),str(s.source_sha256)) or family!=0:return C.fail("Choose AREA119 green industrial floor.")
 if not _learned.is_empty():return _learned
 for id:int in BASE+ARTS:
  var a:int=g.tile_art.get(id,-1)
  if a<0 or g.arts[a].labels!=[0,0,0,0] or g.decoder.has_cycle(int(g.arts[a].word)):return C.fail("Verified green line art unavailable.")
 var counts:Dictionary={};var pairs:Dictionary={};var exterior:Dictionary={};var witnesses:=0
 for y in range(1,int(s.height)-1):
  for x in range(1,int(s.width)-1):
   var c:=C.cell(s,x,y);var id:int=c.tile
   if id not in ARTS or c.code!=0 or c.corners.min()!=c.corners.max():continue
   counts[id]=int(counts.get(id,0))+1
   if UNDER[id]!=base_at(Vector2i(x,y),0):return C.fail("Source line has an unexpected floor phase.")
   for side in 4:
    var q:=Vector2i(x,y)+Vector2i(DIRS[side]);var n:=C.cell(s,q.x,q.y)
    if n.code!=0 or n.corners!=c.corners:continue
    if (int(PORTS[id])&(1<<side)) and n.tile in ARTS and (int(PORTS[n.tile])&(1<<((side+2)%4))):
     pairs[Vector3i(id,int(n.tile),side)]=true
    elif not (int(PORTS[id])&(1<<side)) and n.tile==base_at(q,0):
     exterior[Vector3i(id,int(n.tile),side)]=true;witnesses+=1
 if counts.size()!=ARTS.size():return C.fail("Incomplete native line role evidence.")
 # Re-read the source's actual elbow, tee, two vertical phases and straight.
 var examples:=[[Vector2i(14,54),Vector2i(0,0),599],[Vector2i(17,54),Vector2i(0,0),627]]
 for row in examples:
  var p:Vector2i=row[0];var c:=C.cell(s,p.x,p.y)
  if c.tile!=row[2] or c.code!=0 or c.corners!=[8,8,8,8]:return C.fail("Native junction witness changed.")
 var configs:=0
 for style in 5:
  for length in [4,6,8,14,24,64,254]:
   for depth in [1,3,8]:
    var layout:=plan(style,length,depth,3)
    if not layout.ok:continue
    for p:Vector2i in layout.path:
     var id:int=layout.path[p]
     if UNDER[id]!=layout.base[p]:return C.fail("Line background phase mismatch.")
     for side in 4:
      var q:=p+Vector2i(DIRS[side])
      if layout.contacts.has(q):continue
      if layout.path.has(q):
       if not pairs.has(Vector3i(id,int(layout.path[q]),side)):return C.fail("No native directional line join %s."%str(Vector3i(id,int(layout.path[q]),side)))
      elif not exterior.has(Vector3i(id,int(layout.ring[q]),side)):return C.fail("No native exterior line/floor join %s."%str(Vector3i(id,int(layout.ring[q]),side)))
    configs+=1
 _learned={"ok":true,"configs":configs,"pairs":pairs,"exterior":exterior,"roles":counts.size(),"witnesses":witnesses}
 return _learned

## Pixel-proven transformed source roles.  Cache only decoded reference
## metadata; the live donor still has to match the verified source hash.
static var _turn_models:Dictionary={}
static var _role_cache:Dictionary={}
static var _decoder_context:Dictionary={}
static func context(donor:Dictionary):
 if not supports(int(donor.get("area",-1)),str(donor.get("source_sha256",""))):return null
 if _decoder_context.is_empty():
  _decoder_context={"source":donor,"decoder":T.new(donor)}
 return _decoder_context

static func turn_model(g,turn:int)->Dictionary:
 if g==null or not supports(int(g.source.area),str(g.source.source_sha256)) or turn not in [0,1,2,3]:return {}
 if _turn_models.has(turn):return _turn_models[turn]
 var m:Dictionary={"turn":turn,"turned_refs":{}}
 for id:int in BASE+ARTS:
  var proof:=Inset.turned_reference(g,id,turn)
  if proof.is_empty():return {}
  m.turned_refs[id]=proof
 _turn_models[turn]=m
 return m

static func roles(g,ref:Dictionary,turn:int)->Array:
 if g==null or ref.is_empty() or ref.has("join") or not supports(int(ref.get("area",-1)),str(ref.get("source_sha256",""))):return []
 var key:Vector3i=Vector3i(int(ref.get("offset",-1)),int(ref.get("orientation",-1)),turn)
 if _role_cache.has(key):return _role_cache[key]
 var model:=turn_model(g,turn);var found:Array=[]
 if not model.is_empty():
  for id:int in BASE+ARTS:
   if Inset.matches(g,model,ref,id):found.append(id)
 if _role_cache.size()>=8192:_role_cache.clear()
 _role_cache[key]=found
 return found

static func role(g,ref:Dictionary,only_line:bool=false)->int:
 for turn in 4:
  for id:int in roles(g,ref,turn):
   if not only_line or id in ARTS:return id
 return -1

static func matches_ref(g,route:Dictionary,ref:Dictionary,id:int)->bool:
 var model:=turn_model(g,int(route.get("turn",0)))
 return not model.is_empty() and Inset.matches(g,model,ref,id)

static func source_ref(g,route:Dictionary,id:int,p:Vector2i)->Dictionary:
 var model:=turn_model(g,int(route.get("turn",0)))
 if model.is_empty() or not model.turned_refs.has(id):return {}
 return Inset.source_ref(g,model,id,p)

## Search a globally consistent canonical orientation.  The underlying
## pattern phase and observed directed native joins are both required.
static func _component_turn(refs:Dictionary,g,p:Vector2i,id:int,turn:int)->Dictionary:
 var start_phase:=BASE.find(UNDER[id]);var path:Dictionary={};var queue:Array[Vector2i]=[p];path[p]=id
 var i:=0
 while i<queue.size():
  var at:=queue[i];i+=1;var t:int=path[at]
  for side in 4:
   var native_side:=posmod(side-turn,4)
   if not (int(PORTS[t])&(1<<native_side)):continue
   var q:=at+Vector2i(DIRS[side]);var candidates:Array=[]
   var mutual:=false
   for n:int in roles(g,refs.get(q,{}),turn):
    if n not in ARTS or not (int(PORTS[n])&(1<<((native_side+2)%4))):continue
    mutual=true
    if UNDER[n]!=_rotated_base(q-p,start_phase,turn) or not _learned.pairs.has(Vector3i(t,n,native_side)):continue
    candidates.append(n)
   if candidates.is_empty():
    if mutual:return {}
    continue
   if candidates.size()!=1:return {}
   var n:int=candidates[0]
   if path.has(q):
    if int(path[q])!=n:return {}
   else:path[q]=n;queue.append(q)
 if path.size()<2:return {}
 var local:Dictionary={}
 for q:Vector2i in path:local[q-p]=path[q]
 var row:=_layout(local,start_phase,turn)
 var phase_tiles:Array=[]
 for j in 4:phase_tiles.append(_rotated_base(Vector2i(j%2,j/2),start_phase,turn))
 row.offsets=row.path;row.base_tiles=phase_tiles;row.anchor=p;row.turned_refs=turn_model(g,turn).turned_refs
 var proof:=0
 for q:Vector2i in row.ring:
  if matches_ref(g,row,refs.get(p+q,{}),int(row.ring[q])):proof+=1
 row.ring_proof=proof
 return row

static func _same_restoration(a:Dictionary,b:Dictionary)->bool:
 if a.path.size()!=b.path.size():return false
 for q:Vector2i in a.path:
  if not b.path.has(q):return false
  var x:Dictionary=a.turned_refs[a.base[q]];var y:Dictionary=b.turned_refs[b.base[q]]
  if int(x.word)!=int(y.word):return false
 return true

## Exact graph, translated or quarter-turned.  When symmetry permits
## multiple assignments, the actual adjacent floor resolves the phase.
## Never choose an equally credible but different restoration.
static func component(refs:Dictionary,donor:Dictionary,p:Vector2i)->Dictionary:
 var g=context(donor)
 if g==null or _learned.is_empty():return {}
 var best:Dictionary={};var ambiguous:=false
 for turn in 4:
  for id:int in roles(g,refs.get(p,{}),turn):
   if id not in ARTS:continue
   var row:=_component_turn(refs,g,p,id,turn)
   if row.is_empty():continue
   if best.is_empty() or row.path.size()>best.path.size() or (row.path.size()==best.path.size() and row.ring_proof>best.ring_proof):
    best=row;ambiguous=false
   elif row.path.size()==best.path.size() and row.ring_proof==best.ring_proof and not _same_restoration(best,row):ambiguous=true
 return {} if ambiguous else best
