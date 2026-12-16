/* The mode table of the world-map flock: spawn, start flying, fly. */
/* D_801F4FF4 (area115), D_801F51AC (area016), D_801F5320 (area065) */
PORT(const)
Callback g_AreaFlockModeHandlers[AREA_FLOCK_MODE_COUNT] = {Area_ActorSpawnFlock, Area_ActorStartFlying, Area_ActorFly};
