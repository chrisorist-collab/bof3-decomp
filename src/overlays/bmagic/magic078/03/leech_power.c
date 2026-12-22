#include "magic078_03.h"

#define BMAGIC_MAGIC078_VALUE_COUNT      16
#define BMAGIC_MAGIC078_LINE_VALUE_COUNT 12

static void BMagic_LeechPowerStart(void);

/* func_801EFEB8 */
static void BMagic_LeechPowerMatrix(void);
static void BMagic_LeechPowerProjectLine(LINE_F4* prim, s32* out, SVECTOR v0, SVECTOR v1, SVECTOR v2, SVECTOR v3);
static void BMagic_LeechPowerOrbDrawRings(void);

/* func_801EEC04 */
MATCH static void BMagic_LeechPowerTask(void) {
    Callback handlers[BMAGIC_TASK_PAIR_COUNT] = {BMagic_LeechPowerStart, Effect_PlayOnIdleTick};
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_BATTLE_SCENE, tpage);

    SYS_DISPATCH_BYTE(handlers, SELF(PartyMember)->header.mode);

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_BATTLE_SCENE, tpage);
}

/* func_801EECFC */
MATCH static void BMagic_LeechPowerStart(void) {
    PartyMember* actor;
    PartyMember* battler;
    u8           first;
    u8           slot;

    /* kept: retail rescales the slot index and re-reads g_BattleEffects at every store; a row pointer changes the bytes. */
    actor                               = g_Battle.selected_actor;
    first                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 0xD);
    g_BattleEffects[first].target.party = SELF(PartyMember);
    g_BattleEffects[first].header.mode  = 0;
    g_BattleEffects[first].arg.count    = 0;
    battler                             = g_BattleEffectBattler;
    g_BattleEffects[first].pos.x.fixed  = battler->pos.x.fixed;
    g_BattleEffects[first].pos.y.fixed  = battler->pos.y.fixed;
    g_BattleEffects[first].pos.z.fixed  = battler->pos.z.fixed + TO_COORD(512);
    slot                                = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 0xD);
    g_BattleEffects[slot].target.effect = &g_BattleEffects[first];
    g_BattleEffects[slot].linked        = SELF(PartyMember);
    g_BattleEffects[slot].header.mode   = 1;
    g_BattleEffects[slot].arg.count     = 0;
    g_BattleEffects[slot].pos.x.fixed   = actor->pos.x.fixed;
    g_BattleEffects[slot].pos.y.fixed   = actor->pos.y.fixed;
    g_BattleEffects[slot].pos.z.fixed   = actor->pos.z.fixed + TO_COORD(256);
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x00));
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->header.mode += 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_PlayOnIdleTick.inc.c"

/* func_801EEEE4 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_LeechPowerShellDraw(void);

/* func_801EEF28 */
MATCH static void BMagic_LeechPowerShellTask(void) {
    s32 tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_BATTLE_SCENE, tpage);

    if (SELF(PartyMember)->header.step < 3) {
        if ((g_FrameCount & BYTE_MASK) == 0x40) {
            SELF(PartyMember)->vars[0] = 0x1000;
        } else {
            SELF(PartyMember)->vars[0] = (g_FrameCount & 0x3F) << 6;
        }
    }

    SYS_DISPATCH_BYTE((g_BMagicEffectModeHandlers + 2), SELF(PartyMember)->header.step);

    if (g_BattleEffectBattler->param.timer != 0xFF) {
        BMagic_LeechPowerMatrix();
        BMagic_LeechPowerShellDraw();
        PopMatrix();
    }

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_BATTLE_SCENE, tpage);
}

