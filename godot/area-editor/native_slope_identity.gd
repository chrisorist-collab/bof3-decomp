extends RefCounted
## Donor profile permission is based on exact 16x16 oriented swatch bytes,
## checked live against source identity and the original witness cell.
## No donor art is synthesized, and ordinary painting retains the local
## descriptor itself; only its permitted slope context is expanded.
const C:=preload("res://area_codec.gd")
const T:=preload("res://native_tiles.gd")
const PATH:="res://native-slope-identity.json"
const QUALIFICATION:="res://native-slope-identity-qualification.json"
static var _loaded:=false
static var _hashes:Dictionary={}
static var _swatches:Dictionary={}
static var _receipts:Dictionary={}
var candidate_mode:=false
var enabled:=true
var _fingerprints:Dictionary={}
var _verified:Dictionary={}
var _donors:Dictionary={}
var _order:Array[int]=[]

static func _load()->void:
 if _loaded:return
 _loaded=true
 if not FileAccess.file_exists(PATH):return
 var data:Variant=JSON.parse_string(FileAccess.get_file_as_string(PATH))
 if not data is Dictionary or data.get("format","")!="BOF3-NATIVE-SLOPE-IDENTITY-1":return
 _hashes=data.source_sha256;_swatches=data.swatches
 if not FileAccess.file_exists(QUALIFICATION):return
 var receipt:Variant=JSON.parse_string(FileAccess.get_file_as_string(QUALIFICATION))
 if not receipt is Dictionary or receipt.get("format","")!="BOF3-NATIVE-SLOPE-IDENTITY-QUALIFICATION-1":return
 for row:Dictionary in receipt.rows:
  if not row.get("geometry_exact",false) or int(row.get("repeat_changes",-1))!=0 or int(row.get("native_recovered",0))<1:continue
  _receipts[Vector2i(int(row.area),int(row.family))]=row.source_sha256

func allowed(primary,family:int)->bool:
 if not enabled:return false
 _load()
 var area:int=primary.source.area
 if _hashes.get(str(area),"")!=primary.source.source_sha256:return false
 return candidate_mode or _receipts.get(Vector2i(area,family),"")==primary.source.source_sha256

func fingerprint(pixels:PackedByteArray)->String:
 var h:=HashingContext.new();h.start(HashingContext.HASH_SHA256);h.update(pixels);return h.finish().hex_encode()

func _source(primary,area:int)->Dictionary:
 if area==int(primary.source.area):return {"source":primary.source,"decoder":primary.decoder}
 if _donors.has(area):return _donors[area]
 var s:=C.read_original(primary.source.media_root,area)
 if not s.ok or _hashes.get(str(area),"")!=s.source_sha256:return {}
 # Keep at most four live donor decoders. Verified identity/profile
 # receipts can be reused without retaining the full donor map in RAM.
 if _order.size()>=4:_donors.erase(_order.pop_front())
 var row:Dictionary={"source":s,"decoder":T.new(s)}
 _donors[area]=row;_order.append(area);return row

func witness(primary,row:Dictionary,profile:String,family:int)->Dictionary:
 if not allowed(primary,family) or profile.ends_with(":0,0,0,0"):return {}
 if row.has("area") and int(row.area)!=int(primary.source.area):return {}
 var word:int=row.get("word",0)
 var tile:int=row.get("floor",row.get("tile",-1))
 if tile<1 or primary.decoder.has_cycle(word) or not C.Borrow.validate(primary.source,word,true) or C.Borrow.is_marker(word):return {}
 var cache_key:="%d:%s"%[word,profile]
 if _verified.has(cache_key):return _verified[cache_key]
 if not _fingerprints.has(word):
  var texture:Texture2D=primary.decoder.swatch(tile)
  if texture==null:return {}
  _fingerprints[word]=fingerprint(texture.get_image().get_data())
 var fp:String=_fingerprints[word]
 var info:Array=_swatches.get(fp,{}).get(profile,[])
 var result:Dictionary={}
 if info.size()==4:
  result=_verify(primary,tile,fp,profile,info)
 _verified[cache_key]=result
 return result

func _verify(primary,tile:int,fp:String,profile:String,info:Array)->Dictionary:
 var area:int=info[0];var d:=_source(primary,area)
 if d.is_empty():return {}
 var s:Dictionary=d.source;var bytes:PackedByteArray=s.bundle
 var offset:int=info[1];var cell:int=info[2]
 var w:int=s.width;var h:int=s.height
 if cell<0 or cell>=w*h or offset<int(s.tiles) or (offset-int(s.tiles))%4!=0 or offset+4>bytes.size():return {}
 var p:=Vector2i(cell%w,cell/w);var observed_tile:int=primary._native_tile(bytes,w,p)
 if int(s.tiles)+4*observed_tile!=offset:return {}
 var code:int=bytes[int(s.code)+cell]
 if primary.slope_profile_key(bytes,w,p,code)!=profile:return {}
 var word:int=bytes.decode_u32(offset)
 if not C.Borrow.validate(s,word,true) or C.Borrow.is_marker(word) or d.decoder.has_cycle(word):return {}
 var a:Texture2D=primary.decoder.swatch(tile);var b:Texture2D=d.decoder.swatch(observed_tile)
 if a==null or b==null:return {}
 var local:PackedByteArray=a.get_image().get_data()
 if local!=b.get_image().get_data() or fingerprint(local)!=fp:return {}
 return {"area":area,"offset":offset,"source_sha256":s.source_sha256,"profile":profile,"count":int(info[3]),"swatch_sha256":fp}
