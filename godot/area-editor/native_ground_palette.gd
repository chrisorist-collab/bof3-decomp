extends RefCounted
## Source-derived multi-material corner-Wang terrain palette.
## Native floor descriptors, actual same-height adjacency and oriented swatch
## corners supply material families and transition parts. No generated texture.
const C:=preload("res://area_codec.gd")
const Tiles:=preload("res://native_tiles.gd")
const CORNERS:=[Vector2i(0,0),Vector2i(1,0),Vector2i(0,1),Vector2i(1,1)]
const DIRS:=[Vector2i.UP,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.LEFT]
const EDGE_CORNERS:=[[0,1],[1,3],[2,3],[0,2]]
const OPPOSITE_CORNERS:=[[2,3],[0,2],[0,1],[1,3]]
var source:Dictionary
var decoder:Tiles
var known:Dictionary
var palette:Array[Dictionary]=[]
var materials:Array[Dictionary]=[]
var arts:Array[Dictionary]=[]
var tile_art:Dictionary={}
var patterns:Dictionary={}
var stats:Dictionary={}
var _pair_cache:Dictionary={}
var _recessed_boundary:=false
# Native per-art, exact signed slope and collision-class context.
# Only a corpus audit disables the production context guard.
var slope_context_strict:=true
var slope_identity=preload("res://native_slope_identity.gd").new()
var _slope_active_family:=-1
var _slope_related_pool:Dictionary={}
var _observed:Array[Dictionary]=[]
var _recipient_inventory:Dictionary={}
var _resident:Dictionary={}
var _anchors:Dictionary={}
var _target_sha:=""
var _target_size:=Vector2i.ZERO
var _target_blank:=false
var _context_active:=false
var _target_code:=0
var _foreign:=false
var _target:Dictionary={}
var _target_bytes:PackedByteArray
var _existing:Dictionary={}
var _existing_external:Dictionary={}
var _existing_transformed:Dictionary={}
var contact_family_enabled:=true
var contact_family=preload("res://native_ground_family_role.gd").new()
var corner_recipe_enabled:=true
var corner_recipe_solver=preload("res://native_corner_recipe_solver.gd").new()
var flat_virtual:=true
var flat_cross_virtual:=true
var authored_intent_enabled:=true
var ground_intent=preload("res://native_ground_intent.gd").new()
var flat_orientation=preload("res://native_flat_orientation.gd").new()
var transition_ring=preload("res://native_transition_ring.gd").new()
var corner_context=preload("res://native_corner_context.gd").new()
var organic_edge=preload("res://native_organic_edge.gd").new()
var soil_fringe=preload("res://native_soil_fringe.gd").new()
var field_variation=preload("res://native_field_variation.gd").new()
var surface_composition=preload("res://native_surface_composition.gd").new()
var companion_enabled:=true
var companions=preload("res://native_path_companions.gd").new()
var arrangement=preload("res://native_arrangement_atlas.gd").new()
var shade_links:Dictionary={}
var _shade_cache:Dictionary={}
var _relief_cache:Dictionary={}
var _auto_slope_style_cache:Dictionary={}
# Explicit Source relief should optimize a coherent native material surface,
# not merely select a valid descriptor independently on each slope cell.
var relief_coherence:=true
var relief_virtual:=true
var _relief_donor_cache:Dictionary={}
var native_detail=preload("res://native_ground_pattern.gd").new()
var _detail_style:Dictionary={}
var relief_orientation=preload("res://native_relief_orientation.gd").new()
var relief_reference=preload("res://native_relief_context.gd").new()

func _init(base:Dictionary,tiles:Tiles)->void:
	source=base
	decoder=tiles
	known=C.Paint.inventory(source)
	_learn()

func _sample(tile:int)->Dictionary:
	var texture:=decoder.swatch(tile)
	if texture==null:return {}
	return _sample_image(texture.get_image())

func _sample_image(image:Image)->Dictionary:
	if image.get_size()!=Vector2i(16,16):return {}
	var corner:Array[Vector3]=[Vector3.ZERO,Vector3.ZERO,Vector3.ZERO,Vector3.ZERO]
	var edges:Array[Vector3]=[Vector3.ZERO,Vector3.ZERO,Vector3.ZERO,Vector3.ZERO]
	var strips:Array=[]
	for _i in 4:strips.append([Vector3.ZERO,Vector3.ZERO,Vector3.ZERO,Vector3.ZERO])
	var mean:=Vector3.ZERO
	var squared:=0.0
	var opaque:=0
	var shadow_pixels:=0
	var luminances:=PackedFloat32Array()
	for y in 16:
		for x in 16:
			var c:=image.get_pixel(x,y)
			var rgb:=Vector3(c.r,c.g,c.b)
			mean+=rgb/256.0
			squared+=rgb.length_squared()/256.0
			opaque+=int(c.a>=0.95)
			var lum:=_luma(rgb);luminances.append(lum)
			if lum<0.018:shadow_pixels+=1
			if (x<5 or x>=11) and (y<5 or y>=11):corner[int(x>=11)+2*int(y>=11)]+=rgb/25.0
			if y<2:edges[0]+=rgb/32.0;strips[0][x/4]+=rgb/8.0
			if x>=14:edges[1]+=rgb/32.0;strips[1][y/4]+=rgb/8.0
			if y>=14:edges[2]+=rgb/32.0;strips[2][x/4]+=rgb/8.0
			if x<2:edges[3]+=rgb/32.0;strips[3][y/4]+=rgb/8.0
	if opaque<240 or mean.length()<0.025:return {}
	var low_contrast:=0;var low_cut:=maxf(0.018,_luma(mean)*0.32)
	for lum in luminances:
		if lum<low_cut:low_contrast+=1
	var spread:=0.0
	for k in 4:spread=maxf(spread,corner[k].distance_to(mean))
	return {"mean":mean,"corner":corner,"edges":edges,"edge_strips":strips,"shadow_fraction":float(shadow_pixels)/256.0,"deep_shadow_fraction":float(low_contrast)/256.0,"spread":spread,"roughness":sqrt(maxf(0,squared-mean.length_squared()))}

func _native_tile(bytes:PackedByteArray,w:int,p:Vector2i)->int:
	return bytes.decode_u16(bytes.decode_u16(2)*4+2*(p.y*w+p.x))

func _height(bytes:PackedByteArray,w:int,p:Vector2i,k:int)->int:
	return bytes.decode_s8(48+4*(p.y*w+p.x)+k)

func _same_edge(bytes:PackedByteArray,w:int,p:Vector2i,q:Vector2i,d:int)->bool:
	for k in 2:
		if _height(bytes,w,p,EDGE_CORNERS[d][k])!=_height(bytes,w,q,OPPOSITE_CORNERS[d][k]):return false
	return true

func _pattern(labels:Array)->String:
	return "%d,%d,%d,%d"%labels

func _observe_neighbors(cells:PackedInt32Array,w:int,h:int,bytes:PackedByteArray)->void:
	for y in h:
		for x in w:
			var aid:=cells[y*w+x]
			if aid<0:continue
			var p:=Vector2i(x,y)
			for d in [1,2]:
				var q:Vector2i=p+DIRS[d]
				if q.x>=w or q.y>=h:continue
				var bid:=cells[q.y*w+q.x]
				if bid<0 or not _same_edge(bytes,w,p,q,d):continue
				var akey:int=bid*4+d
				var bkey:int=aid*4+(d+2)%4
				_observed[aid][akey]=int(_observed[aid].get(akey,0))+1
				_observed[bid][bkey]=int(_observed[bid].get(bkey,0))+1
				if aid==bid:arts[aid].repeats+=1

func _connected(aid:int,bid:int)->bool:
	for d in 4:
		if _observed[aid].has(bid*4+d) and arts[aid].edges[d].distance_to(arts[bid].edges[(d+2)%4])<0.125:return true
	return false

func _seed_order(a:int,b:int)->bool:
	return arts[a].occurrences>arts[b].occurrences if arts[a].occurrences!=arts[b].occurrences else (arts[a].representative<arts[b].representative)

