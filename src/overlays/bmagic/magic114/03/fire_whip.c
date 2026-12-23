#include "magic114_03.h"

#define BMAGIC_MAGIC114_VALUE_COUNT      8
#define BMAGIC_FIRE_WHIP_BEAM_STEP_COUNT 5

static void BMagic_FireWhipDrawRing(void);
static PORT(const) Callback s_BMagicFireWhipBeamStepHandlers[BMAGIC_FIRE_WHIP_BEAM_STEP_COUNT];

/* func_801EEC44 */
MATCH void BMagic_FireWhipTask(void) {
    Callback handlers[BMAGIC_BATTLER_MODE_COUNT];
    s32      tpage;

    memcpy(handlers, g_BMagicFireWhipModeHandlers, sizeof(handlers));
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.mode != 0) {
        BMagic_FireWhipDrawRing();
    }
    SYS_DISPATCH_BYTE(handlers, SELF(PartyMember)->header.mode);
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
}

/* func_801EEDA0 */
MATCH void BMagic_FireWhipStart(void) {
    PartyMember* work;
    PartyMember* battler;
    u16*         dest;
    u16*         src;
    u16*         row_dest;
    u16*         row_src;
    u32          i;

    i        = 0;
    dest     = g_AreaPaletteCopy[26];
    src      = g_AreaPaletteArena[26];
    row_dest = g_AreaPaletteCopy[2];
    row_src  = g_AreaPaletteArena[2];
    for (; i < AREA_PALETTE_COLORS; i++) {
        *row_dest = *row_src++ | PSX_COLOR_STP_BIT;
        *dest     = *src++;
        row_dest += 1;
        dest += 1;
    }
    g_GfxPalettePending = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    work                      = SELF(PartyMember);
    battler                   = g_BattleEffectBattler;
    COORD3_COPY(work->pos, battler->pos);
    work->timer = 0;
    SELF(PartyMember)->header.mode += 1;
}

/* func_801EEE84 */
MATCH void BMagic_FireWhipWaitTimer(void) {
    u8 count;

    count                    = SELF(PartyMember)->timer + 1;
    SELF(PartyMember)->timer = count;
    if ((count & BYTE_MASK) >= 0x21U) {
        SELF(PartyMember)->header.mode += 1;
        SELF(PartyMember)->arg.count = 0;
    }
}

/* func_801EEEE4 */
MATCH void BMagic_FireWhipWaitCount(void) {
    u8 count;

    count                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = count;
    if ((count & BYTE_MASK) >= 0x21U) {
        SELF(PartyMember)->header.mode += 1;
        SELF(PartyMember)->arg.count = 0;
    }
}

/* func_801EEF44 */
MATCH void BMagic_FireWhipLaunch(void) {
    u8  count;
    u32 slot;

    count                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = count;
    if ((count & BYTE_MASK) < 0x20U) {
        return;
    }
    SELF(PartyMember)->header.mode += 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x01));
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 7) & BYTE_MASK;
    g_BattleEffects[slot].header.mode  = 0;
    g_BattleEffects[slot].facing       = g_BattleEffectBattler->facing;
    g_BattleEffects[slot].target.party = g_BattleEffectBattler;
}

/* func_801EEFFC */
MATCH void BMagic_FireWhipRaysHold(void) {
    u8 count;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        SELF(PartyMember)->header.mode += 1;
        return;
    }
    BMagic_FireWhipDrawRays();
}

