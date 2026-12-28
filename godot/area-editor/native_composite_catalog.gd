extends RefCounted
## Reference-only object-sheet discovery from exact native quad adjacency.
## This is an art catalog, not a reconstruction of arbitrary 3-D object meshes.
const C:=preload("res://area_codec.gd")
const R:=preload("res://scene_records.gd")
const I:=preload("res://asset_inventory.gd")
const T:=preload("res://native_tiles.gd")
const D:=preload("res://composite_document.gd")
const B:=preload("res://borrowed_material.gd")
const STEPS:=[Vector2i.RIGHT,Vector2i.DOWN,Vector2i.LEFT,Vector2i.UP]
static func _int_vertex(v:Vector3)->Vector3i:
	return Vector3i(roundi(v.x*64),roundi(v.y*64),roundi(v.z*16))
static func _span(v:Vector3i)->int:return absi(v.x)+absi(v.y)+absi(v.z)
static func _key(u:Vector3i,v:Vector3i,tag:int,a:Vector3i)->String:
	return str(u)+":"+str(v)+":"+str(tag)+":"+str(a)
static func _uv_touch(a:Dictionary,b:Dictionary,dir:int)->bool:
	# Same source texture page/CLUT and immediately adjacent native atlas UVs.
	# Geometry alone may be a long floor/wall of unrelated tiles.
	if (int(a.word)&0xff000000)!=(int(b.word)&0xff000000):return false
	var au:Array=a.uv;var bu:Array=b.uv
	if au.size()!=4 or bu.size()!=4:return false
	var au_axis:Vector2i=au[1]-au[0];var av_axis:Vector2i=au[2]-au[0]
	if bu[1]-bu[0]!=au_axis or bu[2]-bu[0]!=av_axis:return false
	var first:Vector2i
	var second:Vector2i
	var along:Vector2i
	match dir:
		0:first=bu[0]-au[1];second=bu[2]-au[3];along=au_axis
		1:first=bu[0]-au[2];second=bu[1]-au[3];along=av_axis
		2:first=au[0]-bu[1];second=au[2]-bu[3];along=au_axis
		_:first=au[0]-bu[2];second=au[1]-bu[3];along=av_axis
	# shared UV edge or one native texel after the preceding edge.
	return first==second and (first==Vector2i.ZERO or (absi(first.x)+absi(first.y)==1 and (along.x*first.x+along.y*first.y)>0))
static func art_key(fragment:Dictionary)->String:
	if fragment.has("animation"):
		var run:Dictionary=fragment.animation
		return JSON.stringify(["animation",run.period,run.thresholds,run.words])
	return str(int(fragment.word))
