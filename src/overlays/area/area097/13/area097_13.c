/* area097: one source file; the bytes show no boundary inside this image. */
#include "area097_13.h"

/* area097's code in link order: one translation unit for the whole .text run. */

/* func_801F2C04 */
MATCH void Area_RunZubloGateEvent(void) {
    u8* result;
    s8* state = &g_SaveData.scene_event.step;

    switch (*state) {
        case 0:
            Game_SetScriptActive();
            *state = 1;
            break;
        case 1:
            result = &g_ScriptVars[3];
            if (*result == 2) {
                Game_ClearScriptActive();
                *result                     = 0;
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                *state                      = 0;
            }
            break;
    }
}

/* func_801F2C98 */
MATCH s32 Area_ZubloCheckGuildLetter(s32 x, s32 y) {
    u8 facing = g_Game.members[0].facing;

    if (y <= TO_COORD(58) && (FIX_INT(x) - 48) < 3U) {
        if ((facing < 2U || facing == FACING_UP_RIGHT) && Item_VitalHas(VITAL_ITEM_GUILD_LETTER) == 0) {
            g_ScriptVars[3]             = 1;
            g_SaveData.scene_event.mode = 0xD;
            g_SaveData.scene_event.step = 0;
            return 1;
        }
        return 0;
    }
    return 0;
}

/* func_801F2D28 */
MATCH static s32 Area_TestGuildLetter(void) {
    if (Item_VitalHas(VITAL_ITEM_GUILD_LETTER)) {
        SYS_SetFlag(g_SaveData.scene_event_flags, 35);
    }
    return 0;
}
