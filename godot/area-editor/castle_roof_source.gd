extends RefCounted
## Learn a repeated terrain-roof cross-section and fully witnessed gable
## termination. Source coordinates identify art/geometry roles, never layout.
const C:=preload("res://area_codec.gd")
const T:=preload("res://native_tiles.gd")
const G:=preload("res://native_ground_palette.gd")
const W:=preload("res://timber_source.gd")
static func _part(s:Dictionary,g:G,p:Vector2i,base:int)->Dictionary:
 var c:=C.cell(s,p.x,p.y)
 if c.code!=16:return {}
 var r:=W._part(s,p)
 if not c.tile and (W._word(s,r.cap)!=0 or r.south>=0 or r.east>=0 or c.corners.min()<=base):return {}
 if not C.Borrow.validate(s,W._word(s,r.cap),true) or (r.south>=0 and not C.Borrow.validate(s,W._word(s,r.south))) or (r.east>=0 and not C.Borrow.validate(s,W._word(s,r.east))):return {}
 r.height=c.corners.map(func(z):return int(z)-base);r.labels=g._material_labels(c.tile);r.void_backing=not bool(c.tile)
 return r
static func _sig(s:Dictionary,r:Dictionary)->Array:
 return [r.height,W._word(s,r.cap),W._word(s,r.south),W._word(s,r.east)]
static func learn(s:Dictionary,family:int)->Dictionary:
 if not s.get("ok",false):return C.fail("Choose a native roof autotile swatch.")
 var t:=T.new(s);var g:=G.new(s,t)
 if family<0 or family>=g.materials.size():return C.fail("Choose a native roof material.")
 var candidates:Array=[]
 for y in range(2,int(s.height)-1):
  for x in range(1,int(s.width)-8):
   var first:=C.cell(s,x,y)
   if first.code!=16 or not first.tile or W._word(s,s.tiles+first.tile*4)!=0:continue
   if first.corners[0]>=first.corners[1] or first.corners[0]!=first.corners[2] or first.corners[1]!=first.corners[3]:continue
   var lower:=C.cell(s,x,y+1)
   if not lower.tile or lower.corners.min()!=lower.corners.max():continue
   var base:int=lower.corners[0]
   if first.corners.min()<=base:continue
   var end:Array=[];var body:Array=[];var upper:Array=[];var p:=Vector2i(x,y)
   for i in 24:
    var q:=p+Vector2i(i,0)
    if q.x>=s.width-1:break
    var r:=_part(s,g,q,base);var b:=_part(s,g,q+Vector2i.UP,base)
    if r.is_empty() or b.is_empty() or r.height.min()<=0 or r.south<0 or b.south>=0:break
    var foot:=C.cell(s,q.x,q.y+1)
    if foot.corners!=[base,base,base,base] or r.s!=Vector2i(r.height[2],r.height[3]):break
    end.append(r);body.append(b)
   if end.size()<8 or end.size()%2!=0:continue
   var last:Dictionary=end[-1];var last_body:Dictionary=body[-1]
   if last.east<0 or last_body.east<0 or last.e!=Vector2i(last.height[1],last.height[3]) or last_body.e!=Vector2i(last_body.height[1],last_body.height[3]):continue
   var f:=C.cell(s,x+end.size(),y)
   if not f.tile or f.corners!=[base,base,base,base]:continue
   var fbody:=C.cell(s,x+end.size(),y-1)
   if not fbody.tile or fbody.code!=0 or fbody.corners!=[base,base,base,base]:continue
   var lawn:Array=g._material_labels(fbody.tile)
   if lawn.size()!=4 or lawn[0]<0 or lawn.count(lawn[0])!=4:continue
   var chosen:=0
   for r in body:
    if r.labels.count(family)==4:chosen+=1
   if chosen<body.size()/2:continue
   # The alternating flat center courses are extendible by a *pair*.
   # Learn a source run of at least two observed identical pairs in both
   # the roof body and the complete terminal facade.
   var center:=-1;var count:=0
   for i in range(2,body.size()-4):
    var flat:bool=body[i].height.min()==body[i].height.max() and end[i].height==body[i].height and body[i].south<0 and body[i].east<0 and end[i].east<0 and body[i].labels.count(family)==4
    if not flat:continue
    var j:=i
    while j<body.size()-2 and body[j].height==body[i].height and end[j].height==body[i].height and body[j].east<0 and end[j].east<0 and body[j].labels.count(family)==4 and _sig(s,body[j])==_sig(s,body[i+(j-i)%2]) and _sig(s,end[j])==_sig(s,end[i+(j-i)%2]):
     j+=1
    if j-i>=4 and (j-i)%2==0 and j-i>count:center=i;count=j-i
   if center<0:continue
   # All positive edge profiles are checked on the final authored geometry;
   # this candidate must have exactly the observed terminal cap chain.
   candidates.append({"body":body,"end":end,"base":base,"center":center,"center_count":count,"ground":lawn[0],"witness":p})
 if candidates.is_empty():return C.fail("No complete source roof end with repeated paired center courses and measured fascia.")
 candidates.sort_custom(func(a,b):return a.center_count>b.center_count if a.center_count!=b.center_count else a.witness.y<b.witness.y)
 var best:Dictionary=candidates[0];var base:int=best.base;var body:Array=best.body;var end:Array=best.end;var width:int=body.size()
 # Collect body rows with the same measured geometry and roles. This
 # includes native facade/window variants with actual resident art.
 var variants:Array=[];var p:Vector2i=best.witness
 for y in range(1,int(s.height)-1):
  var row:Array=[]
  for i in width:
   var r:=_part(s,g,Vector2i(p.x+i,y),base)
   if r.is_empty() or r.height!=body[i].height or r.south>=0 or r.e!=body[i].e or r.labels!=body[i].labels:break
   if i==0 and W._word(s,r.cap)!=0:break
   row.append(r)
  if row.size()!=width:continue
  var foot:=C.cell(s,p.x+width,y)
  if not foot.tile or foot.code!=0 or foot.corners!=[base,base,base,base]:continue
  variants.append(row)
 if variants.is_empty():return C.fail("No validated repeatable roof-body cross-sections.")
 # Word zero is an intentional transparent native descriptor, not black
 # art or a missing tile. Keep it as source data on the occluded backing.
 var texture:=t.floor_texture_word(W._word(s,end[0].cap))
 if not texture:return C.fail("The original hidden backing has no valid native descriptor.")
 var im:=texture.get_image()
 for y in im.get_height():
  for x in im.get_width():
   if im.get_pixel(x,y).a>0.01:return C.fail("Expected an intentionally transparent native backing.")
 # Source void cells carry solid relief but no floor index. Author the
 # equivalent invisible solid using the real occupied zero-word cap from
 # the source end (rather than an invented blank texture or invalid tile 0).
 for variant in variants:
  if variant[0].void_backing:variant[0].source_cap=variant[0].cap;variant[0].cap=end[0].cap
 var grounds:Dictionary={}
 for id in g.known:
  if (int(g.known[id])&1)!=0 and g._material_labels(id).count(best.ground)==4:grounds[s.tiles+id*4]=true
 if grounds.is_empty():return C.fail("No verified base paving material.")
 var max_height:=0
 for r in end:max_height=maxi(max_height,r.height.max())
 best.ok=true;best.variants=variants;best.ground_offsets=grounds;best.max_height=max_height;best.family=family;best.candidates=candidates.size();best.transparent_backing=true
 return best
