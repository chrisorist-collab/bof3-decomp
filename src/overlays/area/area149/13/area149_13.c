/* area149: one source file; the bytes show no boundary inside this image. */
#include "area149_13.h"

enum {
    LIFT_CAMERA_START_Z        = 0x1C80,
    LIFT_CAMERA_END_Z          = 0x400,
    LIFT_CAMERA_PULL_STEP      = 0x2A,
    LIFT_CAMERA_PULL_FRAMES    = 150,
    LIFT_CAMERA_REFRESH_FRAMES = 2,
    LIFT_INITIAL_TINT          = 0x7F,
};

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F2C04 */
#include "overlays/area/shared/Area_RunMode.inc.c"

/* Area_LiftCameraStart */
/* func_801F2C48 */
MATCH void Area_LiftCameraStart(void) {
    Actor* work;

    g_AreaCameraOffsetZ          = LIFT_CAMERA_START_Z;
    g_AreaCameraRefreshCount     = LIFT_CAMERA_REFRESH_FRAMES;
    g_Game.members[0].scale_flag = 1;
    g_Game.members[1].scale_flag = 1;
    g_Game.members[2].scale_flag = 1;
    work                         = SELF(Actor);
    work->tint.rgb.b             = LIFT_INITIAL_TINT;
    work->tint.rgb.g             = LIFT_INITIAL_TINT;
    work->tint.rgb.r             = LIFT_INITIAL_TINT;
    SELF(Actor)->timer           = LIFT_CAMERA_PULL_FRAMES;
    SELF(Actor)->header.mode     = 1;
}

/* func_801F2CB4 */
MATCH void Area_DrawScreenTintOp(void) {
    Area_DrawScreenTint();
}

/* Area_LiftCameraPull */
/* func_801F2CD4 */
MATCH void Area_LiftCameraPull(void) {
    s8 value;
    u8 value2;

    ACTOR_COUNT_DOWN(SELF(Actor), value2, timer);
    if (value2 & BYTE_MASK) {
        g_AreaCameraOffsetZ = g_AreaCameraOffsetZ - LIFT_CAMERA_PULL_STEP;
        value               = SELF(Actor)->tint.rgb.r;
        if (value != 0) {
            SELF(Actor)->tint.rgb.r = value - 1;
            SELF(Actor)->tint.rgb.g -= 1;
            SELF(Actor)->tint.rgb.b -= 1;
        }
    } else {
        g_AreaCameraOffsetZ      = LIFT_CAMERA_END_Z;
        SELF(Actor)->header.mode = 3;
    }
    g_AreaCameraRefreshCount = LIFT_CAMERA_REFRESH_FRAMES;
    Area_DrawScreenTint();
}

/* func_801F2DAC */
MATCH void Area_AdvanceLiftCamera(void) {
    u8* state;

    state  = &g_ScenarioState.sub_step;
    *state = (*state + 1);
    Actor_Clear();
}

/* Shared code, placed here for link order. */
#include "shared/Area_DrawScreenTint.inc.c"

/* func_801F2DE0 */
MATCH void Area_DrawScreenTint(void) {
    GFX_DrawTintLayer(GFX_LAYER_SCENE_BACK,
                      (GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, FONT_TPAGE_X, FONT_TPAGE_Y) & HALF_MASK));
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ActorPlaceAtFocus.inc.c"

static void Area_LiftDustSpawn(s8 span);

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F2EFC */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunSubStep.inc.c"

/* func_801F2F40 */
MATCH static void Area_LiftRidePhase0(void) {
    if (g_AreaCameraOffsetZ < 0x880) {
        g_PartyActors[0].move_mode = 1;
        g_ScriptVars[0]            = 10;
        SND_SEPlay(1);
        SELF(Actor)->vars[1]++;
    }
    Area_LiftDustSpawn(-4);
    g_ScriptState->cursor -= 2;
}

/* func_801F2FC4 */
MATCH static void Area_LiftRidePhase1(void) {
    if (g_AreaCameraOffsetZ < 0x680) {
        *g_ScriptVars = 0xF;
        SND_SEPlay(0U);
        SELF(Actor)->vars[1] += 1;
    }
    if (g_PartyActors[0].pos.x.fixed < (g_AreaScrollTargetX + TO_COORD(2))) {
        g_PartyActors[0].move_mode = 3;
    }
    Area_LiftDustSpawn(-3);
    g_ScriptState->cursor -= 2;
}

