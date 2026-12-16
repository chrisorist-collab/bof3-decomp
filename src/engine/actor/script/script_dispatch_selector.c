#include "engine/slus/slus.h"

/* Routes a prompt selector byte: for work->vars[3] modes below 8 except 6 it latches D_801C839D[selector * 2] into work->mirror, then by the context byte g_CurrentActor[0x95] sends the table byte through Script_Request (0xFF) or runs Script_Begin (table byte 5 or 6) or Script_Select while work[0x4B] differs. */
/* func_8015BAC4 */
MATCH void Script_DispatchSelector(u8 selector) {
    Actor* actor;
    Actor* frame;
    u8     context;
    u8     table_byte;
    u16    table_word;
    s32    index;

    actor = SELF(Actor);
    if (actor->vars[3] < 8U) {
        if (actor->vars[3] != 6) {
            actor->mirror = g_ScriptSelectorSpecs[selector].mirror;
            context       = g_CurrentActor->selector_context;
            index         = selector;
            if (context != GAME_NONE) {
                frame      = SELF(Actor);
                table_byte = g_ScriptSelectorSpecs[index].script_id;
                if (frame->script_record != table_byte) {
                    table_word = table_byte;
                    if ((u32)(table_word - 5) < 2) {
                        Script_Begin(table_byte, context);
                    } else {
                        Script_Select(table_byte);
                    }
                }
            } else {
                Script_Request(g_ScriptSelectorSpecs[index].script_id);
            }
        } else {
            Script_Request(selector);
        }
    }
}
