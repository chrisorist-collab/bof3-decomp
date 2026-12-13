#include "engine/game/00/game_00.h"
#include "hooks/runtime.h"

/* func_801A8D38 */
/* Runs the actor script at the cursor and returns the facing it selects. */
/* func_801A8D38 */
MATCH u8 Script_Run(ScriptState* sub, ScriptStream target) {
    u8 script;
    u8 value;
    u8 sel;

    sel           = SELF(Actor)->direction;
    g_ScriptState = sub;
    sel           = Script_OpsUpdateFlow(sub, target, sel);
    script        = target[sub->cursor];
    switch (script & ACTOR_SCRIPT_GROUP_MASK) {
        case ACTOR_SCRIPT_GROUP_WALK_FACING_0_1:
        case ACTOR_SCRIPT_GROUP_WALK_FACING_2_3:
        case ACTOR_SCRIPT_GROUP_WALK_FACING_4_5:
        case ACTOR_SCRIPT_GROUP_WALK_FACING_6_7:
            value = target[sub->cursor];
            sel   = (u8)(value - 0x10) >> 3;
            value &= 7;
            sub->steps = value;
            if (value != 0) {
                if (Actor_GetOwner() != 2) {
                    Area_MoveActorRoute(sub, sel);
                } else {
                    Area_SetFacingOffsetX(sel);
                }
            }
            break;
        case ACTOR_SCRIPT_GROUP_SET_ROUTE_WAIT:
            sub->wait_timer = HOOK_ROUTE_WAIT(script & 0xF);
            break;
        case ACTOR_SCRIPT_GROUP_FACE:
            sel = Script_OpsRunFace(sub, target, sel);
            break;
        case ACTOR_SCRIPT_GROUP_STAGE:
            sel = Script_OpsRunStage(sub, target, sel);
            break;
        case ACTOR_SCRIPT_GROUP_SPAWN:
            sel = Script_OpsRunSpawn(sub, target, sel);
            break;
        case ACTOR_SCRIPT_GROUP_VAR:
            sub->cursor--;
            break;
        case ACTOR_SCRIPT_GROUP_APPEARANCE:
            sel = Script_OpsRunAppearance(sub, target, sel);
            break;
        case ACTOR_SCRIPT_GROUP_WAIT:
            sel = Script_OpsRunWait(sub, target, sel);
            break;
        case ACTOR_SCRIPT_GROUP_CONTROL:
            sel = Script_OpsRunControl(sub, target, sel);
            break;
        case ACTOR_SCRIPT_GROUP_MOTION:
            sel = Script_OpsRunMotion(sub, target, sel);
            break;
    }
    sub->cursor++;
    return sel;
}