/* func_801F3068 */
MATCH static void Area_LiftRidePhase2(void) {
    if (g_AreaCameraOffsetZ == 0) {
        *g_ScriptVars = 0x14;
        SND_SEPlay(1);
        SELF(Actor)->vars[1]++;
    }
    if (g_PartyActors[0].pos.x.fixed < g_AreaScrollTargetX + TO_COORD(2)) {
        g_PartyActors[0].move_mode = 3;
    }
    Area_LiftDustSpawn(-2);
    g_ScriptState->cursor -= 2;
}

/* func_801F3108 */
MATCH static void Area_LiftRidePhase3(void) {
    Area_LiftDustSpawn(-1);
    g_ScriptState->cursor = (g_ScriptState->cursor - 2);
}

/* Every fourth frame, two spawned actors of type 0x37 one unit either side of the scroll target. */
/* Area_LiftDustSpawn */
/* func_801F3140 */
MATCH static void Area_LiftDustSpawn(s8 span) {
    u8  slot;
    u8  i;
    s32 y;

    if ((g_FrameCount & 3) != 0) {
        return;
    }

    for (i = 0; i < 2; i++) {
        slot = Actor_FindFreeSpawned();
        if (slot != 0xFF) {
            g_SpawnedActors[slot].header.flags   = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[slot].type           = 0x37;
            g_SpawnedActors[slot].script_section = 0x2C0;
            g_SpawnedActors[slot].pos.x.fixed    = ((AreaScrollTarget*)&g_AreaScrollTargetX)->x + TO_COORD(span);
            y                                    = ((AreaScrollTarget*)&g_AreaScrollTargetX)->y;
            g_SpawnedActors[slot].pos.y.fixed    = y + (i != 0 ? -TO_COORD(1) : TO_COORD(1));
            COORD_INT(g_SpawnedActors[slot].pos.z) =
                Area_HeightSample(g_SpawnedActors[slot].pos.x.fixed, g_SpawnedActors[slot].pos.y.fixed);
            g_SpawnedActors[slot].script_section = 0x2C0;
            g_SpawnedActors[slot].layer          = 1;
            g_SpawnedActors[slot].area_slot      = 0;
            g_SpawnedActors[slot].owner_slot     = 0;
            g_SpawnedActors[slot].draw_layer     = 6;
        }
    }
}

/* func_801F32D4 */
MATCH void Area_LiftRideWrapScroll(void) {
    s16  height;
    u8   i;
    s32* scroll_target;
    s32* party_x;
    s32* focus_x;

    i = 0;
    if (g_AreaCameraX == 0x63FF) {
        g_AreaCameraX = 0x77FF;
        scroll_target = &g_AreaScrollTargetX;
        *scroll_target -= TO_COORD(20);
        g_AreaTileOriginX -= 20;
        party_x = &g_PartyPos.x.fixed;
        *party_x -= TO_COORD(20);
        height                  = Area_HeightSample(g_AreaScrollTargetX, g_AreaScrollTargetY);
        COORD_INT(g_PartyPos.z) = height;
        Area_ScrollAdvance(height);
        Area_CellRefreshGrid();
        /* The live type 0x37 actors move with the camera and stay on the ground. */
        for (; i < ACTOR_SLOT_COUNT; i++) {
            if (ACTOR_IN_USE(g_SpawnedActors[i]) && g_SpawnedActors[i].type == 0x37) {
                g_SpawnedActors[i].pos.x.fixed -= TO_COORD(20);
                COORD_INT(g_SpawnedActors[i].pos.z) =
                    Area_HeightSample(g_SpawnedActors[i].pos.x.fixed, g_SpawnedActors[i].pos.y.fixed);
            }
        }
        focus_x = &g_PartyActors[0].pos.x.fixed;
        *focus_x -= TO_COORD(20);
        COORD_INT(g_AreaFocus.z) = Area_HeightSample(*focus_x, g_AreaFocus.y.fixed);
    }
}

