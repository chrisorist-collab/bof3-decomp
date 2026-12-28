extends RefCounted
## Learn actual solid hedge or masonry top/face combinations and nearby lawn corner
## shading from the owned native area. No source coordinates are authored.
const C:=preload("res://area_codec.gd")
const G:=preload("res://native_ground_palette.gd")
const T:=preload("res://native_tiles.gd")
const F:=preload("res://cliff_builder.gd")
const W:=preload("res://timber_source.gd")
static func _green(color:Vector3)->bool:return color.y>color.x*1.25 and color.y>color.z*1.2
static func learn(s:Dictionary,family:int,kind:String="hedge")->Dictionary:
 if not s.get("ok",false):return C.fail("Choose a native wall terrain material.")
 var g:=G.new(s,T.new(s))
 if kind not in ["hedge","stone"] or family<0 or family>=g.materials.size():return C.fail("Choose a native terrain swatch.")
 if _green(g.arts[g.materials[family].art].mean)!=(kind=="hedge"):return C.fail("Choose a native green hedge or non-green stone swatch for the corresponding tool.")
 var candidates:Dictionary={};var profiles:Dictionary={}
 for y in range(1,int(s.height)-1):
  for x in range(1,int(s.width)-1):
   var c:=C.cell(s,x,y)
   if not c.tile or c.code!=16 or c.corners.min()!=c.corners.max():continue
   var labels:Array=g._material_labels(c.tile)
   if labels.count(family)<2:continue
   var p:=Vector2i(x,y);var row:=W._part(s,p)
   if not C.Borrow.validate(s,W._word(s,row.cap),true):continue
   candidates[p]=row
   for side in [1,2]:
    var delta:Vector2i=row.s if side==1 else row.e;var off:int=row.south if side==1 else row.east
    if off<0 or delta.x!=delta.y or delta.x<4 or delta.x>40 or not C.Borrow.validate(s,W._word(s,off)):continue
    var q:=p+(Vector2i.DOWN if side==1 else Vector2i.RIGHT);var n:=C.cell(s,q.x,q.y)
    if not n.tile or n.code!=0 or n.corners!=[c.corners[0]-delta.x,c.corners[0]-delta.x,c.corners[0]-delta.x,c.corners[0]-delta.x]:continue
    var key:=Vector2i(c.corners[0],delta.x)
    if not profiles.has(key):profiles[key]={1:0,2:0}
    profiles[key][side]+=1
 var best:=Vector2i.ZERO;var best_n:=0
 for profile:Vector2i in profiles:
  var n:int=mini(profiles[profile][1],profiles[profile][2])
  if n>best_n:best=profile;best_n=n
 if best_n<6:return C.fail("No repeated solid native wall with both measured retaining sides.")
 var cells:Dictionary={};var lawn_votes:Dictionary={};var base:=best.x-best.y
 for p in candidates:
  if candidates[p].z==best.x:cells[p]=candidates[p]
 for p:Vector2i in cells:
  for d:Vector2i in G.DIRS:
   var n:=C.cell(s,p.x+d.x,p.y+d.y)
   if not n.tile or n.code!=0 or n.corners!=[base,base,base,base]:continue
   for label in g._material_labels(n.tile):
    if label>=0 and label!=family:lawn_votes[label]=int(lawn_votes.get(label,0))+1
 var lawn:=-1;var count:=0
 for f in lawn_votes:
  if _green(g.arts[g.materials[f].art].mean) and lawn_votes[f]>count:lawn=f;count=lawn_votes[f]
 if lawn<0:return C.fail("No repeated native lawn beside the selected wall.")
 var shadow_family:=family
 if kind=="stone":
  # Stone casts a native lawn shadow, not a stone/grass transition.
  var pure:Dictionary={}
  for y in range(1,int(s.height)-1):
   for x in range(1,int(s.width)-1):
    var c:=C.cell(s,x,y)
    if not c.tile or c.code!=0 or c.corners!=[base,base,base,base]:continue
    var l:Array=g._material_labels(c.tile)
    if l.size()!=4 or l[0]<0 or l.count(l[0])!=4 or not _green(g.arts[g.materials[l[0]].art].mean):continue
    pure[l[0]]=int(pure.get(l[0],0))+1
  lawn=-1;count=0
  for f in pure:
   if pure[f]>count:lawn=f;count=pure[f]
  if lawn<0:return C.fail("No repeated pure native lawn at wall base.")
  var votes:Dictionary={}
  for p:Vector2i in cells:
   for d:Vector2i in G.DIRS:
    var n:=C.cell(s,p.x+d.x,p.y+d.y)
    if not n.tile or n.code!=0 or n.corners!=[base,base,base,base]:continue
    var l:Array=g._material_labels(n.tile)
    if not l.has(lawn):continue
    for f in l:
     if f>=0 and f!=lawn and _green(g.arts[g.materials[f].art].mean) and g._luma(g.arts[g.materials[f].art].mean)<g._luma(g.arts[g.materials[lawn].art].mean):
      votes[f]=int(votes.get(f,0))+1
  shadow_family=-1;count=0
  for f in votes:
   if votes[f]>count:shadow_family=f;count=votes[f]
  if shadow_family<0:return C.fail("No source-grounded darker lawn transition beside stone.")
 var roles:Dictionary={0:[],1:[],2:[],3:[]};var masks:Dictionary={};var cap_offsets:Dictionary={}
 for p:Vector2i in cells:
  var row:Dictionary=cells[p];var sides:=int(row.south>=0)+int(row.east>=0)*2
  if (row.south>=0 and (row.s!=Vector2i(best.y,best.y) or not C.Borrow.validate(s,W._word(s,row.south)))) or (row.east>=0 and (row.e!=Vector2i(best.y,best.y) or not C.Borrow.validate(s,W._word(s,row.east)))):continue
  var mask:=0
  for d in 4:
   if cells.has(p+G.DIRS[d]):mask|=1<<d
  var key:=str([mask,sides,W._word(s,row.cap),W._word(s,row.south),W._word(s,row.east)])
  if not masks.has(key):
   row.mask=mask;row.sides=sides;row.count=0;masks[key]=row
  masks[key].count+=1;cap_offsets[row.cap]=true
 for row in masks.values():roles[row.sides].append(row)
 if not roles.values().all(func(v):return not v.is_empty()):return C.fail("Native wall style lacks a complete cap/side/corner role.")
 var patterns:Dictionary={};var ground_offsets:Dictionary={};var lawn_cells:=0
 for y in range(1,int(s.height)-1):
  for x in range(1,int(s.width)-1):
   var c:=C.cell(s,x,y)
   if not c.tile or c.code!=0 or c.corners!=[base,base,base,base]:continue
   var l:Array=g._material_labels(c.tile)
   if l.size()!=4 or not l.all(func(v):return v in [lawn,shadow_family]):continue
   var offset:int=s.tiles+c.tile*4
   if not C.Borrow.validate(s,W._word(s,offset),true):continue
   var mask:=0
   for k in 4:mask|=int(l[k]==shadow_family)<<k
   ground_offsets[offset]=true;lawn_cells+=1
   if not patterns.has(mask):patterns[mask]={}
   var bucket:Dictionary=patterns[mask]
   if not bucket.has(offset):bucket[offset]={"offset":offset,"count":0,"xy":Vector2i(x,y),"z":base}
   bucket[offset].count+=1
 if patterns.size()<6 or not patterns.has(0):return C.fail("Source lacks a broad lawn/wall shading palette.")
 # Include every source floor descriptor with the two lawn material labels
 # so already-painted semantic lawn swatches can be recognized safely.
 for id in g.known:
  var l:=g._material_labels(id)
  if l.size()==4 and l.all(func(v):return v in [lawn,shadow_family]) and (int(g.known[id])&1)!=0:ground_offsets[s.tiles+4*id]=true
 return {"ok":true,"family":family,"lawn":lawn,"shadow_family":shadow_family,"kind":kind,"height":best.y,"source_top":best.x,"source_base":base,"hedges":cells.size(),"side_observations":profiles[best],"roles":roles,"cap_offsets":cap_offsets,"shade_patterns":patterns,"ground_offsets":ground_offsets,"lawn_observations":lawn_cells}
static func _bits(v:int)->int:
 var n:=0
 for k in 4:n+=int(bool(v&(1<<k)))
 return n
static func part(style:Dictionary,mask:int,sides:int)->Dictionary:
 var best:Dictionary={};var score:=INF
 for r in style.roles[sides]:
  var mismatch:=_bits(mask^int(r.mask))
  var cost:=float(mismatch)*2.0+float(bool(mask&1)!=bool(int(r.mask)&1))*0.8-log(float(r.count)+1.0)*0.15
  if cost<score:score=cost;best=r
 return best
static func shade(style:Dictionary,mask:int)->Dictionary:
 var best:Dictionary={};var cost:=INF;var chosen:=-1
 for key in style.shade_patterns:
  var mismatch:=_bits(mask^int(key))
  var added:=_bits(int(key)&~mask)
  var score:=float(mismatch)*2.0+float(added)*0.25
  if score<cost:
   cost=score;chosen=key
 if chosen<0:return {}
 for r in style.shade_patterns[chosen].values():
  if best.is_empty() or r.count>best.count:best=r
 var out:=best.duplicate();out.mask=chosen;out.exact=chosen==mask
 return out
