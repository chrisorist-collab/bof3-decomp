extends RefCounted
## Read-only native tile swatches, following EMI_LoadToVRAM, EMI_SectorUploadImage,
## Area_ApplyTileToQuad, and GFX_PaletteReset. Not the native scene renderer:
## Source-independent op80 palette cycles are previewed; scenario tints and conditional effects are not simulated.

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
var palette_cycles:Array[Dictionary]=[]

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

	palette_cycles=_read_palette_cycles()

func _read_palette_cycles()->Array[Dictionary]:
	var b:PackedByteArray=source.bundle
	var p:=b.decode_u16(0x22)*4
	var rows:Array[Dictionary]=[]
	var targets:Dictionary={}
	var conditional:Dictionary={}
	while p+4<=b.size() and b.decode_u32(p)!=0:
		var count:=int(b[p+2])
		var end:=p+4*count
		if count==0 or end>b.size():return []
		if b[p+3]==0x80:
			var period:=int(b[p]);var previous:=0;var dest:=-1
			var frames:Array[Dictionary]=[]
			for q in range(p+4,end,4):
				var entry:=b.decode_u32(q)
				var until:=entry>>24
				if until==0 and q==p+4:continue
				var d:=((entry>>4)&255)*512+(entry&15)*32
				var src:=((entry>>16)&255)*512+((entry>>7)&0x1e0)
				if until<=previous or d+32>PALETTE_BYTES or src+32>PALETTE_BYTES or (dest>=0 and dest!=d):return []
				dest=d;previous=until
				frames.append({"until":until,"source":src})
			if not period or frames.is_empty() or previous<period:return []
			targets[dest]=true
			rows.append({"period":period,"dest":dest,"frames":frames})
		elif b[p+3]==0x82:
			for q in range(p+8,end,4):
				var entry:=b.decode_u32(q)
				conditional[((entry>>4)&255)*512+(entry&15)*32]=true
		p=end
	if p+4>b.size():return []
	var out:Array[Dictionary]=[]
	for row in rows:
		if conditional.has(row.dest):continue
		var valid:=true
		for frame:Dictionary in row.frames:
			if targets.has(frame.source) or conditional.has(frame.source) or palette_present.slice(frame.source,frame.source+32).has(0):
				valid=false;break
		if valid:out.append(row)
	return out

func _palette_bounds(word:int)->Vector2i:
	var eight:=not bool(word&0x80000000)
	var pal:=(word>>24)&15
	return Vector2i((3+pal)*512 if eight else 3*512+32*pal,512 if eight else 32)

## Relative D4 transform, composed against the source descriptor UV order.
## Selector 0 = unchanged, 1/2/3 = clockwise quarter turns, 4..7 mirrors.
const FLOOR_PERMS:=[[0,1,2,3],[2,0,3,1],[3,2,1,0],[1,3,0,2],[1,0,3,2],[2,3,0,1],[0,2,1,3],[3,1,2,0]]
func floor_orientation(word:int,transform:int)->int:
	if transform<0 or transform>=FLOOR_PERMS.size():return -1
	var uv:=_uv(word)
	if uv.size()!=4:return -1
	var order:Array=FLOOR_PERMS[transform]
	var desired:Array=[uv[order[0]],uv[order[1]],uv[order[2]],uv[order[3]]]
	for i in 8:
		if _uv((word&~0x70000)|(i<<16))==desired:return i
	return -1

func has_cycle(word:int)->bool:
	var bounds:=_palette_bounds(word)
	for row in palette_cycles:
		if row.dest>=bounds.x and row.dest+32<=bounds.x+bounds.y:return true
	return false

## Every entry in a qualified source cycle has independent resident palette
## bytes. With identical source page and palette, the UV permutation commutes
## with every palette state (including combinations of different periods).
## Sample each source transition and wrap boundary as an additional pixel proof.
func floor_cycle_ticks(word:int)->Array[int]:
	var ticks:Dictionary={0:true};var bounds:=_palette_bounds(word)
	for row in palette_cycles:
		if row.dest<bounds.x or row.dest+32>bounds.x+bounds.y:continue
		var period:int=row.period
		var start:=0
		for frame in row.frames:
			if start>=period:break
			ticks[start]=true;ticks[mini(period,int(frame.until))-1]=true
			start=int(frame.until)
		ticks[period]=true
	var out:Array[int]=[];out.assign(ticks.keys());out.sort();return out

