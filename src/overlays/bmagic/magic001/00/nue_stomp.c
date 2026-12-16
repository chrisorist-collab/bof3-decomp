/* magic001: one source file; the bytes show no boundary inside this image. */
#include "magic001_00.h"

#define BMAGIC_NUE_STOMP_JUMP_CHILD_STEP_COUNT 7

static void BMagic_NueStompChildBegin(void);
static void BMagic_NueStompChildBounce(void);
static void BMagic_NueStompChildCrouch(void);
static void BMagic_NueStompChildDim(void);
static void BMagic_NueStompChildDrop(void);
static void BMagic_NueStompChildFade(void);
static void BMagic_NueStompChildLand(void);
static void BMagic_NueStompChildLeap(void);
static void BMagic_NueStompChildRise(void);
static void BMagic_NueStompChildStomp(void);
/* func_801EF408 */
static void BMagic_NueStompFall(void);

typedef StepHandlers11 BMagicNueStompChildStepHandlers;

typedef StepHandlers3 BMagicNueStompJumpStepHandlers;

/* D_801EEC10 */
static const BMagicNueStompChildStepHandlers s_BMagicNueStompChildStepHandlers = {
    {BMagic_NueStompChildBegin, BMagic_NueStompChildLeap, BMagic_NueStompChildRise, BMagic_NueStompChildDrop,
     BMagic_NueStompChildCrouch, BMagic_NueStompChildBounce, BMagic_NueStompFall, BMagic_NueStompChildStomp,
     BMagic_NueStompChildLand, BMagic_NueStompChildDim, BMagic_NueStompChildFade}
};
static void BMagic_NueStompJumpEndWhenDone(void);
static void BMagic_NueStompJumpStart(void);

/* D_801EEC3C */
static const BMagicNueStompJumpStepHandlers s_BMagicNueStompJumpStepHandlers = {
    {BMagic_NueStompJumpStart, BMagic_NueStompJumpEndWhenDone, BMagic_NueStompJumpStartPlay}
};
static void BMagic_NueStompJumpChildBegin(void);
static void BMagic_NueStompJumpChildDim(void);
static void BMagic_NueStompJumpChildFade(void);
static void BMagic_NueStompJumpChildHover(void);
static void BMagic_NueStompJumpChildReturn(void);
static void BMagic_NueStompJumpChildRise(void);

/* D_801EEC48 */
static const Callback s_BMagicNueStompJumpChildStepHandlers[BMAGIC_NUE_STOMP_JUMP_CHILD_STEP_COUNT] = {
    BMagic_NueStompJumpChildBegin,  BMagic_NueStompJumpChildRise,  BMagic_NueStompJumpChildHover,
    BMagic_NueStompJumpChildReturn, Effect_PrimeTintOnScriptReady, BMagic_NueStompJumpChildDim,
    BMagic_NueStompJumpChildFade};

#include "overlays/bmagic/shared/module.h"

/* func_801EEC64 */
MATCH void BMagic_NueStompTask(void) {
    MagicModuleStepHandlers handlers;

    handlers = g_BMagicModule.steps;
    handlers.steps[SELF(PartyMember)->header.mode]();
}

/* func_801EECC4 */
MATCH void BMagic_NueStompStart(void) {
    BattleEffect* effect;
    PartyMember*  work;
    u32           index;
    u8            active;

    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    WorldPos_Copy(&SELF(PartyMember)->pos, &g_BattleEffectBattler->pos);
    SELF(PartyMember)->param.timer = 1;
    index                          = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 73);
    active                         = g_Battle.active_battler;
    if (BATTLER_IS_PLAYER(active)) {
        Battler* image;

        image             = (Battler*)&g_Game.members[active];
        effect            = &g_BattleEffects[index & BYTE_MASK];
        *(Battler*)effect = *image;
    } else {
        Battler* image;
        u32      enemy_index;

        effect            = &g_BattleEffects[index & BYTE_MASK];
        enemy_index       = active - BATTLE_PARTY_CHARACTERS_COUNT;
        image             = (Battler*)&g_BattleEnemyBattlers[enemy_index];
        *(Battler*)effect = *image;
    }
    work                                            = SELF(PartyMember);
    g_BattleEffects[index & BYTE_MASK].slot_mode    = 1;
    g_BattleEffects[index & BYTE_MASK].header.mode  = 0;
    g_BattleEffects[index & BYTE_MASK].header.step  = 0;
    g_BattleEffects[index & BYTE_MASK].effect_type  = 73;
    g_BattleEffects[index & BYTE_MASK].arg.count    = 0;
    g_BattleEffects[index & BYTE_MASK].target.party = work;
    SELF(PartyMember)->clut_select                  = Battle_CopyCellPalette(g_BattleEffectBattler);
    SELF(PartyMember)->palette_8bit                 = g_BattleEffectBattler->palette_8bit;
    SELF(PartyMember)->active_flags                 = g_BattleEffectBattler->active_flags;
    Battle_SetCellPaletteStp(SELF(PartyMember));
    g_BattleEffectBattler->header.flags |= PARTY_MEMBER_FLAG_HANDLER_BUSY;
    SELF(PartyMember)->header.mode += 1;
}

