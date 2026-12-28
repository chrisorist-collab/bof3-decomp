extends RefCounted
## Solve a connected set of unresolved flat transitions as one component.
## Every chosen edge must match actual neighboring source art, including
## jointly repaired cells. Never replace a previously resolved cell. A
## derived corner joins two independently witnessed original flat edges
## sharing their palette/page/order. Metadata contains only disc references.
const C:=preload("res://area_codec.gd")
const O:=preload("res://native_relief_orientation.gd")
const R:=preload("res://native_corner_recipe.gd")
const INDEX:="res://native-corner-recipe-pairs.json"
var ready:=false
var patterns:Dictionary={}
var exact_refs:Dictionary={}
var join_refs:Dictionary={}
var qualified_pairs:Array=[]
var tries:=0
const MAX_COMPONENT:=128
const MAX_TRIES:=8000
static var index:Dictionary={}

static func load_index()->void:
 if not index.is_empty() or not FileAccess.file_exists(INDEX):return
 var data:Variant=JSON.parse_string(FileAccess.get_file_as_string(INDEX))
 if not data is Dictionary or data.get("format","")!="BOF3-NATIVE-CORNER-RECIPE-PAIRS-1":return
 for row:Dictionary in data.get("areas",[]):index[int(row.area)]=row

func enabled(g)->bool:
 load_index()
 var r:Dictionary=index.get(int(g.source.area),{})
 return not r.is_empty() and r.source_sha256==g.source.source_sha256

static func color_distance(a:Color,b:Color)->float:
 return Vector3(a.r-b.r,a.g-b.g,a.b-b.b).length()

func _add(g,row:Dictionary,labels:Array,img:Image,cost:float)->void:
 var sample:Dictionary=g._sample_image(img)
 if sample.is_empty():return
 sample.labels=labels
 row.labels=labels;row.virtual_art=sample;row.strips=sample.edge_strips;row.pixel_sha256=C.sha256(img.get_data());row.internal_seam=cost
 var k:String=g._pattern(labels)
 if not patterns.has(k):patterns[k]=[]
 var ref_key:=Vector2i(int(row.offset),int(row.get("orientation",-1)))
 if row.has("join"):join_refs[R.key(int(row.offset),row.join)]=row
 else:exact_refs[ref_key]=row
 if patterns[k].any(func(v):return v.pixel_sha256==row.pixel_sha256):return
 patterns[k].append(row)

func learn(g)->void:
 if ready:return
 ready=true
 if not enabled(g):return
 var source:Dictionary=g.source
 var atlas:Dictionary=g.arrangement._base_atlas(g,int(source.area))
 g.flat_orientation.learn(g)
 var witnessed:Dictionary=g.flat_orientation.native_witnesses
 for pr in index[int(source.area)].pairs:
  var pair:Array=pr.families.map(func(v):return int(v))
  if pair.size()!=2 or pair.any(func(f):return f<0 or f>=g.materials.size() or g.materials[f].get("isolated_relief",false) or g.contact_family.roles.has(f)):continue
  # A genuine field anchor for each material, not color similarity.
  if pair.any(func(f):return not atlas.patterns.get(g._pattern([f,f,f,f]),[]).any(func(r):return int(r.flat_open)>0)):continue
  qualified_pairs.append(pair)
  var v:Array=[];var h:Array=[]
  for r:Dictionary in atlas.offsets.values():
   if int(r.flat_open)<=0 or r.proof.has(0) or not witnessed.has(int(r.art)) or r.labels.any(func(f):return not pair.has(f)):continue
   if not (int(g.known.get(int(r.tile),0))&1) or g.decoder.has_cycle(int(r.word)):continue
   var origin:Texture2D=g.decoder.swatch(int(r.tile))
   if origin==null or origin.get_image().get_size()!=Vector2i(16,16):continue
   for p:Array in O.PERMS:
    var labels:=O.perm(r.labels,p);var uv:int=g.decoder.floor_orientation(int(r.word),O.PERMS.find(p))
    if uv<0:continue
    var word:int=(int(r.word)&~0x70000)|(uv<<16)
    if not C.Borrow.validate(source,word,true):continue
    var tex:Texture2D=g.decoder.floor_texture_word(word)
    if tex==null or not O.pixels_equal(origin.get_image(),tex.get_image(),p):continue
    var entry={"area":int(source.area),"tile":int(r.tile),"offset":int(r.offset),"word":word,"orientation":uv,"source_sha256":source.source_sha256,"source_ring":witnessed[int(r.art)]}
    _add(g,entry,labels,tex.get_image(),0.0)
    if labels==[pair[0],pair[1],pair[0],pair[1]]:v.append(entry)
    if labels==[pair[0],pair[0],pair[1],pair[1]]:h.append(entry)
  # Reverse the source materials is a separate qualified pair; the
  # current receipt intentionally covers the genuinely absent inward
  # corner of this one observed transition family.
  var valid_pairs:Dictionary={}
  for a:Dictionary in v:
   for b:Dictionary in h:
    var join:Array=[int(b.offset),int(a.orientation),int(b.orientation),0]
    var key:=Vector2i(int(a.offset),int(b.offset))
    if not valid_pairs.has(key):valid_pairs[key]=R.valid_source(source,g.known,g.decoder,int(a.offset),join)
    if not valid_pairs[key]:continue
    var vi:Image=g.decoder.floor_texture_word(int(a.word)).get_image();var hi:Image=g.decoder.floor_texture_word(int(b.word)).get_image()
    var seam:=0.0
    for j in range(1,15):seam+=color_distance(vi.get_pixel(j,j),hi.get_pixel(j,j))/14.0
    if seam>0.09:continue
    for turn in 4:
     var labels:=O.perm([pair[0],pair[1],pair[1],pair[1]],O.PERMS[turn]);var k:String=g._pattern(labels)
     # Never synthesize a shape already present as source-proven art.
     if patterns.get(k,[]).any(func(q):return not q.has("join")) or atlas.patterns.get(k,[]).any(func(q):return int(q.flat_open)>0 and not q.proof.has(0)):continue
     var recipe:=join.duplicate();recipe[3]=turn
     var img:=R.image(source,g.decoder,int(a.offset),recipe)
     if img==null:continue
     var entry={"area":int(source.area),"tile":int(a.tile),"offset":int(a.offset),"word":int(a.word),"join":recipe,"source_sha256":source.source_sha256,"source_ring":{"count":mini(int(a.source_ring.count),int(b.source_ring.count))}}
     _add(g,entry,labels,img,seam)

