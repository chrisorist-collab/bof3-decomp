extends RefCounted
## Rotation of opt-in complete retaining assemblies. No new native tile
## slots are introduced: exact source wall FT4s change representation when
## their outward normal changes between positive and negative axes.
const C:=preload("res://area_codec.gd")
const R:=preload("res://scene_records.gd")
const M:=preload("res://native_mesh.gd")
const D:=preload("res://composite_document.gd")
const I:=preload("res://asset_inventory.gd")
const B:=preload("res://reverse_retaining_builder.gd")

static func position(row:Dictionary)->Vector2i:return Vector2i(int(row.x),int(row.y))
static func is_generated(row:Dictionary)->bool:
 var t:Dictionary=row.get("template",{})
 return str(t.get("name","")).begins_with("Native rotated retaining ") and t.has("native_mesh") and t.native_mesh.size()==1 and int(t.native_mesh[0].type) in [2,3] and t.pieces.size()==1 and not t.get("solid",false) and int(row.get("condition",0x4001))==0x4001

static func integer_vertices(vertices:Array)->Array[Vector3i]:
 var out:Array[Vector3i]=[]
 for v:Vector3 in vertices:out.append(Vector3i(roundi(v.x*64),roundi(v.y*64),roundi(v.z*16)))
 return out

static func positive(layout:Dictionary,p:Vector2i,side:int)->Array[Vector3i]:
 var b:PackedByteArray=layout.bundle;var w:int=layout.width;var h:int=layout.height
 var x:=p.x;var y:=p.y;var east:=side==2
 if not R.edge(b,w,h,x,y,east):return []
 var v:Array[Vector3]=[]
 if east:v=[Vector3(x+1,y+1,R.corner(b,w,h,x,y,3)),Vector3(x+1,y,R.corner(b,w,h,x,y,1)),Vector3(x+1,y+1,R.corner(b,w,h,x+1,y,2)),Vector3(x+1,y,R.corner(b,w,h,x+1,y,0))]
 else:v=[Vector3(x,y+1,R.corner(b,w,h,x,y,2)),Vector3(x+1,y+1,R.corner(b,w,h,x,y,3)),Vector3(x,y+1,R.corner(b,w,h,x,y+1,0)),Vector3(x+1,y+1,R.corner(b,w,h,x,y+1,1))]
 return integer_vertices(v)

static func rotate_cell(p:Vector2i,size:Vector2i,turn:int)->Vector2i:
 var q:=p-Vector2i.ONE
 match turn:
  1:q=Vector2i(size.y-1-q.y,q.x)
  2:q=size-Vector2i.ONE-q
  3:q=Vector2i(q.y,size.x-1-q.x)
 return q+Vector2i.ONE

static func rotate_world(v:Array,p:Vector2i,dest:Vector2i,turn:int)->Array[Vector3i]:
 var result:Array[Vector3i]=[]
 for a:Vector3i in v:
  var xy:=M.rotate_xy(Vector2i(a.x,a.y)-(p*64+Vector2i(32,32)),turn)+dest*64+Vector2i(32,32)
  result.append(Vector3i(xy.x,xy.y,a.z))
 return result

static func donor_for(source:Dictionary,area:int,donors:Dictionary)->Dictionary:
 if not donors.has(area):donors[area]=C.read_original(source.media_root,area)
 return donors[area]

