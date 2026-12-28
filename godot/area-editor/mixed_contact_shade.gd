extends RefCounted
## Exact original floor art pairs: only the wall-facing half changes and
## the actual original shade occurs repeatedly against the same tall edge.
## Receipt stores references, not art; reverify on the user's media.
const C:=preload("res://area_codec.gd")
const W:=preload("res://contact_shade.gd")
const G:=preload("res://native_ground_palette.gd")
const T:=preload("res://native_tiles.gd")
const Protect:=preload("res://room_builder.gd")
const PATH:="res://native-mixed-contact-shade.json"
var rows:Dictionary={}
var verified:Dictionary={}
var ready:=false
const CROSS_PATH:="res://native-mixed-contact-cross.json"
var cross_rows:Dictionary={}
var cross_verified:Dictionary={}
var donor_models:Dictionary={}

func clear()->void:
 verified.clear();cross_verified.clear();donor_models.clear()

func _load()->void:
 if ready:return
 ready=true
 if not FileAccess.file_exists(PATH):return
 var data:Variant=JSON.parse_string(FileAccess.get_file_as_string(PATH))
 if not data is Dictionary or data.get("format","")!="BOF3-MIXED-CONTACT-FULL-1" or not data.get("rows") is Array:return
 for row in data.rows:
  if not row is Dictionary or not row.has_all(["area","source_sha256","base","shade","base_word","shade_word","mask","actual_base_count","actual_contact_count","witness"]):continue
  if not int(row.mask) in [3,5,10,12] or int(row.actual_base_count)<2 or int(row.actual_contact_count)<2:continue
  var key:="%d:%d:%d"%[int(row.area),int(row.base_word),int(row.mask)]
  if not rows.has(key):rows[key]=[]
  rows[key].append(row)
 if not FileAccess.file_exists(CROSS_PATH):return
 var cross:Variant=JSON.parse_string(FileAccess.get_file_as_string(CROSS_PATH))
 if not cross is Dictionary or cross.get("format","")!="BOF3-MIXED-CONTACT-CROSS-1" or not cross.get("rows") is Array:return
 for row in cross.rows:
  if not row is Dictionary or not row.has_all(["area","source_sha256","base","base_word","mask","base_count","base_witness","base_swatch_sha256","donor"]):continue
  if not row.donor is Dictionary or not row.donor.has_all(["area","source_sha256","base","shade","mask","shade_sha"]):continue
  if not int(row.mask) in [3,5,10,12]:continue
  var key:="%d:%d:%d"%[int(row.area),int(row.base_word),int(row.mask)]
  if not cross_rows.has(key):cross_rows[key]=[]
  cross_rows[key].append(row)

static func mask_at(src:Dictionary,p:Vector2i,c:Dictionary)->int:
 var mask:=0
 for d in 4:
  if W._tall_edge(src,p,c,d):mask|=W._mask(G.EDGE_CORNERS[d])
 return mask

static func pixel_proof(base:Image,shade:Image,mask:int)->Dictionary:
 if base==null or shade==null or base.get_size()!=shade.get_size() or base.get_size()!=Vector2i(16,16) or not mask in [3,5,10,12]:return {"ok":false}
 var changed:=0;var far_changed:=0;var max_res:=0.0;var max_inc:=0.0;var alpha_changed:=0
 for y in 16:
  for x in 16:
   var b:=base.get_pixel(x,y);var d:=shade.get_pixel(x,y)
   if b==d:continue
   var corner:=int(x>=8)+2*int(y>=8)
   if not mask&(1<<corner):far_changed+=1
   if b.a!=d.a:alpha_changed+=1
   var v:=Vector3(b.r,b.g,b.b);var w:=Vector3(d.r,d.g,d.b)
   var scale:=clampf(v.dot(w)/maxf(v.length_squared(),0.000001),0,1)
   max_res=maxf(max_res,maxf(absf(w.x-v.x*scale),maxf(absf(w.y-v.y*scale),absf(w.z-v.z*scale))))
   max_inc=maxf(max_inc,maxf(w.x-v.x,maxf(w.y-v.y,w.z-v.z)))
   changed+=1
 return {"ok":far_changed==0 and alpha_changed==0 and max_res<=0.034 and max_inc<=0.004 and changed>=24,"changed":changed,"unchanged":256-changed,"far_changed":far_changed,"max_residual":max_res,"max_increase":max_inc,"alpha_changed":alpha_changed}

