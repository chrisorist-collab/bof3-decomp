extends SceneTree
const Codec:=preload("res://area_codec.gd")
func _initialize():
	var a:=OS.get_cmdline_user_args()
	var source:=Codec.read_original(a[0],9)
	var p:=Vector2i(17,28)
	var doc:=Codec.new_document(source)
	var old:=Codec.cell(source,p.x,p.y)
	var corners:Array=old.corners.duplicate()
	for i in 4:corners[i]+=8
	var points:Array[Vector2i]=[p]
	var edited:=Codec.edit_welded_region(doc,source,points,corners)
	if not edited.ok:printerr(edited.error);quit(1);return
	var modified:Dictionary=source.duplicate();modified.bundle=edited.bundle
	var checked:=0
	var mismatches:=0
	for k in 4:
		var v:=Vector2i(p.x+(k&1),p.y+(k>>1))
		for y in range(v.y-1,v.y+1):
			for x in range(v.x-1,v.x+1):
				var src:=Codec.cell(source,x,y)
				var dst:=Codec.cell(modified,x,y)
				var corner:int=v.x-x+2*(v.y-y)
				if src.tile!=0 and src.corners[corner]==old.corners[k]:
					checked+=1
					if dst.corners[corner]!=corners[k]:mismatches+=1
				else:
					if dst.corners[corner]!=src.corners[corner]:mismatches+=1
	var restored:=Codec.edit_welded_region(edited.document,source,points,[],true)
	var conflict:=Codec.edit_welded_region(doc,source,[p,p+Vector2i(1,0)],[1,2,3,4])
	var success:bool=checked>4 and mismatches==0 and restored.ok and restored.bundle==source.bundle and not conflict.ok and edited.document.edits.size()>1
	print("M5_WELD_TEST checked_shared_corners=",checked," changed_cells=",edited.document.edits.size()," mismatches=",mismatches," restored=",restored.ok and restored.bundle==source.bundle," conflicting_region_rejected=",not conflict.ok)
	quit(0 if success else 1)
