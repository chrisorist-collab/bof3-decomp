/* magic069: one source file; the bytes show no boundary inside this image. */
#include "magic069_03.h"

#define BMAGIC_INFLUENCE_RIGHT_RING_STEP_COUNT 5
#define BMAGIC_INFLUENCE_LEFT_RING_STEP_COUNT  2
#define BMAGIC_INFLUENCE_MARK_STEP_COUNT       5

static PORT(const) Callback s_BMagicInfluenceRightRingStepHandlers[BMAGIC_INFLUENCE_RIGHT_RING_STEP_COUNT];
static PORT(const) Callback s_BMagicInfluenceLeftRingStepHandlers[BMAGIC_INFLUENCE_LEFT_RING_STEP_COUNT];
static PORT(const) Callback s_BMagicInfluenceMarkStepHandlers[BMAGIC_INFLUENCE_MARK_STEP_COUNT];

static void BMagic_InfluenceInit(void);
static void BMagic_InfluenceDrawRing(void);
static void BMagic_InfluenceDrawFans(void);
static void BMagic_InfluenceSpawnMarks(void);
static void BMagic_InfluenceDrawMark(void);

/* The module entry: runs the init, then Effect_MarkDamagedOnZeroTick. */
/* func_801EEC04 */
MATCH static void BMagic_InfluenceUpdate(void) {
    ACTOR_RUN_MODE_HANDLER(BMagic_InfluenceInit, Effect_MarkDamagedOnZeroTick);
}

/* func_801EEC5C */
MATCH static void BMagic_InfluenceInit(void) {
    u8           i;
    u8           slot;
    PartyMember* actor;
    u16*         dest;
    u16*         src;

    actor                             = g_Battle.selected_actor;
    SELF(PartyMember)->screen_x.value = actor->screen_x.value;
    SELF(PartyMember)->screen_y.value = actor->screen_y.value;
    SELF(PartyMember)->param.timer    = 0;
    SELF(PartyMember)->header.mode += 1;
    for (i = 0; i < BMAGIC_INFLUENCE_RING_COUNT; i++) {
        PartyMember* work;

        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_INFLUENCE);
        work                               = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = BMAGIC_INFLUENCE_EFFECT_RIGHT_RING;
        g_BattleEffects[slot].param.timer  = i;
        g_BattleEffects[slot].arg.count    = i + 1;
        g_BattleEffects[slot].target.party = work;
        SELF(PartyMember)->param.timer += 1;
    }
    for (i = 0; i < BMAGIC_INFLUENCE_RING_COUNT; i++) {
        PartyMember* work;

        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_INFLUENCE);
        work                               = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = BMAGIC_INFLUENCE_EFFECT_LEFT_RING;
        g_BattleEffects[slot].param.timer  = i;
        g_BattleEffects[slot].arg.count    = i + 1;
        g_BattleEffects[slot].target.party = work;
        SELF(PartyMember)->param.timer += 1;
    }
    /* Copies the first three CLUTs of arena palette row 26 into the work copy. */
    BMAGIC_POINT_AT_PALETTE_ROW(dest, src, i);
    for (; i < 16; i++) {
        dest[i]      = src[i];
        dest[i + 16] = src[i + 16];
        dest[i + 32] = src[i + 32];
    }
    g_GfxPalettePending = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EEE90 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_InfluenceDrawCross(void);

