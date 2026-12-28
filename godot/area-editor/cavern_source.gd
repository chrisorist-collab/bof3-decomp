extends RefCounted
## A cave style is learned from connected native floor/steep-rock/dark-cap
## material families. Store only oriented art references and normalized profiles.
const C:=preload("res://area_codec.gd")
const G:=preload("res://native_ground_palette.gd")
const T:=preload("res://native_tiles.gd")
static func learn(donor:Dictionary,family:int)->Dictionary:
 if not donor.get("ok",false):return C.fail("Choose an original cavern ground material.")
 var g:=G.new(donor,T.new(donor));var linked:=g.relief_style(family)
 if not linked.ok:return linked
 var rock:=-1;var rock_n:=0
 for f in linked.families:
  if f==family:continue
  var n:int=linked.histogram.get(f,{}).get("steep_solid",0)
  if n>rock_n:rock=f;rock_n=n
 if rock_n<20:return C.fail("No substantial connected steep rock family was observed.")
 var cap:=-1;var darkness:=INF
 for f in g.materials.size():
  if f in [family,rock]:continue
  var style:=g.relief_style(f)
  if not style.ok or not style.families.has(rock):continue
  var lum:float=g._luma(g.arts[g.materials[f].art].mean)
  var rock_lum:float=g._luma(g.arts[g.materials[rock].art].mean)
  if lum>=rock_lum*0.6 or lum>=darkness:continue
  cap=f;darkness=lum
 if cap<0:return C.fail("No source-qualified dark cap connected to steep rock.")
 var rows:Dictionary={};var rises:Dictionary={};var flat_open:=0;var flat_cap:=0;var evidence:=0;var black_cache:Dictionary={};var black_notes:=0
 for y in range(1,int(donor.height)-1):
  for x in range(1,int(donor.width)-1):
   var c:=C.cell(donor,x,y)
   if not c.tile or c.code not in [0,16]:continue
   var labels:Array=g._material_labels(c.tile)
   # Pure opaque black is intentionally excluded by the smart-ground color
   # learner. Retain only a real flat blocked native descriptor verified
   # pixel-by-pixel, never a synthesized solid color.
   var black:=false
   if labels.size()!=4:
    if c.code!=16 or c.corners.max()!=c.corners.min():continue
    if not black_cache.has(c.tile):
     var tex:=g.decoder.swatch(c.tile);var opaque:=tex!=null
     if opaque:
      var im:=tex.get_image()
      for j in im.get_height():
       for i in im.get_width():
        var color:=im.get_pixel(i,j)
        if color.a<0.95 or color.r+color.g+color.b>0.01:opaque=false
     black_cache[c.tile]=opaque
    if not black_cache[c.tile]:continue
    labels=[cap,cap,cap,cap];black=true;black_notes+=1
   if not labels.all(func(v):return v in [family,rock,cap]):continue
   var z:Array=c.corners.map(func(v):return int(v)-int(c.corners.min()))
   var rise:int=z.max();var solid:bool=c.code==16
   if not solid and rise==0 and labels.all(func(v):return v==family):flat_open+=1
   if not black and solid and rise==0 and labels.all(func(v):return v==cap):flat_cap+=1
   if solid and rise>4 and labels.all(func(v):return v==rock):rises[rise]=int(rises.get(rise,0))+1
   var word:int=donor.bundle.decode_u32(donor.tiles+c.tile*4)
   if not C.Borrow.validate(donor,word,true):continue
   var key:=str([solid,z,c.tile])
   if not rows.has(key):rows[key]={"solid":solid,"z":z,"labels":labels,"offset":donor.tiles+c.tile*4,"art":-1 if black else g.tile_art[c.tile],"black":black,"count":0,"witness":Vector2i(x,y),"witness_z":c.corners[0]}
   rows[key].count+=1;evidence+=1
 var ranked:Array=rises.keys();ranked.sort_custom(func(a,b):return rises[a]>rises[b] if rises[a]!=rises[b] else a<b)
 if flat_open<20 or flat_cap<10 or ranked.size()<2:return C.fail("Source has no repeated open floor, solid dark cap and two steep grades.")
 var first:int=mini(ranked[0],ranked[1]);var second:int=maxi(ranked[0],ranked[1])
 if first>12 or second>32 or rises[first]<10 or rises[second]<10:return C.fail("Native rocky grades do not form the qualified two-stage slope style.")
 var profiles:Array=rows.values()
 # Prevent claiming an unoriented slope variant from a texture alone.
 for grade in [first,second]:
  for z in [[grade,grade,0,0],[0,0,grade,grade],[grade,0,grade,0],[0,grade,0,grade]]:
   if not profiles.any(func(r):return r.solid and r.z==z):return C.fail("Missing an oriented source slope for grade %d."%grade)
 return {"ok":true,"floor":family,"rock":rock,"cap":cap,"inner":first,"outer":second,"rises":rises,"flat_open":flat_open,"flat_cap":flat_cap,"black_witnesses":black_notes,"observations":evidence,"rows":profiles,"ground":g}
static func candidates(style:Dictionary,corners:Array,solid:bool,desired:Array)->Array:
 var z:Array=corners.map(func(v):return int(v)-int(corners.min()))
 var rise:int=z.max();var best:=INF;var result:Array=[]
 for row in style.rows:
  if row.solid!=solid:continue
  var span:int=row.z.max()
  if (rise==0)!=(span==0):continue
  var error:=0.0
  for k in 4:error+=absf(float(z[k])-float(row.z[k]))
  # Do not flip rock slopes; use only a source profile with a common
  # high and low corner, with bounded deviation for unusual bends.
  if rise>0:
   var common_low:=false;var common_high:=false
   for k in 4:
    common_low=common_low or (z[k]==0 and row.z[k]==0)
    common_high=common_high or (z[k]==rise and row.z[k]==span)
   if not common_low or not common_high or error>float(maxi(int(style.outer),rise))*1.5:continue
  if error<best:best=error;result.clear()
  if error!=best:continue
  var mismatch:=0
  for k in 4:mismatch+=int(row.labels[k]!=desired[k])
  var r:Dictionary=row.duplicate();r.error=error;r.mismatch=mismatch;result.append(r)
 return result
