extends RefCounted
## New user-designed mountain stream. Exact source grade/art combinations
## define selectable segments; the terrain envelope and course are authored.
const C:=preload("res://area_codec.gd")
const W:=preload("res://water_source.gd")
const B:=preload("res://water_builder.gd")
const D:=preload("res://composite_document.gd")
const G:=preload("res://native_ground_palette.gd")
const T:=preload("res://native_tiles.gd")
const CORNERS:=[Vector2i.ZERO,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.ONE]

static func parse(text:String)->Dictionary:
 var segments:Array[Vector2i]=[]
 for token in text.split(";",false):
  var parts:=token.strip_edges().split(":")
  if parts.size()!=2 or not parts[0].strip_edges().is_valid_int() or not parts[1].strip_edges().is_valid_int():return C.fail("Enter length:drop pairs, e.g. 2:0; 1:10; 2:14; 2:0.")
  segments.append(Vector2i(int(parts[0]),int(parts[1])))
 if segments.size()<2 or segments.size()>24:return C.fail("Choose 2-24 source-supported stream segments.")
 return {"ok":true,"segments":segments}

static func plan(style:Dictionary,anchor:Vector2i,segments:Array[Vector2i],upper:int,land:int)->Dictionary:
 if not style.get("ok",false):return style
 if segments.size()<2 or segments.size()>24:return C.fail("Choose 2-24 stream segments.")
 var rows:Array=[];var surface:Array[float]=[float(upper)];var level:=upper;var length:=0
 for seg:Vector2i in segments:
  if seg.x<1 or seg.x>2 or seg.y<0:return C.fail("Use one- or two-cell source-grade segments.")
  var art:Dictionary={}
  if seg.y==0:
   var span:=Vector2i(seg.x,2)
   if not style.flat.planes.has(span):return C.fail("Source lacks that flat water width and length.")
   art=style.flat.planes[span][0]
  else:
   if not style.profiles.has(seg):return C.fail("Unsupported source grade "+str(seg.x)+":"+str(seg.y)+".")
   art=style.profiles[seg].values()[0]
  rows.append({"x":length,"length":seg.x,"drop":seg.y,"low":level-seg.y,"high":level,"art":art})
  for i in range(1,seg.x+1):surface.append(lerpf(float(level),float(level-seg.y),float(i)/seg.x))
  level-=seg.y;length+=seg.x
 if length>36 or level==upper:return C.fail("Use at least one falling segment and up to 36 cells of course.")
 var top:=upper+int(style.flat.bank_rise);var low:=level-int(style.flat.depth)
 if top>127 or low< -128:return C.fail("Source-grade banks or bed exceed the signed native height range.")
 # Feather an independent envelope into the surrounding flat ground. The
 # measured native bank rise is the bound for each outer apron band.
 var depth:int=style.flat.depth;var rise:int=style.flat.bank_rise
 var apron:=maxi(2,ceili(float(maxi(absi(top-land),absi(low-land)))/maxi(1,rise))+1)
 if apron>12:return C.fail("The required feathered apron is too wide; choose a closer base height or shorter cascade.")
 var wet:Dictionary={};var dry:Dictionary={};var patch:Dictionary={}
 var vertices:Dictionary={}
 for y in range(-apron,2+apron+1):
  for x in range(-apron,length+apron+1):
   var cx:=clampi(x,0,length);var cy:=clampi(y,0,2)
   var d:=maxi(absi(x-cx),absi(y-cy));var z:=floori(surface[cx])
   if d==0:
    if y==1 and x>0 and x<length:z-=depth
   else:
    z=roundi(lerpf(float(z+rise),float(land),float(d-1)/float(apron-1)))
   vertices[Vector2i(x,y)]=z
 for y in range(-apron,2+apron):
  for x in range(-apron,length+apron):
   var local:=Vector2i(x,y);var p:=anchor+local;var heights:Array[int]=[]
   for delta:Vector2i in CORNERS:heights.append(int(vertices[local+delta]))
   var water:=x>=0 and x<length and y>=0 and y<2
   if water:wet[p]=true
   else:dry[p]=true
   # Native water and banks stay blocked; mild land apron edges remain open.
   var solid:bool=water or heights.max()-heights.min()>4
   patch[p]={"corners":heights,"solid":int(solid),"restore":false}
 return {"ok":true,"wet":wet,"dry":dry,"patch":patch,"rows":rows,"surface":surface,"length":length,"upper":upper,"lower":level,"apron":apron,"anchor":anchor}

static func _plane(donor:Dictionary,segment:Dictionary,base:float)->Dictionary:
 var d:=D.new_document();d.name="Native mountain stream surface";d.width=1;d.height=1;d.anchor_x=0;d.anchor_y=0
 d.elevation=float(segment.low)-base;d.collision_width=int(segment.length);d.collision_height=2;d.solid=false;d.authored_surface=true
 d.pieces=[D.ref(donor,{"offset":int(segment.art.offset),"category":3},0,0)]
 var h:=int(segment.drop)*16;var span:=int(segment.length)*64
 d.authored_mesh=[[[0,0,h],[span,0,0],[0,128,h],[span,128,0]]]
 return d

static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,family:int,anchor:Vector2i,segments:Array[Vector2i],upper:int)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Use an authored custom AREA200.")
 var style:=W.learn_cascades(donor)
 if not style.ok:return style
 var ground:=G.new(donor,T.new(donor));var relief_style:=ground.relief_style(family)
 if not relief_style.ok:return relief_style
 var original:=C.materialize(doc,source)
 if not original.ok:return original
 var layout:=C.Blank.layout(doc,source);layout.bundle=original.bundle
 var first:=C.cell(layout,anchor.x,anchor.y)
 if not first.ok:return first
 var land:int=first.corners[0]
 var route:=plan(style,anchor,segments,upper,land)
 if not route.ok:return route
 var prepared:=B.validate_prepared(doc,layout,donor,ground,relief_style,route.patch,land)
 if not prepared.ok:return prepared
 var wet_cells:Array[Vector2i]=[];wet_cells.assign(route.wet.keys())
 var painted:=C.paint_borrowed_tiles(doc,source,wet_cells,donor,int(style.flat.bed_offset))
 if not painted.ok:return painted
 var shaped:=C.Blank.set_cell_relief_patch(painted.document,source,route.patch,true)
 if not shaped.ok:return shaped
 var relief:=ground.plan_relief(source,shaped.document,shaped.bundle,route.dry,family,true)
 if not relief.ok:return relief
 var textured:=ground.commit(source,shaped.document,relief)
 if not textured.ok:return textured
 var out:Dictionary=textured.document.duplicate(true)
 var sloped:=0
 for segment:Dictionary in route.rows:
  var p:=anchor+Vector2i(int(segment.x),0)
  var corners:Array=route.patch[p].corners
  var base:float=(float(corners[1])+float(corners[2]))*0.5
  out.composites.append({"x":p.x,"y":p.y,"template":_plane(donor,segment,base)})
  if int(segment.drop)>0:sloped+=1
 var compiled:=C.materialize(out,source)
 if not compiled.ok:return compiled
 if compiled.wall_missing>original.wall_missing or compiled.relief_unsafe_seams>original.relief_unsafe_seams:return C.fail("Stream would introduce invalid or untextured terrain seams.")
 return {"ok":true,"document":C.Blank.canonical(out),"route":route,"cells":route.wet.size(),"banks":route.dry.size(),"planes":route.rows.size(),"slopes":sloped,"bank_exact":relief.matched_steep,"bank_approximate":relief.approximate.size(),"bank_missing":relief.missing.size(),"style":style}
