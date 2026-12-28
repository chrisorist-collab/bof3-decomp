extends RefCounted
## Independently assemble repeated native inclined machine modules and
## optional low intake pipe runs; all geometry is solid terrain, with
## exact directional cap and retaining references from native witnesses.
const C:=preload("res://area_codec.gd")
const Pipe:=preload("res://industrial_pipe_builder.gd")
static func learn(s:Dictionary)->Dictionary:
 if int(s.get("area",-1))!=119:return C.fail("Select native industrial AREA119.")
 var words:=[[0x548200dc,0x548200dc,0x548300ed,0x5487011f],[0x41b00094,0x54870136,0x548100dd,0x5487011e],[0x548000dc,0x548000dc,0x548100ed,0x5487011d]]
 var witnesses:Array=[]
 for y in range(1,s.height-4):
  for x in range(5,s.width-5):
   var p:=Vector2i(x,y);var c:=C.cell(s,x,y)
   if not c.tile or s.bundle.decode_u32(s.tiles+4*c.tile)!=words[0][0]:continue
   if c.corners.min()!=c.corners.max():continue
   var base:int=c.corners[0]-24;var good:=true;var parts:Dictionary={}
   for yy in 3:
    for xx in 4:
     var q:=Vector2i(xx,yy);var part:=Pipe._part(s,p+q,base)
     if part.is_empty() or s.bundle.decode_u32(part.cap)!=words[yy][xx]:good=false;break
     var expected:=[24,24,24,24]
     if xx==3:expected=[24,8,24,8]
     elif yy==1 and xx==0:expected=[32,32,32,32]
     elif yy==1 and xx==1:expected=[32,24,32,24]
     if part.relief!=expected:good=false;break
     parts[q]=part
    if not good:break
   if not good:continue
   var inlet:=Pipe._part(s,p+Vector2i(-1,1),base)
   if inlet.is_empty() or s.bundle.decode_u32(inlet.cap)!=0x5487011b or inlet.relief!=[24,32,24,32] or not inlet.links.has(1) or inlet.links[1].profile!=Vector2i(24,32):continue
   parts[Vector2i(-1,1)]=inlet
   # Match native lead start/middle/end, with actual eight-unit south
   # profiles and a contiguous connection into the high inlet.
   var lead:Array=[];var lead_words:=[0x41780064,0x41780065,0x41780066]
   for i in 3:
    var q:=p+Vector2i(i-4,1);var part:=Pipe._part(s,q,base)
    if part.is_empty() or s.bundle.decode_u32(part.cap)!=lead_words[i] or part.relief!=[8,8,8,8] or not part.links.has(1) or part.links[1].profile!=Vector2i(8,8):break
    lead.append(part)
   witnesses.append({"p":p,"base":base,"parts":parts,"lead":lead if lead.size()==3 else []})
 if witnesses.size()<2:return C.fail("No repeated complete native inclined machine modules.")
 var with_lead:Array=witnesses.filter(func(v):return v.lead.size()==3)
 if with_lead.is_empty():return C.fail("Native intake lead lacks ordered source evidence.")
 return {"ok":true,"witnesses":witnesses,"module":with_lead[0],"observations":witnesses.size(),"lead_observations":with_lead.size()}
static func footprint(anchor:Vector2i,count:int,gap:int,lead:int)->Array[Vector2i]:
 var cells:Array[Vector2i]=[]
 for i in count:
  var p:=anchor+Vector2i(0,i*(3+gap))
  for y in 3:
   for x in 4:cells.append(p+Vector2i(x,y))
  for x in range(-lead-1,0):cells.append(p+Vector2i(x,1))
 return cells
static func apply(doc:Dictionary,source:Dictionary,donor:Dictionary,anchor:Vector2i,count:int,gap:int,lead:int)->Dictionary:
 if int(doc.get("target_area",-1))!=200 or int(doc.get("version",0))<7:return C.fail("Open an authored custom AREA200 draft first.")
 if count<1 or gap<0 or lead<0:return C.fail("Choose at least one machine and nonnegative spacing and intake length.")
 if lead in [1,2] and not doc.get("design_override",false):return C.fail("Short intake footprint has no complete three-piece native sequence; keep your design to use the closest native pieces.")
 var style:=learn(donor)
 if not style.ok:return style
 var plan:Dictionary={}
 for i in count:
  var p:=anchor+Vector2i(0,i*(3+gap))
  for q:Vector2i in style.module.parts:plan[p+q]=style.module.parts[q]
  for j in lead:
   plan[p+Vector2i(j-lead-1,1)]=style.module.lead[0 if j==0 else 2 if j==lead-1 else 1]
 var made:=Pipe.apply_plan(doc,source,donor,anchor,plan,"Machinery")
 if made.ok:made.modules=count;made.intake_cells=count*(lead+1)
 return made
