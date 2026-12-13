/* magic161: one source file; the bytes show no boundary inside this image. */
#include "hooks/viewport.h"
#include "magic161_03.h"

typedef struct BMagicTimedBlowCopyStepHandlers {
    Callback steps[5];
} BMagicTimedBlowCopyStepHandlers;

static const BMagicTimedBlowCopyStepHandlers s_BMagicTimedBlowCopyStepHandlers;

#include "overlays/bmagic/shared/BMagic_DispatchMode.inc.c"

/* func_801EEC84 */
MATCH void BMagic_TimedBlowStart(void) {
    BattleEffect* slot;
    PartyMember*  work;
    u32           index;
    u8            active;

    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    WorldPos_Copy(&SELF(PartyMember)->pos, &g_BattleEffectBattler->pos);
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->header.mode += 1;
    Battle_SelectActiveBattlerScript(0xC, 2);
    index  = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 84);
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
    g_BattleEffects[index & BYTE_MASK].effect_type  = 84;
    g_BattleEffects[index & BYTE_MASK].target.party = work;
    SELF(PartyMember)->param.timer += 1;
    g_BattleEffectBattler->header.flags |= PARTY_MEMBER_FLAG_HANDLER_BUSY;
}

/* func_801EEE9C */
MATCH void BMagic_TimedBlowWait(void) {
    if (SELF(PartyMember)->param.timer == 0) {
        g_BattleEffectBattler->header.flags &= ~PARTY_MEMBER_FLAG_HANDLER_BUSY;
        Battle_SelectActiveBattlerScript(0x18, 0);
        SELF(PartyMember)->header.mode += 1;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Effect_StartPlaying.inc.c"

/* func_801EEF3C */
MATCH void BMagic_TimedBlowModeRun(void) {
    SYS_DISPATCH_BYTE(g_BMagicEffectModeHandlers, SELF(PartyMember)->header.mode);
}

/* func_801EEF80 */
MATCH static void BMagic_TimedBlowCopyUpdate(void) {
    BMAGIC_DISPATCH_STEPS_GRID_IF_RUNNING(BMagicTimedBlowCopyStepHandlers, s_BMagicTimedBlowCopyStepHandlers)
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetDuration.inc.c"

static void BMagic_TimedBlowDrawFlash(void);

/* func_801EF06C */
MATCH static void BMagic_TimedBlowCopyStrike(void) {
    u8 count;

    Script_AnimStepOnce();
    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        Battle_PlayActiveBattlerSE(2, 4);
        Battle_MarkDamaged(g_Battle.target_selector);
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF0E8 */
MATCH static void BMagic_TimedBlowCopyFlash(void) {
    u8 count;

    count = SELF(PartyMember)->arg.count;
    if ((count & BYTE_MASK) == 0x10) {
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
        SELF(PartyMember)->header.step += 1;
    } else {
        SELF(PartyMember)->arg.count = count + 4;
    }
    BMagic_TimedBlowDrawFlash();
    Script_AnimStepOnce();
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_LowerTickerStepOnReady.inc.c"

/* func_801EF1BC */
MATCH static void Effect_End(void) {
    Effect_Reset();
}

/* func_801EF1DC */
MATCH static void BMagic_TimedBlowDrawFlash(void) {
    POLY_G4* prim;
    s32      tpage;
    s32      red;
    s32      shade;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_UI, tpage);
    prim  = GFX_CURSOR(POLY_G4);
    red   = SELF(PartyMember)->arg.count * 12;
    shade = SELF(PartyMember)->arg.count * 6;
    SetPolyG4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXYWH(prim, HOOK_VIEWPORT_LEFT(), 0, HOOK_VIEWPORT_WIDTH() - 1, 120);
    setRGB0(prim, 0xC0, 0x60, 0x60);
    setRGB1(prim, 0xC0, 0x60, 0x60);
    setRGB2(prim, red, shade, shade);
    setRGB3(prim, red, shade, shade);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXYWH(prim, HOOK_VIEWPORT_LEFT(), 0x78, HOOK_VIEWPORT_WIDTH() - 1, 239);
    setRGB0(prim, red, shade, shade);
    setRGB1(prim, red, shade, shade);
    setRGB2(prim, 0xC0, 0x60, 0x60);
    setRGB3(prim, 0xC0, 0x60, 0x60);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_UI, tpage);
}

/* D_801EEC10 */
static const BMagicTimedBlowCopyStepHandlers s_BMagicTimedBlowCopyStepHandlers = {
    {Effect_SetDuration, BMagic_TimedBlowCopyStrike, BMagic_TimedBlowCopyFlash, Effect_LowerTickerStepOnReady,
     Effect_End}
};

/* D_801EF3E8 */
Callback g_BMagicEffectModeHandlers[1] = {BMagic_TimedBlowCopyUpdate};
