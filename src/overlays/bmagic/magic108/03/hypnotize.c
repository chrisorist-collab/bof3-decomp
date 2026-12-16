/* magic108: one source file; the bytes show no boundary inside this image. */
#include "magic108_03.h"

#define BMAGIC_HYPNOTIZE_CHILD_MODE_COUNT 6

static PORT(const) Callback s_BMagicHypnotizeChildModeHandlers[BMAGIC_HYPNOTIZE_CHILD_MODE_COUNT];

/* func_801EEC5C */
static void BMagic_HypnotizeStart(void);
/* func_801EF5C0 */
static void BMagic_HypnotizeForwardMatrix(void);
static void BMagic_HypnotizeDrawQuads(void);
/* func_801EF180 */
static void BMagic_HypnotizeReverseMatrix(void);
static void BMagic_HypnotizeDrawRays(void);

/* func_801EEC04 */
MATCH static void BMagic_HypnotizeTask(void) {
    Callback handlers[BMAGIC_TASK_PAIR_COUNT] = {BMagic_HypnotizeStart, Effect_PlayOnIdleTick};
    SYS_DISPATCH_TASK(handlers, mode, g_Self);
}

/* func_801EEC5C */
MATCH static void BMagic_HypnotizeStart(void) {
    PartyMember* src;
    u32          slot;

    src                                = g_Battle.selected_actor;
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 26) & BYTE_MASK;
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    g_BattleEffects[slot].facing       = src->facing;
    g_BattleEffects[slot].pos.x.fixed  = src->pos.x.fixed;
    g_BattleEffects[slot].pos.y.fixed  = src->pos.y.fixed;
    g_BattleEffects[slot].pos.z        = src->pos.z;
    SELF(PartyMember)->param.timer     = 0;
    SELF(PartyMember)->header.mode += 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_PlayOnIdleTick.inc.c"

/* func_801EED7C */
MATCH static void BMagic_HypnotizeChild(void) {
    SYS_DISPATCH_BYTE(s_BMagicHypnotizeChildModeHandlers, SELF(PartyMember)->header.mode);
    if (SELF(PartyMember)->header.flags != 0) {
        BMagic_HypnotizeForwardMatrix();
        BMagic_HypnotizeDrawQuads();
        PopMatrix();
        BMagic_HypnotizeReverseMatrix();
        BMagic_HypnotizeDrawRays();
        PopMatrix();
    }
}

