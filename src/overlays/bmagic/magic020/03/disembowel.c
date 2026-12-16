/* magic020: one source file; the bytes show no boundary inside this image. */
#include "magic020_03.h"
#include "hooks/viewport.h"

typedef StepHandlers8 BMagicDisembowelLeadStepHandlers;

typedef StepHandlers3 BMagicDisembowelShadowStepHandlers;

static const BMagicDisembowelLeadStepHandlers   s_BMagicDisembowelLeadStepHandlers;
static const BMagicDisembowelShadowStepHandlers s_BMagicDisembowelShadowStepHandlers;

/* func_801EEC48 */
MATCH void BMagic_DisembowelTask(void) {
    BMagicSequenceModeHandlers handlers;

    BMAGIC_DISPATCH_STEP_HANDLERS(g_BMagicOverlayModeHandlers, header.mode);
}

#include "overlays/bmagic/shared/Effect_CopyActiveBattlerToSlot.inc.c"

/* func_801EFD88 */
static void BMagic_DisembowelDrawFlash(void);
static void BMagic_DisembowelSlashStart(void);
/* func_801EFD10 */
static void BMagic_DisembowelSlashPlay(void);

/* func_801EECC0 */
MATCH void BMagic_DisembowelStart(void) {
    u32 index;
    s32 i;

    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    WorldPos_Copy(&SELF(PartyMember)->pos, &g_BattleEffectBattler->pos);
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->header.mode += 1;
    Battle_SelectActiveBattlerScript(0xC, 2);
    for (i = 0; (u32)(i & BYTE_MASK) < 4; i++) {
        index = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 46);
        Effect_CopyActiveBattlerToSlot(index);
        g_BattleEffects[index & BYTE_MASK].target.party = SELF(PartyMember);
        g_BattleEffects[index & BYTE_MASK].header.mode  = 1;
        g_BattleEffects[index & BYTE_MASK].effect_type  = 46;
        g_BattleEffects[index & BYTE_MASK].header.step  = 0;
        g_BattleEffects[index & BYTE_MASK].slot_mode    = 1;
        g_BattleEffects[index & BYTE_MASK].arg.count    = (i ^ 3) + 1;
        g_BattleEffects[index & BYTE_MASK].param.timer  = i ^ 3;
    }
    index = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 46);
    Effect_CopyActiveBattlerToSlot(index);
    g_BattleEffects[index & BYTE_MASK].target.party = SELF(PartyMember);
    g_BattleEffects[index & BYTE_MASK].slot_mode    = 1;
    g_BattleEffects[index & BYTE_MASK].header.mode  = 0;
    g_BattleEffects[index & BYTE_MASK].header.step  = 0;
    g_BattleEffects[index & BYTE_MASK].effect_type  = 46;
    SELF(PartyMember)->clut_select                  = Battle_CopyCellPalette(g_BattleEffectBattler);
    SELF(PartyMember)->palette_8bit                 = g_BattleEffectBattler->palette_8bit;
    SELF(PartyMember)->active_flags                 = g_BattleEffectBattler->active_flags;
    Battle_SetCellPaletteStp(SELF(PartyMember));
    if (g_Battle.active_battler < BATTLE_PARTY_CHARACTERS_COUNT) {
        Battle_PlayActiveBattlerSE(2, 0);
    }
    g_BattleEffectBattler->header.flags |= PARTY_MEMBER_FLAG_HANDLER_BUSY;
}

/* func_801EF0F8 */
MATCH void BMagic_DisembowelDarken(void) {
    PartyMember* work;
    u32          slot;
    u8           i;
    u8           count;

    if (SELF(PartyMember)->param.timer == 0xFF) {
        BMagic_DisembowelDrawFlash();
        count                        = SELF(PartyMember)->arg.count + 4;
        SELF(PartyMember)->arg.count = count;
        if (count == 16) {
            SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
            SELF(PartyMember)->param.timer = 0;
            SELF(PartyMember)->header.mode += 1;
            for (i = 0; i < 8; i++) {
                slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 46) & BYTE_MASK;
                work                               = SELF(PartyMember);
                g_BattleEffects[slot].header.mode  = 2;
                g_BattleEffects[slot].header.step  = 0;
                g_BattleEffects[slot].param.timer  = i;
                g_BattleEffects[slot].arg.count    = (i * 8) + 1;
                g_BattleEffects[slot].target.party = work;
                SELF(PartyMember)->param.timer += 1;
            }
        }
    }
}

/* func_801EF234 */
MATCH void BMagic_DisembowelFlashFade(void) {
    u8 timer;

    BMagic_DisembowelDrawFlash();
    if (SELF(PartyMember)->param.timer == 0) {
        timer                        = SELF(PartyMember)->arg.count - 1;
        SELF(PartyMember)->arg.count = timer;
        if (timer == 0) {
            SELF(PartyMember)->header.mode = SELF(PartyMember)->header.mode + 1;
        }
    }
}

