extends RefCounted
## Native dark-floor double line routing, proven by AREA157 cap adjacency.
## This is decorative surface art, not electrical logic or a native event.
const C:=preload("res://area_codec.gd")
const Guide:=preload("res://industrial_guide_source.gd")
const SHA:=Guide.SHA
const BASE:=Guide.BASE
const ARTS:=[526,527,528,529,584,585,586,589,590,591,592,593,594]
const DIRS:=[Vector2i.UP,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.LEFT]

static func plan(style:int,length:int,diagonal:int=5)->Dictionary:
 if style not in [0,1,2] or length<2 or length>16 or length%2!=0 or (style==2 and (diagonal<3 or diagonal>9 or diagonal%2!=1)):return C.fail("Choose an even straight length 2-16 and an odd diagonal length 3-9.")
 var path:Dictionary={};var contacts:Dictionary={};var ring:Dictionary={};var base:Dictionary={}
 var phase:=2 if style==1 else 3
 for i in length:
  if style==1:
   path[Vector2i(0,i)]=526 if i%2==0 else 528
   path[Vector2i(1,i)]=527 if i%2==0 else 529
  else:
   path[Vector2i(i,0)]=584 if i%2==0 else 585
   path[Vector2i(i,1)]=589 if i%2==0 else 590
 if style==2:
  path[Vector2i(length,0)]=586
  for i in diagonal:
   var q:=Vector2i(length+i,1+i);path[q]=591 if i%2==0 else 594;path[q+Vector2i.RIGHT]=592
   if i<diagonal-2:path[q+Vector2i.DOWN]=593
  contacts[Vector2i(length+diagonal-1,diagonal+1)]=true
  contacts[Vector2i(length+diagonal,diagonal+1)]=true
 if style==1:
  for x in 2:
   contacts[Vector2i(x,-1)]=true;contacts[Vector2i(x,length)]=true
 else:
  for y in 2:
   contacts[Vector2i(-1,y)]=true
   if style==0:contacts[Vector2i(length,y)]=true
 for p:Vector2i in path:
  base[p]=Guide.base_at(p,phase)
  for d:Vector2i in DIRS:
   var q:=p+d
   if not path.has(q) and not contacts.has(q):ring[q]=Guide.base_at(q,phase);base[q]=ring[q]
 return {"ok":true,"path":path,"contacts":contacts,"ring":ring,"base":base,"phase":phase}

static func learn(g,family:int)->Dictionary:
 var s:Dictionary=g.source
 if int(s.area)!=157 or str(s.source_sha256)!=SHA or family!=1:return C.fail("Choose AREA157 Ground002, the native dark industrial floor.")
 for tile:int in BASE+ARTS:
  var aid:int=g.tile_art.get(tile,-1)
  if aid<0 or g.decoder.has_cycle(int(g.arts[aid].word)):return C.fail("Native circuit reference art unavailable.")
 var pairs:Dictionary={};var witnesses:Dictionary={};var complete:=[0,0,0];var terminal_native:=0
 for y in range(1,int(s.height)-1):
  for x in range(1,int(s.width)-1):
   var a:=C.cell(s,x,y);var t:int=a.tile
   if t not in ARTS or a.code not in [0,16] or a.corners.min()!=a.corners.max():continue
   witnesses[t]=int(witnesses.get(t,0))+1
   for side in 4:
    var q:Vector2i=Vector2i(x,y)+DIRS[side];var b:=C.cell(s,q.x,q.y)
    if b.tile in ARTS+BASE and b.corners==a.corners and b.code in [0,16]:pairs[Vector3i(t,int(b.tile),side)]=true
 # Revalidate full native open vertical run and full solid horizontal-bend
 # sequence, with exact source terminal contacts on the latter.
 for row in [[0,Vector2i(51,51),4,5],[1,Vector2i(44,41),4,5],[2,Vector2i(51,51),4,5]]:
  var style:int=row[0];var origin:Vector2i=row[1];var layout:=plan(style,int(row[2]),int(row[3]));var level:int=C.cell(s,origin.x,origin.y).corners[0]
  var valid:=true
  for p:Vector2i in layout.path:
   var q:=origin+p;var c:=C.cell(s,q.x,q.y)
   if c.tile!=layout.path[p] or c.code not in [0,16] or c.corners!=[level,level,level,level]:valid=false;break
  if not valid:continue
  complete[style]+=1
  if style==2:
   for p:Vector2i in layout.contacts:
    var q:=origin+p;var c:=C.cell(s,q.x,q.y)
    if c.corners==[level+24,level+24,level+24,level+24]:terminal_native+=1
 if complete!=[1,1,1] or terminal_native!=4 or witnesses.size()!=ARTS.size():return C.fail("Native line sequences or terminal rise did not revalidate: %s %d %d"%[complete,terminal_native,witnesses.size()])
 var max_exterior:=0.0;var max_clip:=0.0;var max_inside:=0.0;var configs:=0
 for style in 3:
  for n in range(2,17,2):
   for d in (range(3,10,2) if style==2 else [5]):
    var layout:=plan(style,n,d);configs+=1
    for p:Vector2i in layout.path:
     var t:int=layout.path[p];var a:int=g.tile_art[t]
     for side in 4:
      var q:Vector2i=p+DIRS[side]
      if layout.contacts.has(q):continue
      var inside:bool=layout.path.has(q);var tile:int=layout.path[q] if inside else layout.ring[q]
      if inside and not pairs.has(Vector3i(t,tile,side)):return C.fail("A requested line join lacks an exact native directional witness.")
      var b:int=g.tile_art[tile];var gap:=0.0
      for k in 4:gap+=g.arts[a].edge_strips[side][k].distance_to(g.arts[b].edge_strips[(side+2)%4][k])/4.0
      # The bright line crosses the seam, so large color differences
      # inside a source-exact pair are intentional; outside must match.
      if inside:max_inside=maxf(max_inside,gap)
      elif gap>0.005:
       if style!=2 or q.y!=d or not pairs.has(Vector3i(t,tile,side)):return C.fail("An exterior line discontinuity lacks native terminal evidence.")
       max_clip=maxf(max_clip,gap)
      else:max_exterior=maxf(max_exterior,gap)
 if max_exterior>0.005:return C.fail("Exterior circuit art does not match the native dark floor: %s"%max_exterior)
 return {"ok":true,"configs":configs,"pairs":pairs.size(),"roles":witnesses.size(),"max_exterior":max_exterior,"max_inside":max_inside,"max_clip":max_clip,"terminals":terminal_native}

## Exact motif identity for reversible relief ownership. A terminal is
## separate from the matching ordinary floor ring and cannot be painted.
static var _motifs:Array=[]
static func motifs()->Array:
 if not _motifs.is_empty():return _motifs
 var result:Array=[]
 for style in [2,0,1]:
  for length in range(16,1,-2):
   for d in (range(9,2,-2) if style==2 else [5]):
    var row:=plan(style,length,d)
    var base:Array=[]
    for i in 4:base.append(Guide.base_at(Vector2i(i%2,i/2),int(row.phase)))
    result.append({"offsets":row.path,"ring":row.ring,"contacts":row.contacts,"base_tiles":base,"phase":row.phase})
 _motifs=result
 return _motifs
