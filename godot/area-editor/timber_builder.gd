extends RefCounted
## Native timber lining and raised deck: independent dimensions, actual
## signed terrain geometry, source cap/face/floor pairs, no copied layouts.
const C:=preload("res://area_codec.gd")
const S:=preload("res://timber_source.gd")
const F:=preload("res://cliff_builder.gd")
const P:=preload("res://room_builder.gd")
static func footprint(anchor:Vector2i,shape:Dictionary)->Dictionary:
 var mode:=int(shape.mode);var length:=int(shape.length);var width:=int(shape.width);var side:=int(shape.side)
 if mode not in [0,1] or length<2 or length>40 or width<2 or width>20 or side not in [1,2]:return C.fail("Choose 2-40 length, 2-20 platform width and a native south/east-facing wall.")
 var cells:Dictionary={};var fronts:Dictionary={};var backs:Dictionary={};var foot:Dictionary={};var decks:Dictionary={}
 if mode==0:
  var along:=Vector2i.RIGHT if side==1 else Vector2i.DOWN;var inward:=Vector2i.UP if side==1 else Vector2i.LEFT
  for i in length:
   var q:=anchor+along*i
   foot[q]=i;fronts[q+inward]=i;backs[q+inward*2]=i
   for p in [q,q+inward,q+inward*2]:cells[p]=true
 else:
  for y in length:
   for x in width:
    var p:=anchor+Vector2i(x,y);decks[p]=true;cells[p]=true
 return {"ok":true,"cells":cells,"fronts":fronts,"backs":backs,"foot":foot,"deck":decks}
static func _pick_deck(rows:Array,index:int,donor:Dictionary)->Dictionary:
 # Preserve native cap/face combinations and rank repeatedly observed art.
 var variants:Dictionary={}
 for r in rows:
  var key:=str([S._word(donor,r.cap),S._word(donor,r.south),S._word(donor,r.east)])
  if not variants.has(key):variants[key]={"row":r,"count":0}
  variants[key].count+=1
 var ranked:Array=variants.values()
 ranked.sort_custom(func(a,b):return int(a.row.pure)>int(b.row.pure) if a.row.pure!=b.row.pure else (a.count>b.count if a.count!=b.count else a.row.cap<b.row.cap))
 # Alternate only comparably frequent exact role variants, rather than
 # inventing new UV phases or repeating original world arrangement.
 var n:=1
 if ranked.size()>1 and ranked[1].row.pure==ranked[0].row.pure and ranked[1].count>=ranked[0].count*0.65:n=2
 return ranked[posmod(index,n)].row
