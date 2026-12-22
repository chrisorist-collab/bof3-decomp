#include "magic003_03.h"
#include "overlays/bmagic/shared/BMagic_RunEffectStep.h"

static void BMagic_SuperComboStrikeUpdate(void);
static void BMagic_SuperComboAfterimageUpdate(void);
static void BMagic_SuperComboHitImageStart(void);
static void BMagic_SuperComboHitImagePlay(void);
static void BMagic_SuperComboStrikeSpawn(void);
static void BMagic_SuperComboAfterimageSpawn(void);
static void BMagic_SuperComboHitImageSpawn(void);
static void BMagic_SuperComboDrawLabel(s32 label_index);
static void BMagic_SuperComboDrawButton(s32 button);
static void BMagic_SuperComboDrawHitCount(s32 hits);
static void BMagic_SuperComboDrawBox(s32 box_index);

typedef StepHandlers5 BMagicSuperComboStrikeStepHandlers;

typedef StepHandlers4 BMagicSuperComboAfterimageStepHandlers;

static const BMagicSuperComboStrikeStepHandlers     s_BMagicSuperComboStrikeStepHandlers;
static const BMagicSuperComboAfterimageStepHandlers s_BMagicSuperComboAfterimageStepHandlers;

static void BMagic_DispatchEffectMode(void);
static void BMagic_SuperComboDrawLabel(s32 label_index);
static void BMagic_SuperComboStrikeSpawn(void);
static void BMagic_SuperComboStrikeUpdate(void);
static void BMagic_SuperComboHitImageSpawn(void);
static void BMagic_SuperComboHitImageStart(void);

/* func_801EEC28 */
MATCH static void BMagic_SuperComboUpdate(void) {
    PartyMember* saved_task;
    PartyMember* saved_battler;
    u8           i;

    SYS_DISPATCH_BYTE(g_BMagicSuperComboModeHandlers, SELF(PartyMember)->header.mode);

    BMAGIC_RUN_EFFECT_SLOTS(BMAGIC_EFFECT_SLOTS, BMagic_DispatchEffectMode);
}

/* func_801EED14 */
MATCH void BMagic_SuperComboInit(void) {
    u32 i;
    for (i = 0; i < BMAGIC_EFFECT_COUNT; i++) {
        BMAGIC_EFFECT_SLOTS[i].header.flags = 0;
        BMAGIC_EFFECT_SLOTS[i].header.mode  = 0;
        BMAGIC_EFFECT_SLOTS[i].header.step  = 0;
    }
    SELF(PartyMember)->screen_x.value = SCREEN_HALF_WIDTH;
    SELF(PartyMember)->screen_y.value = 112;
    SELF(PartyMember)->param.timer    = 0;
    SELF(PartyMember)->arg.count      = 30;
    SELF(PartyMember)->timer          = 0;
    SELF(PartyMember)->header.mode += 1;
}

/* func_801EEDAC */
MATCH void BMagic_SuperComboShowReady(void) {
    u8 timer;

    BMagic_SuperComboDrawBox(1);
    BMagic_SuperComboDrawLabel(1);
    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (!(timer & BYTE_MASK)) {
        SELF(PartyMember)->arg.count = 0x1E;
        SELF(PartyMember)->header.mode += 1;
    }
}

/* func_801EEE28 */
MATCH void BMagic_SuperComboShowGo(void) {
    u8 timer;

    BMagic_SuperComboDrawBox(2);
    BMagic_SuperComboDrawLabel(2);
    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (!(timer & BYTE_MASK)) {
        SELF(PartyMember)->arg.count = 0xA;
        SELF(PartyMember)->header.mode += 1;
    }
}

/* func_801EEEA4 */
MATCH void BMagic_SuperComboPickButton(void) {
    u8 delay;

    delay                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = delay;
    if (delay == 0) {
        SELF(PartyMember)->param.timer = RANDOM_MASK(3);
        if (SELF(PartyMember)->timer < 16) {
            SELF(PartyMember)->arg.count = g_BMagicSuperComboPressTimes[SELF(PartyMember)->timer];
        } else {
            SELF(PartyMember)->arg.count = 3;
        }
        SELF(PartyMember)->header.mode += 1;
    }
}