/* func_801EF2A8 */
MATCH void BMagic_DisembowelEnd(void) {
    if (SELF(PartyMember)->param.timer == 0xFF) {
        Battle_CopyPalette();
        g_BattleEffectBattler->header.flags &= ~PARTY_MEMBER_FLAG_HANDLER_BUSY;
        Battle_SelectActiveBattlerScript(4, 0);
        SELF(PartyMember)->header.mode += 1;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Effect_StartPlaying.inc.c"

#include "shared/Effect_PlayOnce.inc.c"

/* func_801EF398 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF3DC */
MATCH static void BMagic_DisembowelLeadUpdate(void) {
    BMagicDisembowelLeadStepHandlers handlers = s_BMagicDisembowelLeadStepHandlers;

    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        Area_AddGridActor();
    }
}

/* func_801EF498 */
MATCH static void BMagic_DisembowelLeadStart(void) {
    PartyMember* work;
    s32          z;

    SELF(PartyMember)->clut_select = g_BattleEffectBattler->clut_select;
    SELF(PartyMember)->rotation    = 1;
    work                           = SELF(PartyMember);
    work->pos.x.fixed              = g_BattleEffectBattler->pos.x.fixed;
    work->pos.y.fixed              = g_BattleEffectBattler->pos.y.fixed;
    z                              = g_BattleEffectBattler->pos.z.fixed;
    work->arg.count                = 0x10;
    work->pos.z.fixed              = z;
    SELF(PartyMember)->header.step++;
}

/* func_801EF518 */
MATCH static void BMagic_DisembowelLeadApproach(void) {
    PartyMember** selected;

    selected = &g_Battle.selected_actor;
    Battle_MoveRangeToward((BattleRange*)*selected, 0x60);
    if (Battle_IsInRange((BattleRange*)*selected, 0x20000)) {
        SELF(PartyMember)->arg.vars        = Battle_SelectStepRule();
        g_BattleEffectBattler->param.timer = 0xFF;
        SELF(PartyMember)->header.step++;
    }
}

/* func_801EF5A4 */
MATCH static void BMagic_DisembowelLeadPose(void) {
    u8 timer;

    Script_AnimStepOnce();
    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    }
}

