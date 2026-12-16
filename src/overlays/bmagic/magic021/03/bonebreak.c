/* magic021: one source file; the bytes show no boundary inside this image. */
#include "magic021_03.h"

static void BMagic_DispatchSlotMode(void);
static void Effect_DrawScreenFade(void);

/* func_801EEC28 */
MATCH static void BMagic_BonebreakTask(void) {
    BMagicBonebreakStepHandlers handlers = g_BMagicBonebreakStepHandlers;
    PartyMember*                saved_task;
    PartyMember*                saved_battler;
    u8                          i;

    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.mode);

    BMAGIC_RUN_EFFECT_SLOTS(g_BMagicBonebreakEffects, BMagic_DispatchSlotMode);
}

/* func_801EED30 */
MATCH void BMagic_BonebreakStart(void) {
    BattleEffect* slot;
    PartyMember*  work;
    u32           index;
    u8            active;
    u32           i;

    BMAGIC_CLEAR_EFFECTS(i);
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->header.mode += 1;
    Battle_SelectActiveBattlerScript(0xC, 2);
    index  = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 9) & BYTE_MASK;
    active = g_Battle.active_battler;
    if (BATTLER_IS_PLAYER(active)) {
        Battler* image;

        image           = (Battler*)&g_Game.members[active];
        slot            = &g_BattleEffects[index];
        *(Battler*)slot = *image;
    } else {
        Battler* image;
        u32      enemy;

        slot            = &g_BattleEffects[index];
        enemy           = active - BATTLE_PARTY_CHARACTERS_COUNT;
        image           = (Battler*)&g_BattleEnemyBattlers[enemy];
        *(Battler*)slot = *image;
    }
    work                                = SELF(PartyMember);
    g_BattleEffects[index].slot_mode    = 1;
    g_BattleEffects[index].header.mode  = 0;
    g_BattleEffects[index].header.step  = 0;
    g_BattleEffects[index].effect_type  = 9;
    g_BattleEffects[index].target.party = work;
    SELF(PartyMember)->param.timer += 1;
    g_BattleEffectBattler->header.flags |= PARTY_MEMBER_FLAG_HANDLER_BUSY;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_ReleaseActiveBattlerOnTickerZero.inc.c"

#include "shared/Effect_StartPlaying.inc.c"

/* func_801EEFDC */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF020 */
MATCH void BMagic_BonebreakUpdateStep(void){
    BMAGIC_DISPATCH_STEPS_GRID_IF_ALIVE(BMagicBonebreakSequenceStepHandlers, g_BMagicBonebreakHitStepHandlers)}
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetDuration.inc.c"

/* func_801EF104 */
MATCH void BMagic_BonebreakSpawn(void) {
    PartyMember* work;
    u32          slot;
    u8           i;
    u8           timer;

    Script_AnimStepOnce();
    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer != 0) {
        return;
    }
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->param.timer = 0;
    for (i = 0; i < 12; i++) {
        slot                                   = BMagic_AllocEffect() & BYTE_MASK;
        work                                   = SELF(PartyMember);
        BMAGIC_EFFECT_SLOTS[slot].arg.count    = (i >> 1) * 3 + 1;
        BMAGIC_EFFECT_SLOTS[slot].target.party = work;
        SELF(PartyMember)->param.timer += 1;
    }
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF208 */
MATCH void BMagic_BonebreakWaitScript(void) {
    if (Script_AnimStepOnce() != 0u) {
        Battle_MarkDamaged(g_Battle.target_selector);
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    }
}

