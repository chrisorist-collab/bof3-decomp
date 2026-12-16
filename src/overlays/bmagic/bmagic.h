#ifndef BMAGIC_FAMILY_H
#define BMAGIC_FAMILY_H

#include "game.h"
#include "overlays/battle/battle.h"
#include "platform/platform.h"

#define BMAGIC_PHASE_ANGLE(phase)    ((phase) << 6)
#define BMAGIC_PHASE_MASK            0x3F

/* The ordering-table layers a battle magic effect draws on, relative to the battlers. */
#define BMAGIC_LAYER_FOREGROUND      (GFX_LAYER_BATTLE_SCENE - 2) /* in front of the effects on layer 3 */
#define BMAGIC_LAYER_OVER_BATTLERS   (GFX_LAYER_BATTLE_SCENE - 1) /* in front of the battlers */
#define BMAGIC_LAYER_BEHIND_BATTLERS (GFX_LAYER_BATTLE_SCENE + 1) /* behind the battlers */

/* The visible colours of palette row 26 (BATL_OVR). */
#define BATTLE_PALETTE_SOURCE_COLORS (&g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW][AREA_PALETTE_FIRST_VISIBLE_COLOR])
#define BATTLE_EFFECT_PALETTE_COLORS (&g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][AREA_PALETTE_FIRST_VISIBLE_COLOR])

/* The bytes a sparkle ray reserves in its cell packet. */
#define BMAGIC_RAY_CELL_SIZE         32

/* The statements of Effect_SetActorMatrix after its rotation is set; each member declares pos, rot, matrix and flags. */
#define BMAGIC_PROJECT_ACTOR_MATRIX(SPAN_WORK)                         \
    pos.vx = (SELF(PartyMember)->pos.x.fixed >> 9) - AREA_CELL_ORIGIN; \
    pos.vy = (SELF(PartyMember)->pos.y.fixed >> 9) - AREA_CELL_ORIGIN; \
    pos.vz = -COORD_INT((SPAN_WORK)->pos.z) / 2;                       \
    RotTransMatrix(&pos, matrix, &flags);                              \
    Camera_SetModelMatrix(&rot, &matrix)

/* The statements of Effect_SetActorMatrix with a zero rotation. */
#define BMAGIC_SET_ACTOR_MATRIX_SPAN(SPAN_WORK) \
    PushMatrix();                               \
    rot.vx = 0;                                 \
    rot.vy = 0;                                 \
    rot.vz = 0;                                 \
    BMAGIC_PROJECT_ACTOR_MATRIX(SPAN_WORK)

#define BMAGIC_SET_ACTOR_MATRIX() BMAGIC_SET_ACTOR_MATRIX_SPAN(SELF(PartyMember))

/* Draw one part of an effect inside its actor matrix: set it, draw, restore. */
#define BMAGIC_DRAW_IN_ACTOR_MATRIX(draw) \
    Effect_SetActorMatrix();              \
    draw();                               \
    PopMatrix()

/* Draw while the effect task is in use. */
#define BMAGIC_DRAW_IF_ALIVE(draw)              \
    if (SELF(PartyMember)->header.flags != 0) { \
        BMAGIC_DRAW_IN_ACTOR_MATRIX(draw);      \
    }

/* Draw while the effect task is in use and past its setup step. */
#define BMAGIC_DRAW_IF_RUNNING(draw)                                                   \
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) { \
        BMAGIC_DRAW_IN_ACTOR_MATRIX(draw);                                             \
    }

/* Run the step handler the table gives, then draw the effect while it is running. */
#define BMAGIC_DISPATCH_AND_DRAW(table, draw)                 \
    SYS_DISPATCH_BYTE(table, SELF(PartyMember)->header.step); \
    BMAGIC_DRAW_IF_RUNNING(draw)

/* Run a copied step handler table, then queue the grid actor while running (past step 0). */
#define BMAGIC_DISPATCH_STEPS_GRID_IF_RUNNING(Type, table)                             \
    Type handlers;                                                                     \
    handlers = (table);                                                                \
    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.step);                 \
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) { \
        Area_AddGridActor();                                                           \
    }

