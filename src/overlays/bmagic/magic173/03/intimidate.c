#include "magic173_03.h"

#define BMAGIC_INTIMIDATE_STREAK_STEP_COUNT 4
#define BMAGIC_INTIMIDATE_IMPACT_STEP_COUNT 4
#define BMAGIC_INTIMIDATE_PAD_BYTES         4

static PORT(const) Callback s_BMagicIntimidateStreakStepHandlers[BMAGIC_INTIMIDATE_STREAK_STEP_COUNT];
static PORT(const) Callback s_BMagicIntimidateImpactStepHandlers[BMAGIC_INTIMIDATE_IMPACT_STEP_COUNT];
static void BMagic_IntimidateInit(void);
static void BMagic_IntimidateDrawStreakNarrow(void);
static void BMagic_IntimidateDrawStreakWide(void);
static void Effect_RecordTrail(void);
static void Effect_ClearTrail(void);
static void BMagic_IntimidateDrawImpactBurst(void);

/* BMagic_IntimidateUpdate */
/* func_801EEC04 */
MATCH static void BMagic_IntimidateUpdate(void) {
    Callback handlers[BMAGIC_TASK_PAIR_COUNT] = {BMagic_IntimidateInit, Effect_MarkDamagedOnZeroTick};

    SYS_DISPATCH_TASK(handlers, mode, g_Self);
}

/* func_801EEC5C */
MATCH static void BMagic_IntimidateInit(void) {
    u32          i;
    u8           slot;
    PartyMember* task;
    PartyMember* work;
    u16*         src;
    u16*         dest;

    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    task                      = SELF(PartyMember);
    WorldPos_Copy(&task->pos, &g_BattleEffectBattler->pos);
    task->param.timer = 0;
    SELF(PartyMember)->header.mode += 1;
    for (i = 0; i < 2; i++) {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_INTIMIDATE);
        work                               = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = 0;
        g_BattleEffects[slot].pick.variant = i;
        g_BattleEffects[slot].target.party = work;
        SELF(PartyMember)->param.timer += 1;
    }
    BMAGIC_POINT_AT_PALETTE_ROW(dest, src, i);
    for (; i < AREA_PALETTE_COLORS; i++) {
        *dest++ = *src++;
    }
    g_GfxPalettePending = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x00));
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EEDF0 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EEE34 */
MATCH void BMagic_IntimidateStreakUpdate(void) {
    SYS_DISPATCH_BYTE(s_BMagicIntimidateStreakStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->pick.variant != 0) {
        if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
            BMagic_IntimidateDrawStreakNarrow();
        }
    } else {
        if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
            BMagic_IntimidateDrawStreakWide();
        }
    }
}

/* func_801EEEEC */
MATCH static void BMagic_IntimidateStreakPlace(void) {
    PartyMember* target;
    u8           battler_index;
    u8           type;
    PartyMember* member;

    target                    = g_Battle.selected_actor;
    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    battler_index             = g_Battle.active_battler;
    if (battler_index < BATTLE_PARTY_CHARACTERS_COUNT) {
        SELF(PartyMember)->vars[0] = 0x4000;
        SELF(PartyMember)->vars[1] = 0;
        SELF(PartyMember)->vars[2] = 0xC00000;
    } else {
        type = g_BattleEnemyBattlers[battler_index - BATTLE_PARTY_CHARACTERS_COUNT].enemy_id.byte.type;
        switch (type) {
            case 0x61:
                SELF(PartyMember)->vars[0] = 0x38000;
                SELF(PartyMember)->vars[1] = 0;
                SELF(PartyMember)->vars[2] = 0;
                break;
            case 0x6C:
                member = SELF(PartyMember);
                if (member->facing & 2) {
                    member->vars[0] = 0x20000;
                } else {
                    member->vars[0] = 0x30000;
                }
                member->vars[1] = 0;
                member->vars[2] = 0x800000;
                break;
            default:
                SELF(PartyMember)->vars[0] = 0x10000;
                SELF(PartyMember)->vars[1] = 0;
                SELF(PartyMember)->vars[2] = 0x800000;
                break;
        }
    }
    Effect_RotatePosition(SELF(PartyMember));
    SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + SELF(PartyMember)->vars[0];
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + SELF(PartyMember)->vars[1];
    SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed + SELF(PartyMember)->vars[2];
    SELF(PartyMember)->vars[0]     = ratan2(target->pos.x.fixed - SELF(PartyMember)->pos.x.fixed,
                                            target->pos.y.fixed - SELF(PartyMember)->pos.y.fixed);
    SELF(PartyMember)->vars[1]     = 0;
    Battle_ProjectRange();
    BMagic_Trail[SELF(PartyMember)->pick.variant][0].vx = SELF(PartyMember)->screen_x.value;
    BMagic_Trail[SELF(PartyMember)->pick.variant][0].vy = SELF(PartyMember)->screen_y.value;
    BMagic_Trail[SELF(PartyMember)->pick.variant][1].vx = SELF(PartyMember)->screen_x.value;
    BMagic_Trail[SELF(PartyMember)->pick.variant][1].vy = SELF(PartyMember)->screen_y.value;
    SELF(PartyMember)->param.timer                      = 0;
    SELF(PartyMember)->arg.count                        = 16;
    SELF(PartyMember)->timer                            = 1;
    SELF(PartyMember)->header.step++;
}

