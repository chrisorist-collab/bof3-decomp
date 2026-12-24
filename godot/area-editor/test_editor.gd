extends SceneTree

const Codec := preload("res://area_codec.gd")
var failed:=false
func check(v:bool,label:String)->void:
	if not v:
		failed=true
		printerr("M5_GUI_FAIL "+label)
func _initialize()->void:
	call_deferred("run")
func run()->void:
	var args:=OS.get_cmdline_user_args()
	var ui:Control=load("res://main.tscn").instantiate()
	root.add_child(ui)
	await process_frame
	ui.weld_corners.button_pressed=false
	check(ui.source.get("area",-1)==0,"media selects first area")
	ui._open_area(9)
	check(ui.source.get("area",-1)==9,"open Cedar Woods")
	ui._select_cell(45,25)
	var before:=int(ui.corner_inputs[0].value)
	ui.corner_inputs[0].value=before+1 if before<127 else before-1
	ui.apply_button.pressed.emit()
	check(ui.document.edits.size()==1 and ui.dirty,"GUI applies authored delta")
	ui._undo()
	check(ui.document.edits.is_empty(),"Undo")
	ui._redo()
	check(ui.document.edits.size()==1,"Redo")
	var expected:Dictionary=ui.document.duplicate(true)
	var path:=args[1].path_join("AREA009.EMI")
	ui._save_to(path)
	check(not ui.dirty and FileAccess.file_exists(path),"GUI save")
	ui._open_area(0)
	ui._load_override(path)
	check(ui.document==expected and ui.source.area==9,"GUI reopen")
	check(ui.grid.source.bundle==Codec.materialize(expected,ui.source).bundle,"GUI displayed edited geometry")
	ui._select_cell(45,25)
	ui.brush_radius.value=1
	ui.corner_inputs[0].value=10
	ui.apply_button.pressed.emit()
	check(ui.document.edits.size()>1,"Multi-cell brush")
	ui._undo()
	check(ui.document==expected,"One-step brush undo")
	ui._redo()
	check(ui.document.edits.size()>1,"One-step brush redo")
	# Rectangle and line authoring use one atomic edit and preserve all other cells.
	ui._undo()
	check(ui.document==expected,"Restore pre-region state")
	ui._open_area(9)
	ui.region_mode.select(1)
	ui._select_cell(40,20)
	ui._set_region_anchor()
	ui._select_cell(43,23)
	check(ui.grid.region.size()==16,"Rectangle selected 16 cells")
	for input in ui.corner_inputs: input.value=99
	ui._apply()
	check(ui.document.edits.size()==16,"Rectangle applied 16 cells")
	ui._apply_region(true)
	check(ui.document.edits.is_empty(),"Region restored individual source corners")
	ui._undo()
	check(ui.document.edits.size()==16,"Restore one undo")
	ui._undo()
	check(ui.document.edits.is_empty(),"Rectangle one undo")
	var line:=Codec.region_cells(Vector2i(40,20),Vector2i(43,23),2,0,90,50)
	check(line==[Vector2i(40,20),Vector2i(41,21),Vector2i(42,22),Vector2i(43,23)],"Diagonal line points")
	ui.region_mode.select(2)
	ui._select_cell(43,23)
	ui._set_region_anchor()
	ui._select_cell(40,20)
	for input in ui.corner_inputs: input.value=99
	ui._apply()
	check(ui.document.edits.size()==4,"Reverse line applied 4 cells")
	ui._undo()
	check(ui.document.edits.is_empty(),"Line one undo")
	ui.region_mode.select(0)
	ui.brush_radius.value=0

	var open_cell:=Vector2i(-1,-1)
	for y in range(1,ui.source.height-1):
		for x in range(1,ui.source.width-1):
			var cell:=Codec.cell(ui.source,x,y)
			if cell.code==0 and cell.tile!=0:
				open_cell=Vector2i(x,y)
				break
		if open_cell.x>=0: break
	check(open_cell.x>=0,"Open original floor exists")
	if open_cell.x>=0:
		ui._select_cell(open_cell.x,open_cell.y)
		ui.solid_button.pressed.emit()
		check(Codec.cell(ui.grid.source,open_cell.x,open_cell.y).code==0x10,"Authored solidity")
		ui.solid_button.pressed.emit()
		check(Codec.cell(ui.grid.source,open_cell.x,open_cell.y).code==0,"Restore original open floor")
	ui._show_assets()
	check(ui.asset_source.area==9 and ui.asset_list.item_count>0,"Native source asset browser")
	ui._load_assets(23)
	check(ui.asset_source.area==23 and ui.asset_list.item_count>0,"Cross source browse")
	ui._asset_selected(0)
	check(ui.asset_status.text.contains("SHA-256"),"Asset provenance")
	ui.asset_dialog.hide()
	ui._show_actors()
	var actor_index:=-1
	for i in ui.actor_rows.size():
		if ui.actor_rows[i].editable and ui.actor_rows[i].type==9:
			actor_index=i
			break
	check(actor_index>=0,"Editable source actor exposed")
	if actor_index>=0:
		ui._select_actor(actor_index)
		var actor:Dictionary=ui.actor_rows[actor_index]
		var found:=Vector2i(-1,-1)
		for dy in range(-2,3):
			for dx in range(-2,3):
				if dx==0 and dy==0: continue
				var p:=Vector2i(int(actor.x)+dx,int(actor.y)+dy)
				var c:=Codec.cell(ui.source,p.x,p.y)
				if c.ok and c.code==0 and c.tile!=0 and p.x>0 and p.y>0 and p.x<ui.source.width-1 and p.y<ui.source.height-1:
					found=p
					break
			if found.x>=0: break
		check(found.x>=0,"Actor GUI target exists")
		if found.x>=0:
			ui.actor_inputs[0].value=found.x
			ui.actor_inputs[1].value=found.y
			ui._move_selected_actor(false)
			check(ui.document.get("actors",[]).size()==1,"GUI actor edit")
			check(ui.grid.source.program.setup_inventory.records.any(func(r):return int(r.source_address)==int(actor.source_address) and r.x==found.x and r.y==found.y),"GUI actor marker moves")
			ui._move_selected_actor(true)
			check(ui.document.get("actors",[]).is_empty(),"GUI source restore")
			ui._undo()
			check(ui.document.get("actors",[]).size()==1,"GUI actor undo")
			ui._redo()
			check(ui.document.get("actors",[]).is_empty(),"GUI actor redo")
	ui.actor_dialog.hide()

	ui._validate_document()
	check(ui.status.text.contains("Validated"),"Validation panel")
	var snapshot:Dictionary=ui.playtest.snapshot(args[1].path_join("private-test"),args[0],ui.document,ui.source)
	check(snapshot.ok and FileAccess.file_exists(snapshot.package.path_join("AREA009.EMI")),"Private playtest authored snapshot")
	print("M5_GUI_ROUNDTRIP ", "FAIL" if failed else "PASS")
	quit(1 if failed else 0)
