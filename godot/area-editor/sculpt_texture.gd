extends RefCounted
## Reversible automatic source art for the ordinary sculpt tools. The
## saved override contains only material references; ownership is retained
## in the editor sidecar, never in the runtime AREA schema.
const C:=preload("res://area_codec.gd")
const G:=preload("res://native_ground_palette.gd")
const T:=preload("res://native_tiles.gd")
const Motif:=preload("res://native_ground_motif.gd")
const Inset:=preload("res://pattern_inset_source.gd")
const Guide:=preload("res://industrial_guide_source.gd")
const Circuit:=preload("res://industrial_circuit_source.gd")
const Green:=preload("res://industrial_green_line_source.gd")
const Shade:=preload("res://object_autotile_shade.gd")
var models:Dictionary={}
var media_key:=""
var ownership:Dictionary={}
var snapshots:Dictionary={}
var current_hash:=""

static func rows(doc:Dictionary,field:String)->Dictionary:
 var result:Dictionary={}
 for r:Dictionary in doc.get(field,[]):result[Vector2i(r.x,r.y)]=r
 return result

static func identity(cells:Dictionary,refs:Dictionary,p:Vector2i)->Dictionary:
 if not cells.has(p):return {}
 return {"tile":int(cells[p].tile),"ref":refs.get(p,{}).duplicate(true)}

static func install_identity(cells:Dictionary,refs:Dictionary,p:Vector2i,id:Dictionary)->void:
 cells[p].tile=int(id.tile)
 if id.ref.is_empty():refs.erase(p)
 else:refs[p]=id.ref.duplicate(true)

func clear()->void:
 ownership.clear();snapshots.clear();current_hash=""

func _valid(doc:Dictionary,saved:Dictionary)->Dictionary:
 var cells:=rows(doc,"blank_cells");var refs:=rows(doc,"borrowed_tiles");var result:Dictionary={}
 for p:Vector2i in saved:
  var r:Dictionary=saved[p]
  if r.has_all(["base","applied"]) and r.base is Dictionary and r.applied is Dictionary and r.base.has_all(["tile","ref"]) and r.base.ref is Dictionary and identity(cells,refs,p)==r.applied:result[p]=r.duplicate(true)
 return result

func sync(doc:Dictionary)->void:
 var h:=Shade.digest_doc(doc)
 if h==current_hash:return
 if snapshots.has(h):ownership=snapshots[h].duplicate(true)
 else:ownership=_valid(doc,ownership)
 remember(doc,ownership)

func remember(doc:Dictionary,state:Dictionary)->void:
 current_hash=Shade.digest_doc(doc);ownership=state.duplicate(true)
 if snapshots.size()>=128 and not snapshots.has(current_hash):snapshots.erase(snapshots.keys()[0])
 snapshots[current_hash]=ownership.duplicate(true)

func export_rows()->Array:
 var result:Array=[]
 for p:Vector2i in ownership:
  var r:Dictionary=ownership[p]
  result.append({"x":p.x,"y":p.y,"base":r.base,"applied":r.applied})
 return result

static func _normalize_identity(value:Variant,p:Vector2i)->Dictionary:
 if not value is Dictionary or not value.has_all(["tile","ref"]) or not C.integer(value.tile,1,65535) or not value.ref is Dictionary:return {}
 var ref:Dictionary=value.ref.duplicate(true)
 if not ref.is_empty():
  if not ref.has_all(["x","y","area","offset","source_sha256"]) or not C.integer(ref.x,p.x,p.x) or not C.integer(ref.y,p.y,p.y) or not C.integer(ref.area,0,199) or not C.integer(ref.offset,0,C.MAX_MAP_BYTES-4) or not ref.source_sha256 is String or ref.source_sha256.length()!=64:return {}
  for k in ["x","y","area","offset"]:ref[k]=int(ref[k])
  if ref.has("join"):
   if not C.CornerRecipe.valid_shape(ref.join):return {}
   ref.join=ref.join.map(func(v):return int(v))
  if ref.has("orientation"):
   if not C.integer(ref.orientation,0,7):return {}
   ref.orientation=int(ref.orientation)
 return {"tile":int(value.tile),"ref":ref}

func restore(doc:Dictionary,saved:Array)->void:
 clear()
 var state:Dictionary={}
 for r in saved:
  if not r is Dictionary or not r.has_all(["x","y","base","applied"]) or not C.integer(r.x,1,254) or not C.integer(r.y,1,254):continue
  var p:=Vector2i(r.x,r.y)
  var base:=_normalize_identity(r.base,p);var applied:=_normalize_identity(r.applied,p)
  if not base.is_empty() and not applied.is_empty():state[p]={"base":base,"applied":applied}
 remember(doc,_valid(doc,state))

