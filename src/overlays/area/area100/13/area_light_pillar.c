/* area100: a second object, set off by its own .rodata. */
#include "area100_13.h"

/* func_801F38D8 */
MATCH void Area_WyndiaBasementPillarSequence(void) {
    SpawnedActor* slot;
    u8            index;

    switch (g_SaveData.scene_event.step) {
        case 0:
            Area_ScrollStartRoute(0);
            g_SaveData.scene_event.step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] == 1) {
                index = Actor_FindFreeSpawned() & BYTE_MASK;
                if (index != 0xFF) {
                    slot               = &g_SpawnedActors[index];
                    slot->header.flags = ACTOR_FLAG_IN_USE;
                    slot->type         = 0x9B;
                    slot->pos.x.fixed  = 0x460000;
                    slot->pos.y.fixed  = 0x340000;
                }
                g_SaveData.scene_event_timer = 30;
                g_SaveData.scene_event.step  = 2;
            }
            break;
        case 2: {
            u16* timer = &g_SaveData.scene_event_timer;

            if (TIMER_EXPIRED(*timer)) {
                g_SaveData.scene_event.step = 3;
                g_ScriptVars[0]++;
            }
        } break;
        case 3:
            if (g_ScriptVars[0] == 0) {
                MESSAGE_START_WAIT(MSG_AREA100_PORTAL_ACTIVATED);
                g_SaveData.scene_event.step = 4;
            }
            break;
        case 4:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step = 0;
            }
            break;
    }
}

/* func_801F3A6C */
MATCH s32 Area_WyndiaBasementStepTrigger(s32 x, s32 y) {
    if (g_GameArea.cell_type == 3 && SYS_TestFlag(g_SaveData.scene_event_flags, 51) != 0 &&
        (u32)(FIX_INT(x) - 69) < 3) {
        if ((u32)(FIX_INT(y) - 51) < 3 &&
            (g_Game.members[0].facing == FACING_UP_LEFT || (u32)(g_Game.members[0].facing - 6) < 2)) {
            *g_ScriptVars = 0;
            Scene_SetupParty(0);
            return 1;
        }
    }
    return 0;
}

/* func_801F3B20 */
MATCH static void Area_TriggerSetFlag69(void) {
    SYS_SetFlag(g_SaveData.scene_event_flags, 69);
    Area_CellSetPalette(74, 30);
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 9));
    Area_CellSetCode(73, 30, 161);
    Area_CellSetCode(73, 31, 161);
    Area_CellSetCode(77, 51, 161);
    Area_CellSetCode(77, 52, 161);
}

/* func_801F3B9C */
MATCH static void Area_TriggerSetFlag64(void) {
    SYS_SetFlag(g_SaveData.scene_event_flags, 64);
    Area_CellSetPalette(74, 47);
    Scene_StartEvent(0x1C, 0);
}

/* func_801F3BEC */
MATCH static void Area_WyndiaBasementStartEvent2CSelection2(void) {
    Scene_StartEvent(0x2C, 0);
    g_SaveData.scene_event.selection = 2;
}

/* func_801F3C2C */
MATCH void Area_WyndiaBasementInitCells(void) {
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 69) == 0) {
        Area_CellSetCode(73, 30, 0x50);
        Area_CellSetCode(73, 31, 0x50);
        Area_CellSetCode(77, 51, 0x50);
        Area_CellSetCode(77, 52, 0x50);
    }
}

/* func_801F3C98 */
MATCH static void Area_RunPillarMode(void) {
    SYS_DISPATCH_BYTE(g_AreaWyndiaPortalPillarModeHandlers, SELF(Actor)->header.mode);
}

#include "overlays/area/shared/Area_ActorSnapToGround.inc.c"

static void Area_DrawLightPillar(s32* pos);

#include "overlays/area/shared/Area_DrawActorLightPillar.inc.c"

#include "overlays/area/shared/Area_DrawLightPillar.inc.c"
