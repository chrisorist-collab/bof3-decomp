extends RefCounted
## Reference-only diagonal join of two original 16x16 flat native edge
## textures. Inputs share page, palette, lighting, order and blend flags.
## No generated pixels are persisted. The runtime samples the same source
## palette indices into a temporary native texture page.
const Borrow=preload("res://borrowed_material.gd")
const PERMS:=[[0,1,2,3],[2,0,3,1],[3,2,1,0],[1,3,0,2]]
const PIXEL_CORNERS:=[Vector2i(0,0),Vector2i(15,0),Vector2i(0,15),Vector2i(15,15)]
const MATERIAL_MASK:=0xfff8f000
const MAX_SECOND_OFFSET:=0x7fffc

static func whole(v:Variant,lo:int,hi:int)->bool:
 return (v is int or v is float) and v>=lo and v<=hi and float(v)==floorf(float(v))

static func valid_shape(join:Variant)->bool:
 return join is Array and join.size()==4 and whole(join[0],0,MAX_SECOND_OFFSET) and int(join[0])%4==0 and whole(join[1],0,7) and whole(join[2],0,7) and whole(join[3],0,3)

static func key(offset:int,join:Array)->String:
 return "%d:%d:%d:%d:%d"%[offset,int(join[0]),int(join[1]),int(join[2]),int(join[3])]

static func flat_witness(src:Dictionary,tile:int)->bool:
 var b:PackedByteArray=src.bundle;var w:int=src.width;var h:int=src.height
 for y in range(1,h-1):
  for x in range(1,w-1):
   var i:int=y*w+x
   if b.decode_u16(int(src.grid)+2*i)!=tile or b[int(src.code)+i] not in [0,0xc0]:continue
   var z:int=b[48+4*i]
   if b[49+4*i]==z and b[50+4*i]==z and b[51+4*i]==z:
    # No native wall descriptors for this witnessed floor use.
    if b.decode_s8(48+4*(i+w))<b.decode_s8(50+4*i) or b.decode_s8(49+4*(i+w))<b.decode_s8(51+4*i):continue
    if b.decode_s8(48+4*(i+1))<b.decode_s8(49+4*i) or b.decode_s8(50+4*(i+1))<b.decode_s8(51+4*i):continue
    return true
 return false

static func valid_source(src:Dictionary,inventory:Dictionary,decoder,offset:int,join:Array)->bool:
 if not valid_shape(join):return false
 var offsets:=[offset,int(join[0])]
 var words:Array=[]
 for off:int in offsets:
  var tile:int=(off-int(src.tiles))/4
  if off<int(src.tiles) or off+4>src.bundle.size() or off%4!=0 or tile<1 or not (int(inventory.get(tile,0))&1):return false
  if off!=int(src.tiles)+4*tile or not flat_witness(src,tile):return false
  var word:int=src.bundle.decode_u32(off)
  if word&0x8f00 or decoder.has_cycle(word) or not Borrow.validate(src,word,true):return false
  words.append(word)
 if (int(words[0])&MATERIAL_MASK)!=(int(words[1])&MATERIAL_MASK):return false
 return true

static func image(src:Dictionary,decoder,offset:int,join:Array)->Image:
 if not valid_shape(join):return null
 var at:int=int(join[0])
 if offset<0 or offset+4>src.bundle.size() or at<0 or at+4>src.bundle.size():return null
 var first:int=(src.bundle.decode_u32(offset)&~0x70000)|(int(join[1])<<16)
 var second:int=(src.bundle.decode_u32(at)&~0x70000)|(int(join[2])<<16)
 var v:Texture2D=decoder.floor_texture_word(first);var h:Texture2D=decoder.floor_texture_word(second)
 if v==null or h==null:return null
 var vi:=v.get_image();var hi:=h.get_image()
 if vi.get_size()!=Vector2i(16,16) or hi.get_size()!=Vector2i(16,16):return null
 var result:=Image.create(16,16,false,Image.FORMAT_RGBA8)
 for y in 16:
  for x in 16:
   var c:=vi.get_pixel(x,y) if x>=y else hi.get_pixel(x,y)
   if c.a<0.99:return null
   result.set_pixel(x,y,c)
 for _i in int(join[3]):result.rotate_90(CLOCKWISE)
 return result

static func wire_category(join:Array)->int:
 return 0x80000001|(int(join[0])/4)<<8|int(join[1])<<25|int(join[2])<<28
static func wire_offset(offset:int,join:Array)->int:
 return offset|int(join[3])
