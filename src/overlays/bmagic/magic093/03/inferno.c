/* magic093: one source file; the bytes show no boundary inside this image. */
#include "magic093_03.h"

static void BMagic_InfernoStart(void);
static void BMagic_InfernoFlameSparkDraw(void);

static void BMagic_InfernoSlotUpdate(void);

#include "overlays/bmagic/shared/Effect_RunSlotsWithSetup.inc.c"

static void BMagic_InfernoTargetCenter(void);
static void BMagic_InfernoFlameColumnDrawDisc(void);
static void BMagic_InfernoFlameColumnDrawBand(void);
static void BMagic_InfernoSlotUpdate(void);
static void BMagic_InfernoSlotUpdate(void);

/* func_801EED04 */
MATCH static void BMagic_InfernoStart(void) {
    PartyMember* owner;
    u16*         dest;
    u16*         src;
    u32          i;
    u32          slot;

    BMAGIC_CLEAR_EFFECTS(i);
    BMagic_InfernoTargetCenter();
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->header.mode++;
    if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
        for (i = 0; i < 8; i++) {
            if (!Battle_SlotIsBlocked((u8)(i + 3))) {
                slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 77) & BYTE_MASK;
                owner                              = SELF(PartyMember);
                g_BattleEffects[slot].header.mode  = 0;
                g_BattleEffects[slot].sub.battler  = i;
                g_BattleEffects[slot].arg.count    = 16;
                g_BattleEffects[slot].target.party = owner;
                SELF(PartyMember)->arg.count++;
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            if (!Battle_SlotIsBlocked((u8)i)) {
                slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 77) & BYTE_MASK;
                owner                              = SELF(PartyMember);
                g_BattleEffects[slot].header.mode  = 0;
                g_BattleEffects[slot].sub.battler  = i;
                g_BattleEffects[slot].arg.count    = 16;
                g_BattleEffects[slot].target.party = owner;
                SELF(PartyMember)->arg.count++;
            }
        }
    }
    for (i = 0; i < 8; i++) {
        slot                                   = BMagic_AllocEffect() & BYTE_MASK;
        owner                                  = SELF(PartyMember);
        BMAGIC_EFFECT_SLOTS[slot].header.mode  = 0;
        BMAGIC_EFFECT_SLOTS[slot].pick.vars    = i;
        BMAGIC_EFFECT_SLOTS[slot].target.party = owner;
        SELF(PartyMember)->param.timer++;
    }
    for (i = 0; i < 16; i++) {
        slot                                   = BMagic_AllocEffect() & BYTE_MASK;
        owner                                  = SELF(PartyMember);
        BMAGIC_EFFECT_SLOTS[slot].header.mode  = 1;
        BMAGIC_EFFECT_SLOTS[slot].param.timer  = i;
        BMAGIC_EFFECT_SLOTS[slot].arg.count    = i * 8 + 24;
        BMAGIC_EFFECT_SLOTS[slot].target.party = owner;
        SELF(PartyMember)->param.timer++;
    }
    BMAGIC_POINT_AT_PALETTE_ROW(dest, src, i);
    for (; i < AREA_PALETTE_COLORS; i++) {
        *dest++ = *src++ | PSX_COLOR_STP_BIT;
    }
    g_GfxPalettePending = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x00));
}

/* Starts the effect once bytes 0x09 and 0x0B of the work record are both zero. */
/* func_801EF02C */
MATCH void BMagic_InfernoEnd(void) {
    u16* flags;

    if ((PARTY_MEMBER_WORD_08(SELF(PartyMember)) & 0xFF00FF00u) == 0) {
        BATTLE_RAISE_STATE(BATTLE_STATE_EFFECT_PLAYING);
        Effect_Reset();
    }
}

/* func_801EF080 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* BMagic_InfernoScorchUpdate */
/* func_801EF0C4 */
MATCH static void BMagic_InfernoScorchUpdate(void) {
    SYS_DISPATCH_TASK((g_BMagicEffectModeHandlers + 1), step, g_Self);
}

