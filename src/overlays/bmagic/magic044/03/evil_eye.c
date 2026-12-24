#include "magic044_03.h"

#define BMAGIC_EVIL_EYE_BEAM_STEP_COUNT 4
#define BMAGIC_EVIL_EYE_PAD_BYTES       4

static PORT(const) Callback s_BMagicEvilEyeBeamStepHandlers[BMAGIC_EVIL_EYE_BEAM_STEP_COUNT];
static void BMagic_EvilEyeStart(void);
static void Effect_RecordTrail(void);
static void Effect_ClearTrail(void);
static void BMagic_EvilEyeSparkDraw(void);

/* func_801EEC04 */
MATCH static void BMagic_EvilEyeTask(void) {
    BMagic_DispatchTaskPair(BMagic_EvilEyeStart, Effect_MarkDamagedOnZeroTick);
}

/* func_801EEC5C */
MATCH static void BMagic_EvilEyeStart(void) {
    PartyMember* task;
    PartyMember* work;
    u16*         src;
    u16*         dest;
    u32          i;
    u8           slot;

    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    task                      = SELF(PartyMember);
    WorldPos_Copy(&task->pos, &g_BattleEffectBattler->pos);
    task->param.timer = 0;
    SELF(PartyMember)->header.mode += 1;
    for (i = 0; i < 2; i++) {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 6) & BYTE_MASK;
        work                               = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = 0;
        g_BattleEffects[slot].pick.variant = i;
        g_BattleEffects[slot].target.party = work;
        SELF(PartyMember)->param.timer += 1;
    }
    i    = 1;
    src  = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW];
    dest = g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW];
    for (; i < 16; i++) {
        dest[i + AREA_PALETTE_UNIT / sizeof(u16)] = src[i + AREA_PALETTE_UNIT / sizeof(u16)] | PSX_COLOR_STP_BIT;
    }
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][AREA_PALETTE_UNIT / sizeof(u16)] = 0;

    g_GfxPalettePending = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EEE00 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_EvilEyeBeamDrawThin(void);
static void BMagic_EvilEyeBeamDrawWide(void);

/* func_801EEE44 */
MATCH void BMagic_EvilEyeBeamUpdate(void) {
    SYS_DISPATCH_BYTE(s_BMagicEvilEyeBeamStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->pick.variant != 0) {
        if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
            BMagic_EvilEyeBeamDrawThin();
        }
    } else {
        if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
            BMagic_EvilEyeBeamDrawWide();
        }
    }
}

/* func_801EEEFC */
MATCH static void BMagic_EvilEyeBeamAim(void) {
    PartyMember* source;
    PartyMember* record;
    PartyMember* member;
    s32          heading;

    source                    = g_BattleSelectedActor;
    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    if (g_Battle.active_battler < BATTLE_PARTY_CHARACTERS_COUNT) {
        SELF(PartyMember)->vars[0] = 0x4000;
        SELF(PartyMember)->vars[1] = 0;
        SELF(PartyMember)->vars[2] = TO_COORD(0x100);
    } else {
        switch (ENEMY_COMBATANT(g_Battle.active_battler).enemy_id.byte.type) {
            case 0x99:
            default:
                SELF(PartyMember)->vars[0] = 0x2000;
                SELF(PartyMember)->vars[1] = 0;
                SELF(PartyMember)->vars[2] = TO_COORD(0x1C0);
                break;
            case 0x9A:
                SELF(PartyMember)->vars[0] = 0x10000;
                SELF(PartyMember)->vars[1] = 0;
                SELF(PartyMember)->vars[2] = TO_COORD(0x200);
                break;
            case 0xB5:
                SELF(PartyMember)->vars[0] = -0xE000;
                SELF(PartyMember)->vars[1] = 0;
                SELF(PartyMember)->vars[2] = TO_COORD(0x380);
                break;
        }
    }
    Effect_RotatePosition(SELF(PartyMember));
    record              = g_BattleEffectBattler;
    member              = SELF(PartyMember);
    member->pos.x.fixed = record->pos.x.fixed + member->vars[0];
    member->pos.y.fixed = record->pos.y.fixed + member->vars[1];
    member->pos.z.fixed = record->pos.z.fixed + member->vars[2];
    heading             = ratan2(source->pos.x.fixed - member->pos.x.fixed, source->pos.y.fixed - member->pos.y.fixed);
    SELF(PartyMember)->vars[0] = heading;
    SELF(PartyMember)->vars[1] = 0;
    Battle_ProjectRange();
    BMagic_Trail[SELF(PartyMember)->pick.variant][0].vx = SELF(PartyMember)->screen_x.value;
    BMagic_Trail[SELF(PartyMember)->pick.variant][0].vy = SELF(PartyMember)->screen_y.value;
    BMagic_Trail[SELF(PartyMember)->pick.variant][1].vx = SELF(PartyMember)->screen_x.value;
    BMagic_Trail[SELF(PartyMember)->pick.variant][1].vy = SELF(PartyMember)->screen_y.value;
    SELF(PartyMember)->param.timer                      = 0;
    SELF(PartyMember)->arg.count                        = 0x10;
    SELF(PartyMember)->timer                            = 1;
    SELF(PartyMember)->header.step++;
}