/* func_801EEF4C */
MATCH void BMagic_SuperComboReadButton(void) {
    u8 hits;
    u8 time_left;

    BMagic_SuperComboDrawBox(4);
    BMagic_SuperComboDrawButton(SELF(PartyMember)->param.timer);
    if (g_PadStates[0].pressed & (PADRup | PADRdown | PADRleft | PADRright)) {
        if (g_PadStates[0].pressed != g_BMagicSuperComboButtonMasks[SELF(PartyMember)->param.timer]) {
            SELF(PartyMember)->arg.count   = 6;
            SELF(PartyMember)->header.mode = BMAGIC_SUPER_COMBO_MODE_WAIT_RESULT;
        } else {
            SELF(PartyMember)->arg.count = 6;
            hits                         = SELF(PartyMember)->timer + 1;
            SELF(PartyMember)->timer     = hits;
            if (hits < BMAGIC_SUPER_COMBO_HIT_MAX) {
                SELF(PartyMember)->header.mode = BMAGIC_SUPER_COMBO_MODE_PICK_BUTTON;
            } else {
                SELF(PartyMember)->header.mode = BMAGIC_SUPER_COMBO_MODE_WAIT_RESULT;
            }
        }
    } else {
        time_left                    = SELF(PartyMember)->arg.count - 1;
        SELF(PartyMember)->arg.count = time_left;
        if (time_left == 0) {
            SELF(PartyMember)->arg.count   = 6;
            SELF(PartyMember)->header.mode = BMAGIC_SUPER_COMBO_MODE_WAIT_RESULT;
        }
    }
}

/* func_801EF04C */
MATCH void BMagic_SuperComboWaitResult(void) {
    u8 timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        SELF(PartyMember)->arg.count   = 0x1E;
        SELF(PartyMember)->header.mode = SELF(PartyMember)->header.mode + 1;
    }
}

/* func_801EF0A8 */
MATCH void BMagic_SuperComboShowHitCount(void) {
    u8 timer;

    BMagic_SuperComboDrawBox(0);
    BMagic_SuperComboDrawHitCount(SELF(PartyMember)->timer);
    BMagic_SuperComboDrawLabel(0);
    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (!(timer & BYTE_MASK)) {
        SELF(PartyMember)->header.mode += 1;
    }
}

/* func_801EF12C */
MATCH void BMagic_SuperComboStartAttack(void) {
    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    COORD3_COPY(SELF(PartyMember)->pos, g_BattleEffectBattler->pos);
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->header.mode += 1;
    Battle_SelectActiveBattlerScript(0xC, 2);
    BMagic_SuperComboStrikeSpawn();
    BMagic_SuperComboAfterimageSpawn();
    SELF(PartyMember)->pick.vars = SELF(PartyMember)->param.timer;
    g_BattleEffectBattler->header.flags |= ACTOR_FLAG_HIDDEN;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

/* func_801EF1FC */
MATCH void BMagic_SuperComboEndAttack(void) {
    if (SELF(PartyMember)->param.timer == 0) {
        g_BattleActiveActor->header.flags &= ~ACTOR_FLAG_HIDDEN;
        Battle_SelectActiveBattlerScript(4, 0);
        SELF(PartyMember)->header.mode += 1;
    }
}

/* func_801EF268 */
MATCH void BMagic_SuperComboEnd(void) {
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 2));
    g_Battle.super_combo_hits = SELF(PartyMember)->timer;
    Battle_MarkDamaged(g_BattleTargetSelector);
    g_BattleState = g_Battle.flags | BATTLE_STATE_EFFECT_PLAYING;
    Effect_Reset();
}

/* func_801EF2CC */
MATCH static void BMagic_SuperComboUpdateEffect(void) {
    Callback handlers[BMAGIC_TASK_PAIR_COUNT] = {BMagic_SuperComboStrikeUpdate, BMagic_SuperComboAfterimageUpdate};

    SYS_DISPATCH_TASK(handlers, mode, g_Self);
}

/* func_801EF324 */
MATCH static void BMagic_SuperComboStrikeUpdate(void) {
    BMagicSuperComboStrikeStepHandlers handlers;

    handlers = s_BMagicSuperComboStrikeStepHandlers;
    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.step != 0 && SELF(PartyMember)->header.flags != 0) {
        Area_SetDrawMode();
    }
}

