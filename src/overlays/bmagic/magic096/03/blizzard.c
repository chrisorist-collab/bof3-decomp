#include "magic096_03.h"

#define BMAGIC_BLIZZARD_PAD_BYTES 16

typedef StepHandlers5 BMagicBlizzardShardStepHandlers;

static const BMagicBlizzardShardStepHandlers s_BMagicBlizzardShardStepHandlers;

#include "overlays/bmagic/shared/BMagic_DispatchMode.inc.c"

static void BMagic_BlizzardTargetCenter(void);
static void BMagic_DrawGlowRing(void);

/* func_801EEC84 */
MATCH void BMagic_BlizzardStart(void) {
    u16* dest;
    u16* src;
    u32  i;
    u32  slot;

    BMagic_BlizzardTargetCenter();
    Battle_ProjectRange();
    SELF(PartyMember)->facing      = g_BattleEffectBattler->facing;
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 8;
    SELF(PartyMember)->timer       = 0;
    SELF(PartyMember)->header.mode += 1;
    for (i = 0; i < BLIZZARD_SHARD_COUNT; i++) {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 76) & BYTE_MASK;
        g_BattleEffects[slot].target.party = SELF(PartyMember);
        g_BattleEffects[slot].arg.count    = g_BMagicBlizzardShardDelays[i] + 1;
        g_BattleEffects[slot].pick.variant = i;
        SELF(PartyMember)->param.timer += 1;
    }
    BMAGIC_POINT_AT_PALETTE_ROW(dest, src, i);
    do {
        *dest++ = *src++;
        i++;
    } while (i < AREA_PALETTE_COLORS);
    g_GfxPalettePending = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

/* func_801EEDD8 */
MATCH void BMagic_BlizzardHit(void) {
    u8 timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        Battle_ApplyDamageFlags(g_Battle.target_selector, 0x200);
        SELF(PartyMember)->header.mode = SELF(PartyMember)->header.mode + 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EEEA0 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_BlizzardShardSetMatrix(void);
static void BMagic_BlizzardShardDrawCrystal(void);
static void BMagic_BlizzardShardDrawFan(void);

/* func_801EEEE4 */
MATCH void BMagic_BlizzardShardUpdate(void) {
    BMagicBlizzardShardStepHandlers handlers = s_BMagicBlizzardShardStepHandlers;

    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        BMagic_BlizzardShardSetMatrix();
        BMagic_BlizzardShardDrawCrystal();
        PopMatrix();
        Effect_SetActorMatrix();
        BMagic_BlizzardShardDrawFan();
        BMagic_DrawGlowRing();
        PopMatrix();
    }
}

