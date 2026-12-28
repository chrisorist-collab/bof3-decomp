extends RefCounted
## Candidate native quad compiler, independent of the current deployed wire.
## No proprietary pixels or byte payloads are emitted to a shareable file.
const Records:=preload("res://scene_records.gd")
const Codec:=preload("res://area_codec.gd")
const Inventory:=preload("res://asset_inventory.gd")
const Borrow:=preload("res://borrowed_material.gd")
const NativeMesh:=preload("res://native_mesh.gd")
const SourceEffects:=preload("res://scene_effects.gd")
const MAX_PIECES:=128
const DIRECTIONS=[Vector2i(1,0),Vector2i(0,1),Vector2i(-1,0),Vector2i(0,-1)]

static func authored_cells(template:Dictionary)->Array[Vector2i]:
	var cells:Array[Vector2i]=[]
	if template.has("authored_footprint"):
		for p in template.authored_footprint:cells.append(Vector2i(int(p[0]),int(p[1])))
	else:
		for y in int(template.collision_height):
			for x in int(template.collision_width):cells.append(Vector2i(x,y))
	return cells

static func compile(source:Dictionary,terrain:PackedByteArray,template:Dictionary,anchor:Vector2i,media:String)->Dictionary:
	return compile_many(source,terrain,[{"x":anchor.x,"y":anchor.y,"template":template}],media)

## Keep complete ordered native static and animated record packets intact.
## Crossed transparent planes can change draw order if split into records.
## Only exact contiguous source packets that resolve to one relocated cell
## qualify; solid static-only meshes retain their previous compiler path.
static func native_packet_groups(template:Dictionary,validated:Dictionary,anchor:Vector2i,z_base:float,custom:bool,condition:int)->Dictionary:
	if not custom or condition!=0x4001 or not template.has("native_mesh"):return {}
	var refs:Array=template.native_mesh
	var animated:bool=validated.resolved.any(func(row):return row.mesh_face.get("op",-1)==16)
	if (template.get("solid",false) or int(template.facing)!=0) and not animated:return {}
	var groups:Dictionary={}
	var start:=0
	while start<refs.size():
		var stop:=start+1
		var ref:Dictionary=refs[start]
		if int(ref.type)!=0:start=stop;continue
		var offset:int=ref.record
		while stop<refs.size() and int(refs[stop].type)==0 and int(refs[stop].record)==offset:stop+=1
		var first:Dictionary=validated.resolved[start]
		var original:PackedByteArray=first.source.bundle
		var op:int=original[offset+3]
		var length:int=original[offset+2]*4
		var expected:Array=[]
		if original.decode_u16(offset)==condition and op==0 and (length-4)%20==0:
			for at in range(offset+4,offset+length,20):expected.append(at)
		elif original.decode_u16(offset)==condition and op==16:
			var record:Dictionary={"op":16,"offset":offset,"end":offset+length}
			for run in Records.animation_runs(first.source,record):expected.append(int(run.offset))
		if expected.size()<2 or expected.size()!=stop-start or (not animated and (start!=0 or stop!=refs.size())):start=stop;continue
		var cell:=Vector2i(-1,-1)
		var valid:=true
		for i in range(start,stop):
			var row:Dictionary=validated.resolved[i]
			if int(refs[i].quad)!=int(expected[i-start]) or int(row.mesh_face.op)!=op or int(row.mesh_face.tag)!=condition or row.source.source_sha256!=first.source.source_sha256:valid=false;break
			if op==16 and row.fragment.get("animation",{}).is_empty():valid=false;break
			var placed:=NativeMesh.place_face(row.mesh_face,validated.mesh_layout,anchor,int(template.facing),z_base)
			if placed.is_empty():valid=false;break
			if i==start:cell=placed.cell
			elif placed.cell!=cell:valid=false;break
		if valid:
			var group:Dictionary={"cell":cell,"count":stop-start,"start":start,"stop":stop,"length":length,"op":op,"source_offset":first.piece.offset}
			for i in range(start,stop):groups[i]=group
		start=stop
	return groups

