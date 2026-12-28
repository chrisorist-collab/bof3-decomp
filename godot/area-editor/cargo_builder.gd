extends RefCounted
## Native cargo batch placement. Images are never stored in the draft:
## the hash-only material catalogue identifies visually verified source
## sprite art, while each placed record resolves its own original frame.
const C:=preload("res://area_codec.gd")
const D:=preload("res://composite_document.gd")
const R:=preload("res://scene_records.gd")
const A:=preload("res://asset_inventory.gd")
const T:=preload("res://native_tiles.gd")
const P:=preload("res://room_builder.gd")
const W:=preload("res://ship_winch.gd")
const ROLES:={
 "797165a6c8ec0fd10384c4505b010b04185e9ffc438e32a05a2155e97df8766c":"Wooden barrel",
 "c79fbac8289923c4cabad0a5cbe9c6721a800d93ddea91c08beadd70cf276cdc":"Wooden barrel (dark)",
 "12952003a5645d9d48e7107284a5688df1525fc3a2b8f1153120e9e40d17397d":"Wooden barrel (weathered)",
 "334fe0b554f8303f83bf5a6a2baf6315b4a2e78fc64b0d1c5668762c3eee8a9c":"Wooden barrel (warm)",
 "6487c56d6dbd2a794a8e47afebf3310ceca38b0d4eee0aaf5954e5ee3e61a12a":"Stacked sacks",
 "5159b25b1da27894ca11e76d1c1ca11f5f30c8c431557b4532efef5909a1e246":"Three stacked sacks",
 "cecfce94a4f2d12377249ae5405d91737c6d3f8752624f5d76aebdb49794809f":"Two stacked sacks",
 "c44ef8edeaa2a21549e41da1bc539d981a7964723609456539870bb252c015b4":"Single sack",
 "ad20e5e818673a4f1413ada0cda64606978c9ffb8e961ad177362e9f67f24adb":"Stacked light sacks",
 "fa811a53262433314aee62adb51f02f7fe7c04d537eef6f4f4c0c8750ea45226":"Stacked grain sacks",
 "1cea316ff32c74c3ecd3bff4c8121e8884d8b4de2da3d707b3132f04ce0aaee3":"Stacked pale sacks",
 "76dc657b55fbc5554bf0f4b50e9207e58093b02becb8b1394d97f46ebb4ec18e":"Round wooden tub",
 "2c84c84c87b5d72a4d19677a25faea16acb6731b5d5ac1867e8e2c4ebf33b359":"Produce basket",
 "5202a07a8418fca94218f4b18a58026ed7b6938dd9bf3538e3a4ac58dff35b7f":"Produce bundles",
 "2de8a9c579df264b773f43c63f821e1e3d724bef0f2a13f56839b03da1f7cf7a":"Empty basket",
 "05730b6cb2c8ac92994fc361f3c2a601a239d7eb5db7cc2aa48dd0febe042058":"Empty basket (dark)",
 "3edc85d714d44dba62bc4beb609a43d3b56384cd6eeaca49d155969ce2e5901b":"Cloth bale"
}
static var cache:Dictionary={}

static func learn(src:Dictionary)->Dictionary:
 if not src.get("ok",false):return C.fail("Select original AREA containing verified cargo props.")
 if cache.has(src.source_sha256):return cache[src.source_sha256]
 var decoder:=T.new(src);var words:Dictionary={};var styles:Dictionary={}
 for r in R.scan(src).records:
  if r.op!=39 or r.end-r.offset!=20 or src.bundle.decode_u16(r.offset)!=0x4001:continue
  var f:=A.source_billboard(src,r.offset)
  if f.is_empty():continue
  var c:=C.cell(src,f.anchor.x,f.anchor.y)
  if not c.ok or not c.tile or c.corners.min()!=c.corners.max():continue
  if f.position!=Vector3(f.anchor.x+0.5,f.anchor.y+0.5,c.corners[0]):continue
  var storage:Vector2i=f.cell-f.anchor
  if absi(storage.x)>1 or absi(storage.y)>1:continue
  if not words.has(f.word):
   var tex:=decoder.texture_word(f.word,[],0)
   words[f.word]=C.sha256(tex.get_image().get_data()) if tex!=null else ""
  var hash:String=words[f.word]
  if not ROLES.has(hash):continue
  # Preserve distinct frame boxes even for identical pixel images; each
  # role is an exact static native record, not a guessed texture swatch.
  var key:=hash+str(f.box)+str(storage)
  if not styles.has(key):styles[key]={"name":ROLES[hash],"digest":hash,"fragment":f,"storage":storage,"count":0,"source_code":c.code,"area":src.area}
  styles[key].count+=1
 var rows:Array=styles.values();rows.sort_custom(func(a,b):return a.name<b.name or (a.name==b.name and a.fragment.record<b.fragment.record))
 if rows.is_empty():return C.fail("This AREA has no qualified cargo role. Try AREA101, 24, 38, 41 or 0.")
 var result:={"ok":true,"styles":rows,"area":src.area,"source_sha256":src.source_sha256}
 cache[src.source_sha256]=result;return result

