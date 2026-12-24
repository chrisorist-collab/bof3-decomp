extends SceneTree
const Codec:=preload("res://area_codec.gd")
func _initialize():call_deferred("run")
func run():
	var ui:Control=load("res://main.tscn").instantiate()
	root.add_child(ui)
	await process_frame
	ui._open_area(9)
	var default_weld:bool=ui.weld_corners.button_pressed
	ui._select_cell(17,28)
	for input in ui.corner_inputs:input.value+=8
	ui._apply()
	var changed:int=ui.document.edits.size()
	var position_ok:bool=ui.selector==Vector2i(17,28)
	ui._apply_region(true)
	var restored:bool=ui.document.edits.is_empty()
	ui._undo()
	var undo_ok:bool=ui.document.edits.size()==changed
	ui._redo()
	var redo_ok:bool=ui.document.edits.is_empty()
	var success:bool=default_weld and changed==9 and position_ok and restored and undo_ok and redo_ok
	print("M5_WELD_GUI default=",default_weld," cells=",changed," restore=",restored," undo=",undo_ok," redo=",redo_ok)
	quit(0 if success else 1)