/* func_801EF060 */
MATCH void BMagic_FireWhipCountdown(void) {
    u8 count;

    count                    = SELF(PartyMember)->timer - 1;
    SELF(PartyMember)->timer = count;
    if (!(count & BYTE_MASK)) {
        SELF(PartyMember)->header.mode += 1;
        SELF(PartyMember)->arg.count = 0x40;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_WaitThenDamage.inc.c"

/* func_801EF128 */
MATCH static void BMagic_FireWhipDrawRing(void) {
    s32 values[BMAGIC_MAGIC114_VALUE_COUNT];
    s32 pos_x;
    s32 pos_y;
    u8* prim;
    u32 i;
    u32 row;

    BMagic_FireWhipSetModelMatrix();
    prim = g_GfxPrimCursor;
    i    = 0;
    do {
        row                        = i & 3;
        SELF(PartyMember)->vars[0] = g_BMagicFireWhipDirs[row].x * SELF(PartyMember)->timer;
        SELF(PartyMember)->vars[1] = g_BMagicFireWhipDirs[row].y * SELF(PartyMember)->timer;
        Effect_RotatePosition(SELF(PartyMember));
        SELF(PartyMember)->pos.x.fixed = SELF(PartyMember)->vars[0];
        SELF(PartyMember)->pos.y.fixed = SELF(PartyMember)->vars[1];
        SELF(PartyMember)->vars[0]     = g_BMagicFireWhipDirs[row + 1].x * SELF(PartyMember)->timer;
        SELF(PartyMember)->vars[1]     = g_BMagicFireWhipDirs[row + 1].y * SELF(PartyMember)->timer;
        Effect_RotatePosition(SELF(PartyMember));
        SELF(PartyMember)->param.timer = i;
        BMagic_FireWhipDrawTriangle(values);
        i++;
    } while (i < 8);
    pos_x = g_BattleEffectBattler->pos.x.fixed;
    pos_y = g_BattleEffectBattler->pos.y.fixed;
    Battle_CellAddPrims(pos_x, pos_y, values, prim, 8, sizeof(POLY_G3), 2);
    PopMatrix();
}

/* One segment of the fan. */
/* func_801EF280 */
MATCH void BMagic_FireWhipDrawTriangle(s32* values) {
    POLY_G3* prim;
    s32      p;
    s32      flag;
    u32      frame;
    u32      phase;

    prim = GFX_CURSOR(POLY_G3);
    SetPolyG3(prim);

    setVector(&g_ScratchPadVectors[0], SELF(PartyMember)->pos.x.fixed >> 9, SELF(PartyMember)->pos.y.fixed >> 9, 0);
    setVector(&g_ScratchPadVectors[1], SELF(PartyMember)->vars[0] >> 9, SELF(PartyMember)->vars[1] >> 9, 0);
    g_ScratchPadVectors[2].vx = 0;
    g_ScratchPadVectors[2].vy = 0;
    if (SELF(PartyMember)->param.timer < 4) {
        g_ScratchPadVectors[2].vz = SELF(PartyMember)->timer * 3;
    } else {
        g_ScratchPadVectors[2].vz = -(SELF(PartyMember)->timer * 6) / 2;
    }

    values[SELF(PartyMember)->param.timer] =
        RotAverage3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                    (s32*)&prim->x1, (s32*)&prim->x2, &p, &flag);

    switch (SELF(PartyMember)->param.timer) {
        case 0:
        case 2:
            setRGB0(prim, 0x36, 0x36, 0xB0);
            setRGB1(prim, 0x36, 0x36, 0xB0);
            setRGB2(prim, 0x36, 0x36, 0xC0);
            break;
        case 1:
        case 3:
            setRGB0(prim, 0x40, 0x40, 0xC0);
            setRGB1(prim, 0x40, 0x40, 0xC0);
            setRGB2(prim, 0x40, 0x40, 0xC0);
            break;
        case 4:
        case 6:
            setRGB0(prim, 0x46, 0x46, 0xB0);
            setRGB1(prim, 0x46, 0x46, 0xB0);
            setRGB2(prim, 0x46, 0x46, 0xC0);
            break;
        case 5:
        case 7:
            setRGB0(prim, 0x50, 0x50, 0xC0);
            setRGB1(prim, 0x50, 0x50, 0xC0);
            setRGB2(prim, 0x50, 0x50, 0xC0);
            break;
    }

    if (SELF(PartyMember)->header.mode == 2) {
        frame = g_FrameCount;
        if ((frame & 0x18) == 0 && SELF(PartyMember)->param.timer >= 4) {
            phase = frame & 6;
            if ((SELF(PartyMember)->param.timer & 3) == phase >> 1) {
                setRGB0(prim, 0x80, 0x80, 0xC0);
                setRGB1(prim, 0x80, 0x80, 0xC0);
                setRGB2(prim, 0x80, 0x80, 0xC0);
            }
        }
    }

    if (SELF(PartyMember)->header.mode == 3 || SELF(PartyMember)->header.mode == 4) {
        switch (SELF(PartyMember)->param.timer) {
            case 1:
                setRGB1(prim, SELF(PartyMember)->arg.count * 5 + 0x40, SELF(PartyMember)->arg.count * 4 + 0x40,
                        0xC0 - SELF(PartyMember)->arg.count * 2);
                break;
            case 2:
                setRGB0(prim, SELF(PartyMember)->arg.count * 5 + 0x36, SELF(PartyMember)->arg.count * 4 + 0x36,
                        0xB0 - SELF(PartyMember)->arg.count);
                break;
            case 5:
                setRGB1(prim, SELF(PartyMember)->arg.count * 4 + 0x50, SELF(PartyMember)->arg.count * 3 + 0x50,
                        0xC0 - SELF(PartyMember)->arg.count * 2);
                break;
            case 6:
                setRGB0(prim, SELF(PartyMember)->arg.count * 4 + 0x46, SELF(PartyMember)->arg.count * 3 + 0x46,
                        0xB0 - SELF(PartyMember)->arg.count);
                break;
        }
    }

    g_GfxPrimCursor += sizeof(POLY_G3);
}

/* func_801EF6A8 */
MATCH void BMagic_FireWhipSetModelMatrix(void) {
    PartyMember* src;
    SVECTOR      pos;
    SVECTOR      rot;
    MATRIX       matrix;
    s32          flags;

    PushMatrix();
    setVector(&rot, 0, 0, ((SELF(PartyMember)->timer & 0x1F) - 2) << 7);
    src = (PartyMember*)g_BattleEffectBattler;
    setVector(&pos, (src->pos.x.fixed >> 9) - AREA_CELL_ORIGIN, (src->pos.y.fixed >> 9) - AREA_CELL_ORIGIN,
              -(COORD_INT(src->pos.z) + 0x200) / 2);
    RotTransMatrix(&pos, matrix, &flags);
    Camera_SetModelMatrix(&rot, &matrix);
}

/* func_801EF774 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_FireWhipDrawTrail(void);
static void BMagic_FireWhipDrawBeamGlow(void);
static void BMagic_FireWhipDrawBeamBehind(s32 semi);
static void BMagic_FireWhipDrawBeamOver(void);

/* func_801EF7B8 */
MATCH static void BMagic_FireWhipSparkUpdate(void) {
    SYS_DISPATCH_TASK((g_BMagicEffectModeHandlers + 3), step, g_Self);
}

/* func_801EF7FC */
MATCH static void BMagic_FireWhipTrailStart(void) {
    PartyMember* work;

    Battle_CenterCamera();
    SELF(PartyMember)->vars[2] = COORD_INT(SELF(PartyMember)->pos.z);
    SELF(PartyMember)->vars[0] = g_BMagicFireWhipDirs[2].x * 32;
    SELF(PartyMember)->vars[1] = g_BMagicFireWhipDirs[2].y * 32;
    Effect_RotatePosition(SELF(PartyMember));
    SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + SELF(PartyMember)->vars[0];
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + SELF(PartyMember)->vars[1];
    work                           = SELF(PartyMember);
    COORD_INT(work->pos.z)         = COORD_INT(g_BattleEffectBattler->pos.z) + 0x200;
    work->timer                    = 0;
    work->arg.count                = 0;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF8C0 */
MATCH static void BMagic_FireWhipTrailSpawn(void) {
    u8 slot;
    u8 count;

    BMagic_FireWhipDrawTrail();
    slot                                   = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 7);
    g_BattleEffects[slot].target.party     = g_BattleEffectBattler;
    g_BattleEffects[slot].header.mode      = 2;
    g_BattleEffects[slot].facing           = g_BattleEffectBattler->facing;
    g_BattleEffects[slot].pos.x.fixed      = g_AreaScrollTargetX + SELF(PartyMember)->vars[0];
    g_BattleEffects[slot].pos.y.fixed      = g_AreaScrollTargetY + SELF(PartyMember)->vars[1];
    COORD_INT(g_BattleEffects[slot].pos.z) = SELF(PartyMember)->vars[2];
    if (SELF(PartyMember)->arg.count == 0) {
        slot                                   = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 7);
        g_BattleEffects[slot].header.mode      = 1;
        g_BattleEffects[slot].target.party     = g_BattleEffectBattler;
        g_BattleEffects[slot].facing           = SELF(PartyMember)->facing;
        g_BattleEffects[slot].vars[0]          = SELF(PartyMember)->vars[0];
        g_BattleEffects[slot].vars[1]          = SELF(PartyMember)->vars[1];
        COORD_INT(g_BattleEffects[slot].pos.z) = SELF(PartyMember)->vars[2];
        g_BattleEffects[slot].arg.count        = 0x10;
        g_BattleEffects[slot].param.timer      = 0;
    }
    count                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = count;
    if (count >= 13) {
        Effect_Reset();
    }
}

