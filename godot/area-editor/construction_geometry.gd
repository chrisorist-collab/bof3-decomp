extends RefCounted
## Original parametric architecture, not a native map or native mesh donor.
## All geometry is constructed in native integer coordinates, and the only
## material data stored is a verified AREA palette reference.
const Doc:=preload("res://composite_document.gd")
var template:Dictionary
var roles:Dictionary
var face_count:=0
var native_window_cutouts:=false
var integrated_bays:Dictionary={}
static func build(settings:Dictionary,materials:Dictionary)->Dictionary:
	var maker:=new()
	return maker._build(settings,materials)

func _face(role:String,points:Array,uv:Array=[0,0,256,256],roof_underlay:bool=false)->void:
	var ref:Dictionary=roles.get(role,roles.get("wall",{})).duplicate(true)
	if ref.is_empty():return
	ref.x=face_count%16;ref.y=face_count/16
	template.pieces.append(ref)
	var vertices:Array=[]
	for p:Vector3 in points:vertices.append([roundi(p.x*64.0),roundi(p.y*64.0),roundi(p.z*16.0)])
	template.authored_mesh.append(vertices)
	if uv!=[0,0,256,256] and not template.has("authored_uv"):
		template.authored_uv=[]
		for _i in face_count:template.authored_uv.append([0,0,256,256])
	if template.has("authored_uv"):template.authored_uv.append(uv.duplicate())
	var surface_mode:=0
	if native_window_cutouts:
		if roof_underlay:surface_mode=3
		elif role in ["dormer_face","dormer_face_alt","front_bay","front_bay_alt"]:surface_mode=2
		elif role in ["window","entry_low","entry_high","gable_bay_low","gable_bay_high","gable_accent","gable"]:surface_mode=1
	if surface_mode!=0 and not template.has("authored_alpha_modes"):
		template.authored_alpha_modes=[]
		for _i in face_count:template.authored_alpha_modes.append(0)
	if template.has("authored_alpha_modes"):template.authored_alpha_modes.append(surface_mode)
	face_count+=1

func _wall_y(role:String,x0:float,x1:float,y:float,bottom:float,z0:float,z1:float)->void:
	_face(role,[Vector3(x0,y,z0),Vector3(x1,y,z1),Vector3(x0,y,bottom),Vector3(x1,y,bottom)])
func _wall_x(role:String,y0:float,y1:float,x:float,bottom:float,z0:float,z1:float)->void:
	_face(role,[Vector3(x,y1,z1),Vector3(x,y0,z0),Vector3(x,y1,bottom),Vector3(x,y0,bottom)])
func _roof(role:String,x0:float,x1:float,y0:float,y1:float,z0:float,z1:float,uv:Array=[0,0,256,256],roof_underlay:bool=false,source_south:bool=false)->void:
	var p:=[Vector3(x0,y0,z0),Vector3(x1,y0,z0),Vector3(x0,y1,z1),Vector3(x1,y1,z1)]
	_face(role,[p[2],p[0],p[3],p[1]] if source_south else p,uv,roof_underlay)
func _z(y:float,depth:int,eave:float,rise:float)->float:
	return eave+rise*(1.0-absf(y-float(depth)*0.5)/(float(depth)*0.5))
func _segments(start:float,end:float)->Array[float]:
	var out:Array[float]=[start]
	var current:=start
	while current+1.0<end-0.0001:
		current+=1.0;out.append(current)
	out.append(end)
	return out