/* Runs the right ring step that header.step selects and draws its ring and fans, and from step 3 a cross. */
/* func_801EEED4 */
MATCH static void BMagic_InfluenceRightRingUpdate(void) {
    s32 tpage;

    SYS_DISPATCH_BYTE(s_BMagicInfluenceRightRingStepHandlers, SELF(PartyMember)->header.step);
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
    if (SELF(PartyMember)->header.flags & 0x1) {
        if (SELF(PartyMember)->header.step != 0) {
            BMagic_InfluenceDrawRing();
            BMagic_InfluenceDrawFans();
        }
    }
    if (SELF(PartyMember)->header.flags & 0x1) {
        if (SELF(PartyMember)->header.step >= 3) {
            BMagic_InfluenceDrawCross();
        }
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
}

/* Right ring step 0: after its delay places the ring 0x37 right of the effect battler's screen point and sets its radius to 32. */
/* func_801EF034 */
MATCH static void BMagic_InfluenceRightRingStart(void) {
    PartyMember* src;
    PartyMember* dest;

    if (--SELF(PartyMember)->arg.count == 0) {
        dest                     = SELF(PartyMember);
        src                      = g_BattleEffectBattler;
        dest->vars[0]            = 0xB;
        dest->screen_x.value     = src->screen_x.value + 0x37;
        dest->screen_y.value     = src->screen_y.value - 0x10;
        dest->arg.count          = 0;
        SELF(PartyMember)->timer = 32;
        SELF(PartyMember)->header.step++;
    }
}

/* Right ring step 1: moves the ring left over 11 frames; the first ring plays the sound and advances, the others end. */
/* func_801EF0C4 */
MATCH static void BMagic_InfluenceRightRingApproach(void) {
    s32 step_next;

    step_next                  = SELF(PartyMember)->vars[0] - 1;
    SELF(PartyMember)->vars[0] = step_next;
    SELF(PartyMember)->screen_x.value -= step_next;
    if (SELF(PartyMember)->vars[0] == 0) {
        if (SELF(PartyMember)->param.timer == 0) {
            SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 3));
            SELF(PartyMember)->header.step += 1;
            return;
        }
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

/* Right ring step 2: after 16 frames spawns the marks and advances. */
/* func_801EF15C */
MATCH static void BMagic_InfluenceRightRingSpawnMarks(void) {
    u8 count;

    count                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = count;
    if ((count & BYTE_MASK) == 0x10) {
        BMagic_InfluenceSpawnMarks();
        SELF(PartyMember)->param.timer = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* Right ring step 3: pulses its shade until the effect battler's count of live pieces is 1, then plays the sound and advances. */
/* func_801EF1D0 */
MATCH static void BMagic_InfluenceRightRingPulse(void) {
    u8 count;
    u8 value2;

    if (SELF(PartyMember)->param.timer != 0) {
        count                        = SELF(PartyMember)->arg.count + 4;
        SELF(PartyMember)->arg.count = count;
        if ((count & BYTE_MASK) == 0x10) {
            SELF(PartyMember)->param.timer = 0;
        }
    } else {
        value2                       = SELF(PartyMember)->arg.count - 2;
        SELF(PartyMember)->arg.count = value2;
        if (!(value2 & BYTE_MASK)) {
            SELF(PartyMember)->param.timer = 1;
        }
    }
    if (g_BattleEffectBattler->param.timer == 1) {
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
        SELF(PartyMember)->arg.count = 0x10;
        SELF(PartyMember)->header.step += 1;
    }
}

/* Right ring step 4: shrinks the radius by 2 per frame to 8, then lowers the count of live pieces and clears the effect. */
/* func_801EF2AC */
MATCH static void BMagic_InfluenceRightRingEnd(void) {
    PartyMember* work;
    u8           next;

    work        = SELF(PartyMember);
    next        = work->timer - 2;
    work->timer = next;
    if (next == 8) {
        g_BattleEffectBattler->param.timer--;
        Effect_Reset();
    }
}

/* Runs the left ring step that header.step selects and draws its ring and fans. */
/* func_801EF30C */
MATCH static void BMagic_InfluenceLeftRingUpdate(void) {
    SYS_DISPATCH_BYTE(s_BMagicInfluenceLeftRingStepHandlers, SELF(PartyMember)->header.step);
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_OVER_BATTLERS, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256));
    if (SELF(PartyMember)->header.flags & 0x1 && SELF(PartyMember)->header.step != 0) {
        BMagic_InfluenceDrawRing();
        BMagic_InfluenceDrawFans();
    }
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_OVER_BATTLERS, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256));
}