static func scan_area(source:Dictionary)->Dictionary:
	var stats:Dictionary={"repeat_only":0,"terrain_fragments":0,"billboard_fragments":0,"vegetation_fragments":0,"linked_walls":0,"atlas_catalog":0,"atlas_pieces":0,"quads":0,"rectangles":0,"unrepresentable":0,"ambiguous_positions":0,"singletons":0,"components":0,"invalid_components":0,"duplicate_components":0,"catalog":0,"pieces":0}
	var inventory:=I.build(source)
	var words:Dictionary={};var walls:Dictionary={};var animations:Dictionary={}
	for fragment:Dictionary in inventory:
		if fragment.category==1:stats.terrain_fragments+=1
		elif fragment.category==4:stats.billboard_fragments+=1
		elif fragment.category==6:stats.vegetation_fragments+=1
		elif fragment.category==3:words[int(fragment.word)]=fragment
		elif fragment.category==2:walls[int(fragment.offset)]=fragment
		elif fragment.category==7:
			var run:Dictionary=fragment.animation
			animations[JSON.stringify([run.period,run.thresholds,run.words])]=fragment
	var decoder:=T.new(source)
	var by_key:Dictionary={};var panels:Array[Dictionary]=[]
	var occurrences:Array[Dictionary]=[]
	var bytes:PackedByteArray=source.bundle;var w:int=source.width;var h:int=source.height
	for y in h:
		for x in w:
			var tile:=bytes.decode_u16(source.grid+2*(y*w+x))
			if tile==0:continue
			for east in [false,true]:
				var word:=R.wall_word(source,x,y,east)
				if word==0:continue
				var offset:int=source.tiles+4*(tile+1+int(east and R.edge(bytes,w,h,x,y,false)))
				if not walls.has(offset):continue
				var geometry:Array[Vector3]=[]
				if east:
					geometry=[Vector3(x+1,y+1,R.corner(bytes,w,h,x,y,3)),Vector3(x+1,y,R.corner(bytes,w,h,x,y,1)),Vector3(x+1,y+1,R.corner(bytes,w,h,x+1,y,2)),Vector3(x+1,y,R.corner(bytes,w,h,x+1,y,0))]
				else:
					geometry=[Vector3(x,y+1,R.corner(bytes,w,h,x,y,2)),Vector3(x+1,y+1,R.corner(bytes,w,h,x,y,3)),Vector3(x,y+1,R.corner(bytes,w,h,x,y+1,0)),Vector3(x+1,y+1,R.corner(bytes,w,h,x+1,y+1,1))]
				occurrences.append({"word":word,"uv":decoder._uv(word),"geometry":geometry,"fragment":walls[offset],"tag":0x4001,"record":-1,"cell":Vector2i(x,y)})
				stats.linked_walls+=1
	for r:Dictionary in R.scan(source).records:
		if r.op not in [0,16]:continue
		var tag:int=source.bundle.decode_u16(r.offset)
		var sequences:Dictionary={}
		if r.op==16:
			for run:Dictionary in R.animation_runs(source,r):sequences[int(run.offset)]=run
		for q:Dictionary in R.quads(source,r):
			stats.quads+=1
			var geometry:Array=q.vertices
			var fragment:Dictionary=words.get(int(q.word),{})
			if sequences.has(int(q.offset)):
				var run:Dictionary=sequences[int(q.offset)]
				if run.words.size()>1:fragment=animations.get(JSON.stringify([run.period,run.thresholds,run.words]),{})
			if fragment.is_empty():stats.unrepresentable+=1;continue
			var uv:=decoder._uv(int(q.word))
			if uv.size()!=4:stats.unrepresentable+=1;continue
			occurrences.append({"word":int(q.word),"uv":uv,"geometry":geometry,"fragment":fragment,"tag":tag,"record":int(r.offset),"cell":Vector2i(r.x,r.y)})
	for occurrence:Dictionary in occurrences:
			var geometry:Array=occurrence.geometry
			var a:=_int_vertex(geometry[0]);var u:=_int_vertex(geometry[1])-a;var v:=_int_vertex(geometry[2])-a
			if u==Vector3i.ZERO or v==Vector3i.ZERO or Vector3(u).cross(Vector3(v))==Vector3.ZERO or _int_vertex(geometry[3])!=a+u+v:
				stats.unrepresentable+=1;continue
			var tag:int=occurrence.tag
			var id:=panels.size()
			var key:=_key(u,v,tag,a)
			panels.append({"id":id,"a":a,"u":u,"v":v,"tag":tag,"record":int(occurrence.record),"word":int(occurrence.word),"uv":occurrence.uv,"fragment":occurrence.fragment,"key":key})
			if not by_key.has(key):by_key[key]=[]
			by_key[key].append(id)
			stats.rectangles+=1
	var seen:Dictionary={};var signatures:Dictionary={};var templates:Array=[]
	var resident:Dictionary={}
	for start:Dictionary in panels:
		var id:int=start.id
		if seen.has(id):continue
		if by_key[start.key].size()!=1:seen[id]=true;stats.ambiguous_positions+=1;continue
		var coords:Dictionary={id:Vector2i.ZERO}
		var queue:Array[int]=[id]
		seen[id]=true
		var low:=Vector2i.ZERO;var high:=Vector2i.ZERO
		var cursor:=0
		while cursor<queue.size():
			var current_id:=queue[cursor];cursor+=1
			var current:Dictionary=panels[current_id]
			var directions:Array=[current.u,current.v,-current.u,-current.v]
			for d in 4:
				var next_key:=_key(current.u,current.v,current.tag,current.a+directions[d])
				var matches:Array=by_key.get(next_key,[])
				if matches.size()!=1:continue
				var next_id:=int(matches[0])
				if seen.has(next_id):continue
				var other:Dictionary=panels[next_id]
				# Shared exact edge, same basis/condition, plus same native
				# scene record or contiguous atlas UV evidence across records.
				if (current.record<0 or current.record!=other.record) and not _uv_touch(current,other,d):continue
				var coord:Vector2i=coords[current_id]+STEPS[d]
				coords[next_id]=coord;low=low.min(coord);high=high.max(coord)
				seen[next_id]=true;queue.append(next_id)
		if queue.size()<2:stats.singletons+=1;continue
		stats.components+=1
		var size:=high-low+Vector2i.ONE
		# The current composite brush is one uniform-panel grid (no skew or
		# folded planes). Sparse sheets are allowed, but large entire-map
		# connected surfaces cannot masquerade as a single prop.
		if size.x>32 or size.y>32 or queue.size()>128 or queue.size()*2<size.x*size.y:stats.invalid_components+=1;continue
		var pieces:Array=[]
		var signature_parts:Array=[]
		var good:=true
		var borrowed_slots:=0
		var order:=queue.duplicate()
		order.sort_custom(func(a,b):
			var x:Vector2i=coords[a];var y:Vector2i=coords[b]
			return x.y<y.y if x.y!=y.y else x.x<y.x)
		for part in order:
			var panel:Dictionary=panels[part]
			var fragment:Dictionary=panel.fragment
			var count:=1
			var frames:Array=fragment.get("animation",{"words":[fragment.word]}).words
			count=frames.size()
			borrowed_slots+=count
			for word in frames:
				if not resident.has(word):
					resident[word]=B.validate(source,int(word)) and decoder.texture_word(int(word))!=null
				if not resident[word]:good=false;break
			if not good:break
			var cell:Vector2i=coords[part]-low
			pieces.append(D.ref(source,fragment,cell.x,cell.y))
			signature_parts.append([cell.x,cell.y,art_key(fragment)])
		if not good or borrowed_slots>128:stats.invalid_components+=1;continue
		var unique_art:Dictionary={}
		for part in signature_parts:unique_art[part[2]]=true
		if unique_art.size()<2:stats.repeat_only+=1;continue
		var signature:=JSON.stringify([size.x,size.y,signature_parts])
		if signatures.has(signature):stats.duplicate_components+=1;continue
		signatures[signature]=true
		var kind:="Panel" if int(start.u.z)==0 and (int(start.v.x)==0 and int(start.v.y)==0) else "Surface"
		var template:=D.new_document()
		template.width=size.x;template.height=size.y;template.anchor_x=0;template.anchor_y=size.y-1
		template.pieces=pieces
		template.name="AREA%03d %s %03d (%dx%d)"%[source.area,kind,templates.size()+1,size.x,size.y]
		# Context metadata belongs to the catalog, never the editable ref.
		templates.append({"template":template,"kind":kind,"record":int(start.record),"condition":int(start.tag),"native_u":[start.u.x,start.u.y,start.u.z],"native_v":[start.v.x,start.v.y,start.v.z],"source_quad_count":queue.size()})
		stats.catalog+=1;stats.pieces+=pieces.size()
	# Second pass: reconstruct irregular source sheets by oriented UV tile
	# adjacency and a shared source polygon edge. A warped/trapezoidal
	# roof may still use a perfectly rectangular image tile arrangement.
	_atlas_sheets(source,occurrences,decoder,resident,signatures,templates,stats)
	return {"rows":templates,"stats":stats}

