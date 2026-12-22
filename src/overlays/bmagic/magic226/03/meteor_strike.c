#include "magic226_03.h"

#define BMAGIC_METEOR_STRIKE_SLOT_MODE_COUNT           2
#define BMAGIC_METEOR_STRIKE_FRAGMENT_RISE_SPEED_COUNT 4
#define BMAGIC_METEOR_STRIKE_FRAGMENT_STEP_COUNT       3
#define BMAGIC_METEOR_STRIKE_RING_STEP_COUNT           3

static PORT(const) Callback s_BMagicMeteorStrikeSlotModeHandlers[BMAGIC_METEOR_STRIKE_SLOT_MODE_COUNT];
static s32 s_BMagicMeteorStrikeFragmentRiseSpeeds[BMAGIC_METEOR_STRIKE_FRAGMENT_RISE_SPEED_COUNT];
static PORT(const) Callback s_BMagicMeteorStrikeFragmentStepHandlers[BMAGIC_METEOR_STRIKE_FRAGMENT_STEP_COUNT];
static PORT(const) Callback s_BMagicMeteorStrikeRingStepHandlers[BMAGIC_METEOR_STRIKE_RING_STEP_COUNT];

#include "overlays/bmagic/shared/Effect_RunSlots.inc.c"

static void Effect_SetActiveActorMatrix(void);

/* func_801EED18 */
MATCH void BMagic_MeteorStrikeInit(void) {
    u16* dest;
    u16* src;
    u32  slot;
    s32  i;

    BMAGIC_CLEAR_EFFECTS(i);
    Battle_CenterCamera();
    Battle_ProjectRange();
    if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
        if (g_Battle.active_battler >= BATTLE_PARTY_CHARACTERS_COUNT) {
            SELF(PartyMember)->facing = g_BattleActiveActor->facing;
        } else {
            SELF(PartyMember)->facing = g_BattleActiveActor->facing ^ 2;
        }
    } else if (g_Battle.active_battler < BATTLE_PARTY_CHARACTERS_COUNT) {
        SELF(PartyMember)->facing = g_BattleActiveActor->facing;
    } else {
        SELF(PartyMember)->facing = g_BattleActiveActor->facing ^ 2;
    }
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0x10;
    SELF(PartyMember)->header.mode += 1;
    slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_METEOR_STRIKE) & BYTE_MASK;
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    SELF(PartyMember)->param.timer += 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    BMAGIC_POINT_AT_PALETTE_ROW(dest, src, i);
    for (; i < AREA_PALETTE_COLORS; i++) {
        *dest++ = *src++ | PSX_COLOR_STP_BIT;
    }
    i    = 0;
    dest = g_AreaPaletteCopy[AREA_PALETTE_BMAGIC_ROW];
    src  = g_AreaPaletteArena[AREA_PALETTE_BMAGIC_ROW];
    for (; i < 16; i++) {
        *dest++ = *src++ | PSX_COLOR_STP_BIT;
    }
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][0] = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW][0];
    g_AreaPaletteCopy[AREA_PALETTE_BMAGIC_ROW][0]   = g_AreaPaletteArena[AREA_PALETTE_BMAGIC_ROW][0];
    g_GfxPalettePending                             = 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_RequestTargetOnTimerZero.inc.c"

#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EF004 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF048 */
MATCH void BMagic_MeteorStrikeUpdate(void) {
    g_Scripts = BMAGIC_SCRIPT_TABLE;
    SYS_DISPATCH_BYTE(g_BMagicMeteorStrikeStepHandlers, SELF(PartyMember)->header.step);
    if ((SELF(PartyMember)->header.flags & BMAGIC_EFFECT_IN_USE) != 0 && SELF(PartyMember)->header.step != 0) {
        Battle_ProjectRange();
        Area_AddGridActor();
        Effect_SetActiveActorMatrix();
        Effect_DrawShadedDisc();
        BMagic_DrawDarkRing();
        PopMatrix();
    }
    g_Scripts = AREA_SCRIPT_TABLE;
}

