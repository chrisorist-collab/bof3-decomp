extends RefCounted
## Speckled native dirt-side fringe, not a new terrain material or geometric
## expansion. Witnesses come from the original source's actual flat contacts.
## The sparse authored-intent sidecar retains the requested dirt semantics.
const C:=preload("res://area_codec.gd")
const Detail:=preload("res://native_ground_detail.gd")
const SOURCE:="res://native-soil-fringe-catalog.json"
static var catalog:Dictionary={}
var learned:Dictionary={}
var checked:=false

func _load(g)->Dictionary:
 if checked:return learned
 checked=true
 if catalog.is_empty():
  var json:Variant=JSON.parse_string(FileAccess.get_file_as_string(SOURCE))
  if json is Dictionary:catalog=json
 for receipt:Dictionary in catalog.get("areas",[]):
  if int(receipt.area)!=int(g.source.area) or receipt.sha!=g.source.source_sha256:continue
  var grass:=int(receipt.grass);var dirt:=int(receipt.dirt);var accent:=int(receipt.accent)
  var atlas:Dictionary=g.arrangement.atlas(g,int(g.source.area))
  var by_direction:Dictionary={};var observed:=0;var ordinary:=0;var contacts:Array=[]
  for y in range(1,int(g.source.height)-1):
   for x in range(1,int(g.source.width)-1):
    var p:=Vector2i(x,y);var c:=C.cell(g.source,x,y)
    if c.code!=0 or c.corners.min()!=c.corners.max():continue
    var r:Dictionary=atlas.offsets.get(int(g.source.tiles)+4*int(c.tile),{})
    if r.is_empty() or not r.mixed or not r.labels.all(func(f):return f in [grass,dirt]):continue
    for d in 4:
     if not g.EDGE_CORNERS[d].all(func(k):return r.labels[k]==dirt):continue
     var q:Vector2i=p+g.DIRS[d];var n:=C.cell(g.source,q.x,q.y)
     if n.code!=0 or n.corners!=c.corners:continue
     var other:Dictionary=atlas.offsets.get(int(g.source.tiles)+4*int(n.tile),{})
     if other.is_empty() or other.mixed or other.labels.size()!=4:continue
     if other.labels==[dirt,dirt,dirt,dirt]:ordinary+=1;continue
     if other.labels!=[accent,accent,accent,accent] or int(other.flat_open)<1:continue
     if g.decoder.has_cycle(int(other.word)) or not (int(g.known.get(int(other.tile),0))&1):continue
     var gap:=_gap(r,other,d)
     if gap>0.12:continue
     observed+=1
     if not by_direction.has(d):by_direction[d]={}
     by_direction[d][int(other.tile)]=other
     contacts.append({"x":x,"y":y,"edge":int(r.tile),"dir":d,"accent":int(other.tile),"gap":gap})
  if observed<2 or ordinary<1:continue
  learned={"grass":grass,"dirt":dirt,"accent":accent,"directions":by_direction,"density":float(observed)/float(ordinary+observed),"witnesses":contacts,"ordinary":ordinary}
 return learned

func _gap(a:Dictionary,b:Dictionary,d:int)->float:
 var gap:=0.0
 for i in 4:gap+=a.strips[d][i].distance_to(b.strips[(d+2)%4][i])/4.0
 return gap

func _entry(g,p:Vector2i,local:Dictionary,external:Dictionary,transforms:Dictionary)->Dictionary:
 if transforms.has(p):
  var r:Dictionary=transforms[p]
  return {"labels":r.labels,"strips":r.virtual_art.edge_strips}
 if external.has(p):return {}
 if local.has(p):return g.arrangement.local(g,int(local[p]))
 if g._existing_transformed.has(p):
  var r:Dictionary=g.flat_orientation.for_ref(g,g._existing_transformed[p])
  return {} if r.is_empty() else {"labels":r.labels,"strips":r.virtual_art.edge_strips}
 if g._existing_external.has(p):return {}
 return g.arrangement.local(g,g._existing_tile(p))

