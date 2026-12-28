extends RefCounted
## Manual, atomically stamped source phase inset. No trigger, actor or
## source collision is imported; the existing target floor remains open.
const C:=preload("res://area_codec.gd")
const S:=preload("res://pattern_inset_source.gd")
const G:=preload("res://native_ground_palette.gd")
const T:=preload("res://native_tiles.gd")
const P:=preload("res://pool_builder.gd")
const R:=preload("res://sculpt_texture.gd")
static func _tile(r:Dictionary,donor:Dictionary)->int:
 if r.is_empty() or int(r.get("area",-1))!=int(donor.area) or r.get("source_sha256","")!=donor.source_sha256 or r.has("orientation") or r.has("join"):return -1
 return (int(r.offset)-int(donor.tiles))/4

static func apply(doc:Dictionary,target:Dictionary,donor:Dictionary,selected:Vector2i,family:int,index:int=0,erase:bool=false)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open an authored custom AREA200 draft first.")
 var g:=G.new(donor,T.new(donor));var style:Dictionary=g.native_detail.learn(g,family);var insets:Array=style.get("manual_insets",[])
 if index<0 or index>=insets.size():return C.fail("Choose a source-qualified patterned floor inset.")
 var m:Dictionary=insets[index];var refs:=R.rows(doc,"borrowed_tiles");var current:=_tile(refs.get(selected,{}),donor);var anchor:=Vector2i(-1,-1)
 var explicit:bool=m.get("explicit_complete",false);var free:bool=explicit and doc.get("design_override",false) and not erase
 if explicit:
  var found:=S.find(g,m,refs,selected,erase,not erase)
  if not found.is_empty():anchor=found.anchor;m=found.motif
 else:
  for q:Vector2i in m.offsets:
   if current==int(m.offsets[q] if erase else S.base_at(m,q)):anchor=selected-q;break
 if anchor.x<1:
  if free:anchor=selected
  elif explicit and not erase:return C.fail("Inset footprint is on a different floor material. Keep your design to place the complete motif at the selected cell.")
  else:return C.fail("Select a tile in the matching complete patterned floor or inset.")
 var footprint:Dictionary={}
 for q:Vector2i in m.offsets:footprint[anchor+q]=true
 if P._protected(doc,footprint):return C.fail("Inset overlaps an authored object, spawn, interaction or navigation region.")
 for r:Dictionary in doc.get("wall_tiles",[]):
  if footprint.has(Vector2i(r.x,r.y)):return C.fail("Inset overlaps an authored wall edge.")
 var before:=C.materialize(doc,target)
 if not before.ok:return before
 var l:=C.Blank.layout(doc,target);l.bundle=before.bundle
 var level:=999
 var checks:Array=m.offsets.keys() if erase or free else m.offsets.keys()+m.ring.keys()
 for q:Vector2i in checks:
  var p:=anchor+q;var c:=C.cell(l,p.x,p.y)
  if p.x<1 or p.y<1 or p.x>=l.width-1 or p.y>=l.height-1 or not c.ok or c.tile==0 or c.code!=0 or c.corners.min()!=c.corners.max():return C.fail("Inset needs matching open, level patterned floor around the complete inset panel.")
  if level==999:level=c.corners[0]
  if c.corners[0]!=level:return C.fail("The inset needs a single elevation.")
  var wanted:int=m.offsets[q] if erase else S.base_at(m,q)
  if not free and not S.matches(g,m,refs.get(p,{}),wanted):return C.fail("Inset footprint needs a compatible complete phase and one-cell ring; keep your design if the surrounding floor is intentional." if explicit and not erase else "Choose a compatible complete phase and one-cell ring; existing trim/insets are not overwritten.")
 var out:=doc.duplicate(true)
 for q:Vector2i in m.offsets:
  var r:=S.source_ref(g,m,int(S.base_at(m,q) if erase else m.offsets[q]),anchor+q)
  var result:=C.paint_borrowed_tiles(out,target,[anchor+q],donor,int(r.offset),int(r.get("orientation",-1)))
  if not result.ok:return result
  out=result.document
 var final:=C.materialize(out,target)
 if not final.ok:return final
 var n:int=l.width*l.height
 if before.bundle.slice(48,48+4*n)!=final.bundle.slice(48,48+4*n) or before.bundle.slice(l.code,l.code+n)!=final.bundle.slice(l.code,l.code+n) or before.width_table!=final.width_table:return C.fail("Inset cannot preserve the existing terrain geometry and collision.")
 return {"ok":true,"document":C.Blank.canonical(out),"anchor":anchor,"cells":footprint,"inset":m,"erase":erase}