/* func_801EF08C */
MATCH static void BMagic_LeechPowerShellGrow(void) {
    u8 count;

    count = SELF(PartyMember)->arg.count;
    if ((count & BYTE_MASK) == 0xC) {
        SELF(PartyMember)->timer = 15;
        SELF(PartyMember)->header.step += 1;
        return;
    }
    SELF(PartyMember)->arg.count = count + 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountDownAndStep.inc.c"

/* func_801EF12C */
MATCH static void BMagic_LeechPowerShellAim(void) {
    s32 angle;
    s32 target;
    s32 dir;

    angle = ratan2(g_Battle.selected_actor->pos.y.fixed - SELF(PartyMember)->pos.y.fixed,
                   g_Battle.selected_actor->pos.x.fixed - SELF(PartyMember)->pos.x.fixed);
    dir   = SELF(PartyMember)->vars[0];
    if (dir < 0) {
        dir += 0x3F;
    }
    dir >>= 6;
    target = angle & ANGLE_MASK;
    if (target < 0) {
        target += 0x3F;
    }
    if (dir == (target >> 6)) {
        SELF(PartyMember)->timer = 15;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF1CC */
MATCH static void BMagic_LeechPowerSignal(void) {
    u8 count;

    count                    = SELF(PartyMember)->timer - 1;
    SELF(PartyMember)->timer = count;
    if (count == 0) {
        g_BattleEffectBattler->param.timer = 1;
        SELF(PartyMember)->header.step     = SELF(PartyMember)->header.step + 1;
    }
}

/* func_801EF228 */
MATCH static void BMagic_LeechPowerShellWaitOrb(void) {
    if (g_BattleEffectBattler->param.timer == 2) {
        SELF(PartyMember)->timer = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF278 */
MATCH static void BMagic_LeechPowerRamp(void) {
    SELF(PartyMember)->timer += 8;
    if (SELF(PartyMember)->timer >= 129U) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF2CC */
MATCH static void BMagic_LeechPowerShellEnd(void) {
    u8 count;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        g_BattleEffectBattler->param.timer = 0xFF;
        Effect_Reset();
    }
}

/* Draws the two leech rings and the centre quads and links both primitive runs into the map cell by depth. */
/* func_801EF318 */
MATCH static void BMagic_LeechPowerShellDraw(void) {
    POLY_F4* prim;
    s32      ring;
    u8*      base;
    u8*      line_base;
    s32      values[BMAGIC_MAGIC078_VALUE_COUNT];
    s32      line_values[BMAGIC_MAGIC078_LINE_VALUE_COUNT];
    s32      depth;
    s32      flag;
    LINE_F4* line;
    s32      seg;
    s32      tpage;
    s32      x;
    s32      y;

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));

    base                        = g_GfxPrimCursor;
    line_base                   = base + 16 * sizeof(POLY_F4);
    line                        = (LINE_F4*)line_base;
    g_ScratchPad.cells.words[0] = SELF(PartyMember)->arg.count * 10;
    g_ScratchPad.cells.words[1] = SELF(PartyMember)->arg.count * 7;

    for (ring = 0; ring < 2; ring++) {
        g_ScratchPadVectors[1].vx = FIXED_MUL(rcos(g_BMagicLeechPowerBandAngles[ring]), g_ScratchPad.cells.words[1]);
        g_ScratchPadVectors[1].vy =
            FIXED_MUL(rcos(0x180), FIXED_MUL(rsin(g_BMagicLeechPowerBandAngles[ring]), g_ScratchPad.cells.words[0]));
        g_ScratchPadVectors[1].vz =
            FIXED_MUL(rsin(0x180), FIXED_MUL(rsin(g_BMagicLeechPowerBandAngles[ring]), g_ScratchPad.cells.words[0]));
        g_ScratchPadVectors[3].vx =
            FIXED_MUL(rcos(g_BMagicLeechPowerBandAngles[ring + 1]), g_ScratchPad.cells.words[1]);
        g_ScratchPadVectors[3].vy = FIXED_MUL(
            rcos(0x180), FIXED_MUL(rsin(g_BMagicLeechPowerBandAngles[ring + 1]), g_ScratchPad.cells.words[0]));
        g_ScratchPadVectors[3].vz = FIXED_MUL(
            rsin(0x180), FIXED_MUL(rsin(g_BMagicLeechPowerBandAngles[ring + 1]), g_ScratchPad.cells.words[0]));
        for (seg = 1; seg < 7; seg++) {
            prim = GFX_CURSOR(POLY_F4);
            SetPolyF4(prim);
            PSX_SET_SEMI_TRANSPARENT(prim);

            g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx;
            g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy;
            g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz;
            g_ScratchPadVectors[1].vx =
                FIXED_MUL(rcos(g_BMagicLeechPowerBandAngles[ring]), g_ScratchPad.cells.words[1]);
            g_ScratchPadVectors[1].vy =
                FIXED_MUL(rcos(g_BMagicLeechPowerRingAngles[seg]),
                          FIXED_MUL(rsin(g_BMagicLeechPowerBandAngles[ring]), g_ScratchPad.cells.words[0]));
            g_ScratchPadVectors[1].vz =
                FIXED_MUL(rsin(g_BMagicLeechPowerRingAngles[seg]),
                          FIXED_MUL(rsin(g_BMagicLeechPowerBandAngles[ring]), g_ScratchPad.cells.words[0]));

            g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx;
            g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy;
            g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz;
            g_ScratchPadVectors[3].vx =
                FIXED_MUL(rcos(g_BMagicLeechPowerBandAngles[ring + 1]), g_ScratchPad.cells.words[1]);
            g_ScratchPadVectors[3].vy =
                FIXED_MUL(rcos(g_BMagicLeechPowerRingAngles[seg]),
                          FIXED_MUL(rsin(g_BMagicLeechPowerBandAngles[ring + 1]), g_ScratchPad.cells.words[0]));
            g_ScratchPadVectors[3].vz =
                FIXED_MUL(rsin(g_BMagicLeechPowerRingAngles[seg]),
                          FIXED_MUL(rsin(g_BMagicLeechPowerBandAngles[ring + 1]), g_ScratchPad.cells.words[0]));

            BMagic_LeechPowerProjectLine(line, &line_values[ring * 6 + (seg - 1)], g_ScratchPadVectors[0],
                                         g_ScratchPadVectors[1], g_ScratchPadVectors[3], g_ScratchPadVectors[2]);
            line++;
            values[ring * 6 + seg - 1] = RotAverage4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1],
                                                     &g_ScratchPadVectors[2], &g_ScratchPadVectors[3], (s32*)&prim->x0,
                                                     (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &depth, &flag);

            setRGB0(prim, 0x10, 0x10, 0x80);
            /* The flash brightens one segment per frame; from step 5 the segment fades with the timer. */
            if (SELF(PartyMember)->header.step == 3 && ((g_FrameCount & 0x1C) >> 2) == seg) {
                setRGB0(prim, 0x30, 0x30, 0x40);
            }
            if (SELF(PartyMember)->header.step >= 5) {
                setRGB0(prim, SELF(PartyMember)->timer + 0x10, 0x10, 0x80 - SELF(PartyMember)->timer);
            }
            g_GfxPrimCursor += sizeof(POLY_F4);
        }
    }

    for (ring = 0; ring < 4; ring += 2) {
        for (seg = 0; seg < 6; seg += 3) {
            prim = GFX_CURSOR(POLY_F4);
            SetPolyF4(prim);
            PSX_SET_SEMI_TRANSPARENT(prim);

            g_ScratchPadVectors[0].vx =
                FIXED_MUL(rcos(g_BMagicLeechPowerBandAngles[ring]), g_ScratchPad.cells.words[1]);
            g_ScratchPadVectors[0].vy =
                FIXED_MUL(rcos(g_BMagicLeechPowerRingAngles[seg]),
                          FIXED_MUL(rsin(g_BMagicLeechPowerBandAngles[ring]), g_ScratchPad.cells.words[0]));
            g_ScratchPadVectors[0].vz =
                FIXED_MUL(rsin(g_BMagicLeechPowerRingAngles[seg]),
                          FIXED_MUL(rsin(g_BMagicLeechPowerBandAngles[ring]), g_ScratchPad.cells.words[0]));

            g_ScratchPadVectors[1].vx =
                FIXED_MUL(rcos(g_BMagicLeechPowerBandAngles[ring]), g_ScratchPad.cells.words[1]);
            g_ScratchPadVectors[1].vy =
                FIXED_MUL(rcos(g_BMagicLeechPowerRingAngles[seg + 3]),
                          FIXED_MUL(rsin(g_BMagicLeechPowerBandAngles[ring]), g_ScratchPad.cells.words[0]));
            g_ScratchPadVectors[1].vz =
                FIXED_MUL(rsin(g_BMagicLeechPowerRingAngles[seg + 3]),
                          FIXED_MUL(rsin(g_BMagicLeechPowerBandAngles[ring]), g_ScratchPad.cells.words[0]));

            g_ScratchPadVectors[2].vx =
                FIXED_MUL(rcos(g_BMagicLeechPowerBandAngles[ring]), g_ScratchPad.cells.words[1]);
            g_ScratchPadVectors[2].vy =
                FIXED_MUL(rcos(g_BMagicLeechPowerRingAngles[seg + 1]),
                          FIXED_MUL(rsin(g_BMagicLeechPowerBandAngles[ring]), g_ScratchPad.cells.words[0]));
            g_ScratchPadVectors[2].vz =
                FIXED_MUL(rsin(g_BMagicLeechPowerRingAngles[seg + 1]),
                          FIXED_MUL(rsin(g_BMagicLeechPowerBandAngles[ring]), g_ScratchPad.cells.words[0]));

            g_ScratchPadVectors[3].vx =
                FIXED_MUL(rcos(g_BMagicLeechPowerBandAngles[ring]), g_ScratchPad.cells.words[1]);
            g_ScratchPadVectors[3].vy =
                FIXED_MUL(rcos(g_BMagicLeechPowerRingAngles[seg + 2]),
                          FIXED_MUL(rsin(g_BMagicLeechPowerBandAngles[ring]), g_ScratchPad.cells.words[0]));
            g_ScratchPadVectors[3].vz =
                FIXED_MUL(rsin(g_BMagicLeechPowerRingAngles[seg + 2]),
                          FIXED_MUL(rsin(g_BMagicLeechPowerBandAngles[ring]), g_ScratchPad.cells.words[0]));

            values[12 + (ring / 2) * 2 + seg / 3] = RotAverage4(
                &g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3],
                (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &depth, &flag);

            setRGB0(prim, 1, 1, 0x80);
            if (SELF(PartyMember)->header.step >= 5) {
                setRGB0(prim, SELF(PartyMember)->timer + 1, 1, 0x80 - SELF(PartyMember)->timer);
            }
            g_GfxPrimCursor += sizeof(POLY_F4);
        }
    }

    x = SELF(PartyMember)->pos.x.fixed;
    y = SELF(PartyMember)->pos.y.fixed;
    Battle_CellAddPrims(x, y, values, base, 16, sizeof(POLY_F4), 2);
    x = SELF(PartyMember)->pos.x.fixed;
    y = SELF(PartyMember)->pos.y.fixed;
    Battle_CellAddPrims(x, y, line_values, line_base, 12, sizeof(LINE_F4), 2);
    g_GfxPrimCursor = (u8*)line;
}

/* func_801EFE14 */
MATCH static void BMagic_LeechPowerProjectLine(LINE_F4* prim, s32* out, SVECTOR v0, SVECTOR v1, SVECTOR v2,
                                               SVECTOR v3) {
    s32 p;
    s32 flag;

    SetLineF4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setRGB0(prim, 0x40, 0x40, 0xC0);
    *out =
        RotAverage4(&v0, &v1, &v2, &v3, (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &p, &flag);
}

/* func_801EFEB8 */
MATCH static void BMagic_LeechPowerMatrix(void) {
    PartyMember* member;
    SVECTOR      pos;
    SVECTOR      rot;
    MATRIX       matrix;
    s32          flags;

    PushMatrix();
    member = SELF(PartyMember);
    setVector(&rot, 0, 0, 0);
    if (member->slot == 13) {
        rot.vz = member->vars[0];
    }
    setVector(&pos, (member->pos.x.fixed >> 9) - AREA_CELL_ORIGIN, (member->pos.y.fixed >> 9) - AREA_CELL_ORIGIN,
              -COORD_INT(member->pos.z) / 2);
    RotTransMatrix(&pos, matrix, &flags);
    Camera_SetModelMatrix(&rot, &matrix);
}

/* func_801EFF84 */
MATCH static void BMagic_LeechPowerOrbTask(void) {
    s32 tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_BATTLE_SCENE, tpage);

    if (SELF(PartyMember)->header.step != 0) {
        BMAGIC_DRAW_IN_ACTOR_MATRIX(BMagic_LeechPowerOrbDrawRings);
    }

    SYS_DISPATCH_BYTE(g_BMagicLeechPowerOrbStepHandlers, SELF(PartyMember)->header.step);

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_BATTLE_SCENE, tpage);
}

/* func_801F00A0 */
MATCH void BMagic_LeechPowerWaitOwner(void) {
    if (SELF(PartyMember)->linked->param.timer == 1) {
        SELF(PartyMember)->timer = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F00EC */
MATCH void Effect_PlayCueAtTick(void) {
    u8 count;

    count = SELF(PartyMember)->arg.count;
    if ((count & BYTE_MASK) == 8) {
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
        SELF(PartyMember)->header.step += 1;
        return;
    }
    SELF(PartyMember)->arg.count = count + 1;
}

/* func_801F014C */
MATCH void Effect_ApproachTarget(void) {
    Battle_MoveRangeToward((BattleRange*)g_BattleEffectBattler, 0x30);
    COORD_INT(SELF(PartyMember)->pos.z) = COORD_INT(SELF(PartyMember)->pos.z) + 0x10;
    if (Battle_IsInRangeDepth((BattleRange*)g_BattleEffectBattler, 0x1C000) != 0) {
        SELF(PartyMember)->timer = 30;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F01D0 */
MATCH void Effect_PlayCueOnTimeout(void) {
    PartyMember* work;

    work        = SELF(PartyMember);
    work->timer = work->timer - 1;
    if (work->timer == 0) {
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 2));
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    }
}

/* func_801F0230 */
MATCH void BMagic_LeechPowerOrbMerge(void) {
    PartyMember* linked;

    linked = SELF(PartyMember)->linked;
    Battle_MoveRangeToward((BattleRange*)g_BattleEffectBattler, 8);
    if (Battle_IsInRangeDepth((BattleRange*)g_BattleEffectBattler, 0x4000) != 0) {
        linked->param.timer      = 2;
        SELF(PartyMember)->timer = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F02B4 */
MATCH void BMagic_LeechPowerOrbEnd(void) {
    u8 timer;

    timer                    = SELF(PartyMember)->timer + 1;
    SELF(PartyMember)->timer = timer;
    if (timer == 8) {
        Effect_Reset();
    }
}

/* Draws a sphere of 8 bands of 16 additive flat quads around the actor, radius four times byte 0x09; from step 5 the quads fade with the timer. */
/* func_801F02FC */
MATCH static void BMagic_LeechPowerOrbDrawRings(void) {
    POLY_F4* prim;
    s32      depth;
    s32      flag;
    s32      ring;
    s32      i;
    s32      angle;
    s32      tpage;
    s32      x;
    s32      y;

    g_ScratchPad.cells.words[0] = SELF(PartyMember)->arg.count << 2;
    for (ring = 0; ring < 8; ring++) {
        g_ScratchPadVectors[1].vx =
            FIXED_MUL(rsin(0), FIXED_MUL(rcos((ring + 4) * 0x100), g_ScratchPad.cells.words[0]));
        g_ScratchPadVectors[1].vy =
            FIXED_MUL(rcos(0), FIXED_MUL(rcos((ring + 4) * 0x100), g_ScratchPad.cells.words[0]));
        g_ScratchPadVectors[1].vz = FIXED_MUL(rsin((ring + 4) * 0x100), g_ScratchPad.cells.words[0]);
        g_ScratchPadVectors[3].vx =
            FIXED_MUL(rsin(0), FIXED_MUL(rcos((ring + 5) * 0x100), g_ScratchPad.cells.words[0]));
        g_ScratchPadVectors[3].vy =
            FIXED_MUL(rcos(0), FIXED_MUL(rcos((ring + 5) * 0x100), g_ScratchPad.cells.words[0]));
        g_ScratchPadVectors[3].vz = FIXED_MUL(rsin((ring + 5) * 0x100), g_ScratchPad.cells.words[0]);
        i                         = 1;
        do {
            angle                     = i << 8;
            g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx;
            g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy;
            g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz;
            setVector(&g_ScratchPadVectors[1],
                      FIXED_MUL(rsin(angle), FIXED_MUL(rcos((ring + 4) * 0x100), g_ScratchPad.cells.words[0])),
                      FIXED_MUL(rcos(angle), FIXED_MUL(rcos((ring + 4) * 0x100), g_ScratchPad.cells.words[0])),
                      FIXED_MUL(rsin((ring + 4) * 0x100), g_ScratchPad.cells.words[0]));
            g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx;
            g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy;
            g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz;
            setVector(&g_ScratchPadVectors[3],
                      FIXED_MUL(rsin(angle), FIXED_MUL(rcos((ring + 5) * 0x100), g_ScratchPad.cells.words[0])),
                      FIXED_MUL(rcos(angle), FIXED_MUL(rcos((ring + 5) * 0x100), g_ScratchPad.cells.words[0])),
                      FIXED_MUL(rsin((ring + 5) * 0x100), g_ScratchPad.cells.words[0]));
            x     = (g_ScratchPadVectors[3].vx << 9) + SELF(PartyMember)->pos.x.fixed;
            y     = (g_ScratchPadVectors[3].vy << 9) + SELF(PartyMember)->pos.y.fixed;
            tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256);
            SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
            Area_CellAddPrim(x, y, 2, sizeof(DR_MODE));
            prim = GFX_CURSOR(POLY_F4);
            SetPolyF4(prim);
            PSX_SET_SEMI_TRANSPARENT(prim);
            RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                          &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                          &depth, &flag);
            if (SELF(PartyMember)->header.step < 5) {
                setRGB0(prim, 0x80, 0x10, 0x10);
            } else {
                setRGB0(prim, -127 - (SELF(PartyMember)->timer << 4), 17 - (SELF(PartyMember)->timer << 1),
                        17 - (SELF(PartyMember)->timer << 1));
            }
            Area_CellAddPrim(x, y, 2, sizeof(POLY_F4));
            i++;
        } while (i < 17);
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* D_801F0878 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {
    BMagic_LeechPowerShellTask,    BMagic_LeechPowerOrbTask,  BMagic_LeechPowerShellGrow,
    Effect_CountDownAndStep,       BMagic_LeechPowerShellAim, BMagic_LeechPowerSignal,
    BMagic_LeechPowerShellWaitOrb, BMagic_LeechPowerRamp,     BMagic_LeechPowerShellEnd};

/* D_801F089C */
s32 g_BMagicLeechPowerRingAngles[BMAGIC_LEECH_POWER_RING_ANGLE_COUNT] = {384,  1024, 1664, 2432, 3072,
                                                                         3712, 384,  384,  1024, 1664};

/* D_801F08C4 */
PORT(const)
Callback g_BMagicLeechPowerOrbStepHandlers[BMAGIC_LEECH_POWER_ORB_STEP_COUNT] = {
    BMagic_LeechPowerWaitOwner, Effect_PlayCueAtTick,      Effect_ApproachTarget,
    Effect_PlayCueOnTimeout,    BMagic_LeechPowerOrbMerge, BMagic_LeechPowerOrbEnd};