func _learn()->void:
	var bytes:PackedByteArray=source.bundle
	var w:int=source.width
	var h:int=source.height
	var words:Dictionary={}
	var ids:=known.keys()
	ids.sort()
	# Share analysis for descriptor chains using the same oriented texture word.
	for tile:int in ids:
		var word:=bytes.decode_u32(source.tiles+4*tile)
		if not words.has(word):
			var sample:=_sample(tile)
			if sample.is_empty():
				words[word]=-1
			else:
				words[word]=arts.size()
				sample.merge({"word":word,"tiles":[],"representative":tile,"floor":-1,"occurrences":0,"flat_open":0,"flat_solid":0,"relief_open":0,"relief_solid":0,"slope_profiles":{},"repeats":0,"seed":-1,"labels":[]})
				arts.append(sample)
				_observed.append({})
		var aid:int=words[word]
		if aid<0:continue
		tile_art[tile]=aid
		arts[aid].tiles.append(tile)
		if (int(known[tile])&1)!=0 and arts[aid].floor<0:arts[aid].floor=tile
	var cells:=PackedInt32Array()
	cells.resize(w*h);cells.fill(-1)
	for y in h:
		for x in w:
			var tile:=_native_tile(bytes,w,Vector2i(x,y))
			var aid:int=tile_art.get(tile,-1)
			if aid>=0:
				cells[y*w+x]=aid
				arts[aid].occurrences+=1
				var p:=Vector2i(x,y)
				var flat:=true
				for k in range(1,4):
					if _height(bytes,w,p,k)!=_height(bytes,w,p,0):flat=false;break
				var open:bool=bytes[int(source.code)+y*w+x] in [0,0xc0]
				var category:=("flat_" if flat else "relief_")+("open" if open else "solid")
				arts[aid][category]+=1
				if not flat:
					var profile:=slope_profile_key(bytes,w,p,int(bytes[int(source.code)+y*w+x]))
					arts[aid].slope_profiles[profile]=int(arts[aid].slope_profiles.get(profile,0))+1
	_observe_neighbors(cells,w,h,bytes)
	var seeds:Array[int]=[]
	for aid in arts.size():
		var art:=arts[aid]
		# Repeated native floor usage and consistent corner samples establish
		# material interiors. Highly contrasting transition pieces are not
		# exposed as standalone brush swatches.
		if art.floor>=0 and (art.repeats>0 or art.occurrences>=3) and art.spread<=maxf(0.075,minf(0.125,0.055+0.5*art.roughness)):
			seeds.append(aid)
	# Maps that consist of a small, unique tiled room can still contain a pure
	# material; there is no useful requirement that every seed have repeats.
	if seeds.is_empty():
		for aid in arts.size():
			if arts[aid].floor>=0 and arts[aid].spread<=0.12:seeds.append(aid)
	seeds.sort_custom(_seed_order)
	for aid:int in seeds:
		var art:=arts[aid]
		var best:=-1
		var cost:=INF
		for mid in materials.size():
			var group:=materials[mid]
			var prototype:Dictionary=arts[group.art]
			var dist:float=art.mean.distance_to(prototype.mean)
			var same_texture_style:bool=absf(art.roughness-prototype.roughness)<0.075
			var connected:=false
			if dist<0.105:
				for other:int in group.seeds:
					if _connected(aid,other):connected=true;break
			# Similar oriented textures in observed native adjacency can be
			# variants; exact color resemblance alone has a tighter threshold.
			if (dist<=0.047 and same_texture_style) or (dist<=0.105 and connected and same_texture_style):
				if dist<cost:cost=dist;best=mid
		if best<0:
			best=materials.size()
			materials.append({"art":aid,"tile":art.floor,"seeds":[],"pure":0,"transitions":0,"transition_keys":{},"occurrences":0})
		arts[aid].seed=best
		materials[best].seeds.append(aid)
		materials[best].occurrences+=art.occurrences
	# Collect actual source corner evidence from same-height neighbors with
	# known material interiors. This is explicitly not arbitrary image-only
	# tile classification.
	var votes:Array=[]
	for aid in arts.size():votes.append([{}, {}, {}, {}])
	for y in h:
		for x in w:
			var aid:=cells[y*w+x]
			if aid<0 or arts[aid].seed>=0:continue
			var p:=Vector2i(x,y)
			for d in 4:
				var q:Vector2i=p+DIRS[d]
				if q.x<0 or q.y<0 or q.x>=w or q.y>=h:continue
				var bid:=cells[q.y*w+q.x]
				if bid<0 or arts[bid].seed<0:continue
				var group:int=arts[bid].seed
				for k in 2:
					var corner:int=EDGE_CORNERS[d][k]
					var other:int=OPPOSITE_CORNERS[d][k]
					if _height(bytes,w,p,corner)!=_height(bytes,w,q,other):continue
					if arts[aid].corner[corner].distance_to(arts[bid].corner[other])>0.155:continue
					var row:Dictionary=votes[aid][corner]
					row[group]=int(row.get(group,0))+1
	for aid in arts.size():
		var art:=arts[aid]
		var labels:Array[int]=[]
		if art.seed>=0:labels.assign([art.seed,art.seed,art.seed,art.seed])
		else:
			for k in 4:
				var best:=-1
				var cost:=INF
				var nearby:Dictionary=votes[aid][k]
				var highest:=0
				for n in nearby.values():highest=maxi(highest,int(n))
				for mid in materials.size():
					var dist:float=art.corner[k].distance_to(arts[materials[mid].art].mean)
					if dist>0.16:continue
					var score:float=dist-0.09*float(nearby.get(mid,0))/maxi(1,highest)
					if score<cost:cost=score;best=mid
				labels.append(best)
		art.labels=labels
	preload("res://native_ground_local_phase.gd").split_qualified(self)
	for aid in arts.size():
		var art:=arts[aid];var labels:Array=art.labels
		if labels.has(-1) or labels.size()!=4:continue
		var key:=_pattern(labels)
		if not patterns.has(key):patterns[key]=[]
		for tile:int in art.tiles:
			patterns[key].append({"tile":tile,"art":aid})
			var group_ids:Dictionary={}
			for label:int in labels:group_ids[label]=true
			for label:int in group_ids:
				if group_ids.size()==1:materials[label].pure+=1
				else:
					materials[label].transitions+=1
					materials[label].transition_keys[key]=true
	for mid in materials.size():
		var group:=materials[mid]
		var tile:int=group.tile
		var ctx:Dictionary={"flat_open":0,"flat_solid":0,"relief_open":0,"relief_solid":0}
		for aid:int in group.seeds:
			for k in ctx:ctx[k]+=int(arts[aid][k])
		group["source_context"]=ctx
		var role: String="walkable ground" if ctx.flat_open>0 else ("solid surface" if ctx.flat_solid>0 else "relief only")
		palette.append({"kind":"ground_material","category":9,"name":"Ground %03d"%[mid+1],"tile":tile,
			"family":mid,"offset":source.tiles+4*tile,"thumbnail":decoder.swatch(tile),"variants":group.pure,
			"transitions":group.transition_keys.size(),"transition_parts":group.transitions,"area":source.area,"native_occurrences":group.occurrences,"source_context":ctx,"source_role":role})
	stats={"terrain_descriptors":known.size(),"distinct_surfaces":arts.size(),"materials":palette.size(),"patterns":patterns.size(),"seed_surfaces":seeds.size(),"source_pairs":0,"transition_parts":0,"unclassified":0}
	for aid in arts.size():
		stats.source_pairs+=_observed[aid].size()
		if arts[aid].labels.has(-1):stats.unclassified+=1
		else:
			var labels:Array=arts[aid].labels
			if not labels.all(func(v):return v==labels[0]):stats.transition_parts+=arts[aid].tiles.size()

	_catalog_relief_accents()
	_learn_shades()
	contact_family.learn(self)
	for family:int in contact_family.roles:
		materials[family].contact_only=true
		palette[family].source_role="structural/contact only - match native edge geometry"
		palette[family].name="Ground %03d (contact)"%[family+1]
	fixture_roles=preload("res://native_ground_fixture_roles.gd").learn(self)
	for family:int in fixture_roles:
		var role:Dictionary=fixture_roles[family]
		materials[family].fixture_role=role.role
		palette[family].fixture_role=role.role
		palette[family].source_role="Native "+role.name+"; explicit construction artwork"
		palette[family].name=role.name
		palette[family].short_name=role.short



## Do not promote a rare isolated flat use of dominantly sloped native art
## to a repeatable lawn/path. Determine this from the original AREA, not
## family IDs or color. Keep isolated accents and valid source slope profiles.
var surface_role_strict:=true
var fixture_roles:Dictionary={}
func _catalog_relief_accents()->void:
	var possible:Dictionary={}
	for family in materials.size():
		var ctx:Dictionary=materials[family].source_context
		if int(ctx.relief_open)+int(ctx.relief_solid)>4*(int(ctx.flat_open)+int(ctx.flat_solid)):
			possible[family]={"open":{},"solid":0,"relief":0}
	if possible.is_empty():return
	for y in range(1,int(source.height)-1):
		for x in range(1,int(source.width)-1):
			var c:=C.cell(source,x,y)
			if c.code not in [0,16] or not c.tile:continue
			var labels:=_material_labels(int(c.tile))
			if labels.size()!=4 or not possible.has(labels[0]) or not labels.all(func(f):return f==labels[0]):continue
			var row:Dictionary=possible[labels[0]]
			if c.corners.min()!=c.corners.max():row.relief+=1
			elif c.code==16:row.solid+=1
			else:row.open[Vector2i(x,y)]=int(c.corners[0])
	for family:int in possible:
		var cells:Dictionary=possible[family].open
		if cells.is_empty() or int(possible[family].relief)<=4*(cells.size()+int(possible[family].solid)):continue
		var adjacent:=false
		for p:Vector2i in cells:
			for d:Vector2i in DIRS:
				if cells.has(p+d) and int(cells[p+d])==int(cells[p]):adjacent=true;break
			if adjacent:break
		if adjacent:continue
		materials[family].isolated_relief=true
		materials[family].flat_accent_count=cells.size()
		materials[family].relief_accent_observations=int(possible[family].relief)
		palette[family].source_role="relief / isolated flat accent"
		palette[family].name="Ground %03d (relief accent)"%[family+1]
		palette[family].flat_accent_count=cells.size()

func _flat_open_surface(p:Vector2i)->bool:
	if not _interior(p) or _target_sloped(p):return false
	var code:int=_target_bytes[_target_code+p.y*_target_size.x+p.x]
	return _target_tile(p)==0 or code in [0,0xc0]

func _relief_accent_rejections(stroke:Dictionary,family:int)->Dictionary:
	var rejected:Dictionary={}
	if not _context_active or not surface_role_strict or not materials[family].get("isolated_relief",false):return rejected
	var flat:Dictionary={};var pure:Array=[family,family,family,family]
	for p:Vector2i in stroke:
		if _flat_open_surface(p):flat[p]=_height(_target_bytes,_target_size.x,p,0)
	for p:Vector2i in flat:
		for d:Vector2i in DIRS:
			var q:=p+d
			if not _flat_open_surface(q) or _height(_target_bytes,_target_size.x,q,0)!=int(flat[p]):continue
			if flat.has(q) or _labels_at(q,family)==pure:
				rejected[p]=true;break
	return rejected

## Lighting is a distinct opt-in brush, not a reclassification of the
## semantic terrain palette. Native AREA053 has the same green ground
## across several baked brightness ranges, but nearby brown/stone art
## must remain separate. Admit a shade link only with repeated actual
## source adjacency, similar chromaticity and an oriented continuous edge.
func _learn_shades()->void:
	var counts:Dictionary={}
	for aid in arts.size():
		var art:Dictionary=arts[aid]
		var family:int=art.seed
		if family<0:continue
		for k in _observed[aid]:
			var bid:int=int(k)/4;var d:int=int(k)%4
			var other:Dictionary=arts[bid];var next:int=other.seed
			if next<0 or next==family:continue
			if (int(art.word)&C.Paint.ORDER_MASK)!=(int(other.word)&C.Paint.ORDER_MASK):continue
			var a:Vector3=arts[materials[family].art].mean;var b:Vector3=arts[materials[next].art].mean
			if a.normalized().distance_to(b.normalized())>0.065:continue
			if art.edges[d].distance_to(other.edges[(d+2)%4])>0.125:continue
			var key:=Vector2i(family,next)
			counts[key]=int(counts.get(key,0))+int(_observed[aid][k])
	for key:Vector2i in counts:
		if counts[key]<3:continue
		if not shade_links.has(key.x):shade_links[key.x]={}
		shade_links[key.x][key.y]=counts[key]
	stats["shade_links"]=0
	for linked in shade_links.values():stats["shade_links"]+=linked.size()

