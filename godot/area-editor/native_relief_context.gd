extends RefCounted
## Learn the actual soil-versus-rock corner treatment of native terrain in
## context. A steep cell's corners are not all rock: at the summit/base,
## they may share a shallow or open source terrain vertex.
const C:=preload("res://area_codec.gd")
const CORNERS:=[Vector2i.ZERO,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.ONE]
var cache:Dictionary={}

static func _cell(g,layout:Dictionary,p:Vector2i,tile:int,style:Dictionary)->Dictionary:
 if p.x<1 or p.y<1 or p.x>=int(layout.width)-1 or p.y>=int(layout.height)-1 or tile<=0:return {}
 var aid:int=g.tile_art.get(tile,-1)
 if aid<0:return {}
 var labels:Array=g.arts[aid].labels
 if labels.size()!=4 or not labels.all(func(f):return style.families.has(f)):return {}
 var c:=C.cell(layout,p.x,p.y)
 if c.code not in [0,16]:return {}
 return {"code":c.code,"z":c.corners,"rise":c.corners.max()-c.corners.min(),"labels":labels,"profile":g._relief_key(layout.bundle,layout.width,p,c.code==16)}

static func _contacts(pos:Dictionary,p:Vector2i,c:Dictionary,k:int)->int:
 var v:Vector2i=p+CORNERS[k];var result:=0
 for other in 4:
  var q:Vector2i=v-CORNERS[other]
  if q==p or not pos.has(q):continue
  var n:Dictionary=pos[q]
  if n.z[other]!=c.z[k]:continue
  if n.rise>4:result|=4
  elif n.code==0:result|=1
  else:result|=2
 return result

static func _role(c:Dictionary,k:int)->int:
 if c.rise==0:return 0
 if c.z[k]==c.z.min():return 1
 if c.z[k]==c.z.max():return 3
 return 2

static func _keys(c:Dictionary,k:int,contact:int)->Array[String]:
 var broad:="%d:%d:%d:%d"%[int(c.code),int(c.rise>4),_role(c,k),contact]
 return ["profile:%s:%d:%d"%[c.profile,k,contact],"corner:%s:%d"%[broad,k],"role:"+broad]

static func _observe(rows:Dictionary,key:String,exposed:bool)->void:
 var v:Vector2i=rows.get(key,Vector2i.ZERO)
 v.x+=1;v.y+=int(exposed);rows[key]=v

func learn(g,style:Dictionary)->Dictionary:
 var family:int=style.base
 if cache.has(family):return cache[family]
 var source:Dictionary=g.source;var pos:Dictionary={}
 for y in range(1,int(source.height)-1):
  for x in range(1,int(source.width)-1):
   var p:=Vector2i(x,y);var r:=_cell(g,source,p,g._native_tile(source.bundle,source.width,p),style)
   if not r.is_empty():pos[p]=r
 var stats:Dictionary={};var role_stats:Dictionary={};var total:=0
 for p:Vector2i in pos:
  var c:Dictionary=pos[p]
  var rocks:int=c.labels.filter(func(f):return int(f)!=family).size()
  for name:String in [c.profile,"%d:%d"%[c.code,c.rise],"%d:%s"%[c.code,"steep" if c.rise>4 else "mild"]]:
   if not role_stats.has(name):role_stats[name]=[0,0,0,0,0]
   role_stats[name][rocks]+=1
  for k in 4:
   var contact:=_contacts(pos,p,c,k)
   # Flat interior cells dominate native map counts. Only actual relief
   # and its shallow contact rim are training examples.
   if c.rise<=4 and (contact&4)==0:continue
   for key:String in _keys(c,k,contact):_observe(stats,key,int(c.labels[k])!=family)
   total+=1
 var result:Dictionary={"source_sha256":source.source_sha256,"family":family,"stats":stats,"role_stats":role_stats,"samples":total}
 cache[family]=result
 return result

func exposure(g,style:Dictionary,key:String)->Dictionary:
 var model:=learn(g,style);var c:Dictionary=g._relief_profile(key);var code:=16 if c.solid else 0
 var hist:Array=model.role_stats.get(key,[])
 var count:int=hist.reduce(func(acc,v):return acc+int(v),0)
 if count<8:
  hist=model.role_stats.get("%d:%d"%[code,c.rise],[])
  count=hist.reduce(func(acc,v):return acc+int(v),0)
 if count<8:
  hist=model.role_stats.get("%d:%s"%[code,"steep" if c.rise>4 else "mild"],[])
  count=hist.reduce(func(acc,v):return acc+int(v),0)
 if count==0:return {"mean":1.0 if code==16 and c.rise>4 else 0.0,"minimum":0.0}
 var sum:=0;var cumulative:=0;var minimum:=-1
 for i in 5:
  cumulative+=int(hist[i]);sum+=i*int(hist[i])
  if minimum<0 and float(cumulative)/count>=0.15:minimum=i
 # A source solid-rock slope is not a low-contrast soil patch. A low
 # quantile of native exposure keeps the art role while allowing proper
 # mixed rim pieces, rather than forcing every steep corner to be rock.
 return {"mean":float(sum)/(4.0*count),"minimum":float(maxi(1,minimum))/4.0 if code==16 and c.rise>4 else 0.0}

func target_goals(g,style:Dictionary,stroke:Dictionary)->Dictionary:
 var model:=learn(g,style)
 if int(model.samples)<16:return {}
 var pos:Dictionary={};var layout:Dictionary=g._target.duplicate()
 layout.width=g._target_size.x;layout.height=g._target_size.y;layout.bundle=g._target_bytes;layout.code=g._target_code;layout.grid=int(g._target_bytes.decode_u16(2))*4
 # Only the small affected neighborhood is needed for vertex contacts.
 var wanted:Dictionary={}
 for p:Vector2i in stroke:
  for dy in range(-1,2):
   for dx in range(-1,2):wanted[p+Vector2i(dx,dy)]=true
 for p:Vector2i in wanted:
  if not g._interior(p):continue
  var r:=_cell(g,layout,p,g._existing_tile(p),style)
  if not r.is_empty():pos[p]=r
 var goals:Dictionary={}
 for p:Vector2i in stroke:
  if not pos.has(p):continue
  var c:Dictionary=pos[p];var values:Array=[]
  for k in 4:
   var contact:=_contacts(pos,p,c,k)
   # Bayesian-style smoothing of native contextual evidence: broad
   # contact role supplies a prior, exact signed profile takes priority
   # when sufficiently witnessed. No material-color-only invention.
   var fallback:=1.0 if c.rise>4 or (contact&4)!=0 else 0.0
   var probability:=fallback;var evidence:=0
   var keys:=_keys(c,k,contact);keys.reverse()
   for key:String in keys:
    var n:Vector2i=model.stats.get(key,Vector2i.ZERO)
    if n.x==0:continue
    probability=(float(n.y)+4.0*probability)/(float(n.x)+4.0);evidence+=n.x
   values.append(probability if evidence>0 else fallback)
  goals[p]=[int(style.base),values,exposure(g,style,c.profile).mean]
 return goals
