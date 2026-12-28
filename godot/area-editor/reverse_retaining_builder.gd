extends RefCounted
## Original static FT4 walls that exactly cover an uphill north/west edge.
## They are independent source mesh references, not nonexistent tile slots.
const C:=preload("res://area_codec.gd")
const R:=preload("res://scene_records.gd")
const M:=preload("res://native_mesh.gd")
const D:=preload("res://composite_document.gd")
const I:=preload("res://asset_inventory.gd")
const T:=preload("res://native_tiles.gd")
const F:=preload("res://cliff_builder.gd")

static func sig(vertices:Array)->String:
 var rows:Array[String]=[]
 for v in vertices:
  if v is Vector3i:rows.append(str([v.x,v.y,v.z]))
  else:rows.append(str([roundi(v.x*64),roundi(v.y*64),roundi(v.z*16)]))
 rows.sort();return "|".join(rows)

static func edge(layout:Dictionary,p:Vector2i,west:bool)->Dictionary:
 var b:PackedByteArray=layout.bundle;var w:int=layout.width;var h:int=layout.height
 var n:=p-(Vector2i.RIGHT if west else Vector2i.DOWN)
 if p.x<1 or p.y<1 or p.x>=w-1 or p.y>=h-1 or n.x<1 or n.y<1:return {}
 if not b.decode_u16(layout.grid+2*(p.y*w+p.x)) or not b.decode_u16(layout.grid+2*(n.y*w+n.x)):return {}
 var h0:=R.corner(b,w,h,p.x,p.y,0);var h1:=R.corner(b,w,h,p.x,p.y,2 if west else 1)
 var l0:=R.corner(b,w,h,n.x,n.y,1 if west else 2);var l1:=R.corner(b,w,h,n.x,n.y,3)
 if h0<l0 or h1<l1 or h0==l0 and h1==l1:return {}
 var vertices:Array[Vector3]=[Vector3(p.x,p.y,h0),Vector3(p.x+int(not west),p.y+int(west),h1),Vector3(p.x,p.y,l0),Vector3(p.x+int(not west),p.y+int(west),l1)]
 var low:=minf(l0,l1)
 var relative:Array=vertices.map(func(v):return v-Vector3(p.x,p.y,low))
 return {"p":p,"west":west,"heights":[h0,h1,l0,l1],"vertices":vertices,"shape":sig(relative),"low":low,"ground":(R.corner(b,w,h,p.x,p.y,1)+R.corner(b,w,h,p.x,p.y,2))*0.5}

static func learn(donor:Dictionary)->Dictionary:
 if not donor.get("ok",false):return C.fail("Choose an original AREA with source reverse retaining faces.")
 var edges:Dictionary={}
 for y in range(1,int(donor.height)-1):
  for x in range(1,int(donor.width)-1):
   for west in [false,true]:
    var e:=edge(donor,Vector2i(x,y),west)
    if not e.is_empty():edges[sig(e.vertices)]=e
 var inv:=I.build(donor);var by_word:Dictionary={}
 for a in inv:
  if int(a.category)==3:by_word[int(a.word)]=a
 var shapes:Dictionary={};var witnesses:Array=[];var excluded:=0;var index:=M.scene_index(donor)
 for r in R.scan(donor).records:
  if int(r.op)!=0:continue
  for q in R.quads(donor,r):
   var k:=sig(q.vertices)
   if not edges.has(k):continue
   var e:Dictionary=edges[k];var word:int=q.word
   if donor.bundle.decode_u16(r.offset)!=0x4001 or not by_word.has(word) or not C.Borrow.validate(donor,word):excluded+=1;continue
   var ref:={"type":0,"record":r.offset,"quad":q.offset}
   var f:=M.face(donor,ref,index)
   var layout:=M.layout([f],donor)
   if layout.is_empty() or layout.anchor!=e.p or layout.size!=Vector2i.ONE:excluded+=1;continue
   var t:=D.new_document()
   t.name="Native reverse retaining %s AREA%03d"%["west" if e.west else "north",int(donor.area)]
   t.width=1;t.height=1;t.anchor_x=0;t.anchor_y=0;t.collision_width=1;t.collision_height=1;t.solid=false
   t.native_mesh=[ref];t.pieces=[D.ref(donor,by_word[word],0,0)]
   t.elevation=e.low-e.ground
   var witness:={"template":t,"record":r.offset,"quad":q.offset,"cell":e.p,"west":e.west,"heights":e.heights,"shape":e.shape,"word":word,"face":f,"layout":layout}
   if not shapes.has(e.shape):shapes[e.shape]=[]
   shapes[e.shape].append(witness);witnesses.append(witness)
 if witnesses.is_empty():return C.fail("AREA%03d has no exact reusable Always-visible north/west retaining scene face."%int(donor.area))
 return {"ok":true,"area":donor.area,"shapes":shapes,"witnesses":witnesses,"excluded":excluded}