/* func_801EF3C8 */
MATCH static void BMagic_SuperComboStrikeStart(void) {
    s32 x;
    s32 y;
    u32 z;
    u8  timer;

    timer                       = SELF(PartyMember)->arg.vars - 1;
    SELF(PartyMember)->arg.vars = timer;
    if (!(timer & BYTE_MASK)) {
        x                          = SELF(PartyMember)->pos.x.fixed;
        y                          = SELF(PartyMember)->pos.y.fixed;
        z                          = SELF(PartyMember)->pos.z.fixed;
        SELF(PartyMember)->vars[0] = 0x2000;
        SELF(PartyMember)->vars[2] = 0x300000;
        SELF(PartyMember)->vars[1] = 0;
        SELF(PartyMember)->vars[5] = -0x80000;
        SELF(PartyMember)->vars[3] = x;
        SELF(PartyMember)->vars[4] = y;
        SELF(PartyMember)->scale.y = z;
        Effect_RotatePosition(SELF(PartyMember));
        SELF(PartyMember)->arg.vars = Battle_SelectStepRule();
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF478 */
MATCH static void BMagic_SuperComboStrikeJump(void) {
    u8 timer;

    timer = SELF(PartyMember)->arg.count;
    if (timer != 0) {
        if (timer != 0xFF) {
            SELF(PartyMember)->arg.count = timer - 1;
        }
    } else {
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
        Battle_PlayActiveBattlerSE(2, 0);
        BMagic_SuperComboHitImageSpawn();
        Battle_ApplyDamageFlags(g_Battle.target_selector, 0x10U);
        SELF(PartyMember)->arg.count = 0xFF;
    }
    SELF(PartyMember)->pos.x.fixed += SELF(PartyMember)->vars[0];
    SELF(PartyMember)->pos.y.fixed += SELF(PartyMember)->vars[1];
    SELF(PartyMember)->pos.z.fixed += SELF(PartyMember)->vars[2];
    SELF(PartyMember)->vars[2] += SELF(PartyMember)->vars[5];
    Script_AnimStepOnce();
    if (SELF(PartyMember)->pos.z.fixed == SELF(PartyMember)->scale.y) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF578 */
MATCH static void BMagic_SuperComboStrikeHit(void) {
    u8 timer;

    timer = SELF(PartyMember)->arg.count;
    if (timer != 0) {
        if (timer != 0xFF) {
            SELF(PartyMember)->arg.count = timer - 1;
        }
    } else {
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
        Battle_PlayActiveBattlerSE(2, 0);
        BMagic_SuperComboHitImageSpawn();
        Battle_ApplyDamageFlags(g_Battle.target_selector, 0x10U);
        SELF(PartyMember)->arg.count = 0xFF;
    }
    Script_AnimStepOnce();
    if (SELF(PartyMember)->arg.count == 0xFF) {
        SELF(PartyMember)->vars[0] = -0x2000;
        SELF(PartyMember)->vars[1] = 0;
        Effect_RotatePosition(SELF(PartyMember));
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF644 */
MATCH static void BMagic_SuperComboStrikeReturn(void) {
    SELF(PartyMember)->pos.x.fixed += SELF(PartyMember)->vars[0];
    SELF(PartyMember)->pos.y.fixed += SELF(PartyMember)->vars[1];
    Script_AnimStepOnce();
    if (SELF(PartyMember)->pos.x.fixed == SELF(PartyMember)->vars[3] &&
        SELF(PartyMember)->pos.y.fixed == SELF(PartyMember)->vars[4]) {
        SELF(PartyMember)->header.step++;
    }
}

/* func_801EF6CC */
MATCH static void BMagic_SuperComboStrikeEnd(void) {
    PartyMember* work;
    u8           step;

    work = g_BattleEffectBattler;
    step = work->param.timer;
    if (step < 2) {
        work->param.timer = step - 1;
        Effect_Reset();
    }
}

/* func_801EF708 */
MATCH static void BMagic_SuperComboAfterimageUpdate(void) {
    BMagicSuperComboAfterimageStepHandlers handlers;

    handlers = s_BMagicSuperComboAfterimageStepHandlers;
    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.step != 0 && SELF(PartyMember)->header.flags != 0) {
        Area_SetDrawMode();
    }
}

/* func_801EF7A8 */
MATCH static void BMagic_SuperComboAfterimageStart(void) {
    s32 x;
    s32 y;
    u32 z;
    u8  timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (!(timer & BYTE_MASK)) {
        x                          = SELF(PartyMember)->pos.x.fixed;
        y                          = SELF(PartyMember)->pos.y.fixed;
        z                          = SELF(PartyMember)->pos.z.fixed;
        SELF(PartyMember)->vars[0] = 0x2000;
        SELF(PartyMember)->vars[2] = 0x300000;
        SELF(PartyMember)->vars[1] = 0;
        SELF(PartyMember)->vars[5] = -0x80000;
        SELF(PartyMember)->vars[3] = x;
        SELF(PartyMember)->vars[4] = y;
        SELF(PartyMember)->scale.y = z;
        Effect_RotatePosition(SELF(PartyMember));
        SELF(PartyMember)->header.flags |= 0x20;
        SELF(PartyMember)->tint.rgb.flags = 3;
        SELF(PartyMember)->tint.rgb.r     = -(SELF(PartyMember)->param.timer << 4);
        SELF(PartyMember)->tint.rgb.b     = -(SELF(PartyMember)->param.timer << 4);
        SELF(PartyMember)->tint.rgb.g     = -(SELF(PartyMember)->param.timer << 4);
        GFX_PaletteAllocFade(g_Self, g_BMagicSuperComboAfterimageTints[SELF(PartyMember)->param.timer].r,
                             g_BMagicSuperComboAfterimageTints[SELF(PartyMember)->param.timer].g,
                             g_BMagicSuperComboAfterimageTints[SELF(PartyMember)->param.timer].b, 1);
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF918 */
MATCH static void BMagic_SuperComboAfterimageJump(void) {
    SELF(PartyMember)->pos.x.fixed += SELF(PartyMember)->vars[0];
    SELF(PartyMember)->pos.y.fixed += SELF(PartyMember)->vars[1];
    SELF(PartyMember)->pos.z.fixed += SELF(PartyMember)->vars[2];
    SELF(PartyMember)->vars[2] += SELF(PartyMember)->vars[5];
    Script_AnimStepOnce();
    if (SELF(PartyMember)->pos.z.fixed == SELF(PartyMember)->scale.y) {
        SELF(PartyMember)->header.step++;
    }
}

/* func_801EF9AC */
MATCH static void BMagic_SuperComboAfterimageTurn(void) {
    SELF(PartyMember)->vars[0] = -0x2000;
    SELF(PartyMember)->vars[1] = 0;
    Effect_RotatePosition(SELF(PartyMember));
    Script_AnimStepOnce();
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF9FC */
MATCH static void BMagic_SuperComboAfterimageEnd(void) {
    SELF(PartyMember)->pos.x.fixed += SELF(PartyMember)->vars[0];
    SELF(PartyMember)->pos.y.fixed += SELF(PartyMember)->vars[1];
    Script_AnimStepOnce();
    if ((SELF(PartyMember)->pos.x.fixed == SELF(PartyMember)->vars[3]) &&
        (SELF(PartyMember)->pos.y.fixed == SELF(PartyMember)->vars[4])) {
        GFX_PaletteFreeFadeTarget(g_Self);
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

/* func_801EFA9C */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EFAE0 */
MATCH void BMagic_SuperComboHitImageUpdate(void) {
    BMAGIC_RUN_EFFECT_STEP(BMagic_SuperComboHitImageStart, BMagic_SuperComboHitImagePlay);
}

/* func_801EFB8C */
MATCH static void BMagic_SuperComboHitImageStart(void) {
    PartyMember* actor;
    PartyMember* work;
    u8           timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (!(timer & BYTE_MASK)) {
        actor                     = g_BattleSelectedActor;
        SELF(PartyMember)->facing = actor->facing;
        COORD3_COPY(SELF(PartyMember)->pos, actor->pos);
        Battle_ProjectRange();
        SELF(PartyMember)->draw_layer   = 0;
        SELF(PartyMember)->sheet_page   = 0x1D;
        SELF(PartyMember)->sheet_row    = 0;
        SELF(PartyMember)->active_flags = 0x84;
        work                            = SELF(PartyMember);
        work->rotation                  = 0;
        work->script_section.value      = 0;
        SELF(PartyMember)->palette_8bit = 0;
        SELF(PartyMember)->clut_select  = g_BMagicSuperComboHitCluts[SELF(PartyMember)->param.timer] + 0xB0;
        if (SELF(PartyMember)->pick.vars & 1) {
            SELF(PartyMember)->mirror = 1;
        } else {
            SELF(PartyMember)->mirror = 0;
        }
        Script_Select(SELF(PartyMember)->param.timer);
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EFCF8 */
MATCH static void BMagic_SuperComboHitImagePlay(void) {
    PartyMember* work;

    Script_AnimStepOnce();
    if (Script_AnimStepOnce() != 0u) {
        work              = (PartyMember*)g_BattleEffectBattler;
        work->param.timer = work->param.timer - 1;
        Actor_Clear();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CopyActiveBattlerToSlot.inc.c"

/* func_801EFD4C */
MATCH static void BMagic_SuperComboStrikeSpawn(void) {
    BattleEffect* strike;
    u32           slot;

    slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_SUPER_COMBO);
    Effect_CopyActiveBattlerToSlot(slot);
    g_BattleEffects[slot & BYTE_MASK].target.party = SELF(PartyMember);
    strike                                         = &g_BattleEffects[slot & BYTE_MASK];
    strike->slot_mode                              = 1;
    strike->effect_type                            = BMAGIC_EFFECT_SUPER_COMBO;
    strike->header.mode                            = 0;
    strike->header.step                            = 0;
    strike->arg.count                              = 1;
    SELF(PartyMember)->param.timer += 1;
}

/* func_801EFEC8 */
MATCH static void BMagic_SuperComboAfterimageSpawn(void) {
    BattleEffect* image;
    u32           slot;
    u8            i;

    for (i = 0; i < 4; i++) {
        slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_SUPER_COMBO);
        Effect_CopyActiveBattlerToSlot(slot);
        g_BattleEffects[slot & BYTE_MASK].target.party = SELF(PartyMember);
        image                                          = &g_BattleEffects[slot & BYTE_MASK];
        image->slot_mode                               = 1;
        image->effect_type                             = BMAGIC_EFFECT_SUPER_COMBO;
        image->header.mode                             = 1;
        image->header.step                             = 0;
        image->param.timer                             = i;
        image->arg.count                               = (i + 1) * 4 + 1;
        SELF(PartyMember)->param.timer += 1;
    }
}

/* func_801F0078 */
MATCH static void BMagic_SuperComboHitImageSpawn(void) {
    PartyMember* battler;
    u8           i;
    u8           slot;

    for (i = 0; i < g_BattleEffectBattler->timer; i++) {
        slot                                   = BMagic_AllocEffect();
        battler                                = g_BattleEffectBattler;
        BMAGIC_EFFECT_SLOTS[slot].header.mode  = 0;
        BMAGIC_EFFECT_SLOTS[slot].header.step  = 0;
        BMAGIC_EFFECT_SLOTS[slot].pick.vars    = i;
        BMAGIC_EFFECT_SLOTS[slot].param.timer  = (i / 2) & 0x7;
        BMAGIC_EFFECT_SLOTS[slot].arg.count    = (i * 4) + 1;
        BMAGIC_EFFECT_SLOTS[slot].target.party = battler;
        g_BattleEffectBattler->param.timer += 1;
    }
}

/* func_801F0164 */
MATCH static void BMagic_SuperComboDrawLabel(s32 label_index) {
    POLY_FT4* prim;
    s32       tpage;
    u16       x;
    u16       y;
    u8        i;
    u8        glyph;
    u8        length;
    s32       u;
    s32       v;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_FOREGROUND, tpage);
    length = g_BMagicSuperComboLabelLengths[(u8)label_index];
    x      = SELF(PartyMember)->screen_x.value - ((length >> 1) * 12 + (length & 1) * 6);
    y      = SELF(PartyMember)->screen_y.value;
    for (i = 0; g_BMagicSuperComboLabels[(u8)label_index][i] != 0; i++) {
        glyph = g_BMagicSuperComboLabels[(u8)label_index][i] - 0x3F;
        if (g_BMagicSuperComboLabels[(u8)label_index][i] != 0xFF) {
            prim = GFX_CURSOR(POLY_FT4);
            SetPolyFT4(prim);
            setXYWH(prim, x, y, 12, 12);
            prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y);
            prim->clut  = GetClut(0, 0x1E0);
            PSX_SET_NEUTRAL_RGB(prim);
            u = (glyph % 21) * 12;
            v = (glyph / 21) * 12;
            setUV4(prim, u, v + 36, u + 12, v + 36, u, v + 48, u + 12, v + 48);
            GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(POLY_FT4));
        } else {
            x -= 6;
        }
        x += 12;
    }
}

/* func_801F03F0 */
MATCH static void BMagic_SuperComboDrawButton(s32 button) {
    POLY_FT4* prim;
    s32       tpage;
    u16       x;
    u16       y;
    s32       u;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_FOREGROUND, tpage);
    prim = GFX_CURSOR(POLY_FT4);
    x    = SELF(PartyMember)->screen_x.value;
    y    = SELF(PartyMember)->screen_y.value;
    SetPolyFT4(prim);
    setXYWH(prim, x, y, 12, 12);
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y);
    prim->clut  = GetClut(g_BMagicSuperComboButtonCluts[(u8)button], 0x1E0);
    u           = ((u8)button + 15) * 12;
    setUV4(prim, u, 0x30, u + 12, 0x30, u, 0x3C, u + 12, 0x3C);
    PSX_SET_NEUTRAL_RGB(prim);
    GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(POLY_FT4));
}

/* func_801F0550 */
MATCH static void BMagic_SuperComboDrawHitCount(s32 hits) {
    POLY_FT4* prim;
    s32       tpage;
    u16       x;
    u16       y;
    u8        ones;
    u8        tens;
    s32       u;
    u16       left;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_FOREGROUND, tpage);
    tens = (u8)hits / 10;
    ones = (u8)hits % 10;
    prim = GFX_CURSOR(POLY_FT4);
    x    = SELF(PartyMember)->screen_x.value;
    y    = SELF(PartyMember)->screen_y.value;
    left = x - 66;
    SetPolyFT4(prim);
    setXY4(prim, left, y, x - 54, y, left, y + 12, x - 54, y + 12);
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y);
    prim->clut  = GetClut(0, 0x1E0);
    u           = ones * 12;
    setUV4(prim, u + 72, 24, u + 84, 24, u + 72, 36, u + 84, 36);
    PSX_SET_NEUTRAL_RGB(prim);
    GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(POLY_FT4));
    left = x - 78;
    if (tens != 0) {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        setXY4(prim, left, y, x - 66, y, left, y + 12, x - 66, y + 12);
        prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y);
        prim->clut  = GetClut(0, 0x1E0);
        u           = tens * 12;
        setUV4(prim, u + 72, 24, u + 84, 24, u + 72, 36, u + 84, 36);
        PSX_SET_NEUTRAL_RGB(prim);
        GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(POLY_FT4));
    }
}

