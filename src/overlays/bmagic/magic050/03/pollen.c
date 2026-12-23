#include "magic050_03.h"

#define BMAGIC_POLLEN_MOTE_STEP_COUNT 3

static PORT(const) Callback s_BMagicPollenMoteStepHandlers[BMAGIC_POLLEN_MOTE_STEP_COUNT];

/* func_801EEC10 */
#include "overlays/bmagic/shared/BMagic_DispatchMode.inc.c"

/* func_801EEC70 */
MATCH void BMagic_PollenStart(void) {
    PartyMember* work;
    u32          slot;
    u8           i;

    SELF(PartyMember)->param.timer = 0;
    Battle_CenterCamera();
    SELF(PartyMember)->facing      = g_BattleEffectBattler->facing;
    SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->header.mode += 1;
    i = 0;
    do {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 4) & BYTE_MASK;
        work                               = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = 0;
        g_BattleEffects[slot].param.timer  = i;
        g_BattleEffects[slot].target.party = work;
        g_BattleEffects[slot].arg.count    = g_BMagicPollenMoteDelays[i] + 1;
        g_BattleEffects[slot].facing       = SELF(PartyMember)->facing;
        COORD3_COPY(g_BattleEffects[slot].pos, SELF(PartyMember)->pos);
        SELF(PartyMember)->param.timer += 1;
        i++;
    } while (i < 10);
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

/* func_801EEDF8 */
MATCH void BMagic_PollenSounds(void) {
    s32 cue;
    s32 timer;
    u8  timer_next;

    timer = SELF(PartyMember)->arg.count;
    if (timer != 16) {
        if (timer < 17) {
            cue = 0x101;
            if (timer != 8) {
            } else {
                goto next_step;
            }
        } else {
            cue = 0x101;
            if (timer != 24) {
            } else {
                goto next_step;
            }
        }
    } else {
        cue = 0x102;
    next_step:
        SND_SEQueueSelection(cue);
    }
    timer_next                   = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = timer_next;
    if ((timer_next & BYTE_MASK) == 25) {
        SELF(PartyMember)->header.mode += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EEF08 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_PollenMoteDrawFan(void);
static void BMagic_PollenMoteDrawRing(void);

static void BMagic_PollenMoteDrawSparks(void);

/* func_801EEF4C */
MATCH void BMagic_PollenMoteUpdate(void) {
    SYS_DISPATCH_BYTE(s_BMagicPollenMoteStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.step != 0 && SELF(PartyMember)->header.flags != 0) {
        Battle_ProjectRange();
        BMagic_PollenMoteDrawFan();
        BMagic_PollenMoteDrawRing();
        BMagic_PollenMoteDrawSparks();
    }
}

/* func_801EEFDC */
MATCH static void BMagic_PollenMoteStart(void) {
    PartyMember* member;
    PartyMember* next;
    u8           timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        next          = SELF(PartyMember);
        next->vars[0] = g_BMagicPollenMoteOffsets[next->param.timer].x;
        next->vars[1] = g_BMagicPollenMoteOffsets[next->param.timer].y;
        Effect_RotatePosition(next);
        member              = SELF(PartyMember);
        member->pos.x.fixed = g_AreaScrollTargetX + member->vars[0];
        member->pos.y.fixed = g_AreaScrollTargetY + member->vars[1];
        if (member->param.timer == 0) {
            Battle_ApplyDamageFlags(g_Battle.target_selector, 0x10);
        }
        SELF(PartyMember)->arg.count = 32;
        SELF(PartyMember)->timer     = 2;
        SELF(PartyMember)->header.step += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountUpTimerByTwoAndStep.inc.c"

/* func_801EF138 */
MATCH static void BMagic_PollenMoteFade(void) {
    PartyMember* work;
    u8           count;

    work = SELF(PartyMember);
    work->timer++;
    work            = SELF(PartyMember);
    count           = work->arg.count - 1;
    work->arg.count = count;
    if (count == 0) {
        g_BattleEffectBattler->param.timer--;
        Effect_Reset();
    }
}

/* Draws the ring of sixteen glowing triangles around the caster, sized by the timer. */
/* func_801EF1B0 */
MATCH static void BMagic_PollenMoteDrawFan(void) {
    POLY_G3* prim;
    s32      i;
    s32      tpage;

    g_ScratchPad.cells.words[0] = SELF(PartyMember)->timer;
    if (g_Battle.action_id == ABILITY_POLLEN) {
        g_ScratchPad.cells.words[2] = SELF(PartyMember)->arg.count * 3;
        g_ScratchPad.cells.words[3] = SELF(PartyMember)->arg.count;
    } else {
        g_ScratchPad.cells.words[2] = SELF(PartyMember)->arg.count * 5;
        g_ScratchPad.cells.words[3] = SELF(PartyMember)->arg.count;
    }
    for (i = 0; i < 16; i++) {
        tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY3(prim, SELF(PartyMember)->screen_x.value, SELF(PartyMember)->screen_y.value,
               SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(i << 8), g_ScratchPad.cells.words[0]),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(i << 8), g_ScratchPad.cells.words[0]),
               SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin((i + 1) << 8), g_ScratchPad.cells.words[0]),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos((i + 1) << 8), g_ScratchPad.cells.words[0]));
        if (g_Battle.action_id == ABILITY_POLLEN) {
            setRGB0(prim, g_ScratchPad.cells.words[3], g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2]);
            setRGB1(prim, g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2], 1);
            setRGB2(prim, g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2], 1);
        } else {
            setRGB0(prim, g_ScratchPad.cells.words[3], 1, g_ScratchPad.cells.words[2]);
            setRGB1(prim, g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[3], g_ScratchPad.cells.words[2]);
            setRGB2(prim, g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[3], g_ScratchPad.cells.words[2]);
        }
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G3));
    }
}

