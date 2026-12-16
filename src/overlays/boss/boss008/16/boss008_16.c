/* boss008: one source file; the bytes show no boundary inside this image. */
#include "boss008_16.h"

static void Boss_RunTorastScript(s32 mode);
static void Boss_DrawGlowRing(u8 phase);
static void Boss_RunKassenScript(s32 mode);
static void Boss_RunGaltelScript(s32 mode);
static void Boss_RunDoksenScript(s32 mode);
static u8   Boss_RunTorastEvent(u32 mode);
static void Boss_ChooseTorastEnding(void);
static void Boss_EndTorastBattle(void);
static u8   Boss_RunKassenEvent(u32 mode);
static void Boss_ChooseKassenEnding(void);
static void Boss_EndKassenBattle(void);
static u8   Boss_RunGaltelEvent(u32 mode);
static void Boss_ChooseGaltelEnding(void);
static void Boss_EndGaltelBattle(void);
static void Boss_ChooseDoksenEnding(void);
static void Boss_EndDoksenBattle(void);
static u8   Boss_RunDoksenEvent(u32 mode);

/* func_800C1804 */
#include "overlays/boss/shared/Boss_RunMode.inc.c"

/* func_800C1848 */
MATCH static void Boss_InitTorastScript(void) {
    Boss_StartEnemyScript(g_BossElementalScripts, Boss_RunTorastScript, g_BossElementalSoundIds);
}

/* func_800C18A0 */
/* Shared code, placed here for link order. */
#include "overlays/boss/shared/Boss_RunStep.inc.c"

/* func_800C18E4 */
MATCH static void Boss_RunDefeatSubStep(void) {
    SYS_DISPATCH_TASK(g_BossDefeatSubStepHandlers, sub_step, g_Self);
}

/* func_800C1928 */
MATCH static void Boss_RunDissolveStep(void) {
    SYS_DISPATCH_TASK(g_BossDissolveStepHandlers, variant, g_Self);
}

/* func_800C196C */
MATCH static void Boss_StartDissolveFlash(void) {
    SELF(PartyMember)->arg.count = 0x40;
    SELF(PartyMember)->timer     = 64;
    SND_SEPlay(EMI_SE_ID(SND_BANK_ENEMY, 1));
    SELF(PartyMember)->pick.vars++;
}

/* func_800C19C0 */
MATCH static void Boss_FlashDissolveTint(void) {
    s32 index;
    u32 b0;
    u32 b1;
    u32 b2;
    u32 color;

    if (SELF(PartyMember)->arg.count == SELF(PartyMember)->timer) {
        index = g_BattleCurrentEnemy->voice_bank_offset - 8;
        b0    = g_BossDissolveColors[index].r >> 3;
        b1    = g_BossDissolveColors[index].g >> 3;
        b2    = g_BossDissolveColors[index].b >> 3;
        color = (b0 << 10) + (b1 << 5);
        Battle_DrawTile(0, 0, 11, b2 | color, 1);
        SELF(PartyMember)->timer >>= 1;
    } else {
        SELF(PartyMember)->arg.count -= 1;
    }
    if (SELF(PartyMember)->arg.count == 0) {
        SELF(PartyMember)->pick.vars += 1;
    }
}

/* func_800C1AB4 */
MATCH static void Boss_ExpandGlowRing(void) {
    PartyMember* work;
    PartyMember* spad;

    Boss_DrawGlowRing(SELF(PartyMember)->arg.count);
    work = SELF(PartyMember);
    if (work->arg.count == 0x30) {
        work->scale_flag = 2;
        spad             = SELF(PartyMember);
        spad->scale.x    = COORD_ONE;
        spad->scale.y    = COORD_ONE;
        SND_SEPlay(EMI_SE_ID(SND_BANK_ENEMY, 2));
        SELF(PartyMember)->pick.vars++;
    } else {
        work->arg.count += 4;
    }
}

/* func_800C1B48 */
MATCH static void Boss_ShrinkDefeatBody(void) {
    u32 value;
    u32 value2;
    u8  value3;

    Boss_DrawGlowRing(SELF(PartyMember)->arg.count);
    value3 = SELF(PartyMember)->arg.count;
    if (value3 == 0) {
        SELF(PartyMember)->scale_flag = 0;
        Area_SceneSelectRecord(0x83);
        Script_Select(0U);
        Battle_DefeatEnemy();
        SELF(PartyMember)->header.flags &= ~ACTOR_FLAG_HIDDEN;
        SELF(PartyMember)->header.mode = BATTLE_ENEMY_MODE_HIT;
        SELF(PartyMember)->header.step = 4;
        SELF(PartyMember)->sub.sub_step += 1;
        SELF(PartyMember)->pick.vars = 0;
        return;
    }
    SELF(PartyMember)->arg.count = value3 - 4;
    value                        = SELF(PartyMember)->scale.x;
    if ((s32)value > 0) {
        SELF(PartyMember)->scale.x = value - 0x2000;
    } else {
        SELF(PartyMember)->scale.x = 0;
    }
    value2 = SELF(PartyMember)->scale.y;
    if ((s32)value2 > 0) {
        SELF(PartyMember)->scale.y = value2 - 0x2000;
        return;
    }
    SELF(PartyMember)->scale.y = 0;
}

