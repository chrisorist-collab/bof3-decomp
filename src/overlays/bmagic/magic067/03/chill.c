#define BMAGIC_EFFECT_MODE_COUNT 4

#include "hooks/viewport.h"
#include "overlays/bmagic/bmagic.h"

#define BMAGIC_CHILL_RAY_STEP_COUNT   4
#define BMAGIC_CHILL_FLASH_STEP_COUNT 6

typedef StepHandlers5 BMagicChillStepHandlers;

typedef StepHandlers3 BMagicChillEnemyStepHandlers;

static const BMagicChillStepHandlers      s_BMagicChillStepHandlers;
static const BMagicChillEnemyStepHandlers s_BMagicChillEnemyStepHandlers;
static Callback                           s_BMagicChillRayStepHandlers[BMAGIC_CHILL_RAY_STEP_COUNT];
static Callback                           s_BMagicChillFlashStepHandlers[BMAGIC_CHILL_FLASH_STEP_COUNT];

/* func_801EEC24 */
MATCH static void BMagic_ChillTask(void) {
    BMagicChillStepHandlers handlers;

    handlers = s_BMagicChillStepHandlers;
    SYS_DISPATCH_TASK(handlers.steps, mode, g_Self);
}

/* Starts the spell's effects and prepares the palette. */
/* func_801EEC94 */
MATCH static void BMagic_ChillStart(void) {
    Battler*     image;
    u32          effect_offset;
    void*        effect_slots;
    void*        effect_record;
    u8*          effects;
    PartyMember* work;
    u32          slot;
    u32          enemy;
    u16*         src;
    u16*         dest;
    u32          i;

    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0x18;
    SELF(PartyMember)->header.mode += 1;
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 0x13) & BYTE_MASK;
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    g_BattleEffects[slot].facing       = g_BattleEffectBattler->facing;
    SELF(PartyMember)->param.timer += 1;
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 0x13) & BYTE_MASK;
    work                               = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 1;
    g_BattleEffects[slot].target.party = work;
    SELF(PartyMember)->param.timer += 1;

    i    = 0;
    dest = g_AreaPaletteCopy[AREA_PALETTE_BMAGIC_ROW];
    src  = g_AreaPaletteArena[AREA_PALETTE_BMAGIC_ROW];
    for (; i < AREA_PALETTE_COLORS; i++) {
        dest[i] = src[i] | PSX_COLOR_STP_BIT;
    }
    BMAGIC_POINT_AT_PALETTE_ROW(dest, src, i);
    for (; i < 0x10; i++) {
        dest[0]    = src[0];
        dest[0x10] = src[0x10];
        dest++;
        src++;
    }
    g_GfxPalettePending = 1;
    if (g_Battle.encounter != BATTLE_ENC_RANDOM) {
        if (g_BattleEnemyBattlers[g_Battle.active_battler - BATTLE_PARTY_CHARACTERS_COUNT].voice_bank_offset == 0x29) {
            slot          = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 0x13) & BYTE_MASK;
            effect_offset = slot * sizeof(g_BattleEffects[0]);
            enemy         = g_Battle.active_battler - BATTLE_PARTY_CHARACTERS_COUNT;
            effect_slots  = g_BattleEffects;
            effects       = effect_slots;
            effect_record = effects + effect_offset;
            image         = effect_record;
            memcpy(image, &g_BattleEnemyBattlers[enemy], sizeof(*image));
            g_BattleEffects[slot].header.mode = 3;
            g_BattleEffects[slot].slot_mode   = 1;
            g_BattleEffects[slot].header.step = 0;
            g_BattleEffects[slot].effect_type = 0x13;
            g_BattleEffects[slot].arg.count   = 0;
        }
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountDownTimerCallSelector.inc.c"

/* func_801EEFA4 */
MATCH static void BMagic_ChillWaitChildren(void) {
    if (SELF(PartyMember)->param.timer == 0) {
        Battle_MarkDamaged(g_Battle.target_selector);
        SELF(PartyMember)->arg.count = 0x1E;
        SELF(PartyMember)->header.mode += 1;
    }
}

