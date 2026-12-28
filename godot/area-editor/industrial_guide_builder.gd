extends RefCounted
## Decorative floor strip with explicit phase preparation and removal.
## No source collision, events, actors or generated art are transferred.
const C:=preload("res://area_codec.gd")
const S:=preload("res://industrial_guide_source.gd")
const G:=preload("res://native_ground_palette.gd")
const T:=preload("res://native_tiles.gd")
const R:=preload("res://sculpt_texture.gd")
const P:=preload("res://pool_builder.gd")

static func _tile(r:Dictionary,donor:Dictionary)->int:
 if r.is_empty() or int(r.get("area",-1))!=int(donor.area) or r.get("source_sha256","")!=donor.source_sha256 or r.has("orientation") or r.has("join"):return -1
 return (int(r.offset)-int(donor.tiles))/4

static func plan(anchor:Vector2i,style:int,amount:int)->Dictionary:
 var seq:=S.sequence(style,amount);var guide:Dictionary={};var base:Dictionary={};var ring:Dictionary={}
 for y in range(-1,2):
  for x in range(-1,seq.size()+1):
   var q:=Vector2i(x,y);var p:=anchor+q
   var tile:=S.base_at(q,3 if style==0 else 0)
   base[p]=tile
   if y==0 and x>=0 and x<seq.size():guide[p]=seq[x]
   else:ring[p]=tile
 return {"guide":guide,"base":base,"ring":ring}

static func apply(doc:Dictionary,target:Dictionary,donor:Dictionary,anchor:Vector2i,style:int,amount:int,mode:int)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open an authored custom AREA200 draft first.")
 if mode not in [0,1,2] or S.sequence(style,amount).is_empty():return C.fail("Choose a source-qualified guide style and spacing.")
 var g:=G.new(donor,T.new(donor));var learned:=S.learn(g,1)
 if not learned.ok:return learned
 var layout:=plan(anchor,style,amount);var refs:=R.rows(doc,"borrowed_tiles")
 var footprint:Dictionary=layout.base if mode==0 else layout.guide
 if P._protected(doc,footprint):return C.fail("Guide overlaps an authored object, spawn, interaction or navigation region.")
 for r:Dictionary in doc.get("wall_tiles",[]):
  if footprint.has(Vector2i(r.x,r.y)):return C.fail("Guide overlaps an authored wall.")
 var before:=C.materialize(doc,target)
 if not before.ok:return before
 var l:=C.Blank.layout(doc,target);l.bundle=before.bundle
 var level:=999;var base_art:Array=S.BASE.map(func(t):return int(g.tile_art[t]))
 for p:Vector2i in layout.base:
  if p.x<1 or p.y<1 or p.x>=l.width-1 or p.y>=l.height-1:return C.fail("Complete guide and one-cell floor ring must fit.")
  var c:=C.cell(l,p.x,p.y)
  if c.tile==0 or c.code!=0 or c.corners.min()!=c.corners.max():return C.fail("Prepare one level, clear industrial floor before adding markings.")
  if level==999:level=c.corners[0]
  if c.corners[0]!=level:return C.fail("The guide strip and ring must share one elevation.")
  var tile:=_tile(refs.get(p,{}),donor)
  if mode==0:
   if int(g.tile_art.get(tile,-1)) not in base_art:return C.fail("Align only ordinary native dark industrial floor; other materials or markings are protected.")
  else:
   var expected:int=layout.guide[p] if mode==2 and layout.guide.has(p) else layout.base[p]
   if tile!=expected:return C.fail("Select the exact complete guide and length to remove, or align the matching floor first." if mode==2 else "Use Align existing floor first, or select a matching unobstructed native phase.")
 var out:=doc.duplicate(true);var tiles:Dictionary=layout.guide if mode==1 else layout.base;var batches:Dictionary={}
 for p:Vector2i in footprint:
  var tile:int=tiles[p]
  if not batches.has(tile):batches[tile]=[]
  batches[tile].append(p)
 for tile:int in batches:
  var points:Array[Vector2i]=[];points.assign(batches[tile]);var result:=C.paint_borrowed_tiles(out,target,points,donor,int(donor.tiles)+4*tile)
  if not result.ok:return result
  out=result.document
 var final:=C.materialize(out,target)
 if not final.ok:return final
 var n:int=l.width*l.height
 if before.bundle.slice(48,48+4*n)!=final.bundle.slice(48,48+4*n) or before.bundle.slice(l.code,l.code+n)!=final.bundle.slice(l.code,l.code+n) or before.width_table!=final.width_table:return C.fail("Guide cannot preserve existing terrain geometry and collision.")
 return {"ok":true,"document":C.Blank.canonical(out),"cells":footprint,"guide":layout.guide,"mode":mode,"learned":learned}

## If an ordinary tile brush cuts a complete explicit guide, clear the
## unchanged remainder to its proven local base phase as part of that edit.
static func reconcile_paint(before:Dictionary,target:Dictionary,result:Dictionary)->Dictionary:
 if not result.get("ok",false) or int(before.get("target_area",-1))!=200 or int(result.get("changed",0))<1:return result
 var old:=R.rows(before,"borrowed_tiles");var new:=R.rows(result.document,"borrowed_tiles");var origins:Dictionary={}
 for p:Vector2i in old:
  var r:Dictionary=old[p]
  if int(r.area)!=157 or str(r.source_sha256)!=S.SHA or new.get(p,{})==r:continue
  origins[p]=true
 if origins.is_empty():return result
 var donor:=C.read_original(target.media_root,157)
 if not donor.ok or donor.source_sha256!=S.SHA:return result
 var candidates:Dictionary={}
 for p:Vector2i in origins:
  var tile:=_tile(old[p],donor)
  if tile not in S.DOWN+S.UP:continue
  for style in 2:
   for amount in range(1,5 if style==0 else 3):
    var row:=S.sequence(style,amount)
    for i in row.size():
     if row[i]!=tile:continue
     var a:=p-Vector2i(i,0);var layout:=plan(a,style,amount);var valid:=true
     for q:Vector2i in layout.base:
      if _tile(old.get(q,{}),donor)!=int(layout.guide.get(q,layout.base[q])):valid=false;break
     if valid:candidates[a]=layout
 if candidates.is_empty():return result
 var out:Dictionary=result.document;var changed:=0
 for a in candidates:
  var layout:Dictionary=candidates[a]
  for q:Vector2i in layout.guide:
   if new.get(q,{})!=old.get(q,{}):continue
   var restored:=C.paint_borrowed_tiles(out,target,[q],donor,int(donor.tiles)+4*int(layout.base[q]))
   if not restored.ok:return restored
   out=restored.document;changed+=1
 if changed==0:return result
 var final:=C.materialize(out,target)
 if not final.ok:return final
 var answer:=result.duplicate(true);answer.document=out;answer.bundle=final.bundle;answer.changed=int(result.changed)+changed;answer.warning=str(result.get("warning",""))+" %d partial guide tiles restored to their base floor."%changed
 return answer
