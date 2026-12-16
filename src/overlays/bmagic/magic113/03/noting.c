/* magic113: one source file; the bytes show no boundary inside this image. */
#include "magic113_03.h"

#define BMAGIC_NOTING_RING_RADII_COUNT  2
#define BMAGIC_NOTING_RING_STEP_COUNT   3
#define BMAGIC_NOTING_STAR_CORNER_COUNT 8
#define BMAGIC_NOTING_STAR_STEP_COUNT   3
#define BMAGIC_NOTING_WALL_STEP_COUNT   3
#define BMAGIC_NOTING_ACTOR_STEP_COUNT  3

static void BMagic_NotingDrawShadow(void);
static void BMagic_NotingDrawRing(void);

typedef StepHandlers8 BMagicNotingStepHandlers;

static const BMagicNotingStepHandlers s_BMagicNotingStepHandlers;
static s32                            s_BMagicNotingRingRadii[BMAGIC_NOTING_RING_RADII_COUNT];
static Callback                       s_BMagicNotingRingStepHandlers[BMAGIC_NOTING_RING_STEP_COUNT];
static s8                             s_BMagicNotingStarCorners[BMAGIC_NOTING_STAR_CORNER_COUNT];
static Callback                       s_BMagicNotingStarStepHandlers[BMAGIC_NOTING_STAR_STEP_COUNT];
static Callback                       s_BMagicNotingWallStepHandlers[BMAGIC_NOTING_WALL_STEP_COUNT];
static Callback                       s_BMagicNotingActorStepHandlers[BMAGIC_NOTING_ACTOR_STEP_COUNT];

/* func_801EEC24 */
MATCH static void BMagic_NotingUpdate(void) {
    BMagicNotingStepHandlers handlers;

    BMAGIC_DISPATCH_STEP_HANDLERS(s_BMagicNotingStepHandlers, header.mode);
    BMAGIC_DRAW_IF_ALIVE(BMagic_NotingDrawShadow);
}

/* func_801EECE0 */
MATCH static void BMagic_NotingInit(void) {
    u8   i;
    u16* dest;
    u16* src;

    if ((g_Battle.target_selector < BATTLE_PARTY_CHARACTERS_COUNT &&
         g_Battle.active_battler < BATTLE_PARTY_CHARACTERS_COUNT) ||
        (g_Battle.target_selector >= BATTLE_PARTY_CHARACTERS_COUNT &&
         g_Battle.active_battler >= BATTLE_PARTY_CHARACTERS_COUNT)) {
        Battle_MarkDamaged(g_Battle.target_selector);
        g_Battle.flags |= BATTLE_STATE_EFFECT_PLAYING;
        Effect_Reset();
    } else {
        i = 0;
        WorldPos_Copy(&SELF(PartyMember)->pos, &g_Battle.selected_actor->pos);
        dest = g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW];
        src  = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW];
        for (; i < 16; i++) {
            dest[i] = src[i] | PSX_COLOR_STP_BIT;
        }
        g_GfxPalettePending            = 1;
        SELF(PartyMember)->param.timer = 0;
        SELF(PartyMember)->arg.count   = 0;
        SELF(PartyMember)->header.mode += 1;
    }
}