/* func_801EF138 */
MATCH static void BMagic_EvilEyeBeamSeek(void) {
    VECTOR       pos;
    PartyMember* actor;
    s32          diff;
    u8           count;

    count = SELF(PartyMember)->timer;
    if (count < 16) {
        SELF(PartyMember)->timer = count + 1;
    }
    actor = g_Battle.selected_actor;
    setVector(&pos, (actor->pos.x.fixed >> 9) - AREA_CELL_ORIGIN, (actor->pos.y.fixed >> 9) - AREA_CELL_ORIGIN,
              (actor->pos.z.fixed + 0x800000) >> 17);
    Battle_StepRangeToward(pos, 0xC0);
    SELF(PartyMember)->vars[1] = SELF(PartyMember)->vars[0];
    SELF(PartyMember)->vars[0] = ratan2(actor->pos.x.fixed - SELF(PartyMember)->pos.x.fixed,
                                        actor->pos.y.fixed - SELF(PartyMember)->pos.y.fixed);
    if (Battle_IsInRange((BattleRange*)actor, 0x8000) != 0) {
        SELF(PartyMember)->pos.x.fixed = actor->pos.x.fixed;
        SELF(PartyMember)->pos.y.fixed = actor->pos.y.fixed;
        SELF(PartyMember)->header.step += 1;
    } else {
        diff = (SELF(PartyMember)->vars[1] & ANGLE_MASK) - (SELF(PartyMember)->vars[0] & ANGLE_MASK);
        SELF(PartyMember)->vars[1] = diff;
        if (diff < 0) {
            SELF(PartyMember)->vars[1] = ~diff + 1;
        }
        if ((u32)(SELF(PartyMember)->vars[1] - 0x601) < 0x3FF) {
            SELF(PartyMember)->pos.x.fixed = actor->pos.x.fixed;
            SELF(PartyMember)->pos.y.fixed = actor->pos.y.fixed;
            SELF(PartyMember)->header.step += 1;
        }
    }
    Battle_ProjectRange();
    Effect_RecordTrail();
    if (SELF(PartyMember)->header.step != 1 && SELF(PartyMember)->pick.variant == 0) {
        Battle_ApplyDamageFlags(g_Battle.target_selector, 0x10);
    }
}

