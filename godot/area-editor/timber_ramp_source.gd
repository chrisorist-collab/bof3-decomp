extends RefCounted
## Native ramp grades are learned from paired material roles and welded
## corners, not from an event code or a fixed set of source coordinates.
const C:=preload("res://area_codec.gd")
const G:=preload("res://native_ground_palette.gd")
const T:=preload("res://native_tiles.gd")
const S:=preload("res://timber_source.gd")
const F:=preload("res://cliff_builder.gd")
static func _row(s:Dictionary,g:G,p:Vector2i,family:int)->Dictionary:
 var a:=C.cell(s,p.x,p.y);var b:=C.cell(s,p.x+1,p.y)
 if not a.tile or not b.tile or a.code not in [0,160,161,162,163] or b.code not in [0,160,161,162,163] or a.corners!=b.corners:return {}
 var z:Array=a.corners
 if z[0]!=z[1] or z[2]!=z[3]:return {}
 var pitch:int=z[0]-z[2]
 if pitch<1 or pitch>8:return {}
 var right:=g._material_labels(b.tile);var left:=g._material_labels(a.tile)
 if right.size()!=4 or right.count(family)!=4 or left.size()!=4 or left.has(family) or left.count(left[0])!=4:return {}
 var aa:int=g.tile_art.get(a.tile,-1);var bb:int=g.tile_art.get(b.tile,-1)
 if aa<0 or bb<0:return {}
 for aid in [aa,bb]:
  var color:Vector3=g.arts[aid].mean
  if color.x<=color.z*1.25:return {}
 var part_a:=S._part(s,p);var part_b:=S._part(s,p+Vector2i.RIGHT)
 if not C.Borrow.validate(s,S._word(s,part_a.cap),true) or not C.Borrow.validate(s,S._word(s,part_b.cap),true):return {}
 return {"parts":[part_a,part_b],"high":z[0],"low":z[2],"grade":pitch,"words":Vector2i(S._word(s,part_a.cap),S._word(s,part_b.cap)),"xy":p}
static func _flanks(s:Dictionary,run:Array)->Dictionary:
 var top:int=run[0].high;var low:int=run[-1].low;var height:=top-low;var rows:Array=[]
 for i in run.size():
  var row:Dictionary=run[i];var p:Vector2i=row.xy
  var a:=C.cell(s,p.x-1,p.y);var b:=C.cell(s,p.x+2,p.y)
  if not a.tile or not b.tile or a.code!=16 or b.code!=16 or a.corners!=[top,top,top,top] or b.corners!=a.corners:return {}
  var left:=S._part(s,p+Vector2i.LEFT);var right:=S._part(s,p+Vector2i(2,0))
  if left.e!=Vector2i(top-int(row.high),top-int(row.low)) or left.east<0:return {}
  if not C.Borrow.validate(s,S._word(s,left.cap),true) or not C.Borrow.validate(s,S._word(s,right.cap),true) or not C.Borrow.validate(s,S._word(s,left.east)):return {}
  if i==run.size()-1:
   if left.s!=Vector2i(height,height) or right.s!=Vector2i(height,height) or left.south<0 or right.south<0:return {}
   if not C.Borrow.validate(s,S._word(s,left.south)) or not C.Borrow.validate(s,S._word(s,right.south)):return {}
  rows.append({"left":left,"right":right,"ramp":row.parts})
 var end:Vector2i=run[-1].xy+Vector2i.DOWN;var foot:Array=[]
 for x in 2:
  var cell:=C.cell(s,end.x+x,end.y)
  if not cell.tile or cell.code not in [0,192] or cell.corners!=[low,low,low,low]:return {}
  var part:=S._part(s,end+Vector2i(x,0))
  if not C.Borrow.validate(s,S._word(s,part.cap),true):return {}
  foot.append(part)
 return {"ok":true,"rows":rows,"foot":foot,"witness":run[0].xy,"source_top":top,"source_base":low,"grade":run[0].grade,"height":height,"courses":run.size()}
static func learn(s:Dictionary,family:int)->Dictionary:
 if not s.get("ok",false):return C.fail("Choose a native wooden terrain material.")
 var t:=T.new(s);var g:=G.new(s,t);var rows:Dictionary={};var counts:Dictionary={}
 for y in range(1,int(s.height)-1):
  for x in range(2,int(s.width)-3):
   var p:=Vector2i(x,y);var row:=_row(s,g,p,family)
   if row.is_empty():continue
   rows[p]=row;counts[row.words]=int(counts.get(row.words,0))+1
 var best:Dictionary={};var qualified:=0
 for p:Vector2i in rows:
  var row:Dictionary=rows[p]
  if int(counts[row.words])<3:continue
  var prior:Dictionary=rows.get(p+Vector2i.UP,{})
  if not prior.is_empty() and prior.words==row.words and prior.low==row.high and prior.grade==row.grade:continue
  var run:Array=[row];var q:=p+Vector2i.DOWN
  while rows.has(q) and rows[q].words==row.words and rows[q].grade==row.grade and rows[q].high==run[-1].low:
   run.append(rows[q]);q+=Vector2i.DOWN
  if run.size()<2:continue
  var style:=_flanks(s,run)
  if style.is_empty():continue
  qualified+=1
  if best.is_empty() or style.courses>best.courses:
   best=style;best.paired_observations=counts[row.words]
 if best.is_empty():return C.fail("No repeated northbound timber ramp with measured flanks and lower landing was found in this source.")
 best.qualified_runs=qualified
 return best