static func compile_many(source:Dictionary,terrain:PackedByteArray,placements:Array,media:String,blank:bool=false,original_source:Dictionary={},effects:Array=[])->Dictionary:
	if placements.is_empty() and effects.is_empty():return {"ok":true,"bundle":terrain,"geometry":[],"borrowed":[]}
	if source.area not in [0,9,23]:return Codec.fail("Native placement requires a qualified ONLINE replacement slot.")
	if not blank and terrain.size()!=source.bundle.size():return Codec.fail("Expected unexpanded native terrain bundle.")
	var custom:=blank and int(source.get("target_area",source.area))==200
	var artistic:bool=custom and source.get("artistic_override",false)
	var scene_budget:=1024 if custom else MAX_PIECES
	var material_budget:=1663 if custom else MAX_PIECES
	var additions:Dictionary={}
	var geometry:Array=[]
	var grouped_extra_faces:=0
	var borrowed:Array=[]
	var solid_cells:Dictionary={}
	var lift_cells:Dictionary={}
	var validated_templates:Dictionary={}
	var validation_context:Dictionary={}
	var reusable_static_materials:Dictionary={}
	var construction_groups:Array=[]
	var construction_relative:Dictionary={}
	for placement in placements:
		if not placement is Dictionary or placement.size()!=3+int(placement.has("condition")) or not placement.has_all(["x","y","template"]) or not placement.template is Dictionary:
			return Codec.fail("Invalid composite placement record.")
		if not Codec.integer(placement.x,1,source.width-2) or not Codec.integer(placement.y,1,source.height-2):
			return Codec.fail("Composite anchor outside interior cells.")
		var anchor:=Vector2i(placement.x,placement.y)
		var template:Dictionary=placement.template
		var condition:Variant=placement.get("condition",0x4001)
		var authored:=template.has("authored_mesh")
		if authored and not custom:return Codec.fail("New construction geometry requires an ONLINE custom AREA200 draft.")
		var construction_group:=-1
		if authored:
			construction_group=construction_groups.size()
			construction_groups.append({"anchor":anchor,"records":[],"uv_rects":[],"alpha_modes":[],"outward_cull":[]})
			if template.has("authored_lift"):construction_groups[construction_group].native_rows=true
		var source_context:bool=custom and Records.valid_source_context_condition(condition) and template.has("native_mesh") and not template.get("solid",false) and int(template.facing)==0 and template.native_mesh.all(func(ref):return int(ref.type)==0)
		var source_mode_billboard:bool=custom and Records.valid_source_mode_billboard_condition(condition) and template.has("native_billboard") and template.get("billboard",false) and not template.get("solid",false) and int(template.facing)==0
		if not Codec.valid_composite_condition(condition) and not source_context and not source_mode_billboard:return Codec.fail("Condition requires an original source scene/event reference or supported authored scene flag.")
		if int(condition)!=0x4001 and (template.get("solid",false) or template.get("vegetation",false) or template.has("native_side")):return Codec.fail("Conditional visibility is limited to non-solid quad, animated quad and billboard placements.")
		var doc:=preload("res://composite_document.gd")
		var key:=JSON.stringify(template,"",true,true)
		if not validated_templates.has(key):validated_templates[key]=doc.validate(template,media,validation_context)
		var validated:Dictionary=validated_templates[key]
		if not validated.ok:return validated
		if source_context and not validated.resolved.all(func(row):return row.has("mesh_face") and int(row.mesh_face.op)==0 and int(row.mesh_face.tag)==int(condition)):return Codec.fail("Context condition differs from the verified original static source face.")
		if source.area not in [0,9,23]:return Codec.fail("Native candidate requires a qualified ONLINE replacement slot.")
		if template.pieces.is_empty() or template.pieces.size()>MAX_PIECES:return Codec.fail("Expected 1 to 128 placed pieces.")
		if not blank and terrain.size()!=source.bundle.size():return Codec.fail("Expected unexpanded native terrain bundle.")
		if anchor.x<=0 or anchor.y<=0 or anchor.x>=source.width-1 or anchor.y>=source.height-1:return Codec.fail("Anchor must be an interior cell.")
		var axis:Vector2i=DIRECTIONS[int(template.facing)]
		var w:int=source.width
		var h:int=source.height
		var z_base:float=(Records.corner(terrain,w,h,anchor.x,anchor.y,1)+Records.corner(terrain,w,h,anchor.x,anchor.y,2))*0.5+float(template.elevation)
		if authored:
			var foundation:=z_base-float(template.elevation)
			for p in authored_cells(template):
				var cell:=anchor+NativeMesh.rotate_xy(p,int(template.facing))
				if cell.x<1 or cell.y<1 or cell.x>=w-1 or cell.y>=h-1 or not terrain.decode_u16(source.grid+2*(cell.y*w+cell.x)):return Codec.fail("Construction footprint needs painted interior ground.")
				for corner in 4:
					var height:=float(Records.corner(terrain,w,h,cell.x,cell.y,corner))
					if template.has("authored_surface"):
						var xy:Vector2i=p+[Vector2i.ZERO,Vector2i.RIGHT,Vector2i.DOWN,Vector2i.ONE][corner]
						var rise:float=validated.resolved[0].mesh_face.vertices[0].z
						var water_height:=z_base+rise*(1.0-float(xy.x)/float(template.collision_width))
						if terrain[source.code+cell.y*w+cell.x]!=16 or height>water_height:return Codec.fail("Water plane needs blocked terrain at or below the local plane height.")
					elif height!=foundation and not artistic:return Codec.fail("Level the construction footprint before placing the building.")
		if template.has("authored_lift"):
			if not custom or int(condition)!=0x4001:return Codec.fail("Secondary deck heights require an unconditional custom construction.")
			var lift:int=template.authored_lift.height
			for p:Vector2i in authored_cells(template):
				var cell:=anchor+NativeMesh.rotate_xy(p,int(template.facing))
				var idx:int=cell.y*w+cell.x
				if cell.x<1 or cell.y<1 or cell.x>=w-1 or cell.y>=h-1 or terrain.decode_u16(source.grid+2*idx)==0:return Codec.fail("Secondary deck requires interior rendered ground.")
				for corner in 4:
					if Records.corner(terrain,w,h,cell.x,cell.y,corner)+lift>127:return Codec.fail("Added deck height exceeds signed native height storage.")
				if lift_cells.has(cell) and int(lift_cells[cell])!=lift:return Codec.fail("Native storage supports only one secondary height per cell.")
				lift_cells[cell]=lift
		var source_conditional_void:bool=custom and Codec.valid_composite_condition(condition) and int(condition)!=0x4001 and template.has("native_mesh") and not template.get("solid",false) and int(template.facing)==0 and template.native_mesh.all(func(ref):return int(ref.type)==0) and validated.mesh_layout.anchor==anchor and validated.resolved.all(func(row):return row.has("mesh_face") and int(row.mesh_face.op)==0 and int(row.mesh_face.tag)==int(condition) and row.source.width==w and row.source.height==h)
		var source_void:bool=custom and template.has("native_mesh") and not template.get("solid",false) and int(template.facing)==0 and (int(condition)==0x4001 or source_context or source_conditional_void) and template.native_mesh.all(func(ref):return int(ref.type)==0)
		# Void storage has no authored ground surface. Preserve the exact
		# original reference elevation and transfer only the vertical
		# displacement of the nearest paired rendered support, when present.
		if source_void:
			z_base=source_void_anchor_base(terrain,source,validated,anchor,float(template.elevation),z_base)
		var source_full_boundary:bool=source_void and int(condition)==0x4001 and validated.mesh_layout.anchor==anchor and validated.resolved.all(func(row):return row.source.width==w and row.source.height==h and int(row.mesh_face.op)==0 and int(row.mesh_face.tag)==0x4001)
		var complete_mesh_footprint:=true
		if template.has("native_mesh"):
			var original:Dictionary=validated.resolved[0].source
			for u in int(validated.mesh_layout.size.x):
				for v in int(validated.mesh_layout.size.y):
					var occupied:=anchor+NativeMesh.rotate_xy(Vector2i(u,v),int(template.facing))
					if occupied.x<=0 or occupied.y<=0 or occupied.x>=w-1 or occupied.y>=h-1:
						if not source_full_boundary or occupied.x<0 or occupied.y<0 or occupied.x>=w or occupied.y>=h or terrain.decode_u16(source.grid+2*(occupied.y*w+occupied.x))!=0:return Codec.fail("Native mesh footprint extends outside the interior map.")
						complete_mesh_footprint=false
						continue
					if terrain.decode_u16(source.grid+2*(occupied.y*w+occupied.x))==0:
						complete_mesh_footprint=false
						var src_pos:Vector2i=validated.mesh_layout.anchor+Vector2i(u,v)
						if not source_void or not original_void(original,src_pos):return Codec.fail("Native mesh footprint extends outside rendered interior ground.")
		var groups:=native_packet_groups(template,validated,anchor,z_base,custom,int(condition))
		var group_bytes:=PackedByteArray()
		for row_index in validated.resolved.size():
			var row:Dictionary=validated.resolved[row_index]
			var grouped:Dictionary=groups.get(row_index,{})
			var piece:Dictionary=row.piece
			var word:=int(row.fragment.word)
			if template.has("native_side"):
				var original:Dictionary=row.source
				var record_cell:Vector2i=anchor+row.fragment.cell-row.fragment.anchor
				var ring:bool=row.fragment.cell.x==original.width-1 or row.fragment.cell.y==original.height-1
				if ring:
					if not custom or not source_outer_record_matches(original,row.fragment,source,terrain,anchor,record_cell,false):return Codec.fail("Outer-ring side requires exact original source geometry.")
				elif row.fragment.get("hidden_void",false):
					if not custom or not source_hidden_side_matches(original,row.fragment,source,terrain,anchor):return Codec.fail("Hidden void side needs the exact original storage and relief.")
				elif not terrain.decode_u16(source.grid+2*(anchor.y*w+anchor.x)):
					if not custom or not source_void_side_matches(original,row.fragment,source,terrain,anchor):return Codec.fail("Void native side requires exact original supported edge geometry.")
				var packet:PackedByteArray=original.bundle.slice(int(piece.offset),int(piece.offset)+4)
				var words:Array=row.fragment.words
				if packet.size()!=4 or packet[2]!=1 or packet[3]<63 or packet[3]>74:return Codec.fail("Invalid native side record.")
				var foreign:=int(piece.area)!=int(source.area) or (blank and int(source.get("target_area",source.area))!=int(piece.area))
				if foreign:
					packet[2]=1+words.size()
					packet.resize(4*packet[2])
					for i in words.size():
						var side_word:=int(words[i])
						if not Borrow.validate_cached(original,side_word,validation_context.residency):return Codec.fail("Donor side texture is not resident.")
						var id:=Borrow.id_for(int(source.get("target_area",source.area)),borrowed.size())
						if id<1 or id>Borrow.ID_MASK or borrowed.size()>=material_budget:return Codec.fail("Borrowed side material budget exceeded.")
						borrowed.append({"id":id,"area":int(piece.area),"offset":int(piece.offset),"category":8+i,"word":side_word,"source_sha256":str(piece.source_sha256)})
						packet.encode_u32(4+4*i,Borrow.marker(id,side_word))
				if not additions.has(record_cell):additions[record_cell]=PackedByteArray()
				var combined:PackedByteArray=additions[record_cell];combined.append_array(packet);additions[record_cell]=combined
				geometry.append({"cell":record_cell,"source_offset":piece.offset,"record":packet})
				continue
			if template.get("vegetation",false):
				# Area_DrawCellSpritePairs anchors one cell west of its
				# record header and samples the anchor ground natively.
				var original:Dictionary=row.source
				var reference:=template.has("native_vegetation")
				var ring:bool=reference and (row.fragment.cell.x==original.width-1 or row.fragment.cell.y==original.height-1)
				var record_cell:Vector2i=anchor+row.fragment.cell-row.fragment.anchor if ring else anchor+Vector2i.RIGHT
				if ring:
					if not custom or not source_outer_record_matches(original,row.fragment,source,terrain,anchor,record_cell,true):return Codec.fail("Outer-ring plant requires exact original source geometry.")
				elif record_cell.x>=w-1:return Codec.fail("Vegetation record outside interior map.")
				var foreign:=int(piece.area)!=int(source.area) or (reference and blank and int(source.get("target_area",source.area))!=int(piece.area))
				if foreign and not reference:return Codec.fail("Choose a source vegetation object to borrow another AREA's native plant.")
				var anchor_tile:=terrain.decode_u16(source.grid+2*(anchor.y*w+anchor.x))
				var storage_tile:=terrain.decode_u16(source.grid+2*(record_cell.y*w+record_cell.x))
				if not ring and (not anchor_tile or not storage_tile):
					if not blank or not reference or not foreign:return Codec.fail("Vegetation needs two adjacent painted floor cells.")
					var a:Vector2i=row.fragment.anchor;var c:Vector2i=row.fragment.cell
					if not anchor_tile:
						if original.bundle.decode_u16(original.grid+2*(a.y*original.width+a.x)):return Codec.fail("Void plant anchor needs an original void anchor.")
						var adjacent:=false
						for d in [Vector2i.LEFT,Vector2i.RIGHT,Vector2i.UP,Vector2i.DOWN]:
							var q:Vector2i=anchor+d
							adjacent=adjacent or terrain.decode_u16(source.grid+2*(q.y*w+q.x))!=0
						if not adjacent:return Codec.fail("Void plant anchor must adjoin rendered terrain.")
					if not storage_tile and original.bundle.decode_u16(original.grid+2*(c.y*original.width+c.x)):return Codec.fail("Void plant storage needs an original void record.")
				if reference and template.get("solid",false):
					if not custom or ring or not anchor_tile or not storage_tile:return Codec.fail("Source-proven solid vegetation needs two rendered interior custom floor cells.")
					for p:Vector2i in [anchor,record_cell]:
						var i:int=p.y*w+p.x
						if not artistic and terrain[source.code+i]!=0:return Codec.fail("Solid native plant needs two initially open floor cells.")
						var z:int=terrain.decode_s8(48+4*i)
						for corner in 4:
							if not artistic and (terrain.decode_s8(48+4*i+corner)!=z or z!=terrain.decode_s8(48+4*(anchor.y*w+anchor.x))):return Codec.fail("Solid native plant needs a level root and storage pair.")
				var native_record:PackedByteArray=original.bundle.slice(int(piece.offset),int(piece.offset)+4)
				if native_record.size()!=4 or native_record[2]!=1 or not Records.pair_type(native_record[3]) or (native_record[3]&15) not in range(1,10):return Codec.fail("Unsupported native vegetation record.")
				if foreign:
					var plant_word:=int(row.fragment.preview_word)
					if not Borrow.validate_cached(original,plant_word,validation_context.residency):return Codec.fail("Donor vegetation texture or palette is not resident.")
					var id:=Borrow.id_for(int(source.get("target_area",source.area)),borrowed.size())
					if id<1 or id>Borrow.ID_MASK or borrowed.size()>=material_budget:return Codec.fail("Borrowed plant budget exceeded.")
					borrowed.append({"id":id,"area":int(piece.area),"offset":int(piece.offset),"category":6,"word":plant_word,"source_sha256":str(piece.source_sha256)})
					native_record[2]=2
					native_record.resize(8);native_record.encode_u32(4,Borrow.marker(id,plant_word))
				if not additions.has(record_cell):additions[record_cell]=PackedByteArray()
				var packet:PackedByteArray=additions[record_cell]
				packet.append_array(native_record);additions[record_cell]=packet
				geometry.append({"cell":record_cell,"source_offset":piece.offset,"record":native_record})
				continue
			var animation:Dictionary=row.fragment.get("animation",{})
			if int(piece.category)==7:
				if animation.is_empty():return Codec.fail("Missing original animation sequence.")
			elif int(piece.area)!=int(source.area):
				if not Borrow.validate_cached(row.source,word,validation_context.residency):return Codec.fail("Donor fragment texture page or palette is not fully resident in its source AREA.")
				var reusable:=false
				if source_void and complete_mesh_footprint and int(piece.category)==3 and row.has("mesh_face") and int(row.mesh_face.get("tag",-1))==0x4001 and int(row.mesh_face.get("op",-1))==0:
					var placed:=NativeMesh.place_face(row.mesh_face,validated.mesh_layout,anchor,int(template.facing),z_base)
					if not placed.is_empty():
						var pc:Vector2i=placed.cell
						# The whole template bounds omit cells merely touching its outer edge,
						# but a collinear face ON that edge has a physical cell of its own.
						# Reuse requires the identical per-face native footprint predicate used
						# by runtime.cpp, including that degenerate boundary case.
						reusable=pc.x>0 and pc.y>0 and pc.x<w-1 and pc.y<h-1 and terrain.decode_u16(source.grid+2*(pc.y*w+pc.x))!=0 and rendered_face_footprint(terrain,int(source.grid),w,h,placed.world) and placed.vertices.all(func(v):return v.z>= -128*16 and v.z<=127*16)
				var reuse_key:=str(int(piece.area))+":"+str(word)
				var id:int=reusable_static_materials.get(reuse_key,-1) if reusable else -1
				var first:=id<1
				if first:
					id=Borrow.id_for(int(source.get("target_area",source.area)),borrowed.size())
					if id<1 or id>Borrow.ID_MASK or borrowed.size()>=material_budget:return Codec.fail("Borrowed resource budget exceeded.")
					if reusable:reusable_static_materials[reuse_key]=id
				# Exact static source geometry identifies its own actual descriptor when void provenance is needed.
				var ref_offset:=int(piece.offset)
				if (source_void or source_context) and int(piece.category)==3 and row.has("mesh_face") and int(row.mesh_face.get("word_offset",-1))>=0:ref_offset=int(row.mesh_face.word_offset)
				if first:borrowed.append({"id":id,"area":int(piece.area),"offset":ref_offset,"category":int(piece.category),"word":word,"source_sha256":str(piece.source_sha256)})
				word=Borrow.marker(id,word)
			elif Borrow.is_marker(word):return Codec.fail("Source descriptor conflicts with hosted material marker.")
			var cell:Vector2i=anchor+axis*(int(piece.x)-int(template.anchor_x))
			var placed_mesh:Dictionary={}
			var anchored_billboard:=template.has("native_billboard")
			var sprite_ground:float=z_base
			if anchored_billboard:
				var f:Dictionary=row.fragment
				var origin:Vector2i=f.anchor
				var source_cell:Vector2i=f.cell
				var original:Dictionary=row.source
				cell=anchor+source_cell-origin
				if not terrain.decode_u16(source.grid+2*(anchor.y*w+anchor.x)):return Codec.fail("Native billboard needs a rendered physical anchor.")
				var source_height:float=(Records.corner(original.bundle,original.width,original.height,origin.x,origin.y,1)+Records.corner(original.bundle,original.width,original.height,origin.x,origin.y,2))*0.5
				sprite_ground=float(f.position.z)+z_base-source_height
				if source_mode_billboard and int(f.condition)!=int(condition):return Codec.fail("Mode billboard condition differs from original source record.")
				if int(f.condition)!=0x4001:
					if not custom or int(f.condition)!=int(condition) or anchor!=origin or cell!=source_cell or original.width!=w or original.height!=h or sprite_ground!=float(f.position.z):
						return Codec.fail("Original conditional billboard requires exact source cell, condition and elevation.")
			if authored or template.has("native_mesh"):
				placed_mesh=NativeMesh.place_face(row.mesh_face,validated.mesh_layout,anchor,int(template.facing),z_base)
				if placed_mesh.is_empty():return Codec.fail("Mesh face cannot be represented in native cell coordinates.")
				cell=placed_mesh.cell
				if authored and not rendered_face_footprint(terrain,int(source.grid),w,h,placed_mesh.world):
					# A vertical fascia exactly on a cell boundary can be
					# supported by the rendered inner cell. Keep its world
					# vertices; use that adjacent native packet if necessary.
					var support:=authored_boundary_support(terrain,int(source.grid),w,h,placed_mesh.world)
					if support.x<0:return Codec.fail("Construction geometry must remain over rendered interior ground.")
					if cell.x<1 or cell.y<1 or cell.x>=w-1 or cell.y>=h-1 or terrain.decode_u16(source.grid+2*(cell.y*w+cell.x))==0:
						var local:Array[Vector3i]=[]
						for v:Vector3i in placed_mesh.world:
							var point:=Vector3i(v.x-support.x*64-32,v.y-support.y*64-32,v.z)
							if point.x< -128 or point.x>127 or point.y< -128 or point.y>127:return Codec.fail("Boundary fascia exceeds native packet coordinate range.")
							local.append(point)
						cell=support;placed_mesh.cell=support;placed_mesh.vertices=local
				var needs_conditional_void:bool=source_conditional_void and (not complete_mesh_footprint or not rendered_face_footprint(terrain,int(source.grid),w,h,placed_mesh.world) or (cell.x>0 and cell.y>0 and cell.x<w-1 and cell.y<h-1 and not terrain.decode_u16(source.grid+2*(cell.y*w+cell.x))))
				if (source_context or needs_conditional_void) and (not exact_extended_source_height(row,template,placed_mesh,custom,int(condition)) or not source_context_footprint_matches(row,source,terrain,placed_mesh,cell)):return Codec.fail("Source context face requires exact original record position, geometry and footprint.")
			var source_full_face:=false
			if source_full_boundary and not placed_mesh.is_empty() and crosses_inner_boundary(placed_mesh.world,w,h):
				source_full_face=exact_extended_source_height(row,template,placed_mesh,custom,int(condition)) and source_full_boundary_matches(row,source,terrain,placed_mesh,cell)
				if not source_full_face:return Codec.fail("Outer-ring scene face requires exact original full-map geometry.")
			var source_boundary_face:=false
			if source_void and not placed_mesh.is_empty() and int(condition)==0x4001 and exact_degenerate_boundary(placed_mesh.world,w,h):
				source_boundary_face=exact_extended_source_height(row,template,placed_mesh,custom,int(condition)) and (source_context_footprint_matches(row,source,terrain,placed_mesh,cell) if cell.x>0 and cell.y>0 and cell.x<w-1 and cell.y<h-1 else source_border_storage_matches(row,source,terrain,placed_mesh,cell))
				if not source_boundary_face:return Codec.fail("Degenerate boundary face requires its exact original scene witness.")
			var outer_source_record:=false
			if cell.x<=0 or cell.y<=0 or cell.x>=w-1 or cell.y>=h-1:
				if not source_full_face and (not source_void or placed_mesh.is_empty() or not source_border_storage_matches(row,source,terrain,placed_mesh,cell)):return Codec.fail("Composite extends outside the interior map.")
				outer_source_record=true
			if terrain.decode_u16(source.grid+2*(cell.y*w+cell.x))==0 and anchored_billboard:
				var f:Dictionary=row.fragment;var original:Dictionary=row.source;var origin:Vector2i=f.cell
				if not blank or (int(condition)!=0x4001 and not (custom and int(f.condition)==int(condition))) or original.bundle.decode_u16(original.grid+2*(origin.y*original.width+origin.x))!=0:return Codec.fail("A void billboard storage cell requires an exact original void record.")
			elif authored and terrain.decode_u16(source.grid+2*(cell.y*w+cell.x))==0:return Codec.fail("Construction requires painted ground below each face.")
			elif terrain.decode_u16(source.grid+2*(cell.y*w+cell.x))==0 and not outer_source_record and not source_context and not source_conditional_void and not source_boundary_face and not source_full_face:
				# Preserve source scene record placement when the actual visible
				# footprint extends from an empty storage cell onto rendered ground.
				if not blank or placed_mesh.is_empty() or template.get("solid",false) or int(condition)!=0x4001 or int(piece.category)!=3 or int(piece.area)==int(source.area):
					return Codec.fail("Composite extends across an empty floor.")
				var f:Dictionary=row.mesh_face
				var original:Dictionary=row.source
				var origin:Vector2i=f.cell
				if f.get("op",-1)!=0 or f.tag!=0x4001 or original.bundle.decode_u16(original.grid+2*(origin.y*original.width+origin.x))!=0:
					return Codec.fail("Only verified static native scenes may use an empty record cell.")
				var lo:=Vector2i(2147483647,2147483647);var hi:=Vector2i(-2147483647,-2147483647)
				for v:Vector3i in placed_mesh.world:
					lo=lo.min(Vector2i(v.x,v.y));hi=hi.max(Vector2i(v.x,v.y))
				var first:=Vector2i(floori(float(lo.x)/64),floori(float(lo.y)/64))
				var last:=Vector2i(maxi(first.x,ceili(float(hi.x)/64)-1),maxi(first.y,ceili(float(hi.y)/64)-1))
				for y in range(first.y,last.y+1):
					for x in range(first.x,last.x+1):
						if x<=0 or y<=0 or x>=w-1 or y>=h-1:return Codec.fail("Native scene footprint extends outside interior map.")
						if terrain.decode_u16(source.grid+2*(y*w+x))==0:
							var src_pos:=Vector2i(x,y)-anchor+Vector2i(validated.mesh_layout.anchor)
							if not source_void or not original_void(original,src_pos):return Codec.fail("Native scene geometry requires rendered or source-verified void footprint.")
			if template.get("billboard",false):
				# Native Area_SceneDrawSprite (type 39), static one-frame record.
				# Copy only the source-verified frame box at materialization,
				# never serialize its pixels or native record in the mod.
				var box:int=row.source.bundle.decode_u32(int(piece.offset)-4)
				if signed_byte(box>>8)<=0 or signed_byte(box>>24)<=0:return Codec.fail("Billboard source frame has invalid dimensions.")
				var sprite:=PackedByteArray()
				sprite.resize(20)
				sprite.encode_u16(0,int(condition))
				sprite[2]=5;sprite[3]=39
				if sprite_ground < -128.0 or sprite_ground > 127.0:return Codec.fail("Billboard elevation exceeds the native height range.")
				sprite.encode_s16(4,roundi(-16.0*sprite_ground))
				if anchored_billboard:
					sprite[6]=row.source.bundle[int(template.native_billboard)+6]
					sprite[7]=row.source.bundle[int(template.native_billboard)+7]
				sprite[8]=1;sprite[9]=1;sprite[10]=1
				sprite.encode_u32(12,box);sprite.encode_u32(16,word)
				if not additions.has(cell):additions[cell]=PackedByteArray()
				var payload:PackedByteArray=additions[cell]
				payload.append_array(sprite);additions[cell]=payload
				geometry.append({"cell":cell,"source_offset":piece.offset,"record":sprite})
				continue
			var bottom:float=z_base+(int(template.anchor_y)-int(piece.y))*8.0
			var top:float=bottom+8.0
			if placed_mesh.is_empty() and (bottom< -128 or top>127):return Codec.fail("Composite elevation exceeds qualified native corner range.")
			# FT4 vertices: top-left, top-right, bottom-left, bottom-right.
			# One fragment is a 128 x 128 native-world-unit vertical panel.
			var bytes:=PackedByteArray()
			bytes.resize(24)
			bytes.encode_u16(0,int(condition))
			bytes[2]=6
			bytes[3]=0
			for i in 4:
				var offset:=4+i*4
				var dir:Vector2i=axis*(-32 if i%2==0 else 32)
				if not placed_mesh.is_empty():
					var vertex:Vector3i=placed_mesh.vertices[i]
					if vertex.z< -128*16 or vertex.z>127*16:
						if authored or not exact_extended_source_height(row,template,placed_mesh,custom,int(condition)):return Codec.fail("Source mesh elevation exceeds qualified native world range.")
					bytes.encode_s16(offset,-vertex.z)
					bytes.encode_s8(offset+2,vertex.y)
					bytes.encode_s8(offset+3,vertex.x)
				else:
					bytes.encode_s16(offset,roundi(-16.0*(top if i<2 else bottom)))
					bytes.encode_s8(offset+2,dir.y)
					bytes.encode_s8(offset+3,dir.x)
			bytes.encode_u32(20,word)
			if not animation.is_empty():
				# Native op16 is an authored quad followed by the source timing
				# header and every frame descriptor. Borrow each frame independently.
				bytes.resize(20)
				var data:PackedByteArray=row.source.bundle
				var frame_header:=data.slice(int(animation.offset)+16,int(animation.start))
				bytes.append_array(frame_header)
				for i in animation.words.size():
					var frame_word:int=animation.words[i]
					if Borrow.is_marker(frame_word):return Codec.fail("Animation descriptor conflicts with hosted marker.")
					if int(piece.area)!=int(source.area):
						if not Borrow.validate_cached(row.source,frame_word,validation_context.residency):return Codec.fail("Original animation frame does not have a resident page and palette.")
						var id:=Borrow.id_for(int(source.get("target_area",source.area)),borrowed.size())
						if id<1 or id>Borrow.ID_MASK or borrowed.size()>=material_budget:return Codec.fail("Borrowed animation frame budget exceeded.")
						borrowed.append({"id":id,"area":int(piece.area),"offset":int(animation.start)+4*i,"category":7,"word":frame_word,"source_sha256":str(piece.source_sha256)})
						frame_word=Borrow.marker(id,frame_word)
					var at:=bytes.size()
					bytes.resize(at+4)
					bytes.encode_u32(at,frame_word)
				bytes[2]=bytes.size()/4
				bytes[3]=16
			if not additions.has(cell):additions[cell]=PackedByteArray()
			var payload:PackedByteArray=additions[cell]
			if authored:
				if not construction_relative.has(cell):construction_relative[cell]=[]
				construction_relative[cell].append({"group":construction_group,"relative":payload.size(),"uv_rect":row.get("uv_rect",[0,0,256,256]),"alpha_mode":row.get("alpha_mode",0),"outward_cull":row.get("outward_cull",false)})
			if not grouped.is_empty():
				if cell!=grouped.cell or int(bytes[3])!=int(grouped.op):return Codec.fail("Translated original packet layout changed.")
				if row_index==int(grouped.start):group_bytes=bytes.duplicate()
				else:group_bytes.append_array(bytes.slice(4))
				if row_index+1==int(grouped.stop):
					if group_bytes.size()!=int(grouped.length):return Codec.fail("Translated original packet length changed.")
					group_bytes[2]=int(group_bytes.size()/4)
					payload.append_array(group_bytes);additions[cell]=payload
					geometry.append({"cell":cell,"source_offset":grouped.source_offset,"record":group_bytes.duplicate()})
					grouped_extra_faces+=int(grouped.count)-1
					group_bytes.clear()
			else:
				payload.append_array(bytes)
				additions[cell]=payload
				geometry.append({"cell":cell,"source_offset":piece.offset,"record":bytes})
		if template.get("solid",false):
			var footprint:Array[Vector2i]=[]
			if template.has("native_mesh"):
				for p:Vector2i in validated.mesh_layout.blocked:footprint.append(p)
				# A user may explicitly mark a decorative mesh solid; when
				# no source collision exists, use its bounded visible footprint.
				if footprint.is_empty():
					for u in int(validated.mesh_layout.size.x):
						for v in int(validated.mesh_layout.size.y):footprint.append(Vector2i(u,v))
			elif authored:footprint=authored_cells(template)
			else:
				for u in int(template.collision_width):
					for v in int(template.collision_height):footprint.append(Vector2i(u,v))
			for p:Vector2i in footprint:
				var cell:=anchor+NativeMesh.rotate_xy(p,int(template.facing))
				if cell.x<=0 or cell.y<=0 or cell.x>=w-1 or cell.y>=h-1:
					return Codec.fail("Solid footprint extends outside interior cells.")
				var index:int=cell.y*w+cell.x
				if (not artistic and (terrain if blank else source.bundle)[source.code+index]!=0) or (terrain if blank else source.bundle).decode_u16(source.grid+2*index)==0:
					return Codec.fail("Solid footprint requires original open rendered floors.")
				solid_cells[cell]=true
	var effect_cells:Dictionary={}
	var effect_donors:Dictionary={}
	if not effects.is_empty() and not custom:return Codec.fail("Source effects require custom AREA200.")
	var effect_target:=source.duplicate();effect_target.bundle=terrain
	var editor_only_rotation:=false
	for ref in effects:
		var donor_id:=int(ref.area)
		if not effect_donors.has(donor_id):
			var donor:=Codec.read_original(media,donor_id)
			if not donor.ok:return donor
			var records:=Records.scan(donor)
			if not records.ok:return Codec.fail("Original effect source records invalid.")
			var offsets:Dictionary={}
			for row in records.records:offsets[int(row.offset)]=row
			effect_donors[donor_id]={"source":donor,"offsets":offsets}
		var entry:Dictionary=effect_donors[donor_id]
		if entry.source.source_sha256!=ref.source_sha256 or not entry.offsets.has(int(ref.offset)):return Codec.fail("Original effect reference differs from source media.")
		var cell:=Vector2i(ref.x,ref.y)
		var group:=SourceEffects.validate_static_group(entry.source,entry.offsets,ref,effects,effect_target)
		if not group.ok:return group
		var built:=SourceEffects.materialize(entry.source,entry.offsets[int(ref.offset)],effect_target,cell,int(ref.get("lift",0)),int(ref.get("turn",0)))
		if not built.ok:return built
		if built.kind=="plume":
			var material:=Borrow.id_for(int(source.get("target_area",source.area)),borrowed.size())
			if material<1 or borrowed.size()>=material_budget:return Codec.fail("Source plume material budget exceeded.")
			borrowed.append({"id":material,"area":donor_id,"offset":int(ref.offset),"category":10,"word":int(built.word),"source_sha256":str(ref.source_sha256)})
			built.record.encode_u32(4,Borrow.marker(material,int(built.word)))
		if built.kind=="rotation":
			editor_only_rotation=true
			grouped_extra_faces+=built.materials.size()-1
			for part in built.materials:
				var material:=Borrow.id_for(int(source.get("target_area",source.area)),borrowed.size())
				if material<1 or borrowed.size()>=material_budget:return Codec.fail("Native rotating fixture material budget exceeded.")
				var material_ref:Dictionary={"id":material,"area":donor_id,"offset":int(part.offset),"category":12,"word":int(part.word),"source_sha256":str(ref.source_sha256)}
				if int(built.turn)!=0:material_ref.model_turn=int(built.turn)
				borrowed.append(material_ref)
				built.record.encode_u32(int(part.relative),Borrow.marker(material,int(part.word)))
		var payload:PackedByteArray=additions.get(cell,PackedByteArray())
		var at:=payload.size()
		if not effect_cells.has(cell):effect_cells[cell]=[]
		effect_cells[cell].append({"relative":at,"area":donor_id,"source_offset":int(ref.offset)})
		payload.append_array(built.record);additions[cell]=payload
		geometry.append({"cell":cell,"source_offset":int(ref.offset),"record":built.record})
	if geometry.size()+grouped_extra_faces>scene_budget:return Codec.fail("Composite area budget exceeds %d native scene placements."%scene_budget)
	var list_source:=source.duplicate()
	# Includes source-verified visibility deltas in the original record prefix.
	list_source.bundle=terrain
	var source_list:=Records.scan(list_source)
	if not source_list.ok:return Codec.fail("Cannot resolve native part list.")
	if not borrowed.is_empty():
		for fragment:Dictionary in Inventory.build(original_source if not original_source.is_empty() else source):
			if Borrow.is_marker(int(fragment.word)):return Codec.fail("Original descriptor conflicts with hosted material reference namespace.")
	# Relocate the full original list, adding new records at the original cell
	# header (or appending a new header). No original record bytes are changed.
	var original:PackedByteArray=list_source.bundle
	var p:=original.decode_u16(0x24)*4
	var list:=PackedByteArray()
	var seen:Dictionary={}
	var proofs:Array=[]
	while original.decode_u32(p)!=0:
		var n:=original.decode_u16(p+2)*4
		var cell:=Vector2i(original[p+1],original[p])
		if seen.has(cell):return Codec.fail("Duplicate source cell headers require a native dispatch audit.")
		seen[cell]=true
		var payload:=original.slice(p+4,p+n)
		if additions.has(cell):
			for row in construction_relative.get(cell,[]):
				construction_groups[int(row.group)].records.append(list.size()+4+payload.size()+int(row.relative))
				construction_groups[int(row.group)].uv_rects.append(row.uv_rect)
				construction_groups[int(row.group)].alpha_modes.append(row.alpha_mode)
				construction_groups[int(row.group)].outward_cull.append(row.outward_cull)
			for proof in effect_cells.get(cell,[]):proofs.append({"relative":list.size()+4+payload.size()+int(proof.relative),"area":proof.area,"source_offset":proof.source_offset})
			payload.append_array(additions[cell])
			additions.erase(cell)
		_append_cell(list,cell,payload)
		p+=n
	var cells:=additions.keys()
	cells.sort_custom(func(a,b):return a.y<b.y or (a.y==b.y and a.x<b.x))
	for cell:Vector2i in cells:
		for row in construction_relative.get(cell,[]):
			construction_groups[int(row.group)].records.append(list.size()+4+int(row.relative))
			construction_groups[int(row.group)].uv_rects.append(row.uv_rect)
			construction_groups[int(row.group)].alpha_modes.append(row.alpha_mode)
			construction_groups[int(row.group)].outward_cull.append(row.outward_cull)
		for proof in effect_cells.get(cell,[]):proofs.append({"relative":list.size()+4+int(proof.relative),"area":proof.area,"source_offset":proof.source_offset})
		_append_cell(list,cell,additions[cell])
	list.append_array(PackedByteArray([0,0,0,0]))
	var data:=terrain.duplicate()
	for cell:Vector2i in solid_cells:
		data[source.code+cell.y*source.width+cell.x]=0x10
	if not lift_cells.is_empty():
		var table:int=data.decode_u16(0x2a)*4
		if table<48 or table+int(source.width)*int(source.height)>data.size():return Codec.fail("Secondary height table is unavailable.")
		for cell:Vector2i in lift_cells:data.encode_s8(table+cell.y*int(source.width)+cell.x,int(lift_cells[cell]))
	var start:=(data.size()+3)&~3
	data.resize(start)
	if start+list.size()>Codec.MAX_MAP_BYTES:return Codec.fail("Native map arena budget exceeded.")
	data.encode_u16(0x24,start/4)
	data.append_array(list)
	for group in construction_groups:
		for i in group.records.size():group.records[i]+=start
	var updated:=source.duplicate()
	updated.bundle=data
	if proofs.size()!=effects.size():return Codec.fail("Source effect provenance count differs from compiled scene.")
	for proof in proofs:proof["offset"]=start+int(proof.relative);proof.erase("relative")
	var scan:=Records.scan(updated)
	if not scan.ok or scan.records.size()!=source_list.records.size()+geometry.size():return Codec.fail("Rebuilt cell list failed structural validation.")
	return {"ok":true,"bundle":data,"geometry":geometry,"borrowed":borrowed,"solid_cells":solid_cells.keys(),"source_effect_proofs":proofs,"editor_only_rotation":editor_only_rotation,"editor_only_height_layer":not lift_cells.is_empty(),"construction_groups":construction_groups,"original_size":terrain.size(),"modified_size":data.size(),"note":"Source-derived native candidate; placement and collision still require native runtime qualification."}

