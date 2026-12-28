extends RefCounted
## Source-observed industrial cutaway cap, repeated panels and intact five-cell motifs.
const C:=preload("res://area_codec.gd")
const F:=preload("res://cliff_builder.gd")
const L:=preload("res://native_ground_local_phase.gd")
static func learn(s:Dictionary)->Dictionary:
 if int(s.get("area",-1)) not in [117,118]:return C.fail("No qualified industrial room.")
 var phases:Dictionary={}
 for row:Dictionary in L.catalog():
  if int(row.area)==s.area and row.sha==s.source_sha256:
   phases[int(row.family)]=row.pattern.map(func(v):return int(s.tiles)+4*int(v))
 if not phases.has(0):return C.fail("Native industrial floor fingerprint differs.")
 var wall_words:=[1097859328,1095762176]
 var cap_words:=[25165954,25624706]
 var plain:=[{},{}];var panel:=[{},{}];var ends:=[{},{}];var caps:=[-1,-1];var corner:=-1
 var counts:=[0,0];var runs:=[{},{}]
 for y in range(1,s.height-1):
  for x in range(1,s.width-1):
   var p:=Vector2i(x,y);var c:=C.cell(s,x,y)
   if c.code!=16 or c.tile==0 or c.corners.min()!=c.corners.max():continue
   var cap:int=s.tiles+4*c.tile;var cw:int=s.bundle.decode_u32(cap)
   if cw==25165971:
    var n:=C.cell(s,x+1,y);var w:=C.cell(s,x,y+1);var d:=C.cell(s,x+1,y+1)
    if n.tile and w.tile and d.tile and n.code==16 and w.code==16 and d.code==0 and c.corners==n.corners and c.corners==w.corners and c.corners[0]-d.corners[0]==24:corner=cap
   var side_idx:int=cap_words.find(cw)
   if side_idx<0:continue
   if not C.Borrow.validate(s,cw,true):continue
   caps[side_idx]=cap
   var off:=C.Records.wall_offset(s,x,y,side_idx==1)
   var end:=C.Records.wall_offset(s,x,y,side_idx==0)
   if end>=0:
    var profile:=F.profile(s.bundle,s.width,s.height,p,2-side_idx)
    if profile.x==profile.y and profile.x in [24,32] and C.Borrow.validate(s,s.bundle.decode_u32(end),true):
     ends[side_idx][profile.x]=end
   if off<0 or F.profile(s.bundle,s.width,s.height,p,side_idx+1)!=Vector2i(24,24):continue
   var n:=p+(Vector2i.DOWN if side_idx==0 else Vector2i.RIGHT);var floor:=C.cell(s,n.x,n.y)
   if floor.tile==0 or floor.code not in [0,32,192] or floor.corners.min()!=floor.corners.max():continue
   var role:int=s.bundle.decode_u32(off)-wall_words[side_idx]
   if role<0 or role>6 or not C.Borrow.validate(s,s.bundle.decode_u32(off),true):continue
   counts[side_idx]+=1;runs[side_idx][p]={"role":role,"offset":off}
   if role<2:plain[side_idx][role]=off
 for i in 2:
  var axis:=Vector2i.RIGHT if i==0 else Vector2i.DOWN
  for p:Vector2i in runs[i]:
   if runs[i][p].role!=(2 if i==0 else 6):continue
   var sequence:Array=[]
   for k in 5:
    var q:=p+axis*k
    if not runs[i].has(q) or runs[i][q].role!=(2+k if i==0 else 6-k):break
    sequence.append(runs[i][q].offset)
   if sequence.size()==5:panel[i]={"offsets":sequence,"witness":p};break
  if plain[i].size()!=2 or ends[i].is_empty() or caps[i]<0 or counts[i]<8:return C.fail("Industrial wall role evidence incomplete.")
 if corner<0 or not C.Borrow.validate(s,s.bundle.decode_u32(corner),true):return C.fail("No native corner cap.")
 return {"ok":true,"industrial":true,"area":s.area,"wall_height":24,"floor_z":0,"phases":phases,"caps":caps,"corner":corner,"plain":plain,"ends":ends,"panel":panel,"counts":counts}
