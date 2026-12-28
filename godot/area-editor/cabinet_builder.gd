extends RefCounted
## Native-style modular storage from measured 20-unit drawer/cupboard,
## 12-unit crate, and 8-unit exposed step. Full bodies are independently
## generated; the original native_mesh group is never copied or stamped.
const C:=preload("res://area_codec.gd")
const R:=preload("res://scene_records.gd")
const M:=preload("res://native_mesh.gd")
const D:=preload("res://composite_document.gd")
const A:=preload("res://asset_inventory.gd")
const W:=preload("res://warehouse_builder.gd")
const P:=preload("res://room_builder.gd")
const CG:=preload("res://cargo_builder.gd")
const SW:=preload("res://ship_winch.gd")
const FORMS:=["Alternating drawer / cupboard","Drawer bank","Cupboard bank","Stepped drawer / crate bank","Low crate bank"]
static var cache:Dictionary={}

static func learn(src:Dictionary)->Dictionary:
 if not src.get("ok",false) or src.get("area",-1) not in [0,7]:return C.fail("Select source AREA000 or AREA007 with the measured McNeil storage fixtures.")
 if cache.has(src.source_sha256):return cache[src.source_sha256]
 var inv:Dictionary={}
 for art in A.build(src):inv[Vector2i(art.category,art.offset)]=art
 var roles:Dictionary={};var witnesses:Dictionary={}
 # Four roles on the two-bay cabinet, two on the adjacent low crate,
 # plus exposed eight-unit and 28-unit end panels. The latter has an
 # eight-unit extension below the original room floor; new bodies use
 # only its visible upper 20-unit UV region.
 var config:=[["drawer_top",93,44,1,20,20],["drawer_front",93,44,2,20,0],["cupboard_top",94,44,1,20,20],["cupboard_front",94,44,2,20,0],["crate_top",95,44,1,12,12],["crate_front",95,44,2,12,0],["step",94,44,3,20,12],["side",97,44,3,20,-8]]
 for row in config:
  var name:String=row[0];var pt:=Vector2i(row[1],row[2]);var c:=C.cell(src,pt.x,pt.y)
  if not c.ok or not c.tile or c.code!=16 or c.corners!=[row[4],row[4],row[4],row[4]]:return C.fail("Source storage height profile is not the measured native family.")
  var face:=M.face(src,{"type":row[3],"x":pt.x,"y":pt.y},{})
  if face.is_empty():return C.fail("Missing native storage material face.")
  var vals:Array=face.vertices.map(func(v):return v.z)
  if vals.max()!=row[4] or vals.min()!=row[5]:return C.fail("Source side/front height witness differs.")
  var ref:=W._ref(src,inv,1 if row[3]==1 else 2,face.offset)
  if ref.is_empty():return C.fail("Missing exact original storage material reference.")
  roles[name]=ref;witnesses[name]={"geometry":face,"at":pt,"type":row[3]}
 # Independent duplicate on the other side of the McNeil map.
 for row in [[30,69,"drawer_top","drawer_front"],[31,69,"cupboard_top","cupboard_front"]]:
  for kind in [1,2]:
   var f:=M.face(src,{"type":kind,"x":row[0],"y":row[1]},{})
   if f.is_empty() or int(f.word)!=int(src.bundle.decode_u32(int(roles[row[1+kind]].offset))):return C.fail("The repeated native drawer/cupboard material witness does not agree.")
 var result:={"ok":true,"roles":roles,"witnesses":witnesses,"area":src.area,"source_sha256":src.source_sha256}
 cache[src.source_sha256]=result;return result

static func plan(width:int,form:int,facing:int)->Dictionary:
 if width<1 or width>10 or form<0 or form>=FORMS.size() or facing<0 or facing>3:return C.fail("Choose 1-10 bays, a storage form, and a quarter-turn direction.")
 var bays:Array=[]
 for i in width:
  var role:="drawer"
  if form==0:role="drawer" if i%2==0 else "cupboard"
  elif form==2:role="cupboard"
  elif form==3:role=["drawer","cupboard","crate"][i%3]
  elif form==4:role="crate"
  bays.append({"role":role,"height":12 if role=="crate" else 20})
 return {"ok":true,"width":width,"form":form,"facing":facing,"bays":bays}

static func _add(t:Dictionary,style:Dictionary,role:String,verts:Array,uv:Array,meta:Array)->void:
 var i:int=t.pieces.size();var ref:Dictionary=style.roles[role].duplicate(true);ref.x=i%16;ref.y=int(i/16);t.pieces.append(ref)
 t.authored_mesh.append(verts.map(func(v):return [roundi(v.x*64),roundi(v.y*64),roundi(v.z*16)]))
 t.authored_face_cull.append(not verts.all(func(v):return v.z==verts[0].z));t.authored_uv.append(uv.duplicate())
 meta.append({"role":role,"vertices":verts,"uv":uv})

