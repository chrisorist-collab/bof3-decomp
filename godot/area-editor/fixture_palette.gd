extends Node
## Source-fingerprint metadata and on-demand thumbnails of whole native
## fixture groups. No native raster or geometry is written to disk.
signal thumbnail_ready(key:String,texture:Texture2D)
const C:=preload("res://area_codec.gd")
const F:=preload("res://moving_fixture_builder.gd")
const Preview:=preload("res://moving_fixture_preview.gd")
const AREAS:=[1,37,38,45,66,69,124,127,143,145,148,198,199]
var media:=""
var by_area:Dictionary={}
var icons:Dictionary={}
var pending:Array=[]
var running:=false
var generation:=0
var viewport:SubViewport
var preview:Control

func reset(location:String)->void:
 media=location;by_area.clear();icons.clear();pending.clear();generation+=1

static func key(ref:Dictionary)->String:
 return str(ref.source_sha256)+":"+str(ref.offset)

static func label(row:Dictionary)->String:
 var area:=int(row.area)
 var name:="Static angled model" if int(row.period)==1 else "Rotating model"
 if area==1:name="Angled door"
 elif area in [37,38,69]:name="Windmill rotor"
 elif area==45:name="Rotating machinery"
 return "AREA%03d %s %d"%[area,name,row.offset]

static func short_label(ref:Dictionary)->String:
 var name:="Angled" if int(ref.period)==1 else "Rotor"
 if int(ref.area)==1:name="Door"
 elif int(ref.area)==45:name="Machine"
 return "AREA%03d\n%s %d"%[ref.area,name,ref.offset]

func rows(area:int=-1)->Array:
 var result:Array=[]
 if media.is_empty():return result
 var areas:Array=AREAS if area<0 else [area]
 for id in areas:
  if id not in AREAS:continue
  if not by_area.has(id):
   var donor:=C.read_original(media,id);var collected:Array=[]
   if donor.ok:
    for row in F.all_models(donor):
     var ref:Dictionary={"kind":"native_fixture","category":11,"name":label(row),"area":id,"source_sha256":row.source_sha256,"offset":row.offset,"period":row.period,"parts":row.parts,"members":row.get("members",[row]).size(),"cell":row.cell,"relief":row.relief}
     collected.append(ref)
   by_area[id]=collected
  result.append_array(by_area[id])
 return result

static func matches(ref:Dictionary,query:String)->bool:
 var words:=query.strip_edges().to_lower().split(" ",false)
 var search:=(str(ref.name)+" "+("static angled" if int(ref.period)==1 else "moving rotating animated")+" "+str(ref.parts)+" faces "+str(ref.members)+" records").to_lower()
 for word in words:
  if not search.contains(word):return false
 return true

func icon(ref:Dictionary)->Texture2D:
 return icons.get(key(ref))

func request(refs:Array)->void:
 generation+=1;pending.clear()
 if DisplayServer.get_name()=="headless":return
 for ref in refs:
  if not icons.has(key(ref)):pending.append(ref)
 if not running and not pending.is_empty():
  running=true;call_deferred("_render_queue")

func _render_queue()->void:
 if viewport==null:
  viewport=SubViewport.new();viewport.size=Vector2i(128,128);viewport.transparent_bg=true;viewport.render_target_update_mode=SubViewport.UPDATE_DISABLED;add_child(viewport)
  preview=Preview.new();preview.size=Vector2(viewport.size);viewport.add_child(preview)
 var donor:Dictionary={};var active_area:=-1;var active_generation:=-1
 while not pending.is_empty():
  var ref:Dictionary=pending.pop_front();var ticket:=generation
  if ticket!=active_generation:active_area=-1;active_generation=ticket
  var area:=int(ref.area)
  if active_area!=area:
   donor=C.read_original(media,area);active_area=area
  if not donor.get("ok",false) or donor.source_sha256!=ref.source_sha256:continue
  var row:=F.source_row(donor,int(ref.offset))
  if not row.ok:continue
  preview.configure(donor,row);preview.set_phase(7 if row.period>1 else 0)
  # Allow new donor textures and canvas geometry to settle before capture.
  await get_tree().process_frame
  await get_tree().process_frame
  if ticket!=generation:continue
  var img:Image
  var used:=Rect2i()
  # Some native single-face models are edge-on/back-facing at yaw zero.
  # Use the first visible actual camera view, not a fabricated icon.
  for yaw in 4:
   preview.orbit_quarter=yaw;preview._center_fixture(row);preview.queue_redraw()
   viewport.render_target_update_mode=SubViewport.UPDATE_ONCE
   await get_tree().process_frame
   await RenderingServer.frame_post_draw
   if ticket!=generation:break
   img=viewport.get_texture().get_image()
   if img!=null and not img.is_empty():
    used=img.get_used_rect()
    if used.size.x>8 and used.size.y>8:break
  if ticket!=generation or used.size.x<=0 or used.size.y<=0:continue
  var cropped:=img.get_region(used);var factor:=minf(60.0/used.size.x,60.0/used.size.y)
  cropped.resize(maxi(1,roundi(used.size.x*factor)),maxi(1,roundi(used.size.y*factor)),Image.INTERPOLATE_NEAREST)
  var square:=Image.create(64,64,false,Image.FORMAT_RGBA8);square.fill(Color.TRANSPARENT)
  square.blit_rect(cropped,Rect2i(Vector2i.ZERO,cropped.get_size()),(square.get_size()-cropped.get_size())/2)
  var texture:=ImageTexture.create_from_image(square);var id:=key(ref);icons[id]=texture;thumbnail_ready.emit(id,texture)
 running=false
