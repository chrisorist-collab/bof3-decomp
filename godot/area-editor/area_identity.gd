extends RefCounted
## Authored ONLINE identity registry. Native archive IDs remain strictly 0..199.
const NATIVE_COUNT:=200
const CUSTOM_STARTER:=200
const STARTER_CARRIER:=9
const INSTALL_SLOTS:=[0,9,23,CUSTOM_STARTER]
const QUALIFIED_RETAIL:=[0,9,23]

static func native(id:int)->bool:return id>=0 and id<NATIVE_COUNT
static func registered(id:int)->bool:return id==CUSTOM_STARTER
static func valid(id:int)->bool:return native(id) or registered(id)
static func carrier(id:int)->int:return STARTER_CARRIER if registered(id) else (id if native(id) else -1)
static func install_slot(id:int)->int:return INSTALL_SLOTS.find(id)
static func material_capacity(id:int)->int:return 1663 if registered(id) else (128 if install_slot(id)>=0 else 0)
static func valid_world_area(id:int,maps:Dictionary)->bool:return native(id) or (registered(id) and maps.get(id,{}).has("blank_spawn"))