/* func_801EF10C */
MATCH void BMagic_MeteorStrikeStart(void) {
    SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed;
    SELF(PartyMember)->facing      = g_BattleEffectBattler->facing;
    SELF(PartyMember)->vars[0]     = 0x20000;
    SELF(PartyMember)->vars[1]     = 0;
    SELF(PartyMember)->vars[2]     = TO_COORD(2304);
    Effect_RotatePosition(SELF(PartyMember));
    SELF(PartyMember)->pos.x.fixed += SELF(PartyMember)->vars[0];
    SELF(PartyMember)->pos.y.fixed += SELF(PartyMember)->vars[1];
    SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed + SELF(PartyMember)->vars[2];
    SELF(PartyMember)->vars[0]     = -0x1000;
    SELF(PartyMember)->vars[1]     = 0;
    SELF(PartyMember)->vars[5]     = 0x300000;
    Effect_RotatePosition(SELF(PartyMember));
    SELF(PartyMember)->sheet_page           = 0x1D;
    SELF(PartyMember)->sheet_row            = 0;
    SELF(PartyMember)->clut_select          = 0x1A;
    SELF(PartyMember)->palette_8bit         = 1;
    SELF(PartyMember)->scale.x              = 0x10000;
    SELF(PartyMember)->scale.y              = 0x10000;
    SELF(PartyMember)->scale_flag           = 0;
    SELF(PartyMember)->tint.rgb.r           = 0;
    SELF(PartyMember)->tint.rgb.g           = 0;
    SELF(PartyMember)->tint.rgb.b           = 0;
    SELF(PartyMember)->tint.rgb.flags       = 0;
    SELF(PartyMember)->mirror               = 0;
    SELF(PartyMember)->draw_layer           = 4;
    SELF(PartyMember)->script_section.value = 0;
    SELF(PartyMember)->rotation             = 0;
    SELF(PartyMember)->active_flags         = 0;
    Script_Select(0);
    SELF(PartyMember)->pick.vars   = 0;
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 32;
    SELF(PartyMember)->timer       = 16;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF310 */
MATCH void BMagic_MeteorStrikeFall(void) {
    PartyMember* member;
    PartyMember* owner;
    PartyMember* battler;
    u8           count;
    u8           i;
    u32          index;
    u8           shade;
    u8           slot;

    member = SELF(PartyMember);
    member->pos.x.fixed += member->vars[0];
    member->pos.y.fixed += member->vars[1];
    member->vars[2] -= member->vars[5];
    member->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed + member->vars[2];
    member->param.timer += 6;
    if ((g_FrameCount & 3) == 0) {
        slot = BMagic_AllocEffect();
        if (slot != GAME_NONE) {
            owner                                  = SELF(PartyMember);
            BMAGIC_EFFECT_SLOTS[slot].header.mode  = BMAGIC_METEOR_STRIKE_SLOT_RING;
            BMAGIC_EFFECT_SLOTS[slot].arg.count    = 1;
            BMAGIC_EFFECT_SLOTS[slot].target.party = owner;
            SELF(PartyMember)->pick.vars += 1;
        }
    }
    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if ((count & BYTE_MASK) != 0) {
        return;
    }
    i = 0;
    do {
        slot = BMagic_AllocEffect();
        if (slot != GAME_NONE) {
            battler                                = g_BattleEffectBattler;
            BMAGIC_EFFECT_SLOTS[slot].header.mode  = BMAGIC_METEOR_STRIKE_SLOT_FRAGMENT;
            BMAGIC_EFFECT_SLOTS[slot].target.party = battler;
            index                                  = i;
            shade                                  = g_BMagicMeteorStrikeFragmentTints[index >> 3];
            BMAGIC_EFFECT_SLOTS[slot].param.timer  = index & 7;
            BMAGIC_EFFECT_SLOTS[slot].arg.count    = (index >> 3) * 3 + 1;
            BMAGIC_EFFECT_SLOTS[slot].tint.rgb.r   = shade;
            BMAGIC_EFFECT_SLOTS[slot].timer        = g_BMagicMeteorWaveTimers[index >> 3];
            g_BattleEffectBattler->param.timer += 1;
        }
        i++;
    } while (i < 0x20);
    g_AreaCameraAngle.vx += 0x14;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
    SELF(PartyMember)->arg.count = 8;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF540 */
MATCH void Effect_SwingCameraAngle(void) {
    BMAGIC_SWING_CAMERA(60);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StartTint.inc.c"

/* func_801EF698 */
MATCH void BMagic_MeteorStrikeEnd(void) {
    u8 timer_next;

    timer_next = SELF(PartyMember)->timer;
    if (timer_next != 0) {
        SELF(PartyMember)->timer = timer_next - 2;
    }
    SELF(PartyMember)->tint.rgb.r -= 8;
    SELF(PartyMember)->tint.rgb.g -= 8;
    SELF(PartyMember)->tint.rgb.b -= 8;
    if ((s8)SELF(PartyMember)->tint.rgb.r == -0x80) {
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

#include "overlays/bmagic/shared/Effect_SetActiveActorMatrix.inc.c"

/* func_801EF814 */
#include "overlays/bmagic/shared/BMagic_DrawDiscs.inc.c"

static void BMagic_MeteorStrikeDrawFragment(void);
static void BMagic_MeteorStrikeDrawRing(void);

/* func_801EFD84 */
MATCH void BMagic_MeteorStrikeSlotUpdate(void) {
    SYS_DISPATCH_TASK(s_BMagicMeteorStrikeSlotModeHandlers, mode, g_Self);
}

/* func_801EFDC8 */
MATCH static void BMagic_MeteorStrikeFragmentUpdate(void){
    BMAGIC_DISPATCH_PROJECT_AND_DRAW(s_BMagicMeteorStrikeFragmentStepHandlers, BMagic_MeteorStrikeDrawFragment)}

/* Starts the meteor's arc. */
/* func_801EFE48 */
MATCH static void BMagic_MeteorStrikeFragmentLaunch(void) {
    s16* angle_cell;
    s32  phase;

    if (--SELF(PartyMember)->arg.count == 0) {
        angle_cell                     = &g_ScratchPad.cells.halves[2];
        phase                          = (SELF(PartyMember)->param.timer - 2) & 0xF;
        *angle_cell                    = phase << 8;
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + rsin((s16)(phase << 8)) * 24;
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + rcos(*angle_cell) * 24;
        SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed;
        SELF(PartyMember)->vars[2]     = s_BMagicMeteorStrikeFragmentRiseSpeeds[SELF(PartyMember)->param.timer & 0x3];
        SELF(PartyMember)->vars[5]     = -(SELF(PartyMember)->vars[2] / 16);
        SELF(PartyMember)->tint.rgb.g  = 16;
        SELF(PartyMember)->arg.count   = 32;
        SELF(PartyMember)->header.step += 1;
    }
}

/* Moves the effect in a circle of radius 2 around its origin by the angle byte 0x0B, arcs it in z with its velocity, and relaunches the arc every 16 frames from the rise speed the ticker picks. */
/* func_801EFF88 */
MATCH static void BMagic_MeteorStrikeFragmentRise(void) {
    s16* angle_cell;
    s32  phase;
    u8   count;

    angle_cell  = &g_ScratchPad.cells.halves[2];
    phase       = (SELF(PartyMember)->param.timer - 2) & 0xF;
    /* kept: (s16) types the rsin angle; without it GCC loads the ticker into a0 and the body is 4 bytes short. */
    *angle_cell = phase << 8;
    SELF(PartyMember)->pos.x.fixed += rsin((s16)(phase << 8)) * 2;
    SELF(PartyMember)->pos.y.fixed += rcos(*angle_cell) * 2;
    SELF(PartyMember)->pos.z.fixed += SELF(PartyMember)->vars[2];
    SELF(PartyMember)->vars[2] += SELF(PartyMember)->vars[5];
    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (count == 0) {
        SELF(PartyMember)->vars[2]   = s_BMagicMeteorStrikeFragmentRiseSpeeds[SELF(PartyMember)->param.timer & 0x3];
        SELF(PartyMember)->vars[5]   = -(SELF(PartyMember)->vars[2] / 8);
        SELF(PartyMember)->arg.count = 16;
        SELF(PartyMember)->header.step += 1;
    }
}

/* Rocks the effect by the angle its ticker selects, drifts it along z by its velocity, and clears it when its counter runs out. */
/* func_801F00B0 */
MATCH static void BMagic_MeteorStrikeFragmentFall(void) {
    s16* angle_cell;
    s32  angle;
    s8   timer;

    angle_cell  = &g_ScratchPad.cells.halves[2];
    angle       = (SELF(PartyMember)->param.timer - 2) & 0xF;
    *angle_cell = angle << 8;
    SELF(PartyMember)->pos.x.fixed += rsin((s16)(angle << 8));
    SELF(PartyMember)->pos.y.fixed += rcos(*angle_cell);
    SELF(PartyMember)->pos.z.fixed += SELF(PartyMember)->vars[2];
    SELF(PartyMember)->vars[2] += SELF(PartyMember)->vars[5];
    timer = SELF(PartyMember)->tint.rgb.g;
    if (timer != 0) {
        SELF(PartyMember)->tint.rgb.g = timer - 1;
    }
    if (--SELF(PartyMember)->arg.count == 0) {
        g_BattleEffectBattler->param.timer -= 1;
        Actor_Clear();
    }
}

/* func_801F01B8 */
MATCH static void BMagic_MeteorStrikeDrawFragment(void) {
    POLY_FT4* prim;

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256), NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    g_ScratchPad.cells.halves[5] = (s8)SELF(PartyMember)->tint.rgb.g * 6;
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->timer;
    prim                         = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXY4(prim, SELF(PartyMember)->screen_x.value + FIXED_MUL(rcos(512), g_ScratchPad.cells.halves[0]),
           SELF(PartyMember)->screen_y.value + FIXED_MUL(rsin(512), g_ScratchPad.cells.halves[0]),
           SELF(PartyMember)->screen_x.value + FIXED_MUL(rcos(1536), g_ScratchPad.cells.halves[0]),
           SELF(PartyMember)->screen_y.value + FIXED_MUL(rsin(1536), g_ScratchPad.cells.halves[0]),
           SELF(PartyMember)->screen_x.value + FIXED_MUL(rcos(3584), g_ScratchPad.cells.halves[0]),
           SELF(PartyMember)->screen_y.value + FIXED_MUL(rsin(3584), g_ScratchPad.cells.halves[0]),
           SELF(PartyMember)->screen_x.value + FIXED_MUL(rcos(2560), g_ScratchPad.cells.halves[0]),
           SELF(PartyMember)->screen_y.value + FIXED_MUL(rsin(2560), g_ScratchPad.cells.halves[0]));
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 832, 256);
    prim->clut  = GetClut(0, 482);
    setUVWH(prim, 0, 128, 32, 32);
    setRGB0(prim, SELF(PartyMember)->tint.rgb.r + g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5],
            g_ScratchPad.cells.halves[5]);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_FT4));
}