/* func_801EEFB8 */
MATCH static void BMagic_BlizzardShardStart(void) {
    u8 timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (!(timer & BYTE_MASK)) {
        SELF(PartyMember)->facing  = g_BattleEffectBattler->facing;
        SELF(PartyMember)->vars[0] = g_BMagicBlizzardShardOffsets[SELF(PartyMember)->pick.variant].x;
        SELF(PartyMember)->vars[1] = g_BMagicBlizzardShardOffsets[SELF(PartyMember)->pick.variant].y;
        Effect_RotatePosition(SELF(PartyMember));
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + SELF(PartyMember)->vars[0];
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + SELF(PartyMember)->vars[1];
        SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed;
        switch (SELF(PartyMember)->facing) {
            case 0:
                if (!(SELF(PartyMember)->pick.variant & 1)) {
                    SELF(PartyMember)->vars[3] = RANDOM_MASK(0xFF) + 0xE80;
                } else {
                    SELF(PartyMember)->vars[3] = RANDOM_MASK(0xFF) + 0x80;
                }
                SELF(PartyMember)->vars[4] = (RANDOM_MASK(0xFF) - 0x80) & ANGLE_MASK;
                if (!RANDOM_MASK(0xF)) {
                    SELF(PartyMember)->vars[3] = RANDOM_MASK(0xFF) - 0x80;
                }
                break;
            case 1:
                if (!(SELF(PartyMember)->pick.variant & 1)) {
                    SELF(PartyMember)->vars[4] = RANDOM_MASK(0xFF) + 0xE80;
                } else {
                    SELF(PartyMember)->vars[4] = RANDOM_MASK(0xFF) + 0x80;
                }
                SELF(PartyMember)->vars[3] = (RANDOM_MASK(0xFF) - 0x80) & ANGLE_MASK;
                if (!RANDOM_MASK(0xF)) {
                    SELF(PartyMember)->vars[4] = RANDOM_MASK(0xFF) - 0x80;
                }
                break;
            case 2:
                if (SELF(PartyMember)->pick.variant & 1) {
                    SELF(PartyMember)->vars[3] = RANDOM_MASK(0xFF) + 0xE80;
                } else {
                    SELF(PartyMember)->vars[3] = RANDOM_MASK(0xFF) + 0x80;
                }
                SELF(PartyMember)->vars[4] = (RANDOM_MASK(0xFF) - 0x80) & ANGLE_MASK;
                if (!RANDOM_MASK(0xF)) {
                    SELF(PartyMember)->vars[3] = RANDOM_MASK(0xFF) - 0x80;
                }
                break;
            case 3:
                if (SELF(PartyMember)->pick.variant & 1) {
                    SELF(PartyMember)->vars[4] = RANDOM_MASK(0xFF) + 0xE80;
                } else {
                    SELF(PartyMember)->vars[4] = RANDOM_MASK(0xFF) + 0x80;
                }
                SELF(PartyMember)->vars[3] = (RANDOM_MASK(0xFF) - 0x80) & ANGLE_MASK;
                if (!RANDOM_MASK(0xF)) {
                    SELF(PartyMember)->vars[4] = RANDOM_MASK(0xFF) - 0x80;
                }
                break;
        }
        SELF(PartyMember)->param.timer = 30 - g_BMagicBlizzardShardDelays[SELF(PartyMember)->pick.variant];
        SELF(PartyMember)->arg.count   = 0;
        SELF(PartyMember)->timer       = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF2CC */
MATCH static void BMagic_BlizzardShardGrow(void) {
    SELF(PartyMember)->arg.count += 2;
    SELF(PartyMember)->timer += 2;
    if (SELF(PartyMember)->arg.count == g_BMagicBlizzardShardGrowLimits[SELF(PartyMember)->pick.variant]) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountDownTickerAndStep.inc.c"

#include "overlays/bmagic/shared/Effect_CountDownTimerStep.inc.c"

#include "overlays/bmagic/shared/Effect_WaitThenEnd.inc.c"

/* func_801EF43C */
MATCH static void BMagic_BlizzardShardSetMatrix(void) {
    SVECTOR pos;
    SVECTOR rot;
    MATRIX  matrix;
    s32     flags;

    PushMatrix();
    setVector(&rot, SELF(PartyMember)->vars[3], SELF(PartyMember)->vars[4], 0);
    BMAGIC_PROJECT_ACTOR_MATRIX(SELF(PartyMember));
}

/* func_801EF4FC */
MATCH static void BMagic_BlizzardShardDrawCrystal(void) {
    POLY_FT3* tri;
    POLY_FT4* quad;
    s32       depth;
    s32       flag;
    s32       j;
    s32       tpage;
    s32       x;
    s32       y;

    g_ScratchPad.cells.halves[2] = SELF(PartyMember)->arg.count * 34;
    g_ScratchPad.cells.halves[3] = SELF(PartyMember)->arg.count * 24;
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->arg.count * 6;
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->arg.count * 9;
    for (j = 0; j < 4; j++) {
        if (j == 2) {
            continue;
        }
        g_ScratchPadVectors[0].vx = 0;
        g_ScratchPadVectors[0].vy = 0;
        g_ScratchPadVectors[0].vz = -g_ScratchPad.cells.halves[2];
        g_ScratchPadVectors[1].vx = FIXED_MUL(rsin(j << 10), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vy = FIXED_MUL(rcos(j << 10), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vz = -g_ScratchPad.cells.halves[3];
        g_ScratchPadVectors[2].vx = FIXED_MUL(rsin((j + 1) << 10), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[2].vy = FIXED_MUL(rcos((j + 1) << 10), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[2].vz = -g_ScratchPad.cells.halves[3];
        x                         = (g_ScratchPadVectors[1].vx << 9) + SELF(PartyMember)->pos.x.fixed;
        y                         = (g_ScratchPadVectors[1].vy << 9) + SELF(PartyMember)->pos.y.fixed;
        tpage                     = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
        Area_CellAddPrim(x, y, 0, sizeof(DR_MODE));
        tri = GFX_CURSOR(POLY_FT3);
        SetPolyFT3(tri);
        setTPage(tri, TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 832, 256);
        setClut(tri, 0, 506);
        setUV3(tri, j * 64 + 32, 64, j * 64, 96, (j + 1) * 64 - 1, 96);
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&tri->x0,
                      (s32*)&tri->x1, (s32*)&tri->x2, &depth, &flag);
        g_ScratchPad.cells.halves[7] = 128 - j * 16;
        setRGB0(tri, g_ScratchPad.cells.halves[7], g_ScratchPad.cells.halves[7], g_ScratchPad.cells.halves[7]);
        Area_CellAddPrim(x, y, 0, sizeof(POLY_FT3));
        setVector(&g_ScratchPadVectors[0], g_ScratchPadVectors[1].vx, g_ScratchPadVectors[1].vy,
                  g_ScratchPadVectors[1].vz);
        setVector(&g_ScratchPadVectors[1], g_ScratchPadVectors[2].vx, g_ScratchPadVectors[2].vy,
                  g_ScratchPadVectors[2].vz);
        setVector(&g_ScratchPadVectors[2], FIXED_MUL(rsin(j << 10), g_ScratchPad.cells.halves[1]),
                  FIXED_MUL(rcos(j << 10), g_ScratchPad.cells.halves[1]), 0);
        setVector(&g_ScratchPadVectors[3], FIXED_MUL(rsin((j + 1) << 10), g_ScratchPad.cells.halves[1]),
                  FIXED_MUL(rcos((j + 1) << 10), g_ScratchPad.cells.halves[1]), 0);
        x     = (g_ScratchPadVectors[2].vx << 9) + SELF(PartyMember)->pos.x.fixed;
        y     = (g_ScratchPadVectors[2].vy << 9) + SELF(PartyMember)->pos.y.fixed;
        tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
        Area_CellAddPrim(x, y, 0, sizeof(DR_MODE));
        quad = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(quad);
        setTPage(quad, TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 832, 256);
        setClut(quad, 0, 506);
        setUV4(quad, j * 64, 96, j * 64 + 152, 96, j * 64, 159, j * 64 + 152, 159);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&quad->x0, (s32*)&quad->x1, (s32*)&quad->x2, (s32*)&quad->x3,
                      &depth, &flag);
        setRGB0(quad, g_ScratchPad.cells.halves[7], g_ScratchPad.cells.halves[7], g_ScratchPad.cells.halves[7]);
        Area_CellAddPrim(x, y, 0, sizeof(POLY_FT4));
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* func_801EFB3C */
MATCH static void BMagic_BlizzardShardDrawFan(void) {
    POLY_G3* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->timer * 16 + 16;
    g_ScratchPad.cells.halves[5] = SELF(PartyMember)->timer * 8;
    g_ScratchPad.cells.halves[6] = SELF(PartyMember)->timer * 9;
    g_ScratchPad.cells.halves[7] = SELF(PartyMember)->timer * 7;
    setVector(&g_ScratchPadVectors[2], FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]),
              FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]), 0);
    g_ScratchPadVectors[1].vz = 0;
    g_ScratchPadVectors[0].vz = 0;
    for (i = 1; i <= 8; i++) {
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        GFX_STEP_TRIANGLE_FAN(i << 9, g_ScratchPad.cells.halves[0]);
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                      (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        setRGB0(prim, g_ScratchPad.cells.halves[7], g_ScratchPad.cells.halves[7], g_ScratchPad.cells.halves[5]);
        setRGB1(prim, g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[7], g_ScratchPad.cells.halves[6]);
        setRGB2(prim, g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[7], g_ScratchPad.cells.halves[6]);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G3));
    }
}

#define GLOW_RING_INNER g_ScratchPad.cells.halves[0]
#define GLOW_RING_OUTER g_ScratchPad.cells.halves[1]
#define GLOW_RING_RED   g_ScratchPad.cells.halves[6]
#define GLOW_RING_GREEN g_ScratchPad.cells.halves[7]

/* A ring of 8 additive quads around the effect position, from 16 times the effect timer (byte 0x0A) plus 16 out to plus 128, coloured at the inner edge and fading out. */
/* func_801EFDF4 */
MATCH static void BMagic_DrawGlowRing(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      i;

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256), NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    GLOW_RING_INNER           = SELF(PartyMember)->timer * 16 + 16;
    GLOW_RING_OUTER           = SELF(PartyMember)->timer * 16 + 0x80;
    GLOW_RING_RED             = SELF(PartyMember)->timer * 9;
    GLOW_RING_GREEN           = SELF(PartyMember)->timer * 7;
    g_ScratchPadVectors[1].vx = FIXED_MUL(rsin(0), GLOW_RING_OUTER);
    g_ScratchPadVectors[1].vy = FIXED_MUL(rcos(0), GLOW_RING_OUTER);
    g_ScratchPadVectors[3].vx = FIXED_MUL(rsin(0), GLOW_RING_INNER);
    g_ScratchPadVectors[3].vy = FIXED_MUL(rcos(0), GLOW_RING_INNER);
    g_ScratchPadVectors[2].vz = 0;
    g_ScratchPadVectors[1].vz = 0;
    g_ScratchPadVectors[0].vz = 0;
    for (i = 1; i <= 8; i++) {
        prim                      = GFX_BeginPolyG4(1);
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[1].vx = FIXED_MUL(rsin(i << 9), GLOW_RING_OUTER);
        g_ScratchPadVectors[1].vy = FIXED_MUL(rcos(i << 9), GLOW_RING_OUTER);
        g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx;
        g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy;
        g_ScratchPadVectors[3].vx = FIXED_MUL(rsin(i << 9), GLOW_RING_INNER);
        g_ScratchPadVectors[3].vy = FIXED_MUL(rcos(i << 9), GLOW_RING_INNER);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        setRGB0(prim, 1, 1, 1);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, GLOW_RING_RED, GLOW_RING_GREEN, GLOW_RING_RED);
        setRGB3(prim, GLOW_RING_RED, GLOW_RING_GREEN, GLOW_RING_RED);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G4));
    }
}

