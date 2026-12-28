extends RefCounted
## Derived native terrain decoration. The user edits an unshaded base map;
## the active placements/real wall edges determine a reversible art layer.
## No synthetic lighting or copied map coordinates. Save materializes the
## exact source refs and a small editor-only sidecar preserves base refs.
const C:=preload("res://area_codec.gd")
const G:=preload("res://native_ground_palette.gd")
const T:=preload("res://native_tiles.gd")
const TS:=preload("res://tree_shade.gd")
const WS:=preload("res://contact_shade.gd")
const MS:=preload("res://mixed_contact_shade.gd")
const BS:=preload("res://blend_contact_shade.gd")
var mixed:=MS.new()
var blend_shade:=BS.new()
const BT:=preload("res://blend_tree_shade.gd")
var blend_tree:=BT.new()
var models:Dictionary={}
var native_wall_cache:Dictionary={}
var styles:Dictionary={}
var media_key:=""
var last_hash:=""
var last:Dictionary={}

func _ground_ref(target:Dictionary,layout:Dictionary,refs:Dictionary,p:Vector2i)->Dictionary:
 if p.x<1 or p.y<1 or p.x>=int(layout.width)-1 or p.y>=int(layout.height)-1:return {}
 var r:Dictionary=refs.get(p,{})
 if r.has("orientation") or r.has("join") or r.has("blend"):return {}
 var area:int=int(r.get("area",target.area))
 if not models.has(area):
  var src:Dictionary=target if area==int(target.area) else C.read_original(target.media_root,area)
  if not src.ok:return {}
  # Cache source material models, not target layouts; bounded for long sessions.
  if models.size()>=18:models.clear();styles.clear()
  models[area]=G.new(src,T.new(src))
 var g:G=models[area]
 if not r.is_empty() and r.source_sha256!=g.source.source_sha256:return {}
 var tile:int=int((int(r.offset)-int(g.source.tiles))/4) if not r.is_empty() else int(C.cell(layout,p.x,p.y).tile)
 return {"ground":g,"tile":tile,"area":area}

func _ground(target:Dictionary,layout:Dictionary,refs:Dictionary,p:Vector2i)->Dictionary:
 var context:=_ground_ref(target,layout,refs,p)
 if context.is_empty():return {}
 var g:G=context.ground;var tile:int=context.tile;var area:int=context.area
 var labs:=g._material_labels(tile)
 if labs.size()!=4 or labs[0]<0 or not labs.all(func(v):return v==labs[0]):return {}
 return {"key":"%d:%d"%[area,labs[0]],"ground":g,"family":labs[0]}

func _style(group:Dictionary,kind:String)->Dictionary:
 var key:String=kind+":"+group.key
 if not styles.has(key):
  styles[key]=TS.learn(group.ground.source,int(group.family),group.ground) if kind=="tree" else WS.learn(group.ground.source,int(group.family),group.ground)
 return styles[key]

func _group(groups:Dictionary,context:Dictionary,index:int,p:Vector2i=Vector2i(-1,-1),mask:int=0)->void:
 if context.is_empty():return
 var row:Dictionary=groups.get(context.key,{"key":context.key,"ground":context.ground,"family":context.family,"indices":[],"terrain":{}})
 if index>=0 and not row.indices.has(index):row.indices.append(index)
 if mask>0:row.terrain[p]=mask
 groups[context.key]=row

func _add_patch(changes:Dictionary,group:Dictionary,plan:Dictionary)->void:
 var g:G=group.ground
 for p:Vector2i in plan.patch:
  var t:int=plan.patch[p]
  var word:int=g.source.bundle.decode_u32(int(g.source.tiles)+4*t)
  # Animated surfaces cannot be used as static object contact shade.
  if g.decoder.has_cycle(word):return
 for p:Vector2i in plan.patch:
  if changes.has(p):continue
  var t:int=plan.patch[p];var word:int=g.source.bundle.decode_u32(int(g.source.tiles)+4*t)
  changes[p]={"ground":g,"tile":t,"anchor":int(plan.preview_tiles[p]),"foreign":plan.foreign,"word":word}

