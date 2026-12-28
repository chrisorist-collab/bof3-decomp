extends RefCounted
## Runtime preparation verifies the exact original source shapes without
## depending on the standalone editor's full material-family analysis.
const C:=preload("res://area_codec.gd")
const T:=preload("res://native_tiles.gd")
const M:=preload("res://native_blend_shape.gd")
const J:=preload("res://native_triple_join.gd")
const EVIDENCE:="res://native-cross-material-mask-evidence.json"
const CATEGORY:=0x40000001
const EXT_BYTES:=44
const TRIPLE_BYTES:=120
const TRIPLE_CATEGORY:=0x60000001
static var _media:=""
static var _sources:Dictionary={}
static var _proofs:Dictionary={}
static var _variants:Dictionary={}
static var _histograms:Dictionary={}
static var _art:Dictionary={}
static var _receipts:Dictionary={}
static func reset(media:String)->void:
 if _media==media:return
 _media=media;_sources.clear();_proofs.clear();_variants.clear();_histograms.clear();_art.clear();_receipts.clear()
static func donor(media:String,area:int)->Dictionary:
 reset(media)
 if not _sources.has(area):
  if _sources.size()>=16:_sources.erase(_sources.keys()[0])
  var s:=C.read_original(media,area)
  if not s.ok:return {}
  _sources[area]={"source":s,"decoder":T.new(s),"inventory":C.Paint.inventory(s)}
 return _sources[area]
static func sha(v:Variant)->bool:
 return v is String and v.length()==64 and v.is_valid_hex_number(false)
static func plain_ref(r:Dictionary)->Dictionary:
 return {"area":int(r.area),"offset":int(r.offset),"source_sha256":str(r.source_sha256)}
static func valid_ref(r:Dictionary)->bool:
 return r.has_all(["area","offset","source_sha256"]) and C.integer(r.area,0,199) and C.integer(r.offset,0,C.MAX_MAP_BYTES-4) and sha(r.source_sha256)
static func shape_valid(row:Variant)->bool:
 return row is Array and row.size()==6 and C.integer(row[0],0,199) and C.integer(row[1],0,C.MAX_MAP_BYTES-4) and sha(row[2]) and C.integer(row[3],0,3) and C.integer(row[4],0,1) and C.integer(row[5],0,1)
static func shape_record_valid(v:Variant)->bool:
 if not v is Dictionary or v.size()!=7 or not v.has_all(["area","offset","source_sha256","mask","shapes","turn","format"]) or v.format!="opaque-native-1" or not valid_ref(v):return false
 if not C.integer(v.mask,1,14) or not C.integer(v.turn,0,3) or not v.shapes is Array or v.shapes.size() not in [1,2]:return false
 return v.shapes.all(func(r):return shape_valid(r))
static func canonical(v:Dictionary)->Dictionary:
 var copy:=v.duplicate(true)
 for k in ["area","offset","mask","turn"]:copy[k]=int(copy[k])
 for i in copy.shapes.size():
  var r:Array=copy.shapes[i]
  copy.shapes[i]=[int(r[0]),int(r[1]),str(r[2]),int(r[3]),int(r[4]),int(r[5])]
 if copy.format=="opaque-native-3":
  copy.third=plain_ref(copy.third)
  for k in ["mask2","divider_mask"]:copy[k]=int(copy[k])
  copy.labels=copy.labels.map(func(v):return int(v))
  for k in ["shapes2","divider_shapes"]:
   for i in copy[k].size():
    var r:Array=copy[k][i]
    copy[k][i]=[int(r[0]),int(r[1]),str(r[2]),int(r[3]),int(r[4]),int(r[5])]
 return copy
static func binary_record(ref:Dictionary,mask:int,shapes:Array)->Dictionary:
 var r:=plain_ref(ref)
 r.merge({"format":"opaque-native-1","mask":mask,"turn":0,"shapes":shapes})
 return r
static func recipe_valid(v:Variant)->bool:
 if shape_record_valid(v):return true
 if not v is Dictionary or v.size()!=13 or not v.has_all(["area","offset","source_sha256","mask","shapes","turn","format","third","mask2","shapes2","divider_mask","divider_shapes","labels"]) or v.format!="opaque-native-3" or not valid_ref(v):return false
 if not v.third is Dictionary or v.third.size()!=3 or not valid_ref(v.third) or plain_ref(v)==plain_ref(v.third):return false
 if not C.integer(v.turn,0,3) or not v.labels is Array or v.labels.size()!=4 or not v.labels.all(func(f):return C.integer(f,0,2)):return false
 var labs:Array=v.labels.map(func(f):return int(f))
 if not [0,1,2].all(func(f):return labs.has(f)):return false
 if not C.integer(v.mask,1,14) or not C.integer(v.mask2,1,14) or int(v.mask)!=J.corner_mask(labs,1) or int(v.mask2)!=J.corner_mask(labs,2):return false
 if not v.shapes is Array or not v.shapes2 is Array or not v.divider_shapes is Array or not C.integer(v.divider_mask,0,14):return false
 if not shape_record_valid(binary_record(v,int(v.mask),v.shapes)) or not shape_record_valid(binary_record(v.third,int(v.mask2),v.shapes2)):return false
 var dm:int=v.divider_mask
 if dm==0:return v.divider_shapes.is_empty()
 return (dm&int(v.mask))==0 and (dm&int(v.mask2))==int(v.mask2) and shape_record_valid(binary_record(v.third,dm,v.divider_shapes))
