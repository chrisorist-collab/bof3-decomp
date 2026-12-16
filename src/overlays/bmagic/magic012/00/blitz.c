/* magic012: one source file; the bytes show no boundary inside this image. */
#include "magic012_00.h"

/* func_801EEC5C */
static void BMagic_BlitzStart(void);
/* func_801EEEAC */
static void BMagic_BlitzRecoil(void);
static void BMagic_BlitzBoltDraw(u8 unused, s32 semi);

/* func_801EEC04 */
MATCH static void BMagic_BlitzTask(void) {
    BMagic_DispatchTaskPair(BMagic_BlitzStart, BMagic_BlitzRecoil);
}

/* Copies the battler's facing and position. */
/* func_801EEC5C */
MATCH static void BMagic_BlitzStart(void) {
    PartyMember* battler;
    PartyMember* work;
    u16          i;
    u8           side;
    u8           slot;
    u8           delay;

    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    battler                   = g_BattleEffectBattler;
    work                      = SELF(PartyMember);
    work->pos.x               = battler->pos.x;
    work->pos.y               = battler->pos.y;
    work->pos.z               = battler->pos.z;
    work->param.timer         = 0;
    delay                     = 1;
    if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
        for (i = 0; i < 8; i++) {
            side = i + BATTLE_PARTY_CHARACTERS_COUNT;
            if (!(Battle_SlotIsBlocked(side) & BYTE_MASK)) {
                slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 55);
                g_BattleEffects[slot].target.party = SELF(PartyMember);
                g_BattleEffects[slot].sub.battler  = side;
                g_BattleEffects[slot].pick.battler = i;
                g_BattleEffects[slot].arg.count    = delay;
                SELF(PartyMember)->param.timer++;
                delay += 8;
            }
        }
    } else {
        for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
            if (!(Battle_SlotIsBlocked((u8)i) & BYTE_MASK)) {
                slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 55);
                g_BattleEffects[slot].target.party = SELF(PartyMember);
                g_BattleEffects[slot].sub.battler  = i;
                g_BattleEffects[slot].pick.battler = i;
                g_BattleEffects[slot].arg.count    = delay;
                SELF(PartyMember)->param.timer++;
                delay += 8;
            }
        }
    }
    for (i = 0; i < AREA_PALETTE_ROW / sizeof(u16); i++) {
        g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][i] =
            g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW][i] | PSX_COLOR_STP_BIT;
    }
    g_GfxPalettePending                             = 1;
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][0] = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW][0];
    SELF(PartyMember)->header.mode++;
}

/* func_801EEEAC */
MATCH static void BMagic_BlitzRecoil(void) {
    if (SELF(PartyMember)->param.timer == 0) {
        if (BATTLER_IS_PLAYER(g_Battle.active_battler)) {
            g_Game.members[g_Battle.active_battler].chr.hp >>= 1;
            if (g_Game.members[g_Battle.active_battler].chr.hp == 0) {
                g_Game.members[g_Battle.active_battler].chr.hp = 1;
            }
        } else {
            ENEMY_COMBATANT(g_Battle.active_battler).hp >>= 1;
            if (ENEMY_COMBATANT(g_Battle.active_battler).hp == 0) {
                ENEMY_COMBATANT(g_Battle.active_battler).hp = 1;
            }
        }
        g_Battle.flags |= BATTLE_STATE_EFFECT_PLAYING;
        Effect_Reset();
    }
}

/* func_801EEFF8 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF03C */
MATCH static void BMagic_BlitzBoltUpdate(void) {
    SYS_DISPATCH_TASK((g_BMagicEffectModeHandlers + 1), step, g_Self);
}