func derive(doc:Dictionary,target:Dictionary,base:Dictionary)->Dictionary:
 var empty:Dictionary={"ok":true,"document":doc,"compiled":base,"textures":{},"changed":0,"tree_cells":0,"wall_cells":0,"mixed_cells":0}
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7 or not base.get("ok",false):return empty
 var key:String=target.media_root+":"+target.source_sha256
 if media_key!=key:media_key=key;models.clear();styles.clear();mixed.clear();blend_shade.clear();blend_tree.clear();native_wall_cache.clear();last_hash="";last={}
 var digest:=digest_doc(doc)
 if digest==last_hash and not last.is_empty():return last
 var layout:=C.Blank.layout(doc,target);layout.bundle=base.bundle
 var refs:Dictionary={};var cells:Dictionary={}
 for row:Dictionary in doc.get("borrowed_tiles",[]):refs[Vector2i(row.x,row.y)]=row
 for row:Dictionary in doc.blank_cells:cells[Vector2i(row.x,row.y)]=row
 var tree_groups:Dictionary={};var wall_groups:Dictionary={};var mixed_masks:Dictionary={}
 for index in doc.composites.size():
  var row:Dictionary=doc.composites[index]
  var p:=Vector2i(row.x,row.y)
  if row.template.get("vegetation",false):_group(tree_groups,_ground(target,layout,refs,p),index)
  else:
   var edges:=WS.wall_edges(row,layout,target.media_root,native_wall_cache)
   for q:Vector2i in edges:
    _group(wall_groups,_ground(target,layout,refs,q),index)
    mixed_masks[q]=int(mixed_masks.get(q,0))|int(edges[q])
 # Terrain cliff contact uses the same measured native height/solid rule
 # as the original learner; flat occupied cells are not treated as walls.
 if doc.has("elevations") or doc.has("corner_cells") or doc.has("terraces"):
  for p:Vector2i in cells:
   var c:=C.cell(layout,p.x,p.y)
   if c.code!=0 or not c.tile:continue
   var mask:=0
   for d in 4:
    if WS._tall_edge(layout,p,c,d):mask|=WS._mask(G.EDGE_CORNERS[d])
   if mask!=0:
    _group(wall_groups,_ground(target,layout,refs,p),-1,p,mask)
    mixed_masks[p]=int(mixed_masks.get(p,0))|mask
 var changes:Dictionary={}
 for group:Dictionary in tree_groups.values():
  var style:=_style(group,"tree")
  if not style.ok:continue
  var indices:Array[int]=[];indices.assign(group.indices)
  var plan:=TS.plan(doc,target,style,indices,base)
  if plan.ok:_add_patch(changes,group,plan)
 for index in doc.composites.size():
  var partial:=blend_tree.plan(doc,target,layout,refs,index)
  for p:Vector2i in partial:
   if not changes.has(p):changes[p]=partial[p]
 var tree_cells:=changes.size()
 for group:Dictionary in wall_groups.values():
  var style:=_style(group,"wall")
  if not style.ok:continue
  var indices:Array[int]=[];indices.assign(group.indices)
  var plan:=WS.plan(doc,target,style,indices,base,group.terrain,native_wall_cache)
  if plan.ok:_add_patch(changes,group,plan)
 var mixed_cells:=0;var anchors:Dictionary={}
 for p:Vector2i in mixed_masks:
  if changes.has(p) or not refs.has(p) or not MS.eligible(doc,layout,p,int(mixed_masks[p])):continue
  if refs[p].has("blend"):
   var blend:=blend_shade.derive(target.media_root,refs[p],int(mixed_masks[p]),mixed)
   if not blend.is_empty():
    changes[p]={"blend":blend.ref,"texture":ImageTexture.create_from_image(blend.image)}
    mixed_cells+=1
   continue
  var context:=_ground_ref(target,layout,refs,p)
  if context.is_empty():continue
  var g:G=context.ground
  var found:=mixed.find_pair(g,int(context.tile),int(mixed_masks[p]))
  if found.is_empty():continue
  g=found.get("ground",g)
  var anchor_key:=Vector2i(int(g.source.area),int(found.tile))
  if not anchors.has(anchor_key):anchors[anchor_key]=C.blank_floor_anchor(target,g.source,int(g.source.tiles)+4*int(found.tile),true)
  var anchor:int=anchors[anchor_key]
  if anchor<=0:continue
  changes[p]={"ground":g,"tile":int(found.tile),"anchor":anchor,"foreign":true,"word":int(found.word)}
  mixed_cells+=1
 if changes.is_empty():last_hash=digest;last=empty;return empty
 var candidate:=doc.duplicate(true);var textures:Dictionary={}
 for p:Vector2i in changes:
  var change:Dictionary=changes[p]
  if change.has("blend"):
   refs[p]=change.blend;textures[p]=change.texture;continue
  if change.has("direct_ref"):
   cells[p]={"x":p.x,"y":p.y,"tile":change.anchor,"solid":cells[p].get("solid",false)}
   refs[p]=change.direct_ref;textures[p]=change.texture;continue
  var g:G=change.ground
  cells[p]={"x":p.x,"y":p.y,"tile":change.anchor,"solid":cells[p].get("solid",false)}
  if change.foreign:refs[p]={"x":p.x,"y":p.y,"area":int(g.source.area),"offset":int(g.source.tiles)+4*int(change.tile),"source_sha256":g.source.source_sha256}
  else:refs.erase(p)
  textures[p]=g.decoder.floor_texture_word(change.word)
 candidate.blank_cells=cells.values();candidate.borrowed_tiles=refs.values();C.normalize_schema(candidate)
 candidate=C.canonical(candidate)
 var compiled:=C.materialize(candidate,target)
 if not compiled.ok:return {"ok":false,"error":"Automatic shade is unavailable: "+str(compiled.error),"document":doc,"compiled":base,"textures":{},"changed":0,"tree_cells":0,"wall_cells":0,"mixed_cells":0}
 if compiled.width_table!=base.width_table or compiled.bundle.slice(48,48+4*layout.width*layout.height)!=base.bundle.slice(48,48+4*layout.width*layout.height) or compiled.bundle.slice(layout.code,layout.code+layout.width*layout.height)!=base.bundle.slice(layout.code,layout.code+layout.width*layout.height):
  return {"ok":false,"error":"Automatic shade would change collision or elevations; retained original ground.","document":doc,"compiled":base,"textures":{},"changed":0,"tree_cells":0,"wall_cells":0,"mixed_cells":0}
 last_hash=digest
 last={"ok":true,"document":candidate,"compiled":compiled,"textures":textures,"changed":changes.size(),"tree_cells":tree_cells,"wall_cells":changes.size()-tree_cells,"mixed_cells":mixed_cells}
 return last

