extends RefCounted
## Scene mesh discovery uses true shared edge geometry, not atlas adjacency.
## Compact isolated raised floor/wall bodies are also eligible original geometry.
const NativeMesh:=preload("res://native_mesh.gd")
const R:=preload("res://scene_records.gd")
const I:=preload("res://asset_inventory.gd")
const B:=preload("res://borrowed_material.gd")
const D:=preload("res://composite_document.gd")
const Tiles:=preload("res://native_tiles.gd")
const EDGES:=[[0,1],[1,3],[3,2],[2,0]]
static func point(v:Vector3)->Vector3i:
	return Vector3i(roundi(v.x*64),roundi(v.y*64),roundi(v.z*16))
static func gcd(a:int,b:int)->int:
	a=absi(a);b=absi(b)
	while b!=0:
		var t:=a%b
		a=b;b=t
	return a
static func cross(a:Vector3i,b:Vector3i)->Vector3i:
	return Vector3i(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x)
static func dot(a:Vector3i,b:Vector3i)->int:
	return a.x*b.x+a.y*b.y+a.z*b.z
static func direction(delta:Vector3i)->Vector3i:
	var n:=gcd(gcd(delta.x,delta.y),delta.z)
	if n==0:return Vector3i.ZERO
	var d:=Vector3i(delta.x/n,delta.y/n,delta.z/n)
	if d.x<0 or (d.x==0 and d.y<0) or (d.x==0 and d.y==0 and d.z<0):d=-d
	return d
static func art(fragment:Dictionary)->String:
	if fragment.has("animation"):
		var run:Dictionary=fragment.animation
		return JSON.stringify([run.period,run.thresholds,run.words])
	return str(int(fragment.word))
static func add_face(source:Dictionary,ref:Dictionary,idx:Dictionary,by_word:Dictionary,by_offset:Dictionary,by_anim:Dictionary,nodes:Array[Dictionary])->void:
	var f:=NativeMesh.face(source,ref,idx)
	if f.is_empty():return
	var fragment:Dictionary={}
	if ref.type>0:fragment=by_offset.get("%d:%d"%[1 if ref.type==1 else 2,f.offset],{})
	elif not f.animation.is_empty() and f.animation.words.size()>1:
		fragment=by_anim.get(JSON.stringify([f.animation.period,f.animation.thresholds,f.animation.words]),{})
	else:fragment=by_word.get(int(f.word),{})
	# Keep unrepresentable candidates in the graph so a connected mesh cannot
	# silently become partial solely because one face has unusable material.
	f.ref=ref;f.fragment=fragment
	var points:Array[Vector3i]=[]
	for v:Vector3 in f.vertices:points.append(point(v))
	f.points=points
	nodes.append(f)

static func flat_level(source:Dictionary,cell:Vector2i)->int:
	var w:int=source.width;var h:int=source.height
	if cell.x<1 or cell.y<1 or cell.x>=w-1 or cell.y>=h-1:return 999
	var b:PackedByteArray=source.bundle;var i:=cell.y*w+cell.x
	if b.decode_u16(source.grid+2*i)==0 or b[source.code+i]&0xf0!=0x10:return 999
	var a:=b.decode_s8(48+i*4)
	for j in range(1,4):
		if b.decode_s8(48+i*4+j)!=a:return 999
	return a

