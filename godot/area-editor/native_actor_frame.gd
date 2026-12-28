extends RefCounted
## Read-only initial static source sprite frame. Never runs actor scripts,
## loads native code, or claims unknown conditional/setup behavior.
const T:=preload("res://native_tiles.gd")
const P:=preload("res://area_program.gd")
const SELECTORS:=[4,3,2,1,0,1,2,3,4,6,2,5,0,5,2,6]
const MIRRORS:=[0,0,0,0,0,1,1,1,0,0,0,0,0,1,1,1]
const SIZES:=[Vector2i(8,8),Vector2i(16,8),Vector2i(24,8),Vector2i(32,8),Vector2i(8,16),Vector2i(16,16),Vector2i(24,16),Vector2i(32,16),Vector2i(8,24),Vector2i(16,24),Vector2i(24,24),Vector2i(32,24),Vector2i(8,32),Vector2i(16,32),Vector2i(24,32),Vector2i(32,32)]
var source:Dictionary
var program:Dictionary
var decoder:T
var defs:Dictionary={}
var scripts:PackedByteArray
var init_error:=""
var cache:Dictionary={}
static func fail(reason:String)->Dictionary:return {"ok":false,"reason":reason}
static func payload(s:Dictionary,address:int)->PackedByteArray:
 for entry:Dictionary in s.entries:
  if entry.type==0 and int(entry.address)==address:
   return s.archive.slice(int(entry.offset),int(entry.offset)+int(entry.size))
 return PackedByteArray()
func _init(s:Dictionary,d:T=null,p:Dictionary={}):
 source=s;program=P.inspect(s) if p.is_empty() else p
 var raw:=payload(s,0x800e3800);scripts=payload(s,0x800d3800)
 if raw.size()<12 or scripts.size()<8:init_error="actor tables unavailable";return
 var count:=raw.decode_u32(0)
 if count<1 or count>255 or 4+count*8>raw.size():init_error="actor definition extent";return
 for i in count:
  var pos:=4+8*i;var id:=raw.decode_u16(pos)
  if defs.has(id):continue # native Area_SceneSelectRecord returns first match
  defs[id]={"id":id,"clut":int(raw[pos+2]),"page":int(raw[pos+4]),"row":int(raw[pos+5]),"mode":int(raw[pos+6]),"section":int(raw[pos+7])}
 var dir:=scripts.decode_u32(0)
 if dir<4 or dir%4!=0 or dir>scripts.size():init_error="actor script directory extent";return
 decoder=d if d!=null else T.new(s)
func resolve(record:Dictionary,context:Dictionary={"searches":{},"clear_searches":true})->Dictionary:
 if not init_error.is_empty():return fail(init_error)
 if not program.get("setup_inventory",{}).get("ok",false) or not record.has_all(["source_address","type","scene_record","facing"]):return fail("opaque setup")
 var kind:int=record.type
 if kind not in [0,1,9]:return fail("other actor type")
 var offset:=int(record.source_address)-int(program.setup)
 var raw:PackedByteArray=program.get("preview_bytes",PackedByteArray())
 var length:int=P.LENGTHS[kind]
 if offset<0 or offset+length>raw.size() or raw[offset]>>4!=kind:return fail("setup record extent")
 var def:Dictionary=defs.get(int(record.scene_record),{})
 if def.is_empty():return fail("no matching scene definition")
 var facing:int=record.facing;var flags:int=raw[offset+(11 if kind==9 else 13)]
 if facing<0 or facing>=SELECTORS.size():return fail("invalid facing")
 if flags&1:return fail("hidden on source spawn")
 if raw[offset+3]&0x80:return fail("semi-transparent source actor")
 if kind==9:
  # Actor_SpawnSearchSpot takes the current save's search-bit value.
  # The editor already exposes explicit search bits as read-only preview.
  var flag:int=raw[offset+8];var searches:Dictionary=context.get("searches",{})
  if not searches.has(flag) and not context.get("clear_searches",false):return fail("unknown search state")
  var searched:=bool(searches.get(flag,false))
  if searched and raw[offset+12]&1:return fail("hidden after search")
  # Native shifts by ACTOR_OPT_NO_SCRIPT_START (enum value 4).
  return frame(def,int(searched),bool(flags&16))
 # Normal actor facing selector: 5/6 may use a runtime selector_context,
 # so do not guess the initial position in those streams.
 var direct:=bool(flags&8)
 var selector:int=facing if direct else SELECTORS[facing]
 var mirror:=bool(flags&16) if direct else bool(MIRRORS[facing])
 if not direct and selector in [5,6]:return fail("context-dependent selector")
 return frame(def,selector,mirror)
func frame(d:Dictionary,selector:int,mirror:bool)->Dictionary:
 var key:=str([d.id,selector,mirror])
 if cache.has(key):return cache[key]
 var result:=_frame(d,selector,mirror)
 if cache.size()>256:cache.clear()
 cache[key]=result
 return result
static func fnv(bytes:PackedByteArray)->int:
 var h:=2166136261
 for b in bytes:h=((h^int(b))*16777619)&0xffffffff
 return h
static func palette_offset(d:Dictionary)->int:
 var mode:int=d.mode;var sel:int=d.clut
 var py:=sel if mode==1 else sel>>(4 if mode==0 else 5-mode)
 var px:=0 if mode==1 else (sel&((1<<(4 if mode==0 else 5-mode))-1))*(16 if mode==0 else 1<<(mode+3))
 return (py*256+px)*2
