extends SceneTree
## Diagnostic only. Derive the width-class rectangle mask from native consumer
## Area_CheckReach; compare with the original authored nibble data. This is
## NOT a replacement width compiler for slopes, props or script surfaces.
const Codec:=preload("res://area_codec.gd")
func rect(sum:PackedInt32Array,stride:int,x:int,y:int,w:int,h:int,limit_x:int,limit_y:int)->bool:
	if x<0 or y<0 or x+w>limit_x or y+h>limit_y: return false
	return sum[(y+h)*stride+x+w]-sum[y*stride+x+w]-sum[(y+h)*stride+x]+sum[y*stride+x]==0
func estimate(sum:PackedInt32Array,stride:int,x:int,y:int,w:int,h:int)->int:
	var n:=0
	for k in range(1,5):
		if not rect(sum,stride,x,y,k,k,w,h): break
		n=k
	if n==0: return 0
	var extended_x:=rect(sum,stride,x,y,n+1,n,w,h)
	var extended_y:=rect(sum,stride,x,y,n,n+1,w,h)
	return mini(13,4*(n-1)+1+int(extended_x)+2*int(extended_y))
func _initialize()->void:
	var media:=OS.get_cmdline_user_args()[0]
	var tested:=0
	var all_count:=0
	var all_match:=0
	var flat_count:=0
	var flat_match:=0
	var class_total:PackedInt32Array=[0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0]
	var class_matched:=class_total.duplicate()
	for id in 200:
		var source:=Codec.read_original(media,id)
		if not source.ok: continue
		var width:PackedByteArray=[]
		for entry in source.entries:
			if entry.type==0 and entry.address==0x80032000:
				width=source.archive.slice(entry.offset,entry.offset+entry.size)
				break
		var w:int=source.width
		var h:int=source.height
		if width.size()<(w*h+1)/2: continue
		tested+=1
		var bytes:PackedByteArray=source.bundle
		var masks:=PackedInt32Array()
		var stride:=w+1
		masks.resize(stride*(h+1))
		for y in h:
			for x in w:
				var i:=y*w+x
				var code:=bytes[source.code+i]&0xf0
				var blocked:=code not in [0,0x60,0x70,0x80,0xc0]
				masks[(y+1)*stride+x+1]=int(blocked)+masks[y*stride+x+1]+masks[(y+1)*stride+x]-masks[y*stride+x]
		var local_flat:=0
		var local_match:=0
		for y in h:
			for x in w:
				var i:=y*w+x
				var actual:=int(width[i/2]&15) if i%2 else int(width[i/2]>>4)
				var predicted:=estimate(masks,stride,x,y,w,h)
				all_count+=1
				class_total[actual]+=1
				if actual==predicted:
					all_match+=1
					class_matched[actual]+=1
				if x+5>w or y+5>h: continue
				var floor_height:=bytes.decode_s8(48+i*4)
				var flat:=true
				for dy in 5:
					for dx in 5:
						var j:=(y+dy)*w+x+dx
						if bytes[source.code+j] not in [0,16] or bytes.decode_u16(source.grid+2*j)==0:
							flat=false;break
						for k in 4:
							if bytes.decode_s8(48+4*j+k)!=floor_height:
								flat=false;break
						if not flat: break
					if not flat: break
				if flat:
					local_flat+=1
					if actual==predicted: local_match+=1
		flat_count+=local_flat
		flat_match+=local_match
		if id in [0,9,23]: print("M5_WIDTH_AREA ",id," uniform=",local_flat," matches=",local_match)
	print("M5_WIDTH_CORPUS maps=",tested," all=",all_count," matches=",all_match," uniform_5x5=",flat_count," uniform_matches=",flat_match)
	print("M5_WIDTH_CLASS_TOTAL ",class_total," matched=",class_matched)
	quit(0 if tested>0 else 1)
