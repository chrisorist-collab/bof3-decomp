/* magic129: one source file; the bytes show no boundary inside this image. */
#include "magic129_03.h"

#define BMAGIC_HOLOCAUST_BEAM_STEP_COUNT 8

typedef StepHandlers3 BMagicHolocaustStepHandlers;

static const BMagicHolocaustStepHandlers s_BMagicHolocaustStepHandlers;
static PORT(const) Callback s_BMagicHolocaustBeamStepHandlers[BMAGIC_HOLOCAUST_BEAM_STEP_COUNT];

static void BMagic_HolocaustSlotUpdate(void);
static void BMagic_HolocaustSparkDraw(void);

/* func_801EEC10 */
MATCH static void BMagic_HolocaustTask(void) {
    BMagicHolocaustStepHandlers handlers = s_BMagicHolocaustStepHandlers;
    PartyMember*                saved_task;
    PartyMember*                saved_battler;
    u8                          i;

    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.mode);

    BMAGIC_RUN_EFFECT_SLOTS(g_BMagicHolocaustEffects, BMagic_HolocaustSlotUpdate);
}

/* func_801EED18 */
MATCH static void BMagic_HolocaustStart(void) {
    u16          i;
    u8           slot;
    u32          member;
    PartyMember* work;

    BMAGIC_CLEAR_EFFECTS(i);
    Battle_CenterCamera();
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 56;
    SELF(PartyMember)->header.mode += 1;
    if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
        SELF(PartyMember)->header.mode = 2;
        return;
    }
    for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
        member = i;
        if (g_Game.members[member].header.flags & PARTY_MEMBER_FLAG_OCCUPIED) {
            slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 106);
            work                               = SELF(PartyMember);
            g_BattleEffects[slot].param.timer  = member << 4;
            g_BattleEffects[slot].header.mode  = 0;
            g_BattleEffects[slot].pick.battler = i;
            g_BattleEffects[slot].arg.count    = 60;
            g_BattleEffects[slot].target.party = work;
            SELF(PartyMember)->param.timer += 1;
        }
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_RequestTargetOnTimerZero.inc.c"

#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EEF80 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_HolocaustBeamDraw(void);

/* func_801EEFC4 */
MATCH static void BMagic_HolocaustBeamUpdate(void) {
    SYS_DISPATCH_BYTE(s_BMagicHolocaustBeamStepHandlers, SELF(PartyMember)->header.step);
    SELF(PartyMember)->param.timer += 1;
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        BMagic_HolocaustBeamDraw();
    }
}

/* func_801EF058 */
MATCH static void BMagic_HolocaustBeamAim(void) {
    u8 count;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
            SELF(PartyMember)->pos.x.fixed = g_BattleEnemyBattlers[SELF(PartyMember)->pick.battler].pos.x.fixed;
            SELF(PartyMember)->pos.y.fixed = g_BattleEnemyBattlers[SELF(PartyMember)->pick.battler].pos.y.fixed;
            SELF(PartyMember)->pos.z.fixed = g_BattleEnemyBattlers[SELF(PartyMember)->pick.battler].pos.z.fixed;
        } else {
            SELF(PartyMember)->pos.x.fixed = g_Game.members[SELF(PartyMember)->pick.battler].pos.x.fixed;
            SELF(PartyMember)->pos.y.fixed = g_Game.members[SELF(PartyMember)->pick.battler].pos.y.fixed;
            SELF(PartyMember)->pos.z.fixed = g_Game.members[SELF(PartyMember)->pick.battler].pos.z.fixed;
        }
        SELF(PartyMember)->pos.x.fixed += TO_COORD(1);
        Battle_ProjectRange();
        g_ScratchPad.cells.halves[6] = SELF(PartyMember)->screen_x.value;
        g_ScratchPad.cells.halves[7] = SELF(PartyMember)->screen_y.value;
        SELF(PartyMember)->pos.x.fixed =
            g_BattleEnemyBattlers[g_Battle.active_battler - BATTLE_PARTY_CHARACTERS_COUNT].pos.x.fixed;
        SELF(PartyMember)->pos.y.fixed =
            g_BattleEnemyBattlers[g_Battle.active_battler - BATTLE_PARTY_CHARACTERS_COUNT].pos.y.fixed;
        SELF(PartyMember)->pos.z.fixed =
            g_BattleEnemyBattlers[g_Battle.active_battler - BATTLE_PARTY_CHARACTERS_COUNT].pos.z.fixed;
        SELF(PartyMember)->pos.x.fixed -= TO_COORD(1);
        SELF(PartyMember)->pos.z.fixed += TO_COORD(0x360);
        Battle_ProjectRange();
        g_ScratchPad.cells.halves[4]  = SELF(PartyMember)->screen_x.value;
        g_ScratchPad.cells.halves[5]  = SELF(PartyMember)->screen_y.value;
        SELF(PartyMember)->vars[0]    = (g_ScratchPad.cells.halves[6] - g_ScratchPad.cells.halves[4]) / 16;
        SELF(PartyMember)->vars[1]    = (g_ScratchPad.cells.halves[7] - g_ScratchPad.cells.halves[5]) / 16;
        SELF(PartyMember)->vars[2]    = ratan2(g_ScratchPad.cells.halves[6] - g_ScratchPad.cells.halves[4],
                                               g_ScratchPad.cells.halves[7] - g_ScratchPad.cells.halves[5]) &
                                        ANGLE_MASK;
        SELF(PartyMember)->tint.rgb.r = 0x10;
        SELF(PartyMember)->arg.count  = 0x96;
        SELF(PartyMember)->timer      = 0;
        SELF(PartyMember)->header.step += 1;
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountUpTimerByTwoAndStep.inc.c"

/* func_801EF3DC */
MATCH static void BMagic_HolocaustBeamSpawnSparks(void) {
    PartyMember* battler;
    u8           slot;
    u8           timer;

    if (SELF(PartyMember)->arg.count >= 17 && (g_FrameCount & 0x3) == 0) {
        slot                                   = BMagic_AllocEffect();
        battler                                = g_BattleEffectBattler;
        BMAGIC_EFFECT_SLOTS[slot].header.mode  = 0;
        BMAGIC_EFFECT_SLOTS[slot].target.party = battler;
        BMAGIC_EFFECT_SLOTS[slot].param.timer  = RANDOM_MASK(0x1F);
        BMAGIC_EFFECT_SLOTS[slot].arg.count    = 1;
        g_BattleEffectBattler->param.timer += 1;
    }
    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF4F0 */
MATCH static void BMagic_HolocaustBeamEnd(void) {
    PartyMember* work;
    s8           timer;

    work             = SELF(PartyMember);
    timer            = work->tint.rgb.r - 1;
    work->tint.rgb.r = timer;
    if (timer == 0) {
        work              = g_BattleEffectBattler;
        work->param.timer = work->param.timer - 1;
        Effect_Reset();
    }
}

/* Draws the magic129 whip. */
/* func_801EF54C */
MATCH static void BMagic_HolocaustBeamDraw(void) {
    POLY_G4* prim;
    s32      tpage;
    u8       grey;
    u8       red;
    u8       green;
    u8       blue;
    s16      sway;
    s32      angle;
    s32      power;
    u8       i;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_FOREGROUND, tpage);
    power                        = (s8)SELF(PartyMember)->tint.rgb.r;
    g_ScratchPad.cells.halves[1] = 8;
    grey                         = power * 15;
    g_ScratchPad.cells.halves[3] = (SELF(PartyMember)->vars[2] + ANGLE_180) & ANGLE_MASK;
    red                          = power * 12;
    green                        = power * 6;
    blue                         = grey;
    g_ScratchPad.cells.halves[4] = SELF(PartyMember)->screen_x.value;
    g_ScratchPad.cells.halves[5] = SELF(PartyMember)->screen_y.value;
    for (i = 1; i < SELF(PartyMember)->timer + 1; i++) {
        g_ScratchPad.cells.halves[0] = g_ScratchPad.cells.halves[1];
        g_ScratchPad.cells.halves[1] = FIXED_MUL(rsin(i << 7), 32) + 8;
        g_ScratchPad.cells.halves[6] = g_ScratchPad.cells.halves[4];
        g_ScratchPad.cells.halves[7] = g_ScratchPad.cells.halves[5];
        g_ScratchPad.cells.halves[4] = SELF(PartyMember)->screen_x.value + SELF(PartyMember)->vars[0] * i;
        g_ScratchPad.cells.halves[5] = SELF(PartyMember)->screen_y.value + SELF(PartyMember)->vars[1] * i;
        angle                        = (SELF(PartyMember)->vars[2] + ANGLE_90) & ANGLE_MASK;
        sway                         = FIXED_MUL(rsin(i << 7), 48);
        sway                         = FIXED_MUL(rsin(((i + SELF(PartyMember)->param.timer) & 0x3F) << 6), sway);
        g_ScratchPad.cells.halves[4] += FIXED_MUL(rsin(angle), sway);
        g_ScratchPad.cells.halves[5] += FIXED_MUL(rcos(angle), sway);
        g_ScratchPad.cells.halves[2] = g_ScratchPad.cells.halves[3];
        g_ScratchPad.cells.halves[3] = ratan2(g_ScratchPad.cells.halves[6] - g_ScratchPad.cells.halves[4],
                                              g_ScratchPad.cells.halves[7] - g_ScratchPad.cells.halves[5]) &
                                       ANGLE_MASK;
        prim                         = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        sway     = (g_ScratchPad.cells.halves[2] + ANGLE_90) & ANGLE_MASK;
        prim->x1 = g_ScratchPad.cells.halves[6] + FIXED_MUL(rsin(sway), 8);
        prim->y1 = g_ScratchPad.cells.halves[7] + FIXED_MUL(rcos(sway), 8);
        sway     = (g_ScratchPad.cells.halves[3] + ANGLE_90) & ANGLE_MASK;
        prim->x3 = g_ScratchPad.cells.halves[4] + FIXED_MUL(rsin(sway), 8);
        prim->y3 = g_ScratchPad.cells.halves[5] + FIXED_MUL(rcos(sway), 8);
        setXY0(prim, g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[7]);
        prim->x2 = g_ScratchPad.cells.halves[4];
        prim->y2 = g_ScratchPad.cells.halves[5];
        setRGB0(prim, grey, grey, grey);
        setRGB2(prim, grey, grey, grey);
        setRGB1(prim, red, green, blue);
        setRGB3(prim, red, green, blue);
        if (i == SELF(PartyMember)->timer) {
            setRGB2(prim, 1, 1, 1);
            setRGB3(prim, 1, 1, 1);
        }
        if (i == 1) {
            setRGB0(prim, 1, 1, 1);
            setRGB1(prim, 1, 1, 1);
        }
        GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(POLY_G4));
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        sway     = (g_ScratchPad.cells.halves[2] + ANGLE_90) & ANGLE_MASK;
        prim->x1 = g_ScratchPad.cells.halves[6] + FIXED_MUL(rsin(sway), g_ScratchPad.cells.halves[0]);
        prim->y1 = g_ScratchPad.cells.halves[7] + FIXED_MUL(rcos(sway), g_ScratchPad.cells.halves[0]);
        setXY0(prim, g_ScratchPad.cells.halves[6] + FIXED_MUL(rsin(sway), 8),
               g_ScratchPad.cells.halves[7] + FIXED_MUL(rcos(sway), 8));
        sway     = (g_ScratchPad.cells.halves[3] + ANGLE_90) & ANGLE_MASK;
        prim->x3 = g_ScratchPad.cells.halves[4] + FIXED_MUL(rsin(sway), g_ScratchPad.cells.halves[1]);
        prim->y3 = g_ScratchPad.cells.halves[5] + FIXED_MUL(rcos(sway), g_ScratchPad.cells.halves[1]);
        prim->x2 = g_ScratchPad.cells.halves[4] + FIXED_MUL(rsin(sway), 8);
        prim->y2 = g_ScratchPad.cells.halves[5] + FIXED_MUL(rcos(sway), 8);
        setRGB0(prim, red, green, blue);
        setRGB2(prim, red, green, blue);
        setRGB1(prim, 1, 1, 1);
        setRGB3(prim, 1, 1, 1);
        if (i == SELF(PartyMember)->timer) {
            setRGB2(prim, 1, 1, 1);
            setRGB3(prim, 1, 1, 1);
        }
        if (i == 1) {
            setRGB0(prim, 1, 1, 1);
            setRGB1(prim, 1, 1, 1);
        }
        GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(POLY_G4));
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        sway = (g_ScratchPad.cells.halves[2] - ANGLE_90) & ANGLE_MASK;
        setXY0(prim, g_ScratchPad.cells.halves[6] + FIXED_MUL(rsin(sway), 8),
               g_ScratchPad.cells.halves[7] + FIXED_MUL(rcos(sway), 8));
        sway     = (g_ScratchPad.cells.halves[3] - ANGLE_90) & ANGLE_MASK;
        prim->x2 = g_ScratchPad.cells.halves[4] + FIXED_MUL(rsin(sway), 8);
        prim->y2 = g_ScratchPad.cells.halves[5] + FIXED_MUL(rcos(sway), 8);
        prim->x1 = g_ScratchPad.cells.halves[6];
        prim->y1 = g_ScratchPad.cells.halves[7];
        prim->x3 = g_ScratchPad.cells.halves[4];
        prim->y3 = g_ScratchPad.cells.halves[5];
        setRGB1(prim, grey, grey, grey);
        setRGB3(prim, grey, grey, grey);
        setRGB0(prim, red, green, blue);
        setRGB2(prim, red, green, blue);
        if (i == SELF(PartyMember)->timer) {
            setRGB2(prim, 1, 1, 1);
            setRGB3(prim, 1, 1, 1);
        }
        if (i == 1) {
            setRGB0(prim, 1, 1, 1);
            setRGB1(prim, 1, 1, 1);
        }
        GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(POLY_G4));
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        sway = (g_ScratchPad.cells.halves[2] - ANGLE_90) & ANGLE_MASK;
        setXY2(prim, g_ScratchPad.cells.halves[6] + FIXED_MUL(rsin(sway), g_ScratchPad.cells.halves[0]),
               g_ScratchPad.cells.halves[7] + FIXED_MUL(rcos(sway), g_ScratchPad.cells.halves[0]),
               g_ScratchPad.cells.halves[6] + FIXED_MUL(rsin(sway), 8),
               g_ScratchPad.cells.halves[7] + FIXED_MUL(rcos(sway), 8));
        sway     = (g_ScratchPad.cells.halves[3] - ANGLE_90) & ANGLE_MASK;
        prim->x2 = g_ScratchPad.cells.halves[4] + FIXED_MUL(rsin(sway), g_ScratchPad.cells.halves[1]);
        prim->y2 = g_ScratchPad.cells.halves[5] + FIXED_MUL(rcos(sway), g_ScratchPad.cells.halves[1]);
        prim->x3 = g_ScratchPad.cells.halves[4] + FIXED_MUL(rsin(sway), 8);
        prim->y3 = g_ScratchPad.cells.halves[5] + FIXED_MUL(rcos(sway), 8);
        setRGB1(prim, red, green, blue);
        setRGB3(prim, red, green, blue);
        setRGB0(prim, 1, 1, 1);
        setRGB2(prim, 1, 1, 1);
        if (i == SELF(PartyMember)->timer) {
            setRGB2(prim, 1, 1, 1);
            setRGB3(prim, 1, 1, 1);
        }
        if (i == 1) {
            setRGB0(prim, 1, 1, 1);
            setRGB1(prim, 1, 1, 1);
        }
        GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(POLY_G4));
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_FOREGROUND, tpage);
}