/* func_801EF080 */
MATCH static void BMagic_BlitzBoltStart(void) {
    u8 frames_left;

    frames_left                  = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = frames_left;
    if (!(frames_left & BYTE_MASK)) {
        SELF(PartyMember)->facing  = g_BattleEffectBattler->facing;
        SELF(PartyMember)->vars[0] = 0x20000;
        SELF(PartyMember)->vars[1] = 0;
        Effect_RotatePosition(SELF(PartyMember));
        SELF(PartyMember)->pos.x.fixed      = g_BattleEffectBattler->pos.x.fixed + SELF(PartyMember)->vars[0];
        SELF(PartyMember)->pos.y.fixed      = g_BattleEffectBattler->pos.y.fixed + SELF(PartyMember)->vars[1];
        COORD_INT(SELF(PartyMember)->pos.z) = COORD_INT(g_BattleEffectBattler->pos.z) + 0x100;
        SELF(PartyMember)->param.timer      = RANDOM_MASK(7);
        SELF(PartyMember)->arg.count        = 0x10;
        SELF(PartyMember)->timer            = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF188 */
MATCH static void BMagic_BlitzBoltSeek(void) {
    PartyMember* target;
    VECTOR       pos;

    if (g_FrameCount & 1) {
        SELF(PartyMember)->timer += 1;
    }
    if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
        target = (PartyMember*)&g_BattleEnemyBattlers[SELF(PartyMember)->pick.battler];
    } else {
        target = &g_Game.members[SELF(PartyMember)->pick.battler];
    }
    setVector(&pos, (target->pos.x.fixed >> 9) - AREA_CELL_ORIGIN, (target->pos.y.fixed >> 9) - AREA_CELL_ORIGIN,
              (COORD_INT(target->pos.z) + 0xC0) >> 1);
    if (Battle_SlotIsBlocked(SELF(PartyMember)->sub.battler) & BYTE_MASK) {
        SELF(PartyMember)->vars[0]     = (target->pos.x.fixed >> 9) - AREA_CELL_ORIGIN;
        SELF(PartyMember)->vars[1]     = (target->pos.y.fixed >> 9) - AREA_CELL_ORIGIN;
        SELF(PartyMember)->vars[2]     = (COORD_INT(target->pos.z) + 0xC0) >> 1;
        SELF(PartyMember)->header.step = 0xB;
    }
    Battle_StepRangeToward(pos, 0x40);
    if (Battle_IsInRange((BattleRange*)target, 0x8000)) {
        g_Battle.flags |= BATTLE_STATE_DAMAGE_APPLIED;
        Battle_MarkDamaged(SELF(PartyMember)->sub.battler);
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_AREA, 0x03));
        SELF(PartyMember)->vars[0] = ratan2(g_BattleEffectBattler->pos.x.fixed - SELF(PartyMember)->pos.x.fixed,
                                            g_BattleEffectBattler->pos.y.fixed - SELF(PartyMember)->pos.y.fixed);
        SELF(PartyMember)->vars[2] = 0x40;
        SELF(PartyMember)->vars[5] = -8;
        SELF(PartyMember)->header.step += 1;
    }
    Battle_ProjectRange();
    BMagic_BlitzBoltDraw(SELF(PartyMember)->param.timer, 0);
}

/* func_801EF3C4 */
MATCH static void BMagic_BlitzBoltBounce(void) {
    s32          angle;
    s32          dz;
    u8           count;
    PartyMember* task;

    SELF(PartyMember)->timer += 1;
    SELF(PartyMember)->pos.x.fixed += (rsin(SELF(PartyMember)->vars[0]) << 13) >> 12;
    angle = (rcos(SELF(PartyMember)->vars[0]) << 13) >> 12;
    task  = SELF(PartyMember);
    task->pos.y.fixed += angle;
    count           = task->arg.count - 1;
    task->arg.count = count;
    dz              = task->vars[2] + task->vars[5];
    task->vars[2]   = dz;
    COORD_INT(task->pos.z) += dz;
    if (count == 0) {
        SELF(PartyMember)->header.step++;
    }
    Battle_ProjectRange();
    BMagic_BlitzBoltDraw(SELF(PartyMember)->param.timer, 1);
}