static func row(style:Dictionary,terminal:bool,pairs:int,variant:int=0)->Array:
 var original:Array=style.end if terminal else style.variants[posmod(variant,style.variants.size())]
 var prefix:int=style.center;var after:int=prefix+style.center_count
 var out:Array=original.slice(0,prefix)
 for k in pairs*2:out.append(original[prefix+k%2])
 out.append_array(original.slice(after))
 return out

## Perpendicular roofs have their own native materials; rotating the
## north-south artwork would misplace the actual fascia and ridge.
static func _column(s:Dictionary,g:G,p:Vector2i,base:int)->Array:
 var out:Array=[]
 for y in 6:
  var r:=_part(s,g,p+Vector2i(0,y),base)
  if r.is_empty() or r.void_backing or r.height.min()<=0:return []
  out.append(r)
 return out
static func _plain_column(s:Dictionary,col:Array,end:Array)->bool:
 if col.size()!=6:return false
 for i in 6:
  if col[i].height!=end[i].height or col[i].south<0 and i==5 or col[i].south>=0 and i!=5 or col[i].east>=0:return false
  if i==5 and col[i].s!=Vector2i(col[i].height[2],col[i].height[3]):return false
  if col[i].labels!=end[i].labels:return false
 return true
static func _bay(s:Dictionary,a:Array,b:Array,end:Array)->bool:
 if a.size()!=6 or b.size()!=6:return false
 var rise:int=a[1].height[0]-end[1].height[0]
 if rise<=0 or rise>=end[1].height[2]-end[1].height[0]:return false
 for i in 6:
  var h:Array=end[i].height.duplicate()
  if i==1:h[0]+=rise;h[1]+=rise
  if i==4:h[2]+=rise;h[3]+=rise
  if a[i].height!=h or b[i].height!=h or a[i].east>=0:return false
  if i==1:
   if b[i].east<0 or b[i].e!=Vector2i(rise,0):return false
  elif i==4:
   if b[i].east<0 or b[i].e!=Vector2i(0,rise) or a[i].south<0 or b[i].south<0 or a[i].s!=Vector2i(rise,rise) or b[i].s!=a[i].s:return false
  elif b[i].east>=0:return false
  if i==5:
   if a[i].south<0 or b[i].south<0 or a[i].s!=end[i].s or b[i].s!=end[i].s:return false
  elif i!=4 and (a[i].south>=0 or b[i].south>=0):return false
 return true
