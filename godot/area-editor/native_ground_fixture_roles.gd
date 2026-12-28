extends RefCounted
## Source-pinned semantic separation. Keep original material IDs and raw
## descriptors; do not pretend structural caps or script fixtures are soil.
const C:=preload("res://area_codec.gd")
const SHA:="474c1d0aa6e0937f3a64ec5dcbf315bf5a644fa5bbc22b6b87200c023b0cb547"
static func learn(g)->Dictionary:
 var s:Dictionary=g.source
 if int(s.area)==0 and str(s.source_sha256)=="b6f710875a6da38f66f2aba0d57bc3de6e1abcd51a7a5410264da008d82fd333":
  # McNeil roof courses: 88 seed occurrences in elevated house roof strips.
  return _match(g,[{"words":[0x026A004B,0x426A004B],"role":"structural","name":"Gold roof slope A","short":"Gold roof A","count":20},
   {"words":[0x0280004B,0x4280004B],"role":"structural","name":"Gold roof slope B","short":"Gold roof B","count":20},
   {"words":[0x426A005B],"role":"structural","name":"Gold lower roof course","short":"Gold eave","count":16},
   {"words":[0x438400D0],"role":"structural","name":"Blue roof slope A","short":"Blue roof A","count":11},
   {"words":[0x037700D0],"role":"structural","name":"Blue roof slope B","short":"Blue roof B","count":9},
   {"words":[0x037700C0],"role":"structural","name":"Blue upper roof course","short":"Blue roof ridge","count":8},
   {"words":[0x416A0020],"role":"structural","name":"Red lower roof course","short":"Red eave","count":4}])
 if int(s.area)==26 and str(s.source_sha256)=="e2b992acecad1727a88cf9665facef92fe7ad76454eb66dde68be1d819bf9dff":
  # Castle roof profiles and raised hedge tops: 599 seed occurrences.
  # Family 8 contains authentic low pool tiles, so it remains terrain.
  return _match(g,[{"words":[0x0187004E,0x0187005E,0x0177003D,0x0180004E,0x0180003D,0x4177003D,0x0180005E,0x4187005E,0x4187004E,0x4180004E],"role":"structural","name":"Castle blue roof courses","short":"Castle roof","count":368},
   {"words":[0x0280005D],"role":"structural","name":"Raised garden hedge cap","short":"Hedge cap","count":106},
   {"words":[0x01870069,0x41800069,0x01800069],"role":"structural","name":"Castle shaded roof courses","short":"Shaded roof","count":125}])
 if int(s.area)==36 and str(s.source_sha256)=="49e562bda3ae90b5cee7a7c44109077ddee6f74fe464dc1e96003c15cee85fa3":
  # Cottage roof strips at 24-40 height units; 12 native seed occurrences.
  return _match(g,[{"words":[0x026A004B],"role":"structural","name":"Gold roof slope A","short":"Gold roof A","count":4},
   {"words":[0x0280004B],"role":"structural","name":"Gold roof slope B","short":"Gold roof B","count":4},
   {"words":[0x426A005B],"role":"structural","name":"Gold lower roof course","short":"Gold eave","count":4}])
 if int(s.area)==117 and str(s.source_sha256)=="eae481b811d132c5a1be46314188336ae703fa71e75d13a42c92b1faa9b5369e":
  # Raised ribbed rail cap (12 cells, including both 4-unit approaches),
  # sloping wall consoles (six profiles and adjacent inlaid panel),
  # and three raised computer desk rows. The source is not a flat ground
  # material witness for any of these families.
  return _match(g,[{"words":[0x0180403E],"role":"structural","name":"Raised ribbed rail cap","short":"Rail cap","count":12},{"words":[0x14800140],"role":"structural","name":"Inclined wall console / inset","short":"Console","count":6},{"words":[0x41800099],"role":"structural","name":"Computer desk cap","short":"Desk cap","count":3}])
 if int(s.area)==118 and str(s.source_sha256)=="0f97913b0cd28b6ab0a77af104cb7651642c04a3c6e9a34a1a5a0b5304f63027":
  # Six repeated raised hydroponic beds; even the four code-zero source
  # cells are inside the six-unit-high planters, not ordinary floor.
  return _match(g,[{"words":[0x15800091,0x15800092],"role":"structural","name":"Raised hydroponic planter cap","short":"Planter cap","count":12}])
 if int(s.area)==143 and str(s.source_sha256)=="c0c58de100318377a1149f5dea2dbeaa5b10f8c99649ba5ebf6ac8f6f85d77b3":
  # Twenty-four blocked masonry wall-cap occurrences, not natural cliffs.
  return _match(g,[{"words":[0x41800083],"role":"structural","name":"Ruined masonry wall cap","short":"Ruin wall cap","count":24}])
 if int(s.area)!=119 or str(s.source_sha256)!=SHA:return {}
 var result:Dictionary={}
 var cases:=[{"words":[0x42870036,0x42870046,0x02874036,0x1482413A],"role":"structural","name":"Duct / metal relief","short":"Metal duct"},{"words":[0x548300ED,0x548100DD,0x5482012D],"role":"structural","name":"Machinery cap / slope","short":"Machine cap"},{"words":[0x548000DD],"role":"structural","name":"Machinery cap detail","short":"Cap detail"},{"words":[0x3780009A],"role":"fixture","name":"Electrical cabinet cable","short":"Cable"}]
 # The exact seed sets identify roles without renumbering families.
 for rule:Dictionary in cases:
  for f in g.materials.size():
   var words:Array=[]
   for aid:int in g.materials[f].seeds:words.append(int(g.arts[aid].word))
   if words.size()!=rule.words.size() or not words.all(func(w):return w in rule.words):continue
   if rule.role=="fixture":
    var seen:=0
    for y in range(1,int(s.height)-1):
     for x in range(1,int(s.width)-1):
      var c:=C.cell(s,x,y)
      if c.tile!=637:continue
      var n:=C.cell(s,x,y-1);var z:int=c.corners[0]
      if c.code!=0 or c.corners!=[z,z,z,z] or n.tile!=108 or n.code!=81 or n.corners!=[z+6,z+6,z+6,z+6]:return {}
      seen+=1
    if seen!=5:return {}
   result[f]=rule
 return result if result.size()==4 else {}

static func _match(g,cases:Array)->Dictionary:
 var result:Dictionary={}
 for rule:Dictionary in cases:
  for f in g.materials.size():
   var words:Array=[]
   var count:=0
   for aid:int in g.materials[f].seeds:
    words.append(int(g.arts[aid].word))
    count+=int(g.arts[aid].occurrences)
   if words.size()!=rule.words.size() or not words.all(func(w):return w in rule.words) or count!=rule.count:continue
   result[f]=rule
 return result if result.size()==cases.size() else {}
