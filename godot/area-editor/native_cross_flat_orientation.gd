extends RefCounted
## Qualified donor rotations: reference-only, exact shared native material
## anchors and a real flat, open same-height source ring. Census metadata
## is not authority: verify source identity and original live pixels again.
const O:=preload("res://native_relief_orientation.gd")
const Seed:=preload("res://native_seed_identity.gd")
var candidate_mode:=false
var ready:=false
var masks:Dictionary={}
var refs:Dictionary={}
var verified:Dictionary={}
var rings:Dictionary={}
func _load(g)->void:
 if ready:return
 ready=true
 var file:="res://native-cross-flat-orientation-census.json" if candidate_mode else "res://native-cross-flat-orientation-qualification.json"
 if not FileAccess.file_exists(file):return
 var data:Variant=JSON.parse_string(FileAccess.get_file_as_string(file))
 if not data is Dictionary or data.get("format","")!=("BOF3-CROSS-FLAT-ORIENTATION-CENSUS-1" if candidate_mode else "BOF3-CROSS-FLAT-ORIENTATION-QUALIFICATION-1"):return
 var group:Array=g.arrangement.group(g)
 for entry:Dictionary in data.get("areas",[]):
  if int(entry.area)!=int(g.source.area) or entry.source_sha256!=g.source.source_sha256:continue
  for row:Dictionary in entry.rows:
   var area:int=row.area
   if area==int(g.source.area) or not area in group:continue
   if not candidate_mode and not row.get("production_verified",false):continue
   var key:String=row.mask
   var labels:Array=Array(key.split(",")).map(func(t):return int(t))
   if labels.size()!=4 or g.arrangement.intentional_shade_pair(g,labels):continue
   var families:Array=[]
   for f:int in labels:
    if not families.has(f):families.append(f)
   families.sort()
   if families.size()!=2 or families.any(func(f):return f<0 or f>=g.materials.size() or int(g.materials[f].source_context.flat_open)<1 or g.materials[f].get("isolated_relief",false)):continue
   if int(g.source.area) not in [13,18,69] and not Seed.qualified_pairs(g).has(Vector2i(families[0],families[1])):continue
   var identity:=Vector3i(area,int(row.offset),int(row.orientation))
   if refs.has(identity):continue
   refs[identity]=row
   if not masks.has(key):masks[key]=[]
   masks[key].append(identity)
func _verify(g,owner,identity:Vector3i)->Dictionary:
 if verified.has(identity):return verified[identity]
 verified[identity]={}
 var expected:Dictionary=refs.get(identity,{})
 if expected.is_empty():return {}
 var d:Dictionary=g.arrangement.donor(g,identity.x)
 if d.is_empty() or d.source.source_sha256!=expected.source_sha256:return {}
 var model=d.model
 var atlas:Dictionary=g.arrangement._base_atlas(g,identity.x)
 var row:Dictionary=atlas.get("offsets",{}).get(identity.y,{})
 if row.is_empty() or not row.mixed or row.flat_open<1 or row.has("orientation_witness") or row.proof.has(0):return {}
 if not rings.has(identity.x):rings[identity.x]=owner._native_rings(model,atlas)
 var ring:Dictionary=rings[identity.x].get(int(row.art),{})
 if ring.is_empty() or int(ring.count)!=int(expected.ring.count) or int(ring.edges)!=int(expected.ring.edges) or ring.witness!=expected.ring.witness.map(func(v):return int(v)):return {}
 if row.labels!=expected.source_labels.map(func(v):return int(v)):return {}
 for p:Array in O.PERMS.slice(1):
  var labels:=O.perm(row.labels,p)
  if g._pattern(labels)!=expected.mask or O.perm(row.proof,p)!=expected.proof.map(func(v):return int(v)):continue
  if atlas.patterns.get(expected.mask,[]).any(func(r):return int(r.flat_open)>0 and not r.has("orientation_witness")):continue
  var v:Dictionary=model.relief_orientation._virtual_art(model,int(row.art),p)
  if v.is_empty() or int(v.orientation)!=identity.z or int(d.source.tiles)+4*int(v.tile)!=identity.y:continue
  var result:Dictionary=v.duplicate(true)
  result.labels=labels;result.virtual_art.labels=labels;result.proof=O.perm(row.proof,p)
  result.source_labels=row.labels.duplicate();result.source_ring=ring;result.rotation_perm=p.duplicate()
  result.area=identity.x;result.offset=identity.y;result.source_sha256=d.source.source_sha256;result.cross_flat=true
  verified[identity]=result
  return result
 return {}
func rows(g,owner,key:String)->Array:
 _load(g)
 var result:Array=[]
 for id:Vector3i in masks.get(key,[]):
  var row:=_verify(g,owner,id)
  if not row.is_empty():result.append(row)
 return result
func for_ref(g,owner,row:Dictionary)->Dictionary:
 if not row.has("orientation"):return {}
 _load(g)
 var id:=Vector3i(int(row.area),int(row.offset),int(row.orientation))
 if not refs.has(id) or refs[id].source_sha256!=row.source_sha256:return {}
 return _verify(g,owner,id)