/* func_801EF148 */
MATCH static void BMagic_IntimidateStreakFly(void) {
    VECTOR       pos;
    PartyMember* target;
    PartyMember* battler;
    s32          diff;
    u32          slot;
    u8           count;

    count = SELF(PartyMember)->timer;
    if (count < 8) {
        SELF(PartyMember)->timer = count + 1;
    }
    target = g_Battle.selected_actor;
    setVector(&pos, (target->pos.x.fixed >> 9) - AREA_CELL_ORIGIN, (target->pos.y.fixed >> 9) - AREA_CELL_ORIGIN,
              (target->pos.z.fixed + 0x800000) >> 17);
    Battle_StepRangeToward(pos, 0xC0);
    SELF(PartyMember)->vars[1] = SELF(PartyMember)->vars[0];
    SELF(PartyMember)->vars[0] = ratan2(target->pos.x.fixed - SELF(PartyMember)->pos.x.fixed,
                                        target->pos.y.fixed - SELF(PartyMember)->pos.y.fixed);
    if (Battle_IsInRange((BattleRange*)target, 0x8000) != 0) {
        SELF(PartyMember)->pos.x.fixed = target->pos.x.fixed;
        SELF(PartyMember)->pos.y.fixed = target->pos.y.fixed;
        SELF(PartyMember)->header.step++;
    } else {
        diff = (SELF(PartyMember)->vars[1] & ANGLE_MASK) - (SELF(PartyMember)->vars[0] & ANGLE_MASK);
        SELF(PartyMember)->vars[1] = diff;
        if (diff < 0) {
            SELF(PartyMember)->vars[1] = ~diff + 1;
        }
        if ((u32)(SELF(PartyMember)->vars[1] - 0x601) < 0x3FF) {
            SELF(PartyMember)->pos.x.fixed = target->pos.x.fixed;
            SELF(PartyMember)->pos.y.fixed = target->pos.y.fixed;
            SELF(PartyMember)->header.step++;
        }
    }
    Battle_ProjectRange();
    Effect_RecordTrail();
    if (SELF(PartyMember)->header.step != 1 && SELF(PartyMember)->pick.variant == 0) {
        Battle_ApplyDamageFlags(g_Battle.target_selector, 0x10);
    }
    if (SELF(PartyMember)->header.step == 2) {
        slot    = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_INTIMIDATE) & BYTE_MASK;
        battler = g_BattleEffectBattler;
        g_BattleEffects[slot].header.mode  = 1;
        g_BattleEffects[slot].target.party = battler;
        COORD3_COPY(g_BattleEffects[slot].pos, SELF(PartyMember)->pos);
        g_BattleEffectBattler->param.timer++;
    }
}

