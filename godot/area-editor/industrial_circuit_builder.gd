extends RefCounted
## Builds source-witnessed double-line floor routes between raised faces.
## Original collision, events, geometry and wall refs are never copied.
const C:=preload("res://area_codec.gd")
const S:=preload("res://industrial_circuit_source.gd")
const G:=preload("res://native_ground_palette.gd")
const T:=preload("res://native_tiles.gd")
const R:=preload("res://sculpt_texture.gd")
const P:=preload("res://pool_builder.gd")

static func tile(r:Dictionary,donor:Dictionary)->int:
 if r.is_empty() or int(r.get("area",-1))!=int(donor.area) or str(r.get("source_sha256",""))!=S.SHA or r.has("orientation") or r.has("join"):return -1
 return (int(r.offset)-int(donor.tiles))/4

static func _paint(doc:Dictionary,target:Dictionary,donor:Dictionary,anchor:Vector2i,tiles:Dictionary)->Dictionary:
 var batches:Dictionary={}
 for q:Vector2i in tiles:
  var id:int=tiles[q]
  if not batches.has(id):batches[id]=[]
  batches[id].append(anchor+q)
 var out:=doc.duplicate(true)
 for id:int in batches:
  var points:Array[Vector2i]=[];points.assign(batches[id])
  var r:=C.paint_borrowed_tiles(out,target,points,donor,int(donor.tiles)+4*id)
  if not r.ok:return r
  out=r.document
 return {"ok":true,"document":out}

static func apply(doc:Dictionary,target:Dictionary,donor:Dictionary,anchor:Vector2i,style:int,length:int,diagonal:int,mode:int)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open a custom AREA200 draft first.")
 var plan:=S.plan(style,length,diagonal)
 if not plan.ok or mode not in [0,1,2]:return C.fail("Choose a qualified route and dimensions.")
 var g:=G.new(donor,T.new(donor));var learned:=S.learn(g,1)
 if not learned.ok:return learned
 var footprint:Dictionary={};var chosen:Dictionary=plan.base if mode==0 else plan.path
 for q:Vector2i in chosen:footprint[anchor+q]=true
 if P._protected(doc,footprint):return C.fail("Route overlaps an authored object, interaction, spawn or navigation region.")
 for r:Dictionary in doc.get("wall_tiles",[]):
  if footprint.has(Vector2i(r.x,r.y)):return C.fail("Route would overwrite authored retaining art.")
 var before:=C.materialize(doc,target)
 if not before.ok:return before
 var layout:=C.Blank.layout(doc,target);layout.bundle=before.bundle
 var level:=999;var base_art:Array=S.BASE.map(func(t):return int(g.tile_art[t]));var refs:=R.rows(doc,"borrowed_tiles")
 for q:Vector2i in plan.base.keys()+plan.contacts.keys():
  var p:=anchor+q
  if p.x<1 or p.y<1 or p.x>=layout.width-1 or p.y>=layout.height-1:return C.fail("Complete route and terminal faces must fit on the map.")
  var c:=C.cell(layout,p.x,p.y);var id:=tile(refs.get(p,{}),donor)
  if plan.contacts.has(q):
   if mode==2:
    if id in S.ARTS:return C.fail("Choose the complete route; an adjoining line is still present.")
   continue
  if mode==2 and not plan.path.has(q):
   if id in S.ARTS:return C.fail("Select the complete connected route before removing it.")
   continue
  if c.tile==0 or c.code!=0 or c.corners.min()!=c.corners.max():return C.fail("Route and its adjacent floor must be clear and level.")
  if level==999:level=c.corners[0]
  if c.corners[0]!=level:return C.fail("Route and matching floor must share an elevation.")
  if mode==0:
   if int(g.tile_art.get(id,-1)) not in base_art:return C.fail("Align only ordinary dark industrial floor; preserve other materials and markings.")
  else:
   var required:int=plan.path[q] if mode==2 else plan.base[q]
   if id!=required:return C.fail("Select the exact complete route to remove." if mode==2 else "Align the matching phase first.")
 if mode!=2:
  for q:Vector2i in plan.contacts:
   var p:=anchor+q;var c:=C.cell(layout,p.x,p.y)
   if c.tile==0 or c.code not in [0,16,33] or c.corners!=[level+24,level+24,level+24,level+24]:return C.fail("Both line ends must abut raised 24-unit terminal faces. Prepare the machinery or walls first.")
 var tiles:Dictionary={}
 for q:Vector2i in chosen:tiles[q]=plan.path[q] if mode==1 else plan.base[q]
 var r:=_paint(doc,target,donor,anchor,tiles)
 if not r.ok:return r
 var final:=C.materialize(r.document,target)
 if not final.ok:return final
 var n:int=layout.width*layout.height
 if before.bundle.slice(48,48+4*n)!=final.bundle.slice(48,48+4*n) or before.bundle.slice(layout.code,layout.code+n)!=final.bundle.slice(layout.code,layout.code+n) or before.width_table!=final.width_table or r.document.get("wall_tiles",[])!=doc.get("wall_tiles",[]):return C.fail("Route cannot preserve terrain, wall references and collision.")
 return {"ok":true,"document":C.Blank.canonical(r.document),"cells":footprint,"path":plan.path,"contacts":plan.contacts,"learned":learned}

