extends RefCounted
## Local bookmarks: native source identity, not textures or copied assets.
static func from_row(source:Dictionary,ref:Dictionary,category:int)->Dictionary:
 if not source.get("ok",false) or ref.is_empty():return {}
 var row:Dictionary={"area":int(source.area),"sha":str(source.source_sha256),"label":str(ref.get("name",""))}
 if ref.get("kind","")=="ground_material":
  row.palette=13 if ref.get("fixture_role","")=="structural" else 9
  row.family=int(ref.family);row.offset=int(ref.offset)
 elif ref.get("kind","")=="composite" and ref.get("generated",false):
  var path:=str(ref.get("path",""))
  row.palette=8 if path.begins_with("native:") else 10
  row.path=path;row.record=int(ref.get("record",-1))
  # A generated catalog ordinal alone is not a stable geometry identity.
  row.template_hash=JSON.stringify(ref.template,"",true).sha256_text()
 elif int(ref.get("category",0)) in [1,2,3,4,6,7]:
  row.palette=int(ref.category);row.offset=int(ref.offset)
 else:return {}
 return row if valid(row) else {}
static func valid(row:Dictionary)->bool:
 if not row.has_all(["area","sha","palette","label"]) or not row.area is int or not row.palette is int or not row.sha is String or not row.label is String:return false
 if row.area<0 or row.area>=200 or row.sha.length()!=64 or not row.sha.is_valid_hex_number(false) or row.label.is_empty():return false
 if row.palette in [8,10]:
  return row.get("path","") is String and str(row.get("path","")).begins_with("native") and row.get("record",null) is int and row.get("template_hash","") is String and str(row.get("template_hash","")).length()==64
 if row.palette in [9,13] and (not row.get("family",null) is int or int(row.family)<0):return false
 return row.palette in [1,2,3,4,6,7,9,13] and row.get("offset",null) is int and int(row.offset)>=0
static func same(a:Dictionary,b:Dictionary)->bool:
 if not valid(a) or not valid(b):return false
 for key in ["area","sha","palette","family","offset","record","path","template_hash"]:
  if a.get(key)!=b.get(key):return false
 return true
static func find(rows:Array,bookmark:Dictionary)->int:
 if not valid(bookmark):return -1
 for i in rows.size():
  if same(rows[i],bookmark):return i
 return -1