/* func_801EEF34 */
MATCH void BMagic_NueStompEndWhenChildDone(void) {
    BMagic_ClearWorkFlagsAndStep();
}

/* Shared code, placed here for link order. */
#include "shared/Effect_StartPlaying.inc.c"

/* func_801EEFD8 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF01C */
MATCH static void BMagic_NueStompChildRun(void){
    BMAGIC_DISPATCH_STEPS_GRID_IF_RUNNING(BMagicNueStompChildStepHandlers, s_BMagicNueStompChildStepHandlers)}

/* func_801EF0E8 */
MATCH static void BMagic_NueStompChildBegin(void) {
    Battle_RequestScriptForEnemy(g_Battle.active_battler, 10U);
    SELF(PartyMember)->clut_select = g_BattleEffectBattler->clut_select;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->timer       = 0;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF164 */
MATCH static void BMagic_NueStompChildLeap(void) {
    if (Script_AnimStepOnce() & BYTE_MASK) {
        Battle_PlayActiveBattlerSE(2, 0);
        Battle_RequestScriptForEnemy(g_Battle.active_battler, 11U);
        SELF(PartyMember)->vars[2] = 0x100;
        SELF(PartyMember)->vars[5] = -8;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF1CC */
MATCH static void BMagic_NueStompChildRise(void) {
    SELF(PartyMember)->vars[2] += SELF(PartyMember)->vars[5];
    COORD_INT(SELF(PartyMember)->pos.z) += SELF(PartyMember)->vars[2];
    if (SELF(PartyMember)->vars[2] == 0) {
        SELF(PartyMember)->pos.x.fixed = g_Battle.selected_actor->pos.x.fixed;
        SELF(PartyMember)->pos.y.fixed = g_Battle.selected_actor->pos.y.fixed;
        SELF(PartyMember)->pos.z.fixed -= g_BattleEffectBattler->pos.z.fixed - g_Battle.selected_actor->pos.z.fixed;
        SELF(PartyMember)->arg.count = 0x1F;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF280 */
MATCH static void BMagic_NueStompChildDrop(void) {
    PartyMember* member;
    u8           timer;

    member            = SELF(PartyMember);
    timer             = member->arg.count - 1;
    member->arg.count = timer;
    member->vars[2] += member->vars[5];
    COORD_INT(member->pos.z) += member->vars[2];
    if (timer == 0) {
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_AREA, 3));
        Battle_RequestScriptForEnemy(g_Battle.active_battler, 12);
        Battle_ApplyDamageFlags(g_Battle.target_selector, 0x10);
        SELF(PartyMember)->arg.count = 3;
        SELF(PartyMember)->header.step++;
    }
}

/* func_801EF324 */
MATCH static void BMagic_NueStompChildCrouch(void) {
    if (Script_AnimStepOnce() != 0u) {
        Battle_RequestScriptForEnemy(g_Battle.active_battler, 10);
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    }
}

/* func_801EF37C */
MATCH static void BMagic_NueStompChildBounce(void) {
    PartyMember* member;

    Script_AnimStepOnce();
    Script_AnimStepOnce();
    if (Script_AnimStepOnce() & BYTE_MASK) {
        Battle_PlayActiveBattlerSE(2, 0);
        Battle_RequestScriptForEnemy(g_Battle.active_battler, 11);
        member          = SELF(PartyMember);
        member->vars[2] = 0x140;
        member->timer   = 9;
        member->vars[5] = -0x40;
        SELF(PartyMember)->header.step++;
    }
}

/* func_801EF408 */
MATCH static void BMagic_NueStompFall(void) {
    PartyMember* member = SELF(PartyMember);
    u8           timer  = member->timer - 1;
    s32          value  = member->vars[2] + member->vars[5];
    member->timer       = timer;
    member->vars[2]     = value;
    COORD_INT(member->pos.z) += value;
    if (timer == 0) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF468 */
MATCH static void BMagic_NueStompChildStomp(void) {
    u8 timer;

    Script_AnimStepOnce();
    Script_AnimStepOnce();
    if (Script_AnimStepOnce() & BYTE_MASK) {
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_AREA, 3));
        Battle_RequestScriptForEnemy(g_Battle.active_battler, 12);
        timer                        = SELF(PartyMember)->arg.count - 1;
        SELF(PartyMember)->arg.count = timer;
        if (timer != 0) {
            SELF(PartyMember)->header.step -= 3;
        } else {
            SELF(PartyMember)->header.step++;
        }
    }
}

/* func_801EF518 */
MATCH static void BMagic_NueStompChildLand(void) {
    if (Script_AnimStepOnce() & BYTE_MASK) {
        Battle_MarkDamaged(g_Battle.target_selector);
        SELF(PartyMember)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
        SELF(PartyMember)->tint.rgb.flags = 1;
        SELF(PartyMember)->tint.rgb.r     = 0;
        SELF(PartyMember)->tint.rgb.g     = 0;
        SELF(PartyMember)->tint.rgb.b     = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF5CC */
MATCH static void BMagic_NueStompChildDim(void) {
    PartyMember* work;
    PartyMember* source;
    s8           count;

    count = SELF(PartyMember)->tint.rgb.r;
    if (count != -0x80) {
        SELF(PartyMember)->tint.rgb.r = count - 0x10;
        SELF(PartyMember)->tint.rgb.g -= 16;
        SELF(PartyMember)->tint.rgb.b -= 16;
    }
    if ((s8)SELF(PartyMember)->tint.rgb.r == -128) {
        work   = SELF(PartyMember);
        source = g_BattleEffectBattler;
        WorldPos_Copy(&work->pos, &source->pos);
        work->header.step += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_RampTintAndFinish.inc.c"

/* func_801F014C */
static void BMagic_NueStompMatrix(void);
static void BMagic_NueStompJumpChildDrawShadow(void);

/* func_801EF688 */
MATCH static void BMagic_NueStompChildFade(void) {
    EFFECT_RAMP_TINT_AND_END();
}

/* func_801EF72C */
MATCH static void BMagic_NueStompJumpTask(void) {
    BMagicNueStompJumpStepHandlers handlers;

    handlers = s_BMagicNueStompJumpStepHandlers;
    SYS_DISPATCH_TASK(handlers.steps, mode, g_Self);
}

/* Copy the active battler into a new effect as BMagic_NueStompStart does. */
/* func_801EF78C */
MATCH static void BMagic_NueStompJumpStart(void) {
    BattleEffect* slot;
    PartyMember*  work;
    u32           index;
    u8            active;

    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    WorldPos_Copy(&SELF(PartyMember)->pos, &g_BattleEffectBattler->pos);
    SELF(PartyMember)->param.timer = 1;
    Battle_SelectActiveBattlerScript(8, 0);
    index  = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 79);
    active = g_Battle.active_battler;
    if (BATTLER_IS_PLAYER(active)) {
        Battler* image;

        image           = (Battler*)&g_Game.members[active];
        slot            = &g_BattleEffects[index & BYTE_MASK];
        *(Battler*)slot = *image;
    } else {
        Battler* image;
        u32      enemy;

        slot            = &g_BattleEffects[index & BYTE_MASK];
        enemy           = active - BATTLE_PARTY_CHARACTERS_COUNT;
        image           = (Battler*)&g_BattleEnemyBattlers[enemy];
        *(Battler*)slot = *image;
    }
    work                                            = SELF(PartyMember);
    g_BattleEffects[index & BYTE_MASK].slot_mode    = 1;
    g_BattleEffects[index & BYTE_MASK].header.mode  = 0;
    g_BattleEffects[index & BYTE_MASK].header.step  = 0;
    g_BattleEffects[index & BYTE_MASK].effect_type  = 79;
    g_BattleEffects[index & BYTE_MASK].arg.count    = 0;
    g_BattleEffects[index & BYTE_MASK].target.party = work;
    SELF(PartyMember)->clut_select                  = Battle_CopyCellPalette(g_BattleEffectBattler);
    SELF(PartyMember)->palette_8bit                 = g_BattleEffectBattler->palette_8bit;
    SELF(PartyMember)->active_flags                 = g_BattleEffectBattler->active_flags;
    Battle_SetCellPaletteStp(SELF(PartyMember));
    Battle_ClearCellPaletteEntry(g_Self);
    g_BattleEffectBattler->header.flags |= PARTY_MEMBER_FLAG_HANDLER_BUSY;
    SELF(PartyMember)->header.mode += 1;
}

/* func_801EFA14 */
MATCH static void BMagic_NueStompJumpEndWhenDone(void) {
    BMagic_ClearWorkFlagsAndStep();
}

/* func_801EFA84 */
MATCH void BMagic_NueStompJumpStartPlay(void) {
    u16* flags;

    BATTLE_RAISE_EFFECT_PLAYING();
}

/* func_801EFAB8 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DispatchEffectModeAt1.inc.c"

/* func_801EFAFC */
MATCH static void BMagic_NueStompJumpChildRun(void) {
    Callback handlers[BMAGIC_BATTLER_MODE_COUNT];

    memcpy(handlers, s_BMagicNueStompJumpChildStepHandlers, sizeof(handlers));
    SYS_DISPATCH_BYTE(handlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        Area_AddGridActor();
        if (SELF(PartyMember)->header.step < 5) {
            BMagic_NueStompMatrix();
            BMagic_NueStompJumpChildDrawShadow();
            PopMatrix();
        }
    }
}

/* func_801EFBEC */
MATCH static void BMagic_NueStompJumpChildBegin(void) {
    SELF(PartyMember)->clut_select = g_BattleEffectBattler->clut_select;
    SELF(PartyMember)->vars[2]     = 0x100;
    SELF(PartyMember)->vars[5]     = -0x10;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->timer       = 16;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EFC54 */
MATCH static void BMagic_NueStompJumpChildRise(void) {
    SELF(PartyMember)->vars[2] += SELF(PartyMember)->vars[5];
    COORD_INT(SELF(PartyMember)->pos.z) += SELF(PartyMember)->vars[2];
    if (SELF(PartyMember)->timer != 0) {
        SELF(PartyMember)->timer -= 1;
    }
    if (SELF(PartyMember)->vars[2] == 0) {
        SELF(PartyMember)->pos.x.fixed = g_Battle.selected_actor->pos.x.fixed;
        SELF(PartyMember)->pos.y.fixed = g_Battle.selected_actor->pos.y.fixed;
        SELF(PartyMember)->pos.z.fixed -= g_BattleEffectBattler->pos.z.fixed - g_Battle.selected_actor->pos.z.fixed;
        SELF(PartyMember)->arg.count = 0x0F;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EFD28 */
MATCH static void BMagic_NueStompJumpChildHover(void) {
    s32 value;
    u8  timer;
    u8  next;

    timer                               = SELF(PartyMember)->timer;
    value                               = SELF(PartyMember)->vars[2] + SELF(PartyMember)->vars[5];
    SELF(PartyMember)->vars[2]          = value;
    COORD_INT(SELF(PartyMember)->pos.z) = COORD_INT(SELF(PartyMember)->pos.z) + value;
    if (timer < 8U) {
        SELF(PartyMember)->timer = timer + 1;
    }
    next                         = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = next;
    if (!(next & BYTE_MASK)) {
        Battle_PlayActiveBattlerSE(2, 0);
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_AREA, 3));
        SELF(PartyMember)->vars[2] = 0x40;
        SELF(PartyMember)->vars[5] = -8;
        SELF(PartyMember)->vars[0] = ratan2(g_BattleEffectBattler->pos.x.fixed - SELF(PartyMember)->pos.x.fixed,
                                            g_BattleEffectBattler->pos.y.fixed - SELF(PartyMember)->pos.y.fixed);
        Battle_MarkDamaged(g_Battle.target_selector);
        SELF(PartyMember)->arg.count = 0x10;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EFE38 */
MATCH static void BMagic_NueStompJumpChildReturn(void) {
    s32 value;
    u8  value2;
    u8  value3;

    SELF(PartyMember)->pos.x.fixed += (rsin(SELF(PartyMember)->vars[0]) << 0xD) >> 0xC;
    SELF(PartyMember)->pos.y.fixed += (rcos(SELF(PartyMember)->vars[0]) << 0xD) >> 0xC;
    value                               = SELF(PartyMember)->vars[2] + SELF(PartyMember)->vars[5];
    SELF(PartyMember)->vars[2]          = value;
    COORD_INT(SELF(PartyMember)->pos.z) = COORD_INT(SELF(PartyMember)->pos.z) + value;
    if (SELF(PartyMember)->arg.count < 8U) {
        value3 = SELF(PartyMember)->timer;
        if (value3 < 0x10U) {
            SELF(PartyMember)->timer = value3 + 1;
        }
    }
    value2                       = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = value2;
    if (!(value2 & BYTE_MASK)) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_PrimeTintOnScriptReady.inc.c"

/* func_801EFFCC */
MATCH static void BMagic_NueStompJumpChildDim(void) {
    PartyMember* work;
    PartyMember* source;
    s8           count;
    u8           timer;

    count = SELF(PartyMember)->tint.rgb.r;
    if (count != -0x80) {
        SELF(PartyMember)->tint.rgb.r = count - 0x10;
        SELF(PartyMember)->tint.rgb.g -= 16;
        SELF(PartyMember)->tint.rgb.b -= 16;
    }
    timer = SELF(PartyMember)->timer;
    if (timer != 0) {
        SELF(PartyMember)->timer = timer - 2;
    }
    if ((s8)SELF(PartyMember)->tint.rgb.r == -128) {
        work   = SELF(PartyMember);
        source = g_BattleEffectBattler;
        WorldPos_Copy(&work->pos, &source->pos);
        work->header.step += 1;
    }
}

/* func_801F00A8 */
MATCH static void BMagic_NueStompJumpChildFade(void) {
    EFFECT_RAMP_TINT_AND_END();
}

/* func_801F014C */
MATCH static void BMagic_NueStompMatrix(void) {
    SVECTOR pos;
    SVECTOR rot;
    MATRIX  matrix;
    s32     flags;

    PushMatrix();
    rot.vz = 0;
    rot.vy = 0;
    rot.vx = 0;
    pos.vx = (SELF(PartyMember)->pos.x.fixed >> 9) - AREA_CELL_ORIGIN;
    pos.vy = (SELF(PartyMember)->pos.y.fixed >> 9) - AREA_CELL_ORIGIN;
    if (SELF(PartyMember)->header.step < 2) {
        pos.vz = -COORD_INT(g_BattleEffectBattler->pos.z) / 2;
    } else {
        pos.vz = -COORD_INT(g_BattleSelectedActor->pos.z) / 2;
    }
    RotTrans(&pos, (VECTOR*)matrix.t, &flags);
    RotMatrix(&rot, &matrix);
    MulMatrix2(&g_CameraMatrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
}

/* func_801F0238 */
MATCH static void BMagic_NueStompJumpChildDrawShadow(void) {
    POLY_G3* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->timer << 3;
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->timer << 3;
    g_ScratchPadVectors[2].vx    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[2].vy    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]);

    for (i = 1; i <= 16; i++) {
        prim                      = GFX_BeginPolyG3(1);
        g_ScratchPadVectors[0].vx = 0;
        g_ScratchPadVectors[0].vy = 0;
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx;
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy;
        setVector(&g_ScratchPadVectors[2], FIXED_MUL(rsin(i << 8), g_ScratchPad.cells.halves[0]),
                  FIXED_MUL(rcos(i << 8), g_ScratchPad.cells.halves[0]), 0);
        g_ScratchPadVectors[1].vz = 0;
        g_ScratchPadVectors[0].vz = 0;
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                      (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        setRGB0(prim, g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1], g_ScratchPad.cells.halves[1]);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, 1, 1, 1);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G3));
    }

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
}

/* D_801F04B4 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_NueStompChildRun, BMagic_NueStompJumpChildRun};