/* func_801EF3D8 */
MATCH static void BMagic_IntimidateStreakSlide(void) {
    u8 timer;

    if (SELF(PartyMember)->timer < 8U) {
        SELF(PartyMember)->param.timer += 1;
        SELF(PartyMember)->timer += 1;
        Battle_ProjectRange();
        Effect_RecordTrail();
    }
    timer = SELF(PartyMember)->timer;
    if ((timer & BYTE_MASK) == 8) {
        SELF(PartyMember)->arg.count = timer;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF484 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_EndTrail.inc.c"

/* func_801EF4EC */
MATCH static void BMagic_IntimidateDrawStreakNarrow(void) {
    POLY_G4* prim;
    s32      tpage;
    s32      i;
    s32      next;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
    i = SELF(PartyMember)->param.timer;
    while (BMagic_Trail[SELF(PartyMember)->pick.variant][i].vx == -1) {
        i++;
    }
    g_ScratchPad.cells.halves[0] = 2;
    next                         = i + 1;
    g_ScratchPad.cells.halves[6] = BMagic_Trail[SELF(PartyMember)->pick.variant][i].vx;
    g_ScratchPad.cells.halves[7] = BMagic_Trail[SELF(PartyMember)->pick.variant][i].vy;
    g_ScratchPad.cells.halves[4] = BMagic_Trail[SELF(PartyMember)->pick.variant][next].vx;
    g_ScratchPad.cells.halves[5] = BMagic_Trail[SELF(PartyMember)->pick.variant][next].vy;
    g_ScratchPad.cells.halves[1] = ratan2(g_ScratchPad.cells.halves[4] - g_ScratchPad.cells.halves[6],
                                          g_ScratchPad.cells.halves[5] - g_ScratchPad.cells.halves[7]);
    g_ScratchPad.cells.halves[4] = BMagic_Trail[SELF(PartyMember)->pick.variant][i].vx;
    g_ScratchPad.cells.halves[5] = BMagic_Trail[SELF(PartyMember)->pick.variant][i].vy;
    for (i = next; i < SELF(PartyMember)->timer; i++) {
        g_ScratchPad.cells.halves[6] = g_ScratchPad.cells.halves[4];
        g_ScratchPad.cells.halves[7] = g_ScratchPad.cells.halves[5];
        g_ScratchPad.cells.halves[4] = BMagic_Trail[SELF(PartyMember)->pick.variant][i].vx;
        g_ScratchPad.cells.halves[5] = BMagic_Trail[SELF(PartyMember)->pick.variant][i].vy;
        prim                         = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        g_ScratchPad.cells.halves[2] = (g_ScratchPad.cells.halves[1] + ANGLE_90) & ANGLE_MASK;
        setXY0(
            prim,
            g_ScratchPad.cells.halves[6] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]),
            g_ScratchPad.cells.halves[7] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]));
        g_ScratchPad.cells.halves[2] = (g_ScratchPad.cells.halves[1] - ANGLE_90) & ANGLE_MASK;
        prim->x2 =
            g_ScratchPad.cells.halves[6] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        prim->y2 =
            g_ScratchPad.cells.halves[7] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        g_ScratchPad.cells.halves[1] = ratan2(g_ScratchPad.cells.halves[4] - g_ScratchPad.cells.halves[6],
                                              g_ScratchPad.cells.halves[5] - g_ScratchPad.cells.halves[7]);
        g_ScratchPad.cells.halves[2] = (g_ScratchPad.cells.halves[1] + ANGLE_90) & ANGLE_MASK;
        prim->x1 =
            g_ScratchPad.cells.halves[4] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        prim->y1 =
            g_ScratchPad.cells.halves[5] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        g_ScratchPad.cells.halves[2] = (g_ScratchPad.cells.halves[1] - ANGLE_90) & ANGLE_MASK;
        prim->x3 =
            g_ScratchPad.cells.halves[4] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        prim->y3 =
            g_ScratchPad.cells.halves[5] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        g_ScratchPad.cells.halves[3] = 0x61 - (i - 1) * 12;
        setRGB0(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], 1);
        setRGB2(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], 1);
        g_ScratchPad.cells.halves[3] = 0x61 - i * 12;
        setRGB1(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], 1);
        setRGB3(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], 1);
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G4));
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
}