/* func_801F04D4 */
MATCH static void BMagic_MeteorStrikeRingUpdate(void) {
    BMAGIC_DISPATCH_AND_DRAW(s_BMagicMeteorStrikeRingStepHandlers, BMagic_MeteorStrikeDrawRing);
}

/* func_801F055C */
MATCH static void BMagic_MeteorStrikeRingPlace(void) {
    PartyMember* src;
    PartyMember* dest;
    s32          z;

    if (--SELF(PartyMember)->arg.count == 0) {
        SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
        src                       = g_BattleEffectBattler;
        dest                      = SELF(PartyMember);
        dest->pos.x.fixed         = src->pos.x.fixed;
        dest->pos.y.fixed         = src->pos.y.fixed;
        z                         = src->pos.z.fixed;
        dest->vars[2]             = 0x60000;
        dest->arg.count           = 8;
        dest->pos.z.fixed         = z - (3 << 24);
        SELF(PartyMember)->timer  = 16;
        SELF(PartyMember)->header.step++;
    }
}

/* func_801F061C */
MATCH static void BMagic_MeteorStrikeRingRise(void) {
    PartyMember* src;
    PartyMember* member;
    u8           count;

    src                 = g_BattleEffectBattler;
    member              = SELF(PartyMember);
    member->pos.x.fixed = src->pos.x.fixed;
    member->pos.y.fixed = src->pos.y.fixed;
    member->pos.z.fixed -= member->vars[2];
    count             = member->arg.count + 1;
    member->arg.count = count;
    if (count == 24) {
        SELF(PartyMember)->header.step++;
    }
}