func shade_members(family:int)->Array[int]:
	if _shade_cache.has(family):return _shade_cache[family]
	var result:Array[int]=[]
	if family<0 or family>=materials.size():return result
	var origin:Vector3=arts[materials[family].art].mean
	result.append(family)
	var cursor:=0
	while cursor<result.size():
		var i:=result[cursor];cursor+=1
		for other:int in shade_links.get(i,{}):
			if result.has(other):continue
			var v:Vector3=arts[materials[other].art].mean
			if v.normalized().distance_to(origin.normalized())<=0.085:result.append(other)
	result.sort()
	_shade_cache[family]=result
	return result

func _luma(c:Vector3)->float:
	return c.dot(Vector3(0.2126,0.7152,0.0722))

func _material_labels(tile:int)->Array:
	var aid:int=tile_art.get(tile,-1)
	return [] if aid<0 else arts[aid].labels

func _target_tile(p:Vector2i)->int:
	return _native_tile(_target_bytes,_target_size.x,p)

func _existing_tile(p:Vector2i)->int:
	if _existing.has(p):return _existing[p]
	return -1 if _foreign else _target_tile(p)

func _interior(p:Vector2i)->bool:
	return p.x>0 and p.y>0 and p.x<_target_size.x-1 and p.y<_target_size.y-1

func _recipient_anchor(tile:int)->int:
	if not _foreign:return tile
	return _recipient_anchor_word(source.bundle.decode_u32(source.tiles+4*tile))

func _recipient_anchor_word(word:int)->int:
	var order:int=word&C.Paint.ORDER_MASK
	if _anchors.has(order):return _anchors[order]
	var found:=-1
	var fallback:=-1
	var ids:=_recipient_inventory.keys()
	ids.sort()
	for id:int in ids:
		if (int(_recipient_inventory[id])&1)==0:continue
		if fallback<0:fallback=id
		if (_target.bundle.decode_u32(_target.tiles+4*id)&C.Paint.ORDER_MASK)==order:
			found=id;break
	# Same qualified carrier rule as Codec.blank_floor_anchor: the blank
	# cell's geometry is floor-only, while the verified borrowed material
	# carries its own native ordering flags. AREA053 lit grass otherwise
	# cannot be painted onto an AREA009 carrier.
	if found<0:found=fallback
	_anchors[order]=found
	return found

func _compatible(p:Vector2i,tile:int)->bool:
	if _target_blank and not _foreign and (int(known.get(tile,0))&1)==0:return false
	if not _foreign:
		return _target_blank or C.Paint.compatible(_target,_target_bytes,p.x,p.y,tile,known)
	var word:int=source.bundle.decode_u32(source.tiles+4*tile)
	if not _resident.has(word):_resident[word]=C.Borrow.validate(source,word,true) and not C.Borrow.is_marker(word)
	if not _resident[word]:return false
	if _target_blank:return _recipient_anchor(tile)>0
	# Borrowed material changes art only. The original retail native descriptor
	# chain is preserved, including any wall links and floor ordering.
	return _native_tile(_target.bundle,_target.width,p)>0

## A source map can use a third near-identical color family along a two-
## material seam. For an absent exact global pattern, resolve the two
## intended native material interiors directly against the actual oriented
## corners again, without requiring a manually selected base/path pair.
## This is a constrained alternative reading of a real source tile, not
## synthetic art or rotation; pure unrelated materials cannot be relabeled.
func _pair_variants(labels:Array)->Array:
	var distinct:Array=[]
	for label in labels:
		if not distinct.has(label):distinct.append(label)
	if distinct.size()!=2:return []
	distinct.sort()
	var key:="%d:%d"%distinct
	if not _pair_cache.has(key):
		var a:int=distinct[0];var b:int=distinct[1]
		var am:Vector3=arts[materials[a].art].mean
		var bm:Vector3=arts[materials[b].art].mean
		var separation:=am.distance_to(bm)
		var result:Dictionary={}
		if separation>=0.047:
			for aid in arts.size():
				var art:=arts[aid]
				if art.seed>=0 or art.labels.has(-1):continue
				var pattern:Array=[]
				var quality:=0.0
				var valid:=true
				for k in 4:
					var c:Vector3=art.corner[k]
					var da:=c.distance_to(am);var db:=c.distance_to(bm)
					var label:=a if da<db else b
					var original:int=art.labels[k]
					if minf(da,db)>0.16:
						valid=false;break
					# Permit an alternate interpretation only when the
					# independently inferred family is color-near the
					# requested class and this source pattern is mixed.
					if original!=label:
						var native_mean:Vector3=arts[materials[original].art].mean
						if native_mean.distance_to(am if label==a else bm)>0.095:
							valid=false;break
						quality+=0.05
						if (original==a or original==b) and absf(da-db)>0.055:
							valid=false;break
					pattern.append(label)
					quality+=minf(da,db)/4.0
				if not valid or not pattern.has(a) or not pattern.has(b):continue
				var pattern_id:=_pattern(pattern)
				if not result.has(pattern_id):result[pattern_id]=[]
				for tile:int in art.tiles:result[pattern_id].append({"tile":tile,"art":aid,"quality":quality})
		_pair_cache[key]=result
	return _pair_cache[key].get(_pattern(labels),[])

## Native source geometry constrains ordinary paint.
## Signed corner heights normalized only by vertical translation. The
## descriptor must have occurred on this exact oriented slope and native
## collision byte, not simply a similarly colored flat tile.
func slope_profile_key(bytes:PackedByteArray,w:int,p:Vector2i,code:int)->String:
	var z:Array[int]=[]
	for k in 4:z.append(_height(bytes,w,p,k))
	var low:int=z.min()
	return "%d:%d,%d,%d,%d"%[code,z[0]-low,z[1]-low,z[2]-low,z[3]-low]

func _target_sloped(p:Vector2i)->bool:
	for k in range(1,4):
		if _height(_target_bytes,_target_size.x,p,k)!=_height(_target_bytes,_target_size.x,p,0):return true
	return false

func _paint_context_allowed(p:Vector2i,row:Dictionary)->bool:
	if not _context_active:return true
	var art_labels:Array=row.get("labels",[])
	if art_labels.size()==4 and art_labels.all(func(v):return v==art_labels[0]) and fixture_roles.has(int(art_labels[0])) and int(art_labels[0])!=_slope_active_family:return false
	var code:int=_target_bytes[_target_code+p.y*_target_size.x+p.x]
	if _target_sloped(p):
		if not slope_context_strict:return true
		var profile:=slope_profile_key(_target_bytes,_target_size.x,p,code)
		if int(row.get("slope_profiles",{}).get(profile,0))>0:return true
		return not slope_identity.witness(self,row,profile,_slope_active_family).is_empty()
	var open:bool=_target_tile(p)==0 or code in [0,0xc0]
	return int(row.get("flat_open",0))>0 or (not open and int(row.get("flat_solid",0))>0)

func _existing_context_allowed(p:Vector2i,tile:int)->bool:
	if not _context_active:return true
	var aid:int=tile_art.get(tile,-1)
	if aid>=0:return _paint_context_allowed(p,arts[aid])
	if _existing_external.has(p):
		var ref:Dictionary=_existing_external[p]
		var r:Dictionary=arrangement.for_ref(self,ref)
		if not r.is_empty():return _paint_context_allowed(p,r)
		return not slope_context_strict or not _target_sloped(p)
	return false

func _pick_rows(p:Vector2i,choices:Array,selected:Dictionary)->int:
	var old:=_existing_tile(p)
	var best:=-1
	var cost:=INF
	for row:Dictionary in choices:
		var tile:int=row.tile
		if not _compatible(p,tile) or not _paint_context_allowed(p,arts[int(row.art)]):continue
		if tile==old:return tile
		var aid:int=row.art
		# Proven native pair usage is preferred; oriented edge color is a
		# secondary score. Deterministic coordinate variation avoids an
		# identical pattern of repeated pure tile textures.
		var score:float=float(row.get("quality",0.0))-0.025*log(float(arts[aid].occurrences)+1.0)
		for d in 4:
			var q:Vector2i=p+DIRS[d]
			if not _interior(q) or not _same_edge(_target_bytes,_target_size.x,p,q,d):continue
			var other_tile:int=selected.get(q,_existing_tile(q))
			var bid:int=tile_art.get(other_tile,-1)
			if bid<0:continue
			score+=0.45*arts[aid].edges[d].distance_to(arts[bid].edges[(d+2)%4])
			score-=0.055*log(float(_observed[aid].get(bid*4+d,0))+1.0)
		score+=0.018*float(posmod(p.x*73+p.y*151+tile*31,101))/100.0
		if score<cost:cost=score;best=tile
	return best

## Ordinary painting automatically admits the source relief style only
## where its exact observed signed profile matches. This is not the
## optional approximate relief brush: no nearest-shape fallback here.
func _pick_related_slope(p:Vector2i,family:int,selected:Dictionary)->int:
	if not _context_active or not slope_context_strict or not _target_sloped(p):return -1
	var code:int=_target_bytes[_target_code+p.y*_target_size.x+p.x]
	if code not in [0,16]:return -1
	if not _auto_slope_style_cache.has(family):
		_auto_slope_style_cache[family]=relief_style(family)
	var style:Dictionary=_auto_slope_style_cache[family]
	if not style.ok:return -1
	var key:=_relief_key(_target_bytes,_target_size.x,p,code==16)
	var rows:Array=style.profiles.get(key,{}).values()
	var profile:=slope_profile_key(_target_bytes,_target_size.x,p,code)
	if slope_identity.allowed(self,family):
		var cache_key:="%d:%s"%[family,profile]
		if not _slope_related_pool.has(cache_key):
			var extra:Array=[]
			for aid in arts.size():
				var art:Dictionary=arts[aid]
				if art.floor<1 or art.occurrences<1 or art.labels.size()!=4 or not art.labels.all(func(v):return style.families.has(v)):continue
				if art.slope_profiles.has(profile):continue
				var witness:Dictionary=slope_identity.witness(self,art,profile,family)
				if not witness.is_empty():extra.append({"tile":int(art.floor),"art":aid,"quality":0.0,"donor_slope":witness})
			_slope_related_pool[cache_key]=extra
		rows.append_array(_slope_related_pool[cache_key])
	return _pick_rows(p,rows,selected)
