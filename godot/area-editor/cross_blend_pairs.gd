extends RefCounted
## Coordinate multiple explicitly registered source pairs per ordinary
## terrain transaction. Existing witnessed recipes win over new competing
## choices; otherwise the user's saved list order is the precedence.
const X:=preload("res://cross_area_blend.gd")
const C:=preload("res://area_codec.gd")
const G:=preload("res://native_ground_palette.gd")
const Q:=preload("res://native_triple_composite.gd")
const J:=preload("res://native_triple_join.gd")

static func choice_key(choice:Dictionary)->String:
 return "%s:%d:%d"%[choice.get("source_sha256",""),int(choice.get("area",-1)),int(choice.get("family",-1))]
static func key(pair:Array)->String:
 if pair.size()!=2 or not pair[0] is Dictionary or not pair[1] is Dictionary:return ""
 return choice_key(pair[0])+">"+choice_key(pair[1])
static func valid_choice(media:String,row:Variant)->bool:
 if not row is Dictionary or not row.has_all(["area","source_sha256","family","label"]) or not C.integer(row.area,0,199) or not C.integer(row.family,0,4095) or not row.source_sha256 is String or not row.label is String:return false
 var g=X.model(media,int(row.area))
 return g!=null and g.source.source_sha256==row.source_sha256 and int(row.family)<g.materials.size() and g.fixture_roles.get(int(row.family),{}).get("role","")!="fixture"
static func valid_pair(media:String,pair:Variant)->bool:
 return pair is Array and pair.size()==2 and valid_choice(media,pair[0]) and valid_choice(media,pair[1]) and int(pair[0].area)!=int(pair[1].area)

static func refs(doc:Dictionary)->Dictionary:
 var out:Dictionary={}
 for r in doc.get("borrowed_tiles",[]):out[X.point(r)]=r
 return out
static func cells(doc:Dictionary)->Dictionary:
 var out:Dictionary={}
 for r in doc.get("blank_cells",[]):out[X.point(r)]=r
 return out
static func working(doc:Dictionary,target:Dictionary)->Dictionary:
 var out:=refs(doc)
 for r in doc.get("blank_cells",[]):
  var p:=X.point(r)
  if not out.has(p):out[p]=X.local_ref(target,r)
 return out
static func affected(before:Dictionary,after:Dictionary)->Dictionary:
 var region:Dictionary={}
 for maps in [[refs(before),refs(after)],[cells(before),cells(after)]]:
  var touched:Dictionary={}
  for p in maps[0]:
   if maps[0][p]!=maps[1].get(p,{}):touched[p]=true
  for p in maps[1]:
   if maps[1][p]!=maps[0].get(p,{}):touched[p]=true
  for p:Vector2i in touched:
   for y in range(-1,2):
    for x in range(-1,2):region[p+Vector2i(x,y)]=true
 return region
static func flat(layout:Dictionary,p:Vector2i)->Dictionary:
 if p.x<1 or p.y<1 or p.x>=int(layout.width)-1 or p.y>=int(layout.height)-1:return {}
 var c:=C.cell(layout,p.x,p.y)
 return c if c.get("ok",false) and c.tile and c.code==0 and c.corners.min()==c.corners.max() else {}
static func witness(media:String,layout:Dictionary,work:Dictionary,p:Vector2i,b:Dictionary)->Dictionary:
 var c:=flat(layout,p)
 if c.is_empty():return {"mask":0,"neighbors":{}}
 var mask:=0;var near:Dictionary={}
 for k in 4:
  var v:Vector2i=p+G.CORNERS[k]
  for j in 4:
   var q:Vector2i=v-G.CORNERS[j];var r:Dictionary=work.get(q,{})
   if r.is_empty() or r.has("blend") or int(r.area)!=int(b.area) or not X.eligible(media,r,b):continue
   var at:=flat(layout,q)
   if not at.is_empty() and at.corners==c.corners:mask|=1<<k;near[q]=r
 return {"mask":mask,"neighbors":near}