static func triple_bits(media:String,b:Dictionary)->PackedByteArray:
 if not recipe_valid(b) or b.format!="opaque-native-3":return PackedByteArray()
 var one:=shape_bits(media,binary_record(b,int(b.mask),b.shapes))
 var two:=shape_bits(media,binary_record(b.third,int(b.mask2),b.shapes2))
 var split:=PackedByteArray()
 if int(b.divider_mask)>0:
  split=shape_bits(media,binary_record(b.third,int(b.divider_mask),b.divider_shapes))
  if split.size()!=256:return PackedByteArray()
 return J.join(one,two,b.labels.map(func(f):return int(f)),split)
static func source_art(media:String,r:Dictionary)->Image:
 reset(media)
 if not valid_ref(r):return null
 var d:=donor(media,int(r.area))
 if d.is_empty() or d.source.source_sha256!=r.source_sha256:return null
 var key:=str(r.source_sha256)+":"+str(int(r.offset))
 if _art.has(key):return _art[key]
 var off:int=r.offset;var tile:int=(off-int(d.source.tiles))/4
 if off!=int(d.source.tiles)+4*tile or tile<1 or not (int(d.inventory.get(tile,0))&1) or off+4>d.source.bundle.size():return null
 var word:int=d.source.bundle.decode_u32(off)
 if not C.Borrow.validate(d.source,word,true) or C.Borrow.is_marker(word) or d.decoder.has_cycle(word) or word&0x8f00 or not C.CornerRecipe.flat_witness(d.source,tile):return null
 var tex:Texture2D=d.decoder.floor_texture_word(word)
 if tex==null:return null
 var im:=tex.get_image()
 if im.get_size()!=Vector2i(16,16):return null
 for y in 16:
  for x in 16:
   if im.get_pixel(x,y).a<0.99:return null
 if _art.size()>2048:_art.clear()
 _art[key]=im
 return im
static func _samples(d:Dictionary,offsets:Array)->Dictionary:
 var hist:Dictionary={};var count:=0
 for offset in offsets:
  var off:=int(offset);var id:int=(off-int(d.source.tiles))/4
  if id<1 or off!=int(d.source.tiles)+4*id or not d.inventory.has(id):return {}
  var tex:Texture2D=d.decoder.swatch(id)
  if tex==null:continue
  var im:=tex.get_image()
  if im.get_size()!=Vector2i(16,16):continue
  for y in 16:
   for x in 16:
    var c:=im.get_pixel(x,y)
    if c.a<0.99:continue
    var k:int=c.to_rgba32();hist[k]=int(hist.get(k,0))+1;count+=1
 return {"hist":hist,"count":count}
static func _key(area:int,off:int,digest:String)->String:
 return "%d:%d:%s"%[area,off,digest]
static func _receipt(ref:Array)->Dictionary:
 if _receipts.is_empty():
  var data:Variant=JSON.parse_string(FileAccess.get_file_as_string(EVIDENCE))
  if not data is Dictionary or data.get("format","")!="BOF3-CROSS-MATERIAL-MASK-1":return {}
  for r:Dictionary in data.sources:_receipts[_key(int(r.area),int(r.offset),str(r.mask_sha256))]=r
 return _receipts.get(_key(int(ref[0]),int(ref[1]),str(ref[2])),{})
static func _proof(media:String,ref:Array)->Dictionary:
 var key:=_key(int(ref[0]),int(ref[1]),str(ref[2]))
 if _proofs.has(key):return _proofs[key]
 var r:=_receipt(ref)
 if r.is_empty():return {}
 var d:=donor(media,int(r.area))
 if d.is_empty() or d.source.source_sha256!=r.sha:return {}
 var c:=C.cell(d.source,int(r.witness[0]),int(r.witness[1]))
 if not c.ok or int(c.tile)!=int(r.tile) or c.corners!=[int(r.height),int(r.height),int(r.height),int(r.height)] or c.code!=0:return {}
 if int(r.offset)!=int(d.source.tiles)+4*int(c.tile):return {}
 if not r.has("seed_offsets") or r.seed_offsets.size()!=2:return {}
 var key_hist:="%d:%d:%d"%[int(r.area),int(r.families[0]),int(r.families[1])]
 if not _histograms.has(key_hist):_histograms[key_hist]=[_samples(d,r.seed_offsets[0]),_samples(d,r.seed_offsets[1])]
 var samples:Array=_histograms[key_hist]
 if samples[0].is_empty() or samples[1].is_empty():return {}
 var t:Texture2D=d.decoder.swatch(int(r.tile))
 if t==null:return {}
 var result:=M.extract(t.get_image(),r.labels.map(func(v):return int(v)),int(r.families[1]),samples[0],samples[1])
 if result.is_empty() or C.sha256(result.bits)!=r.mask_sha256 or result.strong<125 or result.unknown>32 or result.corner_counts.min()<12:return {}
 _proofs[key]={"bits":result.bits,"mask":int(r.mask)}
 return _proofs[key]