/* func_801F0164 */
MATCH static void BMagic_BlizzardTargetCenter(void) {
    u8 i;

    MAGIC096_SUM_X = MAGIC096_SUM_Y = MAGIC096_SUM_Z = MAGIC096_SUM_COUNT = 0;
    if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
        for (i = 0; i < 8; i++) {
            if (Battle_SlotIsBlocked((u8)(i + 3)) == 0) {
                MAGIC096_SUM_X += (g_BattleEnemyBattlers[i].pos.x.fixed >> 9) - AREA_CELL_ORIGIN;
                MAGIC096_SUM_Y += (g_BattleEnemyBattlers[i].pos.y.fixed >> 9) - AREA_CELL_ORIGIN;
                MAGIC096_SUM_Z += COORD_INT(g_BattleEnemyBattlers[i].pos.z);
                MAGIC096_SUM_COUNT += 1;
            }
        }
    } else {
        for (i = 0; i < PARTY_SLOT_COUNT; i++) {
            if (Battle_SlotIsBlocked(i) == 0) {
                MAGIC096_SUM_X += (g_Game.members[i].pos.x.fixed >> 9) - AREA_CELL_ORIGIN;
                MAGIC096_SUM_Y += (g_Game.members[i].pos.y.fixed >> 9) - AREA_CELL_ORIGIN;
                MAGIC096_SUM_Z += COORD_INT(g_Game.members[i].pos.z);
                MAGIC096_SUM_COUNT += 1;
            }
        }
    }
    SELF(PartyMember)->pos.x.fixed      = (Seam_SafeDiv(MAGIC096_SUM_X, MAGIC096_SUM_COUNT) + AREA_CELL_ORIGIN) << 9;
    SELF(PartyMember)->pos.y.fixed      = (Seam_SafeDiv(MAGIC096_SUM_Y, MAGIC096_SUM_COUNT) + AREA_CELL_ORIGIN) << 9;
    COORD_INT(SELF(PartyMember)->pos.z) = Seam_SafeDiv(MAGIC096_SUM_Z, MAGIC096_SUM_COUNT);
}

