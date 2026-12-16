/* The screen flash, the pose actor and the screen fade. */
#include "battle_03.h"

static void Battle_PlayPoseActor(void);
static void Battle_StartPoseActor(void);

/* func_801E63C0 */
MATCH void Battle_UpdateScreenFlash(void) {
    StepHandlers3 handlers;

    handlers = g_BattleScreenFlashStepHandlers;
    handlers.steps[g_BattleActiveEffect->header.mode]();
}

/* func_801E6420 */
MATCH void Battle_StartScreenFlash(void) {
    BattleEffect* slot;

    Battle_QueueEvent(1, 0, 0, 30,
                      BATTLER_IS_PLAYER(g_Battle.active_battler) ? s_BattleActionNames[7] : s_BattleActionNames[8]);
    slot                 = g_BattleActiveEffect;
    g_BattleMessageState = 1;
    slot->arg.count      = 2;
    slot->vars[0]        = 0x100;
    slot->vars[1]        = 0;
    g_BattleActiveEffect->header.mode++;
}

/* func_801E64B4 */
MATCH void Battle_RaiseScreenFlash(void) {
    BattleEffect* slot;
    s32           shade;

    g_AreaCameraOffsetZ -= g_BattleActiveEffect->vars[0];
    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    if (BATTLER_IS_PLAYER(g_Battle.active_battler)) {
        shade = g_BattleActiveEffect->vars[1];
        Battle_DrawTile(0, 0, 11, ((shade << 10) + (shade << 5) + shade) & HALF_MASK, 1);
    } else {
        Battle_DrawTile(0, 0, 11, (g_BattleActiveEffect->vars[1] << 10) & 0xFC00, 1);
    }
    slot                     = g_BattleActiveEffect;
    g_AreaCameraRefreshCount = 2;
    slot->vars[1] += 8;
    if (slot->arg.count != 0) {
        slot->arg.count -= 1;
        return;
    }
    slot->header.mode += 1;
    g_BattleActiveEffect->arg.count = 2;
}

/* func_801E65F8 */
MATCH void Battle_LowerScreenFlash(void) {
    BattleEffect* slot;
    s32           shade;
    u8            count;

    g_AreaCameraOffsetZ += g_BattleActiveEffect->vars[0];
    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    if (BATTLER_IS_PLAYER(g_Battle.active_battler)) {
        /* Replicates the slot's +0x10 cell into all three 5-bit color channels. */
        shade = g_BattleActiveEffect->vars[1];
        Battle_DrawTile(0, 0, 11, ((shade << 0xA) + (shade << 5) + shade) & HALF_MASK, 1);
    } else {
        /* Only the red channel of the scaled color is kept. */
        Battle_DrawTile(0, 0, 11, (g_BattleActiveEffect->vars[1] << 0xA) & 0xFC00, 1);
    }
    slot                     = g_BattleActiveEffect;
    g_AreaCameraRefreshCount = 2;
    slot->vars[1] -= 8;
    count = slot->arg.count;
    if (count != 0) {
        slot->arg.count = count - 1;
        return;
    }
    Effect_Reset();
}

#define BATTLE_POSE_ACTOR_MODE_COUNT 2

/* func_801E6724 */
MATCH void Battle_UpdatePoseActor(void) {
    Callback handlers[BATTLE_POSE_ACTOR_MODE_COUNT] = {Battle_StartPoseActor, Battle_PlayPoseActor};

    g_Scripts = BATTLE_SCRIPT_TABLE;
    handlers[SELF(PartyMember)->header.mode]();
    g_Scripts = AREA_SCRIPT_TABLE;
}