/* func_801F068C */
MATCH static void BMagic_MeteorStrikeRingFade(void) {
    PartyMember* battler;
    PartyMember* task;

    SELF(PartyMember)->arg.count += 1;
    SELF(PartyMember)->timer -= 2;
    battler           = g_BattleEffectBattler;
    task              = SELF(PartyMember);
    task->pos.x.fixed = battler->pos.x.fixed;
    task->pos.y.fixed = battler->pos.y.fixed;
    task->pos.z.fixed -= task->vars[2];
    if (task->timer == 0) {
        battler->pick.vars -= 1;
        Actor_Clear();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* func_801F07D4 */
MATCH static void BMagic_MeteorStrikeDrawRing(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      x;
    s32      y;
    s32      tpage;

    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->arg.count * 24;
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->arg.count << 5;
    g_ScratchPad.cells.halves[5] = SELF(PartyMember)->timer * 12;
    g_ScratchPad.cells.halves[6] = SELF(PartyMember)->timer * 6;
    g_ScratchPad.cells.halves[7] = SELF(PartyMember)->timer * 6;
    g_ScratchPadVectors[0].vx    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[1]);
    g_ScratchPadVectors[0].vy    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[1]);
    g_ScratchPadVectors[1].vz    = -64;
    g_ScratchPadVectors[0].vz    = -64;
    g_ScratchPadVectors[2].vx    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[2].vy    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[3].vz    = 0;
    g_ScratchPadVectors[2].vz    = 0;
    for (i = 1; i <= 32; i++) {
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[0].vx;
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[0].vy;
        g_ScratchPadVectors[0].vx = FIXED_MUL(rsin(i << 7), g_ScratchPad.cells.halves[1]);
        g_ScratchPadVectors[0].vy = FIXED_MUL(rcos(i << 7), g_ScratchPad.cells.halves[1]);
        g_ScratchPadVectors[3].vx = g_ScratchPadVectors[2].vx;
        g_ScratchPadVectors[3].vy = g_ScratchPadVectors[2].vy;
        g_ScratchPadVectors[2].vx = FIXED_MUL(rsin(i << 7), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[2].vy = FIXED_MUL(rcos(i << 7), g_ScratchPad.cells.halves[0]);
        x                         = (g_ScratchPadVectors[2].vx << 9) + SELF(PartyMember)->pos.x.fixed;
        y                         = (g_ScratchPadVectors[2].vy << 9) + SELF(PartyMember)->pos.y.fixed;
        tpage                     = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
        Area_CellAddPrim(x, y, 0, sizeof(DR_MODE));
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        setRGB0(prim, 1, 1, 1);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[7]);
        setRGB3(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[7]);
        /* Retail advances the cursor 40 bytes, a POLY_FT4, past this 36-byte POLY_G4. */
        Area_CellAddPrim(x, y, 0, sizeof(POLY_FT4));
    }
}