## A positive tile-link FT4 can become a true reverse scene face by
## rotating its intact source mesh 180 degrees around the low-side cell.
## Unlike rare source reverse quads (some are alpha foliage), this mode
## admits only almost-opaque native wall art and exact full-height profiles.
static func learn_links(donor:Dictionary,seed_offset:int=-1)->Dictionary:
 if not donor.get("ok",false):return C.fail("Choose an original AREA wall material.")
 var inventory:=I.build(donor);var by_offset:Dictionary={}
 for a in inventory:
  if int(a.category)==2:by_offset[int(a.offset)]=a
 var allowed:Dictionary={}
 if seed_offset>=0:
  var rules:=F.learn(donor,seed_offset)
  if not rules.ok:return rules
  for group in rules.groups.values():
   for off in group:allowed[off]=true
 var decoder:=T.new(donor);var opacity:Dictionary={};var shapes:Dictionary={};var witnesses:Array=[];var seen:Dictionary={}
 var origin:=Vector2i(4,4)
 for y in range(1,int(donor.height)-1):
  for x in range(1,int(donor.width)-1):
   for side in [1,2]:
    var p:=Vector2i(x,y);var off:=R.wall_offset(donor,x,y,side==2)
    if not by_offset.has(off) or (seed_offset>=0 and not allowed.has(off)):continue
    var word:int=by_offset[off].word
    if not opacity.has(word):
     opacity[word]=false
     if C.Borrow.validate(donor,word):
      var tex:=decoder.texture_word(word,[],0)
      if tex!=null:
       var im:=tex.get_image();var visible:=0
       for j in im.get_height():
        for i in im.get_width():visible+=int(im.get_pixel(i,j).a>0.5)
       opacity[word]=float(visible)/maxi(1,im.get_width()*im.get_height())>=0.95
    if not opacity[word]:continue
    var ref:={"type":3 if side==2 else 2,"x":x,"y":y};var f:=M.face(donor,ref,{})
    if not M.matches(by_offset[off],f,ref):continue
    var layout:=M.layout([f],donor);var west:bool=side==2;var n:=origin-(Vector2i.RIGHT if west else Vector2i.DOWN)
    if layout.is_empty() or layout.size!=Vector2i.ONE:continue
    var q:=M.place_face(f,layout,n,2,0)
    if q.is_empty():continue
    var relative:Array[Vector3i]=[]
    for pt:Vector3i in q.world:relative.append(pt-Vector3i(origin.x*64,origin.y*64,0))
    var shape:=sig(relative);var key:=str([shape,word])
    if seen.has(key):continue
    seen[key]=true
    var t:=D.new_document();t.name="Native rotated retaining %s AREA%03d"%["west" if west else "north",int(donor.area)]
    t.width=1;t.height=1;t.anchor_x=0;t.anchor_y=0;t.collision_width=1;t.collision_height=1;t.solid=false;t.facing=2
    t.native_mesh=[ref];t.pieces=[D.ref(donor,by_offset[off],0,0)]
    var witness:={"template":t,"record":-1,"quad":off,"cell":p,"west":west,"shape":shape,"word":word,"face":f,"layout":layout,"anchor_delta":n-origin,"facing":2}
    if not shapes.has(shape):shapes[shape]=[]
    shapes[shape].append(witness);witnesses.append(witness)
 if witnesses.is_empty():return C.fail("This source has no reusable opaque native wall-link profiles. Choose another wall material.")
 return {"ok":true,"area":donor.area,"shapes":shapes,"witnesses":witnesses,"mode":"links","excluded":0}