/* Left ring step 0: after its delay places the ring 0x37 left of the effect battler's screen point and sets its radius to 32. */
/* func_801EF430 */
MATCH static void BMagic_InfluenceLeftRingStart(void) {
    PartyMember* src;
    PartyMember* dest;

    if (--SELF(PartyMember)->arg.count == 0) {
        dest                     = SELF(PartyMember);
        src                      = g_BattleEffectBattler;
        dest->vars[0]            = 0xB;
        dest->screen_x.value     = src->screen_x.value - 0x37;
        dest->screen_y.value     = src->screen_y.value - 0x10;
        dest->arg.count          = 0;
        SELF(PartyMember)->timer = 32;
        SELF(PartyMember)->header.step++;
    }
}

/* Left ring step 1: moves the ring right over 11 frames, then lowers the count of live pieces and clears the effect. */
/* func_801EF4C0 */
MATCH static void BMagic_InfluenceLeftRingApproach(void) {
    s32 count;

    count                      = SELF(PartyMember)->vars[0] - 1;
    SELF(PartyMember)->vars[0] = count;
    SELF(PartyMember)->screen_x.value += count;
    if (SELF(PartyMember)->vars[0] == 0) {
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

/* Runs the mark step that header.step selects from s_BMagicInfluenceMarkStepHandlers. */
/* func_801EF520 */
MATCH static void BMagic_InfluenceMarkUpdate(void) {
    SYS_DISPATCH_TASK(s_BMagicInfluenceMarkStepHandlers, step, g_Self);
}

/* Mark step 0: starts a palette fade on the mark's battler and places the mark's quad at its upper left. */
/* func_801EF564 */
MATCH static void BMagic_InfluenceMarkStart(void) {
    PartyMember* battler;
    u8           slot;
    u16          y;

    if (SELF(PartyMember)->param.timer < BATTLE_PARTY_CHARACTERS_COUNT) {
        battler = &g_Game.members[SELF(PartyMember)->param.timer];
    } else {
        battler = (PartyMember*)&ENEMY_COMBATANT(SELF(PartyMember)->param.timer);
    }
    GFX_PaletteFreeFadeTarget(battler);
    SELF(PartyMember)->timer          = GFX_PaletteAllocFade(battler, 0, 0, 0, 1);
    SELF(PartyMember)->screen_x.value = battler->screen_x.value - 32;
    y                                 = battler->screen_y.value - 12;
    SELF(PartyMember)->screen_y.value = y;
    slot                              = SELF(PartyMember)->param.timer;
    if (slot < BATTLE_PARTY_CHARACTERS_COUNT) {
        if (g_Game.members[slot].facing < 2) {
            SELF(PartyMember)->screen_y.value = y - s_BattlePanelYOffsets[g_Game.members[slot].chr.character_id * 2];
        } else {
            SELF(PartyMember)->screen_y.value = y - D_801EB109[g_Game.members[slot].chr.character_id * 2];
        }
    } else {
        SELF(PartyMember)->screen_y.value =
            y - ENCOUNTER_ENEMIES[g_BattleEnemyBattlers[slot - BATTLE_PARTY_CHARACTERS_COUNT].type].height;
    }
    SELF(PartyMember)->arg.count = 0;
    SELF(PartyMember)->header.step += 1;
}

/* Mark step 1: raises the battler's palette fade by 1 per frame to 16. */
/* func_801EF724 */
MATCH static void BMagic_InfluenceMarkFadeIn(void) {
    g_PaletteFades[SELF(PartyMember)->timer].offset.r += 1;
    g_PaletteFades[SELF(PartyMember)->timer].offset.g += 1;
    g_PaletteFades[SELF(PartyMember)->timer].offset.b += 1;
    if (g_PaletteFades[SELF(PartyMember)->timer].offset.r == 16) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* Mark step 2: lowers the battler's palette fade to 0, plays the sound for the first mark, frees the fade and restores the battler's poison fade. */
/* func_801EF834 */
MATCH static void BMagic_InfluenceMarkFadeOut(void) {
    g_PaletteFades[SELF(PartyMember)->timer].offset.r -= 1;
    g_PaletteFades[SELF(PartyMember)->timer].offset.g -= 1;
    g_PaletteFades[SELF(PartyMember)->timer].offset.b -= 1;
    if (g_PaletteFades[SELF(PartyMember)->timer].offset.r == 0) {
        if (SELF(PartyMember)->pick.vars == 0) {
            SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 2));
        }
        GFX_PaletteFreeFade(SELF(PartyMember)->timer);
        Battle_FadePoisonedBattler(SELF(PartyMember)->param.timer);
        SELF(PartyMember)->arg.count = 0;
        SELF(PartyMember)->timer     = 4;
        SELF(PartyMember)->header.step += 1;
    }
}

/* Mark step 3: draws the mark's quad, which grows 4 per frame to 24 tall, for 20 frames. */
/* func_801EF9C4 */
MATCH static void BMagic_InfluenceMarkGrow(void) {
    u8 timer;
    u8 counter;

    BMagic_InfluenceDrawMark();
    timer = SELF(PartyMember)->timer;
    if ((timer & BYTE_MASK) != 24) {
        SELF(PartyMember)->timer = timer + 4;
    }
    counter                      = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = counter;
    if ((counter & BYTE_MASK) == 0x14) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_TickDownAndClear.inc.c"

/* Draws the mark: a 48 wide textured quad as tall as the effect's timer. */
/* func_801EFA84 */
MATCH static void BMagic_InfluenceDrawMark(void) {
    POLY_FT4* prim;
    s32       tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_FOREGROUND, tpage);
    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    setXY4(prim, SELF(PartyMember)->screen_x.value, SELF(PartyMember)->screen_y.value,
           SELF(PartyMember)->screen_x.value + 48, SELF(PartyMember)->screen_y.value, SELF(PartyMember)->screen_x.value,
           SELF(PartyMember)->screen_y.value + SELF(PartyMember)->timer, SELF(PartyMember)->screen_x.value + 48,
           SELF(PartyMember)->screen_y.value + SELF(PartyMember)->timer);
    setTPage(prim, TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 896, 256);
    setClut(prim, 32, 506);
    setUV4(prim, 0, 32, 64, 32, 0, SELF(PartyMember)->timer + 32, 64, SELF(PartyMember)->timer + 32);
    PSX_SET_NEUTRAL_RGB(prim);
    GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(POLY_FT4));
}