/* func_800C1C68 */
MATCH void Boss_StepScriptAnimation(void) {
    Script_AnimStepLoop();
}

/* func_800C1C88 */
MATCH static void Boss_RunTorastScript(s32 mode) {
    g_BossTorastScriptHandlers[(u8)mode]();
}

/* func_800C1CC0 */
MATCH void Boss_DoNothing(void) {
}

/* func_800C1CC8 */
MATCH static void Boss_TorastScriptIdle1(void) {
}

/* func_800C1CD0 */
MATCH static void Boss_TorastScriptIdle2(void) {
}

/* func_800C1CD8 */
MATCH static void Boss_RunKassenMode(void) {
    SYS_DISPATCH_TASK(g_BossKassenModeHandlers, mode, g_Self);
}

/* func_800C1D1C */
MATCH static void Boss_InitKassenScript(void) {
    Boss_StartEnemyScript(g_BossElementalScripts, Boss_RunKassenScript, g_BossElementalSoundIds);
}

/* func_800C1D74 */
MATCH static void Boss_RunKassenScript(s32 mode) {
    g_BossKassenScriptHandlers[(u8)mode]();
}

/* func_800C1DAC */
MATCH static void Boss_KassenScriptIdle0(void) {
}

/* func_800C1DB4 */
MATCH static void Boss_KassenScriptIdle1(void) {
}

/* func_800C1DBC */
MATCH static void Boss_KassenScriptIdle2(void) {
}

/* func_800C1DC4 */
MATCH static void Boss_RunGaltelMode(void) {
    SYS_DISPATCH_TASK(g_BossGaltelModeHandlers, mode, g_Self);
}

/* func_800C1E08 */
MATCH static void Boss_InitGaltelScript(void) {
    Boss_StartEnemyScript(g_BossElementalScripts, Boss_RunGaltelScript, g_BossElementalSoundIds);
}

/* func_800C1E60 */
MATCH static void Boss_RunGaltelScript(s32 mode) {
    g_BossGaltelScriptHandlers[(u8)mode]();
}

/* func_800C1E98 */
MATCH static void Boss_GaltelScriptIdle0(void) {
}

/* func_800C1EA0 */
MATCH static void Boss_GaltelScriptIdle1(void) {
}

/* func_800C1EA8 */
MATCH static void Boss_GaltelScriptIdle2(void) {
}

/* func_800C1EB0 */
MATCH static void Boss_RunDoksenMode(void) {
    SYS_DISPATCH_TASK(g_BossDoksenModeHandlers, mode, g_Self);
}

/* func_800C1EF4 */
MATCH static void Boss_InitDoksenScript(void) {
    Boss_StartEnemyScript(g_BossElementalScripts, Boss_RunDoksenScript, g_BossElementalSoundIds);
}

/* func_800C1F4C */
MATCH static void Boss_RunDoksenScript(s32 mode) {
    g_BossDoksenScriptHandlers[(u8)mode]();
}

/* func_800C1F84 */
MATCH static void Boss_DoksenScriptIdle0(void) {
}

/* func_800C1F8C */
MATCH static void Boss_DoksenScriptIdle1(void) {
}

/* func_800C1F94 */
MATCH static void Boss_DoksenScriptIdle2(void) {
}

/* func_800C1F9C */
MATCH void Boss_InstallTorastHooks(void) {
    BOSS_INSTALL_HOOKS(Boss_ChooseTorastEnding, Boss_EndTorastBattle, Boss_RunTorastEvent);
}

/* func_800C1FD4 */
MATCH static u8 Boss_RunTorastEvent(u32 mode) {
    return 0;
}

/* func_800C1FDC */
MATCH static void Boss_ChooseTorastEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScriptVars[0] = 0x11;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C2028 */
MATCH static void Boss_EndTorastBattle(void) {
    BOSS008_END_BATTLE_BEGIN(0);
    BOSS008_END_BATTLE_END();
}

/* func_800C2088 */
MATCH void Boss_InstallKassenHooks(void) {
    BOSS_INSTALL_HOOKS(Boss_ChooseKassenEnding, Boss_EndKassenBattle, Boss_RunKassenEvent);
}