func apply(g,core:Dictionary,desired:Dictionary,patch:Dictionary,local:Dictionary,external:Dictionary,transforms:Dictionary,preview:Dictionary,missing:Dictionary,arrangement_refs:Dictionary,family:int)->Dictionary:
 var result:Dictionary={}
 var style:=_load(g)
 if style.is_empty():return result
 var dirt:int=style.dirt;var grass:int=style.grass
 if not g.organic_edge.qualified(g,[grass,dirt,grass,dirt]):return result
 var pure:=[dirt,dirt,dirt,dirt]
 var keys:=desired.keys()
 keys.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
 for p:Vector2i in keys:
  if desired[p]!=pure or not g._flat_open_surface(p) or g._target_tile(p)<=0 or missing.has(p) or external.has(p) or transforms.has(p):continue
  # Only the dirt painter adds accents; when adjacent terrain is edited,
  # retain a prior authored fringe solely while its real edge still fits.
  var existing_intent:Array=g.ground_intent.labels_for(g,p)
  var former:int=g._existing_tile(p)
  var former_row:Dictionary=g.arrangement.local(g,former)
  var had_accent:bool=existing_intent==pure and not former_row.is_empty() and former_row.labels==[style.accent,style.accent,style.accent,style.accent]
  if family!=dirt and not had_accent:continue
  if not core.has(p) and not had_accent:continue
  var base:=_entry(g,p,local,external,transforms)
  if base.is_empty() or base.labels!=pure:continue
  var salt:int=int(g.source.area)*997+dirt*127+313
  if Detail._random(p,salt)>=float(style.density):continue
  var neighbors:Dictionary={};var choices:Dictionary={};var base_edge:=INF;var base_sum:=0.0
  var valid:=true
  for side in 4:
   var q:Vector2i=p+g.DIRS[side]
   if not g._flat_open_surface(q) or g._target_tile(q)<=0 or missing.has(q) or not g._same_edge(g._target_bytes,g._target_size.x,p,q,side):valid=false;break
   var n:=_entry(g,q,local,external,transforms)
   if n.is_empty():valid=false;break
   neighbors[side]=n
   var gap:=_gap(base,n,side);base_sum+=gap
   var edge_dir:=(side+2)%4
   if n.labels.has(grass) and n.labels.all(func(f):return f in [grass,dirt]) and g.EDGE_CORNERS[edge_dir].all(func(k):return n.labels[k]==dirt) and style.directions.has(edge_dir):
    base_edge=minf(base_edge,gap)
    for tile:int in style.directions[edge_dir]:choices[tile]=style.directions[edge_dir][tile]
  if not valid or choices.is_empty():continue
  var best:Dictionary={};var best_cost:=INF
  for tile:int in choices:
   var candidate:Dictionary=choices[tile]
   if not g._compatible(p,tile) or not g._paint_context_allowed(p,candidate):continue
   var anchor:int=g._recipient_anchor(tile)
   if anchor<1:continue
   var sum:=0.0;var contact:=INF;var acceptable:=true
   for side:int in neighbors:
    var n:Dictionary=neighbors[side];var gap:=_gap(candidate,n,side)
    if gap>0.12:acceptable=false;break
    sum+=gap
    var edge_dir:=(side+2)%4
    if n.labels.has(grass) and n.labels.all(func(f):return f in [grass,dirt]) and g.EDGE_CORNERS[edge_dir].all(func(k):return n.labels[k]==dirt) and style.directions.get(edge_dir,{}).has(tile):contact=minf(contact,gap)
   if not acceptable or contact==INF or contact>base_edge+0.006 or sum>base_sum+0.055:continue
   var cost:=sum+0.5*contact
   if cost<best_cost:best_cost=cost;best=candidate
  if best.is_empty():continue
  var tile:int=best.tile
  # Retain the artist's exact source reference when the deterministic
  # detail still fits. Do not create redundant undo/history entries.
  if had_accent and former==tile:
   patch.erase(p);preview.erase(p);local[p]=tile;arrangement_refs.erase(p);continue
  patch[p]=tile;local[p]=tile;preview[p]=g._recipient_anchor(tile);arrangement_refs.erase(p)
  result[p]={"tile":tile,"base":int(base.get("tile",-1)),"contact":base_edge,"candidate":best_cost}
 return result
