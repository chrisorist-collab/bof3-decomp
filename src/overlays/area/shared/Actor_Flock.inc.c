/* Every 1024 frames, spawns a flock of up to three actors at the focus point, flying 0x400 above the ground, with one random facing of four. */
/* func_801F41BC (area016), func_801F407C (area152), func_801F40F0 (area033), func_801F4128 (area151), func_801F41BC
   (area045), func_801F41BC (area115), func_801F41D0 (area121), func_801F41EC (area087), func_801F41F4 (area065) ,
   func_801F4D1C (area088) */
MATCH void Area_ActorSpawnFlock(void) {
    s32  i;
    s16  count;
    s32  roll;
    u8   type;
    u8   index;
    s16  distance;
    /* FAKE: address-taken 8-byte local reserves retail's unused vars
     * slot; the pointer itself is never dereferenced. */
    s32  coords[VEC2_AXIS_COUNT];
    s32* cp;

    if (g_ScenarioState.flags_01 & 1) {
        Actor_Clear();
        return;
    }
    if (g_FrameCount & 0x3FF) {
        return;
    }
    i     = 0;
    cp    = coords;
    roll  = rand();
    count = roll & 3;
    /* FAKE: keep the shift inside the loop body so loop.c hoists it as a loop
     * invariant; the hoist lands after the hoisted `1` (retail `li s3,1` in the
     * blez delay slot at 0x68/0x6c, `srl s5,v1,4` at 0x70). */
    type  = (u8)(roll & 0x33);
    if (count <= 0) {
        return;
    }
    do {
        index = Actor_FindFreeSpawned();
        if (index == GAME_NONE) {
            break;
        }
        g_SpawnedActors[index].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[index].type         = 0x16;
        g_SpawnedActors[index].header.mode  = 1;
        g_SpawnedActors[index].area_slot    = (u8)i;
        g_SpawnedActors[index].direction    = (u8)(type >> 4);
        distance = Area_HeightSample(g_Game.members[0].pos.x.fixed, g_Game.members[0].pos.y.fixed) + 0x400;
        COORD_INT(g_SpawnedActors[index].pos.z) = distance;
        i++;
    } while (i < count);
}

/* Gives each flock member a velocity from its facing, backs it off along it so the flock enters from out of view (members 1 and 2 two cells to either side) and selects the script for that facing; Area_ActorFly follows. */
/* func_801F41B8 (area152), func_801F422C (area033), func_801F4264 (area151), func_801F42F8 (area016, area045, area115), func_801F430C (area121), func_801F4328 (area087), func_801F4330 (area065), func_801F4E58 (area088) */
MATCH void Area_ActorStartFlying(void) {
    Actor* actor;
    u16    value;
    u16    y;

    Area_SceneSelectRecord(0x46);

    SELF(Actor)->scale_flag   = 0;
    SELF(Actor)->active_flags = 0;
    SELF(Actor)->draw_layer   = 5;

    actor              = SELF(Actor);
    actor->vel.x       = (s16)g_FlockVelocity[actor->direction].x;
    actor->vel.y       = (s16)g_FlockVelocity[actor->direction].y;
    actor->pos.x.fixed = g_Game.members[0].pos.x.fixed;
    actor->pos.y.fixed = g_Game.members[0].pos.y.fixed;

    if (actor->vars[3] != 0) {
        COORD_INT(actor->pos.x) -= (s32)(g_FlockVelocity[actor->direction].x << 16) >> 29;
        value                   = COORD_INT(actor->pos.y) - ((s32)(g_FlockVelocity[actor->direction].y << 16) >> 29);
        COORD_INT(actor->pos.y) = value;
        if (actor->vars[3] == 1) {
            if (actor->vel.x == 0) {
                COORD_INT(actor->pos.x) += 2;
            } else {
                COORD_INT(actor->pos.y) = value + 2;
            }
        } else {
            if (actor->vel.x == 0) {
                COORD_INT(actor->pos.x) -= 2;
            } else {
                COORD_INT(actor->pos.y) = value - 2;
            }
        }
    }

    actor = SELF(Actor);
    COORD_INT(actor->pos.x) -= (s32)(g_FlockVelocity[actor->direction].x << 16) >> 25;
    y                       = COORD_INT(actor->pos.y) - ((s32)(g_FlockVelocity[actor->direction].y << 16) >> 25);
    actor->param.value      = 0;
    COORD_INT(actor->pos.y) = y;
    SELF(Actor)->header.mode++;

    Script_Select(g_FlockScript[SELF(Actor)->direction].script);

    SELF(Actor)->mirror = g_FlockScript[SELF(Actor)->direction].mirror;
    Area_AddGridActor();
}

/* Flies the flock member across the map by its velocity, then runs the area projection and update; frees it once it has been on screen and leaves. */
/* func_801F4528 (area016), func_801F4528 (area045), func_801F4494 (area151), func_801F4528 (area115),
   func_801F453C (area121), func_801F4558 (area087), func_801F4560 (area065), func_801F5088 (area088),
   func_801F445C (area033), func_801F43E8 (area152) */
MATCH void Area_ActorFly(void) {
    Actor* work;
    Actor* scratch;

    scratch = SELF(Actor);
    if (scratch->param.value != 0) {
        if ((scratch->header.flags & ACTOR_FLAG_OFFSCREEN) != 0) {
            Actor_Clear();
            return;
        }
    } else if ((scratch->header.flags & ACTOR_FLAG_OFFSCREEN) == 0) {
        scratch->param.value = 1;
    }

    work = SELF(Actor);
    work->pos.x.fixed += work->vel.x;
    work->pos.y.fixed += work->vel.y;
    Script_AnimStepLoop();
    Area_AddGridActor();
}
