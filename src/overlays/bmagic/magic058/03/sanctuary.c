/* magic058: one source file; the bytes show no boundary inside this image. */
#include "magic058_03.h"

static void BMagic_DispatchSlotMode(void);
/* func_801EF74C */
static void BMagic_SanctuaryDrawWave(void);
/* func_801EFDD4 */
static s32  BMagic_SanctuaryInRadius(void* battler);
/* func_801EFA78 */
static void BMagic_SanctuaryDrawRipple(void);

/* func_801EEC28 */
MATCH static void BMagic_SanctuaryTask(void) {
    BMagicSanctuaryStepHandlers handlers = g_BMagicSanctuaryStepHandlers;
    PartyMember*                saved_task;
    PartyMember*                saved_battler;
    u8                          i;

    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.mode);

    BMAGIC_RUN_EFFECT_SLOTS(BMAGIC_EFFECT_SLOTS, BMagic_DispatchSlotMode);
}

/* func_801EED30 */
MATCH void BMagic_SanctuaryStart(void) {
    PartyMember* work;
    PartyMember* actor;
    s32          z;
    u32          slot;
    u8           i;

    BMAGIC_CLEAR_EFFECTS(i);
    for (i = 0; i < 11; i++) {
        g_BMagicSanctuaryHitFlags[i] = 0;
    }
    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    work                      = SELF(PartyMember);
    actor                     = g_BattleEffectBattler;
    work->pos.x.fixed         = actor->pos.x.fixed;
    work->pos.y.fixed         = actor->pos.y.fixed;
    z                         = actor->pos.z.fixed;
    work->param.timer         = 0;
    work->pos.z.fixed         = z;
    SELF(PartyMember)->header.mode += 1;
    slot                                           = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 63);
    g_BattleEffects[slot & BYTE_MASK].target.party = SELF(PartyMember);
    g_BattleEffects[slot & BYTE_MASK].header.mode  = 0;
    SELF(PartyMember)->param.timer += 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

/* func_801EEE78 */
MATCH void BMagic_SanctuaryMessage(void) {
    if (SELF(PartyMember)->param.timer == 0) {
        Battle_AddMessage(1, 0x3C, UI_MessageGetText(0x14U));
        SELF(PartyMember)->header.mode += 1;
    }
}

/* func_801EEEDC */
MATCH void BMagic_SanctuaryEnd(void) {
    if (D_801EC2E4 == 0) {
        Battle_MarkDamaged(g_Battle.target_selector);
        g_Battle.flags |= BATTLE_STATE_EFFECT_PLAYING;
        Effect_Reset();
    }
}

/* func_801EEF30 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EEF74 */
MATCH void BMagic_SanctuaryWaveUpdate(void) {
    BMagicSanctuaryStepHandlers handlers;

    handlers = g_BMagicSanctuaryWaveStepHandlers;
    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.step);
    BMAGIC_DRAW_IF_ALIVE(BMagic_SanctuaryDrawWave);
}