/* func_801EF108 */
MATCH static void BMagic_InfernoScorchStart(void) {
    void* battler;
    u8    count;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (count == 0) {
        if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
            battler = &g_BattleEnemyBattlers[SELF(PartyMember)->sub.battler];
            GFX_PaletteFreeFadeTarget(battler);
            GFX_PaletteAllocFade(battler, -8, -8, -8, 1);
            Battle_ApplyDamageFlags((SELF(PartyMember)->sub.battler + 3) & BYTE_MASK, 0x10);
        } else {
            battler = &g_Game.members[SELF(PartyMember)->sub.battler];
            GFX_PaletteFreeFadeTarget(battler);
            GFX_PaletteAllocFade(battler, -8, -8, -8, 1);
            Battle_ApplyDamageFlags(SELF(PartyMember)->sub.battler, 0x10);
        }
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF264 */
MATCH static void BMagic_InfernoScorchHit(void) {
    if (g_BattleEffectBattler->param.timer < 8U) {
        if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
            Battle_MarkDamaged((SELF(PartyMember)->sub.battler + 3) & BYTE_MASK);
            GFX_PaletteFreeFadeTarget(&g_BattleEnemyBattlers[SELF(PartyMember)->sub.battler]);
            Battle_FadePoisonedBattler((SELF(PartyMember)->sub.battler + 3) & BYTE_MASK);
        } else {
            Battle_MarkDamaged(SELF(PartyMember)->sub.battler);
            GFX_PaletteFreeFadeTarget((EnemyBattler*)&g_Game.members[SELF(PartyMember)->sub.battler]);
            Battle_FadePoisonedBattler(SELF(PartyMember)->sub.battler);
        }
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF3A4 */
MATCH static void BMagic_InfernoScorchEnd(void) {
    g_BattleEffectBattler->arg.count--;
    Effect_Reset();
}

/* func_801EF3D8 */
MATCH static void BMagic_InfernoSlotUpdate(void) {
    SYS_DISPATCH_TASK((g_BMagicEffectModeHandlers + 4), mode, g_Self);
}

/* func_801EF41C */
MATCH static void BMagic_InfernoFlameColumnUpdate(void) {
    SYS_DISPATCH_BYTE((g_BMagicEffectModeHandlers + 6), SELF(PartyMember)->header.step);
    SELF(PartyMember)->param.timer += 1;
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        Effect_SetActorMatrix();
        BMagic_InfernoFlameColumnDrawDisc();
        BMagic_InfernoFlameColumnDrawBand();
        PopMatrix();
    }
}

/* func_801EF4C8 */
MATCH static void BMagic_InfernoFlameColumnStart(void) {
    s16 angle;
    s16 phase;
    u8  mask;

    SELF(PartyMember)->timer     = RANDOM_MASK(3) << 4;
    angle                        = 0xC0 - SELF(PartyMember)->timer;
    g_ScratchPad.cells.halves[0] = angle;
    mask                         = SELF(PartyMember)->pick.vars & 7;
    D_1F80000A                   = mask << 9;
    LOW(SELF(PartyMember)->pos.x.fixed) =
        g_BattleEffectBattler->pos.x.fixed + ((rsin(mask << 9) * g_ScratchPad.cells.halves[0]) >> 3);
    phase = D_1F80000A;
    SELF(PartyMember)->pos.y.fixed =
        g_BattleEffectBattler->pos.y.fixed + ((rcos(phase) * g_ScratchPad.cells.halves[0]) >> 3);
    SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed;
    SELF(PartyMember)->param.timer = rand();
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF600 */
MATCH static void BMagic_InfernoFlameColumnPlace(void) {
    s16 angle;
    s16 phase;
    u8  mask;
    u8  count;

    angle                        = SELF(PartyMember)->arg.count * 8 - (SELF(PartyMember)->timer - 0xC0);
    g_ScratchPad.cells.halves[0] = angle;
    mask                         = SELF(PartyMember)->pick.vars & 7;
    D_1F80000A                   = mask << 9;
    LOW(SELF(PartyMember)->pos.x.fixed) =
        g_BattleEffectBattler->pos.x.fixed + ((rsin(mask << 9) * g_ScratchPad.cells.halves[0]) >> 3);
    phase = D_1F80000A;
    SELF(PartyMember)->pos.y.fixed =
        g_BattleEffectBattler->pos.y.fixed + ((rcos(phase) * g_ScratchPad.cells.halves[0]) >> 3);
    count                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = count;
    if ((count & BYTE_MASK) == 0x10) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF710 */
MATCH static void BMagic_InfernoFlameColumnHold(void) {
    PartyMember* active;
    PartyMember* work;

    active = g_BattleEffectBattler;
    if (active->param.timer == 8) {
        work              = SELF(PartyMember);
        work->header.step = work->header.step + 1;
    }
}

/* func_801EF750 */
MATCH static void BMagic_InfernoFlameColumnEnd(void) {
    PartyMember* work;

    work            = SELF(PartyMember);
    work->arg.count = work->arg.count - 1;
    if (work->arg.count == 0) {
        work              = (PartyMember*)g_BattleEffectBattler;
        work->param.timer = work->param.timer - 1;
        Actor_Clear();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* func_801EF85C */
MATCH static void BMagic_InfernoFlameColumnDrawDisc(void) {
    POLY_G3* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      red;
    s32      core;
    s32      green;
    s32      blue;

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256), NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    g_ScratchPad.cells.halves[0] = FIXED_MUL(rsin((SELF(PartyMember)->param.timer & 0x1F) << 7), 16) + 0x100;
    red                          = SELF(PartyMember)->arg.count * 10;
    core                         = SELF(PartyMember)->arg.count * 9;
    blue                         = SELF(PartyMember)->arg.count * 2;
    green                        = SELF(PartyMember)->arg.count * 4;
    setVector(&g_ScratchPadVectors[2], FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]),
              FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]), 0);
    g_ScratchPadVectors[1].vz = 0;
    g_ScratchPadVectors[0].vz = 0;
    for (i = 1; i <= 16; i++) {
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        GFX_STEP_TRIANGLE_FAN(i << 8, g_ScratchPad.cells.halves[0]);
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                      (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        setRGB0(prim, red, core, blue);
        setRGB1(prim, red, green, blue);
        setRGB2(prim, red, green, blue);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G3));
    }
}