/* func_801EF608 */
MATCH static void BMagic_DisembowelLeadWaitSlashes(void) {
    if ((g_BattleEffectBattler->param.timer == 0) && (Script_AnimStepOnce() & BYTE_MASK)) {
        SELF(PartyMember)->arg.count = 0x10;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF678 */
MATCH static void BMagic_DisembowelLeadDim(void) {
    u8 timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (!(timer & BYTE_MASK)) {
        s8 tone;

        SELF(PartyMember)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
        SELF(PartyMember)->tint.rgb.flags = 1;
        tone                              = -0x40;
        SELF(PartyMember)->tint.rgb.r     = tone;
        SELF(PartyMember)->tint.rgb.g     = tone;
        SELF(PartyMember)->tint.rgb.b     = tone;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF720 */
MATCH static void BMagic_DisembowelLeadFade(void) {
    PartyMember* work;
    PartyMember* source;

    SELF(PartyMember)->tint.rgb.r -= 8;
    SELF(PartyMember)->tint.rgb.g -= 8;
    SELF(PartyMember)->tint.rgb.b -= 8;
    if ((s8)SELF(PartyMember)->tint.rgb.r == -128) {
        work   = SELF(PartyMember);
        source = g_BattleEffectBattler;
        WorldPos_Copy(&work->pos, &source->pos);
        work->header.step += 1;
    }
}

/* func_801EF7D0 */
MATCH static void BMagic_DisembowelLeadBrighten(void) {
    SELF(PartyMember)->tint.rgb.r += 0x10;
    SELF(PartyMember)->tint.rgb.g += 0x10;
    SELF(PartyMember)->tint.rgb.b += 0x10;
    if ((s8)SELF(PartyMember)->tint.rgb.r == 0) {
        g_BattleEffectBattler->param.timer = 0xFF;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF874 */
MATCH static void Effect_End(void) {
    Effect_Reset();
}

/* func_801EF894 */
MATCH static void BMagic_DisembowelShadowUpdate(void){
    BMAGIC_DISPATCH_STEPS_GRID_IF_RUNNING(BMagicDisembowelShadowStepHandlers, s_BMagicDisembowelShadowStepHandlers)}

/* func_801EF928 */
MATCH static void BMagic_DisembowelShadowStart(void) {
    PartyMember* work;
    PartyMember* source;
    u8           count;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        SELF(PartyMember)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
        SELF(PartyMember)->tint.rgb.flags = 1;
        SELF(PartyMember)->tint.rgb.r     = -((SELF(PartyMember)->param.timer + 1) * 20);
        SELF(PartyMember)->tint.rgb.g     = -((SELF(PartyMember)->param.timer + 1) * 20);
        SELF(PartyMember)->tint.rgb.b     = -((SELF(PartyMember)->param.timer + 1) * 20);
        SELF(PartyMember)->rotation       = 0;
        SELF(PartyMember)->clut_select    = g_BattleEffectBattler->clut_select;
        work                              = SELF(PartyMember);
        source                            = g_BattleEffectBattler;
        WorldPos_Copy(&work->pos, &source->pos);
        work->header.step += 1;
    }
}

/* func_801EFA70 */
MATCH static void BMagic_DisembowelShadowApproach(void) {
    PartyMember** selected;

    selected = &g_Battle.selected_actor;
    Battle_MoveRangeToward((BattleRange*)*selected, 0x60);
    if (Battle_IsInRange((BattleRange*)*selected, 0x20000)) {
        SELF(PartyMember)->header.step++;
    }
}

/* func_801EFAD4 */
MATCH static void BMagic_DisembowelShadowEnd(void) {
    Effect_Reset();
}

#include "overlays/bmagic/shared/BMagic_RunEffectStep.h"

/* func_801EFAF4 */
MATCH static void BMagic_DisembowelSlashRun(void) {
    BMAGIC_RUN_EFFECT_STEP(BMagic_DisembowelSlashStart, BMagic_DisembowelSlashPlay);
}

/* func_801EFBA0 */
MATCH static void BMagic_DisembowelSlashStart(void) {
    PartyMember* actor;
    PartyMember* work;
    u8           timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (!(timer & BYTE_MASK)) {
        actor                          = g_BattleSelectedActor;
        SELF(PartyMember)->facing      = actor->facing;
        SELF(PartyMember)->pos.x.fixed = actor->pos.x.fixed;
        SELF(PartyMember)->pos.y.fixed = actor->pos.y.fixed;
        SELF(PartyMember)->pos.z.fixed = actor->pos.z.fixed;
        Battle_ProjectRange();
        SELF(PartyMember)->draw_layer   = 0;
        SELF(PartyMember)->sheet_page   = 0x1D;
        SELF(PartyMember)->sheet_row    = 0;
        SELF(PartyMember)->active_flags = 0x84;
        work                            = SELF(PartyMember);
        work->rotation                  = 0;
        work->script_section.value      = 0;
        SELF(PartyMember)->palette_8bit = 0;
        SELF(PartyMember)->clut_select  = g_BMagicDisembowelSlashSheets[SELF(PartyMember)->param.timer] + 0xB0;
        if (SELF(PartyMember)->facing == FACING_UP || SELF(PartyMember)->facing == FACING_UP_RIGHT) {
            SELF(PartyMember)->mirror = 1;
        } else {
            SELF(PartyMember)->mirror = 0;
        }
        Script_Select(SELF(PartyMember)->param.timer);
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EFD10 */
MATCH static void BMagic_DisembowelSlashPlay(void) {
    if (Script_AnimStepLoop() & BYTE_MASK) {
        if (SELF(PartyMember)->param.timer == 7) {
            Battle_MarkDamaged(g_Battle.target_selector);
        }
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

/* The full-screen tile's colour scratch, read back for the three channels. */
#define SCREEN_SHADE g_ScratchPad.cells.halves[1]

/* A semi-transparent full-screen tile shaded fifteen times the effect counter, then the draw mode back to plain blending. */
/* func_801EFD88 */
MATCH static void BMagic_DisembowelDrawFlash(void) {
    TILE* tile;

    GFX_AddDitheredDrawMode(BMAGIC_LAYER_FOREGROUND, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256));
    tile = GFX_CURSOR(TILE);
    SetTile(tile);
    PSX_SET_SEMI_TRANSPARENT(tile);
    tile->w      = HOOK_VIEWPORT_WIDTH();
    tile->y0     = 0;
    tile->x0     = HOOK_VIEWPORT_LEFT();
    tile->h      = SCREEN_HEIGHT;
    SCREEN_SHADE = SELF(PartyMember)->arg.count * 15;
    setRGB0(tile, SCREEN_SHADE, SCREEN_SHADE, SCREEN_SHADE);
    GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(TILE));
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_FOREGROUND, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256));
}

/* D_801EEC1C */
static const BMagicDisembowelLeadStepHandlers s_BMagicDisembowelLeadStepHandlers = {
    {BMagic_DisembowelLeadStart, BMagic_DisembowelLeadApproach, BMagic_DisembowelLeadPose,
     BMagic_DisembowelLeadWaitSlashes, BMagic_DisembowelLeadDim, BMagic_DisembowelLeadFade,
     BMagic_DisembowelLeadBrighten, Effect_End}
};
/* D_801EEC3C */
static const BMagicDisembowelShadowStepHandlers s_BMagicDisembowelShadowStepHandlers = {
    {BMagic_DisembowelShadowStart, BMagic_DisembowelShadowApproach, BMagic_DisembowelShadowEnd}
};

/* D_801EFEB8 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {
    BMagic_DisembowelLeadUpdate, BMagic_DisembowelShadowUpdate, BMagic_DisembowelSlashRun};

/* D_801EFEC4 */
u8 g_BMagicDisembowelSlashSheets[BMAGIC_DISEMBOWEL_SLASH_SHEET_COUNT] = {0, 1, 1, 2, 3, 4, 5, 5};