/* func_801EFF40 */
MATCH static void BMagic_HolocaustSlotUpdate(void) {
    SYS_DISPATCH_TASK((s_BMagicHolocaustBeamStepHandlers + 4), mode, g_Self);
}

/* func_801EFF84 */
MATCH static void BMagic_HolocaustSparkUpdate(void) {
    s32 tpage;

    SYS_DISPATCH_BYTE((s_BMagicHolocaustBeamStepHandlers + 5), SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
        Battle_ProjectRange();
        BMagic_HolocaustSparkDraw();
        tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    }
}

/* func_801F00D4 */
MATCH static void BMagic_HolocaustSparkPlace(void) {
    s32 value;
    s32 value2;
    u8  value3;

    value3                       = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = value3;
    if (!(value3 & BYTE_MASK)) {
        SELF(PartyMember)->vars[2]     = 0x40000;
        SELF(PartyMember)->vars[5]     = 0x20000;
        value2                         = RANDOM_MASK(0xF) + 0x1C;
        value                          = (SELF(PartyMember)->param.timer & 0x1F) << 7;
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + (rsin(value) * value2);
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + (rcos(value) * value2);
        SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed;
        SELF(PartyMember)->tint.rgb.r  = RANDOM_MASK(7) + 5;
        SELF(PartyMember)->tint.rgb.g  = RANDOM_MASK(7) + 5;
        SELF(PartyMember)->tint.rgb.b  = RANDOM_MASK(7) + 5;
        SELF(PartyMember)->arg.count   = 0x10;
        SELF(PartyMember)->timer       = 16;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F023C */
MATCH static void BMagic_HolocaustSparkRise(void) {
    PartyMember* member = SELF(PartyMember);
    u8           timer  = member->arg.count - 1;
    s32          rise   = member->vars[2] + member->vars[5];
    member->arg.count   = timer;
    member->vars[2]     = rise;
    member->pos.z.fixed += rise;
    if (timer == 0) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F029C */
MATCH static void BMagic_HolocaustSparkEnd(void) {
    PartyMember* member = SELF(PartyMember);
    u8           timer  = member->timer - 1;
    s32          rise   = member->vars[2] + member->vars[5];
    member->timer       = timer;
    member->vars[2]     = rise;
    member->pos.z.fixed += rise;
    if (timer == 0) {
        g_BattleEffectBattler->param.timer -= 1;
        Actor_Clear();
    }
}

/* func_801F030C */
MATCH static void BMagic_HolocaustSparkDraw(void) {
    POLY_G3* prim;
    SVECTOR* edge;
    s32      radius;
    s32      r;
    s32      g;
    s32      b;
    u8       i;

    g_ScratchPadVectors[0].vx = SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(0), 32);
    g_ScratchPadVectors[0].vy = SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(0), 32);
    r                         = (s8)SELF(PartyMember)->tint.rgb.r * SELF(PartyMember)->timer;
    g                         = (s8)SELF(PartyMember)->tint.rgb.g * SELF(PartyMember)->timer;
    b                         = (s8)SELF(PartyMember)->tint.rgb.b * SELF(PartyMember)->timer;
    i                         = 1;
    edge                      = &g_ScratchPadVectors[0];
    radius                    = 32;
    do {
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY3(prim, SELF(PartyMember)->screen_x.value, SELF(PartyMember)->screen_y.value, edge->vx, edge->vy,
               edge->vx = SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(i << 9), radius),
               edge->vy = SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(i << 9), radius));
        setRGB0(prim, r, g, b);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, 1, 1, 1);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G3));
        i++;
    } while (i < 9);
}

/* func_801F0500 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* func_801F0564 */
#include "overlays/bmagic/shared/Actor_Clear.inc.c"

/* D_801EEC04 */
static const BMagicHolocaustStepHandlers s_BMagicHolocaustStepHandlers = {
    {BMagic_HolocaustStart, Effect_RequestTargetOnTimerZero, Effect_MarkDamagedOnZeroTick}
};

/* D_801F05B4 */
PORT(const) Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_HolocaustBeamUpdate};

/* D_801F05B8 */
static PORT(const) Callback s_BMagicHolocaustBeamStepHandlers[BMAGIC_HOLOCAUST_BEAM_STEP_COUNT] = {
    BMagic_HolocaustBeamAim,   Effect_CountUpTimerByTwoAndStep, BMagic_HolocaustBeamSpawnSparks,
    BMagic_HolocaustBeamEnd,   BMagic_HolocaustSparkUpdate,     BMagic_HolocaustSparkPlace,
    BMagic_HolocaustSparkRise, BMagic_HolocaustSparkEnd};

/* D_801F05D8 */
BattleEffect g_BMagicHolocaustEffects[BMAGIC_HOLOCAUST_EFFECT_COUNT] = {0};