func _model(target:Dictionary,area:int)->G:
 var key:String=target.media_root+":"+target.source_sha256
 if media_key!=key:models.clear();media_key=key
 if not models.has(area):
  var source:Dictionary=target if area==int(target.area) else C.read_original(target.media_root,area)
  if not source.ok:return null
  if models.size()>=8:models.clear()
  models[area]=G.new(source,T.new(source))
 return models[area]

func _pure(target:Dictionary,id:Dictionary)->Dictionary:
 if id.is_empty():return {}
 var ref:Dictionary=id.ref
 if ref.has("join"):return {}
 var area:=int(ref.get("area",target.area))
 var g:=_model(target,area)
 if g==null:return {}
 if not ref.is_empty() and ref.source_sha256!=g.source.source_sha256:return {}
 var tile:=int(id.tile) if ref.is_empty() else int((int(ref.offset)-int(g.source.tiles))/4)
 if Inset.supports_source(int(g.source.area),str(g.source.source_sha256)):
  var role:=Inset.explicit_role(g,ref)
  if not role.is_empty():return {"ground":g,"tile":int(role.tile),"family":int(role.family),"key":"%s:%d"%[g.source.source_sha256,int(role.family)]}
 if Green.supports(int(g.source.area),str(g.source.source_sha256)) and not ref.is_empty():
  var role:=Green.role(g,ref)
  if role>=0:return {"ground":g,"tile":role,"family":0,"key":"%s:0"%Green.SHA}
 if ref.has("orientation"):return {}
 # Guide caps may be labeled as another material or mixed by the
 # generic palette classifier; their exact source context qualifies them.
 if int(g.source.area)==157 and str(g.source.source_sha256)==Guide.SHA and tile in Guide.DOWN+Guide.UP+Circuit.ARTS:
  return {"ground":g,"tile":tile,"family":1,"key":"%s:1"%g.source.source_sha256}
 var manual_family:=Inset.manual_family(g,tile)
 if manual_family>=0:return {"ground":g,"tile":tile,"family":manual_family,"key":"%s:%d"%[g.source.source_sha256,manual_family]}
 var labels:=g._material_labels(tile)
 if labels.size()!=4 or labels[0]<0 or not labels.all(func(v):return v==labels[0]):return {}
 var word:int=g.source.bundle.decode_u32(int(g.source.tiles)+4*tile)
 if g.decoder.has_cycle(word):return {}
 return {"ground":g,"tile":tile,"family":int(labels[0]),"key":"%s:%d"%[g.source.source_sha256,int(labels[0])]}

func _detail_style(context:Dictionary)->Dictionary:
 if context.is_empty():return {}
 var g:G=context.ground
 if int(g.source.area)==157 and str(g.source.source_sha256)==Guide.SHA:
  if int(context.tile) in Guide.DOWN+Guide.UP:
   return {"source_sha256":Guide.SHA,"family":1,"base":Guide.BASE[0],"primary":int(g.tile_art[Guide.BASE[0]]),"details":[],"manual_insets":Guide.motifs(),"industrial_guide":true}
  if int(context.tile) in Circuit.ARTS:
   return {"source_sha256":Circuit.SHA,"family":1,"base":Guide.BASE[0],"primary":int(g.tile_art[Guide.BASE[0]]),"details":[],"manual_insets":Circuit.motifs(),"industrial_guide":true,"industrial_circuit":true}
 if Green.supports(int(g.source.area),str(g.source.source_sha256)) and int(context.tile) in Green.ARTS and Green.learn(g,0).ok:
  return {"source_sha256":Green.SHA,"family":0,"base":Green.BASE[0],"primary":int(g.tile_art[Green.BASE[0]]),"details":[],"manual_insets":[],"industrial_guide":true,"industrial_green_line":true}
 var style:Dictionary=g.native_detail.learn(g,int(context.family))
 if style.is_empty():return {}
 if style.details.any(func(row):return int(row.art)==int(g.tile_art.get(int(context.tile),-1))):return style
 for m:Dictionary in style.get("manual_insets",[]):
  if m.offsets.values().has(int(context.tile)):return style
 return {}