static func collect(doc:Dictionary,layout:Dictionary,source:Dictionary)->Dictionary:
 var faces:Array=[];var keys:Dictionary={};var donors:Dictionary={};var templates:Dictionary={}
 for row in doc.get("wall_tiles",[]):
  if row.get("suppressed",false):return C.fail("Original suppressed east wall is direction-bound.")
  var p:=position(row);var side:=int(row.side);var v:=positive(layout,p,side)
  if v.is_empty():return C.fail("Original positive wall has no physical descending edge.")
  var donor:=donor_for(source,int(row.area),donors)
  if not donor.ok or donor.source_sha256!=row.source_sha256:return C.fail("Wall source changed.")
  var key:=B.sig(v);keys[key]=true
  faces.append({"p":p,"normal":Vector2i.RIGHT if side==2 else Vector2i.DOWN,"world":v,"area":row.area,"offset":row.offset,"source_sha256":row.source_sha256,"word":donor.bundle.decode_u32(int(row.offset))})
 var reverse_count:=0
 for row in doc.composites:
  if not is_generated(row):continue
  var t:Dictionary=row.template;var key:=JSON.stringify(t,"",true,true)
  if not templates.has(key):templates[key]=D.validate(t,source.media_root)
  var valid:Dictionary=templates[key]
  if not valid.ok:return valid
  var part:Dictionary=valid.resolved[0];var anchor:=position(row)
  var cell:=C.cell(layout,anchor.x,anchor.y);var ground:float=(float(cell.corners[1])+float(cell.corners[2]))*0.5+float(t.elevation)
  var mesh:=M.place_face(part.mesh_face,valid.mesh_layout,anchor,int(t.facing),ground)
  if mesh.is_empty():return C.fail("Reverse wall has no exact native geometry.")
  var normal:=M.rotate_xy(Vector2i.RIGHT if int(t.native_mesh[0].type)==3 else Vector2i.DOWN,int(t.facing))
  if normal not in [Vector2i.LEFT,Vector2i.UP]:return C.fail("Complete retaining mesh no longer occupies a reverse edge.")
  var p:=anchor-normal;var edge:=B.edge(layout,p,normal==Vector2i.LEFT)
  if edge.is_empty() or B.sig(edge.vertices)!=B.sig(mesh.world):return C.fail("Reverse wall no longer matches the original terrain edge.")
  var signature:=B.sig(mesh.world)
  if keys.has(signature):return C.fail("Duplicate complete retaining mesh.")
  keys[signature]=true;reverse_count+=1
  var piece:Dictionary=part.piece
  faces.append({"p":p,"normal":normal,"world":mesh.world,"area":piece.area,"offset":piece.offset,"source_sha256":piece.source_sha256,"word":int(part.fragment.word)})
 if reverse_count==0:return C.fail("Complete north/west walls with the reverse retaining tool before turning this assembly.")
 # Every painted-to-painted reverse edge in this captured semantic region
 # must already have a complete generated face. No implicit missing walls.
 for y in range(1,int(layout.height)-1):
  for x in range(1,int(layout.width)-1):
   for west in [false,true]:
    var e:=B.edge(layout,Vector2i(x,y),west)
    if not e.is_empty() and not keys.has(B.sig(e.vertices)):return C.fail("Complete the remaining north/west retaining faces before rotating the whole assembly.")
 return {"ok":true,"faces":faces}

## Decode actual candidate links with the same exact source material word.
## Prefer the incoming reference offset; identical source words are valid
## only if the actual source face also matches all ordered vertices.
static func candidates(donor:Dictionary,word:int,cache:Dictionary)->Array:
 var key:=str(donor.area)+":"+str(word)
 if cache.has(key):return cache[key]
 var inv:Dictionary={}
 for a in I.build(donor):
  if int(a.category)==2 and int(a.word)==word:inv[int(a.offset)]=a
 var rows:Array=[]
 for y in range(1,int(donor.height)-1):
  for x in range(1,int(donor.width)-1):
   for side in [1,2]:
    var off:=R.wall_offset(donor,x,y,side==2)
    if not inv.has(off):continue
    var ref:={"type":3 if side==2 else 2,"x":x,"y":y}
    var face:=M.face(donor,ref,{})
    if not M.matches(inv[off],face,ref):continue
    var ml:=M.layout([face],donor)
    if ml.is_empty() or ml.size!=Vector2i.ONE:continue
    rows.append({"ref":ref,"face":face,"layout":ml,"piece":D.ref(donor,inv[off],0,0),"offset":off,"normal":Vector2i.RIGHT if side==2 else Vector2i.DOWN})
 cache[key]=rows;return rows

static func negative_mesh(face:Dictionary,desired:Array,high:Vector2i,normal:Vector2i,terrain:Dictionary,source:Dictionary,donors:Dictionary,cache:Dictionary)->Dictionary:
 var donor:=donor_for(source,int(face.area),donors)
 if not donor.ok or donor.source_sha256!=face.source_sha256:return C.fail("Retaining source fingerprint changed.")
 var low_cell:=high+normal;var edge:=B.edge(terrain,high,normal==Vector2i.LEFT)
 if edge.is_empty() or B.sig(edge.vertices)!=B.sig(desired):return C.fail("Turn would create an unsupported reverse retaining edge.")
 var c:=C.cell(terrain,low_cell.x,low_cell.y)
 if not c.ok or not c.tile:return C.fail("Reverse wall must retain a painted low-side cell.")
 var z:float=edge.low;var elevation:=z-(float(c.corners[1])+float(c.corners[2]))*0.5
 if elevation< -128 or elevation>127:return C.fail("Reverse wall placement exceeds signed elevation range.")
 var best:Dictionary={}
 var rows:=candidates(donor,int(face.word),cache)
 for candidate in rows:
  for turn in 4:
   if M.rotate_xy(candidate.normal,turn)!=normal:continue
   var placed:=M.place_face(candidate.face,candidate.layout,low_cell,turn,z)
   if placed.is_empty() or placed.world!=desired:continue
   best=candidate.duplicate();best.turn=turn
   if int(candidate.offset)==int(face.offset):break
  if not best.is_empty() and int(best.offset)==int(face.offset):break
 if best.is_empty():return C.fail("No original source-link geometry with identical ordered vertices and material for the rotated retaining face.")
 var t:=D.new_document()
 t.name="Native rotated retaining %s AREA%03d"%["west" if normal==Vector2i.LEFT else "north",int(donor.area)]
 t.width=1;t.height=1;t.anchor_x=0;t.anchor_y=0;t.collision_width=1;t.collision_height=1;t.solid=false
 t.facing=int(best.turn);t.elevation=elevation;t.native_mesh=[best.ref];t.pieces=[best.piece]
 return {"ok":true,"placement":{"x":low_cell.x,"y":low_cell.y,"template":t}}