/* func_801EEE24 */
MATCH static void BMagic_NotingSpawnRings(void) {
    u8           timer;
    u32          slot;
    PartyMember* work;
    u8           facing;

    timer                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 16) {
        slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_NOTING) & BYTE_MASK;
        work = SELF(PartyMember);
        g_BattleEffects[slot].header.mode      = BMAGIC_NOTING_EFFECT_RING;
        g_BattleEffects[slot].param.timer      = 0;
        g_BattleEffects[slot].target.party     = work;
        facing                                 = g_BattleEffectBattler->facing;
        g_BattleEffects[slot].arg.count        = 0;
        g_BattleEffects[slot].timer            = 0;
        g_BattleEffects[slot].facing           = (facing + 2) & 3;
        g_BattleEffects[slot].pos.x            = SELF(PartyMember)->pos.x;
        g_BattleEffects[slot].pos.y            = SELF(PartyMember)->pos.y;
        COORD_INT(g_BattleEffects[slot].pos.z) = COORD_INT(SELF(PartyMember)->pos.z);
        slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_NOTING) & BYTE_MASK;
        work = SELF(PartyMember);
        g_BattleEffects[slot].header.mode      = BMAGIC_NOTING_EFFECT_RING;
        g_BattleEffects[slot].param.timer      = 1;
        g_BattleEffects[slot].target.party     = work;
        facing                                 = g_BattleEffectBattler->facing;
        g_BattleEffects[slot].arg.count        = 0;
        g_BattleEffects[slot].timer            = 0;
        g_BattleEffects[slot].facing           = (facing + 2) & 3;
        g_BattleEffects[slot].pos.x            = SELF(PartyMember)->pos.x;
        g_BattleEffects[slot].pos.y            = SELF(PartyMember)->pos.y;
        COORD_INT(g_BattleEffects[slot].pos.z) = COORD_INT(SELF(PartyMember)->pos.z);
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        SELF(PartyMember)->header.mode += 1;
    }
}

/* BMagic_NotingSpawnStar */
/* func_801EF000 */
MATCH static void BMagic_NotingSpawnStar(void) {
    u32          slot;
    PartyMember* work;
    u8           facing;

    if (SELF(PartyMember)->param.timer == BMAGIC_NOTING_STAGE_RINGS) {
        BMAGIC_NOTING_SPAWN_EFFECT(BMAGIC_NOTING_EFFECT_STAR);
    }
}

/* func_801EF0F0 */
MATCH static void BMagic_NotingSpawnWall(void) {
    u32          slot;
    PartyMember* work;
    u8           facing;

    if (SELF(PartyMember)->param.timer == BMAGIC_NOTING_STAGE_STAR) {
        BMAGIC_NOTING_SPAWN_EFFECT(BMAGIC_NOTING_EFFECT_WALL);
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x02));
        g_SndVoiceTargetVolume[20] = 0x7F;
        g_SndVoiceVolume[20]       = 0;
    }
}

/* func_801EF1F8 */
MATCH static void BMagic_NotingSpawnActors(void) {
    u8           i;
    u32          slot;
    PartyMember* work;
    u8           facing;

    SND_VoiceDecreaseTargetVolume(20, 16);
    SND_StartVolumeSweep(20);
    if (SELF(PartyMember)->param.timer == BMAGIC_NOTING_STAGE_WALL) {
        for (i = 0; i < 6; i++) {
            slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_NOTING) & BYTE_MASK;
            work = SELF(PartyMember);
            g_BattleEffects[slot].header.mode      = BMAGIC_NOTING_EFFECT_ACTOR;
            g_BattleEffects[slot].pick.vars        = i & 1;
            g_BattleEffects[slot].target.party     = work;
            facing                                 = g_BattleEffectBattler->facing;
            g_BattleEffects[slot].arg.count        = (i >> 1) * 8 + 1;
            g_BattleEffects[slot].timer            = 0;
            g_BattleEffects[slot].param.timer      = i >> 1;
            g_BattleEffects[slot].facing           = (facing + 2) & 3;
            g_BattleEffects[slot].pos.x            = SELF(PartyMember)->pos.x;
            g_BattleEffects[slot].pos.y            = SELF(PartyMember)->pos.y;
            COORD_INT(g_BattleEffects[slot].pos.z) = COORD_INT(SELF(PartyMember)->pos.z);
        }
        SELF(PartyMember)->param.timer = 0;
        SELF(PartyMember)->header.mode += 1;
    }
}

/* func_801EF35C */
MATCH static void BMagic_NotingRelease(void) {
    if (SELF(PartyMember)->param.timer == BMAGIC_NOTING_STAGE_ACTORS) {
        SELF(PartyMember)->param.timer = BMAGIC_NOTING_STAGE_RELEASE;
        SELF(PartyMember)->header.mode += 1;
    }
}