func _build(s:Dictionary,m:Dictionary)->Dictionary:
	var w:=int(s.get("width",4));var d:=int(s.get("depth",4))
	if int(s.get("form",0))==1:return _build_box(s,m,w,d)
	if int(s.get("form",0))==2:return _build_tent(s,m,w,d)
	if int(s.get("form",0))==3:return _build_masonry(s,m,w,d)
	var eave:=float(s.get("eave",24));var rise:=float(s.get("pitch",14))
	var over:=float(s.get("overhang",8))/64.0
	var annex_w:=int(s.get("annex_width",0));var annex_d:=int(s.get("annex_depth",1))
	var dormers:=int(s.get("dormers",0));var gable_door:=bool(s.get("gable_door",false))
	var profile:=bool(s.get("profile_gable",false))
	var paired:=not profile and bool(s.get("paired_entrance",false))
	if paired and (not m.has("entry_low") or not m.has("entry_high")):return Doc.Codec.fail("Native paired entrance requires both full-height entrance bay swatches.")
	if paired:gable_door=true
	if profile and (d<4 or d%2!=0 or not m.has("entry_low") or not m.has("entry_high")):return Doc.Codec.fail("Profile gable requires an even depth of at least four cells and two entry bay materials.")
	if annex_w<0 or annex_w>=w or annex_d<1 or annex_d>2 or dormers<0 or dormers>2 or (dormers==2 and w<3):return Doc.Codec.fail("Choose an annex narrower than the main house and room for the dormers.")
	if w<2 or w>8 or d<2 or d>8 or eave<8 or eave>64 or rise<4 or rise>32 or over<0 or over>0.5 or eave+rise+14>127:return Doc.Codec.fail("Choose a 2–8 cell footprint and native-range height.")
	if not m.has("wall") or not m.has("roof"):return Doc.Codec.fail("Choose wall and roof source art first.")
	for r in m:
		var ref:Variant=m[r]
		if not ref is Dictionary or ref.size()!=6 or not ref.has_all(["area","source_sha256","offset","category","x","y"]) or int(ref.category) not in [1,2,3]:return Doc.Codec.fail("Use static floor, wall or scene swatches as construction materials.")
	roles=m
	native_window_cutouts=bool(s.get("native_window_cutouts",false))
	if native_window_cutouts and (m.has("bay_backing") or m.has("dormer_backing")):return Doc.Codec.fail("Choose source-style window cutouts or recessed window backing, not both.")
	# A full-height authored facade replaces the wall and dormer front.
	for n in 2:
		var role:="front_bay_alt" if n==1 else "front_bay"
		if not m.has(role):continue
		if n>=dormers or int(s.get("dormer_width",44))!=64 or int(s.get("dormer_inset",15))!=0:
			return Doc.Codec.fail("Full facade bays require an existing front dormer, width 64 and inset 0.")
		var cx:=_dormer_center(s,w,dormers,n,false)
		var bay:=roundi(cx-0.5)
		if not is_equal_approx(cx,float(bay)+0.5) or bay<annex_w or bay<0 or bay>=w or integrated_bays.has(bay):
			return Doc.Codec.fail("Full facade bays must align to an unobstructed wall cell; adjust dormer spacing or lean-to width.")
		integrated_bays[bay]=role
	template=Doc.new_document()
	template.name=str(s.get("name","Original cottage")).left(100)
	template.width=16;template.height=8;template.anchor_x=0;template.anchor_y=0
	template.collision_width=w;template.collision_height=d+(annex_d if annex_w>0 else 0)
	if annex_w>0:
		template.authored_footprint=[]
		for y in d+annex_d:
			for x in w if y<d else annex_w:template.authored_footprint.append([x,y])
	template.solid=bool(s.get("solid",true));template.facing=int(s.get("facing",0))
	template.authored_mesh=[]
	var eps:=1.0/64.0
	var trim:bool=m.has("trim")
	var beam:bool=m.has("beam")
	# Full-height walls, with gable geometry independent from the facade panels.
	var native_side:=m.has("wall_native") or m.has("wall_native_south")
	var side_south:=m.has("wall_native_south")
	for x in w:
		var side_role:="wall_native_south" if side_south else ("wall_native" if native_side else "wall")
		if native_side and m.has("wall_native_alt") and (w-1-x)%2==1:side_role="wall_native_alt"
		for y in [0.0,float(d)]:
			if y==float(d) and integrated_bays.has(x):continue
			if side_south:_face(side_role,[Vector3(x+1,y,eave),Vector3(x,y,eave),Vector3(x+1,y,0),Vector3(x,y,0)])
			else:_wall_y(side_role,x,x+1,y,0.0,eave,eave)
	for y in d:
		_wall_x("side",y,y+1,0.0,0.0,eave,eave)
		if not profile and not paired:_wall_x("side",y,y+1,w,0.0,eave,eave)
		elif profile:
			# Independently authored floor-to-roof facade bays. A tall
			# native art panel can span the complete sloped gable profile
			# instead of being squashed into a tiny door decal.
			var role:="gable_bay_low" if y<d/2 else "gable_bay_high"
			if y==d/2-1:role="entry_low"
			elif y==d/2:role="entry_high"
			if not m.has(role):role="side" if m.has("side") else "wall"
			_wall_x(role,y,y+1,w,0,_z(y,d,eave,rise),_z(y+1,d,eave,rise))
	var slopes:Array[float]=_segments(0.0,float(d)*0.5)
	var rear:=_segments(float(d)*0.5,d)
	slopes.append_array(rear.slice(1))
	for j in slopes.size()-1:
		var a:=slopes[j];var b:=slopes[j+1]
		var z0:=_z(a,d,eave,rise);var z1:=_z(b,d,eave,rise)
		_wall_x("gable",a,b,0.0,eave,z0,z1)
		if not profile and not paired:_wall_x("gable",a,b,w,eave,z0,z1)
	if paired:
		# Native McNeil entrance art is a pair of complete one-cell gable
		# bays, not a tiny door sticker. Both meet exactly at the ridge
		# and at ground level. Split the surrounding wall at the actual
		# bay boundaries, including odd-depth buildings, with no backing
		# wall or overlapping window behind the entrance panels.
		var center:=float(d)*0.5
		var start:=center-1.0;var end:=center+1.0
		for interval in [[0.0,start],[end,float(d)]]:
			if interval[1]-interval[0]<0.0001:continue
			var edges:=_segments(interval[0],interval[1])
			for j in edges.size()-1:
				var y0:float=edges[j];var y1:float=edges[j+1]
				_wall_x("side",y0,y1,w,0.0,eave,eave)
				_wall_x("gable",y0,y1,w,eave,_z(y0,d,eave,rise),_z(y1,d,eave,rise))
		_wall_x("entry_low",start,center,w,0.0,_z(start,d,eave,rise),_z(center,d,eave,rise))
		_wall_x("entry_high",center,end,w,0.0,_z(center,d,eave,rise),_z(end,d,eave,rise))
	# Separate fixed-size door and window panels. Their aspect does not
	# depend on roof pitch or the gable's variable wall height.
	var door_x:=float(w)*0.5
	if m.has("door") and not profile and not paired:
		var door_h:=minf(eave-2.0,clampf(float(s.get("door_height",20)),8,36))
		var half:=clampf(float(s.get("door_width",48)),24,64)/128.0
		if gable_door:
			var cy:=float(d)*0.5
			_wall_x("door",cy-half,cy+half,w+eps,0.0,door_h,door_h)
			if m.has("entry_frame"):
				var post:=0.109375
				for y in [cy-half-post,cy+half]:
					_wall_x("entry_frame",y,y+post,w+2*eps,0,door_h,door_h)
				_wall_x("entry_frame",cy-half-post,cy+half+post,w+2*eps,door_h-0.75,door_h+1.0,door_h+1.0)
			if m.has("gable_accent") and rise>=6:
				var accent_top:=eave+minf(6,rise*0.7)
				_wall_x("gable_accent",cy-0.22,cy+0.22,w+eps,eave+1,accent_top,accent_top)
		else:
			if _overlaps_integrated(door_x-half,door_x+half):return Doc.Codec.fail("Front door overlaps a full facade bay; use a gable entrance or different bay.")
			_wall_y("door",door_x-half,door_x+half,d+eps,0.0,door_h,door_h)
	if m.has("window"):
		var low:=maxf(4.0,eave*0.32);var high:=minf(eave-2.0,low+clampf(float(s.get("window_height",10)),4,24))
		var half:=clampf(float(s.get("window_width",44)),16,64)/128.0
		if high>low:
			var front_bay:=int(s.get("front_window_bay",0))
			var positions:Array=[0.65,float(w)-0.65] if front_bay==0 else [clampf(float(front_bay)-0.5,0.5,float(w)-0.5)]
			for x in positions:
				if gable_door or profile or absf(float(x)-door_x)>0.65:
					if not native_side and float(x)-half>=annex_w and not _overlaps_integrated(float(x)-half,float(x)+half):_wall_y("window",x-half,x+half,d+eps,low,high,high)
			for x in [0.65,float(w)-0.65]:
				if not native_side and (gable_door or profile or absf(float(x)-door_x)>0.65):_wall_y("window",x-half,x+half,-eps,low,high,high)
			var cy:=float(d)*0.5
			if not gable_door and not profile:_wall_x("window",cy-half,cy+half,w+eps,low,high,high)
			_wall_x("window",cy-half,cy+half,-eps,low,high,high)
	if beam:
		for x in [0.125,float(w)-0.125]:
			if not native_side and not _overlaps_integrated(x-0.125,x+0.125):_wall_y("beam",x-0.125,x+0.125,d+eps,0.0,eave,eave)
			if not native_side:_wall_y("beam",x-0.125,x+0.125,-eps,0.0,eave,eave)
		for y in [0.125,float(d)-0.125]:
			if not profile and (not paired or (y+0.125<=float(d)*0.5-1.0 or y-0.125>=float(d)*0.5+1.0)):_wall_x("beam",y-0.125,y+0.125,w+eps,0.0,eave,eave)
			_wall_x("beam",y-0.125,y+0.125,-eps,0.0,eave,eave)
	# Roof is actual elevated, inclined geometry with an optional eave.
	# Keep every panel smaller than the signed native per-cell span.
	var xs:=_segments(-over,float(w)+over)
	if bool(s.get("aligned_courses",false)):
		xs.clear()
		if over>0.0:xs.append(-over)
		for i in range(w+1):xs.append(float(i))
		if over>0.0:xs.append(float(w)+over)
	var ys:=_segments(-over,float(d)*0.5)
	var front:=_segments(float(d)*0.5,float(d)+over)
	ys.append_array(front.slice(1))
	# Explicit roof courses separate ridge artwork from the lower eaves.
	if m.has("roof_ridge") or m.has("roof_mid"):
		ys=[-over,0.0,float(d)*0.25,float(d)*0.5,float(d)*0.75,float(d),float(d)+over]
		if m.has("roof_mid"):ys=[-over,0.0,float(d)/6.0,float(d)/3.0,float(d)*0.5,float(d)*2.0/3.0,float(d)*5.0/6.0,float(d),float(d)+over]
		if over==0.0:ys=ys.slice(1,ys.size()-1)
		var detailed:Array[float]=[ys[0]]
		for j in ys.size()-1:detailed.append_array(_segments(ys[j],ys[j+1]).slice(1))
		ys=detailed
	for ix in xs.size()-1:
		var x0:=xs[ix];var x1:=xs[ix+1]
		for iy in ys.size()-1:
			var y0:=ys[iy];var y1:=ys[iy+1]
			var mid:=(y0+y1)*0.5
			var role:="roof" if mid>=float(d)*0.5 else ("roof_shade" if m.has("roof_shade") else "roof")
			var distance:=absf(mid-float(d)*0.5)/float(d)
			if m.has("roof_ridge") and distance<(1.0/6.0 if m.has("roof_mid") else 0.25):
				role="ridge_shade" if mid<float(d)*0.5 and m.has("ridge_shade") else "roof_ridge"
			elif m.has("roof_mid") and distance<1.0/3.0:role="roof_mid"
			if role=="roof" and m.has("roof_south"):role="roof_south"
			if not _roof_opening(s,w,d,dormers,x0,x1,y0,y1):_roof(role,x0,x1,y0,y1,_z(y0,d,eave,rise),_z(y1,d,eave,rise),[0,0,256,256],true,m.has("roof_south"))
		if trim:
			for y in [-over,float(d)+over]:
				var z:=_z(y,d,eave,rise)
				_wall_y("trim",x0,x1,y,z-1.5,z,z)
	if trim:
		for iy in ys.size()-1:
			var y0:=ys[iy];var y1:=ys[iy+1]
			var z0:=_z(y0,d,eave,rise);var z1:=_z(y1,d,eave,rise)
			for x in [-over,float(w)+over]:
				_face("trim",[Vector3(x,y1,z1),Vector3(x,y0,z0),Vector3(x,y1,z1-1.5),Vector3(x,y0,z0-1.5)])
	# Independently positioned dormer volumes; choose shallow shed or flat
	# caps. Rear dormers use the opposite slope without copying scene pieces.
	var rear_dormers:=int(s.get("rear_dormers",0))
	if rear_dormers<0 or rear_dormers>2 or (rear_dormers==2 and w<3):return Doc.Codec.fail("Rear dormer count exceeds the roof span.")
	if not _make_dormers(s,m,w,d,eave,rise,dormers,false):return Doc.Codec.fail("Dormers must remain on the roof span.")
	if not _make_dormers(s,m,w,d,eave,rise,rear_dormers,true):return Doc.Codec.fail("Rear dormers must remain on the roof span.")
	# Attached lean-to: a full volume with its own sloped wooden roof,
	# walls, fascia and a non-rectangular collision footprint.
	if annex_w>0:
		var roof_back:=eave*clampf(float(s.get("annex_back_pct",91)),55,100)/100.0
		var roof_front:=eave*clampf(float(s.get("annex_front_pct",48)),20,70)/100.0
		if roof_back<=roof_front:return Doc.Codec.fail("Lean-to roof must descend away from the cottage.")
		var a_wall:="annex_wall" if m.has("annex_wall") else "wall"
		var a_roof:="annex_roof" if m.has("annex_roof") else "roof"
		for x in annex_w:
			_wall_y(a_wall,x,x+1,d+annex_d,0,roof_front,roof_front)
			for j in annex_d:
				var z0:=lerpf(roof_back,roof_front,float(j)/annex_d);var z1:=lerpf(roof_back,roof_front,float(j+1)/annex_d)
				_roof(a_roof,x,x+1,d+j,d+j+1,z0,z1)
		for j in annex_d:
			var z0:=lerpf(roof_back,roof_front,float(j)/annex_d);var z1:=lerpf(roof_back,roof_front,float(j+1)/annex_d)
			var side_role:="annex_side" if m.has("annex_side") else a_wall
			_wall_x(side_role,d+j,d+j+1,0,0,z0,z1)
			_wall_x(side_role,d+j,d+j+1,annex_w,0,z0,z1)
	if m.has("chimney"):
		var half_ch:=clampf(float(s.get("chimney_width",32)),24,64)/128.0
		var cx:=clampf(float(w)*float(s.get("chimney_x_pct",68))/100.0,half_ch,float(w)-half_ch)
		var cy:=clampf(float(d)*float(s.get("chimney_y_pct",50))/100.0,half_ch,float(d)-half_ch)
		var x0:=cx-half_ch;var x1:=cx+half_ch;var y0:=cy-half_ch;var y1:=cy+half_ch
		var bottom:=minf(_z(y0,d,eave,rise),_z(y1,d,eave,rise))-1.0
		var top:=maxf(maxf(_z(y0,d,eave,rise),_z(y1,d,eave,rise))+1.0,_z(cy,d,eave,rise)+clampf(float(s.get("chimney_rise",9)),4,20))
		if top>127.0:return Doc.Codec.fail("Chimney exceeds native height range.")
		var body_top:=top-minf(clampf(float(s.get("chimney_band_height",2)),1,5),top-bottom-1.0) if m.has("chimney_band") else top
		var exact_seat:=bool(s.get("chimney_profile",false))
		var b0:=_z(y0,d,eave,rise) if exact_seat else bottom
		var b1:=_z(y1,d,eave,rise) if exact_seat else bottom
		if exact_seat and (y0<float(d)*0.5 and y1>float(d)*0.5):return Doc.Codec.fail("Roof-fitted chimney must sit on one roof slope; move it or disable roof fitting.")
		var side_role:="chimney_side" if m.has("chimney_side") else "chimney"
		_wall_y("chimney",x0,x1,y0,b0,body_top,body_top)
		_wall_y("chimney",x0,x1,y1,b1,body_top,body_top)
		for x in [x0,x1]:_face(side_role,[Vector3(x,y1,body_top),Vector3(x,y0,body_top),Vector3(x,y1,b1),Vector3(x,y0,b0)])
		if m.has("chimney_band"):
			_wall_y("chimney_band",x0,x1,y0,body_top,top,top)
			_wall_y("chimney_band",x0,x1,y1,body_top,top,top)
			_wall_x("chimney_band",y0,y1,x0,body_top,top,top)
			_wall_x("chimney_band",y0,y1,x1,body_top,top,top)
		if bool(s.get("hollow_chimney",false)):
			var rim:="chimney_rim" if m.has("chimney_rim") else "chimney"
			var lip:=clampf(float(s.get("chimney_lip",4)),0,12)/64.0
			var opening:=clampf(float(s.get("chimney_open_pct",0)),0,80)
			var dx:=half_ch*(1.0-opening/100.0) if opening>=20 else minf(0.125,half_ch*0.375)
			var recess:=top-clampf(float(s.get("chimney_recess",5)),1,12)
			# Slice one native cap swatch across individually authored rim
			# surfaces; retain an actual hollow opening and recessed bottom.
			var cropped:=m.has("chimney_cap")
			var cap:="chimney_cap" if cropped else rim
			var shift_x:=float(s.get("chimney_open_x",0))/64.0
			var shift_y:=float(s.get("chimney_open_y",0))/64.0
			if absf(shift_x)>=dx or absf(shift_y)>=dx:return Doc.Codec.fail("Chimney opening must stay inside the cap.")
			var hx0:=roundf((x0+dx+shift_x)*64)/64.0;var hx1:=roundf((x1-dx+shift_x)*64)/64.0
			var hy0:=roundf((y0+dx+shift_y)*64)/64.0;var hy1:=roundf((y1-dx+shift_y)*64)/64.0
			var u0:=clampi(roundi(256*(hx0-x0+lip)/(2*(half_ch+lip))),1,254)
			var u1:=clampi(roundi(256*(hx1-x0+lip)/(2*(half_ch+lip))),u0+1,255)
			var v0:=clampi(roundi(256*(hy0-y0+lip)/(2*(half_ch+lip))),1,254)
			var v1:=clampi(roundi(256*(hy1-y0+lip)/(2*(half_ch+lip))),v0+1,255)
			var full:=[0,0,256,256]
			_roof(cap,x0-lip,x1+lip,y0-lip,hy0,top,top,[0,0,256,v0] if cropped else full)
			_roof(cap,x0-lip,x1+lip,hy1,y1+lip,top,top,[0,v1,256,256] if cropped else full)
			_roof(cap,x0-lip,hx0,hy0,hy1,top,top,[0,v0,u0,v1] if cropped else full)
			_roof(cap,hx1,x1+lip,hy0,hy1,top,top,[u1,v0,256,v1] if cropped else full)
			var cap_cavity:=cropped and bool(s.get("chimney_cap_cavity",false))
			var inner:=cap if cap_cavity else ("chimney_inner" if m.has("chimney_inner") else "chimney")
			var interior_uv:=[u0,v0,u1,v1] if cap_cavity else full
			for y in [hy0,hy1]:_face(inner,[Vector3(hx0,y,top),Vector3(hx1,y,top),Vector3(hx0,y,recess),Vector3(hx1,y,recess)],interior_uv)
			for x in [hx0,hx1]:_face(inner,[Vector3(x,hy1,top),Vector3(x,hy0,top),Vector3(x,hy1,recess),Vector3(x,hy0,recess)],interior_uv)
			_roof(inner,hx0,hx1,hy0,hy1,recess,recess,interior_uv)
		else:_roof("chimney",x0-0.0625,x1+0.0625,y0-0.0625,y1+0.0625,top,top)
	if face_count>128:return Doc.Codec.fail("This building has %d faces; reduce size or optional detail to fit 128 native quads."%face_count)
	return {"ok":true,"template":template,"faces":face_count}