func _pick(p:Vector2i,labels:Array,selected:Dictionary)->int:
	if _context_active and contact_family_enabled and labels.all(func(v):return v==labels[0]) and contact_family.roles.has(int(labels[0])) and _flat_open_surface(p):
		# Select only original reference descriptors actually observed on
		# compatible contact sides, rather than a color-inferred flat seed.
		return _pick_rows(p,contact_family.choices(self,p,int(labels[0])),selected)
	if _context_active and not labels.all(func(v):return v==labels[0]):
		for family:int in labels:
			if preload("res://recessed_band_source.gd").exclusive(self,family):
				# All flat-open native occurrences are in a distinct lower
				# floor band. Neither a color-only alternate nor a local
				# inferred mask establishes a same-height boundary.
				_recessed_boundary=true
				return -1
	var old:=_existing_tile(p)
	if not _detail_style.is_empty() and labels==[_detail_style.family,_detail_style.family,_detail_style.family,_detail_style.family] and _flat_open_surface(p) and (_target_tile(p)==0 or int(_target_bytes[_target_code+p.y*_target_size.x+p.x])==0) and _material_labels(old)!=labels:
		var base_tile:int=_detail_style.base
		if _compatible(p,base_tile) and _paint_context_allowed(p,arts[tile_art[base_tile]]):return base_tile
	if _context_active and companion_enabled and arrangement.enabled(self) and labels.all(func(v):return v==labels[0]) and arrangement.use_family(self,int(labels[0])):
		var local_atlas:Dictionary=arrangement.atlas(self,int(source.area))
		var choices:Array=local_atlas.get("patterns",{}).get(_pattern(labels),[])
		if not choices.is_empty():
			var picked:=_pick_rows(p,choices,selected)
			if picked>=0 or not slope_context_strict or not _target_sloped(p):return picked
	if _material_labels(old)==labels and _compatible(p,old) and _existing_context_allowed(p,old):return old
	var best:=_pick_rows(p,patterns.get(_pattern(labels),[]),selected)
	if best>=0:return best

	best=_pick_rows(p,_pair_variants(labels),selected)
	if best>=0:return best
	if labels.all(func(v):return v==labels[0]):return _pick_related_slope(p,int(labels[0]),selected)
	return -1

func _prepare_target(target:Dictionary,doc:Dictionary,bytes:PackedByteArray)->void:
	_target=target
	_target_bytes=bytes
	_target_size=Vector2i(bytes[0],bytes[1])
	_target_blank=int(doc.version)>=7
	_context_active=false
	_detail_style={}
	_slope_active_family=-1
	_recessed_boundary=false
	_target_code=int(C.Blank.layout(doc,target).code) if _target_blank else int(target.code)
	_foreign=target.source_sha256!=source.source_sha256
	if _target_sha!=target.source_sha256:
		_target_sha=target.source_sha256
		_recipient_inventory=C.Paint.inventory(target)
		_anchors.clear()
	_existing.clear();_existing_external.clear();_existing_transformed.clear()
	for row:Dictionary in doc.get("borrowed_tiles",[]):
		var p:=Vector2i(row.x,row.y)
		if row.has("orientation") or row.has("join") or row.has("blend"):
			_existing_transformed[p]=row
			_existing[p]=-1
			continue
		_existing[p]=int((int(row.offset)-int(source.tiles))/4) if int(row.area)==int(source.area) and row.source_sha256==source.source_sha256 else -1
		if _existing[p]<0 and _target_blank and int(doc.get("target_area",-1))==200:_existing_external[p]=row
func _labels_at(p:Vector2i,family:int)->Array:
	if _context_active and flat_virtual and _existing_transformed.has(p) and _flat_open_surface(p):
		var transformed:Dictionary=flat_orientation.for_ref(self,_existing_transformed[p])
		if not transformed.is_empty():return transformed.labels
	if _context_active and companion_enabled:
		if _existing_external.has(p):
			var cross:Dictionary=arrangement.cross_existing(self,p)
			if not cross.is_empty():return cross.labels
		var junction:Dictionary=arrangement.junction_existing(self,p,family)
		if not junction.is_empty():return junction.labels
	if _context_active and companion_enabled and arrangement.enabled(self) and (arrangement.use_family(self,family) or _existing_external.has(p)):
		var verified:Dictionary=arrangement.for_ref(self,_existing_external[p]) if _existing_external.has(p) else arrangement.local(self,_existing_tile(p))
		if not verified.is_empty() and arrangement.local_label_allowed(self,family,verified.labels):return verified.labels
	var labels:=_material_labels(_existing_tile(p))
	if labels.size()==4:return labels
	if _existing_external.has(p):
		var entry:Dictionary=companions.for_ref(self,_existing_external[p],family)
		if not entry.is_empty():return entry.labels
	return []

func preview_swatch(result:Dictionary,p:Vector2i)->Texture2D:
	if result.get("transformed_refs",{}).has(p):
		var r:Dictionary=result.transformed_refs[p]
		if int(r.get("area",source.area))==int(source.area):
			if r.has("join"):
				var image:=C.CornerRecipe.image(source,decoder,int(r.offset),r.join)
				return ImageTexture.create_from_image(image) if image!=null else null
			return decoder.floor_texture_word(int(r.word))
		var d:Dictionary=arrangement.donor(self,int(r.area))
		if not d.is_empty() and d.source.source_sha256==r.source_sha256:return d.decoder.floor_texture_word(int(r.word))
		return null
	var alternate:Dictionary=result.get("companion_refs",{}).get(p,{})
	if not alternate.is_empty():
		return arrangement.texture(self,alternate) if alternate.get("cross_junction",false) or (arrangement.enabled(self) and arrangement.has_area(self,int(alternate.area))) else companions.texture(self,alternate)
	return decoder.swatch(result.patch[p])