/* func_801EF4B8 */
MATCH static void BMagic_BlitzBoltNext(void) {
    s32 mode;
    u8  ready;

    ready = 0;
    if (Battle_SlotIsBlocked(SELF(PartyMember)->sub.battler) & BYTE_MASK) {
        SELF(PartyMember)->header.step = 0xA;
        return;
    }

    if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
        mode = g_BattleEnemyBattlers[SELF(PartyMember)->pick.battler].header.mode;
    } else {
        mode = g_Game.members[SELF(PartyMember)->pick.battler].header.mode;
    }

    if (mode != 6) {
        ready = 1;
    }

    if (ready) {
        SELF(PartyMember)->facing  = g_BattleEffectBattler->facing;
        SELF(PartyMember)->vars[0] = 0x10000;
        SELF(PartyMember)->vars[1] = 0;
        Effect_RotatePosition(SELF(PartyMember));
        SELF(PartyMember)->pos.x.fixed      = g_BattleEffectBattler->pos.x.fixed + SELF(PartyMember)->vars[0];
        SELF(PartyMember)->pos.y.fixed      = g_BattleEffectBattler->pos.y.fixed + SELF(PartyMember)->vars[1];
        COORD_INT(SELF(PartyMember)->pos.z) = COORD_INT(g_BattleEffectBattler->pos.z) + 0x100;
        SELF(PartyMember)->param.timer      = RANDOM_MASK(7);
        SELF(PartyMember)->arg.count        = 0x10;
        SELF(PartyMember)->timer            = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_TickDownAndClear.inc.c"

/* func_801EF6A4 */
MATCH static void BMagic_BlitzBoltDrift(void) {
    VECTOR pos;
    u8     count;

    if (g_FrameCount & 0x1) {
        SELF(PartyMember)->timer += 1;
    }
    setVector(&pos, SELF(PartyMember)->vars[0], SELF(PartyMember)->vars[1], SELF(PartyMember)->vars[2]);
    Battle_StepRangeToward(pos, 0x30);
    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        SELF(PartyMember)->header.step -= 1;
    }
    Battle_ProjectRange();
    BMagic_BlitzBoltDraw(SELF(PartyMember)->param.timer, 0);
}

/* func_801EF79C */
MATCH static void BMagic_BlitzBoltDraw(u8 unused, s32 semi) {
    POLY_FT4* prim;
    s32       tpage;
    u8        trans;

    trans = semi;
    tpage = getTPage(TPAGE_DEPTH_4BIT, semi, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    g_ScratchPad.cells.words[0] = 36;
    g_ScratchPad.cells.words[1] = SELF(PartyMember)->arg.count << 3;
    prim                        = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    SetSemiTrans(prim, trans);
    g_ScratchPad.cells.words[2] = ((SELF(PartyMember)->timer + 13) & 0xF) << 8;
    setXY0(
        prim,
        SELF(PartyMember)->screen_x.value + FIXED_MUL(rcos(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[0]),
        SELF(PartyMember)->screen_y.value + FIXED_MUL(rsin(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[0]));
    g_ScratchPad.cells.words[2] = ((SELF(PartyMember)->timer + 11) & 0xF) << 8;
    prim->x1 =
        SELF(PartyMember)->screen_x.value + FIXED_MUL(rcos(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[0]);
    prim->y1 =
        SELF(PartyMember)->screen_y.value + FIXED_MUL(rsin(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[0]);
    g_ScratchPad.cells.words[2] = ((SELF(PartyMember)->timer + 3) & 0xF) << 8;
    prim->x2 =
        SELF(PartyMember)->screen_x.value + FIXED_MUL(rcos(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[0]);
    prim->y2 =
        SELF(PartyMember)->screen_y.value + FIXED_MUL(rsin(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[0]);
    g_ScratchPad.cells.words[2] = ((SELF(PartyMember)->timer + 5) & 0xF) << 8;
    prim->x3 =
        SELF(PartyMember)->screen_x.value + FIXED_MUL(rcos(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[0]);
    prim->y3 =
        SELF(PartyMember)->screen_y.value + FIXED_MUL(rsin(g_ScratchPad.cells.words[2]), g_ScratchPad.cells.words[0]);
    prim->tpage = GetTPage(TPAGE_DEPTH_8BIT, trans, 832, 256);
    prim->clut  = GetClut(0, 506);
    setUV4(prim, SELF(PartyMember)->param.timer << 5, 0, (SELF(PartyMember)->param.timer << 5) + 31, 0,
           SELF(PartyMember)->param.timer << 5, 64, (SELF(PartyMember)->param.timer << 5) + 31, 64);
    setRGB0(prim, g_ScratchPad.cells.words[1], g_ScratchPad.cells.words[1], g_ScratchPad.cells.words[1]);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_FT4));
}

/* D_801EFBB0 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {
    BMagic_BlitzBoltUpdate, BMagic_BlitzBoltStart,  BMagic_BlitzBoltSeek,   BMagic_BlitzBoltBounce,
    BMagic_BlitzBoltNext,   BMagic_BlitzBoltSeek,   BMagic_BlitzBoltBounce, BMagic_BlitzBoltNext,
    BMagic_BlitzBoltSeek,   BMagic_BlitzBoltBounce, BMagic_BlitzBoltNext,   Effect_TickDownAndClear,
    BMagic_BlitzBoltDrift};
