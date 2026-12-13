#include "hooks/mods.h"

/* Roll the field action's find; a miss leaves the action to end. */
static inline void AreaAction_Roll(s32 actor_slot) {
    u32 choice;

    choice = (u32)RANDOM_MASK(0xF);
    if ((SELF(Actor)->option_flags & ACTOR_OPT_ROUTE_LOCKED) == 0) {
        Script_DispatchSelector((u8)((g_Game.members[0].facing ^ 4) & 7));
    }
    g_Game.flags |= GAME_FLAG_SCRIPT_ACTIVE;
    if ((g_CurrentActor->action_index & 0x80) == 0) {
        g_CurrentActor->action_index |= 0x80;
        switch ((u8)choice) {
            case 0:
            case 1:
            case 2:
            case 3:
                Actor_SpawnSceneActor(1);
                SELF(Actor)->vars[1] = 3;
                break;
            case 4:
            case 5:
            case 6:
                Actor_SpawnSceneActor(1);
                Party_AddZenny(HOOK_VALUE(HOOK_REWARD_ZENNY, 2, SOURCE_PICKUP), 0);
                Actor_SpawnToss((u8)((Actor*)GAME_WORK_AREA_PTR - g_Actors));
                SELF(Actor)->vars[1] = 1;
                break;
            case 7:
                Actor_SpawnSceneActor(1);
                Party_AddZenny(HOOK_VALUE(HOOK_REWARD_ZENNY, 5, SOURCE_PICKUP), 0);
                Actor_SpawnToss((u8)((Actor*)GAME_WORK_AREA_PTR - g_Actors));
                SELF(Actor)->vars[1] = 2;
                break;
            default:
                Actor_SpawnSceneActor(actor_slot);
                SELF(Actor)->vars[1] = 3;
                break;
        }
    } else {
        if (choice >= 8) {
            Actor_SpawnSceneActor(1);
        } else {
            Actor_SpawnSceneActor(actor_slot);
        }
        SELF(Actor)->vars[1] = 3;
    }
}
