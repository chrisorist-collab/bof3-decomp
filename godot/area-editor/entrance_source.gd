extends RefCounted
## Learn two genuinely adjacent sloped wall bays from user-selected entrance art.
## The source establishes geometry and UV order, not semantic door identity.
const C:=preload("res://area_codec.gd")
const R:=preload("res://scene_records.gd")
const D:=preload("res://composite_document.gd")
const T:=preload("res://native_tiles.gd")

static func _bay(source:Dictionary,x:int,y:int,east:bool)->Dictionary:
 if x<0 or y<0 or x+int(east)>=source.width or y+int(not east)>=source.height:return {}
 var offset:=R.wall_offset(source,x,y,east)
 if offset<0:return {}
 var b:PackedByteArray=source.bundle
 var w:int=source.width;var h:int=source.height
 var a:=R.corner(b,w,h,x,y,1 if east else 2)
 var z:=R.corner(b,w,h,x,y,3)
 var bottom_a:=R.corner(b,w,h,x+int(east),y+int(not east),0)
 var bottom_z:=R.corner(b,w,h,x+int(east),y+int(not east),2 if east else 1)
 if bottom_a!=bottom_z or minf(a,z)<=bottom_a:return {}
 return {"offset":offset,"word":int(b.decode_u32(offset)),"a":int(a),"z":int(z),"base":int(bottom_a)}

static func learn(source:Dictionary,selected:int,full_facade:bool=false)->Dictionary:
 if not source.get("ok",false) or selected<int(source.tiles) or selected+4>source.bundle.size() or (selected-int(source.tiles))%4!=0:return C.fail("Choose a genuine raw native wall link.")
 var decoder:=T.new(source);var groups:Dictionary={};var selected_word:int=source.bundle.decode_u32(selected)
 var exact_groups:Dictionary={}
 for east in [true,false]:
  for y in range(source.height-int(east)-int(not east)):
   for x in range(source.width-1):
    var p:=_bay(source,x,y,east)
    if p.is_empty():continue
    var q:=_bay(source,x+int(not east),y+int(east),east)
    if q.is_empty() or (p.word!=selected_word and q.word!=selected_word):continue
    if p.base!=q.base or p.a!=q.z or p.z!=q.a or p.z<=p.a:continue
    if not C.Borrow.validate(source,p.word,true) or not C.Borrow.validate(source,q.word,true) or decoder.has_cycle(p.word) or decoder.has_cycle(q.word):continue
    # Rotating canonical east-facing bays to the south reverses source X order.
    var low:Dictionary=p if east else q
    var high:Dictionary=q if east else p
    var key:=[low.word,high.word,p.a-p.base,p.z-p.base]
    var row:={"low":p.a-p.base,"peak":p.z-p.base,"east":east,"witness":Vector2i(x,y),"base":p.base,"materials":{"entry_low":D.ref(source,{"category":2,"offset":low.offset},0,0),"entry_high":D.ref(source,{"category":2,"offset":high.offset},0,0)},"count":1}
    if full_facade:
     var axis:=Vector2i.DOWN if east else Vector2i.RIGHT
     var before:=_bay(source,x-axis.x,y-axis.y,east)
     var after:=_bay(source,x+2*axis.x,y+2*axis.y,east)
     if before.is_empty() or after.is_empty():continue
     var outer:int=2*p.a-p.z
     if before.base!=p.base or after.base!=p.base or before.a!=outer or before.z!=p.a or after.a!=q.z or after.z!=outer:continue
     if not C.Borrow.validate(source,before.word,true) or not C.Borrow.validate(source,after.word,true) or decoder.has_cycle(before.word) or decoder.has_cycle(after.word):continue
     var far:Dictionary=before if east else after
     var near:Dictionary=after if east else before
     key.append_array([far.word,near.word])
     row.materials["gable_bay_low"]=D.ref(source,{"category":2,"offset":far.offset},0,0)
     row.materials["gable_bay_high"]=D.ref(source,{"category":2,"offset":near.offset},0,0)
     row.outer_height=outer-p.base
    var group:String=str(key)
    if groups.has(group):groups[group].count+=1
    else:groups[group]=row
    if selected in [p.offset,q.offset]:
     if exact_groups.has(group):exact_groups[group].count+=1
     else:exact_groups[group]=row.duplicate(true)
 if not exact_groups.is_empty():groups=exact_groups
 if groups.is_empty():return C.fail("No complete four-bay gable with matching outer slopes uses this entrance half. Try the two-bay learner instead." if full_facade else "No two adjacent mirrored gable wall bays with a shared ridge and level base use this swatch. Choose a native entrance half.")
 if groups.size()!=1:return C.fail("This wall art has %d different verified gable partners/proportions; select a more specific native wall link or assign the two bays manually."%groups.size())
 var answer:Dictionary=groups.values()[0];answer.ok=true
 return answer