func verify_floor_turn(word:int,turned:int,turn:int)->bool:
	if (word&~0x70000)!=(turned&~0x70000) or floor_orientation(word,turn)!=((turned>>16)&7):return false
	for tick in floor_cycle_ticks(word):
		var tex:=floor_texture_word(word,tick);var rotated:=floor_texture_word(turned,tick)
		if tex==null or rotated==null:return false
		var expected:=tex.get_image().duplicate() as Image
		for i in turn:expected.rotate_90(CLOCKWISE)
		if expected.get_size()!=rotated.get_image().get_size() or expected.get_data()!=rotated.get_image().get_data():return false
	return true

func palette_variant(word:int,tick:int)->Dictionary:
	if tick<0:return {}
	var bounds:=_palette_bounds(word)
	var result:=PackedByteArray()
	var key:=""
	for row in palette_cycles:
		if row.dest<bounds.x or row.dest+32>bounds.x+bounds.y:continue
		if result.is_empty():result=palettes.slice(bounds.x,bounds.x+bounds.y)
		var select:=posmod(tick,int(row.period))+1
		for frame:Dictionary in row.frames:
			if select<=int(frame.until):
				key+=":"+str(frame.source)
				for i in 32:result[int(row.dest)-bounds.x+i]=palettes[int(frame.source)+i]
				break
	return {"bytes":result,"key":key,"start":bounds.x} if not result.is_empty() else {}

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
			uv=[Vector2i(u,v),Vector2i((u+w)&255,v),Vector2i(u,(v+h)&255),Vector2i((u+w)&255,(v+h)&255)]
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

func _sample(word:int,u:int,v:int,variant:Dictionary={})->Color:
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
	var c:=int(variant.bytes.decode_u16(addr-int(variant.start))) if not variant.is_empty() else int(palettes.decode_u16(addr))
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


# Independent full-size descriptor cache; swatch audit counters remain unchanged.
var word_cache:Dictionary={}
var transparent_floor:Texture2D
## A source floor can be intentionally fully transparent, while its cell
## still carries geometry, collision and ordering. Do not drop it from the
## reference palette or substitute visible fallback art.
func floor_texture_word(word:int,tick:int=-1)->Texture2D:
	var texture:=texture_word(word,[],tick,true)
	if texture:return texture
	if _uv(word).size()!=4 or not preload("res://borrowed_material.gd").validate(source,word,true):return null
	if transparent_floor==null:
		var blank:=Image.create_empty(1,1,false,Image.FORMAT_RGBA8)
		blank.fill(Color.TRANSPARENT)
		transparent_floor=ImageTexture.create_from_image(blank)
	return transparent_floor
func texture_word(word:int, explicit_uv:Array[Vector2i]=[],tick:int=-1,allow_zero:bool=false)->Texture2D:
	if word==0 and not allow_zero:return null
	var variant:=palette_variant(word,tick)
	var key:=str(word)+str(explicit_uv)+str(variant.get("key",""))
	if word_cache.has(key):return word_cache[key]
	var corners:=_uv(word) if explicit_uv.is_empty() else explicit_uv
	if corners.size()!=4:
		word_cache[key]=null
		return null
	var w:=clampi(ceili(maxf(Vector2(corners[0]).distance_to(Vector2(corners[1])),Vector2(corners[2]).distance_to(Vector2(corners[3]))))+1,1,256)
	var h:=clampi(ceili(maxf(Vector2(corners[0]).distance_to(Vector2(corners[2])),Vector2(corners[1]).distance_to(Vector2(corners[3]))))+1,1,256)
	var image:=Image.create_empty(w,h,false,Image.FORMAT_RGBA8)
	var visible:=false
	for y in h:
		for x in w:
			var t:=float(x)/maxi(w-1,1)
			var v:=float(y)/maxi(h-1,1)
			var point:=Vector2(corners[0]).lerp(Vector2(corners[1]),t).lerp(Vector2(corners[2]).lerp(Vector2(corners[3]),t),v)
			var color:=_sample(word,roundi(point.x),roundi(point.y),variant)
			image.set_pixel(x,y,color)
			visible=visible or color.a>0
	var texture:=ImageTexture.create_from_image(image) if visible else null
	word_cache[key]=texture
	return texture
