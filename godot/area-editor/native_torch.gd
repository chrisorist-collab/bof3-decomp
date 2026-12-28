extends RefCounted
## A native torch is a five-face pedestal and two synchronized crossed
## flame planes in successive original records at the same storage cell.
## Admission requires exact physical contact, resident materials, a native
## solid support footprint and a level walkable perimeter.
const C:=preload("res://area_codec.gd")
const R:=preload("res://scene_records.gd")
const M:=preload("res://native_mesh.gd")
const D:=preload("res://composite_document.gd")
const B:=preload("res://borrowed_material.gd")
const Preview:=preload("res://native_mesh_preview.gd")

static func rows(source:Dictionary,inventory:Array[Dictionary],decoder:RefCounted)->Array[Dictionary]:
 var result:Array[Dictionary]=[]
 var records:Array=R.scan(source).records
 var idx:=M.scene_index(source)
 var signatures:Dictionary={}
 for i in range(1,records.size()):
  var fire:Dictionary=records[i];var base:Dictionary=records[i-1]
  if fire.op!=16 or base.op!=0 or fire.x!=base.x or fire.y!=base.y or fire.offset!=base.end:continue
  if source.bundle.decode_u16(base.offset)!=0x4001 or source.bundle.decode_u16(fire.offset)!=0x4001:continue
  var runs:=R.animation_runs(source,fire);var body:=R.quads(source,base);var flame:=R.quads(source,fire)
  if body.size()!=5 or runs.size()!=2 or flame.size()!=2:continue
  if runs[0].period!=runs[1].period or runs[0].thresholds!=runs[1].thresholds or runs[0].words.size()<2 or runs[1].words.size()!=runs[0].words.size():continue
  var bl:=M.layout(body,source);var fl:=M.layout(flame,source)
  if bl.is_empty() or fl.is_empty() or bl.high.z!=fl.low.z or fl.high.z<=fl.low.z:continue
  # Both planes are truly vertical and crossed, with the same center, base
  # and crown. The support top must contain their shared central axis.
  var a:Array=flame[0].vertices;var b:Array=flame[1].vertices
  if a[0].z!=a[1].z or a[2].z!=a[3].z or b[0].z!=b[1].z or b[2].z!=b[3].z or a[0].z!=b[0].z or a[2].z!=b[2].z:continue
  var ca:Vector3=(a[0]+a[1])*0.5;var cb:Vector3=(b[0]+b[1])*0.5
  if ca!=cb or ca.x<bl.low.x or ca.x>bl.high.x or ca.y<bl.low.y or ca.y>bl.high.y:continue
  if Vector2(a[1].x-a[0].x,a[1].y-a[0].y).dot(Vector2(b[1].x-b[0].x,b[1].y-b[0].y))!=0:continue
  var refs:Array=[];var resolved:Array[Dictionary]=[];var faces:Array=[];var good:=true
  for r in [base,fire]:
   for q in R.quads(source,r):
    var ref:Dictionary={"type":0,"record":int(r.offset),"quad":int(q.offset)}
    var f:=M.face(source,ref,idx);var fragment:Dictionary={}
    for part in inventory:
     if part.category in [3,7] and M.matches(part,f,ref):fragment=part;break
    if fragment.is_empty():good=false;break
    for word in fragment.get("animation",{"words":[f.word]}).words:
     if not B.validate(source,int(word)) or decoder.texture_word(int(word))==null:good=false;break
    if not good:break
    var piece:=D.ref(source,fragment,refs.size(),0)
    refs.append(ref);faces.append(f);resolved.append({"piece":piece,"source":source,"fragment":fragment,"mesh_face":f})
   if not good:break
  if not good or resolved.size()!=7:continue
  var layout:=M.layout(faces,source);var anchor:Vector2i=layout.anchor
  if layout.size!=Vector2i(2,2) or layout.blocked!=[Vector2i.ZERO] or anchor.x<=0 or anchor.y<=0 or anchor.x+1>=source.width-1 or anchor.y+1>=source.height-1:continue
  var ground:=int(layout.low.z)
  for y in 2:
   for x in 2:
    var cell:=C.cell(source,anchor.x+x,anchor.y+y)
    if not cell.ok or not cell.tile or cell.corners!=[ground,ground,ground,ground] or cell.code!=(16 if x==0 and y==0 else 0):good=false
  if not good:continue
  var t:=D.new_document();t.name="AREA%03d Native animated torch (%d,%d)"%[source.area,anchor.x,anchor.y]
  t.width=7;t.height=1;t.anchor_x=0;t.anchor_y=0;t.collision_width=2;t.collision_height=2;t.solid=true;t.native_mesh=refs
  var sig:Array=[]
  for row in resolved:
   t.pieces.append(row.piece)
   var f:Dictionary=row.mesh_face
   sig.append([f.vertices.map(func(v):return v-layout.low),f.word,row.fragment.get("animation",{}).get("words",[])])
  var key:=str(sig)
  if signatures.has(key):continue
  signatures[key]=true
  var preview:=Preview.render(resolved,{int(source.area):decoder},0,112)
  if preview==null:continue
  result.append({"kind":"composite","generated":true,"path":"native-torch:AREA%03d/%d"%[source.area,fire.offset],"name":t.name,"template":t,"thumbnail":preview,"native_kind":"Native animated torch","record":fire.offset,"source_anchor":anchor,"source_condition":0x4001})
 return result