/* func_801EFA80 */
MATCH static void BMagic_FireWhipDrawTrail(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    u32      frame;
    u32      phase;
    s32      x;
    s32      y;
    s32      tpage;

    SELF(PartyMember)->vars[0] = 0x28000;
    SELF(PartyMember)->vars[1] = 0xA0000 - (SELF(PartyMember)->arg.count << 17);
    Effect_RotatePosition(SELF(PartyMember));
    x     = g_AreaScrollTargetX + SELF(PartyMember)->vars[0];
    y     = g_AreaScrollTargetY + SELF(PartyMember)->vars[1];
    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(x, y, 0, sizeof(DR_MODE));
    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    SELF(PartyMember)->vars[0] = 0;
    SELF(PartyMember)->vars[1] = -0x1000;
    Effect_RotatePosition(SELF(PartyMember));
    setVector(&g_ScratchPadVectors[0],
              ((SELF(PartyMember)->pos.x.fixed + SELF(PartyMember)->vars[0]) >> 9) - AREA_CELL_ORIGIN,
              ((SELF(PartyMember)->pos.y.fixed + SELF(PartyMember)->vars[1]) >> 9) - AREA_CELL_ORIGIN,
              -COORD_INT(SELF(PartyMember)->pos.z) / 2);
    SELF(PartyMember)->vars[0] = 0;
    SELF(PartyMember)->vars[1] = 0x1000;
    Effect_RotatePosition(SELF(PartyMember));
    setVector(&g_ScratchPadVectors[1],
              ((SELF(PartyMember)->pos.x.fixed + SELF(PartyMember)->vars[0]) >> 9) - AREA_CELL_ORIGIN,
              ((SELF(PartyMember)->pos.y.fixed + SELF(PartyMember)->vars[1]) >> 9) - AREA_CELL_ORIGIN,
              -COORD_INT(SELF(PartyMember)->pos.z) / 2);
    SELF(PartyMember)->vars[1] = 0xA8000 - ((SELF(PartyMember)->arg.count * 3) << 15);
    SELF(PartyMember)->vars[0] = 0x28000;
    Effect_RotatePosition(SELF(PartyMember));
    setVector(&g_ScratchPadVectors[3], ((g_AreaScrollTargetX + SELF(PartyMember)->vars[0]) >> 9) - AREA_CELL_ORIGIN,
              ((g_AreaScrollTargetY + SELF(PartyMember)->vars[1]) >> 9) - AREA_CELL_ORIGIN,
              -SELF(PartyMember)->vars[2] / 2);
    setVector(&g_ScratchPadVectors[2], (x >> 9) - AREA_CELL_ORIGIN, (y >> 9) - AREA_CELL_ORIGIN,
              -SELF(PartyMember)->vars[2] / 2);
    RotAverage4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3],
                (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &depth, &flag);
    setRGB0(prim, 16, 1, 1);
    setRGB1(prim, 16, 1, 1);
    setRGB2(prim, 224, 64, 64);
    setRGB3(prim, 1, 1, 1);
    Area_CellAddPrim(x, y, 0, sizeof(POLY_G4));
}