func plan(target:Dictionary,doc:Dictionary,bytes:PackedByteArray,stroke:Dictionary,family:int,natural_detail:bool=false)->Dictionary:
	_prepare_target(target,doc,bytes)
	_context_active=_target_blank and int(doc.get("target_area",-1))==200
	if _context_active and authored_intent_enabled:ground_intent.sync(doc,target,bytes)
	_slope_active_family=family
	if family<0 or family>=materials.size():return {"ok":false,"patch":{},"preview_tiles":{},"missing":{},"skipped":stroke.size(),"error":"Choose a verified terrain material."}
	if fixture_roles.get(family,{}).get("role","")=="fixture":return {"ok":false,"patch":{},"preview_tiles":{},"missing":{},"skipped":stroke.size(),"error":"Use the electrical cabinet builder or Raw terrain (advanced) for decorative cable art."}
	if _context_active and natural_detail:_detail_style=native_detail.learn(self,family)
	var pure:Array=[family,family,family,family]
	var vertices:Dictionary={}
	var core:Dictionary={}
	var skipped:=0
	var context_rejected:=0
	var slope_retained:Dictionary={}
	var related_slopes:Dictionary={}
	var donor_slopes:Dictionary={}
	var role_rejected:=_relief_accent_rejections(stroke,family)
	var contact_rejected:Dictionary={}
	var rejected_core:Dictionary={}
	for p:Vector2i in stroke:
		if _context_active and contact_family_enabled and _interior(p) and not contact_family.permits(self,p,family):
			contact_rejected[p]=true;rejected_core[p]=true;skipped+=1;context_rejected+=1;continue
		if role_rejected.has(p):rejected_core[p]=true;skipped+=1;context_rejected+=1;continue
		if not _interior(p) or (not _target_blank and _native_tile(target.bundle,target.width,p)==0):
			skipped+=1;continue
		if _pick(p,pure,{})<0:
			skipped+=1
			if _context_active:
				rejected_core[p]=true
				context_rejected+=1
				if slope_context_strict and _target_sloped(p):slope_retained[p]=true
			continue
		core[p]=true
		for k in 4:
			var v:Vector2i=p+CORNERS[k]
			vertices[Vector3i(v.x,v.y,_height(bytes,_target_size.x,p,k))]=true
	var desired:Dictionary={}
	var unmatched:=0
	for v:Vector3i in vertices:
		for k in 4:
			var p:Vector2i=Vector2i(v.x,v.y)-CORNERS[k]
			if not _interior(p) or _height(bytes,_target_size.x,p,k)!=v.z:continue
			if core.has(p):desired[p]=pure.duplicate();continue
			var old:=_existing_tile(p)
			var former_labels:=_material_labels(old)
			if former_labels.size()==4 and former_labels.all(func(v):return v==former_labels[0]) and fixture_roles.has(int(former_labels[0])) and int(former_labels[0])!=family:continue
			var labels:=ground_intent.labels_for(self,p) if _context_active and authored_intent_enabled else []
			if labels.is_empty():labels=_labels_at(p,family)
			if labels.size()!=4 or labels.has(-1):
				if _target_tile(p)>0:unmatched+=1
				continue
			if not desired.has(p):desired[p]=labels.duplicate()
			desired[p][k]=family
	var fringe:Dictionary={}
	if _context_active and companion_enabled and arrangement.enabled(self):
		fringe=arrangement.repair_fringe(self,desired,core,vertices,family)
	var keys:=desired.keys()
	keys.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
	var patch:Dictionary={}
	var preview_tiles:Dictionary={}
	var missing:Dictionary={}
	var companion_refs:Dictionary={}
	var arrangement_refs:Dictionary={}
	var local_patch:Dictionary={}
	for p:Vector2i in keys:
		var old:=_existing_tile(p)
		var labels:Array=desired[p]
		if _context_active and companion_enabled and not core.has(p):
			labels=arrangement.junction_reconcile(self,p,labels,vertices)
			desired[p]=labels
		var prior_labels:=_labels_at(p,family)
		if _context_active and flat_virtual and _existing_transformed.has(p) and prior_labels==labels and _flat_open_surface(p):continue
		if _context_active and surface_role_strict and materials[family].get("isolated_relief",false) and not core.has(p) and labels==pure and prior_labels!=pure and _flat_open_surface(p):
			var repeats_accent:=false
			for d:Vector2i in DIRS:
				var q:=p+d
				if _flat_open_surface(q) and _height(bytes,_target_size.x,q,0)==_height(bytes,_target_size.x,p,0) and (core.has(q) or _labels_at(q,family)==pure):repeats_accent=true;break
			if repeats_accent:missing[p]=true;role_rejected[p]=true;continue
		var mixed:bool=not labels.all(func(v):return v==labels[0])
		var verified_existing:Dictionary={}
		if mixed and companion_enabled and arrangement.enabled(self):
			verified_existing=arrangement.for_ref(self,_existing_external[p]) if _existing_external.has(p) else arrangement.local(self,old)
		if mixed and companion_enabled and _context_active:
			var existing_junction:Dictionary=arrangement.junction_existing(self,p,family)
			if not existing_junction.is_empty() and existing_junction.labels==labels:continue
			var junction:Dictionary=arrangement.junction_pick(self,labels,p,local_patch,companion_refs)
			if not junction.is_empty():
				var chosen:int=junction.tile
				if int(junction.area)==int(source.area):
					if chosen==old:continue
					patch[p]=chosen;local_patch[p]=chosen;preview_tiles[p]=_recipient_anchor(chosen) if _foreign else chosen
				else:
					var former:Dictionary=_existing_external.get(p,{})
					if int(former.get("area",-1))==int(junction.area) and int(former.get("offset",-1))==int(junction.offset):continue
					var anchor:=_recipient_anchor_word(int(junction.word))
					if anchor<1:continue
					companion_refs[p]=junction;patch[p]=chosen;preview_tiles[p]=anchor
				arrangement_refs[p]=junction
				continue
		var role_tile_ok:bool=not _context_active or not contact_family_enabled or mixed or contact_family.permits_tile(self,p,int(labels[0]),old)
		if role_tile_ok and _existing_context_allowed(p,old) and prior_labels==labels and (not mixed or not companion_enabled or not arrangement.enabled(self) or not verified_existing.is_empty() or (arrangement.group(self).size()==1 and not arrangement.pair_eligible(self,p,labels))):continue
		if not core.has(p) and mixed and not verified_existing.is_empty() and _paint_context_allowed(p,verified_existing) and arrangement.equivalent(self,verified_existing.labels,labels) and arrangement.pair_eligible(self,p,labels):continue
		if mixed and companion_enabled and arrangement.enabled(self) and _target_blank and int(doc.get("target_area",-1))==200 and arrangement.pair_eligible(self,p,labels):
			var observed:Dictionary=arrangement.pick(self,labels,p,local_patch,companion_refs)
			if observed.is_empty():
				missing[p]=true
				if _context_active and slope_context_strict and _target_sloped(p):slope_retained[p]=true
				continue
			var chosen:int=observed.tile
			if int(observed.area)==int(source.area):
				patch[p]=chosen;local_patch[p]=chosen;preview_tiles[p]=_recipient_anchor(chosen) if _foreign else chosen
			else:
				var carrier:int=_recipient_anchor_word(int(observed.word))
				if carrier<1:missing[p]=true;continue
				companion_refs[p]=observed;patch[p]=chosen;preview_tiles[p]=carrier
			arrangement_refs[p]=observed
			continue
		var tile:=_pick(p,labels,local_patch)
		if tile<0:
			if companion_enabled and _target_blank and int(doc.get("target_area",-1))==200:
				var alternate:Dictionary=companions.pick(self,labels,p,local_patch,companion_refs,family)
				if not alternate.is_empty():
					var carrier:=_recipient_anchor_word(int(alternate.word))
					if carrier>0:
						var current_ref:Dictionary=_existing_external.get(p,{})
						if int(current_ref.get("area",-1))==int(alternate.area) and int(current_ref.get("offset",-1))==int(alternate.offset):continue
						companion_refs[p]=alternate;patch[p]=int(alternate.tile);preview_tiles[p]=carrier;continue
			missing[p]=true
			if _context_active and slope_context_strict and _target_sloped(p):slope_retained[p]=true
			continue
		if _context_active and slope_context_strict and _target_sloped(p) and labels.all(func(v):return v==labels[0]) and _material_labels(tile)!=labels:
			related_slopes[p]={"tile":tile,"profile":slope_profile_key(_target_bytes,_target_size.x,p,int(_target_bytes[_target_code+p.y*_target_size.x+p.x]))}
		if _context_active and slope_context_strict and _target_sloped(p):
			var local_art:Dictionary=arts[int(tile_art[tile])]
			var profile:=slope_profile_key(_target_bytes,_target_size.x,p,int(_target_bytes[_target_code+p.y*_target_size.x+p.x]))
			if not local_art.slope_profiles.has(profile):
				var proof:Dictionary=slope_identity.witness(self,local_art,profile,family)
				if not proof.is_empty():donor_slopes[p]=proof
		if tile==old:continue
		patch[p]=tile;local_patch[p]=tile
		preview_tiles[p]=(_recipient_anchor(tile) if _target_blank else _native_tile(target.bundle,target.width,p)) if _foreign else tile
	var detail_restored:Dictionary=native_detail.reconcile(self,patch,local_patch,preview_tiles,companion_refs) if _context_active and natural_detail else {}
	var restored_field:Dictionary=field_variation.reconcile(self,patch,local_patch,preview_tiles,companion_refs,desired) if _context_active and natural_detail and arrangement.enabled(self) else {}
	var natural_details:Dictionary=native_detail.apply(self,_detail_style,core,desired,patch,local_patch,preview_tiles,companion_refs) if not _detail_style.is_empty() else {}
	var transformed_refs:Dictionary={}
	if _context_active and flat_virtual and not missing.is_empty():
		var former_patch:=patch.duplicate();var former_preview:=preview_tiles.duplicate();var former_missing:=missing.duplicate();var former_local:=local_patch.duplicate()
		transformed_refs=flat_orientation.resolve(self,desired,missing,local_patch,companion_refs,patch,preview_tiles,family)
		if natural_detail and not transformed_refs.is_empty():
			var detail_external:=companion_refs.duplicate()
			for p in transformed_refs:detail_external[p]=transformed_refs[p]
			var restored:Dictionary=native_detail.reconcile(self,patch,local_patch,preview_tiles,detail_external)
			# Recheck against the final actual neighbor art after detail restoration.
			# If a source-supported corner no longer fits, retain the ordinary plan.
			var valid:=true
			for p:Vector2i in transformed_refs:
				if flat_orientation.fit(self,transformed_refs[p],p,local_patch,companion_refs,transformed_refs,missing,family)==INF:valid=false;break
			if valid:
				detail_restored.merge(restored,true)
				for p in restored:natural_details.erase(p)
			else:
				patch=former_patch;preview_tiles=former_preview;missing=former_missing;local_patch=former_local;transformed_refs.clear()
	if _context_active and flat_virtual and corner_recipe_enabled and not missing.is_empty():
		var repaired:Dictionary=corner_recipe_solver.resolve(self,desired,missing,local_patch,companion_refs,transformed_refs,patch,preview_tiles,family,role_rejected)
		transformed_refs.merge(repaired)
	var organic_edges:Dictionary=organic_edge.apply(self,desired,patch,local_patch,companion_refs,transformed_refs,preview_tiles,missing,family) if _context_active and natural_detail and flat_virtual and arrangement.enabled(self) else {}
	var ring_changes:Dictionary=transition_ring.apply(self,desired,patch,local_patch,companion_refs,transformed_refs,preview_tiles,missing,arrangement_refs) if _context_active and natural_detail and arrangement.enabled(self) else {}
	var corner_changes:Dictionary=corner_context.apply(self,desired,patch,local_patch,companion_refs,transformed_refs,preview_tiles,missing,arrangement_refs) if _context_active and natural_detail and arrangement.enabled(self) else {}
	var soil_details:Dictionary=soil_fringe.apply(self,core,desired,patch,local_patch,companion_refs,transformed_refs,preview_tiles,missing,arrangement_refs,family) if _context_active and natural_detail and authored_intent_enabled and arrangement.enabled(self) else {}
	var field_details:Dictionary=field_variation.apply(self,core,desired,patch,local_patch,preview_tiles,companion_refs,transformed_refs,family) if _context_active and natural_detail and arrangement.enabled(self) else {}
	var surface_composition_details:Dictionary=surface_composition.apply(self,core,desired,patch,local_patch,preview_tiles,companion_refs,transformed_refs,missing,arrangement_refs,family) if _context_active and natural_detail and arrangement.enabled(self) else {}
	for p in patch:slope_retained.erase(p)
	return {"ok":true,"patch":patch,"preview_tiles":preview_tiles,"foreign":_foreign,"companion_refs":companion_refs,"arrangement_refs":arrangement_refs,"transformed_refs":transformed_refs,"fringe":fringe,"organic_edges":organic_edges,"ring_changes":ring_changes,"corner_changes":corner_changes,"soil_details":soil_details,"field_details":field_details,"surface_composition":surface_composition_details,"restored_field":restored_field,"missing":missing,"desired":desired,"authored_intent":desired.duplicate(true),"intent_family":family,
		"skipped":skipped,"rejected_core":rejected_core,"context_rejected":context_rejected,"role_rejected":role_rejected,"contact_rejected":contact_rejected,"slope_retained":slope_retained,"related_slopes":related_slopes,"donor_slopes":donor_slopes,"natural_details":natural_details,"detail_restored":detail_restored,"unmatched":unmatched,"error":"","warning":(("%d verified transitions unavailable; %d unrelated corner(s) retained; %d cells lack a native material valid for this surface."%[missing.size(),unmatched,context_rejected])+(" Native recessed floor material: use the Recessed native floor band builder." if _recessed_boundary else "")+(" %d unsupported native slope profiles retained; use Source relief for related relief materials."%slope_retained.size() if not slope_retained.is_empty() else "")+(" %d cells retained: this original relief material is only an isolated flat accent. Paint a slope or choose repeatable flat ground."%role_rejected.size() if not role_rejected.is_empty() else "")+(" %d cells retained: this native material is structural/contact art, not ordinary flat ground. Use matching native edge geometry or another ground swatch."%contact_rejected.size() if not contact_rejected.is_empty() else "")) if not missing.is_empty() or unmatched or context_rejected else ""}