static func corner_ok(bits:PackedByteArray,mask:int)->bool:
 for k in 4:
  var good:=0
  for y in 4:
   for x in 4:
    var index:=(15-y if k&2 else y)*16+(15-x if k&1 else x)
    good+=int(bits[index]==((mask>>k)&1))
  if good<12:return false
 return true
static func shape_bits(media:String,b:Dictionary)->PackedByteArray:
 reset(media)
 if not shape_record_valid(b):return PackedByteArray()
 var bits:=PackedByteArray();var mask:=0
 for ref in b.shapes:
  var key:=_key(int(ref[0]),int(ref[1]),str(ref[2]))+":"+str(int(ref[3]))+":"+str(int(ref[4]))+":"+str(int(ref[5]))
  if not _variants.has(key):
   var proof:=_proof(media,ref)
   if proof.is_empty():return PackedByteArray()
   # Reconstruct each native orientation only once per actual source.
   for v in M.variants(proof.bits):
    if int(v.turns)==int(ref[3]) and int(v.mirror)==int(ref[4]) and int(v.inverse)==int(ref[5]):
     var transformed:=M.transform_mask(int(proof.mask),v)
     if corner_ok(v.bits,transformed):_variants[key]={"bits":v.bits,"mask":transformed}
     break
  var match_variant:Dictionary=_variants.get(key,{})
  if match_variant.is_empty():return PackedByteArray()
  var transformed:int=match_variant.mask
  if b.shapes.size()==2 and transformed not in [1,2,4,8]:return PackedByteArray()
  mask|=transformed
  if bits.is_empty():bits=match_variant.bits.duplicate()
  else:
   for i in 256:bits[i]=int(bool(bits[i]) or bool(match_variant.bits[i]))
 if mask!=int(b.mask) or (b.shapes.size()==2 and mask not in [6,9]) or not corner_ok(bits,mask):return PackedByteArray()
 return bits
static func valid_source(media:String,r:Dictionary)->bool:
 if not r.has("blend") or not recipe_valid(r.blend) or not valid_ref(r) or int(r.area)==int(r.blend.area):return false
 if source_art(media,r)==null or source_art(media,r.blend)==null:return false
 if r.blend.format=="opaque-native-3":
  return int(r.area)!=int(r.blend.third.area) and source_art(media,r.blend.third)!=null and triple_bits(media,r.blend).size()==256
 return shape_bits(media,r.blend).size()==256
static func image(media:String,r:Dictionary)->Image:
 if not valid_source(media,r):return null
 var im:Image=null
 if r.blend.format=="opaque-native-3":im=J.compose([source_art(media,r),source_art(media,r.blend),source_art(media,r.blend.third)],triple_bits(media,r.blend))
 else:im=M.compose(source_art(media,r),source_art(media,r.blend),shape_bits(media,r.blend))
 if im!=null:
  for i in int(r.blend.turn):im.rotate_90(CLOCKWISE)
 return im
static func extension(media:String,r:Dictionary)->PackedByteArray:
 if not valid_source(media,r):return PackedByteArray()
 if r.blend.format=="opaque-native-3":
  var b:Dictionary=r.blend
  var one:=shape_bits(media,binary_record(b,int(b.mask),b.shapes))
  var two:=shape_bits(media,binary_record(b.third,int(b.mask2),b.shapes2))
  var split:=shape_bits(media,binary_record(b.third,int(b.divider_mask),b.divider_shapes)) if int(b.divider_mask)>0 else PackedByteArray()
  var result:=PackedByteArray();result.resize(TRIPLE_BYTES)
  result.encode_u32(0,int(r.id));result.encode_u32(4,int(b.area));result.encode_u32(8,int(b.offset))
  result.encode_u32(12,int(b.third.area));result.encode_u32(16,int(b.third.offset))
  var labels:=0
  for k in 4:labels|=int(b.labels[k])<<(2*k)
  result.encode_u32(20,labels|(256 if not split.is_empty() else 0))
  for i in 256:
   if one[i]:result[24+i/8]|=1<<(i%8)
   if two[i]:result[56+i/8]|=1<<(i%8)
   if not split.is_empty() and split[i]:result[88+i/8]|=1<<(i%8)
  return result
 var bits:=shape_bits(media,r.blend);var result:=PackedByteArray();result.resize(EXT_BYTES)
 result.encode_u32(0,int(r.id));result.encode_u32(4,int(r.blend.area));result.encode_u32(8,int(r.blend.offset))
 for i in 256:
  if bits[i]:result[12+i/8]|=1<<(i%8)
 return result