static func _atlas_key(word:int,tag:int,u:Vector2i,v:Vector2i,origin:Vector2i)->String:
	return str(word&0xff000000)+":"+str(tag)+":"+str(u)+":"+str(v)+":"+str(origin)
static func _touch_geometry(a:Dictionary,b:Dictionary)->bool:
	var common:=0
	for v:Vector3 in a.geometry:
		if b.geometry.has(v):common+=1
	return common>=2

static func _atlas_sheets(source:Dictionary,occurrences:Array[Dictionary],decoder:RefCounted,resident:Dictionary,signatures:Dictionary,templates:Array,stats:Dictionary)->void:
	var nodes:Array[Dictionary]=[];var keys:Dictionary={}
	for occurrence:Dictionary in occurrences:
		var uv:Array=occurrence.uv
		if uv.size()!=4:continue
		var origin:Vector2i=uv[0];var u:Vector2i=uv[1]-origin;var v:Vector2i=uv[2]-origin
		if u==Vector2i.ZERO or v==Vector2i.ZERO or u.x*v.x+u.y*v.y!=0 or ((u.x!=0)==(u.y!=0)) or ((v.x!=0)==(v.y!=0)) or uv[3]!=origin+u+v:continue
		var node:=occurrence.duplicate()
		node.id=nodes.size();node.origin=origin;node.atlas_u=u;node.atlas_v=v
		var key:=_atlas_key(node.word,node.tag,u,v,origin)
		if not keys.has(key):keys[key]=[]
		keys[key].append(node.id);nodes.append(node)
	var seen:Dictionary={}
	for start:Dictionary in nodes:
		if seen.has(start.id):continue
		var positions:Dictionary={int(start.id):Vector2i.ZERO};var queue:Array[int]=[int(start.id)];seen[start.id]=true
		var low:=Vector2i.ZERO;var high:=Vector2i.ZERO;var cursor:=0
		var occupied:Dictionary={Vector2i.ZERO:true}
		while cursor<queue.size():
			var id:=queue[cursor];cursor+=1
			var node:=nodes[id]
			var u:Vector2i=node.atlas_u;var v:Vector2i=node.atlas_v
			var dirs:Array[Vector2i]=[u,v,-u,-v]
			for d in 4:
				var coord:Vector2i=positions[id]+STEPS[d]
				if occupied.has(coord):continue
				var delta:Vector2i=dirs[d]
				var step:=delta+Vector2i(signi(delta.x),signi(delta.y))
				var possible:Dictionary={}
				for advance in [delta,step]:
					var key:=_atlas_key(node.word,node.tag,u,v,node.origin+advance)
					for candidate in keys.get(key,[]):
						if not seen.has(candidate) and _touch_geometry(node,nodes[candidate]) and _uv_touch(node,nodes[candidate],d):possible[candidate]=true
				# Multiple occurrences in the same source at identical UVs
				# cannot select an object identity; never guess.
				if possible.size()!=1:continue
				var next:=int(possible.keys()[0]);seen[next]=true;queue.append(next);positions[next]=coord;occupied[coord]=true
				low=low.min(coord);high=high.max(coord)
		if queue.size()<2:continue
		var size:=high-low+Vector2i.ONE
		if size.x>32 or size.y>32 or queue.size()>128 or queue.size()*2<size.x*size.y:continue
		var order:=queue.duplicate()
		order.sort_custom(func(a,b):
			var x:Vector2i=positions[a];var y:Vector2i=positions[b]
			return x.y<y.y if x.y!=y.y else x.x<y.x)
		var pieces:Array=[];var signature_parts:Array=[];var good:=true;var resource_count:=0
		for part in order:
			var panel:=nodes[part];var fragment:Dictionary=panel.fragment
			var frames:Array=fragment.get("animation",{"words":[fragment.word]}).words
			resource_count+=frames.size()
			for word in frames:
				if not resident.has(word):resident[word]=B.validate(source,int(word)) and decoder.texture_word(int(word))!=null
				if not resident[word]:good=false;break
			if not good:break
			var cell:Vector2i=positions[part]-low
			pieces.append(D.ref(source,fragment,cell.x,cell.y));signature_parts.append([cell.x,cell.y,art_key(fragment)])
		if not good or resource_count>128:continue
		var unique_art:Dictionary={}
		for part in signature_parts:unique_art[part[2]]=true
		if unique_art.size()<2:stats.repeat_only+=1;continue
		var signature:=JSON.stringify([size.x,size.y,signature_parts])
		if signatures.has(signature):continue
		signatures[signature]=true
		var template:=D.new_document()
		template.width=size.x;template.height=size.y;template.anchor_x=0;template.anchor_y=size.y-1;template.pieces=pieces
		template.name="AREA%03d Atlas sheet %03d (%dx%d)"%[source.area,templates.size()+1,size.x,size.y]
		templates.append({"template":template,"kind":"Atlas sheet","record":int(start.record),"condition":int(start.tag),"native_u":[0,0,0],"native_v":[0,0,0],"source_quad_count":queue.size()})
		stats.catalog+=1;stats.pieces+=pieces.size();stats.atlas_catalog+=1;stats.atlas_pieces+=pieces.size()