/* Draws four fans of three shaded triangles round the effect's screen point, one per quarter turn at the timer radius; their red and green shades change with the step. */
/* func_801EFC00 */
MATCH static void BMagic_InfluenceDrawFans(void) {
    POLY_G3* prim;
    s32      i;
    s32      j;

    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->timer;
    g_ScratchPad.cells.halves[1] = (SELF(PartyMember)->timer >> 2) + 1;
    if (SELF(PartyMember)->header.step < 2) {
        g_ScratchPad.cells.halves[3] = 0x80 - SELF(PartyMember)->param.timer * 48;
        g_ScratchPad.cells.halves[4] = 0x80 - SELF(PartyMember)->param.timer * 48;
    } else {
        g_ScratchPad.cells.halves[3] = SELF(PartyMember)->arg.count * 6 + 0x80;
        g_ScratchPad.cells.halves[4] = 0x80 - SELF(PartyMember)->arg.count * 6;
    }
    for (i = 0; i < 4; i++) {
        g_ScratchPad.cells.halves[6] =
            SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(i << 10), g_ScratchPad.cells.halves[0]);
        g_ScratchPad.cells.halves[7] =
            SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(i << 10), g_ScratchPad.cells.halves[0]);
        for (j = 0; j < 3; j++) {
            prim = GFX_CURSOR(POLY_G3);
            SetPolyG3(prim);
            PSX_SET_SEMI_TRANSPARENT(prim);
            setXY0(prim, g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[7]);
            g_ScratchPad.cells.halves[2] = ((g_BMagicInfluenceFanPhases[j] + i * 16) & 0x3F) << 6;
            prim->x1                     = g_ScratchPad.cells.halves[6] +
                                           FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]);
            prim->y1                     = g_ScratchPad.cells.halves[7] +
                                           FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]);
            g_ScratchPad.cells.halves[2] = ((g_BMagicInfluenceFanPhases[j + 1] + i * 16) & 0x3F) << 6;
            prim->x2                     = g_ScratchPad.cells.halves[6] +
                                           FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]);
            prim->y2                     = g_ScratchPad.cells.halves[7] +
                                           FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]);
            setRGB0(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[4], 1);
            setRGB1(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[4], 1);
            setRGB2(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[4], 1);
            GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_G3));
        }
    }
}