/* func_801F07B0 */
MATCH static void BMagic_SuperComboDrawBox(s32 box_index) {
    TILE* tile;
    s32   tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_FOREGROUND, tpage);
    tile = GFX_CURSOR(TILE);
    SetTile(tile);
    PSX_SET_SEMI_TRANSPARENT(tile);
    setXY0(tile, SELF(PartyMember)->screen_x.value - (g_BMagicSuperComboBoxes[(u8)box_index].box.x + 4),
           SELF(PartyMember)->screen_y.value - (g_BMagicSuperComboBoxes[(u8)box_index].box.y + 4));
    setWH(tile, g_BMagicSuperComboBoxes[(u8)box_index].box.w + 8, g_BMagicSuperComboBoxes[(u8)box_index].box.h + 8);
    setRGB0(tile, 0x20, 0x20, 0x20);
    GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(TILE));
    tile = GFX_CURSOR(TILE);
    SetTile(tile);
    PSX_SET_SEMI_TRANSPARENT(tile);
    setXY0(tile, SELF(PartyMember)->screen_x.value - (g_BMagicSuperComboBoxes[(u8)box_index].box.x + 6),
           SELF(PartyMember)->screen_y.value - (g_BMagicSuperComboBoxes[(u8)box_index].box.y + 6));
    setWH(tile, g_BMagicSuperComboBoxes[(u8)box_index].box.w + 12, g_BMagicSuperComboBoxes[(u8)box_index].box.h + 12);
    setRGB0(tile, 0x20, 0x20, 0x20);
    GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(TILE));
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_FOREGROUND, tpage);
}