/* Draws the ring of sixteen glowing quads around the caster, from the timer out to half again its size. */
/* func_801EF4C4 */
MATCH static void BMagic_PollenMoteDrawRing(void) {
    POLY_G4* prim;
    s32      i;
    s32      tpage;

    g_ScratchPad.cells.words[0] = SELF(PartyMember)->timer;
    g_ScratchPad.cells.words[1] = SELF(PartyMember)->timer + SELF(PartyMember)->timer / 2;
    if (g_Battle.action_id == ABILITY_POLLEN) {
        g_ScratchPad.cells.words[2] = SELF(PartyMember)->arg.count * 4;
        g_ScratchPad.cells.words[3] = SELF(PartyMember)->arg.count;
    } else {
        g_ScratchPad.cells.words[2] = SELF(PartyMember)->arg.count * 6;
        g_ScratchPad.cells.words[3] = SELF(PartyMember)->arg.count;
    }
    for (i = 0; i < 16; i++) {
        tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY4(prim, SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(i << 8), g_ScratchPad.cells.words[0]),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(i << 8), g_ScratchPad.cells.words[0]),
               SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin((i + 1) << 8), g_ScratchPad.cells.words[0]),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos((i + 1) << 8), g_ScratchPad.cells.words[0]),
               SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(i << 8), g_ScratchPad.cells.words[1]),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(i << 8), g_ScratchPad.cells.words[1]),
               SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin((i + 1) << 8), g_ScratchPad.cells.words[1]),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos((i + 1) << 8), g_ScratchPad.cells.words[1]));
        if (g_Battle.action_id == ABILITY_POLLEN) {
            setRGB0(prim, g_ScratchPad.cells.words[3], g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[3]);
            setRGB1(prim, g_ScratchPad.cells.words[3], g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[3]);
        } else {
            setRGB0(prim, g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[3], g_ScratchPad.cells.words[2]);
            setRGB1(prim, g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[3], g_ScratchPad.cells.words[2]);
        }
        setRGB2(prim, 1, 1, 1);
        setRGB3(prim, 1, 1, 1);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G4));
    }
}

/* func_801EF898 */
MATCH static void BMagic_PollenMoteDrawSparks(void) {
    TILE_1* prim;
    s32     i;
    s32     tpage;

    g_ScratchPad.cells.words[0] = SELF(PartyMember)->timer * 3;
    g_ScratchPad.cells.words[2] = SELF(PartyMember)->arg.count * 6;
    g_ScratchPad.cells.words[3] = SELF(PartyMember)->arg.count;
    for (i = 0; i < 16; i++) {
        tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
        prim = GFX_CURSOR(TILE_1);
        SetTile1(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY0(prim, SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(i << 8), g_ScratchPad.cells.words[0]),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(i << 8), g_ScratchPad.cells.words[0]));
        if (g_Battle.action_id == ABILITY_POLLEN) {
            setRGB0(prim, g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[3]);
        } else {
            setRGB0(prim, g_ScratchPad.cells.words[2], g_ScratchPad.cells.words[3], g_ScratchPad.cells.words[2]);
        }
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(TILE_1));
    }
}

/* D_801EFA90 */
u8 g_BMagicPollenMoteDelays[BMAGIC_POLLEN_MOTE_DELAY_COUNT] ALIGNED(4) = {0x00, 0x08, 0x08, 0x10, 0x10, 0x10,
                                                                          0x18, 0x18, 0x18, 0x18, 0x00, 0x00};
/* D_801EFA9C */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4)       = {(Callback)BMagic_PollenMoteUpdate};
/* D_801EFAA0 */
Offset2  g_BMagicPollenMoteOffsets[BMAGIC_POLLEN_MOTE_OFFSET_COUNT] ALIGNED(4) = {
    {65536,  0      },
    {131072, 32768  },
    {131072, -32768 },
    {196608, 65536  },
    {196608, 0      },
    {196608, -65536 },
    {262144, 131072 },
    {262144, 65536  },
    {262144, -65536 },
    {262144, -131072}
};

/* D_801EFAF0 */
static PORT(const) Callback s_BMagicPollenMoteStepHandlers[BMAGIC_POLLEN_MOTE_STEP_COUNT] = {
    BMagic_PollenMoteStart, Effect_CountUpTimerByTwoAndStep, BMagic_PollenMoteFade};