func _verify(g:G,row:Dictionary)->Dictionary:
 var src:Dictionary=g.source
 if int(src.area)!=int(row.area) or src.source_sha256!=row.source_sha256:return {}
 var bi:=int(row.base);var si:=int(row.shade);var bw:=int(row.base_word);var sw:=int(row.shade_word);var mask:=int(row.mask)
 var cache_key:="%s:%d:%d:%d"%[src.source_sha256,bi,si,mask]
 if verified.has(cache_key):return verified[cache_key]
 verified[cache_key]={}
 var inventory:=C.Paint.inventory(src)
 if not inventory.has(bi) or not inventory.has(si):return {}
 if src.bundle.decode_u32(int(src.tiles)+bi*4)!=bw or src.bundle.decode_u32(int(src.tiles)+si*4)!=sw:return {}
 if not C.Borrow.validate(src,bw,true) or not C.Borrow.validate(src,sw,true) or C.Borrow.is_marker(bw) or C.Borrow.is_marker(sw) or g.decoder.has_cycle(bw) or g.decoder.has_cycle(sw):return {}
 var witness:=Vector2i(int(row.witness[0]),int(row.witness[1]))
 if witness.x<1 or witness.y<1 or witness.x>=src.width-1 or witness.y>=src.height-1:return {}
 var wc:=C.cell(src,witness.x,witness.y)
 if wc.tile!=si or wc.code!=0 or wc.corners.min()!=wc.corners.max() or mask_at(src,witness,wc)!=mask:return {}
 var bcount:=0;var scount:=0
 for y in range(1,src.height-1):
  for x in range(1,src.width-1):
   var c:=C.cell(src,x,y)
   if c.tile not in [bi,si] or c.code!=0 or c.corners.min()!=c.corners.max():continue
   var m:=mask_at(src,Vector2i(x,y),c)
   if c.tile==bi and m==0:bcount+=1
   if c.tile==si and m==mask:scount+=1
 if bcount!=int(row.actual_base_count) or scount!=int(row.actual_contact_count):return {}
 var base:=g.decoder.floor_texture_word(bw);var shade:=g.decoder.floor_texture_word(sw)
 if base==null or shade==null:return {}
 var proof:=pixel_proof(base.get_image(),shade.get_image(),mask)
 if not proof.ok:return {}
 var result:Dictionary={"tile":si,"word":sw,"proof":proof,"witness":witness,"base_count":bcount,"contact_count":scount}
 verified[cache_key]=result
 return result

func find_local_pair(g:G,tile:int,mask:int)->Dictionary:
 _load()
 if not mask in [3,5,10,12] or not g.known.has(tile):return {}
 var word:int=g.source.bundle.decode_u32(int(g.source.tiles)+4*tile)
 var key:="%d:%d:%d"%[int(g.source.area),word,mask]
 var found:Dictionary={}
 for row:Dictionary in rows.get(key,[]):
  var candidate:=_verify(g,row)
  if candidate.is_empty():continue
  if not found.is_empty() and int(found.word)!=int(candidate.word):return {} # ambiguity is not proof
  found=candidate
 return found


