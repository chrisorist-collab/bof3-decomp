extends RefCounted
## Parametric terrain flight (not a source traversal/scene stamp).
## The real signed height grid owns the stairs; references supply art.
## Do not synthesize native story step opcodes or pretend runtime qualification.
const C:=preload("res://area_codec.gd")
const Inventory:=preload("res://asset_inventory.gd")
const CompositeNative:=preload("res://composite_native.gd")
const NMesh:=preload("res://native_mesh.gd")
const Cliff:=preload("res://cliff_builder.gd")
const DIRS:=[Vector2i.UP,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.LEFT]

static func corners(low:int,high:int,direction:int)->Array:
 match direction:
  0:return [high,high,low,low]
  1:return [low,high,low,high]
  2:return [low,low,high,high]
  _:return [high,low,high,low]

static func footprint(anchor:Vector2i,s:Dictionary)->Dictionary:
 if int(s.get("flight_count",1))>1:return terrace_footprint(anchor,s)
 var f:Vector2i=DIRS[int(s.direction)];var across:=Vector2i(-f.y,f.x)
 var length:=int(s.length);var width:=int(s.width);var landing:=int(s.landing)
 var result:Dictionary={}
 for row in range(-landing,length+landing):
  for col in range(-int(s.borders),width+int(s.borders)):
   var side:bool=col<0 or col>=width
   var low:int=int(s.base_height)+clampi(row,0,length)*int(s.rise)
   var high:=low
   if row>=0 and row<length:
    if int(s.style)==0:high=low+int(s.rise)
    else:low+=int(s.rise);high=low
   if side:
    if int(s.border_mode)==1:low=int(s.base_height)+length*int(s.rise)+int(s.border_height);high=low
    else:low+=int(s.border_height);high+=int(s.border_height)
   var role:="landing" if row<0 or row>=length else "tread"
   if side:role="border"
   elif role=="tread":
    if row==0:role="tread_first"
    if col==0:role="left_first" if row==0 else "left"
    elif col==width-1:role="right_first" if row==0 else "right"
   result[anchor+f*row+across*col]={"corners":corners(low,high,int(s.direction)),"solid":int(side),"restore":false,"role":role}
 return result

## Independently laid out ascending courtyard terraces. Each flight receives
## its own course roles, with level shared plazas and raised side shoulders.
static func terrace_footprint(anchor:Vector2i,s:Dictionary)->Dictionary:
 var f:Vector2i=DIRS[int(s.direction)];var across:=Vector2i(-f.y,f.x)
 var width:=int(s.width);var length:=int(s.length);var n:=int(s.flight_count)
 var margin:=int(s.terrace_margin);var deck:=int(s.terrace_depth)
 var base:=int(s.base_height);var rise:=int(s.rise)
 var plan:Dictionary={}
 var cursor:=0
 for row in range(-int(s.landing),0):
  for col in range(-margin,width+margin):
   plan[anchor+f*row+across*col]={"corners":corners(base,base,int(s.direction)),"solid":0,"restore":false,"role":"landing"}
 for flight in n:
  var bottom:=base+flight*length*rise;var top:=bottom+length*rise
  for row in length:
   for col in range(-margin,width+margin):
    var side:=col<0 or col>=width
    var solid:=side and int(s.borders)==1 and col in [-1,width] and row==0
    var low:=bottom+row*rise;var high:=low+rise
    if int(s.style)==1:low=high
    var role:="tread_first" if row==0 else "tread"
    if col==0:role="left_first" if row==0 else "left"
    elif col==width-1:role="right_first" if row==0 else "right"
    if side:
     low=top+(int(s.border_height) if solid else 0);high=low;role="border" if solid else "landing"
    plan[anchor+f*(cursor+row)+across*col]={"corners":corners(low,high,int(s.direction)),"solid":int(solid),"restore":false,"role":role}
  cursor+=length
  for row in deck:
   for col in range(-margin,width+margin):
    plan[anchor+f*(cursor+row)+across*col]={"corners":corners(top,top,int(s.direction)),"solid":0,"restore":false,"role":"landing"}
  cursor+=deck
 var apron:=int(s.get("terrace_apron",0))
 if apron>0:
  # Each surrounding stepped band drops only one native flight rise.
  # Leaving the lower entrance intact is essential for the approach.
  var seed:=plan.duplicate(true);var span:=n*apron
  for p:Vector2i in seed:
   if int(seed[p].solid)!=0:continue
   var top:int=seed[p].corners.min()
   if top<=base:continue
   for dy in range(-span,span+1):
    for dx in range(-span,span+1):
     var q:=p+Vector2i(dx,dy)
     if seed.has(q) or Vector2(q-anchor).dot(Vector2(f))<0:continue
     var level:=top-ceili(float(maxi(absi(dx),absi(dy)))/apron)*length*rise
     if level<=base:continue
     if plan.has(q) and int(plan[q].corners[0])>=level:continue
     plan[q]={"corners":corners(level,level,int(s.direction)),"solid":0,"restore":false,"role":"landing"}
 return plan