static func matches(media:String,r:Dictionary,pair:Array)->bool:
 return r.has("blend") and r.blend.format=="opaque-native-1" and X.eligible(media,r,pair[0]) and X.eligible(media,r.blend,pair[1])
static func find_owner(media:String,r:Dictionary,pairs:Array)->int:
 for i in pairs.size():
  if matches(media,r,pairs[i]):return i
 return -1
static func pure_choice(media:String,r:Dictionary)->Dictionary:
 if not X.valid_ref(r):return {}
 var g=X.model(media,int(r.area))
 if g==null or g.source.source_sha256!=r.source_sha256:return {}
 var t:int=(int(r.offset)-int(g.source.tiles))/4
 var labs:Array=g._material_labels(t)
 if labs.size()!=4 or labs[0]<0 or not labs.all(func(v):return v==labs[0]):return {}
 return {"area":int(r.area),"source_sha256":r.source_sha256,"family":int(labs[0])}
static func reserve_existing(media:String,layout:Dictionary,work:Dictionary,region:Dictionary,reserved:Dictionary)->void:
 for p:Vector2i in region:
  var r:Dictionary=work.get(p,{})
  if not r.has("blend"):continue
  var donors:Array=[r.blend]
  if r.blend.format=="opaque-native-3":donors.append(r.blend.third)
  for ref in donors:
   var b:=pure_choice(media,ref)
   if b.is_empty():continue
   var w:=witness(media,layout,work,p,b)
   if int(w.mask) in range(1,15):reserved.merge(w.neighbors,true)

static func labels_for(m1:int,m2:int)->Array:
 var result:Array=[]
 for a in 3:
  for b in 3:
   for c in 3:
    for d in 3:
     var labels:=[a,b,c,d];var valid:=true
     for k in 4:
      var one:=bool(m1&(1<<k));var two:=bool(m2&(1<<k));var f:int=labels[k]
      if (f==1 and not one) or (f==2 and not two) or (f==0 and (one or two)):valid=false
     if valid and [0,1,2].all(func(f):return labels.has(f)):result.append(labels)
 return result
static func nearest(p:Vector2i,neighbors:Dictionary)->Dictionary:
 var points:=neighbors.keys()
 points.sort_custom(func(x,y):return p.distance_squared_to(x)<p.distance_squared_to(y) if p.distance_squared_to(x)!=p.distance_squared_to(y) else (x.y<y.y if x.y!=y.y else x.x<y.x))
 return X.plain_ref(neighbors[points[0]]) if not points.is_empty() else {}
static func triple_owners(media:String,r:Dictionary,pairs:Array)->Array:
 var owners:Array=[-1,-1]
 if r.get("blend",{}).get("format","")!="opaque-native-3":return owners
 for i in pairs.size():
  if not X.eligible(media,r,pairs[i][0]):continue
  if X.eligible(media,r.blend,pairs[i][1]):owners[0]=i
  if X.eligible(media,r.blend.third,pairs[i][1]):owners[1]=i
 return owners
static func world_labels(b:Dictionary)->Array:
 var labels:Array=b.labels.map(func(f):return int(f))
 for k in int(b.turn):labels=[labels[2],labels[0],labels[3],labels[1]]
 return labels
static func triple_current(media:String,layout:Dictionary,work:Dictionary,p:Vector2i,r:Dictionary,pairs:Array,owners:Array)->bool:
 if owners.has(-1) or owners[0]==owners[1]:return false
 var one:=witness(media,layout,work,p,pairs[owners[0]][1])
 var two:=witness(media,layout,work,p,pairs[owners[1]][1])
 return labels_for(int(one.mask),int(two.mask)).has(world_labels(r.blend)) and nearest(p,one.neighbors)==X.plain_ref(r.blend) and nearest(p,two.neighbors)==X.plain_ref(r.blend.third) and X.image(media,r)!=null
