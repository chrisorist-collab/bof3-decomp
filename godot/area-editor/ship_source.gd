extends RefCounted
## Identify the specific native five-cell-wide vessel bow and deck machinery
## from geometry and original terrain relationships. No map layout is stored.
const C:=preload("res://area_codec.gd")
const R:=preload("res://scene_records.gd")
const A:=preload("res://asset_inventory.gd")
const D:=preload("res://composite_document.gd")
const T:=preload("res://native_tiles.gd")
const B:=preload("res://borrowed_material.gd")
static var cache:Dictionary={}

static func _key(v:Array)->String:
 var rows:Array[String]=[]
 for p:Vector3 in v:rows.append(str(Vector3i(roundi(p.x*64),roundi(p.y*64),roundi(p.z*16))))
 return "|".join(rows)

static func _art(d:Dictionary,category:int,off:int)->Dictionary:
 return D.ref(d,{"category":category,"offset":off},0,0)

static func _find(index:Dictionary,verts:Array)->Dictionary:
 return index.get(_key(verts),{})

static func _flat(c:Dictionary,z:int)->bool:
 return c.get("ok",false) and c.tile!=0 and c.corners==[z,z,z,z]

static func _role(q:Dictionary,src:Dictionary,refs:Dictionary,decoder:T)->Dictionary:
 if q.is_empty() or not refs.has(int(q.word)) or not B.validate(src,int(q.word)) or decoder.has_cycle(int(q.word)):return {}
 return _art(src,3,int(refs[int(q.word)]))