func _authored_identity(cells:Dictionary,refs:Dictionary,prior:Dictionary,p:Vector2i)->Dictionary:
 var id:=identity(cells,refs,p)
 if prior.has(p) and id==prior[p].applied:return prior[p].base
 return id

func _detail_ring(target:Dictionary,layout:Dictionary,bytes:PackedByteArray,p:Vector2i,style:Dictionary,cells:Dictionary,refs:Dictionary,prior:Dictionary)->bool:
 var w:int=layout.width;var i:=p.y*w+p.x;var z:int=bytes.decode_s8(48+4*i)
 for dy in range(-1,2):
  for dx in range(-1,2):
   var q:=p+Vector2i(dx,dy)
   if not cells.has(q):return false
   var j:=q.y*w+q.x
   if bytes[layout.code+j]!=0:return false
   for k in 4:
    if bytes.decode_s8(48+4*j+k)!=z:return false
   if dx==0 and dy==0:continue
   var ctx:=_pure(target,_authored_identity(cells,refs,prior,q))
   if ctx.is_empty() or ctx.ground.source.source_sha256!=style.source_sha256 or int(ctx.ground.tile_art.get(int(ctx.tile),-1))!=int(style.primary):return false
 return true

func _plain_detail(id:Dictionary,context:Dictionary,style:Dictionary,whole:Dictionary={},p:Vector2i=Vector2i.ZERO)->Dictionary:
 var result:=id.duplicate(true);var tile:int=style.base
 if style.get("industrial_guide",false):
  if whole.is_empty():return id
  tile=Inset.base_at(whole.motif,p-Vector2i(whole.anchor))
  if style.get("industrial_green_line",false) and not result.ref.is_empty():
   result.ref=Green.source_ref(context.ground,whole.motif,tile,p)
   return result
  if result.ref.is_empty():result.tile=tile
  else:result.ref.offset=int(context.ground.source.tiles)+4*tile
  return result
 for m:Dictionary in style.get("manual_insets",[]):
  if m.get("explicit_complete",false) and m.offsets.values().has(int(context.tile)):
   if whole.is_empty():return id
   var v:Dictionary=whole.motif
   result.ref=Inset.source_ref(context.ground,v,Inset.base_at(v,p-Vector2i(whole.anchor)),p)
   return result
  for k:Vector2i in m.offsets:
   if int(m.offsets[k])==int(context.tile):tile=Inset.base_at(m,k);break
 if result.ref.is_empty():result.tile=tile
 else:result.ref.offset=int(context.ground.source.tiles)+4*tile
 return result

func _motif_for(target:Dictionary,p:Vector2i,style:Dictionary,cells:Dictionary,refs:Dictionary,prior:Dictionary)->Dictionary:
 if style.get("industrial_green_line",false):
  var context:=_pure(target,_authored_identity(cells,refs,prior,p))
  if context.is_empty():return {}
  var authored_refs:=refs.duplicate()
  for point:Vector2i in prior:
   if identity(cells,refs,point)==prior[point].applied:authored_refs[point]=prior[point].base.ref
  var route:=Green.component(authored_refs,context.ground.source,p)
  if route.is_empty():return {}
  return {"anchor":p,"motif":route,"style":style}
 var motifs:Array=style.get("motifs",[])+style.get("manual_insets",[])
 if motifs.is_empty():return {}
 var context:=_pure(target,_authored_identity(cells,refs,prior,p))
 if context.is_empty():return {}
 var g:G=context.ground
 for motif:Dictionary in motifs:
  if motif.get("explicit_complete",false):
   var authored_refs:=refs.duplicate()
   for point:Vector2i in prior:
    if identity(cells,refs,point)==prior[point].applied:authored_refs[point]=prior[point].base.ref
   var found:=Inset.find(g,motif,authored_refs,p)
   if not found.is_empty():found.style=style;return found
   continue
  for k:Vector2i in motif.offsets:
   if int(motif.offsets[k])!=int(context.tile):continue
   var anchor:=p-k
   # A copied whole motif is still genuine source art.
   var valid:=true
   for delta:Vector2i in motif.offsets:
    var q:=anchor+delta
    var id:=_authored_identity(cells,refs,prior,q)
    var ref:Dictionary=id.get("ref",{})
    if not Motif.supports_source(int(ref.get("area",target.area)),str(ref.get("source_sha256",target.source_sha256))) and not Inset.supports_source(int(ref.get("area",target.area)),str(ref.get("source_sha256",target.source_sha256))):valid=false;break
    var ctx:=_pure(target,id)
    if ctx.is_empty() or ctx.ground.source.source_sha256!=style.source_sha256 or int(ctx.tile)!=int(motif.offsets[delta]):valid=false;break
   if valid and style.get("industrial_guide",false):
    for delta:Vector2i in motif.ring:
     var q:=anchor+delta;var ctx:=_pure(target,_authored_identity(cells,refs,prior,q))
     if ctx.is_empty() or ctx.ground.source.source_sha256!=style.source_sha256 or int(ctx.tile)!=Inset.base_at(motif,delta):valid=false;break
   if valid and style.get("industrial_circuit",false):
    for delta:Vector2i in motif.contacts:
     var ctx:=_pure(target,_authored_identity(cells,refs,prior,anchor+delta))
     if not ctx.is_empty() and ctx.ground.source.source_sha256==style.source_sha256 and int(ctx.tile) in Circuit.ARTS:valid=false;break
   if valid:return {"anchor":anchor,"motif":motif,"style":style}
 return {}