func _frame(d:Dictionary,selector:int,mirror:bool)->Dictionary:
 var dir:=scripts.decode_u32(0)
 var i:int=d.section
 if i<0 or 4*i>=dir:return fail("script section index")
 var begin:=scripts.decode_u32(4*i);var end:=scripts.decode_u32(4*(i+1)) if 4*(i+1)<dir else scripts.size()
 if begin<dir or end<=begin or end>scripts.size() or begin+2>end:return fail("script section extent")
 var slots:=scripts.decode_u16(begin)
 if slots<2 or slots%2!=0 or begin+slots>end or selector*2>=slots:return fail("script slot extent")
 var start:=begin+scripts.decode_u16(begin+2*selector);var stop:=begin+scripts.decode_u16(begin+2*(selector+1)) if 2*(selector+1)<slots else end
 if start<begin+slots or stop<=start or stop>end or start+4>stop:return fail("script record extent")
 var steps:=int(scripts[start+1]);var tab:=start+2+2*steps
 if steps<1 or tab+2>stop or scripts[start+2]>=128:return fail("initial frame unavailable")
 var selected:=int(scripts[start+3])
 if tab+2*selected+2>stop:return fail("frame selector extent")
 var list:=tab+scripts.decode_u16(tab+2*selected)
 if list<tab+2*(selected+1) or list>=stop:return fail("frame list extent")
 var count:=int(scripts[list])
 if count<1 or count>32 or list+1+count*5>stop:return fail("sprite cell extent")
 if int(d.mode)>4 or int(d.page)>31:return fail("unsupported texture mode/page")
 var cells:Array=[];var bounds:=Rect2i()
 for j in count:
  var at:=list+1+5*j;var size:Vector2i=SIZES[scripts[at]&15];var x:=int(scripts.decode_s8(at+1));var y:=int(scripts.decode_s8(at+2))
  if scripts[at]&0x70:return fail("unknown size flags")
  var pos:=Vector2i(-x-size.x if mirror else x,y)
  cells.append({"pos":pos,"size":size,"u":int(scripts[at+3]),"v":int(scripts[at+4]),"flip":bool(scripts[at]&128)!=mirror})
  bounds=Rect2i(pos,size) if j==0 else bounds.merge(Rect2i(pos,size))
 if bounds.size.x>256 or bounds.size.y>256:return fail("oversize sprite")
 var image:=Image.create(bounds.size.x,bounds.size.y,false,Image.FORMAT_RGBA8);image.fill(Color.TRANSPARENT)
 var visible:=0;var count_pixels:=0
 # Native queue is LIFO within its layer, so draw later cells first.
 for j in range(cells.size()-1,-1,-1):
  var cell:Dictionary=cells[j]
  for y in int(cell.size.y):
   for x in int(cell.size.x):
    var u:int=cell.u+(int(cell.size.x)-1-x if cell.flip else x)
    var v:int=int(d.row)+int(cell.v)+y
    var color:=_pixel(d,u,v)
    if color<0:return fail("source sprite pixels or palette unavailable")
    count_pixels+=1
    if color==0:continue
    visible+=1
    var pos:Vector2i=cell.pos-bounds.position+Vector2i(x,y)
    image.set_pixelv(pos,Color(float(color&31)/31.0,float((color>>5)&31)/31.0,float((color>>10)&31)/31.0,1.0))
 if visible<1:return fail("empty source sprite")
 var pal:=palette_offset(d);var plen:=32 if int(d.mode)==0 else 512
 var full:=pal>=0 and pal+plen<=decoder.palettes.size()
 if full:
  for q in range(pal,pal+plen):
   if not decoder.palette_present[q]:full=false;break
 var cell_hash:=fnv(scripts.slice(list,list+1+count*5));var pal_hash:=fnv(decoder.palettes.slice(pal,pal+plen)) if full else -1
 return {"ok":true,"cell_fnv":cell_hash,"palette_fnv":pal_hash,"image":image,"bounds":bounds,"cells":cells,"source_pixels":count_pixels,"visible":visible,"scene":int(d.id),"script":selector,"mirror":mirror,"frame":selected,"record_offset":start,"frame_offset":list,"delay":int(scripts[start+2]),"def":d}
func _pixel(d:Dictionary,u:int,v:int)->int:
 var eight:=int(d.mode)!=0
 if v<0 or v>=256 or u<0 or u>=256:return -1
 var ppw:=2 if eight else 4
 var x:=int(d.page)%16*64+int(u/ppw);var y:=int(int(d.page)/16)*256+v
 if x<0 or x>=1024 or y<0 or y>=512:return -1
 var at:=y*1024+x
 if not decoder.present[at]:return -1
 var word:=decoder.vram.decode_u16(at*2);var index:=(word>>((u%ppw)*(8 if eight else 4)))&(255 if eight else 15)
 # Palette type CELL=4bit, other types=8bit. CLUT address can span
 # consecutive VRAM rows; require real source palette coverage.
 var a:=palette_offset(d)+2*index
 if a<0 or a+1>=decoder.palettes.size() or not decoder.palette_present[a] or not decoder.palette_present[a+1]:return -1
 return decoder.palettes.decode_u16(a)
