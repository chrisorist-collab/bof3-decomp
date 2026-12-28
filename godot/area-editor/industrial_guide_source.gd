extends RefCounted
## Native AREA157 directional floor guide art. This is not a terrain material
## or a scripted arrow: all roles and horizontal continuations are witnessed.
const C:=preload("res://area_codec.gd")
const SHA:="8d2bd20504b2105c5b13a32ac12ecac04945cb2ed4c5deb759b940b1d0dc808a"
const BASE:=[122,234,242,125]
const DOWN:=[596,380,597,598]
const UP:=[538,539,540]

static func base_at(q:Vector2i,phase:int)->int:
 return BASE[posmod(q.x+(phase&1),2)+2*posmod(q.y+((phase>>1)&1),2)]

static func sequence(style:int,amount:int)->Array:
 var row:Array=[]
 if style==0 and amount>=1 and amount<=4:
  row=[596]
  for i in amount:row.append(380)
  row.append_array([597,380,598])
 elif style==1 and amount>=1 and amount<=2:
  row=[538]
  for i in amount:row.append_array([539,540])
 return row

static func learn(g,family:int)->Dictionary:
 var s:Dictionary=g.source
 if int(s.area)!=157 or str(s.source_sha256)!=SHA or family!=1:return C.fail("Choose AREA157 Ground002, the native dark industrial floor.")
 for tile:int in BASE+DOWN+UP:
  var aid:int=g.tile_art.get(tile,-1)
  if aid<0 or g.decoder.has_cycle(int(g.arts[aid].word)):return C.fail("Native guide reference art is unavailable.")
  if tile in BASE and g.arts[aid].labels!=[1,1,1,1]:return C.fail("Industrial ground reference is not the verified material.")
 var gap_max:=0.0
 var edges:Dictionary={};var roles:Dictionary={};var complete:=[0,0];var open:=[0,0];var longest:=0
 for y in range(1,int(s.height)-1):
  for x in range(1,int(s.width)-1):
   var c:=C.cell(s,x,y);var t:int=c.tile
   if t not in DOWN+UP or c.code not in [0,16,192] or c.corners.min()!=c.corners.max():continue
   var level:int=c.corners[0];var right:=C.cell(s,x+1,y)
   if right.code in [0,16,192] and right.corners==c.corners and right.tile in DOWN+UP:
    var key:=Vector2i(t,int(right.tile));edges[key]=int(edges.get(key,0))+1
   if t not in [596,538]:continue
   var style:=0 if t==596 else 1;var phase:=3 if style==0 else 0
   var run:Array=[]
   for i in range(0,int(s.width)-x-1):
    var cell:=C.cell(s,x+i,y)
    if cell.tile not in (DOWN if style==0 else UP) or cell.corners!=[level,level,level,level] or cell.code not in [0,16,192]:break
    run.append(int(cell.tile))
    if cell.tile==598:break
   var witnessed:=0
   for candidate in 4:
    if c.code==0 and candidate!=phase:continue
    var count:=0
    for i in run.size():
     var a:=C.cell(s,x+i,y-1);var b:=C.cell(s,x+i,y+1)
     if a.corners==c.corners and a.tile==base_at(Vector2i(i,-1),candidate):count+=1
     if b.corners==c.corners and b.tile==base_at(Vector2i(i,1),candidate):count+=1
    witnessed=maxi(witnessed,count)
   if witnessed<run.size():continue
   for tile:int in run:roles[tile]=int(roles.get(tile,0))+1
   if style==0:
    var arrow:=run.find(597)
    if arrow>=2:
     longest=maxi(longest,arrow-1);open[0]+=int(c.code==0)
     if run[-1]==598:complete[0]+=1
   elif run==sequence(1,2):complete[1]+=1;open[1]+=int(c.code==0)
 if complete[0]<1 or complete[1]<1 or open[0]<1 or open[1]<1 or longest<4:return C.fail("Native guide sequences or adjacent floor phases did not revalidate.")
 for style in 2:
  for n in range(1,5 if style==0 else 3):
   var seq:=sequence(style,n)
   for i in range(seq.size()-1):
    if not edges.has(Vector2i(seq[i],seq[i+1])):return C.fail("A guide join lacks a native witness.")
   for i in seq.size():
    var aid:int=g.tile_art[seq[i]]
    for side in 4:
     var q:Vector2i=Vector2i(i,0)+g.DIRS[side]
     var pair:int=seq[q.x] if q.y==0 and q.x>=0 and q.x<seq.size() else base_at(q,3 if style==0 else 0)
     var other:int=g.tile_art[pair];var gap:=0.0
     for k in 4:gap+=g.arts[aid].edge_strips[side][k].distance_to(g.arts[other].edge_strips[(side+2)%4][k])/4.0
     gap_max=maxf(gap_max,gap)
   if gap_max>0.005:return C.fail("Guide edge does not match the native floor.")
 for tile:int in DOWN+UP:
  if not roles.has(tile):return C.fail("A guide role lacks a native floor-context witness.")
 return {"ok":true,"complete":complete,"open":open,"roles":roles,"edges":edges,"max_dash":longest,"edge_max":gap_max}


## The authored strip's identity can be recovered from complete exact
## guide references and its surrounding phase after a region is moved.
static func motifs()->Array:
 var result:Array=[]
 for style in 2:
  var phase:=3 if style==0 else 0
  for amount in range(4 if style==0 else 2,0,-1):
   var row:=sequence(style,amount);var offsets:Dictionary={};var ring:Dictionary={};var base:Array=[]
   for i in 4:base.append(base_at(Vector2i(i%2,i/2),phase))
   for y in range(-1,2):
    for x in range(-1,row.size()+1):
     var q:=Vector2i(x,y)
     if y==0 and x>=0 and x<row.size():offsets[q]=row[x]
     else:ring[q]=true
   result.append({"offsets":offsets,"ring":ring,"base_tiles":base,"phase":phase})
 return result
