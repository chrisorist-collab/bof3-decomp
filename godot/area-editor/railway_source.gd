extends RefCounted
## Source-owned two-cell railway material pairing and hillside cross-profile.
## A selected native semantic ground family is the only style seed.
const C:=preload("res://area_codec.gd")
const R:=preload("res://scene_records.gd")
const G:=preload("res://native_ground_palette.gd")
const T:=preload("res://native_tiles.gd")
const A:=preload("res://asset_inventory.gd")
static var cache:Dictionary={}
static func _part(s:Dictionary,p:Vector2i)->Dictionary:
 var c:=C.cell(s,p.x,p.y)
 return {"cap":int(s.tiles)+c.tile*4,"south":R.wall_offset(s,p.x,p.y,false),"east":R.wall_offset(s,p.x,p.y,true),"corners":c.corners,"code":c.code}
static func _row(s:Dictionary,p:Vector2i,g:Variant,family:int)->Dictionary:
 var a:=C.cell(s,p.x,p.y);var b:=C.cell(s,p.x+1,p.y)
 if not a.ok or not b.ok or not a.tile or not b.tile or a.code!=16 or b.code!=16:return {}
 if a.corners.min()!=a.corners.max() or b.corners!=a.corners:return {}
 for c in [a,b]:
  var labels:Array=g._material_labels(c.tile)
  if labels.size()!=4 or not labels.all(func(v):return int(v)==family):return {}
 for at in [p-Vector2i.RIGHT,p+Vector2i(2,0)]:
  var neighbor:=C.cell(s,at.x,at.y)
  if neighbor.ok and neighbor.tile:
   var labels:Array=g._material_labels(neighbor.tile)
   if labels.size()==4 and labels.all(func(v):return int(v)==family):return {}
 if s.bundle.decode_u32(int(s.tiles)+a.tile*4)==s.bundle.decode_u32(int(s.tiles)+b.tile*4):return {}
 return {"pair":Vector2i(a.tile,b.tile),"z":a.corners[0],"parts":[_part(s,p),_part(s,p+Vector2i.RIGHT)]}
static func _cross(s:Dictionary,p:Vector2i,z:int)->Dictionary:
 # Learn each actual cross-slope course until a level shoulder; no
 # baked panel, coordinates, or rows of original world layout retained.
 var parts:Dictionary={};var drop:=0;var west:=0;var east:=0;var grade:=0
 var previous:=z
 for i in range(1,7):
  var q:=p-Vector2i(i,0);var c:=C.cell(s,q.x,q.y)
  if not c.ok or not c.tile or c.code!=16 or c.corners[0]!=c.corners[2] or c.corners[1]!=c.corners[3] or c.corners[1]!=previous:return {}
  if c.corners[0]==c.corners[1]:
   if i<2:return {}
   west=i-1;parts[-i]=_part(s,q);break
  var measured:int=c.corners[0]-c.corners[1]
  if grade==0:grade=measured
  if grade<2 or grade>16 or measured!=grade:return {}
  previous=c.corners[0];parts[-i]=_part(s,q)
 if west==0:return {}
 previous=z
 for i in range(1,7):
  var q:=p+Vector2i(1+i,0);var c:=C.cell(s,q.x,q.y)
  if not c.ok or not c.tile or c.code!=16 or c.corners[0]!=c.corners[2] or c.corners[1]!=c.corners[3]:return {}
  if i==1:
   drop=z-int(c.corners[0])
   if drop<1 or drop>16:return {}
   previous=c.corners[0]
  if c.corners[0]!=previous:return {}
  if c.corners[0]==c.corners[1]:
   if i<2:return {}
   east=i-1;parts[1+i]=_part(s,q);break
  if c.corners[0]-c.corners[1]!=grade:return {}
  previous=c.corners[1];parts[1+i]=_part(s,q)
 if east==0:return {}
 # One additional observed flat grass pad is reusable for user-sized
 # wide shoulders, beyond the transition tile at the slope boundary.
 for i in [-west-2,east+3]:
  var c:=C.cell(s,p.x+i,p.y)
  if c.ok and c.tile and c.code==16 and c.corners.min()==c.corners.max() and c.corners[0]==parts[-west-1 if i<0 else east+2].corners[0]:parts[i]=_part(s,p+Vector2i(i,0))
 var low:int=parts[1+east+1].corners[0]
 var high:int=parts[-west-1].corners[0]
 for key in parts:
  var part:Dictionary=parts[key];var rel:Array=[]
  for value in part.corners:rel.append(int(value)-z)
  part.corners=rel
 return {"parts":parts,"west":west,"east":east,"drop":drop,"grade":grade,"low":low-z,"high":high-z}