/* func_801EFAE8 */
MATCH static void BMagic_InfernoFlameColumnDrawBand(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      tpage;
    s32      i;
    u8       red;
    u8       green;
    u8       blue;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    g_ScratchPad.cells.halves[0] = FIXED_MUL(rsin((SELF(PartyMember)->param.timer & 0x1F) << 7), 16) + 0x100;
    g_ScratchPad.cells.halves[1] = FIXED_MUL(rsin((SELF(PartyMember)->param.timer & 0x1F) << 7), 16) + 0x180;
    red                          = SELF(PartyMember)->arg.count * 10;
    green                        = SELF(PartyMember)->arg.count * 4;
    blue                         = SELF(PartyMember)->arg.count * 2;
    g_ScratchPadVectors[1].vx    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[1]);
    g_ScratchPadVectors[1].vy    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[1]);
    g_ScratchPadVectors[3].vx    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[3].vy    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz = g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz = 0;
    for (i = 1; i <= 16; i++) {
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[1].vx = FIXED_MUL(rsin(i << 8), g_ScratchPad.cells.halves[1]);
        g_ScratchPadVectors[1].vy = FIXED_MUL(rcos(i << 8), g_ScratchPad.cells.halves[1]);
        g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx;
        g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy;
        g_ScratchPadVectors[3].vx = FIXED_MUL(rsin(i << 8), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[3].vy = FIXED_MUL(rcos(i << 8), g_ScratchPad.cells.halves[0]);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        setRGB0(prim, 1, 1, 1);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, red, green, blue);
        setRGB3(prim, red, green, blue);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G4));
    }
}

/* func_801EFE5C */
MATCH static void BMagic_InfernoFlameSparkTask(void){
    BMAGIC_DISPATCH_PROJECT_AND_DRAW(g_BMagicInfernoSparkStepHandlers, BMagic_InfernoFlameSparkDraw)}