/* func_801EFDD8 */
MATCH static void BMagic_FireWhipBeamTask(void) {
    SYS_DISPATCH_BYTE(s_BMagicFireWhipBeamStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        BMagic_FireWhipDrawBeamGlow();
        BMagic_FireWhipDrawBeamBehind(SELF(PartyMember)->param.timer);
        BMagic_FireWhipDrawBeamOver();
    }
}

/* func_801EFE70 */
MATCH static void BMagic_FireWhipBeamLaunch(void) {
    PartyMember* timer_task;
    PartyMember* position_task;
    PartyMember* clear_task;
    u8           timer;
    s32          x;
    s32          x_offset;
    s32          y;
    s32          y_offset;

    timer_task            = SELF(PartyMember);
    timer                 = timer_task->arg.count - 1;
    timer_task->arg.count = timer;
    if (timer == 0) {
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 2));
        position_task                = SELF(PartyMember);
        x                            = g_AreaScrollTargetCoordX.fixed;
        x_offset                     = position_task->vars[0];
        position_task->pos.x.fixed   = x + x_offset;
        y                            = g_AreaScrollTargetCoordY.fixed;
        y_offset                     = position_task->vars[1];
        position_task->param.timer   = 0;
        position_task->pos.y.fixed   = y + y_offset;
        SELF(PartyMember)->arg.count = 16;
        clear_task                   = SELF(PartyMember);
        clear_task->vars[2]          = 0;
        clear_task->vars[5]          = 0;
        clear_task->header.step      = clear_task->header.step + 1;
    }
}