static func learn_east(s:Dictionary,family:int)->Dictionary:
 if not s.get("ok",false):return C.fail("Choose a native roof autotile swatch.")
 var g:=G.new(s,T.new(s))
 if family<0 or family>=g.materials.size():return C.fail("Choose a native roof material.")
 var candidates:Array=[]
 for x in range(2,int(s.width)-1):
  for y in range(1,int(s.height)-6):
   var first:=C.cell(s,x,y)
   if first.code!=16 or not first.tile or first.corners[0]!=first.corners[1] or first.corners[2]!=first.corners[3] or first.corners[0]>=first.corners[2]:continue
   var foot:=C.cell(s,x+1,y)
   if not foot.tile or foot.corners.min()!=foot.corners.max() or foot.corners[0]>=first.corners[0]:continue
   var base:int=foot.corners[0];var end:=_column(s,g,Vector2i(x,y),base)
   if end.size()!=6:continue
   var good:=true;var chosen:=0;var lawn:=-1
   for i in 6:
    var r:Dictionary=end[i];var lower:=C.cell(s,x+1,y+i)
    if r.east<0 or r.e!=Vector2i(r.height[1],r.height[3]) or lower.corners!=[base,base,base,base] or r.height[0]!=r.height[1] or r.height[2]!=r.height[3]:good=false;break
    if i>0 and end[i-1].height[2]!=r.height[0]:good=false;break
    if i<3 and r.height[0]>=r.height[2] or i>=3 and r.height[0]<=r.height[2]:good=false;break
    if i==5:
     if r.south<0 or r.s!=Vector2i(r.height[2],r.height[3]):good=false;break
    elif r.south>=0:good=false;break
    if r.labels.count(family)==4:chosen+=1
    var labels:=g._material_labels(lower.tile)
    if lower.code==0 and labels.size()==4 and labels[0]>=0 and labels.count(labels[0])==4:lawn=labels[0]
   if not good or chosen<3 or lawn<0:continue
   var variants:Array=[];var bays:Array=[];var by_x:Dictionary={}
   for xx in range(1,x):
    var col:=_column(s,g,Vector2i(xx,y),base)
    if col.size()==6:by_x[xx]=col
    if _plain_column(s,col,end):variants.append(col)
   if variants.is_empty():continue
   for xx in range(2,x-1):
    if not by_x.has(xx-1) or not by_x.has(xx) or not by_x.has(xx+1):continue
    if not _plain_column(s,by_x[xx-1],end):continue
    if xx+2!=x and not _plain_column(s,by_x.get(xx+2,[]),end):continue
    if _bay(s,by_x[xx],by_x[xx+1],end):bays.append([by_x[xx],by_x[xx+1]])
   if bays.is_empty():continue
   candidates.append({"ok":true,"east_wing":true,"base":base,"end":end,"variants":variants,"bays":bays,"ground":lawn,"family":family,"witness":Vector2i(x,y),"max_height":int(end[2].height.max()),"transparent_backing":false})
 if candidates.is_empty():return C.fail("No native perpendicular gable with repeatable body and paired raised bays.")
 candidates.sort_custom(func(a,b):return a.bays.size()>b.bays.size() if a.bays.size()!=b.bays.size() else a.variants.size()>b.variants.size())
 var best:Dictionary=candidates[0];var grounds:Dictionary={}
 for id in g.known:
  if (int(g.known[id])&1)!=0 and g._material_labels(id).count(best.ground)==4:grounds[s.tiles+id*4]=true
 if grounds.is_empty():return C.fail("No verified native wing paving.")
 best.ground_offsets=grounds
 return best

