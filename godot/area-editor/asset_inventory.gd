extends RefCounted
const Records:=preload("res://scene_records.gd")
static func build(source:Dictionary)->Array[Dictionary]:
	var inventory:Array[Dictionary]=[]
	var seen:Dictionary={}
	var bytes:PackedByteArray=source.bundle
	var w:int=source.width
	var h:int=source.height
	for y in h:
		for x in w:
			var tile:=bytes.decode_u16(source.grid+2*(y*w+x))
			if tile==0:continue
			var offset:int=source.tiles+4*tile
			if offset+4>bytes.size():continue
			if not seen.has(tile):
				seen[tile]=true
				inventory.append({"name":"Tile %04X"%tile,"category":1,"offset":offset,"word":bytes.decode_u32(offset),"cell":Vector2i(x,y)})
			for east in [false,true]:
				var wall_offset:=Records.wall_offset(source,x,y,east)
				if wall_offset<0:continue
				var wall:=bytes.decode_u32(wall_offset)
				var key:="wall"+str(wall_offset)
				if not seen.has(key):
					seen[key]=true
					inventory.append({"name":"Wall %04X"%wall_offset,"category":2,"offset":wall_offset,"word":wall,"cell":Vector2i(x,y)})
	var scene:=Records.scan(source)
	for record:Dictionary in scene.records:
		if record.op in [0,16]:
			for quad:Dictionary in Records.quads(source,record):
				var key:="quad"+str(quad.word)
				if not seen.has(key):
					seen[key]=true
					# Stored fragment identity is the native descriptor byte offset, not copied art.
					var offset:int=quad.offset+16
					if record.op==16:offset+=4*((int(bytes[quad.offset+17])+5)>>2)
					inventory.append({"name":"Part %04X"%offset,"category":3,"offset":offset,"word":quad.word,"cell":Vector2i(record.x,record.y)})
			if record.op==16:
				for run in Records.animation_runs(source,record):
					if run.words.size()<2:continue
					var key:="animation"+str(run.period)+str(run.thresholds)+str(run.words)
					if seen.has(key):continue
					seen[key]=true
					inventory.append({"name":"Animated part %04X (%d frames)"%[run.offset,run.words.size()],"category":7,"offset":run.offset,"word":run.words[0],"cell":Vector2i(record.x,record.y),"animation":run})
		elif Records.pair_type(record.op) and record.end-record.offset==4 and (record.op&15) in range(1,10):
			var key:="vegetation"+str(bytes.decode_u32(record.offset))
			if seen.has(key):continue
			var parts:=Records.quads(source,record)
			if parts.is_empty():continue
			seen[key]=true
			# Native crossed pairs store their two halves along the V axis,
			# with U running from crown to ground. Preview the full upright art.
			var low:=Vector2i(255,255);var high:=Vector2i.ZERO
			for part in parts:
				for uv:Vector2i in part.uv:low=low.min(uv);high=high.max(uv)
			var preview:Array[Vector2i]=[low,Vector2i(low.x,high.y),Vector2i(high.x,low.y),high]
			inventory.append({"name":"Plant %02X"%record.op,"category":6,"offset":record.offset,"word":bytes.decode_u32(record.offset),"preview_word":parts[0].word,"preview_uv":preview,"cell":Vector2i(record.x-1,record.y)})
		elif record.op==39:
			var sprite:=Records.sprite(source,record)
			if sprite.is_empty():continue
			var key:="sprite"+str(sprite.word)
			if not seen.has(key):
				seen[key]=true
				var offset:int=record.offset+((int(bytes[record.offset+9])+5)>>2)*4+12
				var i:=0
				while i<int(bytes[record.offset+9]) and bytes[record.offset+10+i]==0:i+=1
				offset+=i*8
				inventory.append({"name":"Sprite %04X"%offset,"category":4,"offset":offset,"word":sprite.word,"cell":Vector2i(record.x,record.y)})
	return inventory

## A source-specific static sprite is more than a texture swatch: its
## record has the exact render anchor, signed source elevation and frame box.
static func source_billboard(source:Dictionary,record_offset:int)->Dictionary:
	var bytes:PackedByteArray=source.bundle
	for r in Records.scan(source).records:
		if int(r.offset)!=record_offset:continue
		if int(r.op)!=39 or int(r.end)-record_offset!=20 or not (Records.valid_authored_condition(bytes.decode_u16(record_offset)) or Records.valid_source_mode_billboard_condition(bytes.decode_u16(record_offset))) or bytes[record_offset+8]!=1 or bytes[record_offset+9]!=1 or bytes[record_offset+10]!=1 or bytes[record_offset+11]!=0:return {}
		var sprite:=Records.sprite(source,r)
		if sprite.is_empty():return {}
		var pos:Vector3=sprite.position
		var anchor:=Vector2i(floori(pos.x),floori(pos.y))
		if anchor.x<1 or anchor.y<1 or anchor.x>=source.width-1 or anchor.y>=source.height-1:return {}
		if not bytes.decode_u16(source.grid+2*(anchor.y*source.width+anchor.x)) or sprite.box.size.x<=0 or sprite.box.size.y<=0:return {}
		return {"name":"Native source billboard","category":4,"offset":record_offset+16,"word":int(sprite.word),"cell":Vector2i(r.x,r.y),"anchor":anchor,"record":record_offset,"position":pos,"box":sprite.box,"condition":bytes.decode_u16(record_offset)}
	return {}

