extends RefCounted
## One atomic terrain-leveling + architectural placement operation. Uses the
## existing native corner sculptor and the original composite compiler.
const C:=preload("res://area_codec.gd")
const S:=preload("res://terrain_sculpt.gd")
const CN:=preload("res://composite_native.gd")
const M:=preload("res://native_mesh.gd")
const Guard:=preload("res://region_construction_clipboard.gd")
const D:=preload("res://composite_document.gd")

static func plan(doc:Dictionary,source:Dictionary,template:Dictionary,anchor:Vector2i,automatic:bool=true,requested:int=0,landing_local:Array[Vector2i]=[])->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Foundation leveling is for authored custom AREA200 drafts.")
 if not template.has("authored_mesh") or template.has("authored_surface"):return C.fail("Select an original architectural construction, not a directional native surface.")
 var valid:=D.validate(template,source.media_root)
 if not valid.ok:return valid
 if requested<-128 or requested>127:return C.fail("Foundation height must fit the signed native corner range.")
 var before:=C.materialize(doc,source)
 if not before.ok:return before
 var old:=C.Blank.layout(doc,source);old.bundle=before.bundle
 var points:Dictionary={anchor:true}
 for p:Vector2i in CN.authored_cells(template):points[anchor+M.rotate_xy(p,int(template.facing))]=true
 var landing:Dictionary={}
 if landing_local.size()>3:return C.fail("The cottage access landing must be no more than three cells.")
 for local:Vector2i in landing_local:
  var p:=anchor+M.rotate_xy(local,int(template.facing))
  if points.has(p) or not [Vector2i.LEFT,Vector2i.RIGHT,Vector2i.UP,Vector2i.DOWN].any(func(step):return points.has(p+step)):return C.fail("Entrance landing must adjoin the actual foundation.")
  landing[p]=true
 var level_points:=points.duplicate();level_points.merge(landing)
 var selected:Array[Vector2i]=[];selected.assign(level_points.keys())
 var heights:Array[int]=[]
 for p in selected:
  if p.x<1 or p.y<1 or p.x>=int(old.width)-1 or p.y>=int(old.height)-1:return C.fail("Foundation crosses the interior border.")
  var cell:=C.cell(old,p.x,p.y)
  if not cell.tile or cell.code!=0:return C.fail("Foundation requires painted open ground; it cannot cover blocked terrain or navigation.")
  if points.has(p):
   for z in cell.corners:heights.append(z)
 var guarded:=Guard.protect(doc,source,level_points)
 if not guarded.ok:return C.fail("Foundation overlaps existing objects, effects, walls or navigation.")
 heights.sort()
 var level:int=heights[heights.size()/2] if automatic else requested
 var levelled:=S.apply(doc,source,selected,S.LEVEL,level,anchor,anchor)
 if not levelled.ok:return levelled
 var candidate:Dictionary=levelled.document
 var material:=C.materialize(candidate,source)
 if not material.ok:return material
 var layout:=C.Blank.layout(candidate,source);layout.bundle=material.bundle
 var changed:Dictionary={}
 for y in range(1,int(old.height)-1):
  for x in range(1,int(old.width)-1):
   var p:=Vector2i(x,y);var a:=C.cell(old,x,y);var b:=C.cell(layout,x,y)
   if a.code!=b.code or bool(a.tile)!=bool(b.tile):return C.fail("Leveling would change an unrelated collision or floor.")
   if a.corners!=b.corners:changed[p]=true
   if level_points.has(p) and b.corners!=[level,level,level,level]:return C.fail("Protected or boundary terrain prevents this exact level; choose a closer height or different anchor.")
 if not changed.is_empty():
  guarded=Guard.protect(doc,source,changed)
  if not guarded.ok:return C.fail("Feathered ground would disturb existing construction, traversal, walls or spawn; choose a closer level.")
 if candidate.get("wall_tiles",[])!=doc.get("wall_tiles",[]) or int(material.wall_missing)>int(before.wall_missing) or int(material.relief_unsafe_seams)>int(before.relief_unsafe_seams):return C.fail("Foundation would disturb retaining faces or introduce unsafe seams.")
 var placed:=C.place_composite(candidate,source,template,anchor.x,anchor.y)
 if not placed.ok:return placed
 var final:=C.materialize(placed.document,source)
 if not final.ok:return final
 if final.wall_missing>before.wall_missing or final.relief_unsafe_seams>before.relief_unsafe_seams:return C.fail("Final construction must preserve wall and relief integrity.")
 return {"ok":true,"document":placed.document,"level":level,"foundation":points,"landing":landing,"changed":changed,"feathered":int(levelled.feathered),"bundle":final.bundle}