## Recognize only a complete unrotated native line, not a partial suffix.
static func _matches(refs:Dictionary,donor:Dictionary,anchor:Vector2i,plan:Dictionary)->bool:
 for q:Vector2i in plan.path:
  if tile(refs.get(anchor+q,{}),donor)!=int(plan.path[q]):return false
 for q:Vector2i in plan.ring.keys()+plan.contacts.keys():
  if tile(refs.get(anchor+q,{}),donor) in S.ARTS:return false
 return true

static func reconcile_paint(before:Dictionary,target:Dictionary,result:Dictionary)->Dictionary:
 if not result.get("ok",false) or int(before.get("target_area",-1))!=200 or int(result.get("changed",0))<1:return result
 var old:=R.rows(before,"borrowed_tiles");var new:=R.rows(result.document,"borrowed_tiles");var origins:Dictionary={}
 for p:Vector2i in old:
  var r:Dictionary=old[p]
  if int(r.area)==157 and str(r.source_sha256)==S.SHA and new.get(p,{})!=r:origins[p]=true
 if origins.is_empty():return result
 var donor:=C.read_original(target.media_root,157)
 if not donor.ok or donor.source_sha256!=S.SHA:return result
 var affected:Dictionary={}
 for p:Vector2i in origins:
  if tile(old[p],donor) in S.ARTS:affected[p]=true
 if affected.is_empty():return result
 var out:Dictionary=result.document;var changed:=0;var seen:Dictionary={}
 for anchor:Vector2i in old:
  var start:=tile(old[anchor],donor)
  if start not in [584,526]:continue
  if tile(old.get(anchor-(Vector2i.DOWN if start==526 else Vector2i.RIGHT),{}),donor) in S.ARTS:continue
  for style in ([1] if start==526 else [0,2]):
   for length in range(2,17,2):
    for d in (range(3,10,2) if style==2 else [5]):
     var plan:=S.plan(style,length,d);var hit:=false
     for q:Vector2i in plan.path:
      if affected.has(anchor+q):hit=true;break
     if not hit or not _matches(old,donor,anchor,plan):continue
     var restore:Dictionary={}
     for q:Vector2i in plan.path:
      var p:=anchor+q
      if not seen.has(p) and new.get(p,{})==old.get(p,{}):restore[q]=plan.base[q];seen[p]=true
     if restore.is_empty():continue
     var r:=_paint(out,target,donor,anchor,restore)
     if not r.ok:return r
     out=r.document;changed+=restore.size()
 if changed==0:return result
 var final:=C.materialize(out,target)
 if not final.ok:return final
 var answer:=result.duplicate(true);answer.document=out;answer.bundle=final.bundle;answer.changed=int(result.changed)+changed;answer.warning=str(result.get("warning",""))+" %d severed line cells restored to their native floor."%changed
 return answer
