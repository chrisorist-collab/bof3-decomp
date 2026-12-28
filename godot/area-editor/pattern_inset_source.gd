extends RefCounted
## Explicit complete inset art, never scattered as organic floor detail.
## The source witness is re-read from the player's own media; no pixels stored.
const C:=preload("res://area_codec.gd")
const INDEX:="res://native-pattern-inset-catalog.json"
const DIRS:=[Vector2i.UP,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.LEFT]
static var _loaded:=false
static var _rows:Array=[]

static func catalog()->Array:
 if _loaded:return _rows
 _loaded=true
 if not FileAccess.file_exists(INDEX):return _rows
 var d:Variant=JSON.parse_string(FileAccess.get_file_as_string(INDEX))
 if d is Dictionary and d.get("format","")=="BOF3-NATIVE-PATTERN-INSET-1" and d.get("areas",[]) is Array:_rows=d.areas
 return _rows

static func supports_source(area:int,sha:String)->bool:
 return catalog().any(func(r):return int(r.area)==area and str(r.sha)==sha)

static func base_at(m:Dictionary,q:Vector2i)->int:
 return int(m.base_tiles[posmod(q.x,2)+2*posmod(q.y,2)])

static func learn(g,style:Dictionary)->Array:
 var result:Array=[]
 if int(style.get("phase_count",0))!=4:return result
 var s:Dictionary=g.source
 for row:Dictionary in catalog():
  if int(row.area)!=int(s.area) or int(row.family)!=int(style.family) or str(row.sha)!=s.source_sha256:continue
  var tiles:Array=row.tiles.map(func(t):return int(t));var phase:int=row.phase
  var explicit:bool=row.get("explicit_complete",false)
  var width:=int(row.get("width",2));var height:=int(row.get("height",2))
  if width<2 or height<2 or width>16 or height>16 or tiles.size()!=width*height or phase<0 or phase>3 or not C.integer(row.witnesses,1 if explicit else 2,10000):continue
  if not explicit and (width!=2 or height!=2):continue
  var base:Array=[];var offsets:Dictionary={};var ring:Dictionary={};var ids:Array=[];var valid:=true
  for i in tiles.size():
   var q:=Vector2i(i%width,i/width);var tile:int=tiles[i];var aid:int=g.tile_art.get(tile,-1)
   if aid<0 or ids.has(aid) or style.phase_arts.has(aid) or g.arts[aid].floor!=tile or (not explicit and g.arts[aid].labels!=[style.family,style.family,style.family,style.family]) or g.decoder.has_cycle(int(g.arts[aid].word)):valid=false;break
   ids.append(aid);offsets[q]=tile
  if not valid:continue
  for i in 4:
   var q:=Vector2i(i%2,i/2);base.append(int(style.phase_tiles[posmod(q.x+(phase&1),2)+2*posmod(q.y+((phase>>1)&1),2)]))
  var m:Dictionary={"name":row.name,"offsets":offsets,"base_tiles":base,"phase":phase,"family":int(style.family),"width":width,"height":height,"explicit_complete":explicit}
  for y in range(-1,height+1):
   for x in range(-1,width+1):
    var q:=Vector2i(x,y)
    if not offsets.has(q):ring[q]=true
  m.ring=ring
  # Every possible exterior contact must be compatible with the expected
  # phase. A horizontal/vertical dividing strip fails this criterion.
  var gap_max:=0.0;var gap_total:=0.0;var edges:=0
  for q:Vector2i in offsets:
   var aid:int=g.tile_art[offsets[q]]
   for side in 4:
    var n:Vector2i=q+DIRS[side]
    if offsets.has(n):continue
    var b:int=g.tile_art[base_at(m,n)];var gap:=0.0
    for k in 4:gap+=g.arts[aid].edge_strips[side][k].distance_to(g.arts[b].edge_strips[(side+2)%4][k])/4.0
    gap_max=maxf(gap_max,gap);gap_total+=gap;edges+=1
  if edges!=2*(width+height) or (not explicit and (gap_max>0.045 or gap_total/edges>0.035)):continue
  var witnesses:=0;var open_witnesses:=0
  for y in range(2,int(s.height)-height-1):
   for x in range(2,int(s.width)-width-1):
    if not style.has("local_phase_tested") and posmod(x,2)+2*posmod(y,2)!=phase:continue
    var p:=Vector2i(x,y);var z:int=C.cell(s,x,y).corners[0];var all:=true;var open:=true
    for k:Vector2i in offsets:
     var q:=p+k;var c:=C.cell(s,q.x,q.y)
     if c.code not in [0,16] or c.corners!=[z,z,z,z] or int(g.tile_art.get(int(c.tile),-1))!=int(g.tile_art[offsets[k]]):all=false;break
     if c.code!=0:open=false
    if not all:continue
    var matched:=0;var sides:Dictionary={}
    for k:Vector2i in offsets:
     for side in 4:
      var local:Vector2i=k+DIRS[side]
      if offsets.has(local):continue
      var q:=p+local;var c:=C.cell(s,q.x,q.y)
      if c.corners==[z,z,z,z] and int(g.tile_art.get(int(c.tile),-1))==int(g.tile_art[base_at(m,local)]):matched+=1;sides[side]=true
    if explicit:
     # For a unique decorative grate, a full exact source ring is the
     # evidence: its metal edges are intentionally unlike the floor.
     if not open or matched!=edges or sides.size()!=4:continue
     var all_ring:=true
     for k:Vector2i in ring:
      var q:=p+k;var c:=C.cell(s,q.x,q.y)
      if c.code!=0 or c.corners!=[z,z,z,z] or int(g.tile_art.get(int(c.tile),-1))!=int(g.tile_art[base_at(m,k)]):all_ring=false;break
     if not all_ring:continue
     witnesses+=1;open_witnesses+=1
    elif matched>=3 and sides.size()>=2:
     witnesses+=1;open_witnesses+=int(open)
  if witnesses!=int(row.witnesses) or open_witnesses!=int(row.open_witnesses) or open_witnesses<(1 if explicit else 2):continue
  m.merge({"witnesses":witnesses,"open_witnesses":open_witnesses,"edge_max":gap_max,"edge_mean":gap_total/edges})
  if not explicit and row.get("automatic_organic",false) and style.has("local_phase_counts"):
   var population:=0
   for v:int in style.local_phase_counts.values():population+=v
   # One of four anchor phases is eligible. Match the density of the
   # witnessed complete native motifs, never randomize individual pieces.
   m.automatic_density=clampf(4.0*float(open_witnesses)/maxf(1.0,float(population)),0.0,0.018)
  result.append(m)
 return result

