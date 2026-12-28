extends "res://map_grid.gd"
## Isolated original moving fixture, never opens the old map layout.
var fixtures:Array=[]
var model_turn:=0
var fixture_center:=Vector3.ZERO
func configure(donor:Dictionary,row:Dictionary,turn:int=0)->void:
 if source.get("source_sha256","")!=donor.source_sha256:display(donor)
 fixtures=row.get("records",[row.record]);model_turn=turn;fixture_center=Vector3(row.cell.x+0.5,row.cell.y+0.5,0)
 isometric=true;orbit_quarter=0;comparison_clean=true;show_art=true
 set_process(false);preview_tick=0;_center_fixture(row);queue_redraw()
func _center_fixture(row:Dictionary)->void:
 var oriented:=preload("res://scene_effects.gd").oriented(row,model_turn)
 var center:Vector3=Vector3(row.cell.x,row.cell.y,oriented.base)+(oriented.low+oriented.high)*0.5
 var span:Vector3=oriented.high-oriented.low
 var step:=minf(64.0,minf(maxf(size.x-30,80.0)/maxf(0.7*(span.x+span.y),1.0),maxf(size.y-24,70.0)/maxf(0.36*(span.x+span.y)+0.125*span.z,1.0)))
 zoom=step/cell_size;origin=Vector2.ZERO;origin=size*0.5-_iso_point(center.x,center.y,center.z)
func set_phase(tick:int)->void:
 preview_tick=tick;queue_redraw()
func _draw()->void:
 for fixture in fixtures:
  var v:=preload("res://native_rotation.gd");var data:=v.decode(source,fixture)
  if data.is_empty():continue
  data.origin=fixture_center+v.rotate_vector(data.origin-fixture_center,model_turn);data.turn=model_turn
  _draw_rotating_data(data)