static func digest_doc(doc:Dictionary)->String:
 return C.sha256(JSON.stringify(C.canonical(doc),"",true,true).to_utf8_buffer())

static func _map(rows:Array)->Dictionary:
 var result:Dictionary={}
 for row:Dictionary in rows:result[Vector2i(row.x,row.y)]=row
 return result

static func entry(base:Dictionary,baked:Dictionary,enabled:bool=true)->Dictionary:
 var a:=_map(base.blank_cells);var b:=_map(baked.blank_cells)
 var ar:=_map(base.get("borrowed_tiles",[]));var br:=_map(baked.get("borrowed_tiles",[]))
 var changes:Array=[]
 for p:Vector2i in a:
  if a[p]!=b.get(p,{}) or ar.get(p,{})!=br.get(p,{}):changes.append({"x":p.x,"y":p.y,"cell":a[p],"ref":ar.get(p,{})})
 return {"baked_sha256":digest_doc(baked),"base_sha256":digest_doc(base),"enabled":enabled,"changes":changes}

static func restore_entry(baked:Dictionary,row:Dictionary,target:Dictionary)->Dictionary:
 if row.get("baked_sha256","")!=digest_doc(baked) or not row.get("changes") is Array or not row.get("base_sha256") is String:return C.fail("Automatic shade sidecar does not match this map.")
 var cells:=_map(baked.blank_cells);var refs:=_map(baked.get("borrowed_tiles",[]));var seen:Dictionary={}
 for change in row.changes:
  if not change is Dictionary or not change.has_all(["x","y","cell","ref"]) or not change.cell is Dictionary or not change.ref is Dictionary:return C.fail("Invalid base shade reference record.")
  if not C.integer(change.x,1,254) or not C.integer(change.y,1,254):return C.fail("Invalid shade coordinate.")
  var p:=Vector2i(change.x,change.y)
  if seen.has(p) or not cells.has(p) or not change.cell.has_all(["x","y","tile","solid"]) or Vector2i(change.cell.x,change.cell.y)!=p:return C.fail("Invalid automatic shade base floor.")
  if not change.ref.is_empty() and (not change.ref.has_all(["x","y","area","offset","source_sha256"]) or Vector2i(change.ref.x,change.ref.y)!=p):return C.fail("Invalid automatic shade base material.")
  seen[p]=true;cells[p]=change.cell
  if change.ref.is_empty():refs.erase(p)
  else:refs[p]=change.ref
 var candidate:=baked.duplicate(true);candidate.blank_cells=cells.values();candidate.borrowed_tiles=refs.values();C.normalize_schema(candidate)
 candidate=C.canonical(candidate)
 if digest_doc(candidate)!=row.base_sha256:return C.fail("Automatic shade base fingerprint differs; original baked map retained.")
 var checked:=C.materialize(candidate,target)
 return {"ok":true,"document":candidate,"enabled":bool(row.get("enabled",true)),"sculpt_relief":row.get("sculpt_relief",[]) if row.get("sculpt_relief",[]) is Array else [],"ground_intent":row.get("ground_intent",[]) if row.get("ground_intent",[]) is Array else []} if checked.ok else checked