/* Draws a ring of 64 line segments round the effect's screen point, keeping the middle half of every sixteen, at the timer radius. */
/* func_801EFF14 */
MATCH static void BMagic_InfluenceDrawRing(void) {
    LINE_F2* prim;
    s32      i;
    s32      segment;

    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->timer;
    g_ScratchPad.cells.halves[6] = SELF(PartyMember)->screen_x.value;
    g_ScratchPad.cells.halves[7] = SELF(PartyMember)->screen_y.value;
    if (SELF(PartyMember)->header.step < 2) {
        g_ScratchPad.cells.halves[3] = 0x80 - SELF(PartyMember)->param.timer * 48;
    } else {
        g_ScratchPad.cells.halves[3] = 0x80;
    }
    for (segment = 0, i = 0; i < 64; i++, segment++) {
        if ((segment & 0xC) == 4 || (segment & 0xC) == 8) {
            prim = GFX_CURSOR(LINE_F2);
            SetLineF2(prim);
            PSX_SET_SEMI_TRANSPARENT(prim);
            g_ScratchPad.cells.halves[2] = i << 6;
            setXY0(prim,
                   g_ScratchPad.cells.halves[6] +
                       FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]),
                   g_ScratchPad.cells.halves[7] +
                       FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]));
            g_ScratchPad.cells.halves[2] = (i + 1) << 6;
            prim->x1                     = g_ScratchPad.cells.halves[6] +
                                           FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
            prim->y1                     = g_ScratchPad.cells.halves[7] +
                                           FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
            setRGB0(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
            GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(LINE_F2));
        }
    }
}

/* Draws a cross of two 8 long lines at the effect's screen point. */
/* func_801F0104 */
MATCH static void BMagic_InfluenceDrawCross(void) {
    LINE_F2* line;
    s16*     shade;

    shade                        = &g_ScratchPad.cells.halves[3];
    line                         = GFX_CURSOR(LINE_F2);
    *shade                       = 0x80;
    g_ScratchPad.cells.halves[6] = SELF(PartyMember)->screen_x.value;
    g_ScratchPad.cells.halves[7] = SELF(PartyMember)->screen_y.value;
    SetLineF2(line);
    PSX_SET_SEMI_TRANSPARENT(line);
    setXY0(line, g_ScratchPad.cells.halves[6] - 4, g_ScratchPad.cells.halves[7]);
    line->x1 = g_ScratchPad.cells.halves[6] + 4;
    line->y1 = g_ScratchPad.cells.halves[7];
    setRGB0(line, *shade, *shade, *shade);
    GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(LINE_F2));
    line = GFX_CURSOR(LINE_F2);
    SetLineF2(line);
    PSX_SET_SEMI_TRANSPARENT(line);
    setXY0(line, g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[7] + 4);
    line->x1 = g_ScratchPad.cells.halves[6];
    line->y1 = g_ScratchPad.cells.halves[7] - 4;
    setRGB0(line, *shade, *shade, *shade);
    GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(LINE_F2));
}

