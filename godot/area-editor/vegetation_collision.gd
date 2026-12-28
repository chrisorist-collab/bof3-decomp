extends RefCounted
## The vegetation record is stored east of the displayed root. Retail root
## code F0..F8 carries interaction identity and width zero. Storage may be
## open or an ordinary blocked cell. Copy only the exact observed ordinary
## collision footprint, not the retail chop/interaction behavior or codes.
const C:=preload("res://area_codec.gd")
const I:=preload("res://asset_inventory.gd")
const F:=preload("res://reference_fidelity.gd")
static func proof(source:Dictionary,offset:int)->Dictionary:
 var f:=I.source_vegetation(source,offset)
 if f.is_empty():return C.fail("Select a verified original vegetation record.")
 var p:Vector2i=f.anchor;var q:Vector2i=f.cell
 if p.x<1 or p.y<1 or q!=p+Vector2i.RIGHT or q.x>=int(source.width)-1 or p.y>=int(source.height)-1:return C.fail("Solid plant needs an interior native anchor and east storage cell.")
 var widths:=F.original_width(source)
 if widths.is_empty():return C.fail("Original plant reach classes are unavailable.")
 var a:=F.value(source,widths,p);var b:=F.value(source,widths,q)
 var op:int=source.bundle[offset+3]&15
 if op<1 or op>9 or a.code!=0xf0+op-1 or a.width!=0 or a.tile==0 or b.tile==0:return C.fail("Source plant has no verified blocked rendered root.")
 var count:=0
 if b.code==0 and b.width>0:count=1
 elif b.code==16 and b.width==0:count=2
 else:return C.fail("Original vegetation storage has a special or unresolved collision class.")
 return {"ok":true,"width":count,"anchor":p,"storage":q,"root_code":a.code,"root_reach":a.width,"storage_code":b.code,"storage_reach":b.width}
static func protect(doc:Dictionary)->Dictionary:
 var guard=load("res://room_builder.gd")
 var placements:Array=doc.get("composites",[])
 for index in placements.size():
  var row:Dictionary=placements[index]
  if not row.template.has("native_vegetation") or not row.template.get("solid",false):continue
  var p:=Vector2i(row.x,row.y)
  var points:Dictionary={p:true,p+Vector2i.RIGHT:true}
  var rest:=doc.duplicate(false);rest.composites=placements.duplicate();rest.composites.remove_at(index)
  if guard._protected(rest,points):return C.fail("Solid native plant root/storage intersects existing scenery, protected navigation or interactions.")
  for other:Dictionary in rest.composites:
   if other.template.get("vegetation",false) and points.has(Vector2i(other.x+1,other.y)):return C.fail("Solid native plant intersects another vegetation storage cell.")
 return {"ok":true}

## Keep conventional palette rows first. Add only another actual record
## when its identical art word has a different observed collision width.
static func palette(source:Dictionary,inventory:Array)->Array:
 var rows:Array=[];var seen:Dictionary={};var known:Dictionary={}
 for r:Dictionary in inventory:
  if int(r.category)!=6:continue
  var q:=proof(source,int(r.offset))
  var row:=r.duplicate();row.name="%s | %d-cell solid"%[r.name,q.width] if q.ok else "%s | visual only"%r.name
  rows.append(row);known[int(r.word)]=true
  if q.ok:seen[str([int(r.word),q.width])]=true
 var R=load("res://scene_records.gd")
 for r:Dictionary in R.scan(source).records:
  if not R.pair_type(int(r.op)) or int(r.end)-int(r.offset)!=4:continue
  var word:int=source.bundle.decode_u32(int(r.offset))
  if not known.has(word):continue
  var q:=proof(source,int(r.offset))
  if not q.ok:continue
  var key:=str([word,q.width])
  if seen.has(key):continue
  var f:=I.source_vegetation(source,int(r.offset))
  f.name="Plant %02X | %d-cell solid"%[int(r.op),q.width]
  rows.append(f);seen[key]=true
 return rows