## Omit sloped tiles wholly covered by a flush dormer. The dormer's
## own front, cheeks and cap form the new roof opening; no geometry is
## copied from the native source.
func _roof_opening(s:Dictionary,w:int,d:int,count:int,x0:float,x1:float,y0:float,y1:float)->bool:
	if not bool(s.get("dormer_opening",false)):return false
	for rear in [false,true]:
		var n_total:=int(s.get("rear_dormers",0)) if rear else count
		for n in n_total:
			var cx:=_dormer_center(s,w,n_total,n,rear)
			var half:=clampf(float(s.get("dormer_width",44)),24,64)/128.0
			var yf:=float(d)-clampf(float(s.get("dormer_inset",15)),0,48)/64.0
			var yb:=maxf(float(d)*0.5+0.08,yf-clampf(float(s.get("dormer_depth",34)),16,64)/64.0)
			if rear:yf=float(d)-yf;yb=float(d)-yb
			if x0>=cx-half-0.00001 and x1<=cx+half+0.00001 and y0>=minf(yf,yb)-0.00001 and y1<=maxf(yf,yb)+0.00001:return true
	return false

func _overlaps_integrated(x0:float,x1:float)->bool:
	for bay:int in integrated_bays:
		if x0<float(bay)+1.0 and x1>float(bay):return true
	return false