static func rendered_floor(media:String,work:Dictionary,p:Vector2i,cache:Dictionary)->Image:
 if cache.has(p):return cache[p]
 var r:Dictionary=work.get(p,{});var im:Image=null
 if not r.is_empty():
  if r.has("blend"):im=X.image(media,r)
  else:
   var donor:=X.donor(media,int(r.area))
   if not donor.is_empty() and donor.source.source_sha256==r.source_sha256:
    if r.has("join"):im=C.CornerRecipe.image(donor.source,donor.decoder,int(r.offset),r.join)
    else:
     var word:int=donor.source.bundle.decode_u32(int(r.offset))
     if r.has("orientation"):word=(word&~0x70000)|(int(r.orientation)<<16)
     var tex:Texture2D=donor.decoder.floor_texture_word(word)
     if tex!=null:im=tex.get_image()
 if im!=null and im.get_size()!=Vector2i(16,16):im=null
 cache[p]=im
 return im
static func seam(media:String,layout:Dictionary,work:Dictionary,p:Vector2i,im:Image,cache:Dictionary)->float:
 var cost:=0.0;var n:=0;var base:=flat(layout,p)
 for d in 4:
  var q:Vector2i=p+G.DIRS[d];var at:=flat(layout,q)
  if at.is_empty() or at.corners!=base.corners:continue
  var image:=rendered_floor(media,work,q,cache)
  if image!=null:cost+=X.edge_gap(im,image,d);n+=1
 return cost/maxi(1,n)
static func triple_reflow(media:String,layout:Dictionary,doc:Dictionary,target:Dictionary,work:Dictionary,region:Dictionary,pairs:Array,reserved:Dictionary,junctions:Dictionary)->Dictionary:
 if pairs.size()<2:return doc
 var next:=refs(doc);var images:Dictionary={};var changed:=false
 var points:=region.keys();points.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
 for p:Vector2i in points:
  var r:Dictionary=work.get(p,{})
  if r.is_empty() or reserved.has(p) or flat(layout,p).is_empty():continue
  if r.has("blend") and find_owner(media,r,pairs)<0:continue
  var options:Array=[]
  for pair:Array in pairs:
   if not X.eligible(media,r,pair[0]):continue
   var w:=witness(media,layout,work,p,pair[1])
   if int(w.mask)>0:options.append({"pair":pair,"witness":w})
  if options.size()!=2 or choice_key(options[0].pair[0])!=choice_key(options[1].pair[0]):continue
  var first:Dictionary=options[0].witness;var second:Dictionary=options[1].witness
  var labels:=labels_for(int(first.mask),int(second.mask))
  if labels.is_empty():continue
  var a:=nearest(p,first.neighbors);var b:=nearest(p,second.neighbors)
  if a==b:continue
  var source_images:Array=[X.source_art(media,r),X.source_art(media,a),X.source_art(media,b)]
  if source_images.has(null):continue
  var baseline:=rendered_floor(media,work,p,images)
  if baseline==null:continue
  var cost:=seam(media,layout,work,p,baseline,images);var selected:Dictionary={};var selected_image:Image=null
  for labs:Array in labels:
   for cand:Dictionary in Q.candidates(media,labs):
    var im:=J.compose(source_images,cand.bits)
    if im==null:continue
    var score:=seam(media,layout,work,p,im,images)
    if score>=cost-0.000001:continue
    var blend:=X.binary_record(a,int(cand.mask1),cand.first)
    blend.format="opaque-native-3"
    blend.merge({"third":b,"mask2":cand.mask2,"shapes2":cand.second,"divider_mask":cand.divider_mask,"divider_shapes":cand.divider,"labels":labs})
    if not X.recipe_valid(blend):continue
    cost=score;selected=blend;selected_image=im
  if selected.is_empty():continue
  var update:=X.plain_ref(r);update.merge({"x":p.x,"y":p.y,"blend":selected})
  next[p]=update;work[p]=update;images[p]=selected_image;changed=true;junctions.erase(p)
  reserved.merge(first.neighbors,true);reserved.merge(second.neighbors,true)
 if not changed:return doc
 var result:=doc.duplicate(true);result.borrowed_tiles=next.values()
 return C.canonical(result)