/* func_801EFEDC */
MATCH static void BMagic_InfernoFlameSparkStart(void) {
    s16* radius;
    u8   count;
    u8   phase;
    u8   pick;
    u8   flags;
    u32  id;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed;
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed;
        SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed;
        radius                         = &g_ScratchPad.cells.halves[0];
        *radius                        = 0x100;
        phase                          = RANDOM_MASK(7);
        g_ScratchPad.cells.halves[5]   = phase << 9;
        SELF(PartyMember)->pos.x.fixed += (rsin(phase << 9) * *radius) >> 3;
        SELF(PartyMember)->pos.y.fixed += (rcos(g_ScratchPad.cells.halves[5]) * *radius) >> 3;
        flags = SELF(PartyMember)->param.timer;
        if (flags & 1) {
            pick = (flags >> 1) % 3;
            switch (pick) {
                case 0:
                    id = EMI_SE_ID(SND_BANK_COMMON, 0x01);
                    break;
                case 1:
                    id = EMI_SE_ID(SND_BANK_COMMON, 0x02);
                    break;
                case 2:
                default:
                    id = EMI_SE_ID(SND_BANK_COMMON, 0x03);
                    break;
            }
            SND_SEQueueSelection(id);
        }
        SELF(PartyMember)->param.timer = 16;
        SELF(PartyMember)->arg.count   = 0;
        SELF(PartyMember)->timer       = 64;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F00A0 */
MATCH static void BMagic_InfernoFlameSparkGrow(void) {
    u8 timer;

    BMAGIC_STEP_TIMER(arg.count, 32, 192);
}

/* func_801F00F0 */
MATCH static void BMagic_InfernoFlameSparkStretch(void) {
    PartyMember* work;

    work = SELF(PartyMember);
    work->arg.count += 2;
    work = SELF(PartyMember);
    work->timer--;
    if (work->timer == 48) {
        work = SELF(PartyMember);
        work->header.step++;
    }
}

/* func_801F015C */
MATCH static void BMagic_InfernoFlameSparkEnd(void) {
    u8 ticks;

    SELF(PartyMember)->arg.count += 1;
    SELF(PartyMember)->timer -= 1;
    ticks                          = SELF(PartyMember)->param.timer - 1;
    SELF(PartyMember)->param.timer = ticks;
    if (!(ticks & BYTE_MASK)) {
        g_BattleEffectBattler->param.timer -= 1;
        Actor_Clear();
    }
}

/* func_801F01F0 */
MATCH static void BMagic_InfernoFlameSparkDraw(void) {
    POLY_GT4* prim;
    s32       tpage;
    u8        shade;

    shade                        = SELF(PartyMember)->param.timer * 8;
    g_ScratchPad.cells.halves[6] = SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[7] = SELF(PartyMember)->timer;
    g_ScratchPad.cells.halves[3] = SELF(PartyMember)->screen_x.value;
    g_ScratchPad.cells.halves[4] = SELF(PartyMember)->screen_y.value;
    tpage                        = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 0, sizeof(DR_MODE));

    prim = GFX_CURSOR(POLY_GT4);
    SetPolyGT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXY4(prim, g_ScratchPad.cells.halves[3] - g_ScratchPad.cells.halves[7],
           g_ScratchPad.cells.halves[4] - g_ScratchPad.cells.halves[6],
           g_ScratchPad.cells.halves[3] + g_ScratchPad.cells.halves[7],
           g_ScratchPad.cells.halves[4] - g_ScratchPad.cells.halves[6],
           g_ScratchPad.cells.halves[3] - g_ScratchPad.cells.halves[7], g_ScratchPad.cells.halves[4],
           g_ScratchPad.cells.halves[3] + g_ScratchPad.cells.halves[7], g_ScratchPad.cells.halves[4]);
    GFX_SET_RGB_ALL(prim, shade, shade, shade);
    prim->tpage = GetTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 832, 256);
    prim->clut  = GetClut(0, 506);
    setUVWH(prim, 0x40, 0x40, 128, 191);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 0, sizeof(POLY_GT4));

    prim = GFX_CURSOR(POLY_GT4);
    SetPolyGT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXY4(prim, g_ScratchPad.cells.halves[3] - g_ScratchPad.cells.halves[7],
           g_ScratchPad.cells.halves[4] - g_ScratchPad.cells.halves[6] - 16,
           g_ScratchPad.cells.halves[3] + g_ScratchPad.cells.halves[7],
           g_ScratchPad.cells.halves[4] - g_ScratchPad.cells.halves[6] - 16,
           g_ScratchPad.cells.halves[3] - g_ScratchPad.cells.halves[7],
           g_ScratchPad.cells.halves[4] - g_ScratchPad.cells.halves[6],
           g_ScratchPad.cells.halves[3] + g_ScratchPad.cells.halves[7],
           g_ScratchPad.cells.halves[4] - g_ScratchPad.cells.halves[6]);
    setRGB0(prim, 1, 1, 1);
    setRGB1(prim, 1, 1, 1);
    setRGB2(prim, shade, shade, shade);
    setRGB3(prim, shade, shade, shade);
    prim->tpage = GetTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 832, 256);
    prim->clut  = GetClut(0, 506);
    setUVWH(prim, 0x40, 0x30, 128, 16);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 0, sizeof(POLY_GT4));
}