static func sidecar_path(path:String)->String:
 return path+".editor-shade.json"

static func read_sidecar(path:String)->Dictionary:
 var p:=sidecar_path(path)
 if not FileAccess.file_exists(p):return {"ok":true,"entries":[]}
 var f:=FileAccess.open(p,FileAccess.READ)
 if f==null or f.get_length()>32*1024*1024:return C.fail("Cannot read automatic shade sidecar.")
 var data:Variant=JSON.parse_string(f.get_as_text())
 if not data is Dictionary or data.get("format","")!="BOF3-EDITOR-SHADE-1" or not data.get("entries") is Array or data.entries.size()>2:return C.fail("Unrecognized automatic shade sidecar.")
 return {"ok":true,"entries":data.entries}

static func load_base(path:String,baked:Dictionary,target:Dictionary)->Dictionary:
 if int(baked.get("target_area",-1))!=200:return {"ok":true,"document":baked}
 var side:=read_sidecar(path);if not side.ok:return side
 var digest:=digest_doc(baked)
 for row in side.entries:
  if row is Dictionary and row.get("baked_sha256","")==digest:return restore_entry(baked,row,target)
 if not side.entries.is_empty():return C.fail("Automatic shade sidecar belongs to another map revision; retained baked map.")
 return {"ok":true,"document":baked}

static func prepare_sidecar(path:String,media_root:String,base:Dictionary,baked:Dictionary,enabled:bool=true,sculpt_relief:Array=[],ground_intent:Array=[])->Dictionary:
 if int(base.get("target_area",-1))!=200:return {"ok":true}
 var next:=entry(base,baked,enabled)
 if not sculpt_relief.is_empty():next.sculpt_relief=sculpt_relief
 if not ground_intent.is_empty():next.ground_intent=ground_intent
 if enabled and next.changes.is_empty() and sculpt_relief.is_empty() and ground_intent.is_empty() and not FileAccess.file_exists(sidecar_path(path)):return {"ok":true}
 var full:=path.replace("\\","/").simplify_path()
 var media:=media_root.replace("\\","/").simplify_path().trim_suffix("/")
 if full.to_lower().begins_with(media.to_lower()+"/") or full.to_lower()==media.to_lower() or full.get_file().to_upper()!="AREA200.EMI":return C.fail("Automatic shade sidecar requires a separate custom AREA200 directory.")
 var previous:=read_sidecar(path);if not previous.ok:return previous
 var keep:Array=[next]
 # Store the matching previous revision as well. A failed subsequent map
 # write cannot invalidate the old map's exact authoring base.
 if FileAccess.file_exists(path):
  var f:=FileAccess.open(path,FileAccess.READ)
  if f==null or f.get_length()>4*1024*1024:return C.fail("Refusing to write a sidecar beside a non-editor map.")
  var old_text:=f.get_as_text().strip_edges();var old:Variant=JSON.parse_string(old_text);f.close()
  if not old is Dictionary or old.get("format","")!="BOF3-AREA-OVERRIDE" or int(old.get("target_area",-1))!=200:return C.fail("Refusing to write a sidecar beside a non-editor map.")
  var old_digest:=C.sha256(old_text.to_utf8_buffer())
  for row in previous.entries:
   if row is Dictionary and row.get("baked_sha256","")==old_digest and old_digest!=next.baked_sha256:keep.append(row);break
 var temp:=sidecar_path(path)+".tmp."+str(Time.get_ticks_usec())
 var f:=FileAccess.open(temp,FileAccess.WRITE)
 if f==null:return C.fail("Cannot write automatic shade authoring sidecar.")
 f.store_string(JSON.stringify({"format":"BOF3-EDITOR-SHADE-1","entries":keep},"",true,true));f.flush();f.close()
 var err:=DirAccess.rename_absolute(temp,sidecar_path(path))
 if err!=OK:DirAccess.remove_absolute(temp);return C.fail("Cannot install automatic shade authoring sidecar.")
 return {"ok":true}