/* Run a copied step handler table, then queue the grid actor while alive. */
#define BMAGIC_DISPATCH_STEPS_GRID_IF_ALIVE(Type, table)               \
    Type handlers;                                                     \
    handlers = (table);                                                \
    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.step); \
    if (SELF(PartyMember)->header.flags != 0) {                        \
        Area_AddGridActor();                                           \
    }

/* Run the step handler the table gives, then call draw while running. */
#define BMAGIC_DISPATCH_AND_CALL_RUNNING(table, draw)                                  \
    SYS_DISPATCH_BYTE(table, SELF(PartyMember)->header.step);                          \
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) { \
        draw();                                                                        \
    }

/* Run the step handler the table gives, then project range and call draw while running. */
#define BMAGIC_DISPATCH_PROJECT_AND_DRAW(table, draw)                                  \
    SYS_DISPATCH_BYTE(table, SELF(PartyMember)->header.step);                          \
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) { \
        Battle_ProjectRange();                                                         \
        draw();                                                                        \
    }

/* Switch to battle magic scripts, dispatch the step table, queue grid actor while running, and restore area scripts. */
#define BMAGIC_DISPATCH_SCRIPT_GRID(table)                                             \
    g_Scripts = BMAGIC_SCRIPT_TABLE;                                                   \
    SYS_DISPATCH_BYTE(table, SELF(PartyMember)->header.step);                          \
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) { \
        Area_AddGridActor();                                                           \
    }                                                                                  \
    g_Scripts = AREA_SCRIPT_TABLE

/* Draw while the effect task is in use and past its setup step, in a matrix the effect builds itself. */
#define BMAGIC_DRAW_IF_RUNNING_IN_OWN_MATRIX(set_matrix, draw)                         \
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) { \
        set_matrix();                                                                  \
        draw();                                                                        \
        PopMatrix();                                                                   \
    }

/* Run the step handler the table gives, then draw the running effect in its own matrix. */
#define BMAGIC_DISPATCH_AND_DRAW_IN_OWN_MATRIX(table, set_matrix, draw) \
    SYS_DISPATCH_BYTE(table, SELF(PartyMember)->header.step);           \
    BMAGIC_DRAW_IF_RUNNING_IN_OWN_MATRIX(set_matrix, draw)

/* The battler the target selector names. */
#define BMAGIC_SELECT_TARGET_BATTLER()                      \
    selector = LOBU(g_Battle.target_selector);              \
    if (selector < BATTLE_PARTY_CHARACTERS_COUNT) {         \
        battler = &g_Game.members[selector];                \
    } else {                                                \
        battler = (PartyMember*)&ENEMY_COMBATANT(selector); \
    }

/* Free the palette fade of the battler the target selector names (a party member below BATTLE_PARTY_CHARACTERS_COUNT, else an enemy battler). */
#define BMAGIC_RELEASE_TARGET_AND_PLAY()                \
    slot = LOBU(g_Battle.target_selector);              \
    if (slot < BATTLE_PARTY_CHARACTERS_COUNT) {         \
        battler = &g_Game.members[slot];                \
    } else {                                            \
        battler = (PartyMember*)&ENEMY_COMBATANT(slot); \
    }                                                   \
    GFX_PaletteFreeFadeTarget(battler);                 \
    selector = (u8*)&g_Battle.target_selector;          \
    Battle_FadePoisonedBattler(*selector);              \
    Battle_MarkDamaged(*selector);                      \
    g_Battle.flags |= BATTLE_STATE_EFFECT_PLAYING;      \
    Effect_Reset()