## Source-specific crossed sprite pair. The original exact record is
## retained as a reference; an off-floor anchor is allowed only adjacent
## to rendered terrain, matching the original scene layout.
static func source_vegetation(source:Dictionary,record_offset:int)->Dictionary:
	var bytes:PackedByteArray=source.bundle
	var w:int=source.width;var h:int=source.height
	for r in Records.scan(source).records:
		if int(r.offset)!=record_offset:continue
		if int(r.end)-record_offset!=4 or not Records.pair_type(int(r.op)) or (int(r.op)&15) not in range(1,10):return {}
		var cell:=Vector2i(r.x,r.y);var anchor:=cell-Vector2i.RIGHT
		if anchor.x<1 or anchor.y<1 or cell.x>=w or anchor.y>=h:return {}
		var ring:=cell.x==w-1 or cell.y==h-1
		var painted:=bytes.decode_u16(source.grid+2*(anchor.y*w+anchor.x))!=0
		if not painted and not ring:
			for d in [Vector2i.LEFT,Vector2i.RIGHT,Vector2i.UP,Vector2i.DOWN]:
				var p:Vector2i=anchor+d
				painted=painted or bytes.decode_u16(source.grid+2*(p.y*w+p.x))!=0
		if not painted and not ring:return {}
		var faces:=Records.quads(source,r)
		if faces.is_empty():return {}
		var low:=Vector2i(255,255);var high:=Vector2i.ZERO
		for face in faces:
			for uv:Vector2i in face.uv:low=low.min(uv);high=high.max(uv)
		var preview:Array[Vector2i]=[low,Vector2i(low.x,high.y),Vector2i(high.x,low.y),high]
		return {"name":"Native source vegetation","category":6,"offset":record_offset,"word":bytes.decode_u32(record_offset),"preview_word":int(faces[0].word),"preview_uv":preview,"cell":cell,"anchor":Vector2i(clampi(anchor.x,1,w-2),clampi(anchor.y,1,h-2)),"record":record_offset}
	return {}

## Native side records draw one or two walls from current corner data.
## The selected original record owns the exact side family and material(s).
static func source_side(source:Dictionary,record_offset:int)->Dictionary:
	var bytes:PackedByteArray=source.bundle
	for r in Records.scan(source).records:
		if int(r.offset)!=record_offset:continue
		if int(r.end)-record_offset!=4 or int(r.op)<63 or int(r.op)>74:return {}
		var cell:=Vector2i(r.x,r.y)
		if cell.x<1 or cell.y<1 or cell.x>=source.width or cell.y>=source.height:return {}
		var ring:bool=cell.x==source.width-1 or cell.y==source.height-1
		var hidden_void:bool=not ring and not bytes.decode_u16(source.grid+2*(cell.y*source.width+cell.x)) and not void_side_has_support(source,cell,int(r.op))
		if hidden_void and (cell.x<2 or cell.y<2 or bytes.decode_u16(source.grid+2*(cell.y*source.width+cell.x-1)) or bytes.decode_u16(source.grid+2*((cell.y-1)*source.width+cell.x))):return {}
		var faces:=Records.quads(source,r)
		if faces.is_empty() or faces.size()>2:return {}
		var words:Array[int]=[]
		for face in faces:words.append(int(face.word))
		return {"name":"Native source side","category":8,"offset":record_offset,"word":words[0],"words":words,"cell":cell,"anchor":Vector2i(clampi(cell.x,1,source.width-2),clampi(cell.y,1,source.height-2)),"record":record_offset,"hidden_void":hidden_void}
	return {}

## Area_CellDrawSides samples the record cell and its west/north neighbor,
## independently of whether the record itself has a surface descriptor.
static func void_side_has_support(source:Dictionary,cell:Vector2i,op:int)->bool:
	if op<63 or op>74 or cell.x<=0 or cell.y<=0 or cell.x>=source.width-1 or cell.y>=source.height-1:return false
	var typ:=(op-63)>>1
	var side:=typ if typ<4 else (typ-4)*2
	for i in (1 if typ<4 else 2):
		var near:=cell-(Vector2i.RIGHT if ((side+i)&1) else Vector2i.DOWN)
		if near.x<=0 or near.y<=0 or not source.bundle.decode_u16(source.grid+2*(near.y*source.width+near.x)):return false
	return true
