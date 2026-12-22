#include "engine/game/00/game_00.h"

/* D_80195F44 */
AreaActionFadeStepHandlers g_AreaActionFadeStepHandlers = {
    AreaAction_RollFade, AreaAction_ShowFind,        AreaAction_ShowFind,
    AreaAction_ShowFind, AreaAction_WaitMessageFade, AreaAction_Fade,
};

/* func_801AD734 */
MATCH void AreaAction_RollFade(void) {
    Actor* work;
    u32    choice;
    s8     value;

    choice = RANDOM_MASK(0xF);
    if ((SELF(Actor)->option_flags & ACTOR_OPT_ROUTE_LOCKED) == 0) {
        Script_DispatchSelector(((g_Game.members[0].facing ^ 0x4) & 0x7));
    }
    g_GameFlags |= GAME_FLAG_SCRIPT_ACTIVE;
    if ((LOBU(GAME_WORK_AREA_PTR->action_index) & 0x80) == 0) {
        LOBU(GAME_WORK_AREA_PTR->action_index) |= 0x80;
        switch ((u8)choice) {
            case 0:
            case 1:
            case 2:
            case 3:
                Actor_SpawnSceneActor(1);
                SELF(Actor)->vars[1] = AREA_ACTION_FADE_STEP_NONE;
                break;
            case 4:
            case 5:
            case 6:
                Actor_SpawnSceneActor(1);
                Party_AddZenny(1, 0);
                Actor_SpawnToss((Actor*)GAME_WORK_AREA_PTR - g_Actors);
                SELF(Actor)->vars[1] = AREA_ACTION_FADE_STEP_SMALL_FIND;
                break;
            case 7:
                Actor_SpawnSceneActor(1);
                Party_AddZenny(10, 0);
                Actor_SpawnToss((Actor*)GAME_WORK_AREA_PTR - g_Actors);
                SELF(Actor)->vars[1] = AREA_ACTION_FADE_STEP_LARGE_FIND;
                break;
            default:
                Actor_SpawnSceneActor(3);
                SELF(Actor)->vars[1] = AREA_ACTION_FADE_STEP_NONE;
                break;
        }
    } else {
        if (choice >= 8) {
            Actor_SpawnSceneActor(1);
        } else {
            Actor_SpawnSceneActor(3);
        }
        SELF(Actor)->vars[1] = AREA_ACTION_FADE_STEP_NONE;
    }
    value            = -0x50;
    work             = SELF(Actor);
    work->tint.rgb.g = value;
    work->tint.rgb.b = value;
    work->tint.rgb.r = value;
}