/* The sway step of the effect work record WORK points to: phase_0C advances and its low six bits set the wave (also stored in the scratchpad halfword at 0x1F800006), which moves unk_20 around unk_08 by 0x18 * sin. */
#define BMAGIC_SWAY_EFFECT_WORK(WORK, CLEAR)                                                                 \
    phase                        = (WORK)->phase_0C + 1;                                                     \
    (WORK)->phase_0C             = phase;                                                                    \
    phase                        = phase & BMAGIC_PHASE_MASK;                                                \
    g_ScratchPad.cells.halves[3] = BMAGIC_PHASE_ANGLE(phase);                                                \
    (WORK)->screen_x             = (WORK)->base_screen_x + FIXED_MUL(rsin(BMAGIC_PHASE_ANGLE(phase)), 0x18); \
    (WORK)->screen_y             = (WORK)->screen_y + (WORK)->screen_y_step;                                 \
    if ((g_FrameCount & 3) == 0) {                                                                           \
        (WORK)->radius = (WORK)->radius - 1;                                                                 \
    }                                                                                                        \
    timer            = (WORK)->timer_05 - 1;                                                                 \
    (WORK)->timer_05 = timer;                                                                                \
    if (timer == 0) {                                                                                        \
        g_BattleEffectBattler->param.timer -= 1;                                                             \
        CLEAR();                                                                                             \
    }

/* The sway-advance step of the effect work record WORK points to: phase_0C advances and its low six bits set the wave (also stored in the scratchpad halfword at 0x1F800006), which moves unk_20 around unk_08 by 0x18 * sin. */
#define BMAGIC_SWAY_ADVANCE_WORK(WORK)                                                                                \
    phase                        = (WORK)->phase_0C + 1;                                                              \
    (WORK)->phase_0C             = phase;                                                                             \
    wave                         = phase & BMAGIC_PHASE_MASK;                                                         \
    g_ScratchPad.cells.halves[3] = (s16)BMAGIC_PHASE_ANGLE(wave);                                                     \
    (WORK)->screen_x             = (WORK)->base_screen_x + FIXED_MUL((s32)rsin((s16)BMAGIC_PHASE_ANGLE(wave)), 0x18); \
    tick                         = (WORK)->radius + 1;                                                                \
    (WORK)->screen_y             = (WORK)->screen_y + (WORK)->screen_y_step;                                          \
    (WORK)->radius               = tick;                                                                              \
    if ((tick & BYTE_MASK) == (WORK)->index) {                                                                        \
        (WORK)->header.step += 1;                                                                                     \
    }

/* One remembered position of an effect's trail. */
typedef Pos2 BMagicTrailPoint;

#define BMAGIC_TRAIL_LENGTH 32

/* Shift the points of the trail TRAIL[unk_04] from unk_0B up to unk_0A - 1 one place toward the end, freeing the point at unk_0B. A statement macro. */
#define BMAGIC_SHIFT_TRAIL(TRAIL)                                                                            \
    i = SELF(PartyMember)->timer - 1;                                                                        \
    while (i >= SELF(PartyMember)->param.timer) {                                                            \
        (TRAIL)[SELF(PartyMember)->pick.variant][i + 1].vx = (TRAIL)[SELF(PartyMember)->pick.variant][i].vx; \
        (TRAIL)[SELF(PartyMember)->pick.variant][i + 1].vy = (TRAIL)[SELF(PartyMember)->pick.variant][i].vy; \
        i -= 1;                                                                                              \
    }

/* Decrement the active effect ticker. */
#define BMAGIC_TICK_EFFECT_WORK() (g_BattleEffectBattler->param.timer--)

/* Kept: as an inline taking the table by value the frame is 56 bytes where retail has 48 (func_801EEC1C in magic086). */
#define BMAGIC_DISPATCH_STEP_HANDLERS(table, field) \
    handlers = (table);                             \
    handlers.steps[SELF(PartyMember)->field]()