## The junction is a native ridge intersection, not a rotated or copied
## area footprint. Find the six-course intersection and its own chimney,
## compatible narrow straight courses, and the genuine widening witness.
static func _narrow_row(s:Dictionary,g:G,p:Vector2i,base:int,east:Array,transparent:int)->Array:
 var row:Array=[]
 for i in 6:
  var r:=_part(s,g,p+Vector2i(i,0),base)
  var h:Array=east[i].height
  if r.is_empty() or r.height!=[h[0],h[2],h[0],h[2]] or r.south>=0 or (r.east>=0)!=(i==5):return []
  if i==5 and r.e!=Vector2i(h[2],h[2]):return []
  if r.void_backing:r.source_cap=r.cap;r.cap=transparent
  row.append(r)
 return row

static func learn_joined(s:Dictionary,family:int)->Dictionary:
 var e:=learn_east(s,family);var n:=learn(s,family)
 if not e.ok or not n.ok:return C.fail("This native roof swatch has no qualified pair of orientations.")
 if e.base!=n.base or e.ground!=n.ground:return C.fail("Native roof wings do not share a proven common base and paving.")
 var g:=G.new(s,T.new(s));var base:int=e.base;var transparent:int=n.end[0].cap
 var candidates:Array=[]
 for x in range(1,int(e.witness.x)-6):
  var y:int=e.witness.y
  # The terminal's width transition must align with the narrow roof.
  if x!=n.witness.x:continue
  var parts:Array=[];var good:=true;var peak:=-1
  for j in 6:
   var row:Array=[]
   for i in 6:
    var r:=_part(s,g,Vector2i(x+i,y+j),base)
    if r.is_empty():good=false;break
    var hx:Array=e.end[i].height;var hy:Array=e.end[j].height
    var a:=[hx[0],hx[2],hx[0],hx[2]];var b:=[hy[0],hy[0],hy[2],hy[2]];var h:Array=[]
    for k in 4:
     if i<3 and j<3:h.append(mini(a[k],b[k]))
     elif i>=3 and j>=3:h.append(maxi(a[k],b[k]))
     elif i<3:h.append(a[k])
     else:h.append(b[k])
    if j==5 and i in [2,3]:
     if r.height.min()!=r.height.max() or r.height[0]<=e.max_height:good=false;break
     if peak<0:peak=r.height[0]
     if r.height[0]!=peak or r.south<0 or (r.east>=0)!=(i==3):good=false;break
     h=[peak,peak,peak,peak]
    elif r.south>=0 or r.east>=0:good=false;break
    if r.height!=h:good=false;break
    if r.void_backing:r.source_cap=r.cap;r.cap=transparent
    row.append(r)
   if not good:break
   parts.append(row)
  if not good or peak<0:continue
  # The first external east course must itself be an ordinary witness.
  var east_next:=_column(s,g,Vector2i(x+6,y),base)
  if not _plain_column(s,east_next,e.end):continue
  var narrow:Array=[];var by_y:Dictionary={}
  for yy in range(y+6,int(n.witness.y)-2):
   var row:=_narrow_row(s,g,Vector2i(x,yy),base,e.end,transparent)
   if row.size()==6:narrow.append(row);by_y[yy]=row
  var transition:int=n.witness.y-3
  if narrow.is_empty() or not by_y.has(transition):continue
  var widening:Array=[]
  for yy in [n.witness.y-2,n.witness.y-1]:
   for vi in n.variants.size():
    if n.variants[vi][0].xy==Vector2i(x,yy):widening.append(vi);break
  if widening.size()!=2:continue
  # Confirm the source narrow-to-wide seam has no unsupported positive
  # wall. Any negative one-sided step is preserved, not called welded.
  var tail:Array=by_y[transition];var head:Array=n.variants[widening[0]]
  for i in 6:
   if tail[i].height[2]>head[i].height[0] or tail[i].height[3]>head[i].height[1]:good=false;break
  if not good:continue
  candidates.append({"ok":true,"joined":true,"base":base,"ground":n.ground,"ground_offsets":n.ground_offsets,"family":family,"max_height":maxi(peak,n.max_height),"junction":parts,"narrow":narrow,"transition":tail,"wide_variants":widening,"east_style":e,"north_style":n,"witness":Vector2i(x,y),"variants":narrow,"transparent_backing":true})
 if candidates.is_empty():return C.fail("No native continuous diagonal ridge, chimney and widening witness for this roof.")
 return candidates[0]
