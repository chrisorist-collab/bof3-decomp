extends RefCounted
## The index only ranks candidates. The atlas rechecks exact live pixels,
## geometry context and source SHA before admitting a descriptor.
const PATH:="res://native-seed-identity.json"
const MAX_DONORS:=5
static var _rows:Dictionary={}
static var _ready:=false
static var _accepted:Dictionary={}
static var _qualified_ready:=false
static var _local_accepted:Dictionary={}
static var _junction_ready:=false
static var _junction_receipts:Dictionary={}

static func _load_qualifications()->void:
 if _qualified_ready:return
 _qualified_ready=true
 _read_receipts("res://native-pair-qualification.json",_accepted)
 _read_receipts("res://native-local-pair-qualification.json",_local_accepted)

static func _read_receipts(path:String,target:Dictionary)->void:
 if not FileAccess.file_exists(path):return
 var d:Variant=JSON.parse_string(FileAccess.get_file_as_string(path))
 if not d is Dictionary or d.get("format","")!="BOF3-NATIVE-PAIR-QUALIFICATION-1":return
 for row:Dictionary in d.get("rows",[]):
  if not row.get("geometry_exact",false) or int(row.get("repeat_changes",-1))!=0 or row.verified_missing>row.baseline_missing:continue
  var area:int=row.area
  if not target.has(area):target[area]=[]
  target[area].append(row)

static func qualified_pairs(primary,local_only:=false)->Array:
 _load_qualifications()
 var result:Array=[]
 for row:Dictionary in (_local_accepted if local_only else _accepted).get(int(primary.source.area),[]):
  if row.source_sha256==primary.source.source_sha256:result.append(Vector2i(int(row.pair[0]),int(row.pair[1])))
 return result

static func junction_masks(primary)->Dictionary:
 if not _junction_ready:
  _junction_ready=true
  var path:="res://native-junction-qualification.json"
  if FileAccess.file_exists(path):
   var data:Variant=JSON.parse_string(FileAccess.get_file_as_string(path))
   if data is Dictionary and data.get("format","")=="BOF3-NATIVE-JUNCTION-QUALIFICATION-1":
    for row:Dictionary in data.get("rows",[]):
     if not row.get("geometry_exact",false) or int(row.get("repeat_changes",-1))!=0 or not row.get("source_proof",false):continue
     var area:int=row.area
     if not _junction_receipts.has(area):_junction_receipts[area]=[]
     _junction_receipts[area].append(row)
 var result:Dictionary={}
 for row:Dictionary in _junction_receipts.get(int(primary.source.area),[]):
  if row.source_sha256==primary.source.source_sha256:result[str(row.mask)]=true
 return result
static func _load()->void:
 if _ready:return
 _ready=true
 if not FileAccess.file_exists(PATH):return
 var data:Variant=JSON.parse_string(FileAccess.get_file_as_string(PATH))
 if not data is Dictionary or data.get("format","")!="BOF3-NATIVE-SEED-IDENTITY-1":return
 for row:Dictionary in data.get("areas",[]):_rows[int(row.area)]=row

static func source_sha(area:int)->String:
 _load()
 return str(_rows.get(area,{}).get("source_sha256",""))

static func rank(primary)->Array:
 _load()
 var area:int=primary.source.area
 var source:Dictionary=_rows.get(area,{})
 if source.get("source_sha256","")!=primary.source.source_sha256:return []
 # Fingerprints from a matching source file accelerate lookup, but only
 # the currently decoded live seed identities may select a donor.
 var live:Dictionary={}
 for f in primary.materials.size():
  if primary.materials[f].source_context.flat_open<=0:continue
  for aid:int in primary.materials[f].seeds:
   var art:Dictionary=primary.arts[aid]
   if art.floor<0 or art.occurrences<=0:continue
   var h:=HashingContext.new();h.start(HashingContext.HASH_SHA256)
   h.update(primary.decoder.swatch(art.floor).get_image().get_data())
   var key:=h.finish().hex_encode()
   if not live.has(key):live[key]={}
   live[key][f]=true
 var ranked:Array=[]
 for other:int in _rows:
  if other==area:continue
  var matches:Dictionary={};var donor_families:Dictionary={};var count:=0;var witnesses:=0
  for r:Array in _rows[other].seeds:
   var key:String=r[1];var n:int=r[2]
   if n<1 or not live.has(key) or live[key].size()!=1:continue
   var family:int=live[key].keys()[0]
   matches[family]=true;donor_families[int(r[0])]=true
   count+=1;witnesses+=n
  if matches.size()<2 or donor_families.size()<2:continue
  ranked.append({"area":other,"families":matches.keys(),"seed_matches":count,"flat_witnesses":witnesses})
 ranked.sort_custom(func(a,b):
  if a.families.size()!=b.families.size():return a.families.size()>b.families.size()
  if a.seed_matches!=b.seed_matches:return a.seed_matches>b.seed_matches
  if a.flat_witnesses!=b.flat_witnesses:return a.flat_witnesses>b.flat_witnesses
  return a.area<b.area)
 return ranked
