extends RefCounted
## Derive coherent eave/ridge material pairs and plain side-wall swatches
## from source geometry. No source building footprint or scene mesh is copied.
const E:=preload("res://entrance_source.gd")
const C:=preload("res://area_codec.gd")
const D:=preload("res://composite_document.gd")
const T:=preload("res://native_tiles.gd")

static func _floor(source:Dictionary,p:Vector2i,east:bool,z0:int,z1:int,decoder:T)->Dictionary:
 if p.x<0 or p.y<0 or p.x>=source.width or p.y>=source.height:return {}
 var c:=C.cell(source,p.x,p.y)
 if c.tile==0 or c.corners!=([z0,z0,z1,z1] if east else [z0,z1,z0,z1]):return {}
 var off:int=source.tiles+4*c.tile
 var word:int=source.bundle.decode_u32(off)
 if not C.Borrow.validate(source,word,true) or decoder.has_cycle(word):return {}
 return {"offset":off,"word":word}

static func learn(source:Dictionary,selected:int)->Dictionary:
 var facade:=E.learn(source,selected,true)
 if not facade.ok:return facade
 if facade.count!=1:return C.fail("Several source facade occurrences share this art. Select a uniquely witnessed entrance to learn its roof.")
 var decoder:=T.new(source)
 var axis:=Vector2i.DOWN if facade.east else Vector2i.RIGHT
 var inward:=Vector2i.LEFT if facade.east else Vector2i.UP
 var heights:Array=[facade.outer_height+facade.base,facade.low+facade.base,facade.peak+facade.base,facade.low+facade.base,facade.outer_height+facade.base]
 var roofs:Array=[]
 for i in 4:
  var part:=_floor(source,facade.witness+axis*(i-1),facade.east,heights[i],heights[i+1],decoder)
  if part.is_empty():return C.fail("The four contiguous source roof cells do not match the measured gable slope.")
  roofs.append(part)
 # Verify at least one additional intact pair of inner roof slope cells.
 var repeat_count:=0;var side_samples:Array=[]
 for distance in range(0,8):
  var p:Vector2i=facade.witness+inward*distance
  var r0:=_floor(source,p,facade.east,heights[1],heights[2],decoder)
  var r1:=_floor(source,p+axis,facade.east,heights[2],heights[3],decoder)
  # Bit 30 is a native floor flag, not a new roof texture.
  var inner_match:bool=not r0.is_empty() and not r1.is_empty() and (r0.word&0xbfffffff)==(roofs[1].word&0xbfffffff) and (r1.word&0xbfffffff)==(roofs[2].word&0xbfffffff)
  var outer:=_floor(source,p+2*axis,facade.east,heights[3],heights[4],decoder)
  var outer_match:bool=not outer.is_empty() and (outer.word&0xbfffffff)==(roofs[3].word&0xbfffffff)
  if not inner_match and not outer_match:break
  if inner_match:repeat_count+=1
  var q:Vector2i=p+2*axis
  var wall:=E._bay(source,q.x,q.y,not facade.east)
  if wall.is_empty() or wall.a!=heights[0] or wall.z!=heights[0] or not C.Borrow.validate(source,wall.word,true) or decoder.has_cycle(wall.word):continue
  side_samples.append({"distance":distance,"wall":wall})
 if repeat_count<2:return C.fail("The inner roof courses do not repeat behind this gable.")
 var ordered:Array=roofs if facade.east else [roofs[3],roofs[2],roofs[1],roofs[0]]
 var names:=["roof_shade","ridge_shade","roof_ridge","roof"]
 for i in 4:facade.materials[names[i]]=D.ref(source,{"category":1,"offset":ordered[i].offset},0,0)
 if not facade.east:facade.materials["roof_south"]=facade.materials.roof.duplicate(true)
 facade.roof_repeats=repeat_count
 # Prefer the longest original plain wall spans at the eave height.
 # Dormer walls are taller and explicitly excluded by the measured profile.
 var base:=999
 for row in side_samples:base=mini(base,int(row.wall.base))
 var valid:Array=side_samples.filter(func(row):return int(row.wall.base)==base)
 if valid.is_empty():return C.fail("No level plain wall bay at the source eave height was observed.")
 var unique:Dictionary={}
 for row in valid:unique[row.wall.word]=row.wall.offset
 var main:Dictionary=valid[0].wall
 var alternate:Dictionary={}
 if unique.size()>1:
  # Accept two plain variants only when a repeated alternating sequence
  # is independently witnessed across four contiguous side cells.
  for i in range(valid.size()-3):
   var a:Dictionary=valid[i];var b:Dictionary=valid[i+1];var c:Dictionary=valid[i+2];var d:Dictionary=valid[i+3]
   if d.distance-a.distance==3 and a.wall.word==c.wall.word and b.wall.word==d.wall.word and a.wall.word!=b.wall.word:
    # Anchor alternating art to the original eave adjacent to the gable.
    main=a.wall if a.distance%2==0 else b.wall
    alternate=b.wall if a.distance%2==0 else a.wall
    break
  if alternate.is_empty():return C.fail("Several plain side materials were observed without one verified repeating sequence.")
 var wall_role:="wall_native" if facade.east else "wall_native_south"
 facade.materials[wall_role]=D.ref(source,{"category":2,"offset":main.offset},0,0)
 # Complete the basic kit with a coherent observed wall material. The other
 # gable/side remains an independent plain-wall treatment, not source reconstruction.
 for role in ["wall","side","gable"]:facade.materials[role]=facade.materials[wall_role].duplicate(true)
 if not alternate.is_empty():facade.materials["wall_native_alt"]=D.ref(source,{"category":2,"offset":alternate.offset},0,0)
 facade.side_count=valid.size()
 return facade