static func original_void(source:Dictionary,p:Vector2i)->bool:
	return p.x>0 and p.y>0 and p.x<int(source.width)-1 and p.y<int(source.height)-1 and source.bundle.decode_u16(source.grid+2*(p.y*int(source.width)+p.x))==0

static func signed_byte(value:int)->int:
	return ((value&255)^128)-128

static func _append_cell(list:PackedByteArray,cell:Vector2i,payload:PackedByteArray)->void:
	var p:=list.size()
	list.resize(p+4)
	list[p]=cell.y
	list[p+1]=cell.x
	list.encode_u16(p+2,1+payload.size()/4)
	list.append_array(payload)


## Keep material reuse independent from the whole-object bounding rectangle.
## Mirrors source_mesh_footprint_rendered() in the native validator. A
## zero-width face on an exterior cell boundary includes that cell itself.
## A true vertical boundary face does not occupy the empty cell on its
## outer side. Prove that the entire edge has an adjacent rendered support.
static func authored_boundary_support(terrain:PackedByteArray,grid:int,w:int,h:int,points:Array)->Vector2i:
	if points.size()!=4:return Vector2i(-1,-1)
	var lo:=Vector2i(w*64,h*64);var hi:=Vector2i.ZERO
	for v:Vector3i in points:
		lo=lo.min(Vector2i(v.x,v.y));hi=hi.max(Vector2i(v.x,v.y))
	if lo.x<64 or lo.y<64 or hi.x>(w-1)*64 or hi.y>(h-1)*64:return Vector2i(-1,-1)
	var axis:=-1
	if lo.x==hi.x and lo.x%64==0 and hi.y>lo.y:axis=0
	elif lo.y==hi.y and lo.y%64==0 and hi.x>lo.x:axis=1
	if axis<0:return Vector2i(-1,-1)
	var across:=1-axis
	var edge:int=lo[axis]/64
	var first:=floori(float(lo[across])/64);var last:=ceili(float(hi[across])/64)-1
	for side in [edge-1,edge]:
		var valid:=true
		for offset in range(first,last+1):
			var p:=Vector2i(side,offset) if axis==0 else Vector2i(offset,side)
			if p.x<1 or p.y<1 or p.x>=w-1 or p.y>=h-1 or terrain.decode_u16(grid+2*(p.y*w+p.x))==0:valid=false;break
		if valid:return Vector2i(side,first) if axis==0 else Vector2i(first,side)
	return Vector2i(-1,-1)

