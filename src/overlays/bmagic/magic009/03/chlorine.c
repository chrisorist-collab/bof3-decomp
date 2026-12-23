#include "magic009_03.h"

#define BMAGIC_CHLORINE_CLOUD_STEP_COUNT 3

typedef StepHandlers4 BMagicChlorineCopyStepHandlers;

static const BMagicChlorineCopyStepHandlers s_BMagicChlorineCopyStepHandlers;
static PORT(const) Callback s_BMagicChlorineCloudStepHandlers[BMAGIC_CHLORINE_CLOUD_STEP_COUNT];

#include "overlays/bmagic/shared/BMagic_UpdateEffectSteps.inc.c"

/* func_801EEC98 */
MATCH void BMagic_ChlorineStart(void) {
    BattleEffect* slot;
    PartyMember*  work;
    u16*          dest;
    u16*          src;
    u32           index;
    u32           i;
    u8            active;

    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->header.mode += 1;
    active = g_Battle.active_battler;
    if (BATTLER_IS_PLAYER(active)) {
        g_Game.members[active].script_record = 0xFF;
    } else {
        g_BattleEnemyBattlers[active - BATTLE_PARTY_CHARACTERS_COUNT].script_record = 0xFF;
    }
    Battle_SelectActiveBattlerScript(0x2C, 6);
    index  = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 42) & BYTE_MASK;
    active = g_Battle.active_battler;
    if (BATTLER_IS_PLAYER(active)) {
        Battler* image;

        slot            = &g_BattleEffects[index & BYTE_MASK];
        image           = (Battler*)&g_Game.members[active];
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
    g_BattleEffects[index & BYTE_MASK].header.mode  = 1;
    g_BattleEffects[index & BYTE_MASK].slot_mode    = 1;
    g_BattleEffects[index & BYTE_MASK].header.step  = 0;
    g_BattleEffects[index & BYTE_MASK].effect_type  = 42;
    g_BattleEffects[index & BYTE_MASK].target.party = work;
    SELF(PartyMember)->param.timer += 1;
    i    = 1;
    src  = &g_AreaPaletteArena[26][1];
    dest = &g_AreaPaletteCopy[26][1];
    for (; i < 16; i++) {
        dest[0x20] = src[0x20] | PSX_COLOR_STP_BIT;
        src++;
        dest++;
    }
    *&g_AreaPaletteCopy[26][32] = 0;
    g_GfxPalettePending         = 1;
    g_BattleEffectBattler->header.flags |= PARTY_MEMBER_FLAG_HANDLER_BUSY;
}