static func reflow(before:Dictionary,after:Dictionary,target:Dictionary,pairs:Array,allow_triple:bool=true)->Dictionary:
 var empty:Dictionary={"ok":true,"document":after,"changed":false,"ref_changes":0,"junctions":{}}
 if before==after or pairs.is_empty() or int(after.get("target_area",-1))!=200:return empty
 var region:=affected(before,after)
 if region.is_empty():return empty
 var media:String=target.media_root;var work:=working(after,target);var original_refs:=refs(after);var prior:=refs(before)
 # Only evaluate registered pairs that have source material or a prior
 # blend in the actual edited neighborhood.
 empty.checked_region=region
 var relevant:=false;var areas:Dictionary={}
 for p:Vector2i in region:
  var r:Dictionary=work.get(p,{})
  areas[int(r.get("area",-1))]=true
  var old:Dictionary=prior.get(p,{})
  if old.has("blend") and pairs.any(func(pair):return int(old.area)==int(pair[0].area) and int(old.blend.area)==int(pair[1].area)):relevant=true
 if not relevant:relevant=pairs.any(func(pair):return areas.has(int(pair[0].area)) and areas.has(int(pair[1].area)))
 if not relevant:return empty
 var mat:=C.materialize(after,target)
 if not mat.ok:return mat
 var layout:=C.Blank.layout(after,target);layout.bundle=mat.bundle
 var current:=after;var stale:Array=[];var junctions:Dictionary={};var preferred:Dictionary={}
 # Retire stale enabled recipes before offering their background to any
 # other pair. A still-witnessed existing owner remains the preferred pair.
 for p:Vector2i in region:
  var r:Dictionary=work.get(p,{})
  if not r.has("blend") or flat(layout,p).is_empty():continue
  if r.blend.format=="opaque-native-3":
   var owners:=triple_owners(media,r,pairs)
   if not owners.has(-1) and not triple_current(media,layout,work,p,r,pairs,owners):stale.append(p)
   continue
  var owner:=find_owner(media,r,pairs)
  if owner<0:continue
  var w:=witness(media,layout,work,p,pairs[owner][1])
  if int(w.mask) in range(1,15):preferred[p]=owner
  else:stale.append(p)
 if not stale.is_empty():
  var clean:=X.clear(current,target,stale)
  if not clean.ok:return clean
  current=clean.document;work=working(current,target)
 var recovered:=refs(current);var has_recovered:=false
 # Recover an existing blend temporarily overwritten by a same-material
 # normal brush, when its old pair is still witnessed.
 for p:Vector2i in region:
  var r:Dictionary=work.get(p,{});var old:Dictionary=prior.get(p,{})
  if r.is_empty() or r.has("blend") or not old.has("blend") or X.plain_ref(r)!=X.plain_ref(old):continue
  if old.blend.format=="opaque-native-3":
   var owners:=triple_owners(media,old,pairs)
   if triple_current(media,layout,work,p,old,pairs,owners):
    recovered[p]=old;work[p]=old;has_recovered=true
   continue
  var owner:=find_owner(media,old,pairs)
  if owner>=0 and int(witness(media,layout,work,p,pairs[owner][1]).mask) in range(1,15):preferred[p]=owner
 if has_recovered:
  current=current.duplicate(true);current.borrowed_tiles=recovered.values();current=C.canonical(current)
 # Real competing corner witnesses are advisories, not painting guards.
 junctions=audit_region(media,layout,work,region,pairs)
 # Existing valid blends, including ones just outside the edit and disabled
 # pairs, keep their pure foreground witnesses. This avoids a lower-priority
 # chained pair consuming a cell that an earlier blend depends on.
 var halo:Dictionary=region.duplicate()
 for p:Vector2i in region:
  for y in range(-1,2):
   for x in range(-1,2):halo[p+Vector2i(x,y)]=true
 var reserved:Dictionary={}
 reserve_existing(media,layout,work,halo,reserved)
 for i in pairs.size():
  var pair:Array=pairs[i];var chosen:Array=[]
  for p:Vector2i in region:
   var r:Dictionary=work.get(p,{})
   if r.is_empty() or not X.eligible(media,r,pair[0]):continue
   if preferred.has(p) and int(preferred[p])!=i:continue
   if r.has("blend") and not matches(media,r,pair):continue
   var w:=witness(media,layout,work,p,pair[1])
   if int(w.mask) not in range(1,15):continue
   if reserved.has(p) and not r.has("blend"):
    junctions[p]="Native pair junction: pure foreground retained for an existing transition."
    continue
   chosen.append(p)
  if chosen.is_empty():continue
  var adjusted:=X.plan(current,target,pair[0],pair[1],chosen,prior)
  if not adjusted.ok:return adjusted
  current=adjusted.document;work=working(current,target)
  reserve_existing(media,layout,work,halo,reserved)
 if allow_triple:current=triple_reflow(media,layout,current,target,work,region,pairs,reserved,junctions)
 var final:=C.materialize(current,target)
 if not final.ok:return final
 if final.bundle!=mat.bundle or final.width_table!=mat.width_table:return C.fail("Multi-pair live blend must preserve native geometry and collision.")
 var end:=refs(current);var n:=0
 for p in original_refs:
  if original_refs[p]!=end.get(p,{}):n+=1
 for p in end:
  if not original_refs.has(p):n+=1
 return {"ok":true,"document":current,"bundle":final.bundle,"changed":current!=after,"ref_changes":n,"junctions":junctions,"checked_region":region}