func _dormer_center(s:Dictionary,w:int,count:int,n:int,rear:bool)->float:
	var cx:=(float(n)+0.5)*float(w)/count
	if rear and count==1:cx=float(w)*clampf(float(s.get("rear_dormer_x",70)),10,90)/100.0
	if count==2 and int(s.get("dormer_spacing",0))>0:cx=float(w)*0.5+(float(n)*2.0-1.0)*float(s.dormer_spacing)/128.0
	return cx

func _make_dormers(s:Dictionary,m:Dictionary,w:int,d:int,eave:float,rise:float,count:int,rear:bool)->bool:
	for n in count:
		var cx:=_dormer_center(s,w,count,n,rear)
		var half_d:=clampf(float(s.get("dormer_width",44)),24,64)/128.0
		if cx-half_d<0 or cx+half_d>w:return false
		var x0:=cx-half_d;var x1:=cx+half_d
		var yf:=float(d)-clampf(float(s.get("dormer_inset",15)),0,48)/64.0
		var yb:=maxf(float(d)*0.5+0.08,yf-clampf(float(s.get("dormer_depth",34)),16,64)/64.0)
		if yf<=yb:return false
		if rear:yf=float(d)-yf;yb=float(d)-yb
		var zf:=_z(yf,d,eave,rise);var zb:=_z(yb,d,eave,rise)
		var flat:=bool(s.get("dormer_flat",false))
		var topf:=maxf(zf+clampf(float(s.get("dormer_height",6)),4,16),zb if flat else zb-1.0)
		var topb:=topf if flat else maxf(zb+0.5,topf+1.5)
		var face_role:="dormer_face_alt" if n%2==1 and m.has("dormer_face_alt") else ("dormer_face" if m.has("dormer_face") else ("window" if m.has("window") else "wall"))
		var full_bay:bool=not rear and integrated_bays.has(roundi(cx-0.5)) and m.has("front_bay_alt" if n==1 else "front_bay")
		if full_bay:
			_wall_y(integrated_bays[roundi(cx-0.5)],x0,x1,yf,0,topf,topf)
			# Transparent glass in native facade art must not reveal the
			# opposing wall or roof. A separate recessed interior surface
			# uses independently selected native art, never generated pixels.
			if m.has("bay_backing"):_wall_y("bay_backing",x0,x1,yf-1.0/64.0,0,topf,topf)
		else:
			_wall_y(face_role,x0,x1,yf,zf,topf,topf)
			if m.has("dormer_backing"):_wall_y("dormer_backing",x0,x1,yf+(1.0/64.0 if rear else -1.0/64.0),zf,topf,topf)
		var cheek:="dormer_rear_side" if rear and m.has("dormer_rear_side") else ("dormer_side" if m.has("dormer_side") else "wall")
		_face(cheek,[Vector3(x0,yf,topf),Vector3(x0,yb,topb),Vector3(x0,yf,zf),Vector3(x0,yb,zb)])
		if rear:_face(cheek,[Vector3(x1,yb,topb),Vector3(x1,yf,topf),Vector3(x1,yb,zb),Vector3(x1,yf,zf)])
		else:_face(cheek,[Vector3(x1,yf,topf),Vector3(x1,yb,topb),Vector3(x1,yf,zf),Vector3(x1,yb,zb)])
		var roof_role:="dormer_rear_roof" if rear and m.has("dormer_rear_roof") else ("dormer_roof_alt" if n%2==1 and m.has("dormer_roof_alt") else ("dormer_roof" if m.has("dormer_roof") else "roof"))
		var lip:=clampf(float(s.get("dormer_lip",4)),0,12)/64.0
		if rear:_roof(roof_role,x0-lip,x1+lip,yf-lip,yb,topf,topb)
		else:_roof(roof_role,x0-lip,x1+lip,yb,yf+lip,topb,topf)
	return true

