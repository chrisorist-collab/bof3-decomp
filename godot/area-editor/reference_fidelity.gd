extends RefCounted
## Read-only collision comparison. Native width is a class bit pattern,
## not a metric. Only compare classes; never infer or widen collision.
static func original_width(s:Dictionary)->PackedByteArray:
 if not s.get("ok",false):return PackedByteArray()
 var found:=PackedByteArray()
 for e in s.get("entries",[]):
  if int(e.type)==0 and int(e.address)==0x80032000:
   if not found.is_empty():return PackedByteArray()
   found=s.archive.slice(e.offset,e.offset+e.size)
 if found.size()<(int(s.width)*int(s.height)+1)/2:return PackedByteArray()
 return found

static func value(s:Dictionary,t:PackedByteArray,p:Vector2i)->Dictionary:
 if not s.get("ok",false) or p.x<0 or p.y<0 or p.x>=int(s.width) or p.y>=int(s.height):return {}
 var i:=p.y*int(s.width)+p.x;var b:PackedByteArray=s.bundle
 return {"code":int(b[int(s.code)+i]),"tile":int(b.decode_u16(int(s.grid)+2*i)),"width":(int(t[i/2]&15) if i&1 else int(t[i/2]>>4)) if t.size()>i/2 else -1}

static func compare(original:Dictionary,draft:Dictionary)->Dictionary:
 if not original.get("ok",false) or not draft.get("ok",false):return {}
 var ot:=original_width(original);var dt:PackedByteArray=draft.get("editor_width_table",PackedByteArray())
 var w:=mini(int(original.width),int(draft.width));var h:=mini(int(original.height),int(draft.height))
 var width_known:=not ot.is_empty() and dt.size()>=(int(draft.width)*int(draft.height)+1)/2
 var r:Dictionary={"same_extent":int(original.width)==int(draft.width) and int(original.height)==int(draft.height),"cells":w*h,"code_same":0,"width_same":0,"width_known":width_known,"border_differences":0,"tile_differences":0,"void_differences":0,"marks":{}}
 for y in h:
  for x in w:
   var pos:=Vector2i(x,y);var a:=value(original,ot,pos);var b:=value(draft,dt,pos)
   var code_diff:=int(a.code)!=int(b.code);var width_diff:=width_known and int(a.width)!=int(b.width)
   if not code_diff:r.code_same+=1
   if width_known and not width_diff:r.width_same+=1
   if not code_diff and not width_diff:continue
   if x==0 or y==0 or x==int(original.width)-1 or y==int(original.height)-1 or x==int(draft.width)-1 or y==int(draft.height)-1:r.border_differences+=1
   elif int(a.tile)>0 or int(b.tile)>0:r.tile_differences+=1
   else:r.void_differences+=1
   r.marks[pos]=Color(1.0,0.58,0.12,0.50) if code_diff else Color(0.18,0.65,1.0,0.50)
 return r