/* func_801EEF08 */
MATCH void BMagic_ChlorineRelease(void) {
    u32 slot;
    u32 i;

    if (SELF(PartyMember)->param.timer == 0) {
        i = 0;
        do {
            slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 42) & BYTE_MASK;
            g_BattleEffects[slot].target.party = SELF(PartyMember);
            g_BattleEffects[slot].header.mode  = 0;
            g_BattleEffects[slot].param.timer  = i;
            g_BattleEffects[slot].arg.count    = i * 4 + 1;
            SELF(PartyMember)->param.timer += 1;
            i++;
        } while (i < 3);
        Battle_SelectActiveBattlerScript(4, 0);
        g_BattleEffectBattler->header.flags &= ~PARTY_MEMBER_FLAG_HANDLER_BUSY;
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
        SELF(PartyMember)->arg.count = 8;
        SELF(PartyMember)->header.mode += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountDownTimerNextStep.inc.c"

#include "overlays/bmagic/shared/Effect_NextStepOnZeroTick.inc.c"

/* func_801EF09C */
MATCH void BMagic_ChlorineApply(void) {
    u16* battle_flags;

    battle_flags = &g_BattleState;
    *battle_flags |= 0x2004;
    Battle_MarkDamaged(g_Battle.target_selector);
    Effect_Reset();
}

/* func_801EF0DC */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_ChlorineCloudDraw(void);

/* func_801EF120 */
MATCH static void BMagic_ChlorineCloudUpdate(void){
    BMAGIC_DISPATCH_AND_CALL_RUNNING(s_BMagicChlorineCloudStepHandlers, BMagic_ChlorineCloudDraw)}

/* func_801EF198 */
MATCH static void BMagic_ChlorineCloudStart(void) {
    PartyMember* actor;
    PartyMember* member;
    u8           count;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        actor                     = g_BattleSelectedActor;
        SELF(PartyMember)->facing = actor->facing;
        member                    = SELF(PartyMember);
        member->vars[0]           = g_BMagicChlorineCloudOffsets[member->param.timer].x;
        member->vars[1]           = g_BMagicChlorineCloudOffsets[member->param.timer].y;
        Effect_RotatePosition(member);
        SELF(PartyMember)->pos.x.fixed = actor->pos.x.fixed + SELF(PartyMember)->vars[0];
        SELF(PartyMember)->pos.y.fixed = actor->pos.y.fixed + SELF(PartyMember)->vars[1];
        SELF(PartyMember)->pos.z.fixed =
            actor->pos.z.fixed + g_BMagicChlorineCloudOffsets[SELF(PartyMember)->param.timer].z;
        Battle_ProjectRange();
        SELF(PartyMember)->timer = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountUpTimersByTwoNextStep.inc.c"

/* func_801EF340 */
MATCH static void Effect_CountDownTimer(void) {
    BMagic_CountDownEffectTimer(1);
}

/* func_801EF3B8 */
MATCH static void BMagic_ChlorineCloudDraw(void) {
    POLY_FT4* prim;
    s32       tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    g_ScratchPad.cells.words[0] = SELF(PartyMember)->arg.count << 1;
    prim                        = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXY4(prim, SELF(PartyMember)->screen_x.value + FIXED_MUL(rcos(512), g_ScratchPad.cells.words[0]),
           SELF(PartyMember)->screen_y.value + FIXED_MUL(rsin(512), g_ScratchPad.cells.words[0]),
           SELF(PartyMember)->screen_x.value + FIXED_MUL(rcos(1536), g_ScratchPad.cells.words[0]),
           SELF(PartyMember)->screen_y.value + FIXED_MUL(rsin(1536), g_ScratchPad.cells.words[0]),
           SELF(PartyMember)->screen_x.value + FIXED_MUL(rcos(3584), g_ScratchPad.cells.words[0]),
           SELF(PartyMember)->screen_y.value + FIXED_MUL(rsin(3584), g_ScratchPad.cells.words[0]),
           SELF(PartyMember)->screen_x.value + FIXED_MUL(rcos(2560), g_ScratchPad.cells.words[0]),
           SELF(PartyMember)->screen_y.value + FIXED_MUL(rsin(2560), g_ScratchPad.cells.words[0]));
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 832, 256);
    prim->clut  = GetClut(32, 506);
    setUVWH(prim, 128, 32, 32, 32);
    setRGB0(prim, SELF(PartyMember)->timer * 10, 0, SELF(PartyMember)->timer * 9);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_FT4));
}

/* func_801EF6B0 */
MATCH static void BMagic_ChlorineCopyTask(void){
    BMAGIC_DISPATCH_STEPS_GRID_IF_ALIVE(BMagicChlorineCopyStepHandlers, s_BMagicChlorineCopyStepHandlers)}
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetDuration.inc.c"

/* func_801EF788 */
MATCH static void BMagic_ChlorineCopyPlay(void) {
    u8 timer;
    u8 next;

    timer = SELF(PartyMember)->arg.count;
    if ((timer & BYTE_MASK) != 0xFF) {
        next                         = timer - 1;
        SELF(PartyMember)->arg.count = next;
        if (!(next & BYTE_MASK)) {
            Battle_PlayActiveBattlerSE(2, 5);
        }
    }
    if (Script_AnimStepOnce() & BYTE_MASK) {
        SELF(PartyMember)->arg.count = 8;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF814 */
MATCH static void BMagic_ChlorineCopyHold(void) {
    u8 count;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        g_BattleEffectBattler->param.timer -= 1;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF87C */
MATCH static void Effect_End(void) {
    Effect_Reset();
}

/* D_801EEC18 */
static const BMagicChlorineCopyStepHandlers s_BMagicChlorineCopyStepHandlers = {
    {Effect_SetDuration, BMagic_ChlorineCopyPlay, BMagic_ChlorineCopyHold, Effect_End}
};

/* D_801EF89C */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_ChlorineCloudUpdate, BMagic_ChlorineCopyTask};

/* D_801EF8A4 */
static PORT(const) Callback s_BMagicChlorineCloudStepHandlers[BMAGIC_CHLORINE_CLOUD_STEP_COUNT] = {
    BMagic_ChlorineCloudStart, Effect_CountUpTimersByTwoNextStep, Effect_CountDownTimer};

/* D_801EF8B0 */
Vec3S32 g_BMagicChlorineCloudOffsets[BMAGIC_CHLORINE_CLOUD_OFFSET_COUNT] ALIGNED(4) = {
    {0, 0,      0       },
    {0, 32768,  8388608 },
    {0, -32768, 16777216}
};