## Closed, low native-sized volumes for garden beds, hedges, platforms and
## retaining blocks. Native terrain stores only two descending wall sides,
## which is insufficient for a user-authored object viewed from any orbit.
## This form authors all four faces and a top; no original record is cloned.
func _build_box(s:Dictionary,m:Dictionary,w:int,d:int)->Dictionary:
	var height:=float(s.get("box_height",3))
	if w<1 or d<1 or w>8 or d>8 or height<1 or height>16:return Doc.Codec.fail("Choose a 1-8 cell raised box and height 1-16.")
	if not m.has("wall") or not m.has("roof"):return Doc.Codec.fail("Choose side and top art first.")
	for r in m:
		var ref:Variant=m[r]
		if not ref is Dictionary or ref.size()!=6 or not ref.has_all(["area","source_sha256","offset","category","x","y"]) or int(ref.category) not in [1,2,3]:return Doc.Codec.fail("Use static native material swatches.")
	roles=m
	template=Doc.new_document();template.name=str(s.get("name","Raised planter")).left(100)
	template.width=16;template.height=8;template.anchor_x=0;template.anchor_y=0
	template.collision_width=w;template.collision_height=d
	template.solid=bool(s.get("solid",true));template.facing=int(s.get("facing",0));template.authored_mesh=[]
	var shape:=int(s.get("box_shape",0))
	var thick:=int(s.get("box_arm",1))
	if shape not in [0,1,2] or (shape!=0 and (thick<1 or thick>=d or thick>=w or (shape==2 and 2*thick>=w))):
		return Doc.Codec.fail("Choose a valid raised border thickness and enough room for the open interior.")
	var occupied:Dictionary={}
	for y in d:
		for x in w:
			if shape==0 or y<thick or x<thick or (shape==2 and x>=w-thick):occupied[Vector2i(x,y)]=true
	if shape!=0:
		template.authored_footprint=[]
		for cell:Vector2i in occupied:template.authored_footprint.append([cell.x,cell.y])
	for cell:Vector2i in occupied:
		var x:=cell.x;var y:=cell.y
		_roof("roof",x,x+1,y,y+1,height,height)
		if not occupied.has(cell+Vector2i.UP):_wall_y("wall",x,x+1,y,0,height,height)
		if not occupied.has(cell+Vector2i.DOWN):_wall_y("wall",x,x+1,y+1,0,height,height)
		if not occupied.has(cell+Vector2i.LEFT):_wall_x("side",y,y+1,x,0,height,height)
		if not occupied.has(cell+Vector2i.RIGHT):_wall_x("side",y,y+1,x+1,0,height,height)
	if face_count>128:return Doc.Codec.fail("Raised box exceeds the 128-face object budget.")
	return {"ok":true,"template":template,"faces":face_count}

