extends RefCounted
## Native terrain sculpting. Heights are the four signed corner bytes; the
## shared vertex graph uses source seams, never fabricated wall textures.
const C:=preload("res://area_codec.gd")
const NativeMesh:=preload("res://native_mesh.gd")
const RAISE:=0
const LOWER:=1
const LEVEL:=2
const RAMP:=3
const MOUNTAIN:=4
const WALK_RISE:=2
# AREA corpus: rises of 8 are common in native solid terrain. Never allow
# an authored walkable cell to use the mountain limit.
const SOLID_RISE:=8
const CORNERS:=[Vector2i.ZERO,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.ONE]

static func _bounds(graph:Dictionary,seeds:Dictionary,lower:bool,extreme:int)->Dictionary:
	var values:=seeds.duplicate()
	var queue:Array=[]
	queue.assign(seeds.keys())
	var cursor:=0
	while cursor<queue.size():
		var node:Vector4i=queue[cursor];cursor+=1
		var value:int=values[node]
		for neighbor:Vector4i in graph[node]:
			var weight:int=graph[node][neighbor]
			var next:=value-weight if lower else value+weight
			var old:=int(values.get(neighbor,extreme))
			if (lower and next>old) or (not lower and next<old):
				values[neighbor]=next
				queue.append(neighbor)
	return values

