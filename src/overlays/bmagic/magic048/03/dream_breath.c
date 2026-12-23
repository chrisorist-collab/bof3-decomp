/* magic048: one source file; the bytes show no boundary inside this image. */
#include "magic048_03.h"

#define BMAGIC_DREAM_BREATH_MOTE_STEP_COUNT 3

static PORT(const) Callback s_BMagicDreamBreathMoteStepHandlers[BMAGIC_DREAM_BREATH_MOTE_STEP_COUNT];

#include "overlays/bmagic/shared/BMagic_DispatchMode.inc.c"

/* func_801EEC70 */
MATCH void BMagic_DreamBreathStart(void) {
    PartyMember* work;
    u32          slot;
    u8           i;

    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->facing      = g_BattleEffectBattler->facing;
    WorldPos_Copy(&SELF(PartyMember)->pos, &g_BattleEffectBattler->pos);
    SELF(PartyMember)->arg.count = 10;
    SELF(PartyMember)->header.mode += 1;
    i = 0;
    do {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 30) & BYTE_MASK;
        work                               = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = 0;
        g_BattleEffects[slot].param.timer  = i;
        g_BattleEffects[slot].arg.count    = ((i ^ 0xF) - 3) * 8;
        g_BattleEffects[slot].target.party = work;
        g_BattleEffects[slot].facing       = SELF(PartyMember)->facing;
        SELF(PartyMember)->param.timer += 1;
        i++;
    } while (i < 12);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountDownTimerQueueEffect.inc.c"

#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EEE70 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_DreamBreathMotePushMatrix(void);
static void BMagic_DreamBreathMoteDraw(void);
static void BMagic_DreamBreathTargetMeanZ(void);

/* func_801EEEB4 */
MATCH static void BMagic_DreamBreathMoteUpdate(void) {
    SYS_DISPATCH_BYTE(s_BMagicDreamBreathMoteStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.step != 0 && SELF(PartyMember)->header.flags != 0) {
        BMagic_DreamBreathMotePushMatrix();
        BMagic_DreamBreathMoteDraw();
        PopMatrix();
    }
}

/* func_801EEF3C */
MATCH void BMagic_DreamBreathMoteStart(void) {
    PartyMember* member;
    s32          scroll;
    u8           count;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if ((count & BYTE_MASK) == 0) {
        BMagic_DreamBreathTargetMeanZ();
        SELF(PartyMember)->vars[0] = 0x10000;
        SELF(PartyMember)->vars[1] = 0;
        Effect_RotatePosition(SELF(PartyMember));
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + SELF(PartyMember)->vars[0];
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + SELF(PartyMember)->vars[1];
        SELF(PartyMember)->vars[0]     = 0x80000;
        SELF(PartyMember)->vars[1]     = 0;
        Effect_RotatePosition(SELF(PartyMember));
        member = SELF(PartyMember);
        member->vars[0] += g_AreaScrollTargetX;
        member->vars[2] = COORD_INT(member->pos.z) + 0x100;
        scroll          = g_AreaScrollTargetY;
        FAKE_ORDER_FENCE(); /* FAKE: preserves the retail instruction order. */
        member->vars[1] += scroll;
        COORD_INT(member->pos.z) = COORD_INT(g_BattleEffectBattler->pos.z) + 0x100;
        member->arg.count        = 0;
        SELF(PartyMember)->timer = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF05C */
MATCH static void BMagic_DreamBreathMoteFly(void) {
    VECTOR pos;

    SELF(PartyMember)->arg.count += 1;
    setVector(&pos, (SELF(PartyMember)->vars[0] >> 9) - AREA_CELL_ORIGIN,
              (SELF(PartyMember)->vars[1] >> 9) - AREA_CELL_ORIGIN, SELF(PartyMember)->vars[2] >> 1);
    Battle_StepRangeToward(pos, 0x10);
    if (SELF(PartyMember)->timer != 16) {
        SELF(PartyMember)->timer += 1;
    }
    if (Battle_IsPointInRangeDepth(SELF(PartyMember)->vars[0], SELF(PartyMember)->vars[1],
                                   SELF(PartyMember)->pos.z.fixed, 0x60000) != 0) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF158 */
MATCH void BMagic_DreamBreathMoteFade(void) {
    VECTOR pos;
    u8     count;

    setVector(&pos, (SELF(PartyMember)->vars[0] >> 9) - AREA_CELL_ORIGIN,
              (SELF(PartyMember)->vars[1] >> 9) - AREA_CELL_ORIGIN, SELF(PartyMember)->vars[2] >> 1);
    Battle_StepRangeToward(pos, 0x10);
    SELF(PartyMember)->arg.count = SELF(PartyMember)->arg.count + 1;
    count                        = SELF(PartyMember)->timer - 1;
    SELF(PartyMember)->timer     = count;
    if (!(count & BYTE_MASK)) {
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

/* Draw the magic048 ring as 32 shaded quads standing between two radii round the effect, tinted at the outer edge by the timer. */
/* func_801EF234 */
MATCH static void BMagic_DreamBreathMoteDraw(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->arg.count * 4;
    g_ScratchPad.cells.halves[2] = SELF(PartyMember)->arg.count * 6;
    if (SELF(PartyMember)->arg.count >= 9) {
        g_ScratchPad.cells.halves[2] += RANDOM_MASK(0xF);
    }
    g_ScratchPad.cells.halves[3] = SELF(PartyMember)->timer * 8;
    g_ScratchPad.cells.halves[4] = SELF(PartyMember)->timer * 4;
    /* FAKE: the first corner through the scratchpad view keeps the base register on the second corner, as retail does; through g_ScratchPadVectors it moves to the first. */
    g_ScratchPad.vectors[0].vx   = 0;
    setVector(&g_ScratchPadVectors[1], 0, FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[2]),
              FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[2]));
    g_ScratchPadVectors[2].vx = 0;
    setVector(&g_ScratchPadVectors[3], 0, FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[1]),
              FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[1]));
    for (i = 1; i <= 32; i++) {
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz;
        g_ScratchPadVectors[1].vy = FIXED_MUL(rcos(i << 7), g_ScratchPad.cells.halves[2]);
        g_ScratchPadVectors[1].vz = FIXED_MUL(rsin(i << 7), g_ScratchPad.cells.halves[2]);
        g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy;
        g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz;
        g_ScratchPadVectors[3].vy = FIXED_MUL(rcos(i << 7), g_ScratchPad.cells.halves[1]);
        g_ScratchPadVectors[3].vz = FIXED_MUL(rsin(i << 7), g_ScratchPad.cells.halves[1]);
        setRGB0(prim, 1, 1, 1);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[4]);
        setRGB3(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[4]);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G4));
    }
}

