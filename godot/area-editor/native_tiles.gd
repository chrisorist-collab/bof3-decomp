extends RefCounted
## Read-only native tile swatches, following EMI_LoadToVRAM, EMI_SectorUploadImage,
## Area_ApplyTileToQuad, and GFX_PaletteReset. Not the native scene renderer:
## animation, palette transforms, stacked quads, props and occlusion are not simulated.

const VRAM_WORDS := 1024*512
const PALETTE_BASE := 0x80033800
const PALETTE_BYTES := 0x4000
var vram:=PackedByteArray()
var present:=PackedByteArray()
var palettes:=PackedByteArray()
var palette_present:=PackedByteArray()
var source:Dictionary
var cache:Dictionary={}
var unresolved:=0
var decoded:=0

func _init(area:Dictionary)->void:
	source=area
	vram.resize(VRAM_WORDS*2)
	present.resize(VRAM_WORDS)
	palettes.resize(PALETTE_BYTES)
	palette_present.resize(PALETTE_BYTES)
	var raw:PackedByteArray=area.archive
	for entry:Dictionary in area.entries:
		if entry.type==3:
			var strip:=int(entry.address>>24)&0x3f
			var row:=int(entry.address>>16)&0x1f
			var columns:=int(entry.address>>8)&0x3f
			if columns==0 or entry.size%2048:
				continue
			for sector in range(0,entry.size,2048):
				var index:=int(sector/2048)
				var x: int=32*(strip+index%columns)
				var y: int=32*(row+int(index/columns))
				if x<0 or y<0 or x+32>1024 or y+32>512:
					continue
				for iy in 32:
					var dst: int=(y+iy)*1024+x
					var src: int=entry.offset+sector+iy*64
					for ix in 32:
						vram.encode_u16((dst+ix)*2,raw.decode_u16(src+ix*2))
						present[dst+ix]=1
		elif entry.type==0 and entry.address>=PALETTE_BASE and entry.address+entry.size<=PALETTE_BASE+PALETTE_BYTES:
			var dst:int=entry.address-PALETTE_BASE
			for i in entry.size:
				palettes[dst+i]=raw[entry.offset+i]
				palette_present[dst+i]=1

func _uv(word:int)->Array[Vector2i]:
	var b:PackedByteArray=source.bundle
	var selector:=int((word>>28)&3)
	var uv:Array[Vector2i]=[]
	if word&0xf00:
		if word&0x800:
			var base:=b.decode_u16(6+selector*4)*4+(word&0x7ff)*8
			if base<0 or base+8>b.size():
				return uv
			uv=[Vector2i(b[base+3],b[base+2]),Vector2i(b[base+1],b[base]),Vector2i(b[base+7],b[base+6]),Vector2i(b[base+5],b[base+4])]
		else:
			var base:=b.decode_u16(4+selector*4)*4+(word&255)*4
			if base<0 or base+4>b.size():
				return uv
			var u:=int(b[base+3])
			var v:=int(b[base+2])
			var w:=int(b[base+1])
			var h:=int(b[base])
			uv=[Vector2i(u,v),Vector2i(u+w,v),Vector2i(u,v+h),Vector2i(u+w,v+h)]
	else:
		var u:=(word&15)<<4
		var v:=word&0xf0
		uv=[Vector2i(u,v),Vector2i(u+15,v),Vector2i(u,v+15),Vector2i(u+15,v+15)]
	if word&0x40000:
		uv=[uv[2],uv[0],uv[3],uv[1]]
	if word&0x10000:
		uv=[uv[1],uv[0],uv[3],uv[2]]
	if word&0x20000:
		uv=[uv[2],uv[3],uv[0],uv[1]]
	return uv

func _sample(word:int,u:int,v:int)->Color:
	var selector:=(word>>28)&3
	var eight:=not bool(word&0x80000000)
	var x:=320+selector*128
	u=u&255
	v=v&255
	var pixels_per_word:=2 if eight else 4
	var index:=(256+v)*1024+x+int(u/pixels_per_word)
	if index<0 or index>=VRAM_WORDS or not present[index]:
		return Color.TRANSPARENT
	var raw:=vram.decode_u16(index*2)
	var color_index:=(raw>>((u%pixels_per_word)*(8 if eight else 4))) &(255 if eight else 15)
	var pal:=(word>>24)&15
	var addr:=((3+pal if eight else 3)*256+(0 if eight else 16*pal)+color_index)*2
	if addr<0 or addr+1>=palettes.size() or not palette_present[addr] or not palette_present[addr+1]:
		return Color.TRANSPARENT
	var c:=int(palettes.decode_u16(addr))
	if c==0:
		return Color.TRANSPARENT
	var lum:=clampf(float((word>>16)&0xf8)/128.0,0.0,2.0)
	return Color(minf(1.0,float(c&31)/31.0*lum),minf(1.0,float((c>>5)&31)/31.0*lum),minf(1.0,float((c>>10)&31)/31.0*lum),1.0)

func swatch(tile:int)->Texture2D:
	if tile==0:
		return null
	if cache.has(tile):
		return cache[tile]
	var bytes:PackedByteArray=source.bundle
	var offset:int=source.tiles+4*tile
	if offset<source.tiles or offset+4>bytes.size():
		unresolved+=1
		cache[tile]=null
		return null
	var word:=bytes.decode_u32(offset)
	var corners:=_uv(word)
	if corners.size()!=4:
		unresolved+=1
		cache[tile]=null
		return null
	var image:=Image.create_empty(16,16,false,Image.FORMAT_RGBA8)
	var visible:=0
	for y in 16:
		for x in 16:
			var top:=Vector2(corners[0]).lerp(Vector2(corners[1]),float(x)/15.0)
			var bottom:=Vector2(corners[2]).lerp(Vector2(corners[3]),float(x)/15.0)
			var p:=top.lerp(bottom,float(y)/15.0)
			var c:=_sample(word,roundi(p.x),roundi(p.y))
			image.set_pixel(x,y,c)
			if c.a>0:
				visible+=1
	if visible==0:
		unresolved+=1
		cache[tile]=null
		return null
	var texture:=ImageTexture.create_from_image(image)
	cache[tile]=texture
	decoded+=1
	return texture