static func apply(doc:Dictionary,original:Dictionary,points:Array[Vector2i],mode:int,amount:int,start:Vector2i,end:Vector2i)->Dictionary:
	if mode not in [RAISE,LOWER,LEVEL,RAMP,MOUNTAIN] or points.is_empty():return C.fail("Select painted terrain first.")
	var previous:=C.materialize(doc,original)
	if not previous.ok:return previous
	var blank:=int(doc.version)>=7
	var artistic:bool=blank and int(doc.get("target_area",-1))==200 and doc.get("artistic_override",false)
	var mixed:=blank and (doc.has("corner_cells") or artistic)
	var layout:Dictionary=C.Blank.layout(doc,original) if blank else original
	var bytes:PackedByteArray=previous.bundle
	var w:int=layout.width;var h:int=layout.height
	var low:=-128
	var high:=127
	# Pin each authored structure's exact rotated foundation. Adjacent
	# sculpting may feather into surrounding ground, never under a building.
	var foundation_cells:Dictionary={}
	if blank and not artistic:
		for placement:Dictionary in doc.get("composites",[]):
			var template:Dictionary=placement.template
			if not template.has("authored_mesh"):continue
			var footprint:Array=template.get("authored_footprint",[])
			if footprint.is_empty():
				for y in int(template.collision_height):
					for x in int(template.collision_width):footprint.append([x,y])
			for p in footprint:
				var pos:=Vector2i(placement.x,placement.y)+NativeMesh.rotate_xy(Vector2i(p[0],p[1]),int(template.facing))
				foundation_cells[pos]=true
	var selected:Dictionary={}
	var skipped:=0
	for p in points:
		if foundation_cells.has(p) or p.x<1 or p.y<1 or p.x>=w-1 or p.y>=h-1 or bytes.decode_u16(layout.grid+2*(p.y*w+p.x))==0:
			skipped+=1;continue
		if mode==MOUNTAIN and not blank and original.bundle[original.code+p.y*w+p.x] not in [0,0x10]:
			skipped+=1;continue
		selected[p]=true
	if selected.is_empty():return C.fail("Sculpting needs unprotected, painted interior floor. Building foundations are locked.")
	if mode==RAMP and (start==end or not selected.has(start) or not selected.has(end)):
		return C.fail("Drag a ramp between two distinct painted cells.")
	var graph:Dictionary={};var heights:Dictionary={};var cells:Dictionary={}
	var authored_solid:Dictionary={}
	if blank:
		for row in doc.blank_cells:authored_solid[Vector2i(row.x,row.y)]=bool(row.solid)
	var locked:Dictionary={};var appearances:Dictionary={};var selected_nodes:Dictionary={}
	for y in h:
		for x in w:
			var pos:=Vector2i(x,y);var i:=y*w+x
			if bytes.decode_u16(layout.grid+2*i)==0:continue
			var row:Array[Vector4i]=[]
			for k in 4:
				var v:Vector2i=pos+CORNERS[k]
				var current:int=bytes.decode_s8(48+4*i+k)
				var original_height:int=current if mixed else (int(doc.get("base_height",0)) if blank else original.bundle.decode_s8(48+4*i+k))
				# Preserve source discontinuities and deliberately unwelded edits.
				var node:=Vector4i(v.x,v.y,original_height,0 if blank else current)
				if not graph.has(node):graph[node]={}
				heights[node]=current
				appearances[node]=int(appearances.get(node,0))+1
				if x==0 or y==0 or x==w-1 or y==h-1 or foundation_cells.has(pos):locked[node]=current
				if selected.has(pos):selected_nodes[node]=int(selected_nodes.get(node,0))+1
				row.append(node)
			cells[pos]=row
			var solid:bool=bool(authored_solid.get(pos,false) if blank else bytes[layout.code+i]==0x10) or (mode==MOUNTAIN and selected.has(pos))
			for a in 4:
				for b in range(a+1,4):
					var a_node:Vector4i=row[a];var b_node:Vector4i=row[b]
					var rise:=(16 if solid else 4) if mixed else (SOLID_RISE if solid else WALK_RISE)
					# Existing authored/source slopes are not silently flattened.
					if not blank:rise=maxi(rise,absi(int(heights[a_node])-int(heights[b_node])))
					if artistic:rise=255
					var weight:=mini(rise,int(graph[a_node].get(b_node,rise)))
					graph[a_node][b_node]=weight
					graph[b_node][a_node]=weight
	if blank and not artistic:
		for node:Vector4i in heights:
			if appearances[node]!=4 or node.x<2 or node.y<2 or node.x>w-2 or node.y>h-2:
				locked[node]=heights[node]
	var pin_low:=_bounds(graph,locked,true,low)
	var pin_high:=_bounds(graph,locked,false,high)
	var seeds:=locked.duplicate()
	var constrained:=0
	var initial:=0.0
	var direction:=Vector2(end-start)
	var ramp_end:=float(amount)
	if mode==RAMP:
		for v:Vector4i in cells[start]:initial+=float(heights[v])*0.25
		# Signed height at the last cell center, with a two-unit maximum
		# rise across any open cell, including along diagonal ramps.
		var maximum:=floorf((4 if mixed else WALK_RISE)*direction.length_squared()/(absf(direction.x)+absf(direction.y)))
		if not artistic:
			ramp_end=clampf(ramp_end,initial-maximum,initial+maximum)
			if not is_equal_approx(ramp_end,float(amount)):constrained+=1
	for node:Vector4i in selected_nodes:
		if locked.has(node):constrained+=1;continue
		var target:int=heights[node]
		match mode:
			RAISE:target+=maxi(1,amount)
			MOUNTAIN:target+=maxi(1,ceili(float(amount)*float(selected_nodes[node])/4.0))
			LOWER:target-=maxi(1,amount)
			LEVEL:target=amount
			RAMP:
				var t:=clampf((Vector2(node.x,node.y)-Vector2(start)-Vector2(0.5,0.5)).dot(direction)/direction.length_squared(),0.0,1.0)
				target=roundi(lerpf(initial,ramp_end,t))
		var bounded:=clampi(target,maxi(low,int(pin_low.get(node,low))),mini(high,int(pin_high.get(node,high))))
		if bounded!=target:constrained+=1
		seeds[node]=bounded
	var lower:=_bounds(graph,seeds,true,low)
	var upper:=_bounds(graph,seeds,false,high)
	var proposed:=heights.duplicate()
	for node:Vector4i in heights:
		var minimum:=maxi(low,int(lower.get(node,low)))
		var maximum:=mini(high,int(upper.get(node,high)))
		# Uneven brush coverage can request mutually incompatible exact
		# heights (especially at the edge of a mountain stroke). Treat
		# raise/lower as one-sided constraints, letting the neighboring
		# vertices feather in the same direction. LEVEL/RAMP remain exact.
		if mode in [RAISE,MOUNTAIN]:
			proposed[node]=maxi(int(heights[node]),minimum)
		elif mode==LOWER:
			proposed[node]=mini(int(heights[node]),maximum)
		else:
			if minimum>maximum:return C.fail("This terrain has conflicting slope targets. Use a smaller height step or a longer ramp.")
			proposed[node]=clampi(int(heights[node]),minimum,maximum)
		if selected_nodes.has(node) and seeds.has(node) and proposed[node]!=seeds[node]:constrained+=1
	var candidate:=doc.duplicate(true)
	var changed:=0;var feathered:=0
	if blank:
		var flat:Array=[]
		if mixed:
			var relief:Dictionary={}
			candidate.erase("elevations");candidate.erase("terraces")
			for r in candidate.get("corner_cells",[]):relief[Vector2i(r.x,r.y)]=r
			var base:=int(candidate.get("base_height",0))
			for pos:Vector2i in cells:
				var z:Array[int]=[]
				for node:Vector4i in cells[pos]:z.append(int(proposed[node]))
				if z==[base,base,base,base]:relief.erase(pos)
				else:relief[pos]={"x":pos.x,"y":pos.y,"corners":z}
			if relief.is_empty():candidate.erase("corner_cells")
			else:candidate.corner_cells=relief.values()
		else:
			for node:Vector4i in proposed:
				var v:=int(proposed[node])
				if v!=int(doc.get("base_height",0)):flat.append({"x":node.x,"y":node.y,"z":v})
		if mode==MOUNTAIN:
			for row in candidate.blank_cells:
				if selected.has(Vector2i(row.x,row.y)):row.solid=true
		if flat.is_empty():candidate.erase("elevations")
		else:candidate.elevations=flat
		candidate.version=11 if candidate.has("interactions") else (10 if candidate.has("zone_settings") else (9 if candidate.has("elevations") else (8 if candidate.has("borrowed_tiles") else 7)))
		var solids:Dictionary={}
		for row in doc.blank_cells:solids[Vector2i(row.x,row.y)]=row.solid
		for row in candidate.blank_cells:
			var pos:=Vector2i(row.x,row.y)
			var changed_cell:bool=row.solid!=solids[pos]
			for node:Vector4i in cells[pos]:changed_cell=changed_cell or proposed[node]!=heights[node]
			if changed_cell:
				changed+=1
				if not selected.has(pos):feathered+=1
	else:
		var edits:Dictionary={}
		for row in candidate.edits:edits[Vector2i(row.x,row.y)]=row
		for pos:Vector2i in cells:
			var corners:Array=[]
			var differs:=false
			for node:Vector4i in cells[pos]:
				corners.append(proposed[node])
				differs=differs or proposed[node]!=heights[node]
			var solid:bool=edits.get(pos,{}).get("solid",false)
			var new_solid:=mode==MOUNTAIN and selected.has(pos) and int(original.bundle[original.code+pos.y*w+pos.x])==0
			if not differs and (not new_solid or solid):continue
			solid=solid or new_solid
			var base:=C.cell(original,pos.x,pos.y)
			if corners==base.corners and not solid:edits.erase(pos)
			else:
				var row:Dictionary={"x":pos.x,"y":pos.y,"corners":corners}
				if solid:row.solid=true
				edits[pos]=row
			changed+=1
			if not selected.has(pos):feathered+=1
		candidate.edits=edits.values()
	if mixed and candidate.has("wall_tiles"):
		var intermediate:=C.Blank.compile(candidate,original)
		if not intermediate.ok:return intermediate
		candidate.wall_tiles=candidate.wall_tiles.filter(func(r):return C.Records.edge(intermediate.bundle,w,h,int(r.x),int(r.y),int(r.side)==2))
		if candidate.wall_tiles.is_empty():candidate.erase("wall_tiles")
	var validated:=C.materialize(candidate,original)
	if not validated.ok:return validated
	return {"ok":true,"document":C.canonical(candidate),"bundle":validated.bundle,"changed":changed,"skipped":skipped,"feathered":feathered,"constrained":constrained}