/* func_801EF010 */
MATCH static void BMagic_ChillSpawnMarks(void) {
    u8 slot;
    u8 count;
    u8 battler;
    u8 i;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (count == 0) {
        if (g_Battle.target_selector & 0x40) {
            for (i = 0; i < 8; i++) {
                battler = i + BATTLE_PARTY_CHARACTERS_COUNT;
                if (!Battle_SlotIsBlocked(battler)) {
                    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 0x13);
                    g_BattleEffects[slot].target.party = SELF(PartyMember);
                    g_BattleEffects[slot].header.mode  = 2;
                    g_BattleEffects[slot].sub.vars     = i;
                    g_BattleEffects[slot].pick.vars    = 5;
                    g_BattleEffects[slot].pos.x.fixed  = g_BattleEnemyBattlers[i].pos.x.fixed;
                    g_BattleEffects[slot].pos.y.fixed  = g_BattleEnemyBattlers[i].pos.y.fixed;
                    g_BattleEffects[slot].pos.z.fixed  = g_BattleEnemyBattlers[i].pos.z.fixed;
                    SELF(PartyMember)->param.timer += 1;
                }
            }
        } else {
            for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
                if (!Battle_SlotIsBlocked(i)) {
                    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 0x13);
                    g_BattleEffects[slot].target.party = SELF(PartyMember);
                    g_BattleEffects[slot].header.mode  = 2;
                    g_BattleEffects[slot].pick.vars    = 5;
                    g_BattleEffects[slot].sub.vars     = i;
                    g_BattleEffects[slot].pos.x.fixed  = g_Game.members[i].pos.x.fixed;
                    g_BattleEffects[slot].pos.y.fixed  = g_Game.members[i].pos.y.fixed;
                    g_BattleEffects[slot].pos.z.fixed  = g_Game.members[i].pos.z.fixed;
                    SELF(PartyMember)->param.timer += 1;
                }
            }
        }
        SELF(PartyMember)->header.mode += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StartOnZeroTick.inc.c"

/* func_801EF2D0 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void Effect_SetFacingMatrix(void);
static void BMagic_ChillRayDraw(void);
static void BMagic_ChillFlashDraw(void);

/* func_801EF314 */
MATCH static void BMagic_ChillRayRun(void) {
    SYS_DISPATCH_BYTE(s_BMagicChillRayStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0) {
        Effect_SetFacingMatrix();
        BMagic_ChillRayDraw();
        PopMatrix();
    }
}

