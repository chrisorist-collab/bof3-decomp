extends RefCounted
## Reference-only green floor inlays.  No native scene or collision import.
const C:=preload("res://area_codec.gd")
const S:=preload("res://industrial_green_line_source.gd")
const G:=preload("res://native_ground_palette.gd")
const T:=preload("res://native_tiles.gd")
const R:=preload("res://sculpt_texture.gd")
const P:=preload("res://pool_builder.gd")
const Paint:=preload("res://industrial_circuit_builder.gd")

## Preserve exact authored descriptor aliases and UV orientation where
## possible. This is still the ordinary borrowed-floor paint operation.
static func _paint_refs(doc:Dictionary,target:Dictionary,donor:Dictionary,refs:Dictionary)->Dictionary:
 var batches:Dictionary={}
 for p:Vector2i in refs:
  var r:Dictionary=refs[p];var key:=Vector2i(int(r.offset),int(r.get("orientation",-1)))
  if not batches.has(key):batches[key]=[]
  batches[key].append(p)
 var out:=doc.duplicate(true)
 for key:Vector2i in batches:
  var points:Array[Vector2i]=[];points.assign(batches[key])
  var r:=C.paint_borrowed_tiles(out,target,points,donor,key.x,key.y)
  if not r.ok:return r
  out=r.document
 return {"ok":true,"document":out}

static func apply(doc:Dictionary,target:Dictionary,donor:Dictionary,anchor:Vector2i,style:int,length:int,depth:int,tee:int,mode:int,turn:int=0)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open a custom AREA200 draft first.")
 if mode not in [0,1,2]:return C.fail("Choose alignment, placement, or erasure.")
 var g:=G.new(donor,T.new(donor));var learned:=S.learn(g,0)
 if not learned.ok:return learned
 if mode!=2 and S.turn_model(g,turn).is_empty():return C.fail("Source floor rotation is unavailable or not pixel exact.")
 var refs:=R.rows(doc,"borrowed_tiles")
 var plan:=S.component(refs,donor,anchor) if mode==2 else S.plan(style,length,depth,tee,turn)
 if plan.is_empty() or not plan.get("ok",false):return C.fail("Select any piece of a complete connected green industrial route to erase." if mode==2 else str(plan.get("error","Invalid route.")))
 var free:bool=doc.get("design_override",false) and mode!=2
 var footprint:Dictionary={};var chosen:Dictionary=plan.base if mode==0 else plan.path
 for q:Vector2i in chosen:footprint[anchor+q]=true
 if P._protected(doc,footprint) and not free and mode!=2:return C.fail("Route overlaps an authored spawn, object, interaction or navigation region.")
 var before:=C.materialize(doc,target)
 if not before.ok:return before
 var layout:=C.Blank.layout(doc,target);layout.bundle=before.bundle
 var level:=999
 for q:Vector2i in plan.base:
  var p:=anchor+q;var on_path:bool=plan.path.has(q)
  if p.x<1 or p.y<1 or p.x>=layout.width-1 or p.y>=layout.height-1:
   if on_path or mode==0:return C.fail("Route footprint must fit inside the editable map.")
   if not free and mode!=2:return C.fail("Route footprint has no surrounding floor; keep the design if intended.")
   continue
  var c:=C.cell(layout,p.x,p.y)
  if mode==2 and not on_path:continue
  if (on_path or mode==0) and not c.tile:return C.fail("Paint the underlying terrain before placing linework.")
  if mode==2:continue
  if level==999 and on_path:level=c.corners[0]
  if not free and (not c.tile or c.code!=0 or c.corners.min()!=c.corners.max() or (level!=999 and c.corners[0]!=level)):return C.fail("The route footprint needs clear level matching floor; keep the design if intended.")
  if not free:
   if mode==0 and S.role(g,refs.get(p,{})) not in S.BASE:return C.fail("Align only ordinary native floor. Existing artwork in the footprint can be kept or overwritten by choice.")
   if mode==1 and not S.matches_ref(g,plan,refs.get(p,{}),int(plan.base[q])) and (not on_path or not S.matches_ref(g,plan,refs.get(p,{}),int(plan.path[q]))):return C.fail("The route footprint has a different native floor phase; align first, or keep your design.")
 if mode==1 and not free:
  for q:Vector2i in plan.contacts:
   var p:=anchor+q
   if p.x<0 or p.y<0 or p.x>=layout.width or p.y>=layout.height:return C.fail("Route footprint extends beyond the map.")
   var c:=C.cell(layout,p.x,p.y)
   if S.role(g,refs.get(p,{}),true)>=0:return C.fail("Route footprint contacts existing linework. Keep the design if the join is intentional.")
   if c.tile and c.code==0 and c.corners==[level,level,level,level]:return C.fail("A line end meets open floor rather than a native wall or edge. Keep your design to leave the line uncapped.")
 var tiles:Dictionary={}
 for q:Vector2i in chosen:tiles[q]=plan.path[q] if mode==1 else plan.base[q]
 var r:Dictionary
 if mode==2 or turn!=0:
  var restored_refs:Dictionary={}
  for q:Vector2i in tiles:restored_refs[anchor+q]=S.source_ref(g,plan,int(tiles[q]),anchor+q)
  r=_paint_refs(doc,target,donor,restored_refs)
 else:r=Paint._paint(doc,target,donor,anchor,tiles)
 if not r.ok:return r
 var final:=C.materialize(r.document,target)
 if not final.ok:return final
 var n:int=layout.width*layout.height
 var lift_before:int=before.bundle.decode_u16(0x2a)*4;var lift_after:int=final.bundle.decode_u16(0x2a)*4
 if before.bundle.slice(lift_before,lift_before+n)!=final.bundle.slice(lift_after,lift_after+n):return C.fail("Route cannot preserve secondary floor elevations.")
 if before.bundle.slice(48,48+4*n)!=final.bundle.slice(48,48+4*n) or before.bundle.slice(layout.code,layout.code+n)!=final.bundle.slice(layout.code,layout.code+n) or before.width_table!=final.width_table or r.document.get("wall_tiles",[])!=doc.get("wall_tiles",[]):return C.fail("Route cannot preserve terrain, wall references and collision.")
 return {"ok":true,"document":C.Blank.canonical(r.document),"cells":footprint,"path":plan.path,"contacts":plan.contacts,"learned":learned}