func commit(target:Dictionary,doc:Dictionary,result:Dictionary)->Dictionary:
	if not result.get("ok",false):return C.fail(str(result.get("error","Invalid smart terrain plan.")))
	var patch:Dictionary=result.patch
	if patch.is_empty():
		var current:=C.materialize(doc,target)
		return {"ok":true,"document":doc,"bundle":current.bundle,"changed":0,"skipped":result.skipped} if current.ok else current
	var candidate:=doc.duplicate(true)
	var blank:=int(doc.version)>=7
	var foreign:bool=result.foreign
	var refs:Dictionary={}
	var cells:Dictionary={}
	for row:Dictionary in candidate.get("borrowed_tiles",[]):refs[Vector2i(row.x,row.y)]=row
	for row:Dictionary in candidate.get("blank_cells" if blank else "tiles",[]):cells[Vector2i(row.x,row.y)]=row
	for p:Vector2i in patch:
		var tile:int=patch[p]
		if blank:
			var anchor:int=result.preview_tiles[p]
			cells[p]={"x":p.x,"y":p.y,"tile":anchor,"solid":cells.get(p,{}).get("solid",false)}
		elif foreign or tile==_native_tile(target.bundle,target.width,p):
			cells.erase(p)
		else:cells[p]={"x":p.x,"y":p.y,"tile":tile}
		var alternate:Dictionary=result.get("companion_refs",{}).get(p,{})
		var rotated:Dictionary=result.get("transformed_refs",{}).get(p,{})
		if not rotated.is_empty():
			refs[p]={"x":p.x,"y":p.y,"area":int(rotated.get("area",source.area)),"offset":int(rotated.get("offset",int(source.tiles)+4*tile)),"source_sha256":rotated.get("source_sha256",source.source_sha256)}
			if rotated.has("join"):refs[p].join=rotated.join.duplicate()
			else:refs[p].orientation=int(rotated.orientation)
		elif not alternate.is_empty():refs[p]={"x":p.x,"y":p.y,"area":int(alternate.area),"offset":int(alternate.offset),"source_sha256":alternate.source_sha256}
		elif foreign:refs[p]={"x":p.x,"y":p.y,"area":int(source.area),"offset":source.tiles+4*tile,"source_sha256":source.source_sha256}
		else:refs.erase(p)
	candidate["blank_cells" if blank else "tiles"]=cells.values()
	candidate.borrowed_tiles=refs.values()
	C.normalize_schema(candidate)
	var compiled:=C.materialize(candidate,target)
	if not compiled.ok:return compiled
	var canonical:=C.canonical(candidate)
	if authored_intent_enabled and blank and int(doc.get("target_area",-1))==200:
		_prepare_target(target,canonical,compiled.bundle)
		_context_active=true
		_slope_active_family=int(result.get("intent_family",-1))
		ground_intent.apply(self,canonical,target,compiled.bundle,result)
	return {"ok":true,"document":canonical,"bundle":compiled.bundle,"changed":patch.size(),"skipped":result.skipped,"missing":result.missing,"warning":result.warning}

## A verified native-shade candidate brush over existing terrain. No
## color modifier, generated pixels or source coordinates are persisted.
## Per-corner light targets and oriented edge strips select original
## descriptors; four bounded sweeps improve seams without copying a map.
func plan_light_pool(target:Dictionary,doc:Dictionary,bytes:PackedByteArray,stroke:Dictionary,centers:Dictionary,family:int,radius:int,center_pct:float,edge_pct:float)->Dictionary:
	_prepare_target(target,doc,bytes)
	var members:=shade_members(family)
	var empty:={"ok":false,"patch":{},"preview_tiles":{},"missing":{},"skipped":stroke.size(),"error":"No independently verified native lighting variants for this material."}
	if members.size()<2 or centers.is_empty():return empty
	var lo:=INF;var hi:=0.0
	for m in members:
		var lum:=_luma(arts[materials[m].art].mean)
		lo=minf(lo,lum);hi=maxf(hi,lum)
	if hi-lo<0.025:return empty
	var candidates:Array=[]
	for aid in arts.size():
		var art:Dictionary=arts[aid]
		if art.floor<0 or art.occurrences<1 or art.labels.size()!=4 or not art.labels.all(func(v):return members.has(v)):continue
		# A native scene may bake its black outer void into an otherwise
		# green tile. It is not a continuous-floor lighting swatch.
		if float(art.shadow_fraction)>0.035 or float(art.deep_shadow_fraction)>0.07:continue
		if _target_blank:candidates.append({"tile":int(art.floor),"art":aid})
		else:
			for tile:int in art.tiles:candidates.append({"tile":tile,"art":aid})
	if candidates.is_empty():return empty
	var choices:Dictionary={};var base_costs:Dictionary={};var selected:Dictionary={};var skipped:=0
	var missing:Dictionary={}
	var keys:Array=stroke.keys();keys.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
	for p:Vector2i in keys:
		var old:=_existing_tile(p);var labels:=_material_labels(old)
		if not _interior(p) or _target_tile(p)==0 or labels.size()!=4 or not labels.all(func(v):return members.has(v)):
			skipped+=1;continue
		var center_distance:=INF
		for point:Vector2i in centers:center_distance=minf(center_distance,Vector2(p-point).length())
		if center_distance>float(radius)+2.5:skipped+=1;continue
		var goals:Array[float]=[]
		var old_art:Dictionary=arts[tile_art[old]]
		for corner_index in 4:
			var corner:Vector2i=CORNERS[corner_index]
			var distance:=INF
			for point:Vector2i in centers:distance=minf(distance,(Vector2(p+corner)-Vector2(point)-Vector2(0.5,0.5)).length())
			var blend:=smoothstep(0.0,1.0,clampf(1.0-distance/maxf(1.0,float(radius)+0.5),0.0,1.0))
			var level:=lerpf(edge_pct,center_pct,blend)/100.0
			var wanted:=lerpf(lo,hi,clampf(level,0.0,1.0))
			# Two-cell source-only feather beyond the selected light radius.
			# Match the existing terrain at the outer edge instead of
			# introducing a sharp rectangular dark brush boundary.
			var feather:=smoothstep(0.0,2.0,maxf(0.0,distance-float(radius)-0.5))
			goals.append(lerpf(wanted,_luma(old_art.corner[corner_index]),feather))
		var rows:Array=[]
		for row:Dictionary in candidates:
			var tile:int=row.tile
			if not _compatible(p,tile):continue
			var art:Dictionary=arts[row.art]
			var cost:=0.0
			for i in 4:cost+=absf(_luma(art.corner[i])-goals[i])*0.25
			cost+=0.004*float(posmod(p.x*73+p.y*151+tile*31,101))/100.0
			rows.append({"tile":tile,"art":row.art,"base":cost})
		if rows.is_empty():missing[p]=true;continue
		rows.sort_custom(func(a,b):return a.base<b.base)
		choices[p]=rows.slice(0,32)
		selected[p]=int(rows[0].tile)
		base_costs[p]=goals
	var initial:=selected.duplicate()
	keys=choices.keys();keys.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
	for i in 4:
		var order:=keys.duplicate()
		if i%2==1:order.reverse()
		for p:Vector2i in order:
			var best:=int(selected[p]);var best_cost:=INF
			for row:Dictionary in choices[p]:
				var aid:int=row.art;var art:Dictionary=arts[aid];var cost:float=row.base
				for d in 4:
					var q:Vector2i=p+DIRS[d]
					if not _interior(q) or not _same_edge(bytes,_target_size.x,p,q,d):continue
					var other:int=tile_art.get(int(selected.get(q,_existing_tile(q))),-1)
					if other<0:continue
					var o:Dictionary=arts[other]
					if o.labels.size()!=4 or not o.labels.all(func(v):return members.has(v)):continue
					var opp:=(d+2)%4
					cost+=0.35*art.edges[d].distance_to(o.edges[opp])
					for k in 4:cost+=0.07*art.edge_strips[d][k].distance_to(o.edge_strips[opp][k])
					var evidence:int=_observed[aid].get(other*4+d,0)
					cost-=0.018*log(float(evidence)+1.0)
					if aid==other and evidence==0:cost+=0.014
				if cost<best_cost:best_cost=cost;best=int(row.tile)
			selected[p]=best
	var patch:Dictionary={};var preview_tiles:Dictionary={}
	for p:Vector2i in selected:
		var tile:int=selected[p]
		if tile==_existing_tile(p):continue
		patch[p]=tile
		preview_tiles[p]=(_recipient_anchor(tile) if _target_blank else _target_tile(p)) if _foreign else tile
	return {"ok":true,"patch":patch,"preview_tiles":preview_tiles,"foreign":_foreign,"missing":missing,"skipped":skipped,"shade_members":members,"targets":base_costs,"initial_metrics":_shade_metrics(initial,base_costs),"final_metrics":_shade_metrics(selected,base_costs),"error":"","warning":"%d source shade groups; %d unrelated or empty cells left alone."%[members.size(),skipped]}
func _shade_metrics(selection:Dictionary,goals:Dictionary)->Dictionary:
	var seam:=0.0;var edges:=0;var target_error:=0.0;var tiles_seen:Dictionary={}
	for p:Vector2i in selection:
		var tile:int=selection[p];var art:Dictionary=arts[tile_art[tile]]
		tiles_seen[tile]=true
		for k in 4:target_error+=absf(_luma(art.corner[k])-float(goals[p][k]))/4.0
		for d in [1,2]:
			var q:Vector2i=p+DIRS[d]
			if not selection.has(q) or not _same_edge(_target_bytes,_target_size.x,p,q,d):continue
			var other:Dictionary=arts[tile_art[int(selection[q])]]
			for k in 4:seam+=art.edge_strips[d][k].distance_to(other.edge_strips[(d+2)%4][k])/4.0
			edges+=1
	return {"edge_error":seam/maxi(1,edges),"target_error":target_error/maxi(1,selection.size()),"unique_tiles":tiles_seen.size(),"cells":selection.size(),"edges":edges}
## Learn the native grass-to-exposed-rock relationship from source grid data.
## A steep family must predominantly occur on real blocked slopes, and be
## repeatedly connected to the selected base through source material labels
## or welded neighbor edges. This excludes unrelated painted buildings/water.
func _relief_key(bytes:PackedByteArray,w:int,p:Vector2i,solid:bool)->String:
	var z:Array[int]=[]
	for k in 4:z.append(_height(bytes,w,p,k))
	var lo:int=z.min()
	return "%d:%d,%d,%d,%d"%[int(solid),z[0]-lo,z[1]-lo,z[2]-lo,z[3]-lo]