/* func_801EFA34 */
MATCH static void BMagic_IntimidateDrawStreakWide(void) {
    POLY_G4* prim;
    s32      tpage;
    s32      i;
    s32      next;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
    g_ScratchPad.cells.halves[0] = 0xC;
    i                            = SELF(PartyMember)->param.timer;
    while (BMagic_Trail[SELF(PartyMember)->pick.variant][i].vx == -1) {
        i++;
    }
    next                         = i + 1;
    g_ScratchPad.cells.halves[6] = BMagic_Trail[SELF(PartyMember)->pick.variant][i].vx;
    g_ScratchPad.cells.halves[7] = BMagic_Trail[SELF(PartyMember)->pick.variant][i].vy;
    g_ScratchPad.cells.halves[4] = BMagic_Trail[SELF(PartyMember)->pick.variant][next].vx;
    g_ScratchPad.cells.halves[5] = BMagic_Trail[SELF(PartyMember)->pick.variant][next].vy;
    g_ScratchPad.cells.halves[1] = ratan2(g_ScratchPad.cells.halves[4] - g_ScratchPad.cells.halves[6],
                                          g_ScratchPad.cells.halves[5] - g_ScratchPad.cells.halves[7]);
    g_ScratchPad.cells.halves[4] = BMagic_Trail[SELF(PartyMember)->pick.variant][i].vx;
    g_ScratchPad.cells.halves[5] = BMagic_Trail[SELF(PartyMember)->pick.variant][i].vy;
    for (i = next; i < SELF(PartyMember)->timer; i++) {
        g_ScratchPad.cells.halves[6] = g_ScratchPad.cells.halves[4];
        g_ScratchPad.cells.halves[7] = g_ScratchPad.cells.halves[5];
        g_ScratchPad.cells.halves[4] = BMagic_Trail[SELF(PartyMember)->pick.variant][i].vx;
        g_ScratchPad.cells.halves[5] = BMagic_Trail[SELF(PartyMember)->pick.variant][i].vy;
        prim                         = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        g_ScratchPad.cells.halves[2] = (g_ScratchPad.cells.halves[1] + ANGLE_90) & ANGLE_MASK;
        setXY0(
            prim,
            g_ScratchPad.cells.halves[6] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]),
            g_ScratchPad.cells.halves[7] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]));
        prim->x2                     = g_ScratchPad.cells.halves[6];
        prim->y2                     = g_ScratchPad.cells.halves[7];
        g_ScratchPad.cells.halves[1] = ratan2(g_ScratchPad.cells.halves[4] - g_ScratchPad.cells.halves[6],
                                              g_ScratchPad.cells.halves[5] - g_ScratchPad.cells.halves[7]);
        g_ScratchPad.cells.halves[2] = (g_ScratchPad.cells.halves[1] + ANGLE_90) & ANGLE_MASK;
        prim->x1 =
            g_ScratchPad.cells.halves[4] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        prim->y1 =
            g_ScratchPad.cells.halves[5] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        prim->x3                     = g_ScratchPad.cells.halves[4];
        prim->y3                     = g_ScratchPad.cells.halves[5];
        g_ScratchPad.cells.halves[3] = 0x61 - (i - 1) * 12;
        setRGB0(prim, 1, 1, 1);
        setRGB2(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
        g_ScratchPad.cells.halves[3] = 0x61 - i * 12;
        setRGB1(prim, 1, 1, 1);
        setRGB3(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G4));
    }
    i = SELF(PartyMember)->param.timer;
    while (BMagic_Trail[SELF(PartyMember)->pick.variant][i].vx == -1) {
        i++;
    }
    next                         = i + 1;
    g_ScratchPad.cells.halves[6] = BMagic_Trail[SELF(PartyMember)->pick.variant][i].vx;
    g_ScratchPad.cells.halves[7] = BMagic_Trail[SELF(PartyMember)->pick.variant][i].vy;
    g_ScratchPad.cells.halves[4] = BMagic_Trail[SELF(PartyMember)->pick.variant][next].vx;
    g_ScratchPad.cells.halves[5] = BMagic_Trail[SELF(PartyMember)->pick.variant][next].vy;
    g_ScratchPad.cells.halves[1] = ratan2(g_ScratchPad.cells.halves[4] - g_ScratchPad.cells.halves[6],
                                          g_ScratchPad.cells.halves[5] - g_ScratchPad.cells.halves[7]);
    g_ScratchPad.cells.halves[4] = BMagic_Trail[SELF(PartyMember)->pick.variant][i].vx;
    g_ScratchPad.cells.halves[5] = BMagic_Trail[SELF(PartyMember)->pick.variant][i].vy;
    for (i = next; i < SELF(PartyMember)->timer; i++) {
        g_ScratchPad.cells.halves[6] = g_ScratchPad.cells.halves[4];
        g_ScratchPad.cells.halves[7] = g_ScratchPad.cells.halves[5];
        g_ScratchPad.cells.halves[4] = BMagic_Trail[SELF(PartyMember)->pick.variant][i].vx;
        g_ScratchPad.cells.halves[5] = BMagic_Trail[SELF(PartyMember)->pick.variant][i].vy;
        prim                         = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        g_ScratchPad.cells.halves[2] = (g_ScratchPad.cells.halves[1] - ANGLE_90) & ANGLE_MASK;
        setXY0(
            prim,
            g_ScratchPad.cells.halves[6] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]),
            g_ScratchPad.cells.halves[7] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]));
        prim->x2                     = g_ScratchPad.cells.halves[6];
        prim->y2                     = g_ScratchPad.cells.halves[7];
        g_ScratchPad.cells.halves[1] = ratan2(g_ScratchPad.cells.halves[4] - g_ScratchPad.cells.halves[6],
                                              g_ScratchPad.cells.halves[5] - g_ScratchPad.cells.halves[7]);
        g_ScratchPad.cells.halves[2] = (g_ScratchPad.cells.halves[1] - ANGLE_90) & ANGLE_MASK;
        prim->x1 =
            g_ScratchPad.cells.halves[4] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        prim->y1 =
            g_ScratchPad.cells.halves[5] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        prim->x3                     = g_ScratchPad.cells.halves[4];
        prim->y3                     = g_ScratchPad.cells.halves[5];
        g_ScratchPad.cells.halves[3] = 0x81 - ((i - 1) << 4);
        setRGB0(prim, 1, 1, 1);
        setRGB2(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
        g_ScratchPad.cells.halves[3] = 0x81 - (i << 4);
        setRGB1(prim, 1, 1, 1);
        setRGB3(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G4));
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
}

