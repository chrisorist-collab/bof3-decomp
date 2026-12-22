#include "magic219_03.h"

#define BMAGIC_MAGMA_BREATH_DELAY_COUNT       24
#define BMAGIC_MAGMA_BREATH_RECORD_STEP_COUNT 4

typedef StepHandlers4 BMagicMagmaBreathStepHandlers;

static const BMagicMagmaBreathStepHandlers s_BMagicMagmaBreathStepHandlers;
static u8                                  s_BMagicMagmaBreathDelays[BMAGIC_MAGMA_BREATH_DELAY_COUNT];
static PORT(const) Callback s_BMagicMagmaBreathRecordStepHandlers[BMAGIC_MAGMA_BREATH_RECORD_STEP_COUNT];

static void BMagic_DispatchEffectMode(void);
static void Effect_SetActiveActorMatrix(void);

/* func_801EEC14 */
MATCH static void BMagic_MagmaBreathTask(void) {
    BMagicMagmaBreathStepHandlers handlers = s_BMagicMagmaBreathStepHandlers;
    PartyMember*                  saved_task;
    PartyMember*                  saved_battler;
    u8                            i;

    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.mode);

    BMAGIC_RUN_EFFECT_SLOTS(g_BMagicMagmaBreathEffects, BMagic_DispatchEffectMode);
}

/* Clears the effect slots, centers the camera and reloads palette rows 2 and 26 of the work copy with the STP bit set. */
/* func_801EED28 */
MATCH static void BMagic_MagmaBreathStart(void) {
    u16* dest;
    u16* src;
    u16* row_dest;
    u16* row_src;
    u16  i;

    BMAGIC_CLEAR_EFFECTS(i);
    Battle_CenterCamera();
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->header.mode += 1;
    i        = 0;
    row_dest = g_AreaPaletteCopy[AREA_PALETTE_BMAGIC_ROW];
    row_src  = g_AreaPaletteArena[AREA_PALETTE_BMAGIC_ROW];
    dest     = g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW];
    src      = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW];
    for (; i < AREA_PALETTE_COLORS; i++) {
        row_dest[i] = row_src[i] | PSX_COLOR_STP_BIT;
        dest[i]     = src[i] | PSX_COLOR_STP_BIT;
    }
    g_AreaPaletteCopy[AREA_PALETTE_BMAGIC_ROW][0]   = g_AreaPaletteArena[AREA_PALETTE_BMAGIC_ROW][0];
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][0] = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW][0];
    g_GfxPalettePending                             = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

/* func_801EEE50 */
MATCH static void BMagic_MagmaBreathSpawn(void) {
    u8 i;
    u8 slot;

    for (i = 0; i < 24; i++) {
        slot = BMagic_AllocEffect();
        if (slot != GAME_NONE) {
            volatile void* task                           = g_Self;
            g_BMagicMagmaBreathEffects[slot].header.mode  = 0;
            g_BMagicMagmaBreathEffects[slot].param.timer  = i;
            g_BMagicMagmaBreathEffects[slot].target.party = (PartyMember*)task;
            g_BMagicMagmaBreathEffects[slot].arg.count    = s_BMagicMagmaBreathDelays[i] + (RANDOM_MASK(0x1)) + 1;
            SELF(PartyMember)->param.timer++;
        }
    }
    SELF(PartyMember)->arg.count = 8;
    SELF(PartyMember)->header.mode++;
}