static func preview(g,m:Dictionary)->Texture2D:
 var im:=Image.create(int(m.get("width",2))*16,int(m.get("height",2))*16,false,Image.FORMAT_RGBA8)
 for q:Vector2i in m.offsets:
  var t:Texture2D=g.decoder.swatch(int(m.offsets[q]))
  if t==null:return null
  im.blit_rect(t.get_image(),Rect2i(0,0,16,16),q*16)
 return ImageTexture.create_from_image(im)

## Mixed-classified artwork is not a terrain family itself. Only a verified
## explicit full manual motif may supply its background family for sculpt.
static func manual_family(g,tile:int)->int:
 for row:Dictionary in catalog():
  if not row.get("explicit_complete",false) or int(row.area)!=int(g.source.area) or row.sha!=g.source.source_sha256 or not row.tiles.any(func(v):return int(v)==tile):continue
  var style:Dictionary=g.native_detail.learn(g,int(row.family))
  for m:Dictionary in style.get("manual_insets",[]):
   if m.get("explicit_complete",false) and m.offsets.values().has(tile):return int(row.family)
 return -1

## A whole explicit panel can be turned with its floor.  The geometry of
## the panel and ring is transformed together, never individual guessed
## fragments.  Generated references remain source-only.
static func _turn_cell(q:Vector2i,size:Vector2i,turn:int)->Vector2i:
 match turn:
  1:return Vector2i(size.y-1-q.y,q.x)
  2:return size-Vector2i.ONE-q
  3:return Vector2i(q.y,size.x-1-q.x)
 return q

static var _turn_cache:Dictionary={}
## Verify a single local source tile turn; this is deliberately separate
## from proving the footprint of a complete inset or route.
static func turned_reference(g,tile:int,turn:int)->Dictionary:
 if tile<0 or turn not in [0,1,2,3]:return {}
 var off:int=int(g.source.tiles)+4*tile
 if off+4>g.source.bundle.size():return {}
 var raw:int=g.source.bundle.decode_u32(off)
 var orientation:int=g.decoder.floor_orientation(raw,turn)
 if orientation<0 or g.decoder.has_cycle(raw):return {}
 var word:int=(raw&~0x70000)|(orientation<<16)
 if not C.Borrow.validate(g.source,word,true):return {}
 var orig:Texture2D=g.decoder.floor_texture_word(raw)
 var texture:Texture2D=g.decoder.floor_texture_word(word)
 if orig==null or texture==null:return {}
 var expected:=orig.get_image().duplicate() as Image
 for i in turn:expected.rotate_90(CLOCKWISE)
 if expected.get_size()!=texture.get_image().get_size() or expected.get_data()!=texture.get_image().get_data():return {}
 return {"offset":off,"orientation":orientation if word!=raw else -1,"word":word,"uv":g.decoder._uv(word),"symmetric":expected.get_data()==orig.get_image().get_data()}