static func audit_region(media:String,layout:Dictionary,work:Dictionary,region:Dictionary,pairs:Array)->Dictionary:
 var findings:Dictionary={};var reserved:Dictionary={}
 var halo:Dictionary=region.duplicate()
 for p:Vector2i in region:
  for y in range(-1,2):
   for x in range(-1,2):halo[p+Vector2i(x,y)]=true
 reserve_existing(media,layout,work,halo,reserved)
 for p:Vector2i in region:
  var r:Dictionary=work.get(p,{})
  if r.is_empty():continue
  if r.get("blend",{}).get("format","")=="opaque-native-3":
   var owners:=triple_owners(media,r,pairs)
   if not owners.has(-1) and triple_current(media,layout,work,p,r,pairs,owners):continue
  var count:=0;var enclosed:=false
  for pair in pairs:
   if not X.eligible(media,r,pair[0]):continue
   var mask:int=witness(media,layout,work,p,pair[1]).mask
   if mask in range(1,15):count+=1
   elif mask==15:enclosed=true
  if count>1:findings[p]="Multiple native materials meet; retained existing pair or saved priority."
  elif count>0 and r.has("blend") and find_owner(media,r,pairs)<0:findings[p]="Existing different blend retained; clear it to choose the enabled pair."
  elif count>0 and not r.has("blend") and reserved.has(p):findings[p]="Native pair junction: pure foreground retained for an existing transition."
  elif enclosed:findings[p]="Fully enclosed source fringe lacks a two-material transition; original ground retained."
 return findings

static func audit(doc:Dictionary,target:Dictionary,mat:Dictionary,pairs:Array)->Dictionary:
 if pairs.is_empty() or int(doc.get("target_area",-1))!=200 or not mat.ok:return {}
 var layout:=C.Blank.layout(doc,target);layout.bundle=mat.bundle
 var work:=working(doc,target)
 return audit_region(target.media_root,layout,work,work,pairs)