## Fabric shelter with a steep shoulder, shallow ridge and real front opening.
## Per-bay swatch overrides are optional; the regular roof and wall roles
## remain enough to create a completely new shelter.
func _tent_z(x:float,w:int,eave:float,ridge:float,shoulder:float,shoulder_width:float)->float:
	var local:=minf(x,float(w)-x)
	if local<=shoulder_width:return lerpf(eave,shoulder,local/shoulder_width)
	return lerpf(shoulder,ridge,(local-shoulder_width)/(float(w)*0.5-shoulder_width))

func _build_tent(s:Dictionary,m:Dictionary,w:int,d:int)->Dictionary:
	var eave:=float(s.get("tent_eave",0));var ridge:=float(s.get("tent_ridge",24));var shoulder:=float(s.get("tent_shoulder",16));var shoulder_width:=float(s.get("tent_shoulder_width",1))
	var entry:=int(s.get("tent_entry_width",2));var entry_height:=float(s.get("tent_entry_height",12))
	if w<4 or w>8 or w%2!=0 or d<1 or d>8 or shoulder_width<1 or shoulder_width>=float(w)*0.5 or eave<0 or shoulder<eave or ridge<=shoulder or ridge>64:return Doc.Codec.fail("Choose an even tent width (4-8), shoulder inside the roof span, and increasing roof heights.")
	if entry<0 or entry%2!=0 or entry>=w or entry_height<1 or entry_height>=ridge:return Doc.Codec.fail("Choose an even centered entrance width smaller than the shelter, and a height under the ridge.")
	if not m.has("wall") or not m.has("roof"):return Doc.Codec.fail("Choose cloth wall and roof swatches first.")
	for r in m:
		var ref:Variant=m[r]
		if not ref is Dictionary or ref.size()!=6 or not ref.has_all(["area","source_sha256","offset","category","x","y"]) or int(ref.category) not in [1,2,3]:return Doc.Codec.fail("Use static native material swatches.")
	roles=m;template=Doc.new_document();template.name=str(s.get("name","Original shelter")).left(100)
	template.width=16;template.height=8;template.anchor_x=0;template.anchor_y=0;template.collision_width=w;template.collision_height=d
	template.solid=bool(s.get("solid",true));template.facing=int(s.get("facing",0));template.authored_mesh=[]
	var entry_start:=(w-entry)/2;var entry_end:=entry_start+entry
	var vent_x:=int(s.get("tent_vent_x",0))-1;var vent_y:=int(s.get("tent_vent_y",1))-1
	var vent:=vent_x>=0
	if vent and (vent_x>=w or vent_y<0 or vent_y>=d or not m.has("tent_vent_top")):return Doc.Codec.fail("Select a valid roof vent bay and top material.")
	# The shelter's perimeter can be solid while its doorway/interior remain
	# open. A full solid footprint is still an available design choice.
	if bool(s.get("tent_perimeter",true)):
		template.authored_footprint=[]
		for y in d:
			for x in w:
				if y==0 or x==0 or x==w-1 or (y==d-1 and (x<entry_start or x>=entry_end)):template.authored_footprint.append([x,y])
	for x in w:
		var z0:=_tent_z(x,w,eave,ridge,shoulder,shoulder_width)
		var z1:=_tent_z(x+1,w,eave,ridge,shoulder,shoulder_width)
		for y in d:
			var band:="front" if y==d-1 else ("back" if y==0 else "mid")
			var role:="tent_%s_%d"%[band,x+1]
			if not m.has(role):role="tent_"+band
			if not m.has(role):role="roof"
			if vent and x==vent_x and y==vent_y:
				# Closed raised/level roof bay, independently textured on
				# all visible sides. Its bottom follows the canopy slope.
				var top:=maxf(z0,z1)+clampf(float(s.get("tent_vent_raise",0)),0,12)
				_roof("tent_vent_top",x,x+1,y,y+1,top,top)
				var end_role:="tent_vent_front" if m.has("tent_vent_front") else "wall"
				var side_role:="tent_vent_side" if m.has("tent_vent_side") else end_role
				for edge_y in [y,y+1]:
					if top>minf(z0,z1):_face(end_role,[Vector3(x,edge_y,top),Vector3(x+1,edge_y,top),Vector3(x,edge_y,z0),Vector3(x+1,edge_y,z1)])
				if top>z0:_wall_x(side_role,y,y+1,x,z0,top,top)
				if top>z1:_wall_x(side_role,y,y+1,x+1,z1,top,top)
			else:_face(role,[Vector3(x,y,z0),Vector3(x+1,y,z1),Vector3(x,y+1,z0),Vector3(x+1,y+1,z1)])
		if maxf(z0,z1)>0:
			var back:="tent_back_wall" if m.has("tent_back_wall") else "wall"
			_wall_y(back,x,x+1,0,0,z0,z1)
			var front:="tent_wall_%d"%(x+1)
			if not m.has(front):front="wall"
			if x>=entry_start and x<entry_end:
				var opening:=minf(entry_height,minf(z0,z1)-1.0)
				if opening<=0:return Doc.Codec.fail("The fabric opening exceeds the shoulder; narrow the entrance or raise the roof.")
				var crop:=clampi(roundi(256*(1.0-opening/((z0+z1)*0.5))),1,255)
				_face(front,[Vector3(x,d,z0),Vector3(x+1,d,z1),Vector3(x,d,opening),Vector3(x+1,d,opening)],[0,0,256,crop])
				# Optional interior shade/lining is recessed, not part of
				# the entrance plane or its collision footprint.
				var recess:=clampf(float(s.get("tent_entry_shade",0)),0,64)/64.0
				if recess>0:_face(front,[Vector3(x,d-recess,opening),Vector3(x+1,d-recess,opening),Vector3(x,d-recess,0),Vector3(x+1,d-recess,0)],[0,crop,256,256])
			else:_wall_y(front,x,x+1,d,0,z0,z1)
	if eave>0:
		for y in d:
			_wall_x("side",y,y+1,0,0,eave,eave)
			_wall_x("side",y,y+1,w,0,eave,eave)
	# Guy-lines are independently authored one-cell surface strips. The
	# local source rope material supplies alpha, not native geometry.
	if m.has("tent_rope") and bool(s.get("tent_rope_enabled",true)):
		var attach:=clampf(float(s.get("tent_rope_height",14)),1,ridge)
		var stake:=clampf(float(s.get("tent_stake_height",2)),0,8)
		var extension:=clampf(float(s.get("tent_rope_extension",64)),16,64)/64.0
		for side in [0,1]:
			var left:float=-extension if side==0 else float(w)-1.0
			var right:float=1.0 if side==0 else float(w)+extension
			var first:=stake if side==0 else attach;var last:=attach if side==0 else stake
			var lift:=float(s.get("tent_rope_back_lift",4)) if side==0 else float(s.get("tent_rope_right_lift",4))
			var rope_role:="tent_rope_right" if side==1 and m.has("tent_rope_right") else "tent_rope"
			var middle:=(left+right)*0.5;var zmid:=(first+last)*0.5
			_face(rope_role,[Vector3(left,d-1,first+lift),Vector3(middle,d-1,zmid+lift),Vector3(left,d,first),Vector3(middle,d,zmid)])
			_face(rope_role,[Vector3(middle,d-1,zmid+lift),Vector3(right,d-1,last+lift),Vector3(middle,d,zmid),Vector3(right,d,last)])
	if face_count>128:return Doc.Codec.fail("Tent exceeds the 128-face object budget; use smaller dimensions.")
	return {"ok":true,"template":template,"faces":face_count}
