extends RefCounted
## Depth-correct editor preview for newly authored native-record groups.
## Inputs are the compiled native FT4 quads and local original texture
## references. No rasterized art is persisted to the map or template.
const TRIS:=[[0,1,2],[1,3,2]]
const UV:=[Vector2.ZERO,Vector2.RIGHT,Vector2.DOWN,Vector2.ONE]
static func render(faces:Array,quarter:int,resolution:int=512,pixel_scale:float=0.0,pixel_phase:Vector2=Vector2.ZERO)->Dictionary:
	var lo:=Vector2(INF,INF);var hi:=Vector2(-INF,-INF)
	var rows:Array=[]
	for f in faces:
		var points:Array[Vector2]=[];var depth:Array[float]=[]
		if f.texture==null:continue
		for v:Vector3 in f.vertices:
			var r:Vector2
			match quarter:
				1:r=Vector2(v.y,-v.x)
				2:r=Vector2(-v.x,-v.y)
				3:r=Vector2(-v.y,v.x)
				_:r=Vector2(v.x,v.y)
			var p:=Vector2((r.x-r.y)*0.7,(r.x+r.y)*0.36-v.z*0.125)
			points.append(p);depth.append(r.x+r.y+v.z*0.3472222222)
			lo=lo.min(p);hi=hi.max(p)
		rows.append({"points":points,"depth":depth,"image":f.texture.get_image(),"uv_rect":f.get("uv_rect",[0,0,256,256]),"alpha_mode":f.get("alpha_mode",0)})
	if rows.is_empty():return {}
	var extent:=hi-lo
	var scale:=float(resolution)/maxf(maxf(extent.x,extent.y),0.001)
	var dims:=Vector2i(maxi(1,ceili(extent.x*scale)),maxi(1,ceili(extent.y*scale)))
	# Render directly on screen-pixel centers when the group fits the
	# bounded raster. This removes the second sampling pass and subpixel
	# shifts that otherwise obscure the true construction differences.
	if pixel_scale>0.0 and maxf(extent.x,extent.y)*pixel_scale<=resolution-2:
		scale=pixel_scale
		var min_px:Vector2=(lo*scale+pixel_phase).floor()
		var max_px:Vector2=(hi*scale+pixel_phase).ceil()
		lo=(min_px-pixel_phase)/scale
		dims=Vector2i(max_px-min_px).max(Vector2i.ONE)
	var pixels:=Image.create_empty(dims.x,dims.y,false,Image.FORMAT_RGBA8)
	var zbuffer:=PackedFloat32Array();zbuffer.resize(dims.x*dims.y);zbuffer.fill(-1.0e20)
	var roof_depth:=PackedFloat32Array();roof_depth.resize(dims.x*dims.y);roof_depth.fill(-1.0e20)
	var roof_pixels:=Image.create_empty(dims.x,dims.y,false,Image.FORMAT_RGBA8)
	for row in rows:
		var p:Array[Vector2]=[]
		for point in row.points:p.append((point-lo)*scale)
		var img:Image=row.image
		for tri in TRIS:
			var a:=p[tri[0]];var b:=p[tri[1]];var c:=p[tri[2]]
			var cross:float=(b-a).cross(c-a)
			if absf(cross)<0.00001:continue
			var low:=a.min(b).min(c);var high:=a.max(b).max(c)
			for y in range(maxi(0,floori(low.y)),mini(dims.y,ceili(high.y)+1)):
				for x in range(maxi(0,floori(low.x)),mini(dims.x,ceili(high.x)+1)):
					var q:=Vector2(x+0.5,y+0.5)
					var wb:float=(q-a).cross(c-a)/cross
					var wc:float=(b-a).cross(q-a)/cross
					var wa:=1.0-wb-wc
					if wa< -0.00001 or wb< -0.00001 or wc< -0.00001:continue
					var dz:float=row.depth[tri[0]]*wa+row.depth[tri[1]]*wb+row.depth[tri[2]]*wc
					var index:=y*dims.x+x
					if dz<zbuffer[index]-0.00001 and row.alpha_mode!=3:continue
					var uv:Vector2=UV[tri[0]]*wa+UV[tri[1]]*wb+UV[tri[2]]*wc
					var region:Array=row.uv_rect
					uv=Vector2(lerpf(float(region[0]),float(region[2]),uv.x),lerpf(float(region[1]),float(region[3]),uv.y))/256.0
					var color:=img.get_pixel(clampi(floori(uv.x*img.get_width()),0,img.get_width()-1),clampi(floori(uv.y*img.get_height()),0,img.get_height()-1))
					if row.alpha_mode==3 and color.a>0.0 and dz>=roof_depth[index]:
						roof_depth[index]=dz;roof_pixels.set_pixel(x,y,color)
					if dz<zbuffer[index]-0.00001:continue
					if color.a<=0.0:
						if row.alpha_mode in [1,2]:
							var under:=roof_pixels.get_pixel(x,y) if row.alpha_mode==2 and roof_depth[index]<dz else Color.TRANSPARENT
							pixels.set_pixel(x,y,under);zbuffer[index]=dz
						continue
					pixels.set_pixel(x,y,color);zbuffer[index]=dz
	return {"texture":ImageTexture.create_from_image(pixels),"bounds":Rect2(lo,Vector2(dims)/scale)}
