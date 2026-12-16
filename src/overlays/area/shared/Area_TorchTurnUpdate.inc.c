/* Shared by 2 units; verify every image after a change. */
/* func_801F564C (area104), func_801F5B90 (area121) */
MATCH static void Area_TorchGaugeUpdate(void) {
    AREA_UPDATE_TORCH_GAUGE(!(g_ScenarioState.flags_01 & SCENARIO_STATE_SCRIPT_ACTIVE), (g_Game.members[0].timer == 0),
                            Area_TorchGaugeDrawSprite, Area_TorchGaugeDrawBar);
}

/* Copies the leader position to the actor, projects it for drawing and updates the torch gauge. */
/* func_801F5738 (area104), func_801F5C7C (area121) */
MATCH static void Area_FollowLeaderDraw(void) {
    SELF(Actor)->pos.x.fixed      = g_Game.members[0].pos.x.fixed;
    SELF(Actor)->pos.y.fixed      = g_Game.members[0].pos.y.fixed;
    COORD_INT(SELF(Actor)->pos.z) = COORD_INT(g_Game.members[0].pos.z);
    Actor_ProjectForDraw();
    Area_TorchGaugeUpdate();
}

/* Starts the effect row's scene step: seeds the party facing, the panel, the tint and the mode, then spawns four rows of type 0x5C eight frames apart; at the Tidal Caves entrance without the Sea Charts it spawns none. */
/* func_801F578C (area104/14), func_801F5CD0 (area121/14) */
MATCH void Area_SpawnSpinEffect(void) {
    s32 i;
    u8  slot;

    SELF(Actor)->direction = g_Game.members[0].facing;
    SYS_InitScratchpad((u8*)((AreaLoad*)g_AreaLoads[g_GameAreaId])->def_rows + sizeof(AreaDefRow));
    SELF(Actor)->tint.delta.r = -0x80;
    SELF(Actor)->tint.delta.g = -0x80;
    SELF(Actor)->tint.delta.b = -0x80;
    SELF(Actor)->header.mode += 1;
    AREA_TURN_SYNC();
    if (g_GameAreaId == AREA_ID_TIDAL_CAVES_ENTRANCE && !Item_VitalHas(VITAL_ITEM_SEA_CHARTS)) {
        return;
    }
    i = 0;
    do {
        slot                               = Actor_FindFreeSpawned();
        g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[slot].type         = 0x5C;
        g_SpawnedActors[slot].header.mode  = 3;
        g_SpawnedActors[slot].counter      = i << 3;
        i++;
    } while (i < 4);
}

/* Ends a turning step: begins the next one or stores the direction. */
/* func_801F58E8 (area104), func_801F5E2C (area121) */
MATCH void Area_EndTurn(void) {
    u8* heading;

    heading = &g_Game.members[0].facing;
    if (SELF(Actor)->direction != *heading) {
        if ((u8)Area_StartTurn(SELF(Actor)->direction, *heading) != 0) {
            return;
        }
        if ((u8)Area_StartTurn(SELF(Actor)->direction ^ 4, *heading) != 0) {
            return;
        }
        *heading = SELF(Actor)->direction;
    }
    AREA_TURN_SYNC();
}

/* Starts turning the task's facing one step toward the target, the short way round. Returns 0 when they are more
 * than two steps apart or already equal. */
/* func_801F5988 (area104), func_801F5ECC (area121). Every change must verify every member. */
MATCH static u8 Area_StartTurn(s32 direction, s32 previous) {
    u8 current;
    u8 target;

    current = direction;
    target  = previous;
    if (abs(current - target) >= 3) {
        if (current < target) {
            current = direction + 8;
        } else {
            target = previous + 8;
        }
        if (abs(current - target) >= 3) {
            return 0;
        }
    }
    if (current != target) {
        if (target < current) {
            SELF(Actor)->vel.z     = -0x40;
            SELF(Actor)->direction = SELF(Actor)->direction - 1;
        } else {
            SELF(Actor)->vel.z     = 0x40;
            SELF(Actor)->direction = SELF(Actor)->direction + 1;
        }
        SELF(Actor)->direction &= 7;
        g_Game.members[0].facing = SELF(Actor)->direction;
        SELF(Actor)->timer       = 8;
        Area_UpdateTurn();
        SELF(Actor)->header.mode = 2;
        return 1;
    }
    return 0;
}

/* func_801F5AB4 (area104), func_801F5FF8 (area121) */
MATCH void Area_UpdateTurn(void) {
    Actor* actor;
    s32    heading;

    actor   = SELF(Actor);
    heading = actor->angle.z;
    actor->timer--;
    actor->angle.z = (heading + actor->vel.z) & 0xFFF;
    if (SELF(Actor)->timer == 0) {
        SELF(Actor)->header.mode = 1;
        Area_EndTurn();
    } else {
        AREA_TURN_SYNC();
    }
}