## Independent full-volume masonry. The source temple's freestanding
## pillars are single raised native cells, with distinct cap and south/east
## wall art. Build equivalent geometry from geometric parameters, never
## original placement records. A portal adds actual overhead stone and
## preserves the open passage in the native cell collision footprint.
func _masonry_rect(x0:float,x1:float,y0:float,y1:float,z0:float,z1:float,front:String,side:String,cap:String,bottom:String="")->void:
	if x1<=x0 or y1<=y0 or z1<=z0:return
	var xs:=_segments(x0,x1);var ys:=_segments(y0,y1)
	for i in range(xs.size()-1):
		var a:=xs[i];var b:=xs[i+1]
		_wall_y(front,a,b,y0,z0,z1,z1);_wall_y(front,a,b,y1,z0,z1,z1)
		for j in range(ys.size()-1):
			var c:=ys[j];var d:=ys[j+1]
			if not cap.is_empty():_roof(cap,a,b,c,d,z1,z1)
			if not bottom.is_empty():_roof(bottom,a,b,c,d,z0,z0)
	for j in range(ys.size()-1):
		_wall_x(side,ys[j],ys[j+1],x0,z0,z1,z1);_wall_x(side,ys[j],ys[j+1],x1,z0,z1,z1)

func _masonry_role(name:String,fallback:String)->String:
	return name if roles.has(name) else fallback

func _masonry_column(x:int,y:int,height:float,plinth:float,cap:float,shaft:float,over:float)->void:
	var a:=float(x)+(1.0-shaft)*0.5;var b:=a+shaft
	var c:=float(y)+(1.0-shaft)*0.5;var d:=c+shaft
	var south:=_masonry_role("masonry_column_south","wall");var east:=_masonry_role("masonry_column_east","side")
	if not roles.has(east):east=south
	var top:=_masonry_role("masonry_column_top","roof")
	var aa:=a-over;var bb:=b+over;var cc:=c-over;var dd:=d+over
	if plinth>0:
		_masonry_rect(aa,bb,cc,dd,0,plinth,_masonry_role("masonry_plinth","trim"),_masonry_role("masonry_plinth_side",east),_masonry_role("masonry_plinth_top",top))
	_masonry_rect(a,b,c,d,plinth,height-cap,south,east,top if cap==0 else "")
	if cap>0:
		_masonry_rect(aa,bb,cc,dd,height-cap,height,_masonry_role("masonry_cap",south),_masonry_role("masonry_cap_side",east),_masonry_role("masonry_cap_top",top),top if over>0 else "")