/* D_801EEC10 */
static const BMagicBlizzardShardStepHandlers s_BMagicBlizzardShardStepHandlers = {
    {BMagic_BlizzardShardStart, BMagic_BlizzardShardGrow, Effect_CountDownTickerAndStep, Effect_CountDownTimerStep,
     Effect_WaitThenEnd}
};

/* D_801F0408 */
Offset2 g_BMagicBlizzardShardOffsets[BMAGIC_BLIZZARD_SHARD_OFFSET_COUNT] = {
    {-131072, -65536 },
    {-131072, 65536  },
    {-65536,  -131072},
    {-65536,  131072 },
    {0,       -98304 },
    {0,       98304  },
    {0,       -196608},
    {0,       196608 },
    {65536,   -98304 },
    {65536,   98304  },
    {65536,   -163840},
    {65536,   163840 },
    {131072,  -131072},
    {131072,  131072 },
    {262144,  -65536 },
    {262144,  65536  }
};

/* D_801F0488 */
u8 g_BMagicBlizzardShardGrowLimits[BMAGIC_BLIZZARD_SHARD_GROW_LIMIT_COUNT] ALIGNED(4) = {
    0x0C, 0x0E, 0x0C, 0x0E, 0x0C, 0x0E, 0x0C, 0x0E, 0x0E, 0x10, 0x0E, 0x10, 0x0E, 0x10, 0x0E, 0x10};
u8 blizzard_data_2[BMAGIC_BLIZZARD_PAD_BYTES] ALIGNED(4) = {0x00, 0x04, 0x02, 0x06, 0x04, 0x08, 0x00, 0x04,
                                                            0x0C, 0x10, 0x08, 0x0C, 0x08, 0x0C, 0x0C, 0x10};
/* D_801F04A8 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_BlizzardShardUpdate};
