extends RefCounted
## Dense material variants are not sparse accents. Learn a distribution from
## real flat source cells by exact four-side interior/boundary context.
## No copied layout, source-only descriptors; never splice image pixels.
const C:=preload("res://area_codec.gd")
const Detail:=preload("res://native_ground_detail.gd")
const SOURCE:="res://native-surface-composition-catalog.json"
static var catalog:Dictionary={}
var learned:Dictionary={}

func _gap(a:Dictionary,b:Dictionary,d:int)->float:
 var gap:=0.0
 for i in 4:gap+=a.strips[d][i].distance_to(b.strips[(d+2)%4][i])/4.0
 return gap

func learn(g,family:int)->Dictionary:
 if learned.has(family):return learned[family]
 var result:=_learn(g,family);learned[family]=result
 return result

func _learn(g,family:int)->Dictionary:
 if catalog.is_empty():
  var value:Variant=JSON.parse_string(FileAccess.get_file_as_string(SOURCE))
  if value is Dictionary:catalog=value
 var receipt:Dictionary={}
 for entry:Dictionary in catalog.get("areas",[]):
  if int(entry.area)==int(g.source.area) and entry.sha==g.source.source_sha256 and int(entry.family)==family:receipt=entry;break
 if receipt.is_empty() or not g.arrangement.enabled(g):return {}
 if g.native_detail.learn(g,family).has("phase_tiles"):return {}
 var s:Dictionary=g.source;var atlas:Dictionary=g.arrangement._base_atlas(g,int(s.area));var pure:=[family,family,family,family]
 var cells:Dictionary={};var rows:Dictionary={};var counts:Dictionary={};var masks:Dictionary={}
 for y in range(1,int(s.height)-1):
  for x in range(1,int(s.width)-1):
   var c:=C.cell(s,x,y)
   if c.code!=0 or c.corners.min()!=c.corners.max():continue
   var r:Dictionary=atlas.get("offsets",{}).get(int(s.tiles)+4*int(c.tile),{})
   if r.is_empty():continue
   cells[Vector2i(x,y)]={"row":r,"z":c.corners[0]}
 for p:Vector2i in cells:
  var cell:Dictionary=cells[p];var r:Dictionary=cell.row;var tile:int=r.tile
  if r.labels!=pure or g.decoder.has_cycle(int(r.word)) or not (int(g.known.get(tile,0))&1):continue
  var mask:=0;var valid:=true
  for d in 4:
   var q:Vector2i=p+g.DIRS[d];var n:Dictionary=cells.get(q,{})
   if n.is_empty() or n.z!=cell.z:valid=false;break
   if n.row.labels==pure:mask|=1<<d
  if not valid:continue
  rows[tile]=r
  counts[tile]=int(counts.get(tile,0))+1
  if not masks.has(mask):masks[mask]={}
  masks[mask][tile]=int(masks[mask].get(tile,0))+1
 if rows.size()<2 or not masks.has(15):return {}
 # All mutually eligible same-material neighbors must stay under the same
 # large-seam limit even when a later paint operation changes their variant.
 var max_gap:=0.0
 for a:Dictionary in rows.values():
  for b:Dictionary in rows.values():
   for d in 4:max_gap=maxf(max_gap,_gap(a,b,d))
 if max_gap>0.12:return {}
 return {"rows":rows,"masks":masks,"counts":counts,"max_pair_gap":max_gap}

func _entry(g,p:Vector2i,local:Dictionary,external:Dictionary,transformed:Dictionary)->Dictionary:
 if external.has(p):return external[p]
 if transformed.has(p):
  var r:Dictionary=transformed[p]
  return {"labels":r.labels,"strips":r.virtual_art.edge_strips}
 if local.has(p):return g.arrangement.local(g,int(local[p]))
 if g._existing_transformed.has(p):
  var r:Dictionary=g.flat_orientation.for_ref(g,g._existing_transformed[p])
  return {} if r.is_empty() else {"labels":r.labels,"strips":r.virtual_art.edge_strips}
 if g._existing_external.has(p):return g.arrangement.for_ref(g,g._existing_external[p])
 return g.arrangement.local(g,g._existing_tile(p))

func apply(g,_core:Dictionary,desired:Dictionary,patch:Dictionary,local:Dictionary,preview:Dictionary,external:Dictionary,transformed:Dictionary,missing:Dictionary,arrangement_refs:Dictionary,family:int)->Dictionary:
 var style:=learn(g,family);var result:Dictionary={}
 if style.is_empty():return result
 var pure:=[family,family,family,family]
 var keys:=desired.keys();keys.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
 for p:Vector2i in keys:
  if desired.get(p,[])!=pure or not g._flat_open_surface(p) or missing.has(p) or external.has(p) or transformed.has(p):continue
  var base:=_entry(g,p,local,external,transformed)
  if base.is_empty() or base.labels!=pure:continue
  var neighbors:Dictionary={};var mask:=0;var valid:=true
  for d in 4:
   var q:Vector2i=p+g.DIRS[d]
   if not g._flat_open_surface(q) or missing.has(q) or not g._same_edge(g._target_bytes,g._target_size.x,p,q,d):valid=false;break
   var n:=_entry(g,q,local,external,transformed)
   if n.is_empty() or not n.has("strips"):valid=false;break
   neighbors[d]=n
   if n.labels==pure:mask|=1<<d
  if not valid or not style.masks.has(mask):continue
  var counts:Dictionary=style.masks[mask];var choices:Array=[];var total:=0
  var tiles:=counts.keys();tiles.sort()
  for tile:int in tiles:
   var candidate:Dictionary=style.rows[tile]
   if not g._compatible(p,tile) or not g._paint_context_allowed(p,g.arts[g.tile_art[tile]]) or g._recipient_anchor(tile)<1:continue
   var fits:=true
   for d:int in neighbors:
    var n:Dictionary=neighbors[d]
    if n.labels==pure and n.has("tile") and style.rows.has(int(n.tile)):continue
    if _gap(candidate,n,d)>0.12:fits=false;break
   if not fits:continue
   choices.append(tile);total+=int(counts[tile])
  if total==0:continue
  var salt:int=int(g.source.area)*997+family*127+4051
  var ticket:=int(Detail._random(p,salt)*total);var picked:int=choices.back()
  for tile:int in choices:
   if ticket<int(counts[tile]):picked=tile;break
   ticket-=int(counts[tile])
  var current:int=g._existing_tile(p)
  if picked==current and not g._existing_transformed.has(p) and not g._existing_external.has(p):
   local[p]=picked;patch.erase(p);preview.erase(p);arrangement_refs.erase(p);continue
  if picked==int(base.get("tile",-1)):continue
  patch[p]=picked;local[p]=picked;preview[p]=g._recipient_anchor(picked);arrangement_refs.erase(p)
  result[p]={"tile":picked,"mask":mask}
 return result