/* func_801EF5C8 */
MATCH static void BMagic_DreamBreathMotePushMatrix(void) {
    SVECTOR pos;
    SVECTOR rot;
    MATRIX  matrix;
    s32     flags;

    PushMatrix();
    setVector(&rot, 0, 0,
              ratan2(SELF(PartyMember)->vars[1] - SELF(PartyMember)->pos.y.fixed,
                     SELF(PartyMember)->vars[0] - SELF(PartyMember)->pos.x.fixed) &
                  ANGLE_MASK);
    BMAGIC_PROJECT_ACTOR_MATRIX(SELF(PartyMember));
}

/* func_801EF6A0 */
MATCH static void BMagic_DreamBreathTargetMeanZ(void) {
    u8   i;
    s32* sum;
    s32* enemy_sum;
    s32* party_sum;

    /* The effect takes the mean z of the unblocked battlers on the targeted side; the scratchpad keeps the sum and the count. */
    sum                         = &g_ScratchPad.cells.words[0];
    g_ScratchPad.cells.words[1] = 0;
    *sum                        = 0;
    if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
        i         = 0;
        enemy_sum = sum;
        for (; i < 8; i++) {
            if (!Battle_SlotIsBlocked((u8)(i + BATTLE_PARTY_CHARACTERS_COUNT))) {
                enemy_sum[0] += COORD_INT(g_BattleEnemyBattlers[i].pos.z);
                enemy_sum[1] += 1;
            }
        }
    } else {
        i         = 0;
        party_sum = sum;
        for (; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
            if (!Battle_SlotIsBlocked(i)) {
                party_sum[0] += COORD_INT(g_Game.members[i].pos.z);
                party_sum[1] += 1;
            }
        }
    }
    COORD_INT(SELF(PartyMember)->pos.z) = Seam_SafeDiv(g_ScratchPad.cells.words[0], g_ScratchPad.cells.words[1]);
}

/* D_801EF818 */
PORT(const) Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_DreamBreathMoteUpdate};

/* D_801EF81C */
static PORT(const) Callback s_BMagicDreamBreathMoteStepHandlers[BMAGIC_DREAM_BREATH_MOTE_STEP_COUNT] = {
    BMagic_DreamBreathMoteStart, BMagic_DreamBreathMoteFly, BMagic_DreamBreathMoteFade};