func for_ref(g,ref:Dictionary)->Dictionary:
 if int(ref.get("area",-1))!=int(g.source.area) or ref.get("source_sha256","")!=g.source.source_sha256 or not enabled(g):return {}
 learn(g)
 if ref.has("join"):return join_refs.get(R.key(int(ref.offset),ref.join),{})
 if ref.has("orientation"):return exact_refs.get(Vector2i(int(ref.offset),int(ref.orientation)),{})
 return {}

func _gap(g,r:Dictionary,other:Dictionary,d:int)->float:
 if other.is_empty() or not other.has_all(["labels","strips"]) or other.labels.size()!=4:return INF
 for k in 2:
  if r.labels[g.EDGE_CORNERS[d][k]]!=other.labels[g.OPPOSITE_CORNERS[d][k]]:return INF
 var cost:=0.0
 for k in 4:cost+=r.strips[d][k].distance_to(other.strips[(d+2)%4][k])/4.0
 return cost

func _solve(g,domains:Dictionary,assigned:Dictionary)->bool:
 tries+=1
 if tries>MAX_TRIES:return false
 if assigned.size()==domains.size():return true
 var chosen:=Vector2i.ZERO;var choices:Array=[];var best:=100000
 for p:Vector2i in domains:
  if assigned.has(p):continue
  var rows:Array=[]
  for r:Dictionary in domains[p]:
   var ok:=true
   for d in 4:
    if assigned.has(p+g.DIRS[d]) and _gap(g,r,assigned[p+g.DIRS[d]],d)>0.12:ok=false;break
   if ok:rows.append(r)
  if rows.is_empty():return false
  if rows.size()<best:chosen=p;choices=rows;best=rows.size()
 choices.sort_custom(func(a,b):return a.cost<b.cost or (is_equal_approx(a.cost,b.cost) and a.pixel_sha256<b.pixel_sha256))
 for r:Dictionary in choices:
  assigned[chosen]=r
  if _solve(g,domains,assigned):return true
  assigned.erase(chosen)
 return false

func resolve(g,desired:Dictionary,missing:Dictionary,local_patch:Dictionary,external:Dictionary,transformed:Dictionary,patch:Dictionary,preview:Dictionary,family:int,blocked:Dictionary)->Dictionary:
 var result:Dictionary={}
 if missing.is_empty() or not enabled(g):return result
 learn(g)
 if patterns.is_empty() or not qualified_pairs.any(func(pr):return pr.has(family)):return result
 var remaining:=missing.duplicate()
 var positions:=remaining.keys();positions.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
 for start:Vector2i in positions:
  if not remaining.has(start):continue
  var component:Dictionary={};var todo:Array=[start]
  while not todo.is_empty():
   var p:Vector2i=todo.pop_back()
   if component.has(p):continue
   component[p]=true;remaining.erase(p)
   for d in 4:
    var q:Vector2i=p+g.DIRS[d]
    if remaining.has(q):todo.append(q)
  if component.size()>MAX_COMPONENT:continue
  var ordered:=component.keys();ordered.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
  var domains:Dictionary={};var failed:=false
  for p:Vector2i in ordered:
   if blocked.has(p) or not g._flat_open_surface(p) or g._target_tile(p)<=0:failed=true;break
   var key:String=g._pattern(desired[p]);var domain:Array=[]
   for r:Dictionary in patterns.get(key,[]):
    if not g._compatible(p,int(r.tile)) or g._recipient_anchor_word(int(r.word))<1:continue
    var cost:float=r.internal_seam;var coverage:=0;var ok:=true
    for d in 4:
     var q:Vector2i=p+g.DIRS[d]
     if not g._interior(q) or not g._flat_open_surface(q) or not g._same_edge(g._target_bytes,g._target_size.x,p,q,d):continue
     if component.has(q):
      for k in g.EDGE_CORNERS[d]:coverage|=1<<k
      continue
     if g._target_tile(q)<=0 and not local_patch.has(q) and not external.has(q):continue
     var other:Dictionary=result[q] if result.has(q) else g.flat_orientation._neighbor(g,q,local_patch,external,transformed,family)
     var gap:=_gap(g,r,other,d)
     if gap>0.12:ok=false;break
     for k in g.EDGE_CORNERS[d]:coverage|=1<<k
     cost+=gap
    if ok and coverage==15:
     var choice:=r.duplicate(false);choice.cost=cost;domain.append(choice)
   if domain.is_empty():failed=true;break
   domains[p]=domain
  if failed:continue
  var assigned:Dictionary={};tries=0
  if not _solve(g,domains,assigned):continue
  for p:Vector2i in assigned:
   var r:Dictionary=assigned[p]
   result[p]=r;patch[p]=int(r.tile);preview[p]=g._recipient_anchor_word(int(r.word));missing.erase(p)
 return result