/* func_801EFF1C */
MATCH static void BMagic_ApplyDamageFlags(void) {
    s32 phase;

    SELF(PartyMember)->vars[5] -= 5;
    if (SELF(PartyMember)->vars[2] == 0x30) {
        Battle_ApplyDamageFlags(g_Battle.target_selector, 0x10U);
    }
    phase                      = SELF(PartyMember)->vars[2] + 2;
    SELF(PartyMember)->vars[2] = phase;
    if (phase == 0xC0) {
        SELF(PartyMember)->param.timer = 1;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EFFB0 */
MATCH static void BMagic_FireWhipBeamFade(void) {
    PartyMember* member = SELF(PartyMember);
    u8           timer  = member->arg.count - 1;
    member->arg.count   = timer;
    member->vars[5] -= 5;
    member->vars[2] += 2;
    if (timer == 0) {
        Effect_Reset();
    }
}

/* func_801F0004 */
MATCH static void BMagic_FireWhipDrawBeamOver(void) {
    POLY_FT4* prim;
    s32       depth;
    s32       flag;
    s32       i;
    s32       tpage;
    s32       left;
    s32       x;
    s32       y;

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
    SELF(PartyMember)->vars[0] = 0x80000;
    SELF(PartyMember)->vars[1] = 0;
    Effect_RotatePosition(SELF(PartyMember));
    x = SELF(PartyMember)->pos.x.fixed + SELF(PartyMember)->vars[0];
    y = SELF(PartyMember)->pos.y.fixed + SELF(PartyMember)->vars[1];
    setVector(&g_ScratchPadVectors[2], (x >> 9) - AREA_CELL_ORIGIN, (y >> 9) - AREA_CELL_ORIGIN,
              -COORD_INT(SELF(PartyMember)->pos.z) / 2);
    SELF(PartyMember)->vars[0] = -0x30000;
    SELF(PartyMember)->vars[1] = 0;
    Effect_RotatePosition(SELF(PartyMember));
    x = SELF(PartyMember)->pos.x.fixed + SELF(PartyMember)->vars[0];
    y = SELF(PartyMember)->pos.y.fixed + SELF(PartyMember)->vars[1];
    setVector(&g_ScratchPadVectors[3], (x >> 9) - AREA_CELL_ORIGIN, (y >> 9) - AREA_CELL_ORIGIN,
              -COORD_INT(SELF(PartyMember)->pos.z) / 2);
    for (i = 1; i < SELF(PartyMember)->vars[2] && i < 56; i++) {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[2].vx;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[2].vy;
        g_ScratchPadVectors[0].vz = g_ScratchPadVectors[2].vz;
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[3].vx;
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[3].vy;
        g_ScratchPadVectors[1].vz = g_ScratchPadVectors[3].vz;
        left                      = SELF(PartyMember)->vars[2] - i;
        if (left < 32) {
            SELF(PartyMember)->vars[0] = left << 14;
        } else {
            SELF(PartyMember)->vars[0] = 0x80000;
        }
        SELF(PartyMember)->vars[1] = i * -0x8000;
        Effect_RotatePosition(SELF(PartyMember));
        x                         = SELF(PartyMember)->pos.x.fixed + SELF(PartyMember)->vars[0];
        y                         = SELF(PartyMember)->pos.y.fixed + SELF(PartyMember)->vars[1];
        g_ScratchPadVectors[2].vx = (x >> 9) - AREA_CELL_ORIGIN;
        g_ScratchPadVectors[2].vy = (y >> 9) - AREA_CELL_ORIGIN;
        g_ScratchPadVectors[2].vz = -COORD_INT(SELF(PartyMember)->pos.z) / 2;
        left                      = SELF(PartyMember)->vars[2] - i;
        if (left < 8) {
            SELF(PartyMember)->vars[0] = -((left * 3) << 13);
        } else {
            SELF(PartyMember)->vars[0] = -0x30000;
        }
        SELF(PartyMember)->vars[1] = i * -0x8000;
        Effect_RotatePosition(SELF(PartyMember));
        x                            = SELF(PartyMember)->pos.x.fixed + SELF(PartyMember)->vars[0];
        y                            = SELF(PartyMember)->pos.y.fixed + SELF(PartyMember)->vars[1];
        g_ScratchPadVectors[3].vx    = (x >> 9) - AREA_CELL_ORIGIN;
        g_ScratchPadVectors[3].vy    = (y >> 9) - AREA_CELL_ORIGIN;
        g_ScratchPadVectors[3].vz    = -COORD_INT(SELF(PartyMember)->pos.z) / 2;
        prim->tpage                  = GetTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 832, 256);
        prim->clut                   = GetClut(0, 482);
        g_ScratchPad.cells.halves[0] = (u32)(SELF(PartyMember)->vars[5] + i * 4) % 188 + 64;
        setUV4(prim, 64, g_ScratchPad.cells.halves[0], 192, g_ScratchPad.cells.halves[0], 64,
               g_ScratchPad.cells.halves[0] + 3, 192, g_ScratchPad.cells.halves[0] + 3);
        RotAverage4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3],
                    (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &depth, &flag);
        if (SELF(PartyMember)->header.step < 2) {
            g_ScratchPad.cells.halves[1] = FIXED_MUL(rsin(((g_FrameCount + i) & 0x3F) << 6), 32) + SCREEN_HALF_WIDTH;
            setRGB0(prim, g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1]);
        } else {
            g_ScratchPad.cells.halves[1] = SELF(PartyMember)->arg.count * 10;
            setRGB0(prim, g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1]);
        }
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_FT4));
    }
}