func _motif_ring(target:Dictionary,layout:Dictionary,bytes:PackedByteArray,whole:Dictionary,cells:Dictionary,refs:Dictionary,prior:Dictionary,actual:bool)->bool:
 var anchor:Vector2i=whole.anchor;var m:Dictionary=whole.motif;var style:Dictionary=whole.style
 var w:int=layout.width;var z:=bytes.decode_s8(48+4*(anchor.y*w+anchor.x))
 for delta:Vector2i in m.offsets.keys()+m.ring.keys():
  var q:=anchor+delta
  if not cells.has(q):return false
  var j:=q.y*w+q.x
  if bytes[layout.code+j]!=0:return false
  for k in 4:
   if bytes.decode_s8(48+4*j+k)!=z:return false
  var id:=identity(cells,refs,q) if actual else _authored_identity(cells,refs,prior,q)
  var wanted:int=m.offsets.get(delta,Inset.base_at(m,delta) if m.has("base_tiles") else style.base)
  if style.get("industrial_green_line",false) or m.get("explicit_complete",false):
   var ref:Dictionary=id.get("ref",{})
   if ref.is_empty():return false
   var g:=_model(target,int(ref.get("area",-1)))
   if g==null or not Inset.matches(g,m,ref,wanted):return false
  else:
   var ctx:=_pure(target,id)
   if ctx.is_empty() or ctx.ground.source.source_sha256!=style.source_sha256 or int(ctx.tile)!=wanted:return false
 if style.get("industrial_circuit",false):
  for delta:Vector2i in m.contacts:
   var q:=anchor+delta
   if not cells.has(q):return false
   var j:=q.y*w+q.x
   if bytes[layout.code+j] not in [0,16,33]:return false
   for k in 4:
    if bytes.decode_s8(48+4*j+k)!=z+24:return false
 return true

func _detail_ring_motif(target:Dictionary,layout:Dictionary,bytes:PackedByteArray,p:Vector2i,style:Dictionary,cells:Dictionary,refs:Dictionary,prior:Dictionary,actual:bool=false)->bool:
 var whole:=_motif_for(target,p,style,cells,refs,prior)
 if not whole.is_empty():return _motif_ring(target,layout,bytes,whole,cells,refs,prior,actual)
 return _detail_ring(target,layout,bytes,p,style,cells,refs,{} if actual else prior)

func _expand_motif_checks(target:Dictionary,touched:Dictionary,candidates:Dictionary,cells:Dictionary,refs:Dictionary,prior:Dictionary)->void:
 # Deduplicate the local two-cell search ring before decoding donor art.
 var nearby:Dictionary={}
 for p:Vector2i in touched:
  for dy in range(-2,3):
   for dx in range(-2,3):
    var q:=p+Vector2i(dx,dy)
    if cells.has(q):nearby[q]=true
 for q:Vector2i in nearby:
  var id:=_authored_identity(cells,refs,prior,q)
  var ref:Dictionary=id.get("ref",{})
  if not Motif.supports_source(int(ref.get("area",target.area)),str(ref.get("source_sha256",target.source_sha256))) and not Inset.supports_source(int(ref.get("area",target.area)),str(ref.get("source_sha256",target.source_sha256))):continue
  var ctx:=_pure(target,id)
  var style:=_detail_style(ctx)
  if style.is_empty() or (not style.get("industrial_green_line",false) and style.get("motifs",[]).is_empty() and style.get("manual_insets",[]).is_empty()):continue
  var whole:=_motif_for(target,q,style,cells,refs,prior)
  if whole.is_empty():continue
  var affected:=false
  for k:Vector2i in whole.motif.offsets.keys()+whole.motif.ring.keys()+whole.motif.get("contacts",{}).keys():
   if touched.has(whole.anchor+k):affected=true;break
  if affected:
   for k:Vector2i in whole.motif.offsets:candidates[whole.anchor+k]=true