static func terrain_bodies(source:Dictionary,by_offset:Dictionary,nodes:Array[Dictionary],stats:Dictionary)->void:
	var seen:Dictionary={};var w:int=source.width;var h:int=source.height;var b:PackedByteArray=source.bundle
	# A plateau is a potential furniture body ONLY if compact, uniformly
	# raised, blocked in the real collision map, and visibly isolated above
	# neighboring painted lower ground. Do not extract ordinary terrain.
	for y in range(1,h-1):
		for x in range(1,w-1):
			var cell:=Vector2i(x,y)
			if seen.has(cell):continue
			var level:=flat_level(source,cell)
			if level==999:continue
			var queue:Array[Vector2i]=[cell];seen[cell]=true
			var members:Dictionary={cell:true};var at:=0
			var lo:=cell;var hi:=cell
			while at<queue.size():
				var p:=queue[at];at+=1
				for step:Vector2i in NativeMesh.DIRECTIONS:
					var q:=p+step
					if not seen.has(q) and flat_level(source,q)==level:
						seen[q]=true;members[q]=true;queue.append(q);lo=lo.min(q);hi=hi.max(q)
			if queue.size()>16 or hi.x-lo.x>5 or hi.y-lo.y>5:continue
			var perimeter:=0;var lower:=0;var east_south:=0;var unknown:=false
			for p in queue:
				for d in 4:
					var q:Vector2i=p+NativeMesh.DIRECTIONS[d]
					if members.has(q):continue
					perimeter+=1
					if q.x<0 or q.y<0 or q.x>=w or q.y>=h or b.decode_u16(source.grid+2*(q.y*w+q.x))==0:unknown=true;continue
					var corners:Array=[0,2] if d==0 else ([0,1] if d==1 else ([1,3] if d==2 else [2,3]))
					var qa:=R.corner(b,w,h,q.x,q.y,corners[0]);var qb:=R.corner(b,w,h,q.x,q.y,corners[1])
					if qa<level and qb<level:
						lower+=1
						if d in [0,1]:east_south+=1
					elif d in [0,1] or qa<=level or qb<=level:
						# A visible east/south face must have a source wall;
						# a level adjoining surface is not an isolated body.
						unknown=true
					# Rear boundaries may touch a higher original wall:
					# common for cabinets and benches in native interiors.
			if unknown or east_south==0:continue
			var start:=nodes.size()
			for p in queue:
				add_face(source,{"type":1,"x":p.x,"y":p.y},{},{},by_offset,{},nodes)
				if not members.has(p+Vector2i.DOWN):add_face(source,{"type":2,"x":p.x,"y":p.y},{},{},by_offset,{},nodes)
				if not members.has(p+Vector2i.RIGHT):add_face(source,{"type":3,"x":p.x,"y":p.y},{},{},by_offset,{},nodes)
			stats.terrain_bodies+=1;stats.terrain_faces+=nodes.size()-start