static func rendered_face_footprint(terrain:PackedByteArray,grid:int,w:int,h:int,points:Array)->bool:
	if points.size()!=4:return false
	var lo:=Vector2i(w*64,h*64);var hi:=Vector2i.ZERO
	for v:Vector3i in points:
		lo=lo.min(Vector2i(v.x,v.y));hi=hi.max(Vector2i(v.x,v.y))
	if lo.x<64 or lo.y<64 or hi.x>(w-1)*64 or hi.y>(h-1)*64:return false
	var first:=Vector2i(floori(float(lo.x)/64),floori(float(lo.y)/64))
	var last:=Vector2i(maxi(first.x,ceili(float(hi.x)/64)-1),maxi(first.y,ceili(float(hi.y)/64)-1))
	for y in range(first.y,last.y+1):
		for x in range(first.x,last.x+1):
			if x<=0 or y<=0 or x>=w-1 or y>=h-1 or not terrain.decode_u16(grid+2*(y*w+x)):return false
	return true

## For an exact source static mesh with both anchors in void, a blank
## height placeholder is not the native support plane. A rigid object
## follows the nearest actual paired rendered cell; with no paired support
## the original elevation is retained (the editor's elevation offset
## remains adjustable). No void tile or new collision is materialized.
static func source_void_anchor_base(terrain:PackedByteArray,dest:Dictionary,validated:Dictionary,anchor:Vector2i,elevation:float,ordinary:float)->float:
	var src:Dictionary=validated.resolved[0].source
	var layout:Dictionary=validated.mesh_layout
	var origin:Vector2i=layout.anchor
	if not original_void(src,origin) or terrain.decode_u16(int(dest.grid)+2*(anchor.y*int(dest.width)+anchor.x))!=0:return ordinary
	var original_ground:=anchor_ground(src.bundle,int(src.width),int(src.height),origin)
	var best:=2147483647
	var delta:=0.0
	for y in int(layout.size.y):
		for x in int(layout.size.x):
			var off:=Vector2i(x,y);var a:=origin+off;var b:=anchor+off
			if a.x<1 or a.y<1 or a.x>=int(src.width)-1 or a.y>=int(src.height)-1 or b.x<1 or b.y<1 or b.x>=int(dest.width)-1 or b.y>=int(dest.height)-1:continue
			if not src.bundle.decode_u16(int(src.grid)+2*(a.y*int(src.width)+a.x)) or not terrain.decode_u16(int(dest.grid)+2*(b.y*int(dest.width)+b.x)):continue
			var distance:=x*x+y*y
			if distance>=best:continue
			best=distance
			delta=anchor_ground(terrain,int(dest.width),int(dest.height),b)-anchor_ground(src.bundle,int(src.width),int(src.height),a)
	return original_ground+elevation+delta