func apply(before:Dictionary,sculpt:Dictionary,target:Dictionary,allow_approximate:bool=false)->Dictionary:
 if not sculpt.get("ok",false) or int(before.get("target_area",-1))!=200 or sculpt.changed==0:return sculpt
 sync(before)
 var old:=C.materialize(before,target)
 if not old.ok:return sculpt
 var doc:Dictionary=sculpt.document.duplicate(true)
 var after:=C.materialize(doc,target)
 if not after.ok:return sculpt
 var layout:=C.Blank.layout(doc,target);var w:int=layout.width;var h:int=layout.height
 var cells:=rows(doc,"blank_cells");var refs:=rows(doc,"borrowed_tiles")
 var candidates:Dictionary={};var changed_cells:Dictionary={}
 var state:=_valid(before,ownership);var prior:=state.duplicate(true)
 for p:Vector2i in cells:
  var i:=p.y*w+p.x
  if old.bundle.slice(48+4*i,52+4*i)==after.bundle.slice(48+4*i,52+4*i) and old.bundle[layout.code+i]==after.bundle[layout.code+i]:continue
  changed_cells[p]=true;candidates[p]=true
  for d:Vector2i in G.DIRS:
   var q:=p+d
   if cells.has(q):candidates[q]=true
 # An isolated detail also depends on its diagonal neighbors. Only add
 # those additional cells if they actually carry a qualified detail.
 for p:Vector2i in changed_cells:
  for delta in [Vector2i(-1,-1),Vector2i(1,-1),Vector2i(-1,1),Vector2i(1,1)]:
   var q:Vector2i=p+delta
   if candidates.has(q) or not cells.has(q):continue
   if not _detail_style(_pure(target,_authored_identity(cells,refs,prior,q))).is_empty():candidates[q]=true
 _expand_motif_checks(target,changed_cells,candidates,cells,refs,prior)
 # Restore previously generated art before selecting a new profile. Never
 # restore an explicitly repainted cell or overwrite native traversal.
 var protected:Dictionary={}
 for r:Dictionary in doc.get("source_walk_cells",[]):protected[Vector2i(r.x,r.y)]=true
 for r:Dictionary in doc.get("new_exits",[]):protected[Vector2i(r.x,r.y)]=true
 var spawn:Dictionary=doc.get("spawn",{})
 if spawn.has_all(["x","y"]):protected[Vector2i(spawn.x,spawn.y)]=true
 var groups:Dictionary={};var bases:Dictionary={};var restored:=0;var detail_removed:=0
 for p:Vector2i in candidates:
  if protected.has(p):continue
  var i:=p.y*w+p.x;var code:int=after.bundle[layout.code+i]
  if code not in [0,16]:continue
  var id:=identity(cells,refs,p)
  if state.has(p):
   var r:Dictionary=state[p]
   if id==r.applied:
    var base:Dictionary=r.base
    # Verify media and source descriptor before returning to authored art.
    if not _pure(target,base).is_empty():
     install_identity(cells,refs,p,base);id=base;restored+=1
   state.erase(p)
  var context:=_pure(target,id)
  if context.is_empty():continue
  var authored:=id
  var detail:=_detail_style(context)
  if not detail.is_empty():
   var detail_prior:=prior
   if detail.get("industrial_guide",false) or detail.get("manual_insets",[]).any(func(m):return m.get("explicit_complete",false)):detail_prior=prior.duplicate();detail_prior.merge(state,true)
   if not _detail_ring_motif(target,layout,after.bundle,p,detail,cells,refs,detail_prior):
    var whole:=_motif_for(target,p,detail,cells,refs,detail_prior) if detail.get("industrial_guide",false) or detail.get("manual_insets",[]).any(func(m):return m.get("explicit_complete",false)) else {}
    var plain:=_plain_detail(id,context,detail,whole,p)
    if plain!=id:
     install_identity(cells,refs,p,plain);id=plain
     state[p]={"base":authored,"applied":plain}
     detail_removed+=1
     if detail.get("industrial_guide",false):context=_pure(target,plain)
  var z:Array[int]=[]
  for k in 4:z.append(after.bundle.decode_s8(48+4*i+k))
  if z.max()==z.min() and not allow_approximate:continue
  if not groups.has(context.key):groups[context.key]={"ground":context.ground,"family":context.family,"points":{}}
  groups[context.key].points[p]=true;bases[p]=authored
 if restored>0 or detail_removed>0:
  doc.blank_cells=cells.values();doc.borrowed_tiles=refs.values();C.normalize_schema(doc)
  var restored_compile:=C.materialize(doc,target)
  if not restored_compile.ok:return sculpt
  after=restored_compile
 var exact:=0;var approx:=0;var rotated:=0;var virtual:=0;var unsupported:=0;var detail_checks:=candidates.duplicate()
 for group:Dictionary in groups.values():
  var g:G=group.ground
  var plan:=g.plan_relief(target,doc,after.bundle,group.points,int(group.family),allow_approximate,true,true)
  if not plan.ok:continue
  unsupported+=plan.missing.size()
  # Only use actual source swatches with a static texture; the plan is
  # restricted to changed or immediately adjacent pure source materials.
  for p:Vector2i in plan.patch.keys():
   var tile:int=plan.patch[p]
   if g.decoder.has_cycle(g.source.bundle.decode_u32(int(g.source.tiles)+4*tile)):
    plan.patch.erase(p);continue
  if plan.patch.is_empty():continue
  var result:=g.commit(target,doc,plan)
  if not result.ok:continue
  doc=result.document
  var now_cells:=rows(doc,"blank_cells");var now_refs:=rows(doc,"borrowed_tiles")
  for p:Vector2i in plan.patch:
   for dy in range(-1,2):
    for dx in range(-1,2):detail_checks[p+Vector2i(dx,dy)]=true
   state[p]={"base":bases[p],"applied":identity(now_cells,now_refs,p)}
   if plan.approximate.has(p):approx+=1
   elif plan.get("transformed_refs",{}).has(p):virtual+=1
   elif plan.get("rotated_exact",{}).has(p):rotated+=1
   else:exact+=1
  after=C.materialize(doc,target)
  if not after.ok:return sculpt
 # A coherent cliff rim can change adjacent flat art even where corner
 # heights did not change. Check the final actual source-art ring as well,
 # without letting the derived base hide a new transition.
 var final_cells:=rows(doc,"blank_cells");var final_refs:=rows(doc,"borrowed_tiles");var removed_after:=0
 _expand_motif_checks(target,detail_checks.duplicate(),detail_checks,final_cells,final_refs,state)
 for p:Vector2i in detail_checks:
  if protected.has(p) or not final_cells.has(p):continue
  var id:=identity(final_cells,final_refs,p);var context:=_pure(target,id);var style:=_detail_style(context)
  if style.is_empty() or _detail_ring_motif(target,layout,after.bundle,p,style,final_cells,final_refs,state,true):continue
  var whole:=_motif_for(target,p,style,final_cells,final_refs,state) if style.get("industrial_guide",false) or style.get("manual_insets",[]).any(func(m):return m.get("explicit_complete",false)) else {}
  var plain:=_plain_detail(id,context,style,whole,p)
  if plain==id:continue
  install_identity(final_cells,final_refs,p,plain)
  state[p]={"base":state[p].base if state.has(p) else id,"applied":plain}
  removed_after+=1
 if removed_after>0:
  doc.blank_cells=final_cells.values();doc.borrowed_tiles=final_refs.values();C.normalize_schema(doc)
  after=C.materialize(doc,target)
  if not after.ok:return sculpt
  detail_removed+=removed_after
 # The art pass must leave the sculpt result's actual heights, collision
 # and width tables unchanged. Otherwise keep the ordinary sculpt result.
 var raw:=C.materialize(sculpt.document,target);var n:=w*h
 if not raw.ok or after.width_table!=raw.width_table or after.bundle.slice(48,48+4*n)!=raw.bundle.slice(48,48+4*n) or after.bundle.slice(layout.code,layout.code+n)!=raw.bundle.slice(layout.code,layout.code+n):return sculpt
 sculpt.document=C.canonical(doc);sculpt.bundle=after.bundle
 sculpt.relief_exact=exact;sculpt.relief_approximate=approx;sculpt.relief_rotated=rotated;sculpt.relief_virtual=virtual;sculpt.relief_restored=restored;sculpt.relief_missing=unsupported;sculpt.relief_detail_removed=detail_removed
 remember(sculpt.document,state)
 return sculpt
