#include "magic218_03.h"

static PORT(const) Callback s_BMagicAuraBreathDomeStepHandlers[BMAGIC_AURA_BREATH_DOME_STEP_COUNT];

/* func_801EEC5C */
static void BMagic_AuraBreathStart(void);
/* func_801EF70C */
static bool BMagic_AuraBreathInRadius(EnemyBattler* enemy);

/* func_801EEC04 */
MATCH static void BMagic_AuraBreathTask(void) {
    Callback handlers[BMAGIC_TASK_PAIR_COUNT] = {BMagic_AuraBreathStart, Effect_MarkDamagedOnZeroTick};

    SYS_DISPATCH_TASK(handlers, mode, g_Self);
}

/* func_801EEC5C */
MATCH static void BMagic_AuraBreathStart(void) {
    PartyMember* task;
    PartyMember* target;
    u16*         src;
    u16*         dest;
    u16          i;
    u32          slot;

    for (i = 0; i < 8; i++) {
        g_BMagicAuraBreathHitFlags[i] = 0;
    }
    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    task                      = SELF(PartyMember);
    WorldPos_Copy(&task->pos, &g_BattleEffectBattler->pos);
    task->param.timer = 0;
    SELF(PartyMember)->header.mode += 1;
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 103) & BYTE_MASK;
    target                             = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    g_BattleEffects[slot].arg.count    = 1;
    g_BattleEffects[slot].target.party = target;
    SELF(PartyMember)->param.timer += 1;
    BMAGIC_BRIGHTEN_PALETTE_ROW(dest, src, i);
    g_GfxPalettePending = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x00));
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EEE18 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_AuraBreathDomeDraw(void);

/* func_801EEE5C */
MATCH static void BMagic_AuraBreathDomeRun(void) {
    BMAGIC_DISPATCH_AND_DRAW(s_BMagicAuraBreathDomeStepHandlers, BMagic_AuraBreathDomeDraw);
}

/* func_801EEEE4 */
MATCH void BMagic_AuraBreathDomeStart(void) {
    PartyMember* src;
    PartyMember* dest;

    if (--SELF(PartyMember)->arg.count == 0) {
        src                          = g_BattleEffectBattler;
        dest                         = SELF(PartyMember);
        dest->pos.x.fixed            = src->pos.x.fixed;
        dest->pos.y.fixed            = src->pos.y.fixed;
        dest->pos.z                  = src->pos.z;
        dest->tint.rgb.r             = 0x10;
        SELF(PartyMember)->arg.count = 0x10;
        SELF(PartyMember)->timer     = 4;
        SELF(PartyMember)->header.step++;
    }
}