static func learn(src:Dictionary)->Dictionary:
 if not src.get("ok",false):return C.fail("Select a native ship source AREA.")
 if cache.has(src.source_sha256):return cache[src.source_sha256]
 var index:Dictionary={};var faces:Array=[];var refs:Dictionary={};var floor_refs:Dictionary={};var wall_refs:Dictionary={}
 for fragment in A.build(src):
  match int(fragment.category):
   1:floor_refs[fragment.offset]=fragment.word
   2:wall_refs[fragment.offset]=fragment.word
   3:refs[fragment.word]=fragment.offset
 var decoder:=T.new(src)
 for row in R.scan(src).records:
  if int(row.op)!=0 or src.bundle.decode_u16(int(row.offset))!=0x4001:continue
  for q in R.quads(src,row):
   q=q.duplicate();q.record=row.offset
   index[_key(q.vertices)]=q;faces.append(q)
 var found:Array=[]
 for q in faces:
  var v:Array=q.vertices
  if v.size()!=4:continue
  var start:Vector3=v[0];var low:float=v[2].z
  if start.x!=floor(start.x) or start.y!=floor(start.y) or low!=floor(low) or start.z-low!=23:continue
  if v!=[start,start+Vector3(1,1,-1),Vector3(start.x,start.y,low),Vector3(start.x+1,start.y+1,low)]:continue
  var x:=int(start.x);var y:=int(start.y);var z:=int(low);var h:=int(start.z)
  if x<3 or y<4 or x+12>=src.width-1 or y+4>=src.height-1:continue
  var south:Array=[];var caps_n:Array=[];var caps_s:Array=[];var proofs:Array=[]
  var path:=[Vector2(0,0),Vector2(1,1),Vector2(2,1.5),Vector2(3,2)]
  for i in 3:
   var p:Vector2=path[i];var n:Vector2=path[i+1]
   var top0:=Vector3(x+p.x,y+p.y,h-i);var top1:=Vector3(x+n.x,y+n.y,h-i-1)
   var face:=_find(index,[top0,top1,Vector3(top0.x,top0.y,z),Vector3(top1.x,top1.y,z)])
   var art:=_role(face,src,refs,decoder)
   if art.is_empty():break
   south.append(art);proofs.append(face)
   var n0:=Vector3(top0.x,2*y-1-top0.y,top0.z);var n1:=Vector3(top1.x,2*y-1-top1.y,top1.z)
   var inner0:=Vector3(n0.x,ceilf(n0.y),n0.z);var inner1:=Vector3(n1.x,ceilf(n0.y),n1.z)
   # Across a half-cell boundary, the inner roof follows the native
   # integral row on its deckward side, not the diagonal midpoint.
   if i>=1:inner0.y=y-2;inner1.y=y-2
   else:inner0.y=y-1;inner1.y=y-1
   var nq:=_find(index,[n0,n1,inner0,inner1])
   var nart:=_role(nq,src,refs,decoder)
   if nart.is_empty():break
   caps_n.append(nart);proofs.append(nq)
   var s0:=Vector3(top0.x,float(y if i==0 else y+1),top0.z);var s1:=Vector3(top1.x,float(y if i==0 else y+1),top1.z)
   var sq:=_find(index,[top0,s1,top0,top1] if i==0 else [s0,s1,top0,top1])
   if sq.is_empty() and i==0:sq=_find(index,[top0,top1,top0,top1])
   var sart:=_role(sq,src,refs,decoder)
   if sart.is_empty():break
   caps_s.append(sart);proofs.append(sq)
  if south.size()!=3 or caps_n.size()!=3 or caps_s.size()!=3:continue
  var sea:=C.cell(src,x-2,y);var deck:=C.cell(src,x+6,y-1)
  if not _flat(sea,z) or sea.code!=64 or not _flat(deck,z+12) or deck.code!=0:continue
  var sea_off:=int(src.tiles)+int(sea.tile)*4;var deck_off:=int(src.tiles)+int(deck.tile)*4
  # Prefer the repeated ordinary open plank material, not a single hatch
  # or decorative inlay found at the first valid deck witness.
  var votes:Dictionary={}
  for bx in range(x+5,x+12):
   for by in range(y-2,y+1):
    var sample:=C.cell(src,bx,by)
    if _flat(sample,z+12) and sample.code==0:
     var candidate:=int(src.tiles)+int(sample.tile)*4
     votes[candidate]=int(votes.get(candidate,0))+1
  for candidate in votes:
   if int(votes[candidate])>int(votes.get(deck_off,0)):deck_off=int(candidate)
  if not floor_refs.has(sea_off) or not floor_refs.has(deck_off):continue
  var body:Array=[];var body_seen:Dictionary={}
  for bx in range(x+4,x+12):
   var edge:=C.cell(src,bx,y+1);var outside:=C.cell(src,bx,y+2)
   if not _flat(edge,z+12) or not _flat(outside,z):continue
   var off:=R.wall_offset(src,bx,y+1,false)
   var floor_off:=int(src.tiles)+int(edge.tile)*4
   if off<0 or not wall_refs.has(off) or not floor_refs.has(floor_off) or not B.validate(src,int(wall_refs[off])):continue
   var sig:=Vector2i(floor_off,off)
   if not body_seen.has(sig):body_seen[sig]=true;body.append({"at":Vector2i(bx,y+1),"floor":_art(src,1,floor_off),"wall":_art(src,2,off)})
  if body.is_empty():continue
  # Distinct bow surface roles (generated by the five-column taper rule).
  # Retain actual native floor and positive-side descriptors as evidence;
  # zero-word south slots are intentional under the slanted scene faces.
  var core:Dictionary={};var core_ok:=true
  for ix in 5:
   var ys:Array=[-1] if ix==0 else [-2,-1,0] if ix<3 else [-3,1]
   var rise0:int=[23,22,21,20,19][ix];var rise1:int=[22,21,20,19,12][ix]
   for iy in ys:
    var p:=Vector2i(x+ix,y+int(iy));var c:=C.cell(src,p.x,p.y)
    if not c.ok or c.code!=16 or c.corners!=[z+rise0,z+rise1,z+rise0,z+rise1]:core_ok=false;break
    var floor_off:=int(src.tiles)+int(c.tile)*4
    if not floor_refs.has(floor_off):core_ok=false;break
    var sides:Dictionary={}
    for side in [1,2]:
     var off:=R.wall_offset(src,p.x,p.y,side==2,true)
     if off<0:continue
     if not wall_refs.has(off) or not B.validate(src,int(wall_refs[off]),true):core_ok=false;break
     sides[side]=_art(src,2,off)
    core[Vector2i(ix,int(iy))]={"floor":_art(src,1,floor_off),"walls":sides,"rise":[rise0,rise1,rise0,rise1]}
  if not core_ok or core.size()!=11:continue
  var north_edge:=C.cell(src,x+6,y-3)
  var north_off:=int(src.tiles)+int(north_edge.tile)*4
  if not _flat(north_edge,z+12) or not floor_refs.has(north_off):continue
  # Native winch at deck height, same one-cell octagonal section across
  # two axial cells. Five visible source faces, plus two end frames.
  var winch:Array=[];var winch_proofs:Array=[]
  var wx:=float(x+3);var wy:=float(y)-1.5;var wz:=float(z+12)
  # Face order is the original packet order; offsets are discovered by vertices.
  var profile:=[[Vector2(1,5.5),Vector2(0.6875,3)],[Vector2(0,8),Vector2(0.3125,10.5)],[Vector2(0.3125,10.5),Vector2(0.6875,10.5)],[Vector2(0.6875,10.5),Vector2(1,8)],[Vector2(1,8),Vector2(1,5.5)]]
  for endpoints in profile:
   var a:Vector2=endpoints[0];var b:Vector2=endpoints[1]
   var f:=_find(index,[Vector3(wx+a.x,wy,wz+a.y),Vector3(wx+b.x,wy,wz+b.y),Vector3(wx+a.x,wy+2,wz+a.y),Vector3(wx+b.x,wy+2,wz+b.y)])
   var art:=_role(f,src,refs,decoder)
   if art.is_empty():break
   winch.append(art);winch_proofs.append(f)
  if winch.size()!=5:continue
  for sy in [wy,wy+2]:
   var f:=_find(index,[Vector3(wx,sy,wz+10.5),Vector3(wx+1,sy,wz+10.5),Vector3(wx,sy,wz),Vector3(wx+1,sy,wz)])
   var art:=_role(f,src,refs,decoder)
   if art.is_empty():break
   winch.append(art);winch_proofs.append(f)
  if winch.size()!=7:continue
  var supports:=true
  for iy in range(y-2,y+1):
   var c:=C.cell(src,int(wx),iy)
   if not _flat(c,z+12) or c.code!=16:supports=false;break
  if not supports:continue
  found.append({"origin":Vector3i(x,y,z),"deck_rise":12,"bow_rise":23,"bow_south":south,"bow_north_caps":caps_n,"bow_south_caps":caps_s,"deck":_art(src,1,deck_off),"sea":_art(src,1,sea_off),"body":body,"core":core,"north_deck":_art(src,1,north_off),"winch":winch,"bow_witnesses":proofs,"winch_witnesses":winch_proofs,"source_sha256":src.source_sha256,"area":src.area})
 if found.is_empty():return C.fail("No complete native tapered ship bow, deck, side wall and winch witnesses.")
 var result:={"ok":true,"styles":found,"observations":found.size()}
 cache[src.source_sha256]=result
 return result
