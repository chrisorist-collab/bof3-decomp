extends RefCounted
## Local-only raster preview of the real folded native geometry. Vertices and
## UV-oriented textures are read from verified media at runtime.
const Tiles:=preload("res://native_tiles.gd")
const Raster:=preload("res://construction_raster.gd")
const TRIS:=[[0,1,2],[1,3,2]]
const UV:=[Vector2.ZERO,Vector2.RIGHT,Vector2.DOWN,Vector2.ONE]
static func rotation(p:Vector3,facing:int)->Vector3:
	match facing:
		1:return Vector3(-p.y,p.x,p.z)
		2:return Vector3(-p.x,-p.y,p.z)
		3:return Vector3(p.y,-p.x,p.z)
	return p

static func project(p:Vector3)->Vector2:
	return Vector2((p.x-p.y)*0.7,(p.x+p.y)*0.36-p.z*0.125)

static func render(resolved:Array,decoders:Dictionary,facing:int=0,pixels:int=160)->Texture2D:
	if resolved.is_empty():return null
	if bool(resolved[0].get("authored",false)):
		var faces:Array=[]
		var no_uv:Array[Vector2i]=[]
		for row:Dictionary in resolved:
			var area:int=row.piece.area
			if not decoders.has(area):decoders[area]=Tiles.new(row.source)
			faces.append({"vertices":row.mesh_face.vertices,"texture":decoders[area].texture_word(int(row.fragment.word),no_uv,0),"uv_rect":row.get("uv_rect",[0,0,256,256]),"alpha_mode":row.get("alpha_mode",0)})
		var result:=Raster.render(faces,posmod(-facing,4),maxi(1,pixels-12))
		if result.is_empty():return null
		var image:Image=result.texture.get_image();var padded:=Image.create_empty(pixels,pixels,false,Image.FORMAT_RGBA8)
		padded.blit_rect(image,Rect2i(Vector2i.ZERO,image.get_size()),(Vector2i(pixels,pixels)-image.get_size())/2)
		return ImageTexture.create_from_image(padded)
	var lo:=Vector2(INF,INF);var hi:=Vector2(-INF,-INF)
	var rows:Array[Dictionary]=[]
	for row:Dictionary in resolved:
		if not row.has("mesh_face"):return null
		var area:int=row.piece.area
		if not decoders.has(area):decoders[area]=Tiles.new(row.source)
		var native_uv:Array[Vector2i]=[]
		var tex:Texture2D=decoders[area].texture_word(int(row.fragment.word),native_uv,0)
		if tex==null:continue
		var img:=tex.get_image()
		var pos:Array[Vector2]=[];var z:Array[float]=[]
		for p:Vector3 in row.mesh_face.vertices:
			var r:=rotation(p,facing)
			var q:=project(r)
			lo=lo.min(q);hi=hi.max(q);pos.append(q)
			# Projection ray points toward positive x/y/z.
			z.append(r.x+r.y+r.z*0.3472222222)
		rows.append({"positions":pos,"depth":z,"image":img,"uv_rect":row.get("uv_rect",[0,0,256,256]),"alpha_mode":row.get("alpha_mode",0)})
	if rows.is_empty():return null
	var extent:=hi-lo
	var scale:=float(pixels-12)/maxf(maxf(extent.x,extent.y),0.001)
	var out:=Image.create_empty(pixels,pixels,false,Image.FORMAT_RGBA8)
	var depth:=PackedFloat32Array();depth.resize(pixels*pixels);depth.fill(-1.0e20)
	var origin:=Vector2.ONE*pixels*0.5-(lo+hi)*0.5*scale
	for row in rows:
		var p:Array[Vector2]=[]
		for q in row.positions:p.append(origin+q*scale)
		var img:Image=row.image
		for tri in TRIS:
			var a:=p[tri[0]];var b:=p[tri[1]];var c:=p[tri[2]]
			var denom:=(b-a).cross(c-a)
			if absf(denom)<0.0001:continue
			var low:=a.min(b).min(c);var high:=a.max(b).max(c)
			for y in range(maxi(0,floori(low.y)),mini(pixels,ceili(high.y)+1)):
				for x in range(maxi(0,floori(low.x)),mini(pixels,ceili(high.x)+1)):
					var q:=Vector2(x+0.5,y+0.5)
					var wb:=(q-a).cross(c-a)/denom
					var wc:=(b-a).cross(q-a)/denom
					var wa:=1.0-wb-wc
					if wa< -0.00001 or wb< -0.00001 or wc< -0.00001:continue
					var dz:float=row.depth[tri[0]]*wa+row.depth[tri[1]]*wb+row.depth[tri[2]]*wc
					var index:=y*pixels+x
					if dz+0.00001<depth[index]:continue
					var uv:Vector2=UV[tri[0]]*wa+UV[tri[1]]*wb+UV[tri[2]]*wc
					var region:Array=row.uv_rect
					uv=Vector2(lerpf(float(region[0]),float(region[2]),uv.x),lerpf(float(region[1]),float(region[3]),uv.y))/256.0
					var color:=img.get_pixel(clampi(floori(uv.x*img.get_width()),0,img.get_width()-1),clampi(floori(uv.y*img.get_height()),0,img.get_height()-1))
					if color.a<=0.0:
						if row.alpha_mode in [1,2]:out.set_pixel(x,y,Color.TRANSPARENT);depth[index]=dz
						continue
					out.set_pixel(x,y,color);depth[index]=dz
	return ImageTexture.create_from_image(out)

## A source-verified native quad can be entirely transparent in the current
## palette. Keep a neutral geometric selector in the editor palette only;
## never substitute pixels, and never change the actual scene rendering.
static func outline(resolved:Array,pixels:int=112)->Texture2D:
	var rows:Array=[];var lo:=Vector2(INF,INF);var hi:=Vector2(-INF,-INF)
	for row in resolved:
		if not row.has("mesh_face"):continue
		var points:Array[Vector2]=[]
		for v:Vector3 in row.mesh_face.vertices:
			var p:=project(v);points.append(p);lo=lo.min(p);hi=hi.max(p)
		if points.size()==4:rows.append(points)
	if rows.is_empty():return null
	var scale:=float(pixels-12)/maxf(maxf((hi-lo).x,(hi-lo).y),0.001)
	var origin:=Vector2.ONE*pixels*0.5-(lo+hi)*0.5*scale
	var img:=Image.create_empty(pixels,pixels,false,Image.FORMAT_RGBA8)
	for points in rows:
		for pair in [[0,1],[1,3],[3,2],[2,0]]:
			var a:Vector2=origin+points[pair[0]]*scale;var b:Vector2=origin+points[pair[1]]*scale
			var count:=maxi(1,ceili(a.distance_to(b)))
			for j in range(count+1):
				var p:=Vector2i(a.lerp(b,float(j)/count).round())
				if p.x>=0 and p.y>=0 and p.x<pixels and p.y<pixels:img.set_pixelv(p,Color(0.56,0.69,0.77,0.9))
	return ImageTexture.create_from_image(img)