static func reconcile_paint(before:Dictionary,target:Dictionary,result:Dictionary,smart_area:int=-1,smart_family:int=-1)->Dictionary:
 if not result.get("ok",false) or int(before.get("target_area",-1))!=200 or int(result.get("changed",0))<1:return result
 var old:=R.rows(before,"borrowed_tiles");var now:=R.rows(result.document,"borrowed_tiles");var dirty:Dictionary={}
 for p:Vector2i in old:
  var r:Dictionary=old[p]
  if S.supports(int(r.area),str(r.source_sha256)) and now.get(p,{})!=r:dirty[p]=true
 if dirty.is_empty():return result
 var donor:=C.read_original(target.media_root,119)
 if not donor.ok or donor.source_sha256!=S.SHA:return result
 var decoder_context=S.context(donor)
 if not dirty.keys().any(func(p):return S.role(decoder_context,old[p],true)>=0):return result
 var g:=G.new(donor,T.new(donor));if not S.learn(g,0).ok:return result
 var out:Dictionary=result.document;var seen:Dictionary={};var changed:=0;var kept:=0
 for p:Vector2i in dirty:
  if seen.has(p) or S.role(g,old[p],true)<0:continue
  var route:=S.component(old,donor,p)
  if route.is_empty():continue
  var preserve:=smart_area==119 and smart_family==0
  if preserve:
   for q:Vector2i in route.ring:
    if not S.matches_ref(g,route,now.get(p+q,{}),int(route.ring[q])):preserve=false;break
  var restore:Dictionary={}
  for q:Vector2i in route.path:
   var cell:=p+q;seen[cell]=true
   if preserve and old.get(cell,{})!=now.get(cell,{}):restore[cell]=old[cell];kept+=1
   elif not preserve and old.get(cell,{})==now.get(cell,{}):restore[cell]=S.source_ref(g,route,int(route.base[q]),cell);changed+=1
  if restore.is_empty():continue
  var r:=_paint_refs(out,target,donor,restore)
  if not r.ok:return r
  out=r.document
 if changed==0 and kept==0:return result
 var final:=C.materialize(out,target)
 if not final.ok:return final
 var answer:=result.duplicate(true);answer.document=out;answer.bundle=final.bundle;answer.changed=0 if out==before else maxi(1,int(result.changed)+changed-kept)
 answer.warning=str(result.get("warning",""))+" %d line cells restored; %d preserved."%[changed,kept]
 return answer