/* func_801F0B8C */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* func_801F0BF0 */
#include "overlays/bmagic/shared/Actor_Clear.inc.c"

/* D_801F0C40 */
PORT(const) Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_MeteorStrikeUpdate};

/* D_801F0C44 */
PORT(const)
Callback g_BMagicMeteorStrikeStepHandlers[BMAGIC_METEOR_STRIKE_STEP_COUNT] = {
    BMagic_MeteorStrikeStart, BMagic_MeteorStrikeFall, Effect_SwingCameraAngle, Effect_StartTint,
    BMagic_MeteorStrikeEnd};

/* D_801F0C58 */
u8 g_BMagicMeteorStrikeFragmentTints[BMAGIC_METEOR_STRIKE_FRAGMENT_TINT_COUNT] = {0x60, 0x40, 0x20, 0x10};

/* D_801F0C5C */
u8 g_BMagicMeteorWaveTimers[BMAGIC_METEOR_WAVE_TIMER_COUNT] = {0x20, 0x24, 0x28, 0x2C};

/* D_801F0C60 */
static PORT(const) Callback s_BMagicMeteorStrikeSlotModeHandlers[BMAGIC_METEOR_STRIKE_SLOT_MODE_COUNT] = {
    BMagic_MeteorStrikeFragmentUpdate, BMagic_MeteorStrikeRingUpdate};

/* D_801F0C68 */
static s32 s_BMagicMeteorStrikeFragmentRiseSpeeds[BMAGIC_METEOR_STRIKE_FRAGMENT_RISE_SPEED_COUNT] = {3145728, 4194304,
                                                                                                     2097152, 5242880};

/* D_801F0C78 */
static PORT(const) Callback s_BMagicMeteorStrikeFragmentStepHandlers[BMAGIC_METEOR_STRIKE_FRAGMENT_STEP_COUNT] = {
    BMagic_MeteorStrikeFragmentLaunch, BMagic_MeteorStrikeFragmentRise, BMagic_MeteorStrikeFragmentFall};

/* D_801F0C84 */
static PORT(const) Callback s_BMagicMeteorStrikeRingStepHandlers[BMAGIC_METEOR_STRIKE_RING_STEP_COUNT] = {
    BMagic_MeteorStrikeRingPlace, BMagic_MeteorStrikeRingRise, BMagic_MeteorStrikeRingFade};

/* D_801F0C90 */
BattleEffect g_BMagicMeteorEffects[BATTLE_EFFECT_COUNT] = {0};