/* func_801F02B0 */
/* func_801F03A0 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_Trail.inc.c"

/* func_801F03A0 */

/* func_801F0488 */
MATCH void BMagic_IntimidateImpactUpdate(void) {
    g_Scripts = BMAGIC_SCRIPT_TABLE;
    SYS_DISPATCH_BYTE(s_BMagicIntimidateImpactStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0) {
        Battle_ProjectRange();
        BMagic_IntimidateDrawImpactBurst();
        if (SELF(PartyMember)->header.step < 3) {
            Area_AddGridActor();
        }
    }
    g_Scripts = AREA_SCRIPT_TABLE;
}

/* func_801F0540 */
MATCH static void BMagic_IntimidateImpactPlace(void) {
    SELF(PartyMember)->sheet_page           = 0x1D;
    SELF(PartyMember)->sheet_row            = 0;
    SELF(PartyMember)->clut_select          = 0xA0;
    SELF(PartyMember)->palette_8bit         = 0;
    SELF(PartyMember)->active_flags         = 4;
    SELF(PartyMember)->tint.rgb.r           = 0;
    SELF(PartyMember)->tint.rgb.g           = 0;
    SELF(PartyMember)->tint.rgb.b           = 0;
    SELF(PartyMember)->tint.rgb.flags       = 0;
    SELF(PartyMember)->mirror               = 0;
    SELF(PartyMember)->draw_layer           = 3;
    SELF(PartyMember)->script_section.value = 0;
    SELF(PartyMember)->rotation             = 1;
    Script_Select(0U);
    SELF(PartyMember)->arg.count = 0;
    SELF(PartyMember)->header.step += 1;
}

/* func_801F0648 */
MATCH static void BMagic_IntimidateImpactRise(void) {
    u8 timer;

    Script_AnimStepOnce();
    timer                        = SELF(PartyMember)->arg.count + 4;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 16) {
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    }
}

/* func_801F06B0 */
MATCH static void BMagic_IntimidateImpactPlay(void) {
    Script_AnimStepOnce();
    if (Script_AnimStepOnce() != 0u) {
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_TickOnTimerZero.inc.c"

/* func_801F075C */
MATCH static void BMagic_IntimidateDrawImpactBurst(void) {
    POLY_G3* prim;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
    g_ScratchPad.cells.halves[0] = RANDOM_MASK(3) + 28;
    g_ScratchPad.cells.halves[3] = SELF(PartyMember)->arg.count * 6;
    for (i = 0; i < 8; i++) {
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY3(prim, SELF(PartyMember)->screen_x.value, SELF(PartyMember)->screen_y.value,
               SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(i << 9), g_ScratchPad.cells.halves[0]),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(i << 9), g_ScratchPad.cells.halves[0]),
               SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin((i + 1) << 9), g_ScratchPad.cells.halves[0]),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos((i + 1) << 9), g_ScratchPad.cells.halves[0]));
        setRGB0(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, 1, 1, 1);
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G3));
    }
}

u8 intimidate_data[BMAGIC_INTIMIDATE_PAD_BYTES] ALIGNED(4) = {0x02, 0x00, 0x06, 0x00};
/* D_801F0988 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_IntimidateStreakUpdate,
                                                                            (Callback)BMagic_IntimidateImpactUpdate};

/* D_801F0990 */
static PORT(const) Callback s_BMagicIntimidateStreakStepHandlers[BMAGIC_INTIMIDATE_STREAK_STEP_COUNT] = {
    BMagic_IntimidateStreakPlace, BMagic_IntimidateStreakFly, BMagic_IntimidateStreakSlide, Effect_EndTrail};
/* D_801F09A0 */
static PORT(const) Callback s_BMagicIntimidateImpactStepHandlers[BMAGIC_INTIMIDATE_IMPACT_STEP_COUNT] = {
    BMagic_IntimidateImpactPlace, BMagic_IntimidateImpactRise, BMagic_IntimidateImpactPlay, Effect_TickOnTimerZero};

/* D_801F09B0 */
BMagicTrailPoint BMagic_Trail[BMAGIC_TRAIL_ROW_COUNT][BMAGIC_TRAIL_COL_COUNT] = {0};