/* func_801EF320 */
MATCH static void BMagic_EvilEyeBeamTrail(void) {
    PartyMember* work;
    u32          slot;
    u8           count;

    if (SELF(PartyMember)->timer < 16) {
        SELF(PartyMember)->param.timer += 1;
        SELF(PartyMember)->timer += 1;
        Battle_ProjectRange();
        Effect_RecordTrail();
    }
    if ((g_FrameCount & 0x3) == 0) {
        slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 6) & BYTE_MASK;
        if (slot != GAME_NONE) {
            work                               = g_BattleEffectBattler;
            g_BattleEffects[slot].header.mode  = 1;
            g_BattleEffects[slot].target.party = work;
            COORD3_COPY(g_BattleEffects[slot].pos, SELF(PartyMember)->pos);
            g_BattleEffectBattler->param.timer += 1;
        }
    }
    count = SELF(PartyMember)->timer;
    if ((count & BYTE_MASK) == 0x10) {
        SELF(PartyMember)->arg.count = count;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF478 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_EndTrail.inc.c"

/* func_801EF4E0 */
MATCH static void BMagic_EvilEyeBeamDrawThin(void) {
    POLY_G4* prim;
    s32      k;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
    k = SELF(PartyMember)->param.timer;
    while (BMagic_Trail[SELF(PartyMember)->pick.variant][k].vx == -1) {
        k++;
    }
    g_ScratchPad.cells.halves[0] = 2;
    g_ScratchPad.cells.halves[6] = BMagic_Trail[SELF(PartyMember)->pick.variant][k].vx;
    g_ScratchPad.cells.halves[7] = BMagic_Trail[SELF(PartyMember)->pick.variant][k].vy;
    g_ScratchPad.cells.halves[4] = BMagic_Trail[SELF(PartyMember)->pick.variant][k + 1].vx;
    g_ScratchPad.cells.halves[5] = BMagic_Trail[SELF(PartyMember)->pick.variant][k + 1].vy;
    g_ScratchPad.cells.halves[1] = ratan2(g_ScratchPad.cells.halves[4] - g_ScratchPad.cells.halves[6],
                                          g_ScratchPad.cells.halves[5] - g_ScratchPad.cells.halves[7]);
    g_ScratchPad.cells.halves[4] = BMagic_Trail[SELF(PartyMember)->pick.variant][k].vx;
    g_ScratchPad.cells.halves[5] = BMagic_Trail[SELF(PartyMember)->pick.variant][k].vy;
    for (k = k + 1; k < SELF(PartyMember)->timer; k++) {
        g_ScratchPad.cells.halves[6] = g_ScratchPad.cells.halves[4];
        g_ScratchPad.cells.halves[7] = g_ScratchPad.cells.halves[5];
        g_ScratchPad.cells.halves[4] = BMagic_Trail[SELF(PartyMember)->pick.variant][k].vx;
        g_ScratchPad.cells.halves[5] = BMagic_Trail[SELF(PartyMember)->pick.variant][k].vy;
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
        g_ScratchPad.cells.halves[2] = 97 - (k - 1) * 6;
        g_ScratchPad.cells.halves[3] = 193 - (k - 1) * 12;
        setRGB0(prim, 1, 1, g_ScratchPad.cells.halves[3]);
        setRGB2(prim, 1, 1, g_ScratchPad.cells.halves[3]);
        g_ScratchPad.cells.halves[2] = 97 - k * 6;
        g_ScratchPad.cells.halves[3] = 193 - k * 12;
        setRGB1(prim, 1, 1, g_ScratchPad.cells.halves[3]);
        setRGB3(prim, 1, 1, g_ScratchPad.cells.halves[3]);
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G4));
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
}

