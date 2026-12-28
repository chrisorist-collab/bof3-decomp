extends RefCounted
## Static native texture references. No art is written into the map or wire.
const IDs:=preload("res://area_identity.gd")
const MARKER:=0x2b800800
const FLAG_MASK:=0x40004000
const ID_MASK:=0x7ff
static func marker(id:int,word:int)->int:
	return MARKER|id|(word&FLAG_MASK)
static func is_marker(word:int)->bool:
	return (word&~(FLAG_MASK|ID_MASK))==MARKER
static func id_for(area:int,index:int)->int:
	var slot:=IDs.install_slot(area)
	return slot*128+index+1 if slot>=0 and index>=0 and index<IDs.material_capacity(area) else -1
static func validate(source:Dictionary,word:int,allow_zero:bool=false)->bool:
	if not word and not allow_zero:return false
	var sel:=(word>>28)&3
	var eight:=not bool(word&0x80000000)
	var page_x:=320+128*sel
	var page_w:=128 if eight else 64
	var required:Dictionary={}
	for y in range(8,16):
		for x in range(page_x/32,(page_x+page_w)/32):required[Vector2i(x,y)]=true
	var pal:=(word>>24)&15
	var start:=0x80033800+((3+pal)*512 if eight else 3*512+32*pal)
	var end:=start+(512 if eight else 32)
	var covered:=PackedByteArray()
	covered.resize(end-start)
	for e:Dictionary in source.entries:
		if e.type==3:
			var x:=(int(e.address)>>24)&63
			var y:=(int(e.address)>>16)&31
			var cols:=(int(e.address)>>8)&63
			if cols==0 or e.size%2048:return false
			for j in int(e.size/2048):
				required.erase(Vector2i(x+j%cols,y+j/cols))
		elif e.type==0:
			for p in range(maxi(start,e.address),mini(end,e.address+e.size)):covered[p-start]=1
	if not required.is_empty() or covered.has(0):return false
	var b:PackedByteArray=source.bundle
	if word&0xf00:
		var stride:=8 if word&0x800 else 4
		var offs:=b.decode_u16((6 if stride==8 else 4)+4*sel)*4+(word&(0x7ff if stride==8 else 255))*stride
		if offs<0x30 or offs+stride>b.size():return false
	return true


## Transaction-local residency proof. Callers create a fresh dictionary for
## each compilation, so media replacement or a changed fingerprint is never
## hidden by a persistent cache. Geometry and individual refs are still validated.
static func validate_cached(source:Dictionary,word:int,proofs:Dictionary,allow_zero:bool=false)->bool:
	var key:=str(source.source_sha256)+":"+str(word)+":"+str(allow_zero)
	if not proofs.has(key):proofs[key]=validate(source,word,allow_zero)
	return bool(proofs[key])
