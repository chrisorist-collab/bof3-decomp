extends RefCounted
## Native grid indexes point at variable-length descriptor chains. Reuse only
## actual local terrain descriptors whose linked walls and ordering flags match
## the original destination. Do not paint absent terrain, arbitrary words or UVs.
const Records:=preload("res://scene_records.gd")
const ORDER_MASK:=0x40004000

static func edge_mask(bytes:PackedByteArray,w:int,h:int,x:int,y:int)->int:
	return int(Records.edge(bytes,w,h,x,y,false))|2*int(Records.edge(bytes,w,h,x,y,true))

static func inventory(source:Dictionary)->Dictionary:
	var result:Dictionary={}
	var b:PackedByteArray=source.bundle
	var w:int=source.width
	var h:int=source.height
	for y in h:
		for x in w:
			var tile:=b.decode_u16(source.grid+2*(y*w+x))
			if tile==0:continue
			var mask:=edge_mask(b,w,h,x,y)
			var off:int=source.tiles+tile*4
			if off+4*(1+int(bool(mask&1))+int(bool(mask&2)))>b.size():continue
			result[tile]=int(result.get(tile,0))|(1<<mask)
	return result

static func compatible(source:Dictionary,current:PackedByteArray,x:int,y:int,tile:int,known:Dictionary)->bool:
	var w:int=source.width
	var h:int=source.height
	var b:PackedByteArray=source.bundle
	if x<1 or y<1 or x>=w-1 or y>=h-1:return false
	var i:=y*w+x
	var old:=b.decode_u16(source.grid+2*i)
	if old==0 or tile<=0 or not known.has(tile):return false
	if tile==old:return true
	var mask:=edge_mask(b,w,h,x,y)
	if mask!=edge_mask(current,w,h,x,y) or not (int(known[tile])&(1<<mask)):return false
	var old_off:int=source.tiles+4*old
	var new_off:int=source.tiles+4*tile
	var walls:=int(bool(mask&1))+int(bool(mask&2))
	if maxi(old_off,new_off)+4*(walls+1)>b.size():return false
	if (b.decode_u32(old_off)&ORDER_MASK)!=(b.decode_u32(new_off)&ORDER_MASK):return false
	for slot in range(1,walls+1):
		if b.decode_u32(old_off+4*slot)!=b.decode_u32(new_off+4*slot):return false
	return true