/* func_801F04D4 */
MATCH static void BMagic_FireWhipDrawBeamBehind(s32 semi) {
    POLY_FT4* prim;
    s32       depth;
    s32       flag;
    s32       i;
    s32       tpage;
    s32       left;
    s32       x;
    s32       y;
    u8        trans;

    trans = semi;
    tpage = getTPage(TPAGE_DEPTH_8BIT, semi, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    SELF(PartyMember)->vars[0] = 0x80000;
    SELF(PartyMember)->vars[1] = 0;
    Effect_RotatePosition(SELF(PartyMember));
    x = SELF(PartyMember)->pos.x.fixed + SELF(PartyMember)->vars[0];
    y = SELF(PartyMember)->pos.y.fixed + SELF(PartyMember)->vars[1];
    setVector(&g_ScratchPadVectors[2], (x >> 9) - AREA_CELL_ORIGIN, (y >> 9) - AREA_CELL_ORIGIN,
              -COORD_INT(SELF(PartyMember)->pos.z) / 2);
    SELF(PartyMember)->vars[0] = -0x30000;
    SELF(PartyMember)->vars[1] = 0;
    Effect_RotatePosition(SELF(PartyMember));
    x = SELF(PartyMember)->pos.x.fixed + SELF(PartyMember)->vars[0];
    y = SELF(PartyMember)->pos.y.fixed + SELF(PartyMember)->vars[1];
    setVector(&g_ScratchPadVectors[3], (x >> 9) - AREA_CELL_ORIGIN, (y >> 9) - AREA_CELL_ORIGIN,
              -COORD_INT(SELF(PartyMember)->pos.z) / 2);
    for (i = 1; i < SELF(PartyMember)->vars[2]; i++) {
        if (i >= 56) {
            break;
        }
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetSemiTrans(prim, trans);
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[2].vx;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[2].vy;
        g_ScratchPadVectors[0].vz = g_ScratchPadVectors[2].vz;
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[3].vx;
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[3].vy;
        g_ScratchPadVectors[1].vz = g_ScratchPadVectors[3].vz;
        left                      = SELF(PartyMember)->vars[2] - i;
        if (left < 32) {
            SELF(PartyMember)->vars[0] = left << 14;
        } else {
            SELF(PartyMember)->vars[0] = 0x80000;
        }
        SELF(PartyMember)->vars[1] = i * -0x8000;
        Effect_RotatePosition(SELF(PartyMember));
        x                         = SELF(PartyMember)->pos.x.fixed + SELF(PartyMember)->vars[0];
        y                         = SELF(PartyMember)->pos.y.fixed + SELF(PartyMember)->vars[1];
        g_ScratchPadVectors[2].vx = (x >> 9) - AREA_CELL_ORIGIN;
        g_ScratchPadVectors[2].vy = (y >> 9) - AREA_CELL_ORIGIN;
        g_ScratchPadVectors[2].vz = -COORD_INT(SELF(PartyMember)->pos.z) / 2;
        left                      = SELF(PartyMember)->vars[2] - i;
        if (left < 8) {
            SELF(PartyMember)->vars[0] = -((left * 3) << 13);
        } else {
            SELF(PartyMember)->vars[0] = -0x30000;
        }
        SELF(PartyMember)->vars[1] = i * -0x8000;
        Effect_RotatePosition(SELF(PartyMember));
        x                            = SELF(PartyMember)->pos.x.fixed + SELF(PartyMember)->vars[0];
        y                            = SELF(PartyMember)->pos.y.fixed + SELF(PartyMember)->vars[1];
        g_ScratchPadVectors[3].vx    = (x >> 9) - AREA_CELL_ORIGIN;
        g_ScratchPadVectors[3].vy    = (y >> 9) - AREA_CELL_ORIGIN;
        g_ScratchPadVectors[3].vz    = -COORD_INT(SELF(PartyMember)->pos.z) / 2;
        prim->tpage                  = GetTPage(TPAGE_DEPTH_8BIT, trans, 832, 256);
        prim->clut                   = GetClut(0, 482);
        g_ScratchPad.cells.halves[0] = (i & 0xF) * 12 + 64;
        setUV4(prim, 0, g_ScratchPad.cells.halves[0], 196, g_ScratchPad.cells.halves[0], 0,
               g_ScratchPad.cells.halves[0] + 11, 196, g_ScratchPad.cells.halves[0] + 11);
        RotAverage4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3],
                    (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &depth, &flag);
        g_ScratchPad.cells.halves[1] = SELF(PartyMember)->arg.count << 3;
        setRGB0(prim, g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1]);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_FT4));
    }
}