/* func_801EFA4C */
MATCH static void BMagic_EvilEyeBeamDrawWide(void) {
    POLY_G4* prim;
    s32      k;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
    g_ScratchPad.cells.halves[0] = 12;
    k                            = SELF(PartyMember)->param.timer;
    while (BMagic_Trail[SELF(PartyMember)->pick.variant][k].vx == -1) {
        k++;
    }
    g_ScratchPad.cells.halves[6] = BMagic_Trail[SELF(PartyMember)->pick.variant][k].vx;
    g_ScratchPad.cells.halves[7] = BMagic_Trail[SELF(PartyMember)->pick.variant][k].vy;
    g_ScratchPad.cells.halves[4] = BMagic_Trail[SELF(PartyMember)->pick.variant][k + 1].vx;
    g_ScratchPad.cells.halves[5] = BMagic_Trail[SELF(PartyMember)->pick.variant][k + 1].vy;
    g_ScratchPad.cells.halves[1] = ratan2(g_ScratchPad.cells.halves[4] - g_ScratchPad.cells.halves[6],
                                          g_ScratchPad.cells.halves[5] - g_ScratchPad.cells.halves[7]);
    g_ScratchPad.cells.halves[4] = BMagic_Trail[SELF(PartyMember)->pick.variant][k].vx;
    g_ScratchPad.cells.halves[5] = BMagic_Trail[SELF(PartyMember)->pick.variant][k].vy;
    for (k = k + 1; k < SELF(PartyMember)->timer; k++) {
        g_ScratchPad.cells.halves[6] = g_ScratchPad.cells.halves[4];
        g_ScratchPad.cells.halves[7] = g_ScratchPad.cells.halves[5];
        g_ScratchPad.cells.halves[4] = BMagic_Trail[SELF(PartyMember)->pick.variant][k].vx;
        g_ScratchPad.cells.halves[5] = BMagic_Trail[SELF(PartyMember)->pick.variant][k].vy;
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
        g_ScratchPad.cells.halves[3] = 97 - (k - 1) * 6;
        setRGB0(prim, 1, 1, 1);
        setRGB2(prim, g_ScratchPad.cells.halves[3], 1, g_ScratchPad.cells.halves[3]);
        g_ScratchPad.cells.halves[3] = 97 - k * 6;
        setRGB1(prim, 1, 1, 1);
        setRGB3(prim, g_ScratchPad.cells.halves[3], 1, g_ScratchPad.cells.halves[3]);
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G4));
    }
    k = SELF(PartyMember)->param.timer;
    while (BMagic_Trail[SELF(PartyMember)->pick.variant][k].vx == -1) {
        k++;
    }
    g_ScratchPad.cells.halves[6] = BMagic_Trail[SELF(PartyMember)->pick.variant][k].vx;
    g_ScratchPad.cells.halves[7] = BMagic_Trail[SELF(PartyMember)->pick.variant][k].vy;
    g_ScratchPad.cells.halves[4] = BMagic_Trail[SELF(PartyMember)->pick.variant][k + 1].vx;
    g_ScratchPad.cells.halves[5] = BMagic_Trail[SELF(PartyMember)->pick.variant][k + 1].vy;
    g_ScratchPad.cells.halves[1] = ratan2(g_ScratchPad.cells.halves[4] - g_ScratchPad.cells.halves[6],
                                          g_ScratchPad.cells.halves[5] - g_ScratchPad.cells.halves[7]);
    g_ScratchPad.cells.halves[4] = BMagic_Trail[SELF(PartyMember)->pick.variant][k].vx;
    g_ScratchPad.cells.halves[5] = BMagic_Trail[SELF(PartyMember)->pick.variant][k].vy;
    for (k = k + 1; k < SELF(PartyMember)->timer; k++) {
        g_ScratchPad.cells.halves[6] = g_ScratchPad.cells.halves[4];
        g_ScratchPad.cells.halves[7] = g_ScratchPad.cells.halves[5];
        g_ScratchPad.cells.halves[4] = BMagic_Trail[SELF(PartyMember)->pick.variant][k].vx;
        g_ScratchPad.cells.halves[5] = BMagic_Trail[SELF(PartyMember)->pick.variant][k].vy;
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
        g_ScratchPad.cells.halves[3] = 129 - (k - 1) * 8;
        setRGB0(prim, 1, 1, 1);
        setRGB2(prim, g_ScratchPad.cells.halves[3], 1, g_ScratchPad.cells.halves[3]);
        g_ScratchPad.cells.halves[3] = 129 - k * 8;
        setRGB1(prim, 1, 1, 1);
        setRGB3(prim, g_ScratchPad.cells.halves[3], 1, g_ScratchPad.cells.halves[3]);
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G4));
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
}

/* func_801F02A0 */
/* func_801F0390 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_Trail.inc.c"

/* func_801F0478 */
MATCH void BMagic_EvilEyeSparkUpdate(void){
    BMAGIC_DISPATCH_AND_CALL_RUNNING(g_BMagicEvilEyeSparkStepHandlers, BMagic_EvilEyeSparkDraw)}

/* func_801F04F0 */
MATCH void BMagic_EvilEyeSparkStart(void) {
    Battle_ProjectRange();
    SELF(PartyMember)->screen_y.value += 8;
    SELF(PartyMember)->tint.rgb.r = (RANDOM_MASK(3)) + 1;
    SELF(PartyMember)->tint.rgb.g = (RANDOM_MASK(3)) + 1;
    SELF(PartyMember)->tint.rgb.b = (RANDOM_MASK(3)) + 1;
    SELF(PartyMember)->arg.count  = 0;
    SELF(PartyMember)->timer      = 16;
    SELF(PartyMember)->header.step += 1;
}

/* func_801F05AC */
MATCH void BMagic_EvilEyeSparkGrow(void) {
    PartyMember* work;
    PartyMember* next;
    PartyMember* state;

    rand();
    work = SELF(PartyMember);
    work->screen_x.value -= 1;
    FAKE_BARRIER(); /* FAKE: reloads the g_Self cell after the store, as retail does; plain C caches it (0x78 vs 0x8C), FAKE_DECL_SELF_VOLATILE re-reads each use (0x84) and moves seven other functions. */
    next = SELF(PartyMember);
    next->arg.count += 4;
    next->screen_y.value -= 1;
    state = SELF(PartyMember);
    if (state->arg.count == 0x10) {
        state->header.step++;
    }
}