static func scan_area(source:Dictionary)->Dictionary:
	var stats:Dictionary={"source_scene_faces":0,"terrain_bodies":0,"terrain_faces":0,"connected_components":0,"flat_components":0,"oversize_components":0,"unresident_components":0,"duplicates":0,"meshes":0,"faces":0,"solid":0}
	var by_word:Dictionary={};var by_offset:Dictionary={};var by_anim:Dictionary={}
	for frag:Dictionary in I.build(source):
		if frag.category==3:by_word[int(frag.word)]=frag
		elif frag.category in [1,2]:by_offset["%d:%d"%[frag.category,frag.offset]]=frag
		elif frag.category==7:
			var a:Dictionary=frag.animation
			by_anim[JSON.stringify([a.period,a.thresholds,a.words])]=frag
	var idx:=NativeMesh.scene_index(source)
	var nodes:Array[Dictionary]=[]
	for q in idx:
		add_face(source,{"type":0,"record":int(idx[q].record.offset),"quad":int(q)},idx,by_word,by_offset,by_anim,nodes)
	stats.source_scene_faces=nodes.size()
	terrain_bodies(source,by_offset,nodes,stats)
	var lines:Dictionary={}
	var links:Array[Array]=[]
	for i in nodes.size():
		links.append([])
		var node:Dictionary=nodes[i]
		for edge in EDGES:
			var a:Vector3i=node.points[edge[0]];var b:Vector3i=node.points[edge[1]]
			var d:=direction(b-a)
			if d==Vector3i.ZERO:continue
			# Same exact infinite 3D line and visibility condition;
			# overlap must have positive length, not point contact.
			var key:=str(node.tag)+":"+str(d)+":"+str(cross(a,d))
			var low:=mini(dot(a,d),dot(b,d));var high:=maxi(dot(a,d),dot(b,d))
			if not lines.has(key):lines[key]=[]
			for old:Dictionary in lines[key]:
				if old.id==i or mini(high,int(old.high))<=maxi(low,int(old.low)):continue
				if not links[i].has(old.id):links[i].append(old.id);links[int(old.id)].append(i)
			lines[key].append({"id":i,"low":low,"high":high})
	var visited:Dictionary={};var rows:Array=[];var signatures:Dictionary={};var valid_words:Dictionary={}
	var decoder:=Tiles.new(source)
	for start in nodes.size():
		if visited.has(start):continue
		var queue:Array[int]=[start];visited[start]=true;var at:=0
		while at<queue.size():
			var cur:=queue[at];at+=1
			for next:int in links[cur]:
				if visited.has(next):continue
				visited[next]=true;queue.append(next)
		if queue.size()<2:continue
		stats.connected_components+=1
		var faces:Array[Dictionary]=[]
		for id in queue:faces.append(nodes[id])
		var layout:=NativeMesh.layout(faces,source)
		var span:Vector3=layout.high-layout.low
		# Two or more genuinely folded planes, not a sloping flat sheet.
		var normal:=Vector3.ZERO;var folded:=false
		for f in faces:
			var a:Vector3=f.vertices[1]-f.vertices[0];var b:Vector3=f.vertices[2]-f.vertices[0]
			var n:=a.cross(b).normalized()
			if n.length_squared()<0.5:continue
			if normal==Vector3.ZERO:normal=n
			elif absf(normal.dot(n))<0.995:folded=true
		if not folded or minf(span.x,minf(span.y,span.z))<=0.0:stats.flat_components+=1;continue
		if faces.size()>128 or layout.size.x>32 or layout.size.y>32 or span.z>255.0:stats.oversize_components+=1;continue
		var good:=true;var budget:=0
		for f in faces:
			if f.fragment.is_empty():good=false;break
			var words:Array=f.fragment.get("animation",{"words":[f.word]}).words
			budget+=words.size()
			for word in words:
				if not valid_words.has(word):valid_words[word]=not B.is_marker(int(word)) and B.validate(source,int(word)) and decoder.texture_word(int(word))!=null
				if not valid_words[word]:good=false;break
			if not good:break
		if not good or budget>128:stats.unresident_components+=1;continue
		# Stable source ordering beginning at the leftmost face, then
		# depth and original descriptor order. Display cells are not geometry.
		faces.sort_custom(func(a,b):
			var ac:Vector3=a.vertices[0];var bc:Vector3=b.vertices[0]
			for p in a.vertices:ac=ac.min(p)
			for p in b.vertices:bc=bc.min(p)
			if ac.x!=bc.x:return ac.x<bc.x
			if ac.y!=bc.y:return ac.y<bc.y
			if ac.z!=bc.z:return ac.z<bc.z
			return JSON.stringify(a.ref)<JSON.stringify(b.ref))
		var sig:Array=[]
		for f in faces:
			var vertices:Array=[]
			for p in f.points:vertices.append(str(p-point(layout.low)))
			sig.append(JSON.stringify([vertices,art(f.fragment)]))
		sig.sort()
		var signature:=JSON.stringify([sig,layout.blocked])
		if signatures.has(signature):stats.duplicates+=1;continue
		signatures[signature]=true
		var template:=D.new_document()
		template.width=mini(8,faces.size());template.height=ceili(float(faces.size())/template.width)
		template.anchor_x=0;template.anchor_y=template.height-1
		template.collision_width=layout.size.x;template.collision_height=layout.size.y
		template.solid=not layout.blocked.is_empty()
		template.native_mesh=[]
		for i in faces.size():
			var f:Dictionary=faces[i]
			template.pieces.append(D.ref(source,f.fragment,i%int(template.width),i/int(template.width)))
			template.native_mesh.append(f.ref)
		var is_body:=faces.any(func(f):return int(f.ref.type)>0)
		var kind:="Raised body" if is_body else "Native mesh"
		template.name="AREA%03d %s %03d (%d faces)"%[source.area,kind,rows.size()+1,faces.size()]
		rows.append({"template":template,"kind":kind,"record":int(faces[0].ref.get("record",-1))})
		stats.meshes+=1;stats.faces+=faces.size();stats.solid+=int(template.solid)
	return {"rows":rows,"stats":stats}