/* func_801EF260 */
MATCH void BMagic_BonebreakFade(void) {
    if ((u8)SELF(PartyMember)->arg.count < 0xCU) {
        Effect_DrawScreenFade();
        SELF(PartyMember)->arg.count += 4;
        return;
    }
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF2CC */
MATCH void BMagic_BonebreakWaitTick(void) {
    if (SELF(PartyMember)->param.timer == 0) {
        g_BattleEffectBattler->param.timer -= 1;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF328 */
MATCH void Effect_End(void) {
    Effect_Reset();
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_DrawScreenFade.inc.c"

/* func_801EF534 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectModeAt1.inc.c"

static void BMagic_BonebreakMoteDrawFan(void);
static void BMagic_BonebreakMoteDrawRing(void);

/* func_801EF578 */
MATCH void BMagic_BonebreakMoteUpdate(void) {
    SYS_DISPATCH_BYTE(g_BMagicBonebreakMoteHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        Battle_ProjectRange();
        BMagic_BonebreakMoteDrawFan();
        BMagic_BonebreakMoteDrawRing();
    }
}

/* func_801EF600 */
MATCH void BMagic_BonebreakMoteLaunch(void) {
    PartyMember* actor;
    PartyMember* work;
    s16*         radius_cell;
    u32          offset;
    u16          phase;
    u8           count;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        offset                 = RANDOM_MASK(0x7);
        actor                  = g_BattleSelectedActor;
        work                   = SELF(PartyMember);
        work->pos.x.fixed      = actor->pos.x.fixed;
        work->pos.y.fixed      = actor->pos.y.fixed;
        COORD_INT(work->pos.z) = (s16)((u16)COORD_INT(actor->pos.z) + (offset << 5));
        radius_cell            = &g_ScratchPadHalves;
        *radius_cell           = 0xC0 - (offset << 4);
        phase                  = RANDOM_MASK(0x7);
        D_1F800004             = phase << 9;
        SELF(PartyMember)->pos.x.fixed += (rsin(phase << 9) * *radius_cell) >> 3;
        SELF(PartyMember)->pos.y.fixed += (rcos(g_ScratchPad.cells.halves[2]) * *radius_cell) >> 3;
        SELF(PartyMember)->arg.count = 0;
        SELF(PartyMember)->timer     = 16;
        SELF(PartyMember)->header.step += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountUpByTwoAndStep.inc.c"

/* func_801EF7A0 */
MATCH void BMagic_BonebreakEffectEnd(void) {
    PartyMember* work;

    work        = SELF(PartyMember);
    work->timer = work->timer - 2;
    if (work->timer == 0) {
        work              = (PartyMember*)g_BattleEffectBattler;
        work->param.timer = work->param.timer - 1;
        Actor_Clear();
    }
}

/* func_801EF7FC */
MATCH static void BMagic_BonebreakMoteDrawFan(void) {
    POLY_G3* prim;
    s32      tpage;
    s32      i;
    u8       red;
    u8       green;
    u8       blue;
    u8       green_edge;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    g_ScratchPad.cells.halves[2] = 0;
    red                          = SELF(PartyMember)->timer * 12;
    green                        = SELF(PartyMember)->timer * 11;
    green_edge                   = SELF(PartyMember)->timer * 8;
    blue                         = SELF(PartyMember)->timer * 4;
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->arg.count * 2;
    g_ScratchPad.cells.halves[4] = SELF(PartyMember)->screen_x.value;
    g_ScratchPad.cells.halves[5] = SELF(PartyMember)->screen_y.value;
    i                            = 0;
    do {
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY2(
            prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5],
            g_ScratchPad.cells.halves[4] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]),
            g_ScratchPad.cells.halves[5] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]));
        g_ScratchPad.cells.halves[2] = (i + 1) << 8;
        prim->x2 =
            g_ScratchPad.cells.halves[4] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        prim->y2 =
            g_ScratchPad.cells.halves[5] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        setRGB0(prim, red, green, blue);
        setRGB1(prim, red, green_edge, blue);
        setRGB2(prim, red, green_edge, blue);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G3));
        i++;
    } while (i < 16);
}

/* Draw the magic021 ring as sixteen shaded quads between two radii around the effect, tinted on the inner edge by the timer and dark on the outer one. */
/* func_801EFA48 */
MATCH static void BMagic_BonebreakMoteDrawRing(void) {
    POLY_G4* prim;
    s32      tpage;
    s32      i;
    u8       red;
    u8       green;
    u8       blue;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    i = 0;
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    g_ScratchPad.cells.halves[2] = 0;
    red                          = SELF(PartyMember)->timer * 12;
    green                        = SELF(PartyMember)->timer * 6;
    blue                         = SELF(PartyMember)->timer * 4;
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->arg.count * 2;
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->arg.count * 3;
    g_ScratchPad.cells.halves[4] = SELF(PartyMember)->screen_x.value;
    g_ScratchPad.cells.halves[5] = SELF(PartyMember)->screen_y.value;
    do {
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY0(
            prim,
            g_ScratchPad.cells.halves[4] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]),
            g_ScratchPad.cells.halves[5] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]));
        prim->x2 =
            g_ScratchPad.cells.halves[4] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]);
        prim->y2 =
            g_ScratchPad.cells.halves[5] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]);
        g_ScratchPad.cells.halves[2] = (i + 1) << 8;
        prim->x1 =
            g_ScratchPad.cells.halves[4] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        prim->y1 =
            g_ScratchPad.cells.halves[5] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        prim->x3 =
            g_ScratchPad.cells.halves[4] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]);
        prim->y3 =
            g_ScratchPad.cells.halves[5] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[1]);
        setRGB0(prim, red, green, blue);
        setRGB1(prim, red, green, blue);
        setRGB2(prim, 1, 1, 1);
        setRGB3(prim, 1, 1, 1);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G4));
        i++;
    } while (i < 16);
}

/* func_801EFD4C */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* func_801EFDB0 */
#include "overlays/bmagic/shared/Actor_Clear.inc.c"