func relief_style(family:int)->Dictionary:
	if family<0 or family>=materials.size():return C.fail("Choose a native base ground material.")
	if _relief_cache.has(family):return _relief_cache[family]
	var bytes:PackedByteArray=source.bundle;var w:int=source.width;var h:int=source.height
	var hist:Dictionary={};var links:Dictionary={};var observed:Array=[]
	for y in range(1,h-1):
		for x in range(1,w-1):
			var pos:=Vector2i(x,y);var c:=C.cell(source,x,y)
			if not c.tile or c.code not in [0,16]:continue
			var labels:=_material_labels(c.tile)
			if labels.size()!=4 or labels.has(-1):continue
			var unique:Dictionary={}
			for f in labels:unique[f]=true
			var rise:int=c.corners.max()-c.corners.min()
			if unique.size()==1:
				var f:int=labels[0]
				if not hist.has(f):hist[f]={"total":0,"steep_solid":0}
				hist[f].total+=1;hist[f].steep_solid+=int(c.code==16 and rise>4)
			for f in unique:
				for j in unique:
					if f>=j:continue
					var key:=Vector2i(f,j);links[key]=int(links.get(key,0))+1
			for d in [1,2]:
				var q:Vector2i=pos+DIRS[d]
				if not _same_edge(bytes,w,pos,q,d):continue
				var neighbor:=C.cell(source,q.x,q.y)
				if not neighbor.tile or neighbor.code not in [0,16]:continue
				var other:=_material_labels(neighbor.tile)
				if other.size()!=4 or other.has(-1):continue
				for k in 2:
					var f:int=labels[EDGE_CORNERS[d][k]];var j:int=other[OPPOSITE_CORNERS[d][k]]
					if f==j:continue
					var key:=Vector2i(mini(f,j),maxi(f,j));links[key]=int(links.get(key,0))+1
			observed.append({"tile":c.tile,"labels":labels,"profile":_relief_key(bytes,w,pos,c.code==16),"steep":rise>4})
	var common:Dictionary={family:true};var expanding:=true
	while expanding:
		expanding=false
		for f in hist:
			if common.has(f) or hist[f].total<6 or float(hist[f].steep_solid)/float(hist[f].total)<0.6:continue
			for related in common.keys():
				if int(links.get(Vector2i(mini(f,related),maxi(f,related)),0))<3:continue
				common[f]=true;expanding=true;break
	if common.size()<2:return C.fail("This selected native ground material has no repeatedly connected, predominantly steep solid exposure family.")
	var profiles:Dictionary={};var source_count:=0
	for row in observed:
		if not row.labels.all(func(v):return common.has(v)):continue
		if not profiles.has(row.profile):profiles[row.profile]={}
		var pool:Dictionary=profiles[row.profile]
		if not pool.has(row.tile):pool[row.tile]={"tile":int(row.tile),"art":int(tile_art[row.tile]),"count":0,"exposure":float(row.labels.filter(func(v):return v!=family).size())/4.0}
		pool[row.tile].count+=1;source_count+=1
	var eligible:Array=common.keys();eligible.sort()
	var result:={"ok":true,"families":eligible,"base":family,"histogram":hist,"links":links,"profiles":profiles,"observations":source_count}
	_relief_cache[family]=result;return result

## A native art descriptor can be reused on independently authored relief.
## Approximation uses only steep source observations of the same collision
## class, with at least one common minimum and maximum corner. The shape
## budget is one normalized corner unit; exact profiles always take priority.
func _relief_profile(key:String)->Dictionary:
	var parts:=key.split(":")
	var corners:Array[int]=[]
	for v in parts[1].split(","):corners.append(int(v))
	return {"solid":int(parts[0]),"z":corners,"rise":int(corners.max())}

func _relief_distance(a:Dictionary,b:Dictionary)->float:
	if a.solid!=b.solid or a.rise<=4 or b.rise<=4:return INF
	var common_high:=false;var common_low:=false;var distance:=0.0
	for i in 4:
		common_high=common_high or (a.z[i]==a.rise and b.z[i]==b.rise)
		common_low=common_low or (a.z[i]==0 and b.z[i]==0)
		distance+=absf(float(a.z[i])/float(a.rise)-float(b.z[i])/float(b.rise))
	return distance if common_high and common_low else INF

func _relief_neighbors(style:Dictionary,key:String)->Dictionary:
	var target:=_relief_profile(key);var pool:Dictionary={}
	if target.rise<=4:return pool
	for source_key:String in style.profiles:
		var shape:=_relief_profile(source_key);var distance:=_relief_distance(target,shape)
		if distance>1.0:continue
		for row:Dictionary in style.profiles[source_key].values():
			if row.exposure<=0.0:continue
			var chosen:=row.duplicate()
			chosen["profile"]=source_key;chosen["distance"]=distance
			if not pool.has(row.tile) or distance<float(pool[row.tile].distance) or (is_equal_approx(distance,pool[row.tile].distance) and row.count>pool[row.tile].count):
				pool[row.tile]=chosen
	return pool
## Explicit blending can borrow only the same collision class and similarly
## oriented source grades. The native surface, not its geometry, is reused.
func _coherent_relief_neighbors(style:Dictionary,key:String)->Dictionary:
	var target:=_relief_profile(key);var pool:Dictionary={}
	if target.rise==0:return pool
	for source_key:String in style.profiles:
		if source_key==key:continue
		var shape:=_relief_profile(source_key)
		if shape.solid!=target.solid or shape.rise==0 or (shape.rise>4)!=(target.rise>4):continue
		if target.rise<=4 and absi(shape.rise-target.rise)>2:continue
		if target.rise>4 and absf(float(shape.rise-target.rise))/maxf(1.0,target.rise)>0.5:continue
		var shared_high:=false;var shared_low:=false;var shape_delta:=0.0
		for k in 4:
			shared_high=shared_high or (target.z[k]==target.rise and shape.z[k]==shape.rise)
			shared_low=shared_low or (target.z[k]==0 and shape.z[k]==0)
			shape_delta+=absf(float(target.z[k])/target.rise-float(shape.z[k])/shape.rise)
		if not shared_high or not shared_low or shape_delta>1.0:continue
		var distance:=shape_delta+0.15*absf(float(shape.rise-target.rise))/maxf(1.0,target.rise)
		for row:Dictionary in style.profiles[source_key].values():
			var chosen:=row.duplicate()
			chosen["profile"]=source_key;chosen["distance"]=distance;chosen["coherent_blend"]=true
			if not pool.has(row.art) or distance<float(pool[row.art].distance) or (is_equal_approx(distance,pool[row.art].distance) and row.count>pool[row.art].count):pool[row.art]=chosen
	return pool

## Learn actual grass/rock rim swatches from original welded contact vertices.
## A flat source rim may be borrowed on a mild incline only in explicit
## blending mode and only when the oriented cliff-contact mask agrees.
func _relief_contact_catalog(style:Dictionary)->Dictionary:
	if style.has("contact_catalog"):return style.contact_catalog
	var vertices:Dictionary={};var result:Dictionary={};var bytes:PackedByteArray=source.bundle;var w:int=source.width;var h:int=source.height
	for y in range(1,h-1):
		for x in range(1,w-1):
			var c:=C.cell(source,x,y);var labels:=_material_labels(c.tile)
			if c.code!=16 or c.corners.max()-c.corners.min()<=4 or labels.size()!=4 or not labels.all(func(v):return style.families.has(v)):continue
			for k in 4:vertices[Vector3i(x+(k&1),y+(k>>1),int(c.corners[k]))]=true
	for y in range(1,h-1):
		for x in range(1,w-1):
			var c:=C.cell(source,x,y);var labels:=_material_labels(c.tile)
			if c.code not in [0,16] or c.corners.max()-c.corners.min()>4 or labels.size()!=4 or not labels.all(func(v):return style.families.has(v)):continue
			var mask:=0
			for k in 4:
				if vertices.has(Vector3i(x+(k&1),y+(k>>1),int(c.corners[k]))):mask|=1<<k
			if mask==0:continue
			var key:="%d:%d"%[c.code,mask]
			if not result.has(key):result[key]={}
			var profile:=_relief_key(bytes,w,Vector2i(x,y),c.code==16)
			var art:int=tile_art[c.tile]
			var record_key:="%d:%s"%[art,profile]
			if not result[key].has(record_key):result[key][record_key]={"tile":c.tile,"art":art,"profile":profile,"exposure":float(labels.filter(func(v):return v!=style.base).size())/4.0,"count":0,"source_contact_mask":mask,"witness":Vector2i(x,y)}
			result[key][record_key].count+=1
	style["contact_catalog"]=result
	return result
func _relief_score(p:Vector2i,row:Dictionary,selection:Dictionary,steep:bool,exposure_goal:Array=[],reference_context:bool=false,selected_evidence:Dictionary={})->float:
	var aid:int=row.art;var own_art:Dictionary=row.get("virtual_art",arts[aid]);var score:=-0.025*log(1.0+float(row.count))
	score+=0.10*absf(float(row.exposure)-(1.0 if steep else 0.0))
	score+=((0.6+0.65*float(row.distance)) if reference_context else (0.25+0.35*float(row.distance))) if row.get("coherent_blend",false) else 1.5*float(row.get("distance",0.0))
	if row.has("rotation_profile"):score+=0.08
	if exposure_goal.size()>=2:
		var labs:Array=own_art.labels
		var selected_family:int=exposure_goal[0]
		for k in 4:
			var exposed:=float(labs[k]!=selected_family)
			score+=((0.85 if steep else 0.65) if reference_context else (2.5 if steep else 1.1))*absf(exposed-float(exposure_goal[1][k]))
	if reference_context and exposure_goal.size()>=3:score+=(2.8 if steep else 0.9)*absf(float(row.exposure)-float(exposure_goal[2]))
	for d in 4:
		var q:Vector2i=p+DIRS[d]
		if not _interior(q) or not _same_edge(_target_bytes,_target_size.x,p,q,d):continue
		var other:int=selection.get(q,_existing_tile(q));var bid:int=tile_art.get(other,-1)
		if bid<0:continue
		var neighbor:Dictionary=selected_evidence.get(q,{})
		var other_art:Dictionary=neighbor.get("virtual_art",arts[bid])
		var observed:bool=not row.has("virtual_art") and not neighbor.has("virtual_art")
		var edge_gap:=0.0
		for strip in 4:
			var gap:float=own_art.edge_strips[d][strip].distance_to(other_art.edge_strips[(d+2)%4][strip])
			edge_gap+=gap/4.0
			score+=(0.65*gap+0.65*maxf(0.0,gap-0.10)) if relief_coherence else 0.22*gap
		if relief_coherence:score+=6.0*maxf(0.0,edge_gap-0.10)
		if reference_context:
			score+=2.5*edge_gap+12.0*maxf(0.0,edge_gap-0.10)+24.0*maxf(0.0,edge_gap-0.12)
			if observed:score-=0.08*log(1.0+float(_observed[aid].get(bid*4+d,0)))
		if relief_coherence:
			var own:Array=own_art.labels;var adjacent:Array=other_art.labels
			if own.size()==4 and adjacent.size()==4:
				for k in 2:
					var f:int=own[EDGE_CORNERS[d][k]];var other_f:int=adjacent[OPPOSITE_CORNERS[d][k]]
					if f>=0 and other_f>=0 and not shade_members(f).has(other_f):score+=0.35
		if observed:score-=0.018*log(1.0+float(_observed[aid].get(bid*4+d,0)))
	score+=float(posmod(p.x*97+p.y*53+int(row.tile)*13,101))*0.0002
	return score