/* func_801F093C */
MATCH static void BMagic_FireWhipDrawBeamGlow(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    u32      frame;
    u32      phase;
    s32      i;
    s32      tpage;
    s32      left;
    s32      x;
    s32      y;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    SELF(PartyMember)->vars[0] = -0x30000;
    SELF(PartyMember)->vars[1] = 0;
    Effect_RotatePosition(SELF(PartyMember));
    x                          = SELF(PartyMember)->pos.x.fixed + SELF(PartyMember)->vars[0];
    y                          = SELF(PartyMember)->pos.y.fixed + SELF(PartyMember)->vars[1];
    g_ScratchPadVectors[1].vx  = (x >> 9) - AREA_CELL_ORIGIN;
    g_ScratchPadVectors[1].vy  = (y >> 9) - AREA_CELL_ORIGIN;
    SELF(PartyMember)->vars[0] = -0x50000;
    SELF(PartyMember)->vars[1] = 0;
    Effect_RotatePosition(SELF(PartyMember));
    x                         = SELF(PartyMember)->pos.x.fixed + SELF(PartyMember)->vars[0];
    y                         = SELF(PartyMember)->pos.y.fixed + SELF(PartyMember)->vars[1];
    g_ScratchPadVectors[3].vx = (x >> 9) - AREA_CELL_ORIGIN;
    g_ScratchPadVectors[3].vy = (y >> 9) - AREA_CELL_ORIGIN;
    g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz = g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz =
        -COORD_INT(SELF(PartyMember)->pos.z) / 2;
    for (i = 1; i < SELF(PartyMember)->vars[2]; i++) {
        if (i >= 56) {
            break;
        }
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx;
        g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy;
        left                      = SELF(PartyMember)->vars[2] - i;
        if (left < 8) {
            SELF(PartyMember)->vars[0] = -((left * 3) << 13);
        } else {
            SELF(PartyMember)->vars[0] = -0x30000;
        }
        SELF(PartyMember)->vars[1] = i * -0x8000;
        Effect_RotatePosition(SELF(PartyMember));
        x                         = SELF(PartyMember)->pos.x.fixed + SELF(PartyMember)->vars[0];
        y                         = SELF(PartyMember)->pos.y.fixed + SELF(PartyMember)->vars[1];
        g_ScratchPadVectors[1].vx = (x >> 9) - AREA_CELL_ORIGIN;
        g_ScratchPadVectors[1].vy = (y >> 9) - AREA_CELL_ORIGIN;
        left                      = SELF(PartyMember)->vars[2] - i;
        if (left < 8) {
            SELF(PartyMember)->vars[0] = -((left * 5) << 13);
        } else {
            SELF(PartyMember)->vars[0] = -0x50000;
        }
        SELF(PartyMember)->vars[1] = i * -0x8000;
        Effect_RotatePosition(SELF(PartyMember));
        x                         = SELF(PartyMember)->pos.x.fixed + SELF(PartyMember)->vars[0];
        y                         = SELF(PartyMember)->pos.y.fixed + SELF(PartyMember)->vars[1];
        g_ScratchPadVectors[3].vx = (x >> 9) - AREA_CELL_ORIGIN;
        g_ScratchPadVectors[3].vy = (y >> 9) - AREA_CELL_ORIGIN;
        RotAverage4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3],
                    (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &depth, &flag);
        g_ScratchPad.cells.halves[1] = SELF(PartyMember)->arg.count << 2;
        setRGB0(prim, g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1]);
        setRGB1(prim, g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1]);
        setRGB2(prim, 1, 1, 1);
        setRGB3(prim, 1, 1, 1);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G4));
    }
}

/* func_801F0D08 */
MATCH static void BMagic_FireWhipUpdateScript(void) {
    g_Scripts = BMAGIC_SCRIPT_TABLE;
    SYS_DISPATCH_BYTE(s_BMagicFireWhipBeamStepHandlers + 3, SELF(PartyMember)->header.step);
    g_Scripts = AREA_SCRIPT_TABLE;
}

/* func_801F0D6C */
MATCH static void BMagic_FireWhipInitActor(void) {
    PartyMember* work;

    SELF(PartyMember)->sheet_page   = 0x1D;
    SELF(PartyMember)->sheet_row    = 0;
    SELF(PartyMember)->clut_select  = 0x1A;
    SELF(PartyMember)->palette_8bit = 1;
    SELF(PartyMember)->mirror       = (SELF(PartyMember)->facing - 0x1) & 1;
    SELF(PartyMember)->draw_layer   = 4;
    SELF(PartyMember)->active_flags = 0;
    work                            = SELF(PartyMember);
    work->rotation                  = 0;
    work->script_section.value      = 0;
    SELF(PartyMember)->arg.count    = 0;
    SELF(PartyMember)->header.step += 1;
    Script_Select(0);
    Area_AddGridActor();
}