/* func_801EF38C */
MATCH static void BMagic_ChillRayStart(void) {
    PartyMember* member;

    Battle_CenterCamera();
    SELF(PartyMember)->vars[0] = -0x40000;
    SELF(PartyMember)->vars[1] = 0;
    Effect_RotatePosition(SELF(PartyMember));
    SELF(PartyMember)->pos.x.fixed = g_AreaScrollTargetCoordX.fixed + SELF(PartyMember)->vars[0];
    SELF(PartyMember)->pos.y.fixed = g_AreaScrollTargetCoordY.fixed + SELF(PartyMember)->vars[1];
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    member                       = SELF(PartyMember);
    member->param.timer          = 52;
    member->vars[2]              = 0x2FFF;
    SELF(PartyMember)->arg.count = 0;
    SELF(PartyMember)->timer     = 16;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF44C */
MATCH static void BMagic_ChillRayGrow(void) {
    s32 count;
    u8  count_next;

    count = SELF(PartyMember)->param.timer + 1;
    count += SELF(PartyMember)->arg.count >> 6;
    SELF(PartyMember)->param.timer = count;
    if (g_FrameCount & 0x1) {
        SELF(PartyMember)->timer += 1;
    }
    count_next                   = SELF(PartyMember)->arg.count + 2;
    SELF(PartyMember)->arg.count = count_next;
    if ((count_next & BYTE_MASK) == 0xC0) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF4F4 */
MATCH static void BMagic_ChillRayHold(void) {
    s32 count;
    u8  count_next;

    count = SELF(PartyMember)->param.timer + 1;
    count += SELF(PartyMember)->arg.count >> 6;
    SELF(PartyMember)->param.timer = count;
    if (g_FrameCount & 0x1) {
        SELF(PartyMember)->timer -= 1;
    }
    count_next                   = SELF(PartyMember)->arg.count - 2;
    SELF(PartyMember)->arg.count = count_next;
    if ((count_next & BYTE_MASK) == 0x60) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_DriftFacing.inc.c"

/* func_801EF79C */
MATCH static void BMagic_ChillRayDraw(void) {
    POLY_GT4* prim;
    s32       depth;
    s32       flag;
    s32       i;
    s32       tpage;

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_FOREGROUND, tpage);
    g_ScratchPad.cells.halves[1] = 128;
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[2] = 512;
    g_ScratchPad.cells.halves[3] = SELF(PartyMember)->timer;
    g_ScratchPad.cells.halves[4] = (SELF(PartyMember)->param.timer & 0x3F) << 6;
    setVector(&g_ScratchPadVectors[0], FIXED_MUL(rsin(0x580), g_ScratchPad.cells.halves[2]),
              FIXED_MUL(rcos(0x580), g_ScratchPad.cells.halves[2]),
              FIXED_MUL(rsin(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[3]));
    setVector(&g_ScratchPadVectors[1], FIXED_MUL(rsin(0x280), g_ScratchPad.cells.halves[2]),
              FIXED_MUL(rcos(0x280), g_ScratchPad.cells.halves[2]),
              FIXED_MUL(rsin(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[3]));
    for (i = 1; i < g_ScratchPad.cells.halves[0]; i++) {
        prim = GFX_CURSOR(POLY_GT4);
        SetPolyGT4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        g_ScratchPad.cells.halves[2] = (i << 5) + 512;
        g_ScratchPad.cells.halves[4] = ((SELF(PartyMember)->param.timer + i) & 0x3F) << 6;
        g_ScratchPadVectors[2].vx    = g_ScratchPadVectors[0].vx;
        g_ScratchPadVectors[2].vy    = g_ScratchPadVectors[0].vy;
        g_ScratchPadVectors[2].vz    = g_ScratchPadVectors[0].vz;
        g_ScratchPadVectors[3].vx    = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[3].vy    = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[3].vz    = g_ScratchPadVectors[1].vz;
        setVector(&g_ScratchPadVectors[0], FIXED_MUL(rsin(0x580), g_ScratchPad.cells.halves[2]),
                  FIXED_MUL(rcos(0x580), g_ScratchPad.cells.halves[2]),
                  FIXED_MUL(rsin(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[3]));
        setVector(&g_ScratchPadVectors[1], FIXED_MUL(rsin(0x280), g_ScratchPad.cells.halves[2]),
                  FIXED_MUL(rcos(0x280), g_ScratchPad.cells.halves[2]),
                  FIXED_MUL(rsin(g_ScratchPad.cells.halves[4]), g_ScratchPad.cells.halves[3]));
        if (SELF(PartyMember)->header.step == 3) {
            g_ScratchPad.cells.halves[1] = (SELF(PartyMember)->arg.count - 48) / 3 * 8;
        }
        GFX_SET_RGB_ALL(prim, g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1]);
        if (i < 16) {
            setRGB0(prim, g_ScratchPad.cells.halves[1] / 16 * (i + 1), g_ScratchPad.cells.halves[1] / 16 * (i + 1),
                    g_ScratchPad.cells.halves[1] / 16 * (i + 1));
            setRGB1(prim, prim->r0, prim->g0, prim->b0);
            setRGB2(prim, g_ScratchPad.cells.halves[1] / 16 * i, g_ScratchPad.cells.halves[1] / 16 * i,
                    g_ScratchPad.cells.halves[1] / 16 * i);
            setRGB3(prim, prim->r2, prim->g2, prim->b2);
        }
        if (g_ScratchPad.cells.halves[0] - 8 < i) {
            g_ScratchPad.cells.halves[5] = g_ScratchPad.cells.halves[1];
            g_ScratchPad.cells.halves[1] = g_ScratchPad.cells.halves[1] / 8 * (g_ScratchPad.cells.halves[0] - i);
            setRGB0(prim, g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1]);
            setRGB1(prim, g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1]);
            g_ScratchPad.cells.halves[1] = g_ScratchPad.cells.halves[5] / 8 * (g_ScratchPad.cells.halves[0] - (i - 1));
            setRGB2(prim, g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1]);
            setRGB3(prim, g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1]);
        }
        prim->tpage                  = GetTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 832, 256);
        prim->clut                   = GetClut(0, 482);
        g_ScratchPad.cells.halves[7] = 252 - ((((g_FrameCount * 2) ^ 0xFFFF) + i) & 0x3F) * 3;
        setUV4(prim, 0, g_ScratchPad.cells.halves[7], 255, g_ScratchPad.cells.halves[7], 0,
               g_ScratchPad.cells.halves[7] + 3, 255, g_ScratchPad.cells.halves[7] + 3);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(POLY_GT4));
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_FOREGROUND, tpage);
}