/* func_801EEE0C */
MATCH static void BMagic_HypnotizeChildInit(void) {
    PartyMember* battler;
    u32          slot;

    SELF(PartyMember)->vars[0] = 0x20000;
    SELF(PartyMember)->vars[1] = 0;
    Effect_RotatePosition(SELF(PartyMember));
    SELF(PartyMember)->pos.x.fixed += SELF(PartyMember)->vars[0];
    SELF(PartyMember)->pos.y.fixed += SELF(PartyMember)->vars[1];
    COORD_INT(SELF(PartyMember)->pos.z) = COORD_INT(SELF(PartyMember)->pos.z) + 0xC0;
    SELF(PartyMember)->vars[3]          = SELF(PartyMember)->pos.x.fixed;
    SELF(PartyMember)->vars[4]          = SELF(PartyMember)->pos.y.fixed;
    SELF(PartyMember)->vars[5]          = SELF(PartyMember)->pos.z.fixed;
    slot                                = g_Battle.active_battler;
    if (slot < BATTLE_PARTY_CHARACTERS_COUNT) {
        battler = &g_Game.members[slot];
    } else {
        battler = (PartyMember*)&ENEMY_COMBATANT(slot);
    }
    SELF(PartyMember)->pos.x.fixed = battler->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed = battler->pos.y.fixed;
    SELF(PartyMember)->pos.z.fixed = battler->pos.z.fixed + TO_COORD(192);
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->timer       = 0;
    SELF(PartyMember)->header.mode += 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

/* func_801EEF48 */
MATCH static void BMagic_HypnotizeChildFly(void) {
    VECTOR vec;

    SELF(PartyMember)->timer += 1;
    vec.vx = (SELF(PartyMember)->vars[3] >> 9) - AREA_CELL_ORIGIN;
    vec.vy = (SELF(PartyMember)->vars[4] >> 9) - AREA_CELL_ORIGIN;
    vec.vz = SELF(PartyMember)->vars[5] >> 0x11;
    /* The retail build passes the never-written pad slot in the vector. */
    Battle_StepRangeToward(vec, 0x20);
    if (Battle_IsPointInRangeDepth(SELF(PartyMember)->vars[3], SELF(PartyMember)->vars[4], SELF(PartyMember)->vars[5],
                                   0x8000) != 0) {
        SELF(PartyMember)->header.mode += 1;
    }
}

/* func_801EF020 */
MATCH static void BMagic_HypnotizeChildChime(void) {
    u8 ticks;

    ticks                    = SELF(PartyMember)->timer + 1;
    SELF(PartyMember)->timer = ticks;
    if (!(ticks & 0x1F)) {
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
        SELF(PartyMember)->timer = 0;
        SELF(PartyMember)->header.mode += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_AdvanceOnTick.inc.c"

/* func_801EF0E0 */
MATCH static void BMagic_HypnotizeChildHold(void) {
    u8 timer;

    timer                    = SELF(PartyMember)->timer + 1;
    SELF(PartyMember)->timer = timer;
    if (timer == 96) {
        SELF(PartyMember)->header.mode = SELF(PartyMember)->header.mode + 1;
    }
}

/* func_801EF130 */
MATCH static void BMagic_HypnotizeChildEnd(void) {
    u8 timer_next;

    timer_next               = SELF(PartyMember)->timer + 1;
    SELF(PartyMember)->timer = timer_next;
    if ((timer_next & BYTE_MASK) == 0x80) {
        g_BattleEffectBattler->param.timer = 0xFF;
        Effect_Reset();
    }
}

/* func_801EF180 */
MATCH static void BMagic_HypnotizeReverseMatrix(void) {
    SVECTOR pos;
    SVECTOR rot;
    MATRIX  matrix;
    s32     flags;

    PushMatrix();
    switch (SELF(PartyMember)->facing) {
        case 0: {
            u8 timer;

            timer  = SELF(PartyMember)->timer;
            rot.vy = 0;
            rot.vz = ANGLE_180;
            rot.vx = (~timer & 0x1F) << 7;
            break;
        }
        case 1: {
            u8 timer;

            rot.vx = 0;
            timer  = SELF(PartyMember)->timer;
            rot.vz = ANGLE_270;
            rot.vy = (~timer & 0x1F) << 7;
            break;
        }
        case 2: {
            u8 timer;

            timer  = SELF(PartyMember)->timer;
            rot.vy = 0;
            rot.vz = 0;
            rot.vx = (~timer & 0x1F) << 7;
            break;
        }
        case 3: {
            u8 timer;

            rot.vx = 0;
            timer  = SELF(PartyMember)->timer;
            rot.vz = ANGLE_90;
            rot.vy = (~timer & 0x1F) << 7;
            break;
        }
    }
    BMAGIC_PROJECT_ACTOR_MATRIX(SELF(PartyMember));
}

/* Draws a fan of projected LINE_F2 rays, one per count up to the effect counter 0x09. */
/* func_801EF2D4 */
MATCH static void BMagic_HypnotizeDrawRays(void) {
    LINE_F2* prim;
    s32      p;
    s32      flag;
    s32      semi;
    s32      tpage;
    s32      i;

    semi                        = SELF(PartyMember)->header.mode == 5;
    g_ScratchPad.cells.words[0] = 0;
    setVector(&g_ScratchPadVectors[0], SELF(PartyMember)->timer, FIXED_MUL(rcos(0), g_ScratchPad.cells.words[0]),
              FIXED_MUL(rsin(0), g_ScratchPad.cells.words[0]));
    for (i = 1; g_ScratchPad.cells.words[0] < SELF(PartyMember)->arg.count; i++) {
        tpage = getTPage(TPAGE_DEPTH_4BIT, semi, 320, 256);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 0, sizeof(DR_MODE));
        prim = GFX_CURSOR(LINE_F2);
        SetLineF2(prim);
        SetSemiTrans(prim, semi);
        RotTransPers(&g_ScratchPadVectors[0], (s32*)&prim->x0, &p, &flag);
        if (i < SELF(PartyMember)->timer) {
            g_ScratchPadVectors[0].vx = SELF(PartyMember)->timer - i;
        } else {
            g_ScratchPadVectors[0].vx = 0;
        }
        g_ScratchPadVectors[0].vy = FIXED_MUL(rcos(i << 7), g_ScratchPad.cells.words[0]);
        g_ScratchPadVectors[0].vz = FIXED_MUL(rsin(i << 7), g_ScratchPad.cells.words[0]);
        RotTransPers(&g_ScratchPadVectors[0], (s32*)&prim->x1, &p, &flag);
        if (SELF(PartyMember)->header.mode == 5) {
            g_ScratchPad.cells.words[1] = 0x60 - (SELF(PartyMember)->timer - 0x60) * 3;
            g_ScratchPad.cells.words[3] = 0x40 - (SELF(PartyMember)->timer - 0x60) * 2;
            setRGB0(prim, g_ScratchPad.cells.words[3], g_ScratchPad.cells.words[1], g_ScratchPad.cells.words[3]);
        } else {
            setRGB0(prim, 0x80, 0xC0, 0x80);
        }
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 0, sizeof(LINE_F2));
        g_ScratchPad.cells.words[0]++;
    }
}

/* func_801EF5C0 */
MATCH static void BMagic_HypnotizeForwardMatrix(void) {
    SVECTOR pos;
    SVECTOR rot;
    MATRIX  matrix;
    s32     flags;
    u8      angle;

    PushMatrix();
    if (SELF(PartyMember)->facing & 0x1) {
        rot.vx = 0;
        angle  = SELF(PartyMember)->timer & 0x1F;
        rot.vy = (s16)(angle << 7);
        rot.vz = 1024;
    } else {
        angle = SELF(PartyMember)->timer & 0x1F;
        setVector(&rot, (s16)(angle << 7), 0, 0);
    }
    BMAGIC_PROJECT_ACTOR_MATRIX(SELF(PartyMember));
}

/* Draws two semi-transparent diamonds as projected POLY_G4 quads. */
/* func_801EF6C0 */
MATCH static void BMagic_HypnotizeDrawQuads(void) {
    POLY_G4* prim;
    s32      p;
    s32      flag;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 0, sizeof(DR_MODE));
    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    if (SELF(PartyMember)->header.mode == 1) {
        g_ScratchPad.cells.words[0] = SELF(PartyMember)->timer * 8;
        if (g_ScratchPad.cells.words[0] > 0xC0) {
            g_ScratchPad.cells.words[0] = 0xC0;
        }
    } else {
        g_ScratchPad.cells.words[0] = 0xC0;
    }
    setVector(&g_ScratchPadVectors[0], 0, FIXED_MUL(rcos(ANGLE_45), g_ScratchPad.cells.words[0]),
              FIXED_MUL(rsin(ANGLE_45), g_ScratchPad.cells.words[0]));
    setVector(&g_ScratchPadVectors[1], 0, FIXED_MUL(rcos(0x600), g_ScratchPad.cells.words[0]),
              FIXED_MUL(rsin(0x600), g_ScratchPad.cells.words[0]));
    setVector(&g_ScratchPadVectors[2], 0, FIXED_MUL(rcos(0xE00), g_ScratchPad.cells.words[0]),
              FIXED_MUL(rsin(0xE00), g_ScratchPad.cells.words[0]));
    setVector(&g_ScratchPadVectors[3], 0, FIXED_MUL(rcos(0xA00), g_ScratchPad.cells.words[0]),
              FIXED_MUL(rsin(0xA00), g_ScratchPad.cells.words[0]));
    RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3],
                  (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &p, &flag);
    if (SELF(PartyMember)->header.mode == 5) {
        g_ScratchPad.cells.words[1] = 0x60 - (SELF(PartyMember)->timer - 0x60) * 3;
    } else {
        g_ScratchPad.cells.words[1] = 0x60;
    }
    setRGB0(prim, g_ScratchPad.cells.words[1], 1, g_ScratchPad.cells.words[1]);
    setRGB1(prim, g_ScratchPad.cells.words[1], g_ScratchPad.cells.words[1], 1);
    setRGB2(prim, g_ScratchPad.cells.words[1], 1, g_ScratchPad.cells.words[1]);
    setRGB3(prim, g_ScratchPad.cells.words[1], 1, 1);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 0, sizeof(POLY_G4));
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 0, sizeof(DR_MODE));
    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setVector(&g_ScratchPadVectors[0], 0, FIXED_MUL(rcos(0), g_ScratchPad.cells.words[0]),
              FIXED_MUL(rsin(0), g_ScratchPad.cells.words[0]));
    setVector(&g_ScratchPadVectors[1], 0, FIXED_MUL(rcos(ANGLE_90), g_ScratchPad.cells.words[0]),
              FIXED_MUL(rsin(ANGLE_90), g_ScratchPad.cells.words[0]));
    setVector(&g_ScratchPadVectors[2], 0, FIXED_MUL(rcos(ANGLE_270), g_ScratchPad.cells.words[0]),
              FIXED_MUL(rsin(ANGLE_270), g_ScratchPad.cells.words[0]));
    setVector(&g_ScratchPadVectors[3], 0, FIXED_MUL(rcos(ANGLE_180), g_ScratchPad.cells.words[0]),
              FIXED_MUL(rsin(ANGLE_180), g_ScratchPad.cells.words[0]));
    RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3],
                  (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &p, &flag);
    setRGB0(prim, g_ScratchPad.cells.words[1], 1, g_ScratchPad.cells.words[1]);
    setRGB1(prim, g_ScratchPad.cells.words[1], g_ScratchPad.cells.words[1], 1);
    setRGB2(prim, g_ScratchPad.cells.words[1], 1, g_ScratchPad.cells.words[1]);
    setRGB3(prim, g_ScratchPad.cells.words[1], 1, 1);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 0, sizeof(POLY_G4));
}

/* D_801EFC9C */
static PORT(const) Callback s_BMagicHypnotizeChildModeHandlers[BMAGIC_HYPNOTIZE_CHILD_MODE_COUNT] = {
    BMagic_HypnotizeChildInit, BMagic_HypnotizeChildFly,  BMagic_HypnotizeChildChime,
    Effect_AdvanceOnTick,      BMagic_HypnotizeChildHold, BMagic_HypnotizeChildEnd};