/* Copy the active battler's work image into a free effect slot. */
#define BMAGIC_ALLOC_BATTLER_EFFECT()                              \
    index  = Battle_AllocEffect(1, BMAGIC_EFFECT_SKILL_STRIKE);    \
    active = g_Battle.active_battler;                              \
    if (BATTLER_IS_PLAYER(active)) {                               \
        Battler* image;                                            \
                                                                   \
        image           = (Battler*)&g_Game.members[active];       \
        slot            = &g_BattleEffects[index & BYTE_MASK];     \
        *(Battler*)slot = *image;                                  \
    } else {                                                       \
        Battler* image;                                            \
        u32      enemy;                                            \
                                                                   \
        slot            = &g_BattleEffects[index & BYTE_MASK];     \
        enemy           = active - BATTLE_PARTY_CHARACTERS_COUNT;  \
        image           = (Battler*)&g_BattleEnemyBattlers[enemy]; \
        *(Battler*)slot = *image;                                  \
    }

/* Go to the effect's next step. */
static inline void BMagic_NextStep(void) {
    PartyMember* work = SELF(PartyMember);

    work->header.step = (u8)(work->header.step + 1);
}

/* Clear the local effect work. */
static inline void BMagic_ResetLocalWork(void) {
    SELF(PartyMember)->header.flags = 0;
    SELF(PartyMember)->header.mode  = 0;
    SELF(PartyMember)->header.step  = 0;
    SELF(PartyMember)->sub.sub_step = 0;
    SELF(PartyMember)->pick.vars    = 0;
}

/* Free every row of the image's effect slot table, counting with `i`. */
#define BMAGIC_CLEAR_EFFECTS(i)                       \
    for ((i) = 0; (i) < BMAGIC_EFFECT_COUNT; (i)++) { \
        BMAGIC_EFFECT_SLOTS[i].header.flags = 0;      \
        BMAGIC_EFFECT_SLOTS[i].header.mode  = 0;      \
        BMAGIC_EFFECT_SLOTS[i].header.step  = 0;      \
    }

/* Run a handler for each effect slot in use, with the slot as the task and its target as the effect battler. */
#define BMAGIC_RUN_EFFECT_SLOTS(slots, handler)               \
    for (i = 0; i < BMAGIC_EFFECT_COUNT; i++) {               \
        if ((slots)[i].header.flags & BMAGIC_EFFECT_IN_USE) { \
            saved_task    = SELF(PartyMember);                \
            saved_battler = g_BattleEffectBattler;            \
            SELF_SET((PartyMember*)&(slots)[i]);              \
            g_BattleEffectBattler = (slots)[i].target.party;  \
            handler();                                        \
            g_BattleEffectBattler = saved_battler;            \
            SELF_SET(saved_task);                             \
        }                                                     \
    }

/* Two-handler mode dispatch pairs used by BMagic_DispatchTaskPair and Effect_RunSlotsWithSetup. */
#define BMAGIC_TASK_PAIR_COUNT    2
/* Mode handlers copied from g_BMagicOverlayModeHandlers by BMagic_UpdateBattlerMode. */
#define BMAGIC_BATTLER_MODE_COUNT 7
/* Red, green, and blue color channels in spell tint tables. */
#define BMAGIC_RGB_CHANNELS       3

/* Run the task handler the spad task byte selects. */
static inline void BMagic_DispatchTaskPair(Callback first, Callback second) {
    Callback handlers[BMAGIC_TASK_PAIR_COUNT] = {first, second};

    handlers[SELF(PartyMember)->header.mode]();
}

/* Add `step` to the work counter, count the effect timer down and finish the effect at zero. */
static inline void BMagic_CountDownEffectTimer(u8 step) {
    PartyMember* work;
    PartyMember* active;
    u8           count;

    work = SELF(PartyMember);
    work->arg.count += step;
    work        = SELF(PartyMember);
    count       = work->timer - 1;
    work->timer = count;
    if (count == 0) {
        active = g_BattleEffectBattler;
        active->param.timer--;
        Effect_Reset();
    }
}