func _build_masonry(s:Dictionary,m:Dictionary,w:int,d:int)->Dictionary:
	var mode:=int(s.get("masonry_mode",1));var clear:=float(s.get("masonry_clear_height",24))
	var passage:=int(s.get("masonry_open_width",2));var wall_depth:=int(s.get("masonry_wall_depth",1));var lintel:=float(s.get("masonry_lintel_height",8))
	var tiers:=int(s.get("masonry_tiers",2));var tier_height:=float(s.get("masonry_tier_height",12));var inset:=float(s.get("masonry_tier_inset",8))/64.0
	var columns:=int(s.get("masonry_front_columns",2));var shaft:=float(s.get("masonry_column_width",64))/64.0
	var plinth:=float(s.get("masonry_plinth_height",0));var cap:=float(s.get("masonry_cap_height",0));var over:=float(s.get("masonry_column_overhang",0))/64.0
	var wing:=int(s.get("masonry_wing_depth",0));var hood:=int(s.get("masonry_hood_depth",0));var hood_rise:=float(s.get("masonry_hood_rise",8));var hood_lip:=float(s.get("masonry_hood_lip",0))
	var jambs:=bool(s.get("masonry_hood_jambs",true));var spread:=int(s.get("masonry_column_spread",0))
	if mode not in [0,1] or clear<8 or clear>64 or shaft<0.5 or shaft>1 or plinth<0 or cap<0 or plinth+cap>=clear or over<0 or over>0.25:return Doc.Codec.fail("Choose a valid native-scale column height, shaft, base and cap.")
	if not m.has("wall") or not m.has("roof"):return Doc.Codec.fail("Choose native masonry wall and top swatches first.")
	if mode==0:w=1;d=1
	elif w<3 or w>8 or d<1 or d>8 or passage<1 or passage>w-2 or (w-passage)%2!=0 or wall_depth<1 or wall_depth>d or lintel<2 or lintel>16 or tiers<0 or tiers>3 or tier_height<2 or tier_height>16 or tiers*inset*2>=minf(w,wall_depth) or clear+lintel+tiers*tier_height>127 or columns not in [0,2] or (columns==2 and (d<=wall_depth or w<4)):
		return Doc.Codec.fail("Choose a centered open passage, supported lintel, enough depth for columns, and native-size cornice tiers.")
	if mode==1 and (wing<0 or wing>2 or hood<0 or hood>2 or wall_depth+maxi(wing,hood)>d or (hood>0 and (hood_rise<2 or hood_rise>12 or hood_lip<0 or hood_lip>=hood_rise or hood_rise>lintel)) or spread<0 or spread>2 or (columns==2 and (d-1<wall_depth+maxi(wing,hood) or (w-passage)/2-1-spread<0 or (w+passage)/2+spread>=w))):return Doc.Codec.fail("Choose a hood fitting under the lintel, side wings inside the depth, and unobstructed front columns.")
	for role in m:
		var ref:Variant=m[role]
		if not ref is Dictionary or ref.size()!=6 or not ref.has_all(["area","source_sha256","offset","category","x","y"]) or int(ref.category) not in [1,2,3]:return Doc.Codec.fail("Use static native masonry material swatches.")
	roles=m;template=Doc.new_document();template.name=str(s.get("name","Original masonry")).left(100)
	template.width=16;template.height=8;template.anchor_x=0;template.anchor_y=0;template.collision_width=w;template.collision_height=d
	template.solid=bool(s.get("solid",true));template.facing=int(s.get("facing",0));template.authored_mesh=[]
	if mode==0:
		_masonry_column(0,0,clear,plinth,cap,shaft,over)
	else:
		var left:=(w-passage)/2;var right:=left+passage
		var occupied:Dictionary={}
		for y in wall_depth:
			for x in w:
				if x<left or x>=right:occupied[Vector2i(x,y)]=true
		# Independent projecting buttresses and portal jambs step out from
		# the face. These are volume supports, not flat decorative panels.
		for y in range(wall_depth,wall_depth+wing):
			occupied[Vector2i(0,y)]=true;occupied[Vector2i(w-1,y)]=true
		if hood>0 and jambs:
			for y in range(wall_depth,wall_depth+hood):
				occupied[Vector2i(left-1,y)]=true;occupied[Vector2i(right,y)]=true
		var front_col:=[];var east:=_masonry_role("side","wall")
		# Actual vertical piers are complete on all four exposed sides. Door
		# art is never used as an opaque stand-in for an open passage.
		for cell:Vector2i in occupied:
			var x:=cell.x;var y:=cell.y
			if not occupied.has(cell+Vector2i.UP):_wall_y("wall",x,x+1,y,0,clear,clear)
			var facade:="wall"
			if hood>0 and y>=wall_depth and x in [left-1,right]:
				facade=_masonry_role("masonry_hood_right_jamb" if x==right else "masonry_hood_left_jamb","wall")
			if not occupied.has(cell+Vector2i.DOWN):_wall_y(facade,x,x+1,y+1,0,clear,clear)
			if not occupied.has(cell+Vector2i.LEFT):_wall_x(east,y,y+1,x,0,clear,clear)
			if not occupied.has(cell+Vector2i.RIGHT):_wall_x(east,y,y+1,x+1,0,clear,clear)
			if y>=wall_depth and not (hood>0 and y<wall_depth+hood and x>=left-1 and x<=right):_roof("roof",x,x+1,y,y+1,clear,clear)
		# A solid stone lintel caps the actual open aperture. The underside
		# carries native art without adding a blocking terrain cell.
		var band:=_masonry_role("masonry_lintel","wall");var band_side:=_masonry_role("masonry_lintel_side",east)
		_masonry_rect(0,w,0,wall_depth,clear,clear+lintel,band,band_side,"roof")
		for x in range(left,right):
			for y in wall_depth:_roof(_masonry_role("masonry_soffit","roof"),x,x+1,y,y+1,clear,clear)
		# A native-style sloped hood projects over the actual open aperture.
		# One surface per bay retains source roof swatch orientation, with
		# full side walls and soffit beneath the canopy.
		if hood>0:
			var top_role:=_masonry_role("masonry_hood_top","roof");var hood_side:=_masonry_role("masonry_hood_side",east)
			for y in hood:
				var y0:=wall_depth+y;var y1:=y0+1
				var z0:=clear+lerpf(hood_rise,hood_lip,float(y)/hood)
				var z1:=clear+lerpf(hood_rise,hood_lip,float(y+1)/hood)
				for x in range(left-1,right+1):
					var bay:=_masonry_role("masonry_hood_bay_%d"%[x-left+2],top_role)
					_roof(bay,x,x+1,y0,y1,z0,z1)
					if not occupied.has(Vector2i(x,y0)):_roof(_masonry_role("masonry_soffit","roof"),x,x+1,y0,y1,clear,clear)
					if y==hood-1 and hood_lip>0:_wall_y(band,x,x+1,y1,clear,z1,z1)
				_wall_x(hood_side,y0,y1,left-1,clear,z0,z1)
				_wall_x(hood_side,y0,y1,right+1,clear,z0,z1)
		var z:=clear+lintel
		for tier in tiers:
			var margin:float=inset*float(tier+1)
			var role:=_masonry_role("masonry_cornice",band);var upper:=_masonry_role("masonry_cornice_top","roof")
			_masonry_rect(margin,w-margin,margin,wall_depth-margin,z,z+tier_height,role,band_side,upper)
			z+=tier_height
		if columns==2:
			# Independent supports placed on either side of the passage, one
			# cell along the front edge of each wing, not copied native coordinates.
			for x in [left-1-spread,right+spread]:
				var y:=d-1
				if occupied.has(Vector2i(x,y)):return Doc.Codec.fail("Freestanding columns cannot overlap the wall.")
				_masonry_column(x,y,clear,plinth,cap,shaft,over);front_col.append(Vector2i(x,y));occupied[Vector2i(x,y)]=true
		template.authored_footprint=[]
		var keys:=occupied.keys();keys.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
		for p:Vector2i in keys:template.authored_footprint.append([p.x,p.y])
	if face_count>128:return Doc.Codec.fail("Masonry construction exceeds the 128-face object budget; shorten or simplify the portal.")
	return {"ok":true,"template":template,"faces":face_count}