static func apply(doc:Dictionary,source:Dictionary,points:Array[Vector2i],donor:Dictionary,learned:Dictionary)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open an authored custom AREA200 draft first.")
 if not learned.get("ok",false):return learned
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var layout:=C.Blank.layout(doc,source);layout.bundle=before.bundle
 var existing:Dictionary={}
 for r in R.scan(layout).records:
  if r.op!=0:continue
  for q in R.quads(layout,r):existing[sig(q.vertices)]=true
 var selected:Dictionary={};var expected:Dictionary={};var placements:Array=[];var unsupported:Array=[];var skipped:=0
 var preferred:Dictionary={}
 if learned.get("mode","")=="links":
  for row in doc.get("wall_tiles",[]):
   if int(row.area)!=int(donor.area) or row.get("suppressed",false):continue
   var key:=Vector2i(int(row.side),int(donor.bundle.decode_u32(int(row.offset))))
   preferred[key]=int(preferred.get(key,0))+1
 for p in points:selected[p]=true
 for p in selected:
  for west in [false,true]:
   var e:=edge(layout,p,west)
   if e.is_empty():continue
   var k:=sig(e.vertices)
   if existing.has(k):skipped+=1;continue
   if not learned.shapes.has(e.shape):
    unsupported.append({"cell":p,"west":west,"heights":e.heights});continue
   var rows:Array=learned.shapes[e.shape]
   var witness:Dictionary=rows[posmod(p.x*17+p.y*31,rows.size())]
   if learned.get("mode","")=="links":
    var side:=2 if west else 1;var best:=0
    for choice in rows:
     var count:int=preferred.get(Vector2i(side,int(choice.word)),0)
     if count>best:best=count;witness=choice
   var t:Dictionary=witness.template.duplicate(true)
   var anchor:Vector2i=p+Vector2i(witness.get("anchor_delta",Vector2i.ZERO))
   var c:=C.cell(layout,anchor.x,anchor.y);var ground:float=(float(c.corners[1])+float(c.corners[2]))*0.5
   t.elevation=e.low-ground
   if t.elevation< -128 or t.elevation>127:return C.fail("Retaining face exceeds native signed placement elevation.")
   var proof:=M.place_face(witness.face,witness.layout,anchor,int(witness.get("facing",0)),e.low)
   if proof.is_empty() or sig(proof.world)!=k:return C.fail("Source face cannot preserve the exact destination edge.")
   placements.append({"x":anchor.x,"y":anchor.y,"template":t})
   expected[k]={"edge":e,"word":witness.word,"record":witness.record,"quad":witness.quad}
 if placements.is_empty():return C.fail("No matching unfilled north/west faces. "+str(unsupported.size())+" unsupported profiles; "+str(skipped)+" already covered.")
 var candidate:=doc.duplicate(true);candidate.composites.append_array(placements)
 var merged:=C.materialize(candidate,source)
 if not merged.ok:return merged
 if merged.wall_missing!=before.wall_missing or merged.relief_unsafe_seams!=before.relief_unsafe_seams or merged.width_table!=before.width_table:return C.fail("Reverse face unexpectedly changes terrain/collision.")
 var final:=C.Blank.layout(candidate,source);final.bundle=merged.bundle
 for p in selected:
  for n in [p,p+Vector2i.UP,p+Vector2i.LEFT]:
   if C.cell(layout,n.x,n.y)!=C.cell(final,n.x,n.y):return C.fail("Reverse face unexpectedly changes native corner or code.")
 var observed:Dictionary={};var words:Dictionary={}
 for m in merged.borrowed:words[int(m.id)]=int(m.word)
 for r in R.scan(final).records:
  if r.op!=0:continue
  for q in R.quads(final,r):
   var key:=sig(q.vertices)
   if expected.has(key):
    var word:int=q.word
    if C.Borrow.is_marker(word):word=int(words.get(word&C.Borrow.ID_MASK,-1))
    if word==int(expected[key].word):observed[key]=true
 if observed.size()!=expected.size():return C.fail("Compiled scene did not preserve every source face and material.")
 return {"ok":true,"document":C.canonical(candidate),"changed":placements.size(),"skipped":skipped,"unsupported":unsupported,"expected":expected}