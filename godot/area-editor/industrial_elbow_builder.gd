extends RefCounted
const C:=preload("res://area_codec.gd")
const D:=preload("res://composite_document.gd")
const M:=preload("res://native_mesh.gd")
const S:=preload("res://industrial_elbow_source.gd")
const B:=preload("res://layered_bridge_builder.gd")
static func footprint(anchor:Vector2i,lead:int,facing:int)->Array[Vector2i]:
 var out:Array[Vector2i]=[]
 for y in lead+4:
  for x in (3 if y<=lead else 5):out.append(anchor+M.rotate_xy(Vector2i(x,y),facing))
 return out
static func template(donor:Dictionary,style:Dictionary,lead:int,facing:int)->Dictionary:
 if not style.ok:return style
 if lead<0 or lead+4>32 or lead*4+24>128 or facing<0 or facing>3:return C.fail("The elbow geometry exceeds native composite dimensions or face budget.")
 var t:=D.new_document();t.name="Industrial layered elbow";t.width=16;t.height=8;t.anchor_x=0;t.anchor_y=0;t.facing=facing
 t.collision_width=5;t.collision_height=lead+4;t.authored_mesh=[];t.authored_footprint=[]
 var rise:int=style.rise;var upper:int=rise*16;var lower:int=(rise-int(style.depth))*16
 t.authored_lift={"area":donor.area,"source_sha256":donor.source_sha256,"x":style.witness.x,"y":style.witness.y,"height":rise}
 for p:Vector2i in footprint(Vector2i.ZERO,lead,0):
  t.authored_footprint.append([p.x,p.y])
  var offset:int=style.straight.bays[p.y%2][p.x] if p.y<lead else style.art[p-Vector2i(0,lead)]
  B.add_face(t,donor,offset,[[p.x*64,p.y*64,upper],[(p.x+1)*64,p.y*64,upper],[p.x*64,(p.y+1)*64,upper],[(p.x+1)*64,(p.y+1)*64,upper]])
  if p.x==2 and p.y<=lead:
   var side:int=style.straight.bays[p.y%2][3] if p.y<lead else style.east
   B.add_face(t,donor,side,[[192,(p.y+1)*64,upper],[192,p.y*64,upper],[192,(p.y+1)*64,lower],[192,p.y*64,lower]])
  if p.y==lead+3:
   B.add_face(t,donor,int(style.south[Vector2i(p.x,3)]),[[p.x*64,(p.y+1)*64,upper],[(p.x+1)*64,(p.y+1)*64,upper],[p.x*64,(p.y+1)*64,lower],[(p.x+1)*64,(p.y+1)*64,lower]])
 return {"ok":true,"template":t}
static func apply(doc:Dictionary,source:Dictionary,anchor:Vector2i,donor:Dictionary,lead:int,facing:int)->Dictionary:
 var style:=S.learn(donor);var built:=template(donor,style,lead,facing)
 if not built.ok:return built
 var r:=C.place_composite(doc,source,built.template,anchor.x,anchor.y)
 if r.ok:r.cells=built.template.authored_footprint.size();r.faces=built.template.authored_mesh.size()
 return r