static func plan(at:Vector2i,cols:int,rows:int,spacing:int,pattern:int)->Dictionary:
 if cols<1 or cols>12 or rows<1 or rows>8 or spacing<1 or spacing>3 or pattern<0 or pattern>2:return C.fail("Choose 1–12 columns, 1–8 rows and 1–3 cell spacing.")
 if pattern==2 and cols<4:return C.fail("A central aisle needs at least four columns.")
 var cells:Array[Vector2i]=[];var clear:Array[Vector2i]=[]
 for y in rows:
  for x in cols:
   var pt:=at+Vector2i(x,y)*spacing
   if pattern==1 and x!=0 and y!=rows-1:clear.append(pt);continue
   if pattern==2 and x in [int(cols/2)-1,int(cols/2)]:clear.append(pt);continue
   cells.append(pt)
 if cells.size()>96:return C.fail("Place at most 96 cargo props per action.")
 return {"ok":true,"cells":cells,"clear":clear,"bounds":Rect2i(at,Vector2i((cols-1)*spacing+1,(rows-1)*spacing+1))}

static func _template(donor:Dictionary,role:Dictionary)->Dictionary:
 var t:=D.new_document()
 t.name="Native cargo: "+str(role.name);t.width=1;t.height=1;t.anchor_x=0;t.anchor_y=0;t.billboard=true;t.native_billboard=role.fragment.record
 t.pieces=[D.ref(donor,role.fragment,0,0)]
 return t

static func _route_components(table:PackedByteArray,w:int,h:int,nodes:Array[Vector2i])->Dictionary:
 var labels:Dictionary={};var visited:Dictionary={};var next:=0
 for s in nodes:
  if visited.has(s):
   labels[s]=visited[s];continue
  if not C.Blank.reach_zero(table,w,h,s.x,s.y):continue
  var q:Array[Vector2i]=[s];visited[s]=next;var index:=0
  while index<q.size():
   var p:=q[index];index+=1
   for d:Vector2i in [Vector2i.LEFT,Vector2i.RIGHT,Vector2i.UP,Vector2i.DOWN]:
    var n:=p+d
    if visited.has(n) or not C.Blank.reach_zero(table,w,h,n.x,n.y):continue
    visited[n]=next;q.append(n)
  labels[s]=next;next+=1
 return labels

static func _preserve_paths(before:Dictionary,after:Dictionary,l:Dictionary,bounds:Rect2i)->bool:
 # Check surviving native half-cell positions just beyond the cargo
 # footprint. Two points connected before must remain connected after.
 var outer:=bounds.grow(1);var nodes:Array[Vector2i]=[]
 for y in range(outer.position.y*2,outer.end.y*2+1):
  for x in range(outer.position.x*2,outer.end.x*2+1):
   if x!=outer.position.x*2 and x!=outer.end.x*2 and y!=outer.position.y*2 and y!=outer.end.y*2:continue
   if C.Blank.reach_zero(before.width_table,l.width,l.height,x,y) and C.Blank.reach_zero(after.width_table,l.width,l.height,x,y):nodes.append(Vector2i(x,y))
 var a:=_route_components(before.width_table,l.width,l.height,nodes);var b:=_route_components(after.width_table,l.width,l.height,nodes);var groups:Dictionary={}
 for pt in nodes:
  if not a.has(pt) or not b.has(pt):continue
  if groups.has(a[pt]) and groups[a[pt]]!=b[pt]:return false
  groups[a[pt]]=b[pt]
 return true