/* Go to the next effect mode and reload the work timer while the ticker is under `limit`. */
static inline void BMagic_AdvanceEffectStep(u8 limit) {
    PartyMember* work;

    work = SELF(PartyMember);
    if (work->param.timer < limit) {
        work->arg.count   = 8;
        work              = SELF(PartyMember);
        work->header.mode = work->header.mode + 1;
    }
}

/* A statement macro: the member declares its pointers and index, and the setup order is retail's. */
#define BMAGIC_POINT_AT_PALETTE_ROW(dest, src, i)          \
    (i)    = 0;                                            \
    (dest) = g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW]; \
    (src)  = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW]

/* Set the top bit of every halfword of that row in the working palette. */
#define BMAGIC_BRIGHTEN_PALETTE_ROW(dest, src, i) \
    BMAGIC_POINT_AT_PALETTE_ROW(dest, src, i);    \
    for (; (i) < AREA_PALETTE_COLORS; (i)++) {    \
        (dest)[i] = (src)[i] | PSX_COLOR_STP_BIT; \
    }

/* Swing the area camera pitch by 20 each tick, up on odd timer values and down on even ones; at zero, rest it at -60 degrees, reload the timer with `settle_ticks` and go to the next step. */
#define BMAGIC_SWING_CAMERA(settle_ticks)                  \
    do {                                                   \
        if ((SELF(PartyMember)->arg.count & 1) != 0) {     \
            g_AreaCameraAngle.vx += 20;                    \
        } else {                                           \
            g_AreaCameraAngle.vx -= 20;                    \
        }                                                  \
        if (--SELF(PartyMember)->arg.count == 0) {         \
            g_AreaCameraAngle.vx         = -DEG(60);       \
            SELF(PartyMember)->arg.count = (settle_ticks); \
            SELF(PartyMember)->header.step++;              \
        }                                                  \
    } while (0)

typedef StepHandlers3 BMagicDrawRingsStepHandlers;

ASSERT_PSX_SIZE(BMagicDrawRingsStepHandlers, 0x0C);

typedef StepHandlers3 BMagicBreathStepHandlers;

ASSERT_PSX_SIZE(BMagicBreathStepHandlers, 0x0C);

typedef StepHandlers4 BMagicRingStepHandlers;

ASSERT_PSX_SIZE(BMagicRingStepHandlers, 0x10);

typedef StepHandlers4 BMagicCastStepHandlers;

ASSERT_PSX_SIZE(BMagicCastStepHandlers, 0x10);

typedef StepHandlers5 BMagicEffectStepHandlers;

ASSERT_PSX_SIZE(BMagicEffectStepHandlers, 0x14);

typedef StepHandlers6 BMagicSequenceModeHandlers;

ASSERT_PSX_SIZE(BMagicSequenceModeHandlers, 0x18);

/* The step handlers Effect_DrawRings runs, indexed by header.step (byte 0x02). */
/* D_801EEC1C (magic076), D_801EEC2C (magic169) */
extern BMagicDrawRingsStepHandlers BMagic_EffectStepHandlers;

#define BMAGIC_EFFECT_PAD_0E_BYTES 6
#define BMAGIC_EFFECT_PAD_24_BYTES 2

/* The effect work record D_801F17B4 points to: func_801F006C clears bytes 0-4, func_801EF33C dispatches on mode. magic070-072 keep a pool of them, one record per sparkle; magic131 keeps a pool of 48. */
typedef struct BMagicEffect {
    /* 0x00 */ TaskHeader   header;
    /* 0x03 */ u8           color_index;
    /* 0x04 */ u8           sparkle_type;
    /* 0x05 */ u8           timer_05;
    /* 0x06 */ u8           radius;
    /* 0x07 */ u8           index;
    /* 0x08 */ u16          base_screen_x;
    /* 0x0A */ u16          screen_y_step;
    /* 0x0C */ u16          phase_0C;
    /* 0x0E */ u8           pad_0E[BMAGIC_EFFECT_PAD_0E_BYTES];
    /* 0x14 */ WorldPos     pos;
    /* 0x20 */ s16          screen_x;
    /* 0x22 */ u16          screen_y;
    /* 0x24 */ u8           pad_24[BMAGIC_EFFECT_PAD_24_BYTES];
    /* 0x26 */ s16          delay_timer;
    /* 0x28 */ PartyMember* battler;
} BMagicEffect;