/* func_801EEF84 */
MATCH static void BMagic_AuraBreathDomeGrowHit(void) {
    s32 i;
    u8  slot;

    SELF(PartyMember)->arg.count += 2;
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->arg.count << 4;
    i                            = 0;
    do {
        if (g_BMagicAuraBreathHitFlags[i & BYTE_MASK] == 0) {
            slot = (i + BATTLE_PARTY_CHARACTERS_COUNT) & BYTE_MASK;
            if (!(Battle_SlotIsBlocked(slot) & BYTE_MASK)) {
                if (BMagic_AuraBreathInRadius(&g_BattleEnemyBattlers[i & BYTE_MASK]) != 0) {
                    if (g_Battle.active_battler != (i & BYTE_MASK) + BATTLE_PARTY_CHARACTERS_COUNT) {
                        g_BMagicAuraBreathHitFlags[i & BYTE_MASK] = -1;
                        Battle_ApplyDamageFlags(slot, 0x10);
                    }
                }
            }
        }
        i++;
    } while ((u32)(i & BYTE_MASK) < 8);
    if (g_FrameCount & 0x1) {
        if (SELF(PartyMember)->timer < 32) {
            SELF(PartyMember)->timer += 1;
        }
    }
    if (SELF(PartyMember)->arg.count == 96) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF0F0 */
MATCH void BMagic_AuraBreathDomeFade(void) {
    u8 count;
    u8 timer;

    if (g_FrameCount & 0x1) {
        timer = SELF(PartyMember)->timer;
        if (timer < 32U) {
            SELF(PartyMember)->timer = timer + 1;
        }
    }
    SELF(PartyMember)->arg.count += 1;
    count                         = SELF(PartyMember)->tint.rgb.r - 1;
    SELF(PartyMember)->tint.rgb.r = count;
    if ((count << 24) == 0) {
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* func_801EF250 */
MATCH static void BMagic_AuraBreathDomeDraw(void) {
    POLY_FT4* poly;
    s32       depth;
    s32       flag;
    s32       tpage;
    s32       x;
    s32       y;
    u8        ring;
    u8        i;
    s16       angle;

    g_ScratchPad.cells.halves[4] = (s8)SELF(PartyMember)->tint.rgb.r * 8;
    g_ScratchPad.cells.halves[5] = (s8)SELF(PartyMember)->tint.rgb.r * 8;
    g_ScratchPad.cells.halves[6] = (s8)SELF(PartyMember)->tint.rgb.r * 8;
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->timer * 16;
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->arg.count * 16;
    g_ScratchPadVectors[1].vz    = -FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]);
    for (ring = 1; ring < 9; ring++) {
        g_ScratchPad.cells.halves[2] = g_ScratchPad.cells.halves[1];
        g_ScratchPad.cells.halves[1] = g_ScratchPad.cells.halves[2] - 0x40;
        g_ScratchPadVectors[3].vx    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[2]);
        g_ScratchPadVectors[3].vy    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[2]);
        g_ScratchPadVectors[2].vz    = g_ScratchPadVectors[1].vz;
        g_ScratchPadVectors[3].vz    = g_ScratchPadVectors[1].vz;
        g_ScratchPadVectors[1].vx    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[1]);
        g_ScratchPadVectors[1].vy    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[1]);
        g_ScratchPadVectors[0].vz    = -FIXED_MUL(rsin(ring << 8), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vz    = g_ScratchPadVectors[0].vz;
        for (i = 1; i < 33; i++) {
            angle = i;
            angle &= 0x1F;
            g_ScratchPad.cells.halves[3] = angle << 7;
            g_ScratchPadVectors[0].vx    = g_ScratchPadVectors[1].vx;
            g_ScratchPadVectors[0].vy    = g_ScratchPadVectors[1].vy;
            g_ScratchPadVectors[1].vx    = FIXED_MUL(rsin(angle << 7), g_ScratchPad.cells.halves[1]);
            g_ScratchPadVectors[1].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[3]), g_ScratchPad.cells.halves[1]);
            g_ScratchPadVectors[2].vx    = g_ScratchPadVectors[3].vx;
            g_ScratchPadVectors[2].vy    = g_ScratchPadVectors[3].vy;
            g_ScratchPadVectors[3].vx    = FIXED_MUL(rsin(g_ScratchPad.cells.halves[3]), g_ScratchPad.cells.halves[2]);
            g_ScratchPadVectors[3].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[3]), g_ScratchPad.cells.halves[2]);
            x                            = (g_ScratchPadVectors[3].vx << 9) + SELF(PartyMember)->pos.x.fixed;
            y                            = (g_ScratchPadVectors[3].vy << 9) + SELF(PartyMember)->pos.y.fixed;
            tpage                        = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256);
            SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
            Area_CellAddPrim(x, y, 1, sizeof(DR_MODE));
            poly = GFX_CURSOR(POLY_FT4);
            SetPolyFT4(poly);
            PSX_SET_SEMI_TRANSPARENT(poly);
            poly->tpage = GetTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 0x340, 0x100);
            poly->clut  = GetClut(0, 0x1FA);
            setUV4(poly, ((i & 1) + (ring - 1) / 4 * 2) << 6, g_BMagicAuraBreathRingStarts[ring - 1],
                   (((i & 1) + (ring - 1) / 4 * 2) << 6) + 0x3F, g_BMagicAuraBreathRingStarts[ring - 1],
                   ((i & 1) + (ring - 1) / 4 * 2) << 6,
                   g_BMagicAuraBreathRingHeights[ring - 1] - 1 + g_BMagicAuraBreathRingStarts[ring - 1],
                   (((i & 1) + (ring - 1) / 4 * 2) << 6) + 0x3F,
                   g_BMagicAuraBreathRingHeights[ring - 1] - 1 + g_BMagicAuraBreathRingStarts[ring - 1]);
            RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                          &g_ScratchPadVectors[3], (s32*)&poly->x0, (s32*)&poly->x1, (s32*)&poly->x2, (s32*)&poly->x3,
                          &depth, &flag);
            setRGB0(poly, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
            Area_CellAddPrim(x, y, 1, sizeof(POLY_FT4));
        }
    }
}

/* func_801EF70C */
MATCH static bool BMagic_AuraBreathInRadius(EnemyBattler* enemy) {
    s32 dx;
    s32 dy;
    s32 horizontal;
    s32 radius;
    s32 record_y;

    dx         = (enemy->pos.x.fixed >> 9) - (SELF(PartyMember)->pos.x.fixed >> 9);
    record_y   = SELF(PartyMember)->pos.y.fixed >> 9;
    dy         = (enemy->pos.y.fixed >> 9) - record_y;
    horizontal = dx * dx + dy * dy;
    radius     = g_ScratchPad.cells.halves[0];
    record_y   = radius * radius;
    return horizontal <= record_y;
}

/* D_801EF770 */
PORT(const) Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_AuraBreathDomeRun};

/* D_801EF774 */
static PORT(const) Callback s_BMagicAuraBreathDomeStepHandlers[BMAGIC_AURA_BREATH_DOME_STEP_COUNT] = {
    BMagic_AuraBreathDomeStart, BMagic_AuraBreathDomeGrowHit, BMagic_AuraBreathDomeFade};

/* D_801EF780 */
u8 g_BMagicAuraBreathRingStarts[BMAGIC_AURA_BREATH_RING_START_COUNT] ALIGNED(4)   = {0x78, 0x30, 0x10, 0x00,
                                                                                     0x00, 0x10, 0x30, 0x78};
/* D_801EF788 */
u8 g_BMagicAuraBreathRingHeights[BMAGIC_AURA_BREATH_RING_HEIGHT_COUNT] ALIGNED(4) = {0x48, 0x48, 0x20, 0x10,
                                                                                     0x10, 0x20, 0x48, 0x48};
/* D_801EF790 */
s8 g_BMagicAuraBreathHitFlags[BMAGIC_AURA_BREATH_HIT_FLAG_COUNT] ALIGNED(4)       = {0, 0, 0, 0, 0, 0, 0, 0};