static func turned(g,m:Dictionary,turn:int)->Dictionary:
 if not m.get("explicit_complete",false):return m if turn==0 else {}
 var key:String="%s:%s:%d:%d"%[g.source.source_sha256,m.name,int(m.phase),turn]
 if _turn_cache.has(key):return _turn_cache[key]
 var v:Dictionary=m.duplicate(true);v.turn=turn;v.offsets={};v.ring={};v.base_tiles=[0,0,0,0]
 var size:=Vector2i(m.width,m.height)
 var next_size:=Vector2i(size.y,size.x) if turn%2 else size
 v.width=next_size.x;v.height=next_size.y
 for q:Vector2i in m.offsets:v.offsets[_turn_cell(q,size,turn)]=m.offsets[q]
 for q:Vector2i in m.ring:v.ring[_turn_cell(q,size,turn)]=true
 for i in 4:
  var q:=Vector2i(i%2,i/2);var n:=_turn_cell(q,size,turn)
  v.base_tiles[posmod(n.x,2)+2*posmod(n.y,2)]=m.base_tiles[i]
 v.turned_refs={}
 var tiles:Array=v.offsets.values()+v.base_tiles
 for t in tiles:
  var tile:=int(t)
  if v.turned_refs.has(tile):continue
  var proof:=turned_reference(g,tile,turn)
  if proof.is_empty():return {}
  v.turned_refs[tile]=proof
 if _turn_cache.size()>=32:_turn_cache.clear()
 _turn_cache[key]=v
 return v

static func matches(g,m:Dictionary,ref:Dictionary,tile:int)->bool:
 if ref.is_empty() or int(ref.get("area",-1))!=int(g.source.area) or ref.get("source_sha256","")!=g.source.source_sha256 or ref.has("join"):return false
 var off:=int(ref.get("offset",-1))
 if not m.has("turned_refs"):return not ref.has("orientation") and off==int(g.source.tiles)+4*tile
 var wanted:Dictionary=m.turned_refs.get(tile,{})
 if wanted.is_empty() or off<int(g.source.tiles) or off+4>g.source.bundle.size() or (off-int(g.source.tiles))%4!=0:return false
 var raw:int=g.source.bundle.decode_u32(off)
 var word:int=(raw&~0x70000)|(int(ref.orientation)<<16) if ref.has("orientation") else raw
 if word==int(wanted.word):return true
 if (word&~0x70fff)!=(int(wanted.word)&~0x70fff):return false
 if g.decoder._uv(word)==wanted.uv:return true
 return wanted.symmetric and off==int(wanted.offset) and not ref.has("orientation")

static func source_ref(g,m:Dictionary,tile:int,p:Vector2i)->Dictionary:
 var r:Dictionary={"area":int(g.source.area),"source_sha256":g.source.source_sha256,"offset":int(g.source.tiles)+4*tile,"x":p.x,"y":p.y}
 if m.has("turned_refs"):
  var wanted:Dictionary=m.turned_refs[tile]
  if int(wanted.orientation)>=0:r.orientation=int(wanted.orientation)
 return r

static func find(g,m:Dictionary,refs:Dictionary,p:Vector2i,panel:bool=true,require_ring:bool=false)->Dictionary:
 var turns:int=4 if m.get("explicit_complete",false) else 1
 for turn in turns:
  var v:=turned(g,m,turn)
  if v.is_empty():continue
  for q:Vector2i in v.offsets:
   if not matches(g,v,refs.get(p,{}),int(v.offsets[q]) if panel else base_at(v,q)):continue
   var anchor:=p-q;var valid:=true
   for k:Vector2i in v.offsets.keys()+(v.ring.keys() if require_ring else []):
    if not matches(g,v,refs.get(anchor+k,{}),int(v.offsets[k]) if panel and v.offsets.has(k) else base_at(v,k)):valid=false;break
   if valid:return {"anchor":anchor,"motif":v}
 return {}

## Resolve a native source role, including an exact transformed alias.
## Role identification alone never establishes whole panel ownership.
static var _role_cache:Dictionary={}
static func explicit_role(g,ref:Dictionary)->Dictionary:
 if ref.is_empty() or ref.has("join") or int(ref.get("area",-1))!=int(g.source.area) or str(ref.get("source_sha256",""))!=str(g.source.source_sha256):return {}
 var key:String="%s:%d:%d"%[g.source.source_sha256,int(ref.offset),int(ref.get("orientation",-1))]
 if _role_cache.has(key):return _role_cache[key]
 for row:Dictionary in catalog():
  if not row.get("explicit_complete",false) or int(row.area)!=int(g.source.area) or str(row.sha)!=str(g.source.source_sha256):continue
  var style:Dictionary=g.native_detail.learn(g,int(row.family))
  for m:Dictionary in style.get("manual_insets",[]):
   if not m.get("explicit_complete",false):continue
   for turn in 4:
    var v:=turned(g,m,turn)
    if v.is_empty():continue
    for tile in v.offsets.values():
     if matches(g,v,ref,int(tile)):
      var result:Dictionary={"tile":int(tile),"family":int(row.family)}
      _role_cache[key]=result
      return result
 if _role_cache.size()>=8192:_role_cache.clear()
 _role_cache[key]={}
 return {}