static func convert(old:Dictionary,part:Dictionary,before:Dictionary,source:Dictionary,size:Vector2i,turn:int)->Dictionary:
 var qualified:=collect(old,before,source)
 if not qualified.ok:return qualified
 # Compile only the rotated terrain carrier. Old direction-specific links
 # and props have not yet been relocated and must not affect these heights.
 var bare:=part.duplicate(true);bare.erase("wall_tiles");bare.composites=[]
 C.normalize_schema(bare)
 var compiled:=C.Blank.compile(bare,source)
 if not compiled.ok:return compiled
 var terrain:=C.Blank.layout(bare,source);terrain.bundle=compiled.bundle
 var walls:Array=[];var meshes:Array=[];var expected:Dictionary={};var donors:Dictionary={};var cache:Dictionary={}
 for face in qualified.faces:
  var p:Vector2i=face.p;var high:=rotate_cell(p,size,turn);var normal:=M.rotate_xy(face.normal,turn)
  var desired:=rotate_world(face.world,p,high,turn)
  var key:=B.sig(desired)
  if expected.has(key):return C.fail("Rotated retaining components would overlap.")
  expected[key]={"world":desired,"word":face.word,"area":face.area,"positive":normal in [Vector2i.RIGHT,Vector2i.DOWN]}
  if normal in [Vector2i.RIGHT,Vector2i.DOWN]:
   var side:=2 if normal==Vector2i.RIGHT else 1
   if positive(terrain,high,side)!=desired:return C.fail("Rotated face differs from the ordered native east/south wall slot.")
   walls.append({"x":high.x,"y":high.y,"side":side,"area":face.area,"offset":face.offset,"source_sha256":face.source_sha256})
  else:
   var result:=negative_mesh(face,desired,high,normal,terrain,source,donors,cache)
   if not result.ok:return result
   meshes.append(result.placement)
 return {"ok":true,"walls":walls,"meshes":meshes,"expected":expected}

## Verify the actual compiled material reference and vertex order, not just
## the candidate records or a sorted silhouette.
static func verify(doc:Dictionary,layout:Dictionary,source:Dictionary,merged:Dictionary,expected:Dictionary)->Dictionary:
 var seen:Dictionary={};var donors:Dictionary={}
 for row in doc.get("wall_tiles",[]):
  var v:=positive(layout,position(row),int(row.side));var key:=B.sig(v)
  if not expected.has(key):return C.fail("Unexpected rotated positive wall.")
  var exp:Dictionary=expected[key];var donor:=donor_for(source,int(row.area),donors)
  if seen.has(key) or not exp.positive or v!=exp.world or int(row.area)!=int(exp.area) or donor.bundle.decode_u32(int(row.offset))!=int(exp.word):return C.fail("Rotated wall slot did not preserve original material and ordered geometry.")
  seen[key]=true
 var materials:Dictionary={}
 for m in merged.borrowed:materials[int(m.id)]=m
 for r in R.scan(layout).records:
  if r.op!=0:continue
  for q in R.quads(layout,r):
   var v:=integer_vertices(q.vertices);var key:=B.sig(v)
   if not expected.has(key):continue
   var exp:Dictionary=expected[key];var word:int=q.word
   var mat:Dictionary=materials.get(word&C.Borrow.ID_MASK,{}) if C.Borrow.is_marker(word) else {}
   if seen.has(key) or exp.positive or v!=exp.world or int(mat.get("area",-1))!=int(exp.area) or int(mat.get("word",-1))!=int(exp.word):return C.fail("Rotated reverse source mesh did not preserve ordered geometry/material or overlaps another face.")
   seen[key]=true
 if seen.size()!=expected.size():return C.fail("A complete retaining face was lost in materialization.")
 return {"ok":true,"count":seen.size()}