/* func_801F05BC */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* func_801F0620 */
#include "overlays/bmagic/shared/Actor_Clear.inc.c"

/* func_801F0670 */
MATCH static void BMagic_InfernoTargetCenter(void) {
    s32 count;
    s32 x;
    s32 y;
    s32 z;
    u8  i;

    count = 0;
    z     = 0;
    y     = 0;
    x     = 0;
    if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
        for (i = 0; i < 8; i++) {
            if (!Battle_SlotIsBlocked((u8)(i + 3))) {
                count++;
                x += (g_BattleEnemyBattlers[i].pos.x.fixed >> 9) - AREA_CELL_ORIGIN;
                y += (g_BattleEnemyBattlers[i].pos.y.fixed >> 9) - AREA_CELL_ORIGIN;
                z += COORD_INT(g_BattleEnemyBattlers[i].pos.z);
            }
        }
    } else {
        for (i = 0; i < PARTY_SLOT_COUNT; i++) {
            if (!Battle_SlotIsBlocked(i)) {
                count++;
                x += (g_Game.members[i].pos.x.fixed >> 9) - AREA_CELL_ORIGIN;
                y += (g_Game.members[i].pos.y.fixed >> 9) - AREA_CELL_ORIGIN;
                z += COORD_INT(g_Game.members[i].pos.z);
            }
        }
    }
    SELF(PartyMember)->pos.x.fixed      = (x / count + AREA_CELL_ORIGIN) << 9;
    SELF(PartyMember)->pos.y.fixed      = (y / count + AREA_CELL_ORIGIN) << 9;
    COORD_INT(SELF(PartyMember)->pos.z) = z / count;
}

/* D_801F089C */
Callback g_BMagicEffectModeHandlers[10]      = {BMagic_InfernoScorchUpdate,      BMagic_InfernoScorchStart,
                                                BMagic_InfernoScorchHit,         BMagic_InfernoScorchEnd,
                                                BMagic_InfernoFlameColumnUpdate, BMagic_InfernoFlameSparkTask,
                                                BMagic_InfernoFlameColumnStart,  BMagic_InfernoFlameColumnPlace,
                                                BMagic_InfernoFlameColumnHold,   BMagic_InfernoFlameColumnEnd};
/* D_801F08C4 */
Callback g_BMagicInfernoSparkStepHandlers[4] = {BMagic_InfernoFlameSparkStart, BMagic_InfernoFlameSparkGrow,
                                                BMagic_InfernoFlameSparkStretch, BMagic_InfernoFlameSparkEnd};

/* D_801F08D4 */
BattleEffect g_BMagicInfernoEffects[32] = {0};