/* func_801EFF24 */
MATCH static void BMagic_ChillFlashRun(void) {
    s_BMagicChillFlashStepHandlers[SELF(PartyMember)->header.step]();
    if (SELF(PartyMember)->header.flags != 0) {
        BMagic_ChillFlashDraw();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_ArmCounterNextStep.inc.c"

#include "overlays/bmagic/shared/Effect_CountUpAndStep.inc.c"

#include "overlays/bmagic/shared/Effect_CountDownAndStep.inc.c"

#include "overlays/bmagic/shared/Effect_TickOnTimerZero.inc.c"

/* func_801F00C4 */
MATCH static void BMagic_ChillFlashDraw(void) {
    POLY_G4* prim;

    GFX_AddDitheredDrawMode(BMAGIC_LAYER_FOREGROUND, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256));
    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    if (g_BattleEffectBattler->facing & 1) {
        setXYWH(prim, HOOK_VIEWPORT_LEFT(), 0, HOOK_VIEWPORT_WIDTH() - 1, 239);
    } else {
        setXY4(prim, HOOK_VIEWPORT_RIGHT() - 1, 0, HOOK_VIEWPORT_LEFT(), 0, HOOK_VIEWPORT_RIGHT() - 1, 239,
               HOOK_VIEWPORT_LEFT(), 239);
    }
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->arg.count * 8;
    setRGB0(prim, prim->r3 = g_ScratchPad.cells.halves[0], prim->g3 = g_ScratchPad.cells.halves[0],
            prim->b3 = g_ScratchPad.cells.halves[0]);
    setRGB1(prim, prim->r2 = g_ScratchPad.cells.halves[1], prim->g2 = g_ScratchPad.cells.halves[1],
            prim->b2 = g_ScratchPad.cells.halves[1]);
    GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(POLY_G4));
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_FOREGROUND, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256));
}

/* func_801F02A0 */
MATCH static void BMagic_ChillShardUpdate(void) {
    SYS_DISPATCH_TASK(s_BMagicChillFlashStepHandlers + 4, step, g_Self);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_QueueEntry.inc.c"

#include "overlays/bmagic/shared/Effect_TickOnZeroTick.inc.c"

/* func_801F038C */
MATCH static void BMagic_ChillEnemyRun(void) {
    BMagicChillEnemyStepHandlers handlers;

    handlers = s_BMagicChillEnemyStepHandlers;
    SYS_DISPATCH_TASK(handlers.steps, step, g_Self);
}

/* func_801F03EC */
MATCH static void BMagic_ChillEnemyStart(void) {
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0;
    Script_Select(3);
    SELF(PartyMember)->header.step++;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_AddActor.inc.c"

/* func_801F0498 */
MATCH static void Effect_End(void) {
    Effect_Reset();
}

/* D_801EEC04 */
static const BMagicChillStepHandlers s_BMagicChillStepHandlers = {
    {BMagic_ChillStart, Effect_CountDownTimerCallSelector, BMagic_ChillWaitChildren, BMagic_ChillSpawnMarks,
     Effect_StartOnZeroTick}
};
/* D_801EEC18 */
static const BMagicChillEnemyStepHandlers s_BMagicChillEnemyStepHandlers = {
    {BMagic_ChillEnemyStart, Effect_AddActor, Effect_End}
};

/* D_801F04B8 */
Callback        g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_ChillRayRun, BMagic_ChillFlashRun,
                                                                        BMagic_ChillShardUpdate, BMagic_ChillEnemyRun};
/* D_801F04C8 */
static Callback s_BMagicChillRayStepHandlers[BMAGIC_CHILL_RAY_STEP_COUNT] = {BMagic_ChillRayStart, BMagic_ChillRayGrow,
                                                                             BMagic_ChillRayHold, Effect_Drift};
/* D_801F04D8 */
static Callback s_BMagicChillFlashStepHandlers[BMAGIC_CHILL_FLASH_STEP_COUNT] = {
    Effect_ArmCounterNextStep, Effect_CountUpAndStep, Effect_CountDownAndStep,
    Effect_TickOnTimerZero,    Effect_QueueEntry,     Effect_TickOnZeroTick};