/* func_801F09C4 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* func_801F0A28 */
#include "overlays/bmagic/shared/Actor_Clear.inc.c"

/* D_801EEC04 */
static const BMagicSuperComboStrikeStepHandlers s_BMagicSuperComboStrikeStepHandlers = {
    {BMagic_SuperComboStrikeStart, BMagic_SuperComboStrikeJump, BMagic_SuperComboStrikeHit,
     BMagic_SuperComboStrikeReturn, BMagic_SuperComboStrikeEnd}
};

/* D_801EEC18 */
static const BMagicSuperComboAfterimageStepHandlers s_BMagicSuperComboAfterimageStepHandlers = {
    {BMagic_SuperComboAfterimageStart, BMagic_SuperComboAfterimageJump, BMagic_SuperComboAfterimageTurn,
     BMagic_SuperComboAfterimageEnd}
};

/* D_801F0A78 */
RGBS8 g_BMagicSuperComboAfterimageTints[BMAGIC_SUPER_COMBO_AFTERIMAGE_TINT_COUNT] = {
    {8, -10, 31},
    {4, -6,  31},
    {0, 0,   31},
    {0, 0,   0 }
};

/* D_801F0A84 */
u8 g_BMagicSuperComboPressTimes[BMAGIC_SUPER_COMBO_PRESS_TIME_COUNT] = {60, 45, 30, 25, 20, 18, 16, 14, 12, 10,
                                                                        9,  8,  7,  6,  5,  4,  3,  3,  3,  3};