/* header.flags bit of a BMagicEffect slot that is running. */
#define BMAGIC_EFFECT_IN_USE 0x01

ASSERT_OFFSET(BMagicEffect, color_index, 0x03);

ASSERT_OFFSET(BMagicEffect, sparkle_type, 0x04);
ASSERT_OFFSET(BMagicEffect, timer_05, 0x05);
ASSERT_OFFSET(BMagicEffect, radius, 0x06);
ASSERT_OFFSET(BMagicEffect, index, 0x07);
ASSERT_OFFSET(BMagicEffect, base_screen_x, 0x08);
ASSERT_OFFSET(BMagicEffect, screen_y_step, 0x0A);
ASSERT_OFFSET(BMagicEffect, phase_0C, 0x0C);
ASSERT_OFFSET(BMagicEffect, pos, 0x14);
ASSERT_OFFSET(BMagicEffect, screen_x, 0x20);
ASSERT_OFFSET(BMagicEffect, screen_y, 0x22);
ASSERT_OFFSET(BMagicEffect, delay_timer, 0x26);
ASSERT_OFFSET(BMagicEffect, battler, 0x28);
ASSERT_PSX_SIZE(BMagicEffect, 0x2C);

/* The sparkle types of the healing overlays: each picks the sparkle count, launch delay, rise and shade rows, and is stored in byte 0x04 of a sparkle record. */
typedef enum BMagicSparkleType {
    BMAGIC_SPARKLE_HEAL,
    BMAGIC_SPARKLE_REJUVENATE,
    BMAGIC_SPARKLE_RESTORE,
    BMAGIC_SPARKLE_CURE,
    BMAGIC_SPARKLE_TRANSFER
} BMagicSparkleType;

/* The record of an effect that orbits its battler: the angle advances every frame and the radius scales sin and cos. */
typedef struct BMagicOrbit {
    /* 0x00 */ TaskHeader header;
    /* 0x03 */ u8         roll_step;
    /* 0x04 */ u8         orbit_index;
    /* 0x05 */ u8         timer_05;
    /* 0x06 */ u8         timer_06;
    /* 0x07 */ u8         timer_07;
    /* 0x08 */ u8         frames_left;
    /* 0x09 */ u8         fade_level;
    /* 0x0A */ union {
        u8 delay;
        u8 z_step;
    } step;

    /* 0x0B */ u8       wedge_phase;
    /* 0x0C */ s16      radius;
    /* 0x0E */ u16      angle;
    /* 0x10 */ WorldPos pos;
} BMagicOrbit;

ASSERT_OFFSET(BMagicOrbit, radius, 0x0C);

ASSERT_OFFSET(BMagicOrbit, angle, 0x0E);
ASSERT_OFFSET(BMagicOrbit, pos, 0x10);
ASSERT_SIZE(BMagicOrbit, 0x1C);

#define BMAGIC_ORBIT_ROW_COUNT 96

/* One row of an orbit buffer: the orbit and the task that launched it. */
typedef struct BMagicOrbitRow {
    /* 0x00 */ BMagicOrbit  orbit;
    /* 0x1C */ PartyMember* owner;
} BMagicOrbitRow;

ASSERT_PSX_SIZE(BMagicOrbitRow, 0x20);

/* D_801F05F8 (magic106), D_801F1054 (magic063) */
extern BMagicOrbit* g_BMagicOrbit;

