extends RefCounted
## Independently sized flat floor with native perimeter/threshold caps.
## Existing geometry and triggers are never borrowed.
const C:=preload("res://area_codec.gd")
const S:=preload("res://pattern_border_source.gd")
const T:=preload("res://native_tiles.gd")
const G:=preload("res://native_ground_palette.gd")
const P:=preload("res://pool_builder.gd")

static func footprint(anchor:Vector2i,size:Vector2i,style:Dictionary,threshold:String="")->Dictionary:
 if size.x<4 or size.y<4 or size.x>48 or size.y>48 or size.x%2 or size.y%2:return C.fail("Choose even interior dimensions, 4–48 cells per axis.")
 if not threshold.is_empty() and not style.thresholds.has(threshold):return C.fail("This native source has no verified threshold art in that direction.")
 var cells:Dictionary={};var border:Dictionary={};var threshold_cells:Dictionary={}
 for y in range(-1,size.y+1):
  for x in range(-1,size.x+1):
   var q:=Vector2i(x,y);var k:=S.role(q,size);var tile:int
   if k.is_empty():tile=int(style.field[posmod(x,2)+2*posmod(y,2)])
   else:tile=int(style.trim[k]);border[anchor+q]=true
   cells[anchor+q]=tile
 if not threshold.is_empty():
  var t:Dictionary=style.thresholds[threshold];var length:=size.x if threshold in ["N","S"] else size.y
  var center:=(length-2)/2;var start:=-1;var best:=999
  for i in range(length-1):
   if i%2!=int(t.phase):continue
   if absi(i-center)<best:start=i;best=absi(i-center)
  if start<0:return C.fail("No phase-aligned two-cell threshold fits.")
  for j in 2:
   var p:=anchor+S.side_point(threshold,start+j,size)
   cells[p]=int(t.tiles[j]);threshold_cells[p]=true
 return {"ok":true,"cells":cells,"border":border,"threshold":threshold_cells}

static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,anchor:Vector2i,size:Vector2i,family:int,threshold:String="",replace:bool=false)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open an authored custom AREA200 draft first.")
 var g:=G.new(donor,T.new(donor));var style:=S.learn(g,family)
 if not style.ok:return style
 var plan:=footprint(anchor,size,style,threshold)
 if not plan.ok:return plan
 if P._protected(doc,plan.cells):return C.fail("Floor overlaps an authored object, spawn, interaction or navigation region.")
 for r:Dictionary in doc.get("wall_tiles",[]):
  if plan.cells.has(Vector2i(r.x,r.y)):return C.fail("Floor overlaps an authored wall edge.")
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var l:=C.Blank.layout(doc,source);l.bundle=before.bundle
 var prior:Dictionary={}
 for r:Dictionary in doc.get("borrowed_tiles",[]):prior[Vector2i(r.x,r.y)]=r
 var level:=999
 var batches:Dictionary={}
 for p:Vector2i in plan.cells:
  if p.x<1 or p.y<1 or p.x>=l.width-1 or p.y>=l.height-1:return C.fail("Floor and border must fit inside the editable canvas.")
  var c:=C.cell(l,p.x,p.y)
  if c.corners.min()!=c.corners.max() or (c.tile!=0 and c.code!=0):return C.fail("Floor requires level, open ground with no native actions or collision.")
  if level==999:level=c.corners[0]
  if level!=c.corners[0]:return C.fail("Prepare a single level surface (or empty canvas).")
  var off:int=int(donor.tiles)+4*int(plan.cells[p])
  var r:Dictionary=prior.get(p,{})
  var exact:bool=not r.is_empty() and int(r.area)==int(donor.area) and r.source_sha256==donor.source_sha256 and int(r.offset)==off and not r.has("join") and not r.has("orientation")
  if c.tile!=0 and not exact and not replace:return C.fail("Existing floor would be replaced; enable Replace ordinary level ground if intended.")
  if exact:continue
  if not batches.has(off):batches[off]=[]
  batches[off].append(p)
 var out:=doc.duplicate(true)
 for off:int in batches:
  var points:Array[Vector2i]=[];points.assign(batches[off])
  var result:=C.paint_borrowed_tiles(out,source,points,donor,off)
  if not result.ok:return result
  out=result.document
 var final:=C.materialize(out,source)
 if not final.ok:return final
 l.bundle=final.bundle
 if final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams:return C.fail("Floor would introduce a missing retaining edge or unsafe seam.")
 for p:Vector2i in plan.cells:
  var c:=C.cell(l,p.x,p.y)
  if c.tile==0 or c.corners!=[level,level,level,level] or c.code!=0:return C.fail("Floor cannot preserve open flat terrain at this placement.")
 return {"ok":true,"document":C.Blank.canonical(out),"cells":plan.cells.size(),"border_cells":plan.border.size(),"threshold_cells":plan.threshold.size(),"plan":plan,"style":style,"level":level}