static func _material(media:String,ref:Dictionary,category:int,donors:Dictionary)->Dictionary:
 if ref.get("category",0)!=category or not ref.has_all(["area","source_sha256","offset"]):return C.fail("Choose the required original floor/wall swatch.")
 var area:int=ref.area
 if not donors.has(area):donors[area]=C.read_original(media,area)
 var donor:Dictionary=donors[area]
 if not donor.get("ok",false) or donor.source_sha256!=ref.source_sha256:return C.fail("Original material source digest does not match.")
 for r in Inventory.build(donor):
  if r.category==category and r.offset==ref.offset and C.Borrow.validate(donor,int(r.word),true):
   return {"ok":true,"source":donor,"offset":int(ref.offset)}
 return C.fail("Material does not refer to a resident original floor or wall descriptor.")

static func apply(doc:Dictionary,source:Dictionary,anchor:Vector2i,s:Dictionary,refs:Dictionary)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Stair construction requires a blank custom AREA200 draft.")
 for key in ["width","length","landing","base_height","rise","direction","style","borders","border_mode","border_height"]:
  if not s.has(key) or not C.integer(s[key],-128,127):return C.fail("Choose whole native height/size values.")
 var width:int=s.width;var length:int=s.length;var landing:int=s.landing;var rise:int=s.rise
 var flights:=int(s.get("flight_count",1));var margin:=int(s.get("terrace_margin",2));var deck:=int(s.get("terrace_depth",4));var apron:=int(s.get("terrace_apron",0))
 if flights<1 or flights>4 or (flights>1 and (margin<1 or margin>8 or deck<1 or deck>12 or apron<0 or apron>4)):return C.fail("Choose 1-4 flights, 1-8 terrace side cells and 1-12 level landing courses.")
 if width<1 or width>8 or length<1 or length>24 or landing<0 or landing>6 or s.style not in [0,1] or s.direction not in [0,1,2,3] or s.borders not in [0,1] or s.border_mode not in [0,1] or s.border_height<0 or s.border_height>16 or rise<1 or rise>(8 if s.style==0 else 2):return C.fail("Use a 1-8 wide flight, 1-24 courses, and native slope rise 1-8 (flat treads rise 1-2).")
 if int(s.base_height)+flights*length*rise+int(s.borders)*int(s.border_height)>127:return C.fail("Flight exceeds signed native height range.")
 var plan:=footprint(anchor,s);var dims:=C.Blank.dimensions(doc,source)
 for p:Vector2i in plan:
  if p.x<1 or p.y<1 or p.x>=dims.x-1 or p.y>=dims.y-1:return C.fail("Flight, landings or side borders exceed the interior canvas.")
 var spawn:Dictionary=doc.get("spawn",{})
 if not spawn.is_empty():
  for y in range(int(spawn.y2)/2,(int(spawn.y2)+1)/2+1):
   for x in range(int(spawn.x2)/2,(int(spawn.x2)+1)/2+1):
    if plan.has(Vector2i(x,y)):return C.fail("Flight intersects the authored spawn footprint.")
 for row in doc.get("interactions",[]):
  if plan.has(Vector2i(row.x,row.y)):return C.fail("Flight intersects an authored interaction.")
 for row in doc.get("source_actor_refs",[])+doc.get("inbound_links",[]):
  var p:=Vector2i(int(row.x2)/2,int(row.y2)/2)
  if plan.has(p) or plan.has(p+Vector2i.RIGHT):return C.fail("Flight intersects an actor or inbound landing.")
 for row in doc.get("new_exits",[]):
  if plan.has(Vector2i(row.x,row.y)):return C.fail("Flight intersects an authored exit.")
 for row in doc.get("source_walk_cells",[]):
  if plan.has(Vector2i(row.x,row.y)):return C.fail("Flight intersects source-owned traversal.")
 if doc.has("source_width_regions"):return C.fail("Use a fresh authored terrain region rather than an exact source-width reconstruction.")
 for placement in doc.get("composites",[]):
  var t:Dictionary=placement.template
  for p:Vector2i in CompositeNative.authored_cells(t):
   if plan.has(Vector2i(placement.x,placement.y)+NMesh.rotate_xy(p,int(t.facing))):return C.fail("Flight intersects an existing object footprint.")
 var donors:Dictionary={};var materials:Dictionary={}
 for role in refs:
  var got:=_material(source.media_root,refs[role],2 if role in ["wall","wall_east"] else 1,donors)
  if not got.ok:return got
  materials[role]=got
 if not materials.has("tread") or not materials.has("wall") or ((landing>0 or flights>1) and not materials.has("landing")):return C.fail("Select tread, retaining wall and landing art.")
 var previous:=C.materialize(doc,source)
 if not previous.ok:return previous
 var candidate:=doc.duplicate(true)
 var batches:Dictionary={}
 for p:Vector2i in plan:
  var role:String=plan[p].role
  if not materials.has(role):
   if role=="left_first" and materials.has("left"):role="left"
   elif role=="right_first" and materials.has("right"):role="right"
   elif role=="border":role="landing" if materials.has("landing") else "tread"
   else:role="tread"
  if not batches.has(role):
   var group:Array[Vector2i]=[];batches[role]=group
  batches[role].append(p)
 for role in batches:
  var mat:Dictionary=materials[role];var cells:Array[Vector2i]=batches[role]
  var painted:=C.paint_borrowed_tiles(candidate,source,cells,mat.source,mat.offset)
  if not painted.ok:return painted
  candidate=painted.document
 var relief:=C.Blank.set_cell_relief_patch(candidate,source,plan,true)
 if not relief.ok:return relief
 candidate=relief.document
 var partial:=C.materialize(candidate,source)
 if not partial.ok:return partial
 var layout:=C.Blank.layout(candidate,source);layout.bundle=partial.bundle
 var refs_by_edge:Dictionary={}
 for row in candidate.get("wall_tiles",[]):refs_by_edge[Vector3i(row.x,row.y,row.side)]=row
 var touched:Dictionary={}
 for p:Vector2i in plan:
  for q in [p,p+Vector2i.LEFT,p+Vector2i.UP]:
   if q.x>=1 and q.y>=1 and q.x<dims.x-1 and q.y<dims.y-1:touched[q]=true
 var painted_edges:=0;var wall:Dictionary=materials.wall
 var exact_edges:=0;var fallback_edges:=0;var fallback_profiles:Dictionary={};var rules_by_side:Dictionary={}
 if flights>1 and bool(s.get("terrace_match_walls",true)):
  for side in [1,2]:
   var chosen:Dictionary=materials.get("wall_east",wall) if side==2 else wall
   rules_by_side[side]=Cliff.learn(chosen.source,chosen.offset)
 for p:Vector2i in touched:
  if not C.cell(layout,p.x,p.y).tile:continue
  for side in [1,2]:
   if not C.Records.edge(partial.bundle,dims.x,dims.y,p.x,p.y,side==2):continue
   var key:=Vector3i(p.x,p.y,side)
   if refs_by_edge.has(key):continue
   var chosen:Dictionary=materials.get("wall_east",wall) if side==2 else wall
   var offset:int=chosen.offset
   if rules_by_side.has(side) and rules_by_side[side].ok:
    var delta:=Cliff.profile(partial.bundle,dims.x,dims.y,p,side)
    var match_offset:=Cliff._choose(rules_by_side[side],Vector3i(side,delta.x,delta.y),-1,p)
    var alternate:int=3-side
    if match_offset<0 and rules_by_side.has(alternate) and rules_by_side[alternate].ok and rules_by_side[alternate].source_sha256==chosen.source.source_sha256:
     match_offset=Cliff._choose(rules_by_side[alternate],Vector3i(side,delta.x,delta.y),-1,p)
    if match_offset>=0:offset=match_offset;exact_edges+=1
    else:
     fallback_edges+=1
     var key_profile:=Vector3i(side,delta.x,delta.y)
     fallback_profiles[key_profile]=int(fallback_profiles.get(key_profile,0))+1
   elif flights>1:fallback_edges+=1
   refs_by_edge[key]={"x":p.x,"y":p.y,"side":side,"area":chosen.source.area,"offset":offset,"source_sha256":chosen.source.source_sha256};painted_edges+=1
 if not refs_by_edge.is_empty():candidate.wall_tiles=refs_by_edge.values()
 var final:=C.materialize(candidate,source)
 if not final.ok:return final
 if final.relief_unsafe_seams>previous.relief_unsafe_seams or final.wall_missing>previous.wall_missing:return C.fail("Flight produced an unqualified uncovered terrain edge; adjust its location.")
 return {"ok":true,"document":C.Blank.canonical(candidate),"bundle":final.bundle,"cells":plan.size(),"edges":painted_edges,"exact_edges":exact_edges,"fallback_edges":fallback_edges,"fallback_profiles":fallback_profiles,"width_table":final.width_table,"rise":flights*length*rise,"plan":plan}