func _verify_cross(g:G,row:Dictionary)->Dictionary:
 var src:Dictionary=g.source
 if int(src.area)!=int(row.area) or src.source_sha256!=row.source_sha256:return {}
 var bw:=int(row.base_word);var bi:=int(row.base);var mask:=int(row.mask);var d:Dictionary=row.donor
 if int(d.mask)!=mask or int(row.base_count)<2:return {}
 var cache_key:String="cross:"+src.media_root+":"+C.sha256(JSON.stringify(row,"",true,true).to_utf8_buffer())
 if cross_verified.has(cache_key):return cross_verified[cache_key]
 if cross_verified.size()>=64:cross_verified.clear()
 cross_verified[cache_key]={}
 if not C.Paint.inventory(src).has(bi) or src.bundle.decode_u32(int(src.tiles)+4*bi)!=bw:return {}
 if not C.Borrow.validate(src,bw,true) or C.Borrow.is_marker(bw) or g.decoder.has_cycle(bw):return {}
 var p:=Vector2i(int(row.base_witness[0]),int(row.base_witness[1]))
 if p.x<1 or p.y<1 or p.x>=src.width-1 or p.y>=src.height-1:return {}
 var c:=C.cell(src,p.x,p.y)
 if c.tile!=bi or c.code!=0 or c.corners.min()!=c.corners.max() or mask_at(src,p,c)!=0:return {}
 var count:=0
 for y in range(1,src.height-1):
  for x in range(1,src.width-1):
   c=C.cell(src,x,y)
   if not c.tile or c.code!=0 or c.corners.min()!=c.corners.max():continue
   if src.bundle.decode_u32(int(src.tiles)+4*int(c.tile))==bw and mask_at(src,Vector2i(x,y),c)==0:count+=1
 if count!=int(row.base_count):return {}
 var area:=int(d.area)
 var key:String=src.media_root+":"+str(area)
 if not donor_models.has(key):
  var donor:=C.read_original(src.media_root,area)
  if not donor.ok or donor.source_sha256!=d.source_sha256:return {}
  if donor_models.size()>=4:donor_models.clear();cross_verified.clear()
  donor_models[key]=G.new(donor,T.new(donor))
 var dg:G=donor_models[key]
 if dg.source.source_sha256!=d.source_sha256:return {}
 var proof:=find_local_pair(dg,int(d.base),mask)
 if proof.is_empty() or int(proof.tile)!=int(d.shade):return {}
 var dbw:int=dg.source.bundle.decode_u32(int(dg.source.tiles)+4*int(d.base))
 var base:=g.decoder.floor_texture_word(bw);var db:=dg.decoder.floor_texture_word(dbw);var shadow:=dg.decoder.floor_texture_word(int(proof.word))
 if base==null or db==null or shadow==null:return {}
 var img:=base.get_image();var donor_img:=db.get_image()
 if img.get_size()!=Vector2i(16,16) or donor_img.get_size()!=img.get_size() or img.get_data()!=donor_img.get_data():return {}
 if C.sha256(img.get_data())!=row.base_swatch_sha256 or C.sha256(shadow.get_image().get_data())!=d.shade_sha:return {}
 var result:=proof.duplicate();result.ground=dg;result.cross=true
 cross_verified[cache_key]=result
 return result

func find_pair(g:G,tile:int,mask:int)->Dictionary:
 var local:=find_local_pair(g,tile,mask)
 if not local.is_empty():return local
 if not mask in [3,5,10,12] or not g.known.has(tile):return {}
 var word:int=g.source.bundle.decode_u32(int(g.source.tiles)+4*tile)
 var key:="%d:%d:%d"%[int(g.source.area),word,mask]
 var found:Dictionary={}
 for row:Dictionary in cross_rows.get(key,[]):
  var candidate:=_verify_cross(g,row)
  if candidate.is_empty():continue
  if not found.is_empty() and (int(found.ground.source.area)!=int(candidate.ground.source.area) or int(found.word)!=int(candidate.word)):return {}
  found=candidate
 return found

static func eligible(doc:Dictionary,layout:Dictionary,p:Vector2i,mask:int)->bool:
 if p.x<1 or p.y<1 or p.x>=int(layout.width)-1 or p.y>=int(layout.height)-1 or not mask in [3,5,10,12]:return false
 var c:=C.cell(layout,p.x,p.y)
 if c.code!=0 or not c.tile or c.corners.min()!=c.corners.max() or Protect._protected(doc,{p:true}):return false
 for placement:Dictionary in doc.composites:
  if placement.template.get("vegetation",false) and maxi(absi(p.x-int(placement.x)),absi(p.y-int(placement.y)))<=1:return false
 return true
