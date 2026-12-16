/* magic052: one source file; the bytes show no boundary inside this image. */
#include "magic052_03.h"

typedef StepHandlers3 BMagicOvumChildStepHandlers;

static const BMagicOvumChildStepHandlers s_BMagicOvumChildStepHandlers;

static void BMagic_OvumChildUpdate(void);
static void BMagic_OvumChildUpdate(void);
static void BMagic_OvumChildUpdate(void);

#include "overlays/bmagic/shared/BMagic_DispatchMode.inc.c"

/* func_801EEC7C */
MATCH void BMagic_OvumStart(void) {
    PartyMember* work;

    SELF(PartyMember)->arg.count = 8;
    SELF(PartyMember)->timer     = 4;
    work                         = SELF(PartyMember);
    work->header.mode            = work->header.mode + 1;
}

/* func_801EECBC */
MATCH void BMagic_OvumSpawn(void) {
    PartyMember* target;
    u8           index;
    s32          x;

    if (SELF(PartyMember)->timer-- != 0) {
        return;
    }

    index                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 80) & BYTE_MASK;
    target                              = SELF(PartyMember);
    g_BattleEffects[index].header.mode  = 0;
    g_BattleEffects[index].header.step  = 0;
    g_BattleEffects[index].target.party = target;
    rand();
    x                                = g_Battle.selected_actor->screen_x.signed_value + RANDOM_MASK(0xF);
    g_BattleEffects[index].screen_x  = x;
    g_BattleEffects[index].screen_y  = g_Battle.selected_actor->screen_y.value - RANDOM_MASK(0x1F);
    g_BattleEffects[index].depth     = g_Battle.selected_actor->depth;
    g_BattleEffects[index].arg.count = SELF(PartyMember)->arg.count;
    if (SELF(PartyMember)->arg.count-- != 0) {
        SELF(PartyMember)->timer = 8;
    } else {
        SELF(PartyMember)->timer = 45;
        SELF(PartyMember)->header.mode++;
    }
}

/* func_801EEE30 */
MATCH void BMagic_OvumEnd(void) {
    if (SELF(PartyMember)->timer-- == 0) {
        Battle_MarkDamaged(g_Battle.target_selector);
        g_Battle.flags |= BATTLE_STATE_EFFECT_PLAYING;
        Effect_Reset();
    }
}

/* func_801EEE94 */
MATCH void BMagic_OvumSlotUpdate(void) {
    Callback handlers[BMAGIC_TASK_PAIR_COUNT];

    handlers[0] = BMagic_OvumChildUpdate;
    handlers[SELF(PartyMember)->header.mode]();
}

/* func_801EEEE0 */
MATCH static void BMagic_OvumChildUpdate(void) {
    BMagicOvumChildStepHandlers handlers = s_BMagicOvumChildStepHandlers;

    g_Scripts = BATTLE_SCRIPT_TABLE;
    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0) {
        Area_AddGridActor();
    }
    g_Scripts = AREA_SCRIPT_TABLE;
}

/* func_801EEF84 */
MATCH static void BMagic_OvumChildStart(void) {
    PartyMember* work;
    s32          cue;
    u8           timer;

    SELF(PartyMember)->draw_layer   = 0;
    SELF(PartyMember)->sheet_page   = 0x1D;
    SELF(PartyMember)->sheet_row    = 0;
    SELF(PartyMember)->active_flags = 0x84;
    SELF(PartyMember)->clut_select  = 0xB4;
    SELF(PartyMember)->palette_8bit = 0;
    work                            = SELF(PartyMember);
    work->rotation                  = 0;
    work->script_section.value      = 0;
    SELF(PartyMember)->mirror       = 0;
    timer                           = SELF(PartyMember)->arg.count;
    if (timer != 0) {
        cue = 0x100;
        if (timer & 0x1) {
            cue = 0x101;
        }
    } else {
        cue = 0x102;
    }
    SND_SEQueueSelection(cue);
    Script_Select(5U);
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF070 */
MATCH static void BMagic_OvumChildPlay(void) {
    PartyMember* work;

    if (Script_AnimStepLoop() != 0u) {
        work              = SELF(PartyMember);
        work->header.step = work->header.step + 1;
    } else {
        Area_AddActor();
    }
}

/* func_801EF0C4 */
MATCH static void Effect_End(void) {
    Effect_Reset();
}

/* D_801EEC10 */
static const BMagicOvumChildStepHandlers s_BMagicOvumChildStepHandlers = {
    {BMagic_OvumChildStart, BMagic_OvumChildPlay, Effect_End}
};