/* func_801EF3A0 */
MATCH static void BMagic_NotingWait(void) {
    PartyMember* work;

    work = SELF(PartyMember);
    if (work->param.timer == BMAGIC_NOTING_STAGE_RELEASED) {
        work->header.mode = (work->header.mode + 1);
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_WaitThenDamage.inc.c"

#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* func_801EF4F0 */
MATCH static void BMagic_NotingDrawShadow(void) {
    POLY_G3* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    s_BMagicNotingRadius      = 0x1C0;
    g_ScratchPadVectors[2].vx = FIXED_MUL(rsin(0), s_BMagicNotingRadius);
    g_ScratchPadVectors[2].vy = FIXED_MUL(rcos(0), s_BMagicNotingRadius);
    for (i = 1; i <= 32; i++) {
        prim                      = GFX_BeginPolyG3(1);
        g_ScratchPadVectors[0].vx = 0;
        g_ScratchPadVectors[0].vy = 0;
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx;
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy;
        setVector(&g_ScratchPadVectors[2], FIXED_MUL(rsin(i << 7), s_BMagicNotingRadius),
                  FIXED_MUL(rcos(i << 7), s_BMagicNotingRadius), 0);
        g_ScratchPadVectors[1].vz = 0;
        g_ScratchPadVectors[0].vz = 0;
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                      (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        g_ScratchPad.cells.words[1] = SELF(PartyMember)->arg.count * 12;
        setRGB0(prim, g_ScratchPad.cells.words[1], g_ScratchPad.cells.words[1], g_ScratchPad.cells.words[1]);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, 1, 1, 1);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G3));
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
}

/* func_801EF75C */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_NotingDrawStar(void);
static void BMagic_NotingDrawWall(void);

/* func_801EF7A0 */
MATCH static void BMagic_NotingRingUpdate(void) {
    SYS_DISPATCH_BYTE(s_BMagicNotingRingStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0) {
        Effect_SetActorMatrix();
        s_BMagicNotingRadius = s_BMagicNotingRingRadii[SELF(PartyMember)->param.timer];
        BMagic_NotingDrawRing();
        PopMatrix();
    }
}

/* func_801EF844 */
MATCH static void BMagic_NotingRingGrow(void) {
    u8 count;

    count                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = count;
    if ((count & BYTE_MASK) == 0x21) {
        g_BattleEffectBattler->param.timer = BMAGIC_NOTING_STAGE_RINGS;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF8A4 */
MATCH static void BMagic_NotingRingHold(void) {
    PartyMember* active;
    PartyMember* work;

    BMAGIC_NOTING_ADVANCE_AT_STAGE(BMAGIC_NOTING_STAGE_RELEASE);
}

/* func_801EF8E4 */
MATCH static void BMagic_NotingRingFade(void) {
    Effect_CountUpTimer();
}

/* func_801EF944 */
MATCH static void BMagic_NotingDrawRing(void) {
    LINE_F2* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    setVector(&g_ScratchPadVectors[0], FIXED_MUL(rsin(0), s_BMagicNotingRadius),
              FIXED_MUL(rcos(0), s_BMagicNotingRadius), 0);
    for (i = 1; i <= 32; i++) {
        if (i < SELF(PartyMember)->arg.count) {
            prim = GFX_CURSOR(LINE_F2);
            SetLineF2(prim);
            if (SELF(PartyMember)->header.step == 2) {
                PSX_SET_SEMI_TRANSPARENT(prim);
            }
            RotTransPers(&g_ScratchPadVectors[0], (s32*)&prim->x0, &depth, &flag);
            setVector(&g_ScratchPadVectors[0], FIXED_MUL(rsin(i << 7), s_BMagicNotingRadius),
                      FIXED_MUL(rcos(i << 7), s_BMagicNotingRadius), 0);
            RotTransPers(&g_ScratchPadVectors[0], (s32*)&prim->x1, &depth, &flag);
            setRGB0(prim, 240, 170, 200);
            if (SELF(PartyMember)->header.step == 2) {
                setRGB0(prim, 240 - SELF(PartyMember)->timer * 20, 170 - SELF(PartyMember)->timer * 14,
                        200 - SELF(PartyMember)->timer * 16);
            }
            GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(LINE_F2));
        }
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
}

/* func_801EFC28 */
MATCH static void BMagic_NotingStarUpdate(void) {
    SYS_DISPATCH_BYTE(s_BMagicNotingStarStepHandlers, SELF(PartyMember)->header.step);
    BMAGIC_DRAW_IF_ALIVE(BMagic_NotingDrawStar);
}

/* func_801EFCA0 */
MATCH static void BMagic_NotingStarGrow(void) {
    u8 count;

    count                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = count;
    if ((count & BYTE_MASK) == 0x28) {
        g_BattleEffectBattler->param.timer = BMAGIC_NOTING_STAGE_STAR;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EFD00 */
MATCH static void BMagic_NotingStarHold(void) {
    PartyMember* active;
    PartyMember* work;

    BMAGIC_NOTING_ADVANCE_AT_STAGE(BMAGIC_NOTING_STAGE_RELEASE);
}

/* func_801EFD40 */
MATCH static void BMagic_NotingStarFade(void) {
    Effect_CountUpTimer();
}

/* func_801EFDA0 */
MATCH static void BMagic_NotingDrawStar(void) {
    LINE_F2* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      length;
    s32      left;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    for (i = 0; i < 5; i++) {
        if (i * 8 < SELF(PartyMember)->arg.count) {
            left   = SELF(PartyMember)->arg.count - i * 8;
            length = 8;
            if (left < 8) {
                length = left;
            }
            prim = GFX_CURSOR(LINE_F2);
            SetLineF2(prim);
            if (SELF(PartyMember)->header.step == 2) {
                PSX_SET_SEMI_TRANSPARENT(prim);
            }
            g_ScratchPadVectors[0].vx = FIXED_MUL(rsin(s_BMagicNotingStarCorners[i] * 273), 288);
            g_ScratchPadVectors[0].vy = FIXED_MUL(rcos(s_BMagicNotingStarCorners[i] * 273), 288);
            g_ScratchPadVectors[0].vz = 0;
            RotTransPers(&g_ScratchPadVectors[0], (s32*)&prim->x0, &depth, &flag);
            g_ScratchPadVectors[1].vx = FIXED_MUL(rsin(s_BMagicNotingStarCorners[i + 1] * 273), 288);
            g_ScratchPadVectors[1].vy = FIXED_MUL(rcos(s_BMagicNotingStarCorners[i + 1] * 273), 288);
            setVector(
                &g_ScratchPadVectors[1],
                g_ScratchPadVectors[0].vx + ((g_ScratchPadVectors[1].vx - g_ScratchPadVectors[0].vx) / 8) * length,
                g_ScratchPadVectors[0].vy + ((g_ScratchPadVectors[1].vy - g_ScratchPadVectors[0].vy) / 8) * length, 0);
            RotTransPers(&g_ScratchPadVectors[1], (s32*)&prim->x1, &depth, &flag);
            setRGB0(prim, 240, 170, 200);
            if (SELF(PartyMember)->header.step == 2) {
                setRGB0(prim, 240 - SELF(PartyMember)->timer * 20, 170 - SELF(PartyMember)->timer * 14,
                        200 - SELF(PartyMember)->timer * 16);
            }
            GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(LINE_F2));
        }
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
}

/* func_801F0140 */
MATCH static void BMagic_NotingWallUpdate(void) {
    SYS_DISPATCH_BYTE(s_BMagicNotingWallStepHandlers, SELF(PartyMember)->header.step);
    BMAGIC_DRAW_IF_ALIVE(BMagic_NotingDrawWall);
}

/* func_801F01B8 */
MATCH static void BMagic_NotingWallRise(void) {
    u8 count;

    count                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = count;
    if ((count & BYTE_MASK) == 0x31) {
        g_BattleEffectBattler->param.timer = BMAGIC_NOTING_STAGE_WALL;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F0218 */
MATCH static void BMagic_NotingWallHold(void) {
    if (g_BattleEffectBattler->param.timer == BMAGIC_NOTING_STAGE_RELEASE) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x03));
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F026C */
MATCH static void BMagic_NotingWallFade(void) {
    PartyMember* work;
    u8           next;

    work        = SELF(PartyMember);
    next        = work->timer + 1;
    work->timer = next;
    if (next == 0x10) {
        g_BattleEffectBattler->param.timer--;
        Effect_Reset();
    }
}

/* func_801F02CC */
MATCH static void BMagic_NotingDrawWall(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      x;
    s32      y;
    s32      tpage;

    if (SELF(PartyMember)->arg.count < 16) {
        g_ScratchPad.cells.words[2] = SELF(PartyMember)->arg.count * 32;
    } else {
        g_ScratchPad.cells.words[2] = 0x200;
    }
    setVector(&g_ScratchPadVectors[1], FIXED_MUL(rcos(0), 304), FIXED_MUL(rsin(0), 304),
              SELF(PartyMember)->timer * 8 - g_ScratchPad.cells.words[2]);
    setVector(&g_ScratchPadVectors[3], FIXED_MUL(rcos(0), 304), FIXED_MUL(rsin(0), 304), 0);
    for (i = 1; i <= 32; i++) {
        if (i < SELF(PartyMember)->arg.count) {
            if (SELF(PartyMember)->arg.count - i < 16) {
                g_ScratchPad.cells.words[2] = (SELF(PartyMember)->arg.count - i) * 32;
            } else {
                g_ScratchPad.cells.words[2] = RANDOM_MASK(0x3F) + 0x200;
                if (i == 32) {
                    g_ScratchPad.cells.words[2] = 0x200;
                }
            }
            g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx;
            g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy;
            g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz;
            g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx;
            g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy;
            g_ScratchPadVectors[2].vz = 0;
            setVector(&g_ScratchPadVectors[1], FIXED_MUL(rcos(i << 7), 304), FIXED_MUL(rsin(i << 7), 304),
                      SELF(PartyMember)->timer * 8 - g_ScratchPad.cells.words[2]);
            g_ScratchPadVectors[3].vx = FIXED_MUL(rcos(i << 7), 304);
            g_ScratchPadVectors[3].vy = FIXED_MUL(rsin(i << 7), 304);
            g_ScratchPadVectors[3].vz = 0;
            x                         = (g_ScratchPadVectors[3].vx << 9) + SELF(PartyMember)->pos.x.fixed;
            y                         = (g_ScratchPadVectors[3].vy << 9) + SELF(PartyMember)->pos.y.fixed;
            tpage                     = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
            SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
            Area_CellAddPrim(x, y, 0, sizeof(DR_MODE));
            prim = GFX_CURSOR(POLY_G4);
            SetPolyG4(prim);
            PSX_SET_SEMI_TRANSPARENT(prim);
            g_ScratchPad.cells.words[1] = 32 - SELF(PartyMember)->timer * 2;
            setRGB0(prim, 1, 1, 1);
            setRGB1(prim, 1, 1, 1);
            setRGB2(prim, 192 - SELF(PartyMember)->timer * 12, g_ScratchPad.cells.words[1],
                    g_ScratchPad.cells.words[1]);
            setRGB3(prim, 192 - SELF(PartyMember)->timer * 12, g_ScratchPad.cells.words[1],
                    g_ScratchPad.cells.words[1]);
            RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                          &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                          &depth, &flag);
            Area_CellAddPrim(x, y, 0, sizeof(POLY_G4));
        }
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
}

/* func_801F0764 */
MATCH static void BMagic_NotingActorUpdate(void) {
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_OVER_BATTLERS, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256));
    g_Scripts = BMAGIC_SCRIPT_TABLE;
    SYS_DISPATCH_BYTE(s_BMagicNotingActorStepHandlers, SELF(PartyMember)->header.step);
    g_Scripts = AREA_SCRIPT_TABLE;
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_OVER_BATTLERS, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256));
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountDownTimerStep.inc.c"

/* func_801F08B4 */
MATCH static void BMagic_NotingActorPlace(void) {
    PartyMember* task;
    s8           tint;

    SELF(PartyMember)->pos.x.fixed      = SELF(PartyMember)->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed      = SELF(PartyMember)->pos.y.fixed;
    COORD_INT(SELF(PartyMember)->pos.z) = (s16)COORD_INT(SELF(PartyMember)->pos.z);
    if (SELF(PartyMember)->param.timer == 2) {
        SELF(PartyMember)->pos.z.fixed += 0x01800000;
    }
    if (SELF(PartyMember)->pick.vars != 0) {
        SELF(PartyMember)->pos.z.fixed += 0x02000000;
    }
    SELF(PartyMember)->sheet_page   = 0x1D;
    SELF(PartyMember)->sheet_row    = 0;
    SELF(PartyMember)->clut_select  = 0xA0;
    SELF(PartyMember)->palette_8bit = 0;
    SELF(PartyMember)->header.flags |= 0x20;
    tint                              = -0x40;
    SELF(PartyMember)->tint.rgb.r     = tint;
    SELF(PartyMember)->tint.rgb.g     = tint;
    SELF(PartyMember)->tint.rgb.b     = tint;
    SELF(PartyMember)->tint.rgb.flags = 1;
    SELF(PartyMember)->mirror         = SELF(PartyMember)->pick.vars;
    SELF(PartyMember)->draw_layer     = 4;
    SELF(PartyMember)->active_flags   = 4;
    task                              = SELF(PartyMember);
    task->rotation                    = 1;
    task->script_section.value        = 0;
    SELF(PartyMember)->arg.count      = 0;
    SELF(PartyMember)->header.step += 1;
    if (SELF(PartyMember)->param.timer == 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x00));
    }
    Script_Select(SELF(PartyMember)->param.timer);
}

/* func_801F0A80 */
MATCH static void BMagic_NotingActorPlay(void) {
    u8 count;

    if (Script_AnimStepOnce() & BYTE_MASK) {
        count                        = SELF(PartyMember)->arg.count + 1;
        SELF(PartyMember)->arg.count = count;
        if ((count & BYTE_MASK) >= 3U) {
            g_BattleEffectBattler->param.timer += 1;
            Effect_Reset();
            return;
        }
        SELF(PartyMember)->mirror = (SELF(PartyMember)->mirror + 0x1) & 1;
        Script_Select(SELF(PartyMember)->param.timer);
        Area_AddGridActor();
        if (SELF(PartyMember)->param.timer == 0) {
            if (SELF(PartyMember)->arg.count == 1) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x04));
                return;
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x00));
        }
    } else {
        Area_AddGridActor();
    }
}