static func anchor_ground(bundle:PackedByteArray,w:int,h:int,cell:Vector2i)->float:
	return (Records.corner(bundle,w,h,cell.x,cell.y,1)+Records.corner(bundle,w,h,cell.x,cell.y,2))*0.5

## High source faces use the signed native ScenePart vertex, not a terrain corner.
## Do not extend arbitrary author-controlled Z: preserve the original ordered
## source height and local coordinates exactly, in non-solid custom scenery.
static func exact_extended_source_height(row:Dictionary,template:Dictionary,placed:Dictionary,custom:bool,condition:int)->bool:
	if not custom or template.get("solid",false) or int(template.facing)!=0 or not row.has("mesh_face"):return false
	var face:Dictionary=row.mesh_face
	if int(face.get("op",-1)) not in [0,16] or int(face.get("tag",-1))!=condition:return false
	if placed.vertices.size()!=4 or face.vertices.size()!=4:return false
	for i in 4:
		var src:Vector3=face.vertices[i]
		var dst:Vector3i=placed.vertices[i]
		if dst!=Vector3i(roundi((src.x-face.cell.x-0.5)*64),roundi((src.y-face.cell.y-0.5)*64),roundi(src.z*16)):return false
	return true
static func source_void_side_matches(original:Dictionary,fragment:Dictionary,source:Dictionary,terrain:PackedByteArray,anchor:Vector2i)->bool:
	var inv:=preload("res://asset_inventory.gd")
	var origin:Vector2i=fragment.cell
	if original.bundle.decode_u16(original.grid+2*(origin.y*original.width+origin.x)):return false
	var op:int=original.bundle[int(fragment.record)+3]
	var draft:=source.duplicate();draft.bundle=terrain
	if not inv.void_side_has_support(original,origin,op) or not inv.void_side_has_support(draft,anchor,op):return false
	var r:={"x":origin.x,"y":origin.y,"offset":int(fragment.record),"end":int(fragment.record)+4,"op":op}
	var expected:=Records.quads(original,r)
	r.x=anchor.x;r.y=anchor.y
	var actual:=Records.quads(draft,r)
	if expected.size()!=actual.size():return false
	for i in expected.size():
		for j in 4:
			if expected[i].vertices[j].z!=actual[i].vertices[j].z:return false
	return not expected.is_empty()

