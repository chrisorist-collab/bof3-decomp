extends RefCounted
## Learn a recessed architectural floor band from native closed-height
## edges, not from a superficially similar grass/path swatch.
const C:=preload("res://area_codec.gd")
const R:=preload("res://scene_records.gd")
static var cache:Dictionary={}
static func _flat(c:Dictionary)->bool:
 return c.get("ok",false) and c.tile>0 and c.corners.min()==c.corners.max()
static func _pure(g,c:Dictionary,family:int)->bool:
 return _flat(c) and g._material_labels(c.tile)==[family,family,family,family]
static func _floor(g,tile:int)->bool:
 var aid:int=g.tile_art.get(tile,-1)
 return aid>=0 and g.arts[aid].flat_open>0 and (int(g.known.get(tile,0))&1)!=0 and C.Borrow.validate(g.source,g.arts[aid].word,true)
static func _best(hist:Dictionary)->int:
 var best:=-1;var count:=0
 for tile:int in hist:
  if int(hist[tile])>count or (int(hist[tile])==count and tile<best):best=tile;count=int(hist[tile])
 return best
static func _wall(s:Dictionary,p:Vector2i,east:bool)->int:
 var at:=R.wall_offset(s,p.x,p.y,east)
 return at if at>=0 and C.Borrow.validate(s,s.bundle.decode_u32(at),true) else -1
static var run_hash:=""
static var run_families:Dictionary={}
static var open_totals:Dictionary={}
static func _runs(g)->void:
 var s:Dictionary=g.source
 if run_hash==s.source_sha256:return
 run_hash=s.source_sha256;run_families.clear();open_totals.clear()
 for y in range(2,s.height-2):
  var x:=2
  while x<s.width-2:
   var c:=C.cell(s,x,y)
   var labels:Array=g._material_labels(c.tile) if _flat(c) else []
   if labels.size()!=4 or labels.has(-1) or not labels.all(func(f):return f==labels[0]):x+=1;continue
   var family:int=labels[0];var start:=x;var z:int=c.corners[0]
   while x<s.width-2:
    var n:=C.cell(s,x,y)
    if not _pure(g,n,family) or n.corners[0]!=z:break
    if n.code in [0,0xc0]:open_totals[family]=int(open_totals.get(family,0))+1
    x+=1
   if x-start<4:continue
   if not run_families.has(family):run_families[family]={}
   var k:=Vector3i(start,x-1,z)
   if not run_families[family].has(k):run_families[family][k]=[]
   run_families[family][k].append(y)

static func learn(g,family:int)->Dictionary:
 var s:Dictionary=g.source;var key:="%s:%d"%[s.source_sha256,family]
 if cache.has(key):return cache[key]
 var failure:=C.fail("No native recessed flat band with complete repeated row art and source retaining edges was found for this material.")
 _runs(g)
 var runs:Dictionary=run_families.get(family,{})
 var best:Dictionary={};var score:=0
 for run:Vector3i in runs:
  var ys:Array=runs[run];var groups:Array=[];var part:Array=[]
  for y:int in ys:
   if not part.is_empty() and y!=int(part[-1])+1:groups.append(part);part=[]
   part.append(y)
  if not part.is_empty():groups.append(part)
  for rows:Array in groups:
   if rows.size()<2 or rows.size()>6:continue
   var left:=run.x-1;var right:=run.y+1;var top:int=rows[0];var bottom:int=rows[-1]
   var land:=C.cell(s,left-1,top);if not _flat(land):continue
   var rise:int=land.corners[0]-run.z
   if rise<5 or rise>64:continue
   var good:=true
   for x in range(left,right+1):
    for y in [top-1,bottom+1]:
     var c:=C.cell(s,x,y)
     if not _flat(c) or c.corners[0]!=run.z+rise:good=false
   for y:int in rows:
    for x in [left-1,right+1]:
     var c:=C.cell(s,x,y)
     if not _flat(c) or c.corners[0]!=run.z+rise:good=false
   if not good:continue
   var roles:Array=[];var north_words:Dictionary={};var north_offsets:Dictionary={};var left_north:=-1;var right_north:=-1
   for x in range(left,right+1):
    var at:=_wall(s,Vector2i(x,top-1),false)
    if at<0:good=false;break
    if x==left:left_north=at
    elif x==right:right_north=at
    else:
     var word:int=s.bundle.decode_u32(at);north_words[word]=int(north_words.get(word,0))+1;north_offsets[word]=at
   if not good or north_words.is_empty():continue
   var north_word:=_best(north_words)
   for y:int in rows:
    var l:=C.cell(s,left,y);var r:=C.cell(s,right,y)
    if not _flat(l) or not _flat(r) or l.corners[0]!=run.z or r.corners[0]!=run.z or not _floor(g,l.tile) or not _floor(g,r.tile):good=false;break
    var hist:Dictionary={}
    for x in range(run.x,run.y+1):
     var c:=C.cell(s,x,y)
     if _floor(g,c.tile):hist[int(c.tile)]=int(hist.get(int(c.tile),0))+1
    var center:=_best(hist);var west:=_wall(s,Vector2i(left-1,y),true)
    if center<0 or hist[center]<2 or west<0:good=false;break
    roles.append({"left":int(s.tiles)+4*int(l.tile),"middle":int(s.tiles)+4*center,"right":int(s.tiles)+4*int(r.tile),"west_wall":west,"repeat_witnesses":hist[center]})
   if not good:continue
   var n:int=rows.size()*(run.y-run.x+1)
   var open_core:=0
   for y:int in rows:
    for x in range(run.x,run.y+1):
     if C.cell(s,x,y).code in [0,0xc0]:open_core+=1
   if n>score:
    score=n;best={"ok":true,"family":family,"depth":rise,"native_rows":rows.size(),"native_core_width":run.y-run.x+1,"rows":roles,"north_left":left_north,"north_middle":north_offsets[north_word],"north_right":right_north,"source_sha256":s.source_sha256,"source_area":s.area,"native_core_witnesses":n,"band_flat_open":open_core,"all_flat_open":int(open_totals.get(family,0)),"exclusive":open_core>0 and open_core==int(open_totals.get(family,0))}
 if not best.is_empty():
  # Exclusivity must include even the outer source-grid cells, not only
  # the interior where a complete retaining-band motif can be learned.
  var total:=0
  for y in s.height:
   for x in s.width:
    var c:=C.cell(s,x,y)
    if c.code in [0,0xc0] and _pure(g,c,family):total+=1
  best.all_flat_open=total;best.exclusive=total>0 and best.band_flat_open==total
 var result:=best if not best.is_empty() else failure
 cache[key]=result;return result

static var _catalog_ready:=false
static var _exclusive:Dictionary={}
## Fast identity guard for ordinary flat painting. Recheck the actual
## original geometry before refusing a color-only fallback.
static func exclusive(g,family:int)->bool:
 if not _catalog_ready:
  _catalog_ready=true
  var path:="res://native-recessed-bands.json"
  if FileAccess.file_exists(path):
   var data:Variant=JSON.parse_string(FileAccess.get_file_as_string(path))
   if data is Dictionary and data.get("format","")=="BOF3-NATIVE-RECESSED-BAND-1":
    for r:Dictionary in data.get("rows",[]):
     if r.get("exclusive",false):_exclusive["%s:%d"%[r.source_sha256,int(r.family)]]=true
 var key:="%s:%d"%[g.source.source_sha256,family]
 if not _exclusive.has(key):return false
 var actual:=learn(g,family)
 return actual.ok and actual.exclusive
