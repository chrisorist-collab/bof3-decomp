extends RefCounted
## The original fixed-camera machine blocks only contain positive
## south/east link faces. For a custom complete solid, rotate the
## corresponding opposite native FT4 180 degrees, preserving UV order.
const C:=preload("res://area_codec.gd")
const R:=preload("res://reverse_retaining_builder.gd")
const M:=preload("res://native_mesh.gd")
const D:=preload("res://composite_document.gd")
const Scene:=preload("res://scene_records.gd")
static var _cache:Dictionary={}

static func _learn(donor:Dictionary)->Dictionary:
 var key:String=donor.source_sha256
 if not _cache.has(key):_cache[key]=R.learn_links(donor)
 return _cache[key]

static func _edge(p:Vector2i,west:bool,base:int,rise:int)->Array[Vector3i]:
 var a:=Vector3i(p.x*64,p.y*64,(base+rise)*16)
 var b:=a+Vector3i(0,64,0) if west else a+Vector3i(64,0,0)
 return [a,b,a-Vector3i(0,0,rise*16),b-Vector3i(0,0,rise*16)]

static func complete(doc:Dictionary,target:Dictionary,donor:Dictionary,plan:Dictionary,anchor:Vector2i,size:Vector2i,base:int,rise:int)->Dictionary:
 if int(doc.get("target_area",-1))!=200:return C.fail("Reverse machine faces require custom AREA200.")
 var learned:=_learn(donor)
 if not learned.ok:return learned
 var before:=C.materialize(doc,target)
 if not before.ok:return before
 var layout:=C.Blank.layout(doc,target);layout.bundle=before.bundle
 var first:=anchor-Vector2i.ONE;var dims:=size+Vector2i(2,2)
 var placements:Array=[];var expected:Dictionary={};var existing:Dictionary={}
 var old_words:Dictionary={}
 for m in before.borrowed:old_words[int(m.id)]=int(m.word)
 for record in Scene.scan(layout).records:
  if int(record.op)!=0:continue
  for q in Scene.quads(layout,record):
   var word:int=q.word
   if C.Borrow.is_marker(word):word=int(old_words.get(word&C.Borrow.ID_MASK,-1))
   existing[R.sig(q.vertices)]=word
 for west in [false,true]:
  var axis:=2 if west else 1
  var length:=dims.y if west else dims.x
  for i in length:
   var p:=first+(Vector2i(0,i) if west else Vector2i(i,0))
   var opposite:=first+(Vector2i(dims.x-1,dims.y-1-i) if west else Vector2i(dims.x-1-i,dims.y-1))
   var part:Dictionary=plan.parts[opposite]
   var off:int=part.east if west else part.south
   if off<0:return C.fail("Opposite source fascia is absent.")
   var word:int=donor.bundle.decode_u32(off)
   var edge:=_edge(p,west,base,rise);var signature:=R.sig(edge)
   var low:=p-(Vector2i.RIGHT if west else Vector2i.DOWN)
   var h:=C.cell(layout,p.x,p.y);var l:=C.cell(layout,low.x,low.y)
   if h.code!=16 or h.corners!=[base+rise,base+rise,base+rise,base+rise] or l.corners!=[base,base,base,base]:return C.fail("Reverse fascia does not match the real high/low edge.")
   if existing.has(signature):
    if int(existing[signature])!=word:return C.fail("An existing reverse face uses different art.")
    expected[signature]=word;continue
   var relative:Array[Vector3i]=[]
   for v:Vector3i in edge:relative.append(v-Vector3i(p.x*64,p.y*64,base*16))
   var candidates:Array=learned.shapes.get(R.sig(relative),[])
   var witness:Dictionary={}
   for w:Dictionary in candidates:
    if bool(w.west)==west and int(w.word)==word:witness=w;break
   if witness.is_empty():return C.fail("Exact opaque opposite native fascia has no matching signed profile.")
   var rotated:=M.place_face(witness.face,witness.layout,low,2,base)
   if rotated.is_empty() or R.sig(rotated.world)!=signature:return C.fail("Opposite native FT4 cannot realize the destination edge.")
   var normal:=Vector2(-float(rotated.world[1].y-rotated.world[0].y),float(rotated.world[1].x-rotated.world[0].x))
   if normal.normalized()!=(Vector2.LEFT if west else Vector2.UP):return C.fail("Rotated source face has an incorrect outward order.")
   # Anchor on the high-side cell so a blank surrounding canvas is valid,
   # a neighboring circuit remains paintable, and the face moves with the
   # machine rather than its low-side ground. Preserve exact ordered FT4
   # vertices and the source reference, no native pixel payload.
   var t:=D.new_document();t.name="Machine reverse fascia "+("west" if west else "north")
   t.width=1;t.height=1;t.anchor_x=0;t.anchor_y=0;t.collision_width=1;t.collision_height=1;t.elevation=-rise;t.solid=false
   t.pieces=[witness.template.pieces[0].duplicate(true)];var coords:Array=[]
   for v:Vector3i in rotated.world:coords.append([v.x-p.x*64,v.y-p.y*64,v.z-base*16])
   t.authored_mesh=[coords];t.authored_face_cull=[true]
   placements.append({"x":p.x,"y":p.y,"template":t});expected[signature]=word
 if expected.size()!=dims.x+dims.y:return C.fail("Incomplete reverse perimeter.")
 if placements.is_empty():return {"ok":true,"document":doc,"faces":expected.size(),"added":0}
 var out:=doc.duplicate(true);out.composites.append_array(placements)
 var compiled:=C.materialize(out,target)
 if not compiled.ok:return compiled
 var n:int=layout.width*layout.height
 if before.bundle.slice(48,48+4*n)!=compiled.bundle.slice(48,48+4*n) or before.bundle.slice(layout.code,layout.code+n)!=compiled.bundle.slice(layout.code,layout.code+n) or before.width_table!=compiled.width_table:return C.fail("Reverse faces unexpectedly change the actual terrain or collision.")
 var final:=C.Blank.layout(out,target);final.bundle=compiled.bundle
 var material:Dictionary={}
 for m in compiled.borrowed:material[int(m.id)]=int(m.word)
 var observed:Dictionary={}
 for record in Scene.scan(final).records:
  if int(record.op)!=0:continue
  for q in Scene.quads(final,record):
   var k:=R.sig(q.vertices)
   if not expected.has(k):continue
   var word:int=q.word
   if C.Borrow.is_marker(word):word=int(material.get(word&C.Borrow.ID_MASK,-1))
   if word!=int(expected[k]) or observed.has(k):return C.fail("Unexpected reverse material or duplicate vertical face.")
   observed[k]=true
 if observed.size()!=expected.size():return C.fail("Compiled scene did not preserve the full reverse perimeter.")
 return {"ok":true,"document":C.Blank.canonical(out),"faces":expected.size(),"added":placements.size()}