static func _trees(s:Dictionary,start:Vector2i,length:int,level:int,low:int,east_courses:int)->Dictionary:
 var groups:Dictionary={}
 for r in R.scan(s).records:
  if not R.pair_type(int(r.op)) or r.y<start.y or r.y>=start.y+length or r.x<start.x+east_courses+3 or r.x>start.x+east_courses+9:continue
  var f:=A.source_vegetation(s,int(r.offset))
  if f.is_empty() or not C.Borrow.validate(s,int(f.preview_word)):continue
  var p:Vector2i=f.anchor;var c:=C.cell(s,p.x,p.y);var e:=C.cell(s,p.x+1,p.y)
  if not c.tile or not e.tile or c.corners!=[level+low,level+low,level+low,level+low] or e.corners!=c.corners:continue
  var key:=int(f.preview_word)
  if not groups.has(key):groups[key]=[]
  groups[key].append({"anchor":p,"ref":f})
 var best:Array=[]
 for rows:Array in groups.values():
  if rows.size()>best.size():best=rows
 if best.size()<4:return {}
 best.sort_custom(func(a,b):return a.anchor.y<b.anchor.y)
 var spacing:int=best[1].anchor.y-best[0].anchor.y
 if spacing<3 or spacing>12:return {}
 var x0:int=best[0].anchor.x-start.x;var x1:int=best[1].anchor.x-start.x
 if abs(x0-x1)>1:return {}
 for i in range(1,best.size()):
  if best[i].anchor.y-best[i-1].anchor.y!=spacing or best[i].anchor.x-start.x!=(x0 if i%2==0 else x1):return {}
 var p:Vector2i=best[0].anchor;var f:Dictionary=best[0].ref
 var shade:Dictionary={}
 for y in range(-1,2):
  for x in range(-1,2):
   var q:=p+Vector2i(x,y);var c:=C.cell(s,q.x,q.y)
   if c.tile and c.corners==[level+low,level+low,level+low,level+low]:shade[Vector2i(x,y)]=int(s.tiles)+c.tile*4
 return {"record":int(f.record),"offset":int(f.offset),"spacing":spacing,"offsets":[x0,x1],"observations":best.size(),"shade":shade,"min_pad":maxi(x0,x1)-east_courses}

