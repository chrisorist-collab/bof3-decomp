/* The scenario call and the scene update. */
#include "engine/game/00/game_00.h"
#include "hooks/online.h"

/* The scenario handler `call` (+0x10): the optional handler this unit belongs to (offsets +0x08/+0x0C carry its siblings, declared in Area_IsStepBlocked.c and Area_TestStepHooks.c). */

/* func_801A7A34 */
MATCH s32 Game_ScenarioCall(u16 handler_arg0, u16 handler_arg1) {
    Actor* saved;
    s8 (*handler)(s32 handler_arg0, s32 handler_arg1);
    s8 result;

    PORT(if (HOOK_ONLINE_BLANK_ACTIVE()) return 0;)
    saved   = SELF(Actor);
    handler = g_ScenarioHandlers[g_ScenarioState.scenario_id]->call;
    result  = -1;
    if (handler != NULL) {
        result = handler(handler_arg0, handler_arg1);
    }
    if (result < 0) {
        result = Game_CallArea(handler_arg0, handler_arg1);
    } else {
        result = 1;
    }
    SELF_SET(saved);
    return result;
}

/* func_801A7AD8 */
MATCH s8 Game_FindAreaTrigger(u8* entry, u8 count, u16 x, u16 y) {
    s32 i;
    s32 j;
    s32 type;
    u16 key;
    u8  cell_x = x;
    u8  cell_y = y;

    for (i = 0; i < count; i++, entry += 5) {
        key = LOHU(g_GameAreaId);
        for (j = entry[4] - 1; j >= 0; j--) {
            if (entry[0] != key) {
                break;
            }
            if (entry[3] & 0x80) {
                if (cell_x != entry[1]) {
                    continue;
                }
                if (cell_y == entry[2] + j) {
                    /* Own branch to the type test: jump2 would merge a continue. */
                    goto found;
                }
                continue;
            }
            if (cell_x != entry[1] + j || cell_y != entry[2]) {
                continue;
            }
        found:
            type = entry[3] & 0xF;
            /* The literal address reloads the work-row byte on every test; the g_Game.members[0].facing symbol is hoisted out of the loops by loop.c. */
            if (type == 8 || type == PARTY_LEADER_FACING_LIVE()) {
                return i;
            }
            break;
        }
    }
    return -1;
}

/* func_801A7BF0 */
MATCH void Game_UpdateScene(void) {
    SYS_DISPATCH_BYTE(g_SceneStepHandlers, g_SceneStep[0]);
}