/* func_801EF008 */
MATCH void BMagic_SanctuaryRingStart(void) {
    PartyMember* member;
    PartyMember* actor;
    s32          z;

    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    member                    = SELF(PartyMember);
    actor                     = g_BattleEffectBattler;
    member->pos.x.fixed       = actor->pos.x.fixed;
    member->pos.y.fixed       = actor->pos.y.fixed;
    z                         = actor->pos.z.fixed;
    member->timer             = 16;
    member->vars[0]           = 8;
    member->pos.z.fixed       = z;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF080 */
MATCH void BMagic_SanctuaryWaveExpand(void) {
    u8 i;
    u8 j;
    u8 slot;

    SELF(PartyMember)->vars[0] += 32;
    g_ScratchPadHalves = SELF(PartyMember)->vars[0];
    for (i = 0; i < 8; i++) {
        if (g_BMagicSanctuaryHitFlags[i + 3] == 0 && !(Battle_SlotIsBlocked((u8)(i + 3)) & BYTE_MASK) &&
            BMagic_SanctuaryInRadius(&g_BattleEnemyBattlers[i]) && g_Battle.active_battler != i + 3) {
            g_BMagicSanctuaryHitFlags[i + 3] = -1;
            for (j = 0; j < 2; j++) {
                slot                                   = BMagic_AllocEffect();
                BMAGIC_EFFECT_SLOTS[slot].target.party = g_BattleEffectBattler;
                BMAGIC_EFFECT_SLOTS[slot].header.mode  = 0;
                BMAGIC_EFFECT_SLOTS[slot].param.timer  = i + 3;
                BMAGIC_EFFECT_SLOTS[slot].arg.count    = j * 12 + 1;
                g_BattleEffectBattler->param.timer += 1;
            }
        }
    }
    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (g_BMagicSanctuaryHitFlags[i] == 0 && !(Battle_SlotIsBlocked((u8)i) & BYTE_MASK) &&
            BMagic_SanctuaryInRadius(&g_Game.members[i]) && g_Battle.active_battler != i) {
            g_BMagicSanctuaryHitFlags[i] = -1;
            for (j = 0; j < 2; j++) {
                slot                                   = BMagic_AllocEffect();
                BMAGIC_EFFECT_SLOTS[slot].target.party = g_BattleEffectBattler;
                BMAGIC_EFFECT_SLOTS[slot].header.mode  = 0;
                BMAGIC_EFFECT_SLOTS[slot].param.timer  = i;
                BMAGIC_EFFECT_SLOTS[slot].arg.count    = j * 12 + 1;
                g_BattleEffectBattler->param.timer += 1;
            }
        }
    }
    if (SELF(PartyMember)->vars[0] > 0x600) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_TickDownAndClear.inc.c"

/* func_801EF36C */
#include "overlays/bmagic/shared/BMagic_DispatchEffectModeAt1.inc.c"

/* func_801EF3B0 */
MATCH static void BMagic_SanctuaryRippleUpdate(void) {
    BMagicSanctuaryStepHandlers handlers;

    handlers = g_BMagicSanctuaryRippleStepHandlers;
    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.step);
    BMAGIC_DRAW_IF_RUNNING(BMagic_SanctuaryDrawRipple);
}

/* func_801EF454 */
MATCH void BMagic_SanctuaryMoteWait(void) {
    PartyMember* work;
    u8           count;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (count == 0) {
        work = SELF(PartyMember);
        /* kept: retail reloads the battler row at each access; a PartyMember* local changes the bytes. */
        if (BATTLER_IS_PLAYER(work->param.timer)) {
            work->pos.x.fixed = g_Game.members[work->param.timer].pos.x.fixed;
            work->pos.y.fixed = g_Game.members[work->param.timer].pos.y.fixed;
            work->pos.z.fixed = g_Game.members[work->param.timer].pos.z.fixed;
        } else {
            work->pos.x.fixed = ENEMY_COMBATANT(work->param.timer).pos.x.fixed;
            work->pos.y.fixed = ENEMY_COMBATANT(work->param.timer).pos.y.fixed;
            work->pos.z.fixed = ENEMY_COMBATANT(work->param.timer).pos.z.fixed;
        }
        SELF(PartyMember)->vars[0] = 16;
        SELF(PartyMember)->vars[3] = 16;
        SELF(PartyMember)->timer   = 16;
        SELF(PartyMember)->header.step += 1;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF5D4 */
MATCH void BMagic_SanctuaryMoteSlow(void) {
    PartyMember* member;

    member          = SELF(PartyMember);
    member->vars[0] = member->vars[0] + member->vars[3];
    if (--member->vars[3] == 0x10) {
        member->header.step++;
    }
}

/* func_801EF61C */
MATCH void BMagic_SanctuaryRippleFade(void) {
    PartyMember* member;
    u8           timer;
    member = SELF(PartyMember);
    member->vars[0] += member->vars[3];
    if (g_FrameCount & 1) {
        member->vars[3] -= 1;
        timer         = member->timer - 1;
        member->timer = timer;
        if (timer == 0) {
            g_BattleEffectBattler->param.timer -= 1;
            Actor_Clear();
        }
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* func_801EF74C */
MATCH static void BMagic_SanctuaryDrawWave(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;

    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->vars[0] + 0x80;
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->vars[0];
    g_ScratchPadVectors[1].vx    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[1].vy    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[3].vx    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[1]);
    g_ScratchPadVectors[3].vy    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[1]);
    tpage                        = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);

    for (i = 1; i <= 64; i++) {
        prim                      = GFX_BeginPolyG4(1);
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[0].vz = 0;
        setVector(&g_ScratchPadVectors[1], FIXED_MUL(rsin(i << 6), g_ScratchPad.cells.halves[0]),
                  FIXED_MUL(rcos(i << 6), g_ScratchPad.cells.halves[0]), 0);
        setVector(&g_ScratchPadVectors[2], g_ScratchPadVectors[3].vx, g_ScratchPadVectors[3].vy, 0);
        setVector(&g_ScratchPadVectors[3], FIXED_MUL(rsin(i << 6), g_ScratchPad.cells.halves[1]),
                  FIXED_MUL(rcos(i << 6), g_ScratchPad.cells.halves[1]), 0);
        setRGB0(prim, 0x60, 0x60, 0x60);
        setRGB1(prim, 0x60, 0x60, 0x60);
        setRGB2(prim, 1, 1, 1);
        setRGB3(prim, 1, 1, 1);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G4));
    }

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
}