/* D_801EEC04 */
static const BMagicNotingStepHandlers s_BMagicNotingStepHandlers = {
    {BMagic_NotingInit, BMagic_NotingSpawnRings, BMagic_NotingSpawnStar, BMagic_NotingSpawnWall,
     BMagic_NotingSpawnActors, BMagic_NotingRelease, BMagic_NotingWait, Effect_WaitThenDamage}
};

/* D_801F0B94 */
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_NotingRingUpdate, BMagic_NotingStarUpdate,
                                                                 BMagic_NotingWallUpdate, BMagic_NotingActorUpdate};

/* D_801F0BA4 */
static s32 s_BMagicNotingRingRadii[BMAGIC_NOTING_RING_RADII_COUNT] = {288, 304};

/* D_801F0BAC */
static Callback s_BMagicNotingRingStepHandlers[BMAGIC_NOTING_RING_STEP_COUNT] = {
    BMagic_NotingRingGrow, BMagic_NotingRingHold, BMagic_NotingRingFade};

/* D_801F0BB8 */
static s8 s_BMagicNotingStarCorners[BMAGIC_NOTING_STAR_CORNER_COUNT] = {12, 3, 9, 0, 6, 12, 0, 0};

/* D_801F0BC0 */
static Callback s_BMagicNotingStarStepHandlers[BMAGIC_NOTING_STAR_STEP_COUNT] = {
    BMagic_NotingStarGrow, BMagic_NotingStarHold, BMagic_NotingStarFade};

/* D_801F0BCC */
static Callback s_BMagicNotingWallStepHandlers[BMAGIC_NOTING_WALL_STEP_COUNT] = {
    BMagic_NotingWallRise, BMagic_NotingWallHold, BMagic_NotingWallFade};

/* D_801F0BD8 */
static Callback s_BMagicNotingActorStepHandlers[BMAGIC_NOTING_ACTOR_STEP_COUNT] = {
    Effect_CountDownTimerStep, BMagic_NotingActorPlace, BMagic_NotingActorPlay};