## Reconcile explicit insets when a different source or a raw paint brush
## overwrites only part of one. This operates on the finished atomic edit,
## retaining all the deliberately painted cells.
static func reconcile_paint(before:Dictionary,target:Dictionary,result:Dictionary,smart_area:int=-1,smart_family:int=-1)->Dictionary:
 if not result.get("ok",false) or int(before.get("target_area",-1))!=200 or int(result.get("changed",0))<1:return result
 var old:=R.rows(before,"borrowed_tiles");var new:=R.rows(result.document,"borrowed_tiles")
 var anchors:Dictionary={};var models:Dictionary={}
 for p:Vector2i in old:
  var r:Dictionary=old[p]
  if new.get(p,{})==r or not S.supports_source(int(r.area),str(r.source_sha256)):continue
  var area:int=r.area
  if not models.has(area):
   var donor:=C.read_original(target.media_root,area)
   if not donor.ok or str(donor.source_sha256)!=str(r.source_sha256):continue
   var g:=G.new(donor,T.new(donor));var styles:Array=[]
   for row:Dictionary in S.catalog():
    if int(row.area)==area and str(row.sha)==str(donor.source_sha256):
     styles.append_array(g.native_detail.learn(g,int(row.family)).get("manual_insets",[]))
   models[area]={"donor":donor,"ground":g,"insets":styles}
  var model:Dictionary=models[area];var tile:=_tile(r,model.donor)
  for m:Dictionary in model.insets:
   if m.get("explicit_complete",false):
    var found:=S.find(model.ground,m,old,p)
    if not found.is_empty():anchors[found.anchor]={"donor":model.donor,"ground":model.ground,"motif":found.motif}
    continue
   for k:Vector2i in m.offsets:
    if int(m.offsets[k])!=tile:continue
    var a:=p-k;var whole:=true
    for delta:Vector2i in m.offsets:
     if _tile(old.get(a+delta,{}),model.donor)!=int(m.offsets[delta]):whole=false;break
    if whole:anchors[a]={"donor":model.donor,"ground":model.ground,"motif":m}
 if anchors.is_empty():return result
 var out:Dictionary=result.document;var replaced:=0;var kept:=0
 for a:Vector2i in anchors:
  var row:Dictionary=anchors[a];var m:Dictionary=row.motif
  var preserve:bool=m.get("explicit_complete",false) and int(row.donor.area)==smart_area and int(m.get("family",-2))==smart_family
  if preserve:
   for k:Vector2i in m.ring:
    if not S.matches(row.ground,m,new.get(a+k,{}),S.base_at(m,k)):preserve=false;break
  if preserve:
   for k:Vector2i in m.offsets:
    var q:=a+k
    if new.get(q,{})==old.get(q,{}):continue
    var ref:Dictionary=old[q]
    var restored:=C.paint_borrowed_tiles(out,target,[q],row.donor,int(ref.offset),int(ref.get("orientation",-1)))
    if not restored.ok:return restored
    out=restored.document;kept+=1
   new=R.rows(out,"borrowed_tiles")
   continue
  for k:Vector2i in m.offsets:
   var q:=a+k
   if new.get(q,{})!=old.get(q,{}):continue
   var ref:=S.source_ref(row.ground,m,S.base_at(m,k),q)
   var restored:=C.paint_borrowed_tiles(out,target,[q],row.donor,int(ref.offset),int(ref.get("orientation",-1)))
   if not restored.ok:return restored
   out=restored.document;new=R.rows(out,"borrowed_tiles");replaced+=1
 if replaced==0 and kept==0:return result
 var final:=C.materialize(out,target)
 if not final.ok:return final
 var answer:=result.duplicate(true);answer.document=out;answer.bundle=final.bundle;answer.changed=0 if out==before else maxi(1,int(result.changed)+replaced-kept);answer.warning=str(result.get("warning",""))+" %d partial inset cells restored; %d explicit inset pieces preserved."%[replaced,kept]
 return answer