## The native scene index is independent of Area_CellGet's invisible
## floor ring. Only exact original record placement on the same source
## boundary is admitted; the actual face must remain inside the playable
## interior envelope and original/draft footprint occupancy must match.
static func source_border_storage_matches(row:Dictionary,dest:Dictionary,terrain:PackedByteArray,placed:Dictionary,cell:Vector2i)->bool:
	if not row.has("mesh_face"):return false
	var f:Dictionary=row.mesh_face;var src:Dictionary=row.source;var w:int=dest.width;var h:int=dest.height
	if src.width!=w or src.height!=h or f.cell!=cell or int(f.get("op",-1))!=0 or int(f.get("tag",-1))!=0x4001 or cell.x<0 or cell.y<0 or cell.x>=w or cell.y>=h:return false
	if cell.x>0 and cell.y>0 and cell.x<w-1 and cell.y<h-1:return false
	if terrain.decode_u16(dest.grid+2*(cell.y*w+cell.x)):return false
	if f.vertices.size()!=4 or placed.vertices.size()!=4:return false
	var lo:=Vector2i(w*64,h*64);var hi:=Vector2i.ZERO
	for i in 4:
		var v:Vector3=f.vertices[i];var local:=Vector3i(roundi((v.x-cell.x-0.5)*64),roundi((v.y-cell.y-0.5)*64),roundi(v.z*16))
		if local!=placed.vertices[i]:return false
		var p:=Vector2i(roundi(v.x*64),roundi(v.y*64));lo=lo.min(p);hi=hi.max(p)
	if lo.x<64 or lo.y<64 or hi.x>(w-1)*64 or hi.y>(h-1)*64:return false
	var first:=Vector2i(lo.x/64,lo.y/64);var last:=Vector2i(maxi(first.x,(hi.x+63)/64-1),maxi(first.y,(hi.y+63)/64-1))
	if lo.x==hi.x and lo.x==(w-1)*64:first.x=w-2;last.x=w-2
	if lo.y==hi.y and lo.y==(h-1)*64:first.y=h-2;last.y=h-2
	for y in range(first.y,last.y+1):
		for x in range(first.x,last.x+1):
			if x<=0 or y<=0 or x>=w-1 or y>=h-1:return false
			if bool(src.bundle.decode_u16(src.grid+2*(y*w+x)))!=bool(terrain.decode_u16(dest.grid+2*(y*w+x))):return false
	return true