/* func_800C20C0 */
MATCH static u8 Boss_RunKassenEvent(u32 mode) {
    return 0;
}

/* func_800C20C8 */
MATCH static void Boss_ChooseKassenEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScriptVars[0] = 0x20;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C2114 */
MATCH static void Boss_EndKassenBattle(void) {
    BOSS008_END_BATTLE_BEGIN(1);
    SELF(PartyMember)->mirror = 1;
    BOSS008_END_BATTLE_END();
}

/* func_800C2184 */
MATCH static void Boss_InstallGaltelHooks(void) {
    BOSS_INSTALL_HOOKS(Boss_ChooseGaltelEnding, Boss_EndGaltelBattle, Boss_RunGaltelEvent);
}

/* func_800C21BC */
MATCH static u8 Boss_RunGaltelEvent(u32 mode) {
    return 0;
}

/* func_800C21C4 */
MATCH static void Boss_ChooseGaltelEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScriptVars[0] = 0x30;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C2210 */
MATCH static void Boss_EndGaltelBattle(void) {
    BOSS008_END_BATTLE_BEGIN(2);
    SELF(PartyMember)->mirror = 1;
    BOSS008_END_BATTLE_END();
}

/* func_800C2280 */
MATCH void Boss_InstallDoksenHooks(void) {
    g_Battle.choose_ending_hook = Boss_ChooseDoksenEnding;
    g_Battle.end_hook           = Boss_EndDoksenBattle;
    g_Battle.boss_event_hook    = Boss_RunDoksenEvent;
}

/* func_800C22B8 */
MATCH static u8 Boss_RunDoksenEvent(u32 mode) {
    return 0;
}

/* func_800C22C0 */
MATCH static void Boss_ChooseDoksenEnding(void) {
    if BATTLE_IS_VICTORY () {
        g_ScriptVars[0] = 0x44;
        Battle_EndVictory();
    } else {
        Battle_EndDefeat();
    }
}

/* func_800C230C */
MATCH static void Boss_EndDoksenBattle(void) {
    BOSS008_END_BATTLE_BEGIN(3);
    BOSS008_END_BATTLE_END();
}

/* Draws a 64-triangle ring of radius phase around the current enemy, white at its centre and the enemy type's D_800C2640 colour at the rim. */
/* func_800C236C */
MATCH static void Boss_DrawGlowRing(u8 phase) {
    Vec2S32       ring[BOSS008_RING_POINT_COUNT];
    EnemyBattler* enemy;
    POLY_G3*      prim;
    u8            i;
    s32           next;

    i = 0;
    do {
        ring[i].x = FIXED_MUL(rsin(i << 7), phase);
        ring[i].y = FIXED_MUL(rcos(i << 7), phase);
        i++;
    } while (i < ARRAY_COUNT(ring));

    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    i = 0;
    do {
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        setRGB0(prim, 0xFF, 0xFF, 0xFF);
        setRGB1(prim, g_BossDissolveColors[g_BattleCurrentEnemy->voice_bank_offset - 8].r,
                g_BossDissolveColors[g_BattleCurrentEnemy->voice_bank_offset - 8].g,
                g_BossDissolveColors[g_BattleCurrentEnemy->voice_bank_offset - 8].b);
        setRGB2(prim, g_BossDissolveColors[g_BattleCurrentEnemy->voice_bank_offset - 8].r,
                g_BossDissolveColors[g_BattleCurrentEnemy->voice_bank_offset - 8].g,
                g_BossDissolveColors[g_BattleCurrentEnemy->voice_bank_offset - 8].b);
        enemy = SELF(EnemyBattler);
        next  = (i + 1) & 0x1F;
        setXY3(prim, enemy->screen_x, enemy->screen_y, enemy->screen_x + ring[i].x, enemy->screen_y + ring[i].y,
               enemy->screen_x + ring[next].x, enemy->screen_y + ring[next].y);
        PSX_SET_SEMI_TRANSPARENT(prim);
        GFX_AddPrim(GFX_LAYER_EFFECT, sizeof(POLY_G3));
        i++;
    } while (i < ARRAY_COUNT(ring));
}

/* D_800C2640 */
RGBU8 g_BossDissolveColors[BOSS008_DISSOLVE_COLOR_COUNT] = {
    {0xBF, 0xFF, 0xBF},
    {0xFF, 0xBF, 0xFF},
    {0xFF, 0xBF, 0xBF},
    {0xFF, 0xFF, 0xBF}
};