/* Steps the orbit work around its battler: the angle advances and the position follows it at the work's radius, the vertical span grows by step.z_step, and every other frame the effect timer drops. */
#define BMAGIC_ORBIT_BATTLER_AND_CLEAR(CLEAR)                                                         \
    g_BMagicOrbit->angle = (g_BMagicOrbit->angle + 0x40) & 0xFFF;                                     \
    g_BMagicOrbit->pos.x.fixed =                                                                      \
        g_BattleEffectBattler->pos.x.fixed + rsin(g_BMagicOrbit->angle) * g_BMagicOrbit->radius;      \
    g_BMagicOrbit->pos.y.fixed =                                                                      \
        g_BattleEffectBattler->pos.y.fixed + rcos((s16)g_BMagicOrbit->angle) * g_BMagicOrbit->radius; \
    COORD_INT(g_BMagicOrbit->pos.z) += g_BMagicOrbit->step.z_step;                                    \
    g_BMagicOrbit->wedge_phase++;                                                                     \
    if (g_FrameCount & 0x1) {                                                                         \
        if (--g_BMagicOrbit->fade_level == 0) {                                                       \
            g_BattleEffectBattler->param.timer--;                                                     \
            CLEAR();                                                                                  \
        }                                                                                             \
    }

/* D_801EF3E8 (magic161), D_801EF414 (magic145), D_801EF420 (magic159), D_801EF510 (magic065), D_801EF658 (magic054),
   D_801EF6CC (magic154), D_801EF718 (magic166), D_801EF72C (magic138), D_801EF770 (magic218), D_801EF784 (magic158),
   D_801EF7A0 (magic075), D_801EF818 (magic048), D_801EF89C (magic009), D_801EF8A0 (magic213), D_801EF8BC (magic115),
   D_801EF8D8 (magic045), D_801EF990 (magic017), D_801EF9A4 (magic038), D_801EF9B4 (magic146), D_801EFA00 (magic219),
   D_801EFA44 (magic130), D_801EFA84 (magic081), D_801EFA9C (magic050), D_801EFA9C (magic111), D_801EFB70 (magic042),
   D_801EFBB0 (magic012), D_801EFC2C (magic223), D_801EFC6C (magic040), D_801EFC88 (magic043), D_801EFCBC (magic101),
   D_801EFCC8 (magic068), D_801EFD54 (magic123), D_801EFD58 (magic132), D_801EFD8C (magic041), D_801EFDCC (magic100),
   D_801EFE00 (magic021), D_801EFE58 (magic004), D_801EFEB8 (magic020), D_801EFEE8 (magic143), D_801EFEEC (magic058),
   D_801EFF34 (magic046), D_801F0028 (magic088), D_801F0048 (magic105), D_801F0064 (magic066), D_801F00F8 (magic137),
   D_801F02A4 (magic079), D_801F02CC (magic122), D_801F0340 (magic098), D_801F0354 (magic086), D_801F0388 (magic225),
   D_801F03BC (magic013), D_801F0400 (magic063), D_801F041C (magic169), D_801F0424 (magic039), D_801F046C (magic110),
   D_801F0488 (magic076), D_801F04A8 (magic096), D_801F04B4 (magic001), D_801F04B8 (magic067), D_801F04D0 (magic144),
   D_801F04F8 (magic069), D_801F0508 (magic087), D_801F0550 (magic053), D_801F0554 (magic074), D_801F05B4 (magic129),
   D_801F05D8 (magic125), D_801F0668 (magic073), D_801F066C (magic059), D_801F06DC (magic220), D_801F0744 (magic056),
   D_801F0794 (magic103), D_801F07BC (magic092), D_801F0878 (magic078), D_801F089C (magic093), D_801F08B0 (magic167),
   D_801F08DC (magic124), D_801F08E8 (magic104), D_801F0988 (magic173), D_801F0994 (magic099), D_801F0A14 (magic044),
   D_801F0A24 (magic006), D_801F0AC0 (magic097), D_801F0B00 (magic003), D_801F0B74 (magic172), D_801F0B94 (magic113),
   D_801F0BB0 (magic060), D_801F0C10 (magic062), D_801F0C38 (magic121), D_801F0C40 (magic226), D_801F0CA8 (magic120),
   D_801F0D14 (magic082), D_801F0D54 (magic222), D_801F0EEC (magic083), D_801F121C (magic114), D_801F125C (magic126),
   D_801F1394 (magic064), D_801F1630 (magic015), D_801F1BC4 (magic131), D_801F1BEC (magic008), D_801F24A4 (magic151) */