## Original context-conditional scene parts can be stored over empty cells or
## extend across original void. Admit only exact original geometry/position
## in an equivalent source-sized custom map; do not invent walkable ground.
static func source_context_footprint_matches(row:Dictionary,dest:Dictionary,terrain:PackedByteArray,placed:Dictionary,cell:Vector2i)->bool:
	var src:Dictionary=row.source;var w:int=dest.width;var h:int=dest.height
	if src.width!=w or src.height!=h or row.mesh_face.cell!=cell or cell.x<=0 or cell.y<=0 or cell.x>=w-1 or cell.y>=h-1:return false
	if bool(src.bundle.decode_u16(src.grid+2*(cell.y*w+cell.x)))!=bool(terrain.decode_u16(dest.grid+2*(cell.y*w+cell.x))):return false
	var lo:=Vector2i(w*64,h*64);var hi:=Vector2i.ZERO
	for v:Vector3i in placed.world:lo=lo.min(Vector2i(v.x,v.y));hi=hi.max(Vector2i(v.x,v.y))
	if lo.x<64 or lo.y<64 or hi.x>(w-1)*64 or hi.y>(h-1)*64:return false
	var first:=Vector2i(lo.x/64,lo.y/64);var last:=Vector2i(maxi(first.x,(hi.x+63)/64-1),maxi(first.y,(hi.y+63)/64-1))
	if lo.x==hi.x and lo.x==(w-1)*64:first.x=w-2;last.x=w-2
	if lo.y==hi.y and lo.y==(h-1)*64:first.y=h-2;last.y=h-2
	for y in range(first.y,last.y+1):
		for x in range(first.x,last.x+1):
			if x<=0 or y<=0 or x>=w-1 or y>=h-1:return false
			if bool(src.bundle.decode_u16(src.grid+2*(y*w+x)))!=bool(terrain.decode_u16(dest.grid+2*(y*w+x))):return false
	return true