/* func_801F0E4C */
MATCH static void BMagic_FireWhipAnimStep(void) {
    if (Script_AnimStepOnce() & BYTE_MASK) {
        Effect_Reset();
        return;
    }
    Area_AddGridActor();
}

/* func_801F0E90 */
MATCH static void BMagic_FireWhipSetRaysMatrix(void) {
    SVECTOR      pos;
    SVECTOR      rot;
    MATRIX       matrix;
    s32          flags;
    PartyMember* battler;
    PartyMember* member;

    PushMatrix();
    if (SELF(PartyMember)->facing & 1) {
        rot.vx = ANGLE_90;
        rot.vy = 0;
    } else {
        rot.vx = 0;
        rot.vy = ANGLE_90;
    }
    rot.vz                     = 0;
    SELF(PartyMember)->vars[0] = 0xC000;
    SELF(PartyMember)->vars[1] = 0;
    Effect_RotatePosition(SELF(PartyMember));
    battler                  = g_BattleEffectBattler;
    member                   = SELF(PartyMember);
    member->pos.x.fixed      = battler->pos.x.fixed + member->vars[0];
    member->pos.y.fixed      = battler->pos.y.fixed + member->vars[1];
    COORD_INT(member->pos.z) = COORD_INT(battler->pos.z) + 0x200;
    setVector(&pos, (member->pos.x.fixed >> 9) - AREA_CELL_ORIGIN, (member->pos.y.fixed >> 9) - AREA_CELL_ORIGIN,
              -COORD_INT(member->pos.z) / 2);
    RotTrans(&pos, (VECTOR*)matrix.t, &flags);
    RotMatrix(&rot, &matrix);
    MulMatrix2(&g_CameraMatrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
}

/* A ring of 64 semi-transparent lines whose radius and shade follow the effect's counter. */
/* func_801F0FBC */
MATCH void BMagic_FireWhipDrawRays(void) {
    LINE_F2* prim;
    s32      depth;
    s32      flag;
    u32      i;
    s32      x;
    s32      y;
    s32      z;
    u32      radius;
    u32      shade;
    s32      tpage;

    if (SELF(PartyMember)->arg.count >= 0x19) {
        BMagic_FireWhipSetRaysMatrix();
        i      = 0;
        x      = SELF(PartyMember)->pos.x.fixed;
        y      = SELF(PartyMember)->pos.y.fixed;
        z      = (SELF(PartyMember)->facing >= 2) ? -2 : 0;
        radius = ~SELF(PartyMember)->arg.count & 0x1F;
        shade  = 0x80 - radius * 16;
        do {
            tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256);
            SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
            Area_CellAddPrim(x, y, z, sizeof(DR_MODE));
            prim = GFX_CURSOR(LINE_F2);
            SetLineF2(prim);
            PSX_SET_SEMI_TRANSPARENT(prim);
            g_ScratchPadVectors[0].vx = FIXED_MUL(rcos(i << 6) << 4, radius);
            g_ScratchPadVectors[0].vy = FIXED_MUL(rsin(i << 6) << 4, radius);
            g_ScratchPadVectors[0].vz = 0;
            RotTransPers(&g_ScratchPadVectors[0], (s32*)&prim->x0, &depth, &flag);
            g_ScratchPadVectors[0].vx = FIXED_MUL(rcos((i + 1) << 6) << 4, radius);
            g_ScratchPadVectors[0].vy = FIXED_MUL(rsin((i + 1) << 6) << 4, radius);
            g_ScratchPadVectors[0].vz = 0;
            RotTransPers(&g_ScratchPadVectors[0], (s32*)&prim->x1, &depth, &flag);
            setRGB0(prim, shade, shade, shade);
            Area_CellAddPrim(x, y, z, sizeof(LINE_F2));
            i++;
        } while (i < 0x40);
        PopMatrix();
    }
}

/* D_801F11F4 */
Offset2 g_BMagicFireWhipDirs[BMAGIC_FIRE_WHIP_DIR_COUNT] = {
    {-1536, 0    },
    {0,     1536 },
    {1536,  0    },
    {0,     -1536},
    {-1536, 0    }
};

/* D_801F121C */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_FireWhipSparkUpdate, BMagic_FireWhipBeamTask,
                                                                 BMagic_FireWhipUpdateScript, BMagic_FireWhipTrailStart,
                                                                 BMagic_FireWhipTrailSpawn};
/* D_801F1230 */
static PORT(const) Callback s_BMagicFireWhipBeamStepHandlers[BMAGIC_FIRE_WHIP_BEAM_STEP_COUNT] = {
    BMagic_FireWhipBeamLaunch, BMagic_ApplyDamageFlags, BMagic_FireWhipBeamFade, BMagic_FireWhipInitActor,
    BMagic_FireWhipAnimStep};