/* func_801E679C */
MATCH static void Battle_StartPoseActor(void) {
    PartyMember* work;
    u8*          table;

    SELF(PartyMember)->draw_layer   = 0;
    SELF(PartyMember)->sheet_page   = 0x1D;
    SELF(PartyMember)->sheet_row    = 0;
    SELF(PartyMember)->active_flags = 0x84;
    SELF(PartyMember)->clut_select  = g_BattlePoseActorCluts[SELF(PartyMember)->fade.vars] + 0xB0;
    SELF(PartyMember)->palette_8bit = 0;
    work                            = SELF(PartyMember);
    work->rotation                  = 0;
    work->script_section.value      = 0;
    if (SELF(PartyMember)->fade.vars != 6) {
        if ((u32)(SELF(PartyMember)->facing - 1) < 2) {
            SELF(PartyMember)->mirror = 1;
        } else {
            SELF(PartyMember)->mirror = 0;
        }
    } else if (SELF(PartyMember)->facing & 0x1) {
        SELF(PartyMember)->mirror = 1;
    } else {
        SELF(PartyMember)->mirror = 0;
    }
    SELF(PartyMember)->header.mode = SELF(PartyMember)->header.mode + 1;
    table                          = g_BattlePoseActorScripts + (SELF(PartyMember)->fade.vars << 1);
    Script_Select(table[SELF(PartyMember)->facing >> 1]);
    Area_AddActor();
}

/* func_801E68EC */
MATCH static void Battle_PlayPoseActor(void) {
    if (Script_AnimStepLoop() & BYTE_MASK) {
        Effect_Reset();
        return;
    }
    Area_AddActor();
}

/* func_801E6930 */
MATCH void Battle_UpdateScreenFade(void) {
    StepHandlers3 handlers;

    handlers = g_BattleScreenFadeStepHandlers;
    handlers.steps[g_BattleActiveEffect->header.mode]();
}

/* func_801E6990 */
MATCH void Battle_StartScreenFade(void) {
    PartyMember* work;

    SELF(PartyMember)->arg.count = 0;
    work                         = SELF(PartyMember);
    work->header.mode++;
}

/* func_801E69C0 */
MATCH void Battle_RaiseScreenFade(void) {
    u8 shade;
    u8 next;

    shade                       = SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.bytes[2] = shade;
    g_ScratchPad.cells.bytes[1] = shade;
    g_ScratchPad.cells.bytes[0] = shade;
    Battle_DrawFadeTile(0, 0, 11);
    next                         = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = next;
    if (next == 0xFFu) {
        SELF(PartyMember)->header.mode += 1;
    }
}

/* func_801E6A54 */
MATCH void Battle_HoldScreenFade(void) {
    PartyMember* work;
    u8           shade;

    ScratchPad* sp;

    work               = SELF(PartyMember);
    shade              = work->arg.count;
    sp                 = SPAD(0u);
    sp->cells.bytes[2] = shade;
    sp->cells.bytes[1] = shade;
    sp->cells.bytes[0] = shade;
    Battle_DrawFadeTile(0, 0, 11);
}

/* func_801E6AA0 */
MATCH void Battle_DispatchScreenEffectMode(void) {
    StepHandlers3 handlers;

    handlers = g_BattleScreenEffectModeStepHandlers;
    handlers.steps[SELF(PartyMember)->header.mode]();
    if (ACTOR_IN_USE(*SELF(PartyMember))) {
        Area_AddActor();
    }
}

/* func_801E6B28 */
MATCH void Battle_StartScreenEffect(void) {
    u32 type;

    Area_SceneSelectRecord(0x18);
    SELF(PartyMember)->active_flags = 0x80;
    SELF(PartyMember)->mirror       = 0;
    type                            = g_Battle.action->ability_id;
    if ((g_AbilityTraits[type].mask & 0x200u) != 0u) {
        Script_Select(0);
    } else {
        Script_Select(2);
    }
    SELF(PartyMember)->header.mode += 1;
}

/* func_801E6BC8 */
MATCH void Battle_ScreenFlashWaitAnim(void) {
    if (Script_AnimStepLoop() != 0u) {
        SELF(PartyMember)->header.mode++;
        SELF(PartyMember)->arg.count = 0x10;
    }
}

/* func_801E6C20 */
MATCH void Battle_ScreenFlashCountdown(void) {
    Script_AnimStepOnce();
    if (--SELF(PartyMember)->arg.count == 0) {
        g_Battle.flags |= BATTLE_STATE_UNK_5;
        Effect_Reset();
    }
}