static func exact_degenerate_boundary(points:Array,w:int,h:int)->bool:
	var lo:=Vector2i(w*64,h*64);var hi:=Vector2i.ZERO
	for p:Vector3i in points:lo=lo.min(Vector2i(p.x,p.y));hi=hi.max(Vector2i(p.x,p.y))
	return (lo.x==hi.x and lo.x==(w-1)*64) or (lo.y==hi.y and lo.y==(h-1)*64)

static func crosses_inner_boundary(points:Array,w:int,h:int)->bool:
	for p:Vector3i in points:
		if p.x<64 or p.y<64 or p.x>(w-1)*64 or p.y>(h-1)*64:return true
	return false

## Exact source-only static draw geometry may touch the invisible ring,
## but no map floor/width is invented and no vertex is transferred.
static func source_full_boundary_matches(row:Dictionary,dest:Dictionary,terrain:PackedByteArray,placed:Dictionary,cell:Vector2i)->bool:
	var src:Dictionary=row.source;var w:int=dest.width;var h:int=dest.height
	if src.width!=w or src.height!=h or row.mesh_face.cell!=cell or cell.x<0 or cell.y<0 or cell.x>=w or cell.y>=h:return false
	var lo:=Vector2i(w*64,h*64);var hi:=Vector2i.ZERO
	for p:Vector3i in placed.world:lo=lo.min(Vector2i(p.x,p.y));hi=hi.max(Vector2i(p.x,p.y))
	if lo.x<0 or lo.y<0 or hi.x>w*64 or hi.y>h*64:return false
	var first:=Vector2i(mini(lo.x/64,w-1),mini(lo.y/64,h-1))
	var last:=Vector2i(maxi(first.x,(hi.x+63)/64-1),maxi(first.y,(hi.y+63)/64-1))
	for y in range(first.y,last.y+1):
		for x in range(first.x,last.x+1):
			if x<0 or y<0 or x>=w or y>=h:return false
			var tile:=terrain.decode_u16(dest.grid+2*(y*w+x))
			if x==0 or y==0 or x==w-1 or y==h-1:
				if tile:return false
			elif bool(tile)!=bool(src.bundle.decode_u16(src.grid+2*(y*w+x))):return false
	if cell.x==0 or cell.y==0 or cell.x==w-1 or cell.y==h-1:return terrain.decode_u16(dest.grid+2*(cell.y*w+cell.x))==0
	return bool(src.bundle.decode_u16(src.grid+2*(cell.y*w+cell.x)))==bool(terrain.decode_u16(dest.grid+2*(cell.y*w+cell.x)))
## Source-only outer ring side/plant. Both source and destination retain
## native dimensions and exact storage coordinate; no outer walk terrain.
static func source_outer_record_matches(original:Dictionary,fragment:Dictionary,dest:Dictionary,terrain:PackedByteArray,anchor:Vector2i,cell:Vector2i,plant:bool)->bool:
	var w:int=dest.width;var h:int=dest.height
	if original.width!=w or original.height!=h or anchor!=fragment.anchor or cell!=fragment.cell or cell.x<=0 or cell.y<=0 or cell.x>=w or cell.y>=h or (cell.x!=w-1 and cell.y!=h-1):return false
	if terrain.decode_u16(dest.grid+2*(cell.y*w+cell.x)):return false
	for q:Vector2i in [cell,cell-Vector2i.RIGHT,cell-Vector2i.DOWN]:
		if original.bundle.decode_u32(0x30+4*(q.y*w+q.x))!=terrain.decode_u32(0x30+4*(q.y*w+q.x)):return false
		if (q.x==w-1 or q.y==h-1) and terrain.decode_u16(dest.grid+2*(q.y*w+q.x)):return false
	var r:={"x":cell.x,"y":cell.y,"offset":int(fragment.record),"end":int(fragment.record)+4,"op":int(original.bundle[int(fragment.record)+3])}
	if plant and not Records.pair_type(r.op):return false
	var draft:=dest.duplicate();draft.bundle=terrain
	var a:=Records.quads(original,r);var b:=Records.quads(draft,r)
	if a.is_empty() or a.size()!=b.size():return false
	for i in a.size():
		if a[i].vertices!=b[i].vertices:return false
	return true
## Hidden void side records are authored only by reference at the exact
## original position with source relief and floor occupancy unchanged.
static func source_hidden_side_matches(original:Dictionary,fragment:Dictionary,dest:Dictionary,terrain:PackedByteArray,cell:Vector2i)->bool:
	var w:int=dest.width;var h:int=dest.height
	if original.width!=w or original.height!=h or cell!=fragment.cell or cell.x<2 or cell.y<2 or cell.x>=w-1 or cell.y>=h-1:return false
	if original.bundle.decode_u16(original.grid+2*(cell.y*w+cell.x)) or terrain.decode_u16(dest.grid+2*(cell.y*w+cell.x)):return false
	for q:Vector2i in [cell,cell-Vector2i.RIGHT,cell-Vector2i.DOWN]:
		var i:int=q.y*w+q.x
		if original.bundle.decode_u32(0x30+4*i)!=terrain.decode_u32(0x30+4*i):return false
		if bool(original.bundle.decode_u16(original.grid+2*i))!=bool(terrain.decode_u16(dest.grid+2*i)):return false
	var r:={"x":cell.x,"y":cell.y,"offset":int(fragment.record),"end":int(fragment.record)+4,"op":int(original.bundle[int(fragment.record)+3])}
	var draft:=dest.duplicate();draft.bundle=terrain
	var a:=Records.quads(original,r);var b:=Records.quads(draft,r)
	if a.is_empty() or a.size()!=b.size():return false
	for i in a.size():
		if a[i].vertices!=b[i].vertices:return false
	return true