/* func_801EEF54 */
MATCH static void BMagic_MagmaBreathImpact(void) {
    u8 timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
        Battle_ApplyDamageFlags(g_Battle.target_selector, 0x10);
        SELF(PartyMember)->header.mode = SELF(PartyMember)->header.mode + 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EF024 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_MagmaBreathRecordDrawGlow(void);

/* func_801EF068 */
MATCH static void BMagic_MagmaBreathRecordRun(void) {
    g_Scripts = BMAGIC_SCRIPT_TABLE;
    SYS_DISPATCH_BYTE(s_BMagicMagmaBreathRecordStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        Area_AddGridActor();
        Effect_SetActiveActorMatrix();
        BMagic_MagmaBreathRecordDrawGlow();
        PopMatrix();
    }
    g_Scripts = AREA_SCRIPT_TABLE;
}

/* func_801EF118 */
MATCH static void BMagic_MagmaBreathRecordLaunch(void) {
    PartyMember* cell;
    u8           timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        cell                       = g_BattleActiveActor;
        SELF(PartyMember)->facing  = cell->facing;
        SELF(PartyMember)->vars[0] = 0x20000;
        SELF(PartyMember)->vars[1] = 0;
        Effect_RotatePosition(SELF(PartyMember));
        SELF(PartyMember)->pos.x.fixed = cell->pos.x.fixed + SELF(PartyMember)->vars[0];
        SELF(PartyMember)->pos.y.fixed = cell->pos.y.fixed + SELF(PartyMember)->vars[1];
        SELF(PartyMember)->pos.z.fixed = cell->pos.z.fixed + 0x800000;
        MAGIC219_RING_RADIUS           = (SELF(PartyMember)->param.timer >> 3) * 16 + 32;
        MAGIC219_ORBIT_ANGLE =
            (((SELF(PartyMember)->param.timer & 7) * 2 + (SELF(PartyMember)->param.timer >> 3)) & 0xF) << 8;
        SELF(PartyMember)->vars[0] =
            g_BattleEffectBattler->pos.x.fixed + rsin(MAGIC219_ORBIT_ANGLE) * MAGIC219_RING_RADIUS;
        SELF(PartyMember)->vars[1] =
            g_BattleEffectBattler->pos.y.fixed + rcos(MAGIC219_ORBIT_ANGLE) * MAGIC219_RING_RADIUS;
        SELF(PartyMember)->vars[2]              = g_BattleEffectBattler->pos.z.fixed;
        SELF(PartyMember)->sheet_page           = 29;
        SELF(PartyMember)->sheet_row            = 0xC0;
        SELF(PartyMember)->scale.x              = 0x10000;
        SELF(PartyMember)->scale.y              = 0x10000;
        SELF(PartyMember)->scale_flag           = 0;
        SELF(PartyMember)->clut_select          = 2;
        SELF(PartyMember)->palette_8bit         = 1;
        SELF(PartyMember)->active_flags         = 0;
        SELF(PartyMember)->tint.rgb.flags       = 0;
        SELF(PartyMember)->tint.rgb.r           = 0;
        SELF(PartyMember)->tint.rgb.g           = 0;
        SELF(PartyMember)->tint.rgb.b           = 0;
        SELF(PartyMember)->mirror               = 0;
        SELF(PartyMember)->draw_layer           = 4;
        SELF(PartyMember)->script_section.value = 0;
        SELF(PartyMember)->rotation             = 0;
        Script_Select(0);
        SELF(PartyMember)->vars[3]   = ratan2(SELF(PartyMember)->vars[0] - SELF(PartyMember)->pos.x.fixed,
                                              SELF(PartyMember)->vars[1] - SELF(PartyMember)->pos.y.fixed);
        SELF(PartyMember)->arg.count = 3;
        SELF(PartyMember)->timer     = 4;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF3CC */
MATCH static void BMagic_MagmaBreathRecordFly(void) {
    VECTOR pos;
    s32    x;
    s32    y;
    s32    z;
    s32    diff;
    u8     count;

    count = SELF(PartyMember)->arg.count;
    if (count != 0) {
        SELF(PartyMember)->arg.count = count - 1;
        Script_AnimStepLoop();
    }
    x = SELF(PartyMember)->vars[0];
    y = SELF(PartyMember)->vars[1];
    z = SELF(PartyMember)->vars[2];
    setVector(&pos, (x >> 9) - AREA_CELL_ORIGIN, (y >> 9) - AREA_CELL_ORIGIN, ((z >> 16) + 0xC0) >> 1);
    SELF(PartyMember)->vars[4] = SELF(PartyMember)->vars[3];
    SELF(PartyMember)->vars[3] = ratan2(x - SELF(PartyMember)->pos.x.fixed, y - SELF(PartyMember)->pos.y.fixed);
    Battle_StepRangeToward(pos, 0x40);
    if (Battle_IsPointInRange(x, y, 0x8000) != 0) {
        SELF(PartyMember)->header.step += 1;
    } else {
        diff = (SELF(PartyMember)->vars[4] & ANGLE_MASK) - (SELF(PartyMember)->vars[3] & ANGLE_MASK);
        SELF(PartyMember)->vars[4] = diff;
        if (diff < 0) {
            SELF(PartyMember)->vars[4] = ~diff + 1;
        }
        if ((u32)(SELF(PartyMember)->vars[4] - 0x601) < 0x3FF) {
            SELF(PartyMember)->header.step += 1;
        }
    }
}

/* func_801EF530 */
MATCH static void BMagic_MagmaBreathRecordLand(void) {
    PartyMember* member = SELF(PartyMember);

    member->sheet_page             = 0x1D;
    member->pos.x.fixed            = member->vars[0];
    member->pos.y.fixed            = member->vars[1];
    member->pos.z.fixed            = member->vars[2];
    SELF(PartyMember)->sheet_row   = 0;
    SELF(PartyMember)->clut_select = 0x1A;
    SELF(PartyMember)->rotation    = 1;
    Script_Select(1);
    SELF(PartyMember)->arg.count = 0xE;
    SELF(PartyMember)->timer     = 12;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF5DC */
MATCH static void BMagic_MagmaBreathFlareFade(void) {
    u8 timer_next;
    u8 count;

    Script_AnimStepOnce();
    timer_next = SELF(PartyMember)->timer;
    if (timer_next != 0) {
        SELF(PartyMember)->timer = timer_next - 1;
    }
    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        g_BattleEffectBattler->param.timer -= 1;
        Actor_Clear();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetActiveActorMatrix.inc.c"

/* func_801EF71C */
MATCH static void BMagic_MagmaBreathRecordDrawGlow(void) {
    POLY_G3* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    MAGIC219_RING_RADIUS = SELF(PartyMember)->timer << 4;
    setVector(&g_ScratchPadVectors[2], FIXED_MUL(rsin(0), MAGIC219_RING_RADIUS),
              FIXED_MUL(rcos(0), MAGIC219_RING_RADIUS), 0);
    g_ScratchPadVectors[1].vz = 0;
    g_ScratchPadVectors[0].vz = 0;
    for (i = 1; i <= 16; i++) {
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        GFX_STEP_TRIANGLE_FAN(i << 8, MAGIC219_RING_RADIUS);
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                      (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        setRGB0(prim, 0x60, 0x60, 0x60);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, 1, 1, 1);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G3));
    }
}

/* func_801EF934 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* func_801EF998 */
#include "overlays/bmagic/shared/Actor_Clear.inc.c"

/* D_801EEC04 */
static const BMagicMagmaBreathStepHandlers s_BMagicMagmaBreathStepHandlers = {
    {BMagic_MagmaBreathStart, BMagic_MagmaBreathSpawn, BMagic_MagmaBreathImpact, Effect_MarkDamagedOnZeroTick}
};

/* D_801EF9E8 */
static u8 s_BMagicMagmaBreathDelays[BMAGIC_MAGMA_BREATH_DELAY_COUNT] = {0x00, 0x08, 0x04, 0x00, 0x08, 0x04, 0x08, 0x04,
                                                                        0x10, 0x0C, 0x10, 0x10, 0x0C, 0x0C, 0x10, 0x0C,
                                                                        0x14, 0x18, 0x14, 0x18, 0x14, 0x18, 0x14, 0x18};

/* D_801EFA00 */
PORT(const) Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_MagmaBreathRecordRun};

/* D_801EFA04 */
static PORT(const) Callback s_BMagicMagmaBreathRecordStepHandlers[BMAGIC_MAGMA_BREATH_RECORD_STEP_COUNT] = {
    BMagic_MagmaBreathRecordLaunch, BMagic_MagmaBreathRecordFly, BMagic_MagmaBreathRecordLand,
    BMagic_MagmaBreathFlareFade};

/* D_801EFA14 */
BattleEffect g_BMagicMagmaBreathEffects[BMAGIC_MAGMA_BREATH_EFFECT_COUNT] ALIGNED(4) = {{0}};