/* func_801F0638 */
MATCH void BMagic_EvilEyeSparkFade(void) {
    PartyMember* work;
    PartyMember* next;
    PartyMember* state;
    u8           timer;

    work = SELF(PartyMember);
    work->screen_y.value -= 2;
    work->arg.count += 1;
    rand();
    next = SELF(PartyMember);
    next->screen_x.value -= 1;
    FAKE_BARRIER(); /* FAKE: reloads the g_Self cell before the timer, as retail does; plain C caches it (0x88 vs 0xA0), FAKE_DECL_SELF_VOLATILE re-reads each use (0x98) and moves seven other functions. */
    state        = SELF(PartyMember);
    timer        = state->timer - 1;
    state->timer = timer;
    if (timer == 0) {
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

/* The textured quad scratch: the corner radius and the colour channels, ahead of the quad corners. */
#define QUAD_RADIUS g_ScratchPad.cells.halves[0]
#define QUAD_RED    g_ScratchPad.cells.halves[5]
#define QUAD_GREEN  g_ScratchPad.cells.halves[6]
#define QUAD_BLUE   g_ScratchPad.cells.halves[7]

/* A 32x32 textured quad around the effect position, its corners twice the effect counter (byte 0x09) away, coloured by the timer scaled per channel (bytes 0x5D-0x5F). */
/* func_801F06D8 */
MATCH static void BMagic_EvilEyeSparkDraw(void) {
    POLY_FT4* prim;

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256), NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    prim        = GFX_CURSOR(POLY_FT4);
    QUAD_RADIUS = SELF(PartyMember)->arg.count * 2;
    SetPolyFT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXY4(prim, SELF(PartyMember)->screen_x.value + FIXED_MUL(rcos(ANGLE_45), QUAD_RADIUS),
           SELF(PartyMember)->screen_y.value + FIXED_MUL(rsin(ANGLE_45), QUAD_RADIUS),
           SELF(PartyMember)->screen_x.value + FIXED_MUL(rcos(1536), QUAD_RADIUS),
           SELF(PartyMember)->screen_y.value + FIXED_MUL(rsin(1536), QUAD_RADIUS),
           SELF(PartyMember)->screen_x.value + FIXED_MUL(rcos(3584), QUAD_RADIUS),
           SELF(PartyMember)->screen_y.value + FIXED_MUL(rsin(3584), QUAD_RADIUS),
           SELF(PartyMember)->screen_x.value + FIXED_MUL(rcos(2560), QUAD_RADIUS),
           SELF(PartyMember)->screen_y.value + FIXED_MUL(rsin(2560), QUAD_RADIUS));
    setTPage(prim, TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 832, 256);
    setClut(prim, 32, 506);
    setUVWH(prim, 128, 32, 32, 32);
    QUAD_RED   = SELF(PartyMember)->timer * (s8)SELF(PartyMember)->tint.rgb.r;
    QUAD_GREEN = SELF(PartyMember)->timer * (s8)SELF(PartyMember)->tint.rgb.g;
    QUAD_BLUE  = SELF(PartyMember)->timer * (s8)SELF(PartyMember)->tint.rgb.b;
    setRGB0(prim, QUAD_RED, QUAD_GREEN, QUAD_BLUE);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_FT4));
}

u8 evil_eye_data_3[BMAGIC_EVIL_EYE_PAD_BYTES] ALIGNED(4) = {0x02, 0x00, 0x06, 0x00};
/* D_801F0A14 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_EvilEyeBeamUpdate,
                                                                            (Callback)BMagic_EvilEyeSparkUpdate};

/* func_801F0390 */

/* D_801F0A1C */
static PORT(const) Callback s_BMagicEvilEyeBeamStepHandlers[BMAGIC_EVIL_EYE_BEAM_STEP_COUNT] = {
    BMagic_EvilEyeBeamAim, BMagic_EvilEyeBeamSeek, BMagic_EvilEyeBeamTrail, Effect_EndTrail};

/* D_801F0A2C */
PORT(const)
Callback g_BMagicEvilEyeSparkStepHandlers[BMAGIC_EVIL_EYE_SPARK_STEP_COUNT] = {
    BMagic_EvilEyeSparkStart, BMagic_EvilEyeSparkGrow, BMagic_EvilEyeSparkFade};

/* D_801F0A38 */
BMagicTrailPoint BMagic_Trail[BMAGIC_TRAIL_ROW_COUNT][BMAGIC_TRAIL_COL_COUNT] = {0};
