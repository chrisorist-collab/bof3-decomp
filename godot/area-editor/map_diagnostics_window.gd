extends Window
signal refresh_requested
signal navigate_requested(cell:Vector2i)
signal highlight_requested(cells:Dictionary,enabled:bool)
const PAGE_SIZE:=180
var report:Dictionary={}
var stale:=false
var summary:Label
var budget:Label
var status:Label
var severity:OptionButton
var search:LineEdit
var rows:Tree
var detail:RichTextLabel
var previous:Button
var next:Button
var go:Button
var highlight:CheckButton
var page_label:Label
var page:=0
var filtered:Array=[]
var selected:Dictionary={}
func _ready()->void:
 title="Map diagnostics";size=Vector2i(850,640);min_size=Vector2i(620,450)
 close_requested.connect(func():hide())
 var box:=VBoxContainer.new();box.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT);add_child(box)
 summary=Label.new();summary.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(summary)
 budget=Label.new();budget.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(budget)
 status=Label.new();status.autowrap_mode=TextServer.AUTOWRAP_WORD_SMART;box.add_child(status)
 var filters:=HBoxContainer.new();box.add_child(filters)
 severity=OptionButton.new()
 for v in ["All findings","Error","Readiness","Advisory","Info"]:severity.add_item(v)
 filters.add_child(severity);severity.item_selected.connect(func(_i):page=0;_filter())
 search=LineEdit.new();search.placeholder_text="Filter descriptions, types or coordinates";search.size_flags_horizontal=Control.SIZE_EXPAND_FILL;filters.add_child(search)
 search.text_changed.connect(func(_s):page=0;_filter())
 var refresh:=Button.new();refresh.text="Refresh";filters.add_child(refresh);refresh.pressed.connect(func():refresh_requested.emit())
 rows=Tree.new();rows.columns=3;rows.column_titles_visible=true;rows.set_column_title(0,"Level");rows.set_column_title(1,"Cell");rows.set_column_title(2,"Finding");rows.set_column_expand(0,false);rows.set_column_custom_minimum_width(0,100);rows.set_column_expand(1,false);rows.set_column_custom_minimum_width(1,90);rows.hide_root=true;rows.size_flags_vertical=Control.SIZE_EXPAND_FILL;box.add_child(rows)
 rows.item_selected.connect(_selection)
 rows.item_activated.connect(_navigate)
 var nav:=HBoxContainer.new();box.add_child(nav)
 previous=Button.new();previous.text="Previous";nav.add_child(previous);previous.pressed.connect(func():page-=1;_show_page())
 page_label=Label.new();nav.add_child(page_label)
 next=Button.new();next.text="Next";nav.add_child(next);next.pressed.connect(func():page+=1;_show_page())
 go=Button.new();go.text="Go to selected cell";nav.add_child(go);go.pressed.connect(_navigate)
 highlight=CheckButton.new();highlight.text="Highlight listed cells";nav.add_child(highlight);highlight.toggled.connect(_emit_highlight)
 detail=RichTextLabel.new();detail.custom_minimum_size.y=112;detail.fit_content=false;detail.scroll_active=true;box.add_child(detail)
 go.disabled=true
func set_report(r:Dictionary)->void:
 report=r;stale=false;page=0
 var counts:Dictionary={}
 for v in report.rows:counts[v.severity]=int(counts.get(v.severity,0))+1
 summary.text=report.summary
 budget.text="   |   ".join(report.budgets)
 status.text="%d errors  ·  %d readiness items  ·  %d advisories  ·  %d notes"%[counts.get("Error",0),counts.get("Readiness",0),counts.get("Advisory",0),counts.get("Info",0)]
 _filter()
func mark_stale()->void:
 if report.is_empty() or stale:return
 stale=true;status.text="Map changed. Refresh diagnostics before navigating.";go.disabled=true
 highlight_requested.emit({},false)
func _filter()->void:
 filtered=[]
 var query:=search.text.strip_edges().to_lower()
 for v in report.get("rows",[]):
  if severity.selected>0 and v.severity!=severity.get_item_text(severity.selected):continue
  if not query.is_empty() and not (str(v.kind)+" "+str(v.cell)+" "+str(v.message)+" "+str(v.fix)).to_lower().contains(query):continue
  filtered.append(v)
 _show_page()
 _emit_highlight(highlight.button_pressed)
func _show_page()->void:
 rows.clear();selected={};go.disabled=true;detail.text="Select a finding to see the proposed action."
 var parent:=rows.create_item()
 var pages:=maxi(1,ceili(float(filtered.size())/PAGE_SIZE));page=clampi(page,0,pages-1)
 for v in filtered.slice(page*PAGE_SIZE,mini((page+1)*PAGE_SIZE,filtered.size())):
  var item:=rows.create_item(parent)
  item.set_text(0,v.severity);item.set_text(1,"(%d, %d)"%[v.cell.x,v.cell.y] if v.cell.x>=0 else "Map")
  item.set_text(2,v.message);item.set_metadata(0,v)
  item.set_custom_color(0,Color(1,0.45,0.4) if v.severity=="Error" else Color(1,0.76,0.38) if v.severity=="Advisory" else Color(0.5,0.8,1.0) if v.severity=="Readiness" else Color(0.8,0.8,0.8))
 previous.disabled=page==0;next.disabled=page>=pages-1
 page_label.text="%d / %d (%d findings)"%[page+1,pages,filtered.size()]
func _selection()->void:
 var item:=rows.get_selected()
 selected=item.get_metadata(0) if item!=null else {}
 if selected.is_empty():go.disabled=true;return
 detail.text=selected.message+"

Suggested action: "+selected.fix
 go.disabled=stale or selected.cell.x<0
func _navigate()->void:
 if not stale and not selected.is_empty() and selected.cell.x>=0:navigate_requested.emit(selected.cell)
func _emit_highlight(enabled:bool)->void:
 var marks:Dictionary={}
 if enabled and not stale:
  for v in filtered:
   if v.cell.x>=0:marks[v.cell]=v.message
 highlight_requested.emit(marks,enabled and not stale)