/* Runs the lift scene: shifts the area by 20 units, then changes area. */
/* func_801F3460 */
MATCH static void Area_SceneRunEvent(void) {
    s8* step;
    u16 height;

    step = &g_SaveData.scene_event.step;
    switch (*step) {
        case 0:
            if (g_AreaCameraX == 0x77FF) {
                s32* scroll;
                s32* party;
                s32* focus;

                g_AreaCameraX = 0x63FF;
                scroll        = &g_AreaScrollTargetX;
                party         = &g_PartyPos.x.fixed;
                *scroll += TO_COORD(20);
                g_AreaTileOriginX += 20;
                *party += TO_COORD(20);
                height                  = Area_HeightSample(g_AreaScrollTargetX, g_AreaScrollTargetY);
                COORD_INT(g_PartyPos.z) = height;
                Area_ScrollAdvance(height);
                Area_CellRefreshGrid();
                focus = &g_PartyActors[0].pos.x.fixed;
                *focus += TO_COORD(20);
                COORD_INT(g_AreaFocus.z) = Area_HeightSample(*focus, g_AreaFocus.y.fixed);
            }
            if (TIMER_EXPIRED(g_SaveData.scene_event_timer)) {
                *step = 2;
            }
            break;
        case 2:
            g_ScriptVars[3]             = 0x20;
            g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
            *step                       = 0;
            Game_RequestAreaChange(AREA_ID_MYRIA_STATION_WORKERS, TO_COORD(40), TO_COORD(99),
                                   AREA_ENTRY_MAP_LOADING | FACING_UP);
            break;
        case 10:
            if (g_AreaCameraX == 0x63FF) {
                s32* scroll;
                s32* party;
                s32* focus;

                g_AreaCameraX = 0x77FF;
                scroll        = &g_AreaScrollTargetX;
                party         = &g_PartyPos.x.fixed;
                *scroll -= TO_COORD(20);
                g_AreaTileOriginX -= 20;
                *party -= TO_COORD(20);
                height                  = Area_HeightSample(g_AreaScrollTargetX, g_AreaScrollTargetY);
                COORD_INT(g_PartyPos.z) = height;
                Area_ScrollAdvance(height);
                Area_CellRefreshGrid();
                focus = &g_PartyActors[0].pos.x.fixed;
                *focus -= TO_COORD(20);
                COORD_INT(g_AreaFocus.z) = Area_HeightSample(*focus, g_AreaFocus.y.fixed);
            }
            if (TIMER_EXPIRED(g_SaveData.scene_event_timer)) {
                *step = 12;
            }
            break;
        case 12:
            g_ScriptVars[3]             = 0x20;
            g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
            *step                       = 0;
            Game_RequestAreaChange(AREA_ID_CAER_XHAN_LIFT_AREA, TO_COORD(10), TO_COORD(25),
                                   AREA_ENTRY_MAP_LOADING | FACING_UP);
            break;
    }
}

/* Area_LiftRideInit */
/* func_801F36CC */
MATCH void Area_LiftRideInit(void) {
    s32 y;
    s32 x;

    if (g_GameArea.last_area_id == AREA_ID_CAER_XHAN_LIFT_AREA) {
        g_AreaFocusCellX += 22;
        y = g_AreaFocus.y.fixed;
        /* FAKE: keeps the focus x load after the integer-half store; pure C differs in 11 rows. */
        FAKE_BARRIER();
        x                              = g_PartyActors[0].pos.x.fixed;
        g_PartyActors[0].script_index  = 1;
        g_PartyActors[0].script_cursor = 0;
        COORD_INT(g_AreaFocus.z)       = Area_HeightSample(x, y);
        g_AreaSceneMode                = 1;
        if (SYS_TestFlag(g_SaveData.scene_flag_rows[SCENARIO_DESERT_OF_DEATH], 0x11) != 0) {
            g_SaveData.scene_event.mode  = 0x21;
            g_SaveData.scene_event.step  = 0;
            g_SaveData.scene_event_timer = 90;
        }
    }
    if (g_GameArea.last_area_id == AREA_ID_MYRIA_STATION_WORKERS) {
        g_PartyActors[0].script_index  = 2;
        g_AreaSceneMode                = 2;
        g_SaveData.scene_event.mode    = 0x21;
        g_SaveData.scene_event.step    = 0xA;
        g_PartyActors[0].script_cursor = 0;
        g_SaveData.scene_event_timer   = 90;
    }
}

/* D_801F4580 */
PORT(const)
Callback g_AreaSubStepHandlers[AREA149_SUB_STEP_HANDLERS_COUNT] = {Area_LiftRidePhase0, Area_LiftRidePhase1,
                                                                   Area_LiftRidePhase2, Area_LiftRidePhase3};