#ifndef BMAGIC_EFFECT_MODE_COUNT
  #define BMAGIC_EFFECT_MODE_COUNT 1
#endif
extern PORT(const) Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT];

/* The red and blue weight of one ring shade; the green follows the effect timer alone. */
typedef struct BMagicTint {
    u8 r;
    u8 b;
} BMagicTint;

ASSERT_SIZE(BMagicTint, 0x2);
FAKE_ALIAS_DECL(u16 g_BattleEffectPaletteSource[AREA_PALETTE_COLORS]);
FAKE_ALIAS_DECL(u16 g_BattleEffectPalette[AREA_PALETTE_COLORS]);

/* The four scratch vectors the effect draws project their corners from; the flat name keeps the retail bytes, the scratchpad view does not. */

/* Pointers to character-indexed archive ids, one pair per g_Battle.dragon_form. */
extern u16* g_BattleDragonArchives[DRAGON_ARCHIVE_FORM_COUNT][DRAGON_ARCHIVE_FACING_COUNT];

/* Per-image effect entry points whose name is a different symbol in another overlay; battle/battle/03 keeps its own view. */
void Effect_MarkDamagedOnZeroTick(void);
void Effect_StartOnZeroTick(void);
void Effect_PlayOnIdleTick(void);

/* Defined in BMagic_AllocEffect.h, which a member includes after its first call. */
u32  BMagic_AllocEffect(void);
/* Defined in shared/Effect_DrawBolt.h, which a member includes after its first call. */
void Effect_DrawBolt(void);
/* Defined in Effect_SetActorMatrix.h, which a member includes after its first call. */
void Effect_SetActorMatrix(void);
/* Defined in Effect_SetActorMatrixQuarterRoll.h, which a member includes after its first call. */
void Effect_SetActorMatrixQuarterRoll(void);
/* Defined in Effect_DrawShadedDisc.h, which a member includes after its first call. */
void Effect_DrawShadedDisc(void);
/* Defined in Effect_DrawTexturedQuad.h, which a member includes after its first call. */
void Effect_DrawTexturedQuad(void);

/* Count the task timer up by `increment` and advance the step at `limit`. */
#define BMAGIC_STEP_TIMER(field, increment, limit)                           \
    timer                    = SELF(PartyMember)->field + (increment);       \
    SELF(PartyMember)->field = timer;                                        \
    if (timer == (limit)) {                                                  \
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1; \
    }

#define EFFECT_ADVANCE_AT_COUNT(increment, limit)      \
    do {                                               \
        SELF(PartyMember)->arg.count += (increment);   \
        if (SELF(PartyMember)->arg.count == (limit)) { \
            SELF(PartyMember)->header.step += 1;       \
        }                                              \
    } while (0)

/* Prototypes the images of this group share. */
void Effect_SetActorMatrixRolled(void);
void Effect_SetActorMatrixQuarterRoll(void);
void BMagic_DrawDarkRing(void);
u32  BMagic_AllocEffect(void);

void Effect_SparkleClear(void);

#define BMAGIC_CLEAR_ORBIT_HEADER(rec) \
    do {                               \
        (rec)->header.flags = 0;       \
        (rec)->header.mode  = 0;       \
        (rec)->header.step  = 0;       \
        (rec)->color_index  = 0;       \
        (rec)->sparkle_type = 0;       \
    } while (0)

#define BMAGIC_CLEAR_ORBIT(rec)  \
    do {                         \
        (rec)->header.flags = 0; \
        (rec)->header.mode  = 0; \
        (rec)->header.step  = 0; \
        (rec)->roll_step    = 0; \
        (rec)->orbit_index  = 0; \
    } while (0)

#endif