static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,at:Vector2i,cols:int,rows:int,spacing:int,pattern:int,role:int,solid:bool=true,preserve:bool=true)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open an authored custom AREA200 draft.")
 var learned:=learn(donor)
 if not learned.ok:return learned
 if role< -1 or role>=learned.styles.size():return C.fail("Select a verified native cargo material.")
 var p:=plan(at,cols,rows,spacing,pattern)
 if not p.ok:return p
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var l:=C.Blank.layout(doc,source);l.bundle=before.bundle
 var points:Dictionary={}
 for pt in p.cells:points[pt]=true
 if P._protected(doc,points):return C.fail("Cargo overlaps protected navigation, actor, spawn or placed object.")
 var base:=C.cell(l,at.x,at.y)
 if not base.ok or not base.tile:return C.fail("Select clear level painted cargo ground.")
 var z:int=base.corners[0]
 var scene:Array=[];var sprites:Dictionary={}
 for r in R.scan(l).records:
  if r.op==39:
   var f:=R.sprite(l,r)
   if not f.is_empty():sprites[Vector2i(floori(f.position.x),floori(f.position.y))]=true
  else:scene.append_array(R.quads(l,r))
 var patch:Dictionary={};var candidate:=doc.duplicate(true);var placed:Array=[]
 for i in p.cells.size():
  var pt:Vector2i=p.cells[i];var style:Dictionary=learned.styles[i%learned.styles.size() if role<0 else role]
  var cell:=C.cell(l,pt.x,pt.y)
  if pt.x<=0 or pt.y<=0 or pt.x>=l.width-1 or pt.y>=l.height-1 or not cell.ok or not cell.tile or cell.code!=0 or cell.corners!=[z,z,z,z] or sprites.has(pt):return C.fail("Cargo requires unoccupied, level, open painted floor.")
  var storage:Vector2i=pt+style.storage;var sc:=C.cell(l,storage.x,storage.y)
  if storage.x<1 or storage.y<1 or storage.x>=l.width-1 or storage.y>=l.height-1 or not sc.ok or not sc.tile:return C.fail("Native sprite storage needs a painted interior cell.")
  var bounds:=[Vector3(pt.x+0.08,pt.y+0.08,z),Vector3(pt.x+0.92,pt.y+0.92,z+24)]
  for q in scene:
   if W._overlap(bounds,W._bounds(q.vertices)):return C.fail("Cargo intersects existing scene geometry.")
  candidate.composites.append({"x":pt.x,"y":pt.y,"template":_template(donor,style)})
  if solid:patch[pt]={"corners":[z,z,z,z],"solid":1,"restore":false}
  placed.append({"at":pt,"role":style,"storage":storage,"z":z})
 for pt:Vector2i in p.clear:
  var c:=C.cell(l,pt.x,pt.y)
  if not c.ok or not c.tile or c.code!=0 or c.corners!=[z,z,z,z] or sprites.has(pt):return C.fail("The requested aisle needs clear open level ground.")
 if not patch.is_empty():
  var relief:=C.Blank.set_cell_relief_patch(candidate,source,patch,true)
  if not relief.ok:return relief
  candidate=relief.document
 var final:=C.materialize(candidate,source)
 if not final.ok:return final
 if final.wall_missing!=before.wall_missing or final.relief_unsafe_seams!=before.relief_unsafe_seams:return C.fail("Cargo changed existing terrain-wall validation.")
 if solid and preserve and not _preserve_paths(before,final,l,p.bounds):return C.fail("Cargo would divide an existing walkable route. Leave an aisle or reposition.")
 return {"ok":true,"document":C.Blank.canonical(candidate),"plan":p,"placed":placed,"solid":patch.size(),"clear":p.clear.size(),"style":learned}