/* D_800C264C */
u8 g_BossElementalScripts[BOSS_ENEMY_SCRIPT_COUNT] = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05,
                                                      0x06, 0x07, 0x00, 0x01, 0x00, 0x00};

/* D_800C2658 */
u16 g_BossElementalSoundIds[BOSS_ENEMY_SOUND_COUNT] = {0x0600, 0x0600, 0xFFFF, 0xFFFF};

/* D_800C2660 */
Callback g_BossModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {Boss_InitTorastScript,
                                                        Battle_EnemyDoNothing,
                                                        Battle_EnemyRequestStance,
                                                        Battle_EnemyUpdateIdle,
                                                        Battle_EnemyModeStartAction,
                                                        Battle_EnemyUpdateStrike,
                                                        Boss_RunStep,
                                                        Battle_EnemyUpdateCast,
                                                        Battle_EnemyUpdateAction,
                                                        Battle_EnemyRunEscapeStep,
                                                        Battle_EnemyDoNothing,
                                                        Battle_EnemyReact};

/* D_800C2690 */
Callback g_BossStepHandlers[BOSS_STEP_COUNT] = {Battle_EnemyEnterStep1, Battle_EnemyUpdateDamage,
                                                Battle_EnemyEnterStep1, Battle_EnemyUpdateRecoil,
                                                Boss_RunDefeatSubStep,  Battle_EnemyRunHPChange};

/* D_800C26A8 */
Callback g_BossDefeatSubStepHandlers[BOSS_PAIR_STEP_COUNT]       = {Boss_RunDissolveStep, Boss_StepScriptAnimation};
/* D_800C26B0 */
Callback g_BossDissolveStepHandlers[BOSS008_DISSOLVE_STEP_COUNT] = {Boss_StartDissolveFlash, Boss_FlashDissolveTint,
                                                                    Boss_ExpandGlowRing, Boss_ShrinkDefeatBody};
/* D_800C26C0 */
Callback g_BossTorastScriptHandlers[BOSS_SCRIPT_MODE_COUNT]      = {Boss_DoNothing, Boss_TorastScriptIdle1,
                                                                    Boss_TorastScriptIdle2};

/* D_800C26CC */
Callback g_BossKassenModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {Boss_InitKassenScript,
                                                              Battle_EnemyDoNothing,
                                                              Battle_EnemyRequestStance,
                                                              Battle_EnemyUpdateIdle,
                                                              Battle_EnemyModeStartAction,
                                                              Battle_EnemyUpdateStrike,
                                                              Boss_RunStep,
                                                              Battle_EnemyUpdateCast,
                                                              Battle_EnemyUpdateAction,
                                                              Battle_EnemyRunEscapeStep,
                                                              Battle_EnemyDoNothing,
                                                              Battle_EnemyReact};

/* D_800C26FC */
Callback g_BossKassenScriptHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_KassenScriptIdle0, Boss_KassenScriptIdle1,
                                                               Boss_KassenScriptIdle2};

/* D_800C2708 */
Callback g_BossGaltelModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {Boss_InitGaltelScript,
                                                              Battle_EnemyDoNothing,
                                                              Battle_EnemyRequestStance,
                                                              Battle_EnemyUpdateIdle,
                                                              Battle_EnemyModeStartAction,
                                                              Battle_EnemyUpdateStrike,
                                                              Boss_RunStep,
                                                              Battle_EnemyUpdateCast,
                                                              Battle_EnemyUpdateAction,
                                                              Battle_EnemyRunEscapeStep,
                                                              Battle_EnemyDoNothing,
                                                              Battle_EnemyReact};

/* D_800C2738 */
Callback g_BossGaltelScriptHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_GaltelScriptIdle0, Boss_GaltelScriptIdle1,
                                                               Boss_GaltelScriptIdle2};

/* D_800C2744 */
Callback g_BossDoksenModeHandlers[BATTLE_ENEMY_MODE_COUNT] = {Boss_InitDoksenScript,
                                                              Battle_EnemyDoNothing,
                                                              Battle_EnemyRequestStance,
                                                              Battle_EnemyUpdateIdle,
                                                              Battle_EnemyModeStartAction,
                                                              Battle_EnemyUpdateStrike,
                                                              Boss_RunStep,
                                                              Battle_EnemyUpdateCast,
                                                              Battle_EnemyUpdateAction,
                                                              Battle_EnemyRunEscapeStep,
                                                              Battle_EnemyDoNothing,
                                                              Battle_EnemyReact};

/* D_800C2774 */
Callback g_BossDoksenScriptHandlers[BOSS_SCRIPT_MODE_COUNT] = {Boss_DoksenScriptIdle0, Boss_DoksenScriptIdle1,
                                                               Boss_DoksenScriptIdle2};