/* D_801F0A98 */
u8 g_BMagicSuperComboButtonMasks[BMAGIC_SUPER_COMBO_BUTTON_MASK_COUNT] = {32, 64, 16, 128};

/* D_801F0A9C */
u8 g_BMagicSuperComboLabelLengths[BMAGIC_SUPER_COMBO_LABEL_LENGTH_COUNT] = {9, 5, 4, 4};

/* D_801F0AA0 */
u8 g_BMagicSuperComboLabels[BMAGIC_SUPER_COMBO_LABEL_ROW_COUNT][BMAGIC_SUPER_COMBO_LABEL_COL_COUNT] = {
    {255, 72, 73, 84, 255, 67, 79, 77, 66, 79, 64, 64, 0},
    {82,  69, 65, 68, 89,  0,  1,  2,  3,  4,  5,  6,  7},
    {71,  79, 64, 64, 0,   1,  2,  3,  4,  5,  6,  7,  8},
    {77,  73, 83, 83, 0,   1,  2,  3,  4,  5,  6,  7,  8}
};

/* D_801F0AD4 */
u8 g_BMagicSuperComboButtonCluts[BMAGIC_SUPER_COMBO_BUTTON_CLUT_COUNT] = {32, 16, 96, 80};

/* D_801F0AD8 */
PORT(const)
Callback g_BMagicSuperComboModeHandlers[BMAGIC_SUPER_COMBO_MODE_COUNT] = {
    BMagic_SuperComboInit,         BMagic_SuperComboShowReady,   BMagic_SuperComboShowGo,
    BMagic_SuperComboPickButton,   BMagic_SuperComboReadButton,  BMagic_SuperComboWaitResult,
    BMagic_SuperComboShowHitCount, BMagic_SuperComboStartAttack, BMagic_SuperComboEndAttack,
    BMagic_SuperComboEnd};

/* D_801F0B00 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_SuperComboHitImageUpdate};
/* D_801F0B04 */
u8      g_BMagicSuperComboHitCluts[BMAGIC_SUPER_COMBO_HIT_CLUT_COUNT] ALIGNED(4) = {0x00, 0x01, 0x01, 0x02, 0x03, 0x04,
                                                                                    0x05, 0x05, 0x02, 0x00, 0x00, 0x00};
/* D_801F0B10 */
RectU16 g_BMagicSuperComboBoxes[BMAGIC_SUPER_COMBO_BOXE_COUNT] ALIGNED(4)        = {
    {78, 0, 156, 12},
    {30, 0, 60,  12},
    {24, 0, 48,  12},
    {24, 0, 48,  12},
    {0,  0, 12,  12}
};
/* D_801F0B38 */
BattleEffect g_BMagicSuperComboEffects[BMAGIC_SUPER_COMBO_EFFECT_COUNT] ALIGNED(4) = {{0}};