## Retexture an already sculpted surface from exact source profiles first.
## Optional source-guided approximation uses nearby steep observations;
## unsupported profiles and unrelated terrain are preserved. Only art changes.
func plan_relief(target:Dictionary,doc:Dictionary,bytes:PackedByteArray,stroke:Dictionary,family:int,allow_approximate:bool=false,exclude_details:bool=false,reference_context:bool=false)->Dictionary:
	_prepare_target(target,doc,bytes)
	var style:=relief_style(family)
	if not style.ok:return {"ok":false,"error":style.error,"patch":{},"preview_tiles":{},"missing":{},"skipped":stroke.size()}
	var excluded:Dictionary={}
	if exclude_details:
		for f:int in style.families:
			for row:Dictionary in native_detail.learn(self,f).get("details",[]):excluded[int(row.art)]=true
	var choices:Dictionary={};var steep:Dictionary={};var missing:Dictionary={};var skipped:=0;var retained:=0;var approximate:Dictionary={};var cache:Dictionary={}
	var coherent:=relief_coherence and allow_approximate
	reference_context=reference_context and coherent
	var reference_goals:Dictionary=relief_reference.target_goals(self,style,stroke) if reference_context else {}
	var goals:Dictionary={};var steep_vertices:Dictionary={};var blend_cache:Dictionary={}
	if coherent:
		for p:Vector2i in stroke:
			if not _interior(p) or _target_tile(p)<=0:continue
			var label:Array=_material_labels(_existing_tile(p))
			if label.size()!=4 or not label.all(func(v):return style.families.has(v)):continue
			var code:int=bytes[bytes.decode_u16(0x14)*4+p.y*_target_size.x+p.x]
			var z:Array=[]
			for k in 4:z.append(_height(bytes,_target_size.x,p,k))
			if code!=16 or z.max()-z.min()<=4:continue
			for k in 4:steep_vertices[Vector3i(p.x+(k&1),p.y+(k>>1),int(z[k]))]=true
	for p:Vector2i in stroke:
		if not _interior(p) or _target_tile(p)<=0:skipped+=1;continue
		var old:=_existing_tile(p);var labels:=_material_labels(old)
		if labels.size()!=4 or not labels.all(func(v):return style.families.has(v)):skipped+=1;continue
		var code:int=bytes[bytes.decode_u16(0x14)*4+p.y*_target_size.x+p.x]
		if code not in [0,16]:skipped+=1;continue
		var high:=-128;var low:=127
		for k in 4:
			var z:=_height(bytes,_target_size.x,p,k);high=maxi(high,z);low=mini(low,z)
		var exposed_corners:Array=[]
		if coherent:
			for k in 4:exposed_corners.append(float(steep_vertices.has(Vector3i(p.x+(k&1),p.y+(k>>1),_height(bytes,_target_size.x,p,k)))))
			goals[p]=reference_goals.get(p,[family,exposed_corners])
		if high-low<=4 and labels.all(func(v):return v==family):
			var near_steep:=false
			for d in 4:
				var q:Vector2i=p+DIRS[d]
				if not _interior(q) or not _same_edge(bytes,_target_size.x,p,q,d):continue
				var qhigh:=-128;var qlow:=127
				for k in 4:
					var z:=_height(bytes,_target_size.x,q,k);qhigh=maxi(qhigh,z);qlow=mini(qlow,z)
				if qhigh-qlow>4:near_steep=true;break
			if not near_steep and (not coherent or not exposed_corners.has(1.0)):retained+=1;continue
		var key:=_relief_key(bytes,_target_size.x,p,code==16)
		var pool:Dictionary=style.profiles.get(key,{})
		var by_art:Dictionary={}
		for row in pool.values():
			if not _compatible(p,int(row.tile)):continue
			if not by_art.has(row.art) or row.tile==old or (by_art[row.art].tile!=old and row.count>by_art[row.art].count):by_art[row.art]=row
		var rows:Array=by_art.values()
		if relief_coherence and _target_blank and high>low and slope_identity.allowed(self,family):
			var exact_profile:=slope_profile_key(bytes,_target_size.x,p,code)
			var donor_key:="%d:%s"%[family,exact_profile]
			if not _relief_donor_cache.has(donor_key):
				var evidence_rows:Array=[]
				for aid in arts.size():
					var art:Dictionary=arts[aid]
					if art.floor<1 or art.occurrences<1 or art.labels.size()!=4 or not art.labels.all(func(v):return style.families.has(v)) or art.slope_profiles.has(exact_profile):continue
					var proof:Dictionary=slope_identity.witness(self,art,exact_profile,family)
					if not proof.is_empty():evidence_rows.append({"tile":int(art.floor),"art":aid,"count":int(proof.count),"exposure":float(art.labels.filter(func(v):return v!=family).size())/4.0,"donor_slope":proof})
				_relief_donor_cache[donor_key]=evidence_rows
			for row:Dictionary in _relief_donor_cache[donor_key]:
				if not by_art.has(row.art) and _compatible(p,row.tile):rows.append(row)
		if reference_context and high>low and rows.is_empty():
			for rotated:Dictionary in relief_orientation.rows(self,style,key):
				if not excluded.has(int(rotated.art)) and _compatible(p,int(rotated.tile)):rows.append(rotated)
		if relief_virtual and reference_context and _target_blank and int(doc.get("target_area",-1))==200 and high>low and by_art.is_empty():
			for rotated:Dictionary in relief_orientation.virtual_rows(self,style,key):
				if not excluded.has(int(rotated.art)) and _compatible(p,int(rotated.tile)):rows.append(rotated)
		if coherent and high>low:
			if not blend_cache.has(key):blend_cache[key]=_coherent_relief_neighbors(style,key)
			var seen:Dictionary={}
			for row:Dictionary in rows:
				if not row.has("virtual_art"):seen[row.art]=true
			for row:Dictionary in blend_cache[key].values():
				if not seen.has(row.art) and _compatible(p,row.tile):rows.append(row)
		if coherent and high-low<=4 and exposed_corners.has(1.0):
			var contact_mask:=0
			for k in 4:
				if exposed_corners[k]>0.5:contact_mask|=1<<k
			var catalog:=_relief_contact_catalog(style)
			var contact_rows:Dictionary=catalog.get("%d:%d"%[code,contact_mask],{})
			var current_shape:=_relief_profile(key)
			var seen:Dictionary={}
			for row:Dictionary in rows:seen[row.art]=true
			for raw:Dictionary in contact_rows.values():
				if seen.has(raw.art) or not _compatible(p,raw.tile):continue
				var observed_shape:=_relief_profile(raw.profile)
				var distance:=0.0
				if current_shape.rise>0 and observed_shape.rise>0:
					var high_match:=false;var low_match:=false
					for k in 4:
						high_match=high_match or (current_shape.z[k]==current_shape.rise and observed_shape.z[k]==observed_shape.rise)
						low_match=low_match or (current_shape.z[k]==0 and observed_shape.z[k]==0)
						distance+=absf(float(current_shape.z[k])/current_shape.rise-float(observed_shape.z[k])/observed_shape.rise)
					if not high_match or not low_match or distance>1.0:continue
				else:distance=0.25
				var row:=raw.duplicate();row["distance"]=distance;row["coherent_blend"]=true;row["source_contact"]=true
				rows.append(row);seen[row.art]=true
		if not excluded.is_empty():rows=rows.filter(func(v):return not excluded.has(int(v.art)))
		if rows.is_empty() and allow_approximate and high-low>4:
			if not cache.has(key):cache[key]=_relief_neighbors(style,key)
			var nearby:Dictionary=cache[key];var best_distance:=INF
			for row:Dictionary in nearby.values():
				if not excluded.has(int(row.art)) and _compatible(p,int(row.tile)):best_distance=minf(best_distance,float(row.distance))
			for row:Dictionary in nearby.values():
				if excluded.has(int(row.art)) or float(row.distance)>best_distance+0.15 or not _compatible(p,int(row.tile)):continue
				rows.append(row)
			if not rows.is_empty():approximate[p]=true
		if reference_context and code==16 and high-low>4 and not rows.is_empty():
			var role:=relief_reference.exposure(self,style,key)
			var rock_rows:Array=rows.filter(func(v):return float(v.exposure)>=float(role.minimum))
			if not rock_rows.is_empty():rows=rock_rows
		if rows.is_empty():missing[p]=true;continue
		choices[p]=rows
		steep[p]=high-low>4
	var keys:=choices.keys();keys.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
	var selection:Dictionary={};var evidence:Dictionary={}
	for pass_index in (16 if reference_context else (10 if relief_coherence else 4)):
		var order:=keys.duplicate()
		if pass_index&1:order.reverse()
		for p:Vector2i in order:
			var best:=-1;var cost:=INF;var picked:Dictionary={}
			for row in choices[p]:
				var score:=_relief_score(p,row,selection,bool(steep[p]),goals.get(p,[]),reference_context,evidence)
				if score<cost:cost=score;best=int(row.tile);picked=row
			selection[p]=best;evidence[p]=picked
	var patch:Dictionary={};var preview_tiles:Dictionary={};var changed_steep:=0;var matched_steep:=0;var distinct:Dictionary={};var rotated_exact:Dictionary={};var transformed_refs:Dictionary={}
	for p:Vector2i in selection:
		var tile:int=selection[p];distinct[tile]=true
		if evidence[p].get("coherent_blend",false):approximate[p]=true
		if evidence[p].has("rotation_profile"):rotated_exact[p]=evidence[p]
		if steep[p] and not approximate.has(p):matched_steep+=1
		if evidence[p].has("virtual_art"):transformed_refs[p]=evidence[p]
		elif tile==_existing_tile(p):continue
		if steep[p]:changed_steep+=1
		patch[p]=tile
		preview_tiles[p]=(_recipient_anchor(tile) if _target_blank else _native_tile(target.bundle,target.width,p)) if _foreign else tile
	return {"ok":true,"patch":patch,"preview_tiles":preview_tiles,"foreign":_foreign,"missing":missing,"skipped":skipped,"unmatched":skipped,"desired":selection,"matched_steep":matched_steep,"changed_steep":changed_steep,"approximate":approximate,"rotated_exact":rotated_exact,"transformed_refs":transformed_refs,"evidence":evidence,"variants":distinct.size(),"style_families":style.families,"source_observations":style.observations,"flat_retained":retained,"warning":"%d exact steep, %d source-guided approximate; %d unsupported and %d unrelated retained."%[matched_steep,approximate.size(),missing.size(),skipped],"error":""}