/* func_801EFA78 */
MATCH static void BMagic_SanctuaryDrawRipple(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;

    g_ScratchPad.cells.halves[2] = SELF(PartyMember)->timer * 6;
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->vars[0] + 0x40;
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->vars[0];
    g_ScratchPadVectors[1].vx    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[1].vy    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[3].vx    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[1]);
    g_ScratchPadVectors[3].vy    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[1]);
    tpage                        = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);

    for (i = 1; i <= 16; i++) {
        prim                      = GFX_BeginPolyG4(1);
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[0].vz = 0;
        setVector(&g_ScratchPadVectors[1], FIXED_MUL(rsin(i << 8), g_ScratchPad.cells.halves[0]),
                  FIXED_MUL(rcos(i << 8), g_ScratchPad.cells.halves[0]), 0);
        setVector(&g_ScratchPadVectors[2], g_ScratchPadVectors[3].vx, g_ScratchPadVectors[3].vy, 0);
        setVector(&g_ScratchPadVectors[3], FIXED_MUL(rsin(i << 8), g_ScratchPad.cells.halves[1]),
                  FIXED_MUL(rcos(i << 8), g_ScratchPad.cells.halves[1]), 0);
        setRGB0(prim, g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2]);
        setRGB1(prim, g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[2]);
        setRGB2(prim, 1, 1, 1);
        setRGB3(prim, 1, 1, 1);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G4));
    }

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
}

/* func_801EFDD4 */
MATCH static s32 BMagic_SanctuaryInRadius(void* battler) {
    Actor* actor;
    s32    dx;
    s32    dz;
    s32    horizontal;
    s32    radius;
    s32    record_y;

    actor      = battler;
    dx         = (actor->pos.x.fixed >> 9) - (SELF(PartyMember)->pos.x.fixed >> 9);
    record_y   = SELF(PartyMember)->pos.y.fixed >> 9;
    dz         = (actor->pos.y.fixed >> 9) - record_y;
    horizontal = dx * dx + dz * dz;
    radius     = g_ScratchPadHalves;
    record_y   = radius * radius;
    return horizontal <= record_y;
}

/* func_801EFE38 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* func_801EFE9C */
#include "overlays/bmagic/shared/Actor_Clear.inc.c"

/* D_801EFEEC */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_SanctuaryWaveUpdate,
                                                                 BMagic_SanctuaryRippleUpdate};