static func learn(s:Dictionary,family:int)->Dictionary:
 if not s.get("ok",false):return C.fail("Select an original railway ground material.")
 var cache_key:=str(s.source_sha256)+":"+str(family)
 if cache.has(cache_key):return cache[cache_key]
 var g:=G.new(s,T.new(s));var longest:Array=[];var start:=Vector2i.ZERO
 for x in range(2,s.width-3):
  var run:Array=[];var at:=Vector2i.ZERO
  for y in range(1,s.height-1):
   var p:=Vector2i(x,y);var row:=_row(s,p,g,family)
   if row.is_empty() or (not run.is_empty() and row.z!=run[0].z):
    if run.size()>longest.size():longest=run.duplicate(true);start=at
    run=[]
   if not row.is_empty():
    if run.is_empty():at=p
    run.append(row)
  if run.size()>longest.size():longest=run.duplicate(true);start=at
 if longest.size()<12:
  var fail:=C.fail("No observed long, level two-cell north/south railway in this material. Curves and other grades are not inferred.")
  cache[cache_key]=fail;return fail
 var z:int=longest[0].z
 var counts:Dictionary={}
 for i in range(1,longest.size()-1):
  var pair:Vector2i=longest[i].pair;counts[pair]=int(counts.get(pair,0))+1
 var pairs:=counts.keys();pairs.sort_custom(func(a,b):return counts[a]>counts[b])
 if pairs.size()<2 or int(counts[pairs[0]])<4 or int(counts[pairs[1]])<4:return C.fail("Railway material lacks a verified alternating two-row art sequence.")
 # Find longest uninterrupted period-two sequence rather than assuming
 # a first/last boundary descriptor belongs to the repeating track.
 var best:=0;var first:=-1;var n:=0;var run_start:=0
 for i in range(1,longest.size()-1):
  var pair:Vector2i=longest[i].pair
  if pair not in pairs.slice(0,2):
   n=0;continue
  if n==0:run_start=i;n=1
  elif pair==longest[i-1].pair:run_start=i;n=1
  else:n+=1
  if n>best:best=n;first=run_start
 if best<8:return C.fail("Railway art does not have a repeated alternating native course.")
 var phase_rows:=[longest[first].parts,longest[first+1].parts];var cap_start:Array=longest[0].parts;var cap_end:Array=longest[-1].parts
 var grades:Array=[];var full:Dictionary={}
 for i in range(first,first+best-1):
  var a:=_cross(s,start+Vector2i(0,i),z)
  var b:=_cross(s,start+Vector2i(0,i+1),z)
  if a.is_empty() or b.is_empty() or a.west!=b.west or a.east!=b.east or a.drop!=b.drop or a.grade!=b.grade or a.low!=b.low or a.high!=b.high:continue
  if longest[i].pair==longest[first].pair:grades=[a,b]
  else:grades=[b,a]
  full=a;break
 var start_bank:=_cross(s,start,z);var end_bank:=_cross(s,start+Vector2i(0,longest.size()-1),z)
 var shelf_ok:bool=longest.size()%2==0 and not full.is_empty() and not start_bank.is_empty() and not end_bank.is_empty() and start_bank.west==full.west and end_bank.west==full.west and start_bank.east==full.east and end_bank.east==full.east and start_bank.drop==full.drop and end_bank.drop==full.drop
 if shelf_ok:
  for offset in end_bank.parts:
   var row:Dictionary=end_bank.parts[offset]
   if row.corners.max()+z>0 and row.south<0:shelf_ok=false
  for row in cap_end:
   if row.south<0:shelf_ok=false
  if cap_start[1].east<0 or cap_end[1].east<0 or phase_rows[0][1].east<0 or phase_rows[1][1].east<0:shelf_ok=false
 var result={"ok":true,"area":s.area,"source_sha256":s.source_sha256,"family":family,"z":z,"observations":longest.size(),"alternating_rows":best,"rows":phase_rows,"start":cap_start,"end":cap_end,"shelf":shelf_ok}
 if shelf_ok:
  result.merge({"wide_high":grades[0].parts.has(-full.west-2) and grades[1].parts.has(-full.west-2) and start_bank.parts.has(-full.west-2) and end_bank.parts.has(-full.west-2),"wide_low":grades[0].parts.has(full.east+3) and grades[1].parts.has(full.east+3) and start_bank.parts.has(full.east+3) and end_bank.parts.has(full.east+3),"west":full.west,"east":full.east,"drop":full.drop,"grade":full.grade,"low":full.low,"high":full.high,"bank_rows":[grades[0].parts,grades[1].parts],"bank_start":start_bank.parts,"bank_end":end_bank.parts})
 if shelf_ok:
  result.trees=_trees(s,start,longest.size(),z,int(full.low),int(full.east))
  # Dominant source flat grass art beyond the immediate slope boundary.
  var pads:Dictionary={}
  for i in range(1,longest.size()-1):
   for x in [full.east+3,full.east+4,full.east+5]:
    var q:=start+Vector2i(x,i);var c:=C.cell(s,q.x,q.y)
    if c.ok and c.tile and c.code==16 and c.corners==[z+full.low,z+full.low,z+full.low,z+full.low] and g._material_labels(c.tile).size()==4:
     var off:int=int(s.tiles)+c.tile*4;pads[off]=int(pads.get(off,0))+1
  if not pads.is_empty():
   var keys:=pads.keys();keys.sort_custom(func(a,b):return pads[a]>pads[b]);result.neutral_low=int(keys[0])
 if cache.size()>16:cache.clear()
 cache[cache_key]=result;return result
