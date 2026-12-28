extends RefCounted
## Independent positional source evidence: unique seed images only,
## compare the actual native texel coordinate in addition to palette
## frequency. No output texture or inferred synthetic art enters the model.
const C:=preload("res://area_codec.gd")
const M:=preload("res://native_blend_shape.gd")
static func seeds(g,family:int)->Array:
 var rows:Array=[];var seen:Dictionary={}
 for id in g.materials[family].seeds:
  var tile:int=g.arts[id].floor
  if tile<1:continue
  var t:Texture2D=g.decoder.swatch(tile)
  if t==null:continue
  var im:=t.get_image()
  if im.get_size()!=Vector2i(16,16) or im.detect_alpha()!=Image.ALPHA_NONE:continue
  var digest:=C.sha256(im.get_data())
  if seen.has(digest):continue
  seen[digest]=true;rows.append({"offset":int(g.source.tiles)+tile*4,"image":im,"digest":digest})
 return rows
static func profile(rows:Array,skip:int=-1)->Dictionary:
 var hist:Dictionary={};var pos:Array=[];var n:=0
 for i in 256:pos.append({})
 for i in rows.size():
  if i==skip:continue
  var im:Image=rows[i].image;n+=1
  for y in 16:
   for x in 16:
    var p:=y*16+x;var k:=im.get_pixel(x,y).to_rgba32()
    hist[k]=int(hist.get(k,0))+1;pos[p][k]=int(pos[p].get(k,0))+1
 return {"hist":hist,"count":n*256,"pos":pos,"seed_count":n}
static func score(pr:Dictionary,k:int,p:int)->float:
 var global_prob:=M.probability(pr,k)
 var exact:=float(pr.pos[p].get(k,0))/maxi(1,int(pr.seed_count))
 # Coordinate matches are strong positive evidence but cannot make a
 # distinct unsupported color appear in a class. The bonus is bounded
 # so one positional match cannot overrule large palette evidence.
 return log(global_prob+0.00025)+minf(2.5,log(1.0+2.0*exact/(global_prob+0.00025)))
static func holdout(rows:Array)->Dictionary:
 var p:Array=[];var correct:=[0,0,0];var count:=[0,0,0];var global_correct:=[0,0,0]
 for r in rows:p.append(profile(r))
 for family in 3:
  if rows[family].size()<2:continue
  # All held-out unique seeds, not the witnessed mixed tile.
  for i in rows[family].size():
   var original:Dictionary=p[family];p[family]=profile(rows[family],i)
   var im:Image=rows[family][i].image
   for y in 16:
    for x in 16:
     var k:=im.get_pixel(x,y).to_rgba32();var at:=y*16+x
     var best:=-INF;var global_best:=-INF;var winner:=-1;var global_winner:=-1
     for f in 3:
      var s:=score(p[f],k,at);var g:=log(M.probability(p[f],k)+0.00025)
      if s>best:best=s;winner=f
      if g>global_best:global_best=g;global_winner=f
     correct[family]+=int(winner==family);global_correct[family]+=int(global_winner==family);count[family]+=1
   p[family]=original
 return {"correct":correct,"global_correct":global_correct,"count":count}