/* Spawns a mark on every selectable battler other than the actor and the target that is confused, charging or has under 2 intelligence, and counts them in the effect battler's byte 0x0B. */
/* func_801F0274 */
MATCH static void BMagic_InfluenceSpawnMarks(void) {
    s32          i;
    s32          count;
    s32          slot;
    PartyMember* work;

    count = 0;
    for (i = 0; i < 8; i++) {
        if (Battle_SlotIsBlocked((u8)(i + BATTLE_PARTY_CHARACTERS_COUNT)) == 0 &&
            g_Battle.active_battler != i + BATTLE_PARTY_CHARACTERS_COUNT &&
            g_Battle.target_selector != i + BATTLE_PARTY_CHARACTERS_COUNT) {
            if (g_BattleEnemyBattlers[i].stats.intelligence < 2 ||
                (g_BattleEnemyBattlers[i].status & STATUS_CONFUSED) ||
                (g_BattleEnemyBattlers[i].turn.action_flags.value & BATTLER_ACTION_CHARGING)) {
                slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_INFLUENCE) & BYTE_MASK;
                work = g_BattleEffectBattler;
                g_BattleEffects[slot].header.mode  = BMAGIC_INFLUENCE_EFFECT_MARK;
                g_BattleEffects[slot].pick.vars    = count;
                g_BattleEffects[slot].param.timer  = i + BATTLE_PARTY_CHARACTERS_COUNT;
                g_BattleEffects[slot].target.party = work;
                g_BattleEffectBattler->param.timer += 1;
                count++;
            }
        }
    }
    for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
        if (Battle_SlotIsBlocked((u8)i) == 0 && g_Battle.active_battler != i && g_Battle.target_selector != i) {
            if (g_Game.members[i].chr.stats.intelligence < 2 || (g_Game.members[i].chr.status & STATUS_CONFUSED) ||
                (g_Game.members[i].u.turn.action_flags.value & BATTLER_ACTION_CHARGING) ||
                (g_Game.members[i].u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM_QUEUED)) {
                slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_INFLUENCE) & BYTE_MASK;
                work = g_BattleEffectBattler;
                g_BattleEffects[slot].header.mode  = BMAGIC_INFLUENCE_EFFECT_MARK;
                g_BattleEffects[slot].pick.vars    = count;
                g_BattleEffects[slot].param.timer  = i;
                g_BattleEffects[slot].target.party = work;
                g_BattleEffectBattler->param.timer += 1;
                count++;
            }
        }
    }
}

/* D_801F04F8 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {
    BMagic_InfluenceRightRingUpdate, BMagic_InfluenceLeftRingUpdate, BMagic_InfluenceMarkUpdate};

/* D_801F0504 */
static PORT(const) Callback s_BMagicInfluenceRightRingStepHandlers[BMAGIC_INFLUENCE_RIGHT_RING_STEP_COUNT] = {
    BMagic_InfluenceRightRingStart, BMagic_InfluenceRightRingApproach, BMagic_InfluenceRightRingSpawnMarks,
    BMagic_InfluenceRightRingPulse, BMagic_InfluenceRightRingEnd};
/* D_801F0518 */
static PORT(const) Callback s_BMagicInfluenceLeftRingStepHandlers[BMAGIC_INFLUENCE_LEFT_RING_STEP_COUNT] = {
    BMagic_InfluenceLeftRingStart, BMagic_InfluenceLeftRingApproach};
/* D_801F0520 */
static PORT(const) Callback s_BMagicInfluenceMarkStepHandlers[BMAGIC_INFLUENCE_MARK_STEP_COUNT] = {
    BMagic_InfluenceMarkStart, BMagic_InfluenceMarkFadeIn, BMagic_InfluenceMarkFadeOut, BMagic_InfluenceMarkGrow,
    Effect_TickDownAndClear};

/* D_801F0534 */
u8 g_BMagicInfluenceFanPhases[BMAGIC_INFLUENCE_FAN_PHASE_COUNT] = {8, 32, 56, 8};