static func _patch_height(z:int,solid:bool)->Dictionary:return {"corners":[z,z,z,z],"solid":int(solid),"restore":false}
static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,family:int,anchor:Vector2i,shape:Dictionary)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open an authored custom AREA200 draft first.")
 var style:=S.learn(donor,family)
 if not style.ok:return style
 var plan:=footprint(anchor,shape)
 if not plan.ok:return plan
 if P._protected(doc,plan.cells):return C.fail("Timber gallery intersects a protected spawn, object, exit or interaction.")
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var old:=C.Blank.layout(doc,source);old.bundle=before.bundle
 for p:Vector2i in plan.cells:
  if p.x<1 or p.y<1 or p.x>=old.width-1 or p.y>=old.height-1:return C.fail("Gallery or deck exceeds the interior canvas.")
 var is_deck:=int(shape.mode)==1;var side:=int(shape.side);var height:=int(shape.get("height",style.height)) if is_deck else int(style.height)
 if is_deck and not style.decks.has(height):return C.fail("Choose an observed deck height with complete edge and corner art.")
 var start:=C.cell(old,anchor.x,anchor.y);var base:int=start.corners[0];var top:=base+height
 if top>127 or base< -128:return C.fail("Native signed timber height overflow.")
 var parts:Dictionary={};var patch:Dictionary={};var batches:Dictionary={};var foot_count:=0
 if not is_deck:
  var seq:Dictionary=style.panels[side]
  for p:Vector2i in plan.foot:
   var c:=C.cell(old,p.x,p.y)
   if not c.tile or c.code!=0 or c.corners!=[base,base,base,base]:return C.fail("Line a straight strip of existing open level cavern floor.")
   var row:Dictionary=seq.parts[posmod(plan.foot[p],seq.parts.size())]
   if row.foot>=0:
    parts[p]={"cap":row.foot,"south":-1,"east":-1};patch[p]=_patch_height(base,false);foot_count+=1
  for p:Vector2i in plan.fronts:
   var c:=C.cell(old,p.x,p.y)
   if not c.tile or c.code!=16 or c.corners.min()<base or c.corners.max()>top or c.corners.min()!=base:return C.fail("Choose the foot of an existing solid cavern bank immediately behind the selected floor.")
   parts[p]=seq.parts[posmod(plan.fronts[p],seq.parts.size())];patch[p]=_patch_height(top,true)
  for p:Vector2i in plan.backs:
   var c:=C.cell(old,p.x,p.y)
   if not c.tile or c.code!=16 or c.corners.min()<base or c.corners.max()!=top:return C.fail("Timber lining requires the source-height solid rock backing.")
   parts[p]={"cap":style.black,"south":-1,"east":-1};patch[p]=_patch_height(top,true)
 else:
  var roles:Dictionary=style.decks[height]
  for p:Vector2i in plan.deck:
   var c:=C.cell(old,p.x,p.y)
   if c.corners!=[base,base,base,base] or (c.tile and c.code!=0):return C.fail("Build a platform on level open terrain or an empty level canvas.")
   var role:=0
   for axis in [1,2]:
    var q:=p+(Vector2i.DOWN if axis==1 else Vector2i.RIGHT)
    if plan.deck.has(q):continue
    var n:=C.cell(old,q.x,q.y)
    var edge:Array=[n.corners[0],n.corners[1] if axis==1 else n.corners[2]]
    if edge==[base,base]:role|=axis
    elif edge!=[top,top]:return C.fail("Deck edge meets an unobserved height profile; prepare a matching landing or lower level.")
   parts[p]=_pick_deck(roles[role],p.x+p.y,donor);patch[p]=_patch_height(top,false)
 for p:Vector2i in patch:
  var ref:int=parts[p].cap
  if not batches.has(ref):batches[ref]=[]
  batches[ref].append(p)
 var out:=doc.duplicate(true)
 for ref in batches:
  var points:Array[Vector2i]=[];points.assign(batches[ref])
  var painted:=C.paint_borrowed_tiles(out,source,points,donor,int(ref))
  if not painted.ok:return painted
  out=painted.document
 var shaped:=C.Blank.set_cell_relief_patch(out,source,patch,true)
 if not shaped.ok:return shaped
 out=shaped.document
 var partial:=C.materialize(out,source)
 if not partial.ok:return partial
 var layout:=C.Blank.layout(out,source);layout.bundle=partial.bundle
 var dims:=C.Blank.dimensions(out,source);var touched:Dictionary={}
 for at:Vector2i in patch:
  for p in [at,at+Vector2i.UP,at+Vector2i.LEFT]:
   if p.x>=1 and p.y>=1 and p.x<dims.x-1 and p.y<dims.y-1:touched[p]=true
 var refs:Dictionary={}
 for row in out.get("wall_tiles",[]):refs[Vector3i(row.x,row.y,row.side)]=row
 var faces:=0;var terminations:=0
 for p:Vector2i in touched:
  if not C.cell(layout,p.x,p.y).tile:continue
  for axis in [1,2]:
   if not C.Records.edge(partial.bundle,dims.x,dims.y,p.x,p.y,axis==2):continue
   var delta:=F.profile(partial.bundle,dims.x,dims.y,p,axis)
   if not patch.has(p):
    if delta!=F.profile(before.bundle,dims.x,dims.y,p,axis):return C.fail("Timber gallery conflicts with an adjacent raised terrain face.")
    continue
   var offset:=-1
   var pair:Dictionary=parts[p];var field:="east" if axis==2 else "south"
   if is_deck or (plan.fronts.has(p) and axis==side):
    if delta!=Vector2i(height,height) or int(pair.get(field,-1))<0:return C.fail("Missing observed native timber front/deck edge profile: "+str(delta))
    offset=pair[field]
   else:
    # Existing foot is only retinted, not raised; its existing native wall
    # should stay intact. At solid bank terminations use a measured side
    # profile from the source, with dark backup only when native.
    var key:=Vector3i(p.x,p.y,axis)
    if plan.foot.has(p) and refs.has(key) and delta==F.profile(before.bundle,dims.x,dims.y,p,axis):continue
    offset=S.edge_ref(style,axis,delta,plan.fronts.has(p))
    if offset<0:offset=S.edge_ref(style,axis,delta,not plan.fronts.has(p))
    if offset<0:return C.fail("Unobserved native timber termination at %s: %s."%[p,delta])
    terminations+=1
   refs[Vector3i(p.x,p.y,axis)]={"x":p.x,"y":p.y,"side":axis,"area":donor.area,"offset":offset,"source_sha256":donor.source_sha256};faces+=1
 if not refs.is_empty():out.wall_tiles=refs.values()
 var final:=C.materialize(out,source)
 if not final.ok:return final
 if final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams:return C.fail("Timber gallery introduced missing wall art or unsafe terrain seams.")
 return {"ok":true,"document":C.Blank.canonical(out),"plan":plan,"style":style,"parts":parts,"height":height,"base":base,"top":top,"panels":plan.fronts.size(),"foot_trim":foot_count,"deck":plan.deck.size(),"faces":faces,"terminations":terminations}