static func _side_material(h:int,bottom:int)->Dictionary:
 if h==20 and bottom==12:return {"role":"step","uv":[0,0,256,256]}
 if h==12:return {"role":"crate_front","uv":[0,0,256,256]}
 # Crop precisely to the visible 20 of the 28-unit source side panel.
 # Region is normalized to 256. The native below-floor band is omitted.
 return {"role":"side","uv":[0,0,256,roundi(256.0*20.0/28.0)]}

static func build(style:Dictionary,width:int,form:int,facing:int)->Dictionary:
 if not style.get("ok",false):return C.fail("Select a verified storage source first.")
 var p:=plan(width,form,facing)
 if not p.ok:return p
 var t:=D.new_document();t.name=FORMS[form]+" ("+str(width)+" bays)";t.width=16;t.height=8;t.anchor_x=0;t.anchor_y=0;t.collision_width=width;t.collision_height=1;t.facing=facing;t.solid=true;t.authored_mesh=[];t.authored_face_cull=[];t.authored_uv=[]
 var full:=[0,0,256,256];var meta:Array=[]
 for i in width:
  var bay:Dictionary=p.bays[i];var h:int=bay.height;var role:String=bay.role
  # Top and front are exactly the corresponding source unit dimensions.
  _add(t,style,role+"_top",[Vector3(i,0,h),Vector3(i+1,0,h),Vector3(i,1,h),Vector3(i+1,1,h)],full,meta)
  _add(t,style,role+"_front",[Vector3(i,1,h),Vector3(i+1,1,h),Vector3(i,1,0),Vector3(i+1,1,0)],full,meta)
  var back:=_side_material(h,0)
  _add(t,style,back.role,[Vector3(i+1,0,h),Vector3(i,0,h),Vector3(i+1,0,0),Vector3(i,0,0)],back.uv,meta)
  var left:int=0 if i==0 else p.bays[i-1].height
  var right:int=0 if i==width-1 else p.bays[i+1].height
  if left<h:
   var mat:=_side_material(h,left)
   _add(t,style,mat.role,[Vector3(i,0,h),Vector3(i,1,h),Vector3(i,0,left),Vector3(i,1,left)],mat.uv,meta)
  if right<h:
   var mat:=_side_material(h,right)
   _add(t,style,mat.role,[Vector3(i+1,1,h),Vector3(i+1,0,h),Vector3(i+1,1,right),Vector3(i+1,0,right)],mat.uv,meta)
 return {"ok":true,"template":t,"plan":p,"faces":meta}

static func cells(at:Vector2i,width:int,facing:int)->Array[Vector2i]:
 var occupied:Array[Vector2i]=[]
 for i in width:occupied.append(at+M.rotate_xy(Vector2i(i,0),facing))
 return occupied

static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,at:Vector2i,width:int,form:int,facing:int,preserve:bool=true)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open an authored custom AREA200 draft.")
 var style:=learn(donor)
 if not style.ok:return style
 var built:=build(style,width,form,facing)
 if not built.ok:return built
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var l:=C.Blank.layout(doc,source);l.bundle=before.bundle
 var base:=C.cell(l,at.x,at.y)
 if not base.ok or not base.tile:return C.fail("Select level painted ground for storage.")
 var z:int=base.corners[0]
 if z+20>127:return C.fail("Storage exceeds native height range.")
 var occupied:=cells(at,width,facing);var points:Dictionary={};var lo:=at;var hi:=at
 for pt:Vector2i in occupied:points[pt]=true;lo=lo.min(pt);hi=hi.max(pt)
 if P._protected(doc,points):return C.fail("Storage overlaps protected or occupied map objects.")
 var quads:Array=[];var sprites:Dictionary={}
 for r in R.scan(l).records:
  if r.op==39:
   var f:=R.sprite(l,r)
   if not f.is_empty():sprites[Vector2i(floori(f.position.x),floori(f.position.y))]=true
  else:quads.append_array(R.quads(l,r))
 for pt in occupied:
  var c:=C.cell(l,pt.x,pt.y)
  if pt.x<1 or pt.y<1 or pt.x>=l.width-1 or pt.y>=l.height-1 or not c.ok or not c.tile or c.code!=0 or c.corners!=[z,z,z,z] or sprites.has(pt):return C.fail("Storage needs a clear level walkable footprint.")
  var volume:=[Vector3(pt.x+0.01,pt.y+0.01,z),Vector3(pt.x+0.99,pt.y+0.99,z+20)]
  for q in quads:
   if SW._overlap(volume,SW._bounds(q.vertices)):return C.fail("Storage intersects existing scenery.")
 var result:=C.place_composite(doc,source,built.template,at.x,at.y)
 if not result.ok:return result
 var after:=C.materialize(result.document,source)
 if not after.ok:return after
 if after.wall_missing!=before.wall_missing or after.relief_unsafe_seams!=before.relief_unsafe_seams:return C.fail("Storage changed unrelated terrain validation.")
 if preserve and not CG._preserve_paths(before,after,l,Rect2i(lo,hi-lo+Vector2i.ONE)):return C.fail("Storage would split a native walking route.")
 return {"ok":true,"document":result.document,"template":built.template,"plan":built.plan,"faces":built.faces,"cells":occupied,"base":z}
