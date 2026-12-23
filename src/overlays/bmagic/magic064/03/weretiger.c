#include "magic064_03.h"

#define BMAGIC_MAGIC064_ITEM_COUNT 2

typedef StepHandlers12 BMagicWeretigerStepHandlers;

typedef StepHandlers4 BMagicWeretigerChildStepHandlers;

typedef StepHandlers3 BMagicWeretigerCopyStepHandlers;

typedef StepHandlers5 BMagicWeretigerBurstStepHandlers;

static const BMagicWeretigerStepHandlers      s_BMagicWeretigerStepHandlers;
static const BMagicWeretigerChildStepHandlers s_BMagicWeretigerChildStepHandlers;
static const BMagicWeretigerCopyStepHandlers  s_BMagicWeretigerCopyStepHandlers;
static const BMagicWeretigerBurstStepHandlers s_BMagicWeretigerBurstStepHandlers;
static const BMagicWeretigerCopyStepHandlers  s_BMagicWeretigerImageStepHandlers;

/* func_801EEC7C */
#include "overlays/bmagic/shared/BMagic_DispatchMode.inc.c"

static void BMagic_WeretigerRebuildMap(void);
static void BMagic_WeretigerDrawSprite(u32 sprite, s32 blend, s32 color);
static void BMagic_WeretigerCopySpawn(void);
static void BMagic_WeretigerCopyAdvance(void);
static void BMagic_WeretigerStreakUpdate(void);
static void BMagic_WeretigerStreakAlloc(void);
static void BMagic_WeretigerStreakStart(void);
static void BMagic_WeretigerStreakGrow(void);
static void BMagic_WeretigerStreakDrawLine(s16 x0, s16 y0, s16 x1, s16 y1);
static void BMagic_ProjectCell(s32 px, s32 py, AreaCell* out);

/* func_801EECDC */
MATCH void BMagic_WeretigerNextMode(void) {
    SELF(PartyMember)->header.mode += 1;
}

/* func_801EECFC */
MATCH void BMagic_WeretigerUpdate(void) {
    BMagicWeretigerStepHandlers steps;

    steps = s_BMagicWeretigerStepHandlers;
    steps.steps[SELF(PartyMember)->header.step]();
}

/* func_801EED7C */
MATCH static void BMagic_WeretigerPose(void) {
    PartyMember* saved;
    PartyMember* battler;

    saved   = SELF(PartyMember);
    battler = &g_Game.members[g_Battle.active_battler];
    SELF_SET(battler);
    Script_Request((battler->facing + 0x38) & BYTE_MASK);
    SELF_SET(saved);
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0x00));
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EEE1C */
MATCH static void BMagic_WeretigerWaitPose(void) {
    PartyMember* battler;

    battler = SELF(PartyMember);
    SELF_SET(&g_Game.members[g_Battle.active_battler]);
    if (!(Script_AnimStepOnce() & BYTE_MASK)) {
        SELF_SET(battler);
        battler->arg.count = 0x10;
        return;
    }
    SELF_SET(battler);
    battler->header.step += 1;
}

/* func_801EEEA8 */
MATCH static void BMagic_WeretigerFocusActor(void) {
    s32*         scroll_x;
    s32*         scroll_y;
    PartyMember* target;
    u8           index;

    if (SELF(PartyMember)->arg.count-- != 0) {
        return;
    }

    scroll_x                            = &g_AreaScrollTargetX;
    scroll_y                            = &g_AreaScrollTargetY;
    SELF(PartyMember)->pos.x.fixed      = *scroll_x;
    SELF(PartyMember)->pos.y.fixed      = *scroll_y;
    COORD_INT(SELF(PartyMember)->pos.z) = g_AreaCameraHeight;
    *scroll_x                           = g_Game.members[g_Battle.active_battler].pos.x.fixed;
    *scroll_y                           = g_Game.members[g_Battle.active_battler].pos.y.fixed;
    g_AreaCameraHeight                  = Area_HeightSample(g_AreaScrollTargetX, g_AreaScrollTargetY);
    BMagic_WeretigerRebuildMap();
    index                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 0x3A) & BYTE_MASK;
    target                              = SELF(PartyMember);
    g_BattleEffects[index].header.mode  = 3;
    g_BattleEffects[index].target.party = target;
    SELF(PartyMember)->arg.count        = 1;
    SELF(PartyMember)->timer            = 1;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EEFF8 */
MATCH static void BMagic_WeretigerBurst(void) {
    u32          effect_slot;
    u8           timer;
    PartyMember* task;

    if (SELF(PartyMember)->timer != 0) {
        Area_CellIndex();
        SELF(PartyMember)->timer = 0;
    }

    timer                        = SELF(PartyMember)->arg.count;
    SELF(PartyMember)->arg.count = timer + 0xFF;
    if (timer != 0) {
        return;
    }

    effect_slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 58) & BYTE_MASK;
    task                                      = SELF(PartyMember);
    g_BattleEffects[effect_slot].header.mode  = 1;
    g_BattleEffects[effect_slot].target.party = task;
    SELF(PartyMember)->param.timer &= 0xFE;
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    SELF(PartyMember)->header.step++;
}

/* func_801EF0D8 */
MATCH static void BMagic_DoNothing(void) {
}

/* func_801EF0E0 */
MATCH static void BMagic_WeretigerCopyAlloc(void) {
    u32      effect_slot;
    Battler* dest;
    Battler* src;

    effect_slot                                           = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 58);
    dest                                                  = (Battler*)&g_BattleEffects[effect_slot & BYTE_MASK];
    src                                                   = (Battler*)&BATTLE_ACTIVE_PARTY;
    *dest                                                 = *src;
    g_BattleEffects[effect_slot & BYTE_MASK].target.party = SELF(PartyMember);
    g_BattleEffects[effect_slot & BYTE_MASK].header.mode  = 0;
    g_BattleEffects[effect_slot & BYTE_MASK].header.step  = 0;
    g_BattleEffects[effect_slot & BYTE_MASK].sub.sub_step = 0;
    g_BattleEffects[effect_slot & BYTE_MASK].slot_mode    = 1;
    g_BattleEffects[effect_slot & BYTE_MASK].effect_type  = 58;
    SELF(PartyMember)->arg.count                          = 1;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF20C */
MATCH static void BMagic_WeretigerFreeFadeTarget(void) {
    u8 timer;

    timer = SELF(PartyMember)->arg.count;
    if (timer != 0) {
        SELF(PartyMember)->arg.count = timer - 1;
        return;
    }
    GFX_PaletteFreeFadeTarget(g_BattleEffectBattler);
    g_BattleEffectBattler->header.flags |= PARTY_MEMBER_FLAG_HANDLER_BUSY;
    SELF(PartyMember)->arg.count = 0;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF29C */
MATCH static void BMagic_WeretigerIdle(void) {
}

/* func_801EF2A4 */
MATCH static void BMagic_WeretigerLoadForm(void) {
    PartyMember* battler;
    u32          value;

    battler = SELF(PartyMember);
    SELF_SET(&g_Game.members[g_Battle.active_battler]);
    BMagic_WeretigerDrawSprite(1, 2, (0x80 - battler->arg.count) & BYTE_MASK);
    BMagic_WeretigerDrawSprite(0, 1, (0x80 - battler->arg.count) & BYTE_MASK);
    BMagic_WeretigerDrawSprite(3, 2, battler->arg.count);
    BMagic_WeretigerDrawSprite(2, 1, battler->arg.count);
    SELF_SET(battler);
    if (g_BattleEffectBattler->script_section.value == 0) {
        value = EMI_SLOT_RTU00;
        if (g_BattleEffectBattler->facing < 2U) {
            value = EMI_SLOT_RTD00;
        }
    } else {
        value = EMI_SLOT_RTU01;
        if (g_BattleEffectBattler->facing < 2U) {
            value = EMI_SLOT_RTD01;
        }
    }
    EMI_ArchiveLoad(value);
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF3C8 */
MATCH static void BMagic_WeretigerFadeIn(void) {
    PartyMember* battler;

    battler = SELF(PartyMember);
    SELF_SET(&g_Game.members[g_Battle.active_battler]);
    BMagic_WeretigerDrawSprite(1, 2, (0x80 - battler->arg.count) & BYTE_MASK);
    BMagic_WeretigerDrawSprite(0, 1, (0x80 - battler->arg.count) & BYTE_MASK);
    BMagic_WeretigerDrawSprite(3, 2, battler->arg.count);
    BMagic_WeretigerDrawSprite(2, 1, battler->arg.count);
    if (battler->arg.count != 0x80) {
        battler->arg.count += 2;
    } else if (EMI_IsReady()) {
        Script_Request(SELF(PartyMember)->facing);
        GFX_PaletteFreeFadeTarget(&g_Game.members[g_Battle.active_battler]);
        GFX_PaletteLoad((SELF(PartyMember)->slot << 6) + BATTLE_ACTION_BLOCK_TABLE, 0);
        Battle_StartStatusFade(g_Game.members[g_Battle.active_battler].chr.status);
        GFX_PaletteUploadRows();
        SELF(PartyMember)->header.flags &= ~PARTY_MEMBER_FLAG_HANDLER_BUSY;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        battler->header.step += 1;
    }
    SELF_SET(battler);
}

/* func_801EF570 */
MATCH static void BMagic_WeretigerWaitScript(void) {
    PartyMember* battler;

    battler = SELF(PartyMember);
    SELF_SET(&g_Game.members[g_Battle.active_battler]);
    if (!(Script_AnimStepOnce() & BYTE_MASK)) {
        SELF_SET(battler);
        return;
    }
    SELF_SET(battler);
    battler->header.step += 1;
}

/* func_801EF5FC */
MATCH static void BMagic_WeretigerReturn(void) {
    PartyMember* work;

    work = SELF(PartyMember);
    if (!(work->param.timer & 0x1)) {
        g_AreaScrollTargetCoordX.fixed = work->pos.x.fixed;
        g_AreaScrollTargetCoordY.fixed = work->pos.y.fixed;
        g_AreaCameraHeight             = COORD_INT(work->pos.z);
        BMagic_WeretigerRebuildMap();
        SELF(PartyMember)->arg.count   = 0x40;
        SELF(PartyMember)->timer       = 1;
        SELF(PartyMember)->header.mode = 2;
        SELF(PartyMember)->header.step = 0;
    }
}

/* func_801EF69C */
MATCH void BMagic_WeretigerEnd(void) {
    u8 timer;

    if (SELF(PartyMember)->timer != 0) {
        Area_CellIndex();
        SELF(PartyMember)->timer = 0;
    }

    timer                        = SELF(PartyMember)->arg.count;
    SELF(PartyMember)->arg.count = timer + 0xFF;
    if (timer != 0) {
        return;
    }

    g_Game.members[g_Battle.active_battler].u.turn.action_flags.value |= BATTLER_ACTION_DRAGON_FORM_QUEUED;
    g_Game.members[g_Battle.active_battler].charge_counter = 0;
    g_Battle.flags |= BATTLE_STATE_EFFECT_PLAYING;
    Battle_MarkDamaged(g_Battle.target_selector);
    Effect_Reset();
}

/* func_801EF78C */
MATCH static void BMagic_WeretigerChildTask(void) {
    BMagicWeretigerChildStepHandlers table;

    table = s_BMagicWeretigerChildStepHandlers;
    SYS_DISPATCH_TASK(table.steps, mode, g_Self);
}

/* func_801EF7F8 */
MATCH static void BMagic_WeretigerCopyUpdate(void) {
    BMagicWeretigerCopyStepHandlers handlers;

    handlers = s_BMagicWeretigerCopyStepHandlers;
    handlers.steps[SELF(PartyMember)->header.step]();
    if (SELF(PartyMember)->header.flags) {
        Area_AddGridActor();
    }
}

/* func_801EF87C */
MATCH static void BMagic_WeretigerNextStep(void) {
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF89C */
MATCH static void BMagic_WeretigerCopyDispatch(void) {
    Callback table[BMAGIC_MAGIC064_ITEM_COUNT] = {BMagic_WeretigerCopySpawn, BMagic_WeretigerCopyAdvance};

    table[SELF(PartyMember)->sub.sub_step]();
}

/* Stages the effect's four sprite rows over the active battler's work image. */
/* func_801EF8F4 */
MATCH static void BMagic_WeretigerCopySpawn(void) {
    PartyMember* saved;
    u8           slot;
    u16*         stage;
    Battler*     image;
    u16*         mirror;

    GAME_PALETTE_STAGE_U16[0xA0]  = 0;
    GAME_PALETTE_MIRROR_U16[0xA0] = 0;
    for (slot = 1; slot < 0x20; slot++) {
        stage               = GAME_PALETTE_STAGE_U16;
        stage[0xA0 + slot]  = 0xFFFF;
        mirror              = GAME_PALETTE_MIRROR_U16;
        mirror[0xA0 + slot] = 0xFFFF;
    }
    g_GfxPalettePending = 1;
    GFX_ClearRect(0x340, 0x100, 0xC0, 0x100);

    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 0x3A);
    image                              = (Battler*)&g_BattleEffects[slot];
    *image                             = *BMagic_MemberImage(&BATTLE_ACTIVE_PARTY);
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 2;
    g_BattleEffects[slot].slot_mode    = 1;
    g_BattleEffects[slot].header.step  = 0;
    g_BattleEffects[slot].effect_type  = 0x3A;
    g_BattleEffects[slot].header.flags &= ~PARTY_MEMBER_FLAG_HANDLER_BUSY;
    g_BattleEffects[slot].param.timer = SELF(PartyMember)->facing + 0x38;
    g_BattleEffects[slot].screen_x    = 0x20;
    g_BattleEffects[slot].screen_y    = 0x40;
    g_BattleEffects[slot].active_flags |= 0x88;
    g_BattleEffects[slot].palette = 0x7B;
    saved                         = SELF(PartyMember);
    SELF_SET(&g_BattleEffects[slot]);
    GFX_PaletteLoad(GAME_PALETTE_STAGE + 3 * 0x40, 0);
    Battle_StartStatusFade(BATTLE_ACTIVE_PARTY.chr.status);
    GFX_PaletteUploadRows();
    SELF_SET(saved);

    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 0x3A);
    image                              = (Battler*)&g_BattleEffects[slot];
    *image                             = *BMagic_MemberImage(&BATTLE_ACTIVE_PARTY);
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 2;
    g_BattleEffects[slot].slot_mode    = 1;
    g_BattleEffects[slot].header.step  = 0;
    g_BattleEffects[slot].effect_type  = 0x3A;
    g_BattleEffects[slot].header.flags &= ~PARTY_MEMBER_FLAG_HANDLER_BUSY;
    g_BattleEffects[slot].param.timer = SELF(PartyMember)->facing + 0x38;
    g_BattleEffects[slot].screen_x    = 0x20;
    g_BattleEffects[slot].screen_y    = 0x90;
    g_BattleEffects[slot].active_flags |= 0x88;
    g_BattleEffects[slot].palette = 0x7D;

    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 0x3A);
    image                              = (Battler*)&g_BattleEffects[slot];
    *image                             = *BMagic_MemberImage(&BATTLE_ACTIVE_PARTY);
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 2;
    g_BattleEffects[slot].slot_mode    = 1;
    g_BattleEffects[slot].header.step  = 0;
    g_BattleEffects[slot].effect_type  = 0x3A;
    g_BattleEffects[slot].header.flags &= ~PARTY_MEMBER_FLAG_HANDLER_BUSY;
    g_BattleEffects[slot].param.timer = SELF(PartyMember)->facing + 0x3C;
    g_BattleEffects[slot].screen_x    = 0x80;
    g_BattleEffects[slot].screen_y    = 0x40;
    g_BattleEffects[slot].active_flags |= 0x88;
    g_BattleEffects[slot].palette = 0x7C;
    saved                         = SELF(PartyMember);
    SELF_SET(&g_BattleEffects[slot]);
    GFX_PaletteLoad(GAME_PALETTE_STAGE + 4 * 0x40, 1);
    Battle_StartStatusFade(BATTLE_ACTIVE_PARTY.chr.status);
    GFX_PaletteUploadRows();
    SELF_SET(saved);

    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 0x3A);
    image                              = (Battler*)&g_BattleEffects[slot];
    *image                             = *BMagic_MemberImage(&BATTLE_ACTIVE_PARTY);
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 2;
    g_BattleEffects[slot].slot_mode    = 1;
    g_BattleEffects[slot].header.step  = 0;
    g_BattleEffects[slot].effect_type  = 0x3A;
    g_BattleEffects[slot].header.flags &= ~PARTY_MEMBER_FLAG_HANDLER_BUSY;
    g_BattleEffects[slot].param.timer = SELF(PartyMember)->facing + 0x3C;
    g_BattleEffects[slot].screen_x    = 0x80;
    g_BattleEffects[slot].screen_y    = 0x90;
    g_BattleEffects[slot].active_flags |= 0x88;
    g_BattleEffects[slot].palette = 0x7D;
    SELF(PartyMember)->sub.sub_step += 1;
}

/* func_801F001C */
MATCH static void BMagic_WeretigerCopyAdvance(void) {
    Script_AnimStepOnce();
    g_BattleEffectBattler->header.step += 1;
    SELF(PartyMember)->header.step += 1;
    SELF(PartyMember)->sub.sub_step = 0;
}

/* func_801F007C */
MATCH static void Effect_End(void) {
    Effect_Reset();
}

/* Run the magic064 step, then draw every live ring under one draw mode. */
/* func_801F009C */
MATCH static void BMagic_WeretigerBurstUpdate(void) {
    BMagicWeretigerBurstStepHandlers handlers;
    s32                              tpage;
    u16                              i;

    handlers = s_BMagicWeretigerBurstStepHandlers;
    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.step);
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y);
    GFX_ADD_LAYER_DRAW_MODE(BMAGIC_LAYER_FOREGROUND, tpage);
    for (i = 0; i < MAGIC064_RING_COUNT; i++) {
        if (g_BMagicWeretigerRings[i].active != 0) {
            g_BMagicWeretigerActiveRing = &g_BMagicWeretigerRings[i];
            BMagic_WeretigerStreakUpdate();
        }
    }
}

/* func_801F01C4 */
MATCH static void BMagic_WeretigerBurstStart(void) {
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 64;
    BMagic_WeretigerStreakAlloc();
    SELF(PartyMember)->header.step++;
}

/* func_801F0214 */
MATCH static void BMagic_WeretigerBurstSpawn(void) {
    u8 timer;

    BMagic_WeretigerStreakAlloc();
    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    }
}

/* func_801F0278 */
MATCH static void BMagic_WeretigerBurstGrow(void) {
    u8 ticks;

    BMagic_WeretigerStreakAlloc();
    if (!(g_FrameCount & 0x1)) {
        ticks = SELF(PartyMember)->param.timer;
        if (ticks >= 24U) {
            g_BattleEffectBattler->header.step += 1;
            SELF(PartyMember)->header.step += 1;
            return;
        }
        SELF(PartyMember)->param.timer = ticks + 1;
    }
}

/* func_801F0310 */
MATCH static void BMagic_WeretigerBurstWaitOwner(void) {
    if (g_BattleEffectBattler->header.step == 0xA) {
        SELF(PartyMember)->header.step += 1;
    }
    BMagic_WeretigerStreakAlloc();
}

/* func_801F0364 */
MATCH static void BMagic_WeretigerBurstEnd(void) {
    u16 i;

    i = 0;
    do {
        if (g_BMagicWeretigerRings[i].active != 0) {
            return;
        }
        i++;
    } while (i < MAGIC064_RING_COUNT);
    g_BattleEffectBattler->param.timer &= 0xFE;
    Effect_Reset();
}

/* func_801F03D8 */
MATCH static void BMagic_WeretigerStreakAlloc(void) {
    u16 count;
    u16 i;

    count = 0;
    i     = 0;
    do {
        if (g_BMagicWeretigerRings[i].active == 0) {
            g_BMagicWeretigerRings[i].active = 1;
            count++;
            if (count == 6) {
                return;
            }
        }
        i++;
    } while (i < MAGIC064_RING_COUNT);
}

/* func_801F0448 */
MATCH static void BMagic_WeretigerStreakUpdate(void) {
    Callback table[BMAGIC_MAGIC064_ITEM_COUNT] = {BMagic_WeretigerStreakStart, BMagic_WeretigerStreakGrow};

    table[g_BMagicWeretigerActiveRing->mode]();
}

/* Start the magic064 ring at the active battler. */
/* func_801F04A0 */
MATCH static void BMagic_WeretigerStreakStart(void) {
    g_BMagicWeretigerActiveRing->angle = RANDOM_MASK(0xFFF);
    COORD_SET_INT(g_BMagicWeretigerActiveRing->inner, SELF(PartyMember)->param.timer);
    COORD_SET_INT(g_BMagicWeretigerActiveRing->outer, SELF(PartyMember)->param.timer);
    g_BMagicWeretigerActiveRing->inner_speed = 0x32000;
    g_BMagicWeretigerActiveRing->outer_speed = 0x19800;
    g_BMagicWeretigerActiveRing->x =
        BATTLE_ACTIVE_PARTY.screen_x.signed_value + g_BMagicWeretigerCenterOffsets[BATTLE_ACTIVE_PARTY.facing].x;
    g_BMagicWeretigerActiveRing->y =
        BATTLE_ACTIVE_PARTY.screen_y.signed_value + g_BMagicWeretigerCenterOffsets[BATTLE_ACTIVE_PARTY.facing].y;
    g_BMagicWeretigerActiveRing->mode += 1;
}

/* func_801F05A4 */
MATCH static void BMagic_WeretigerStreakGrow(void) {
    g_BMagicWeretigerActiveRing->inner.fixed += g_BMagicWeretigerActiveRing->inner_speed;
    g_BMagicWeretigerActiveRing->outer.fixed += g_BMagicWeretigerActiveRing->outer_speed;
    g_BMagicWeretigerActiveRing->inner_speed = g_BMagicWeretigerActiveRing->inner_speed * 5 / 4;
    g_BMagicWeretigerActiveRing->outer_speed = g_BMagicWeretigerActiveRing->outer_speed * 5 / 4;
    BMagic_WeretigerStreakDrawLine(
        g_BMagicWeretigerActiveRing->x +
            FIXED_MUL(rcos(g_BMagicWeretigerActiveRing->angle), COORD_INT(g_BMagicWeretigerActiveRing->inner)),
        g_BMagicWeretigerActiveRing->y +
            FIXED_MUL(rsin(g_BMagicWeretigerActiveRing->angle), COORD_INT(g_BMagicWeretigerActiveRing->inner)),
        g_BMagicWeretigerActiveRing->x +
            FIXED_MUL(rcos(g_BMagicWeretigerActiveRing->angle), COORD_INT(g_BMagicWeretigerActiveRing->outer)),
        g_BMagicWeretigerActiveRing->y +
            FIXED_MUL(rsin(g_BMagicWeretigerActiveRing->angle), COORD_INT(g_BMagicWeretigerActiveRing->outer)));
    BMagic_WeretigerStreakDrawLine(
        g_BMagicWeretigerActiveRing->x +
            FIXED_MUL(rcos(g_BMagicWeretigerActiveRing->angle + 1), COORD_INT(g_BMagicWeretigerActiveRing->inner)),
        g_BMagicWeretigerActiveRing->y +
            FIXED_MUL(rsin(g_BMagicWeretigerActiveRing->angle + 1), COORD_INT(g_BMagicWeretigerActiveRing->inner)),
        g_BMagicWeretigerActiveRing->x +
            FIXED_MUL(rcos(g_BMagicWeretigerActiveRing->angle + 1), COORD_INT(g_BMagicWeretigerActiveRing->outer)),
        g_BMagicWeretigerActiveRing->y +
            FIXED_MUL(rsin(g_BMagicWeretigerActiveRing->angle + 1), COORD_INT(g_BMagicWeretigerActiveRing->outer)));
    BMagic_WeretigerStreakDrawLine(
        g_BMagicWeretigerActiveRing->x +
            FIXED_MUL(rcos(g_BMagicWeretigerActiveRing->angle + 2), COORD_INT(g_BMagicWeretigerActiveRing->inner)),
        g_BMagicWeretigerActiveRing->y +
            FIXED_MUL(rsin(g_BMagicWeretigerActiveRing->angle + 2), COORD_INT(g_BMagicWeretigerActiveRing->inner)),
        g_BMagicWeretigerActiveRing->x +
            FIXED_MUL(rcos(g_BMagicWeretigerActiveRing->angle + 2), COORD_INT(g_BMagicWeretigerActiveRing->outer)),
        g_BMagicWeretigerActiveRing->y +
            FIXED_MUL(rsin(g_BMagicWeretigerActiveRing->angle + 2), COORD_INT(g_BMagicWeretigerActiveRing->outer)));
    BMagic_WeretigerStreakDrawLine(
        g_BMagicWeretigerActiveRing->x +
            FIXED_MUL(rcos(g_BMagicWeretigerActiveRing->angle + 3), COORD_INT(g_BMagicWeretigerActiveRing->inner)),
        g_BMagicWeretigerActiveRing->y +
            FIXED_MUL(rsin(g_BMagicWeretigerActiveRing->angle + 3), COORD_INT(g_BMagicWeretigerActiveRing->inner)),
        g_BMagicWeretigerActiveRing->x +
            FIXED_MUL(rcos(g_BMagicWeretigerActiveRing->angle + 3), COORD_INT(g_BMagicWeretigerActiveRing->outer)),
        g_BMagicWeretigerActiveRing->y +
            FIXED_MUL(rsin(g_BMagicWeretigerActiveRing->angle + 3), COORD_INT(g_BMagicWeretigerActiveRing->outer)));
    BMagic_WeretigerStreakDrawLine(
        g_BMagicWeretigerActiveRing->x +
            FIXED_MUL(rcos(g_BMagicWeretigerActiveRing->angle + 4), COORD_INT(g_BMagicWeretigerActiveRing->inner)),
        g_BMagicWeretigerActiveRing->y +
            FIXED_MUL(rsin(g_BMagicWeretigerActiveRing->angle + 4), COORD_INT(g_BMagicWeretigerActiveRing->inner)),
        g_BMagicWeretigerActiveRing->x +
            FIXED_MUL(rcos(g_BMagicWeretigerActiveRing->angle + 4), COORD_INT(g_BMagicWeretigerActiveRing->outer)),
        g_BMagicWeretigerActiveRing->y +
            FIXED_MUL(rsin(g_BMagicWeretigerActiveRing->angle + 4), COORD_INT(g_BMagicWeretigerActiveRing->outer)));
    if (COORD_INT(g_BMagicWeretigerActiveRing->outer) > 0x1C0) {
        g_BMagicWeretigerActiveRing->active = 0;
        g_BMagicWeretigerActiveRing->mode   = 0;
    }
}

/* func_801F0B8C */
MATCH static void BMagic_WeretigerStreakDrawLine(s16 x0, s16 y0, s16 x1, s16 y1) {
    LINE_G2* prim;

    prim = GFX_CURSOR(LINE_G2);
    SetLineG2(prim);
    setRGB0(prim, 240, 20, 120);
    setRGB1(prim, 0, 0, 0);
    setXY2(prim, x0, y0, x1, y1);
    PSX_SET_SEMI_TRANSPARENT(prim);
    GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(LINE_G2));
}

/* func_801F0C38 */
MATCH static void BMagic_WeretigerImageUpdate(void){
    BMAGIC_DISPATCH_STEPS_GRID_IF_ALIVE(BMagicWeretigerCopyStepHandlers, s_BMagicWeretigerImageStepHandlers)}

/* func_801F0CBC */
MATCH static void BMagic_WeretigerImagePlay(void) {
    Script_Request(SELF(PartyMember)->param.timer);
    do {
    } while (!(Script_AnimStepOnce() & BYTE_MASK));
    SELF(PartyMember)->header.step += 1;
}

/* func_801F0D14 */
MATCH static void BMagic_WeretigerImageNext(void) {
    SELF(PartyMember)->header.step += 1;
}

/* func_801F0D34 */
MATCH static void BMagic_WeretigerImageEnd(void) {
    GFX_PaletteFreeFadeTarget(g_Self);
    Effect_Reset();
}

/* func_801F0D64 */
MATCH static void BMagic_DispatchEffectStep(void) {
    SYS_DISPATCH_TASK(g_BMagicEffectModeHandlers, step, g_Self);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_ClearTimerNextStep.inc.c"

/* func_801F0DD8 */
MATCH void BMagic_WeretigerDimDown(void) {
    PartyMember* work;
    s8           counter;

    work            = SELF(PartyMember);
    counter         = work->arg.count - 1;
    work->arg.count = counter;
    if (counter == -6) {
        SELF(PartyMember)->header.step++;
    }
    Area_PaletteUpdateTint((s8)SELF(PartyMember)->arg.count);
}

/* func_801F0E50 */
MATCH void BMagic_WeretigerDimWaitOwner(void) {
    PartyMember* active;
    PartyMember* work;

    active = g_BattleEffectBattler;
    if (active->header.step == 10) {
        work              = SELF(PartyMember);
        work->header.step = work->header.step + 1;
    }
}

/* func_801F0E90 */
MATCH void BMagic_WeretigerDimUp(void) {
    EFFECT_DIM_UP();
}

/* func_801F0EEC */
MATCH static void BMagic_WeretigerDrawSprite(u32 sprite, s32 blend, s32 color) {
    SPRT* prim;
    /* FAKE: the task pointer must stay in v0 across the branch; an unpinned local lands in v1, and the best pure-C body is 0x14C against retail's 0x150. */
    FAKE_REG(PartyMember*, task, "v0");
    u16 tpage;

    tpage = GetTPage(TPAGE_DEPTH_15BIT, blend & BYTE_MASK, 832, 256);
    GFX_SET_DRAW_MODE(tpage);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 0, sizeof(DR_MODE));
    prim = GFX_CURSOR(SPRT);
    SetSprt(prim);
    setRGB0(prim, color, color, color);
    if ((sprite & BYTE_MASK) < 2) {
        task = SELF(PartyMember);
        setXY0(prim, task->screen_x.value - 32, task->screen_y.value - 64);
    } else {
        task = SELF(PartyMember);
        setXY0(prim, task->screen_x.value - 40, task->screen_y.value - 64);
    }
    setUV0(prim, g_BMagicWeretigerSpriteUVs[sprite & BYTE_MASK].x, g_BMagicWeretigerSpriteUVs[sprite & BYTE_MASK].y);
    setWH(prim, 80, 72);
    PSX_SET_SEMI_TRANSPARENT(prim);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 0, sizeof(SPRT));
}

/* Rebuild the field map view around the scroll target: clear the cell links, place the camera, stream the cell rows the remainder has passed and project every cell of the grid. */
/* func_801F103C */
MATCH static void BMagic_WeretigerRebuildMap(void) {
    AreaCell* cell;
    u16*      order;
    s32       row;
    s32       col;

    for (row = 0; row < DECOMP_WS_CELL_CAPACITY; row++) {
        for (col = 0; col < 2; col++) {
            g_AreaCellPrims[row][col].pad1 = 0;
            g_AreaCellPrims[row][col].pad2 = 0;
        }
    }
    g_AreaCameraX         = 0x7FFF - (g_AreaScrollTargetX >> 8);
    g_AreaCameraY         = 0x8000 - (g_AreaScrollTargetY >> 8);
    g_AreaTileOriginX     = FIX_INT(g_AreaScrollTargetX) - 24;
    g_AreaTileOriginY     = FIX_INT(g_AreaScrollTargetY) + 3;
    g_AreaCellPacketCount = 0;
    if (g_AreaMapBundle.scroll != 0) {
        g_AreaTileRemainderY = g_AreaMapBundle.scroll;
    } else {
        g_AreaTileRemainderY = -g_AreaCameraHeight * 2;
    }
    g_AreaTileRemainderX = 0;
    while ((s16)g_AreaTileRemainderY >= 0x200) {
        Area_CellLoadRowsNext();
        g_AreaTileRemainderY -= 0x200;
    }
    while ((s16)g_AreaTileRemainderY < -0x1FF) {
        Area_CellLoadRowsPrev();
        g_AreaTileRemainderY += 0x200;
    }
    g_AreaCameraSpeed         = 0;
    g_AreaCameraHeightDelta   = 0;
    g_AreaHeightOffsetEnabled = 0;
    g_AreaCameraRefreshCount  = 3;
    for (row = 0; row < AREA_CELL_GRID_ROWS; row++) {
        for (col = 0; col < 28; col++) {
            cell            = &g_AreaCells[row][col];
            cell->prim_slot = 0;
            BMagic_ProjectCell(row, col, cell);
        }
    }
    row   = DECOMP_WS_CELL_CAPACITY - 1;
    order = &g_AreaCellPrimFreeSlots[DECOMP_WS_CELL_CAPACITY - 1];
    for (; row >= 0; row--) {
        *order = row;
        order--;
    }
    g_AreaCellPrimFreeIndex = 1;
    g_AreaGridColCursor     = 0x1B;
    g_AreaGridRowCursor     = 0x37;
    Area_BundleApplyObjects();
    Area_BundleRunOpcodes();
}

/* Report the map cell the projected point lands on: out receives the cell, or zero when the probe leaves the map or hits an empty cell. */
/* func_801F12B8 */
MATCH static void BMagic_ProjectCell(s32 px, s32 py, AreaCell* out) {
    u8* buffer;
    s32 width;
    s32 x;
    s32 y;
    u16 value;

    x = g_AreaTileOriginX + (px + 1) / 2 + py;
    y = g_AreaTileOriginY + px / 2 - py;

    if (x > 0) {
        buffer = (u8*)AREA_MAP_BUNDLE;
        width  = buffer[0];
        if (x < width - 1) {
            if (y > 0) {
                if (y < g_AreaMapBundle.height - 1) {
                    value = *(AREA_MAP_GRID + x + y * width);
                    if (value != 0) {
                        out->tile_x = x;
                        out->tile_y = y;
                        return;
                    }
                }
            }
        }
    }
    out->tile_x = 0;
    out->tile_y = 0;
}

/* D_801EEC10 */
static const BMagicWeretigerStepHandlers s_BMagicWeretigerStepHandlers = {
    {BMagic_WeretigerPose, BMagic_WeretigerWaitPose, BMagic_WeretigerFocusActor, BMagic_WeretigerBurst,
     BMagic_DoNothing, BMagic_WeretigerCopyAlloc, BMagic_WeretigerFreeFadeTarget, BMagic_WeretigerIdle,
     BMagic_WeretigerLoadForm, BMagic_WeretigerFadeIn, BMagic_WeretigerWaitScript, BMagic_WeretigerReturn}
};

/* D_801EEC40 */
static const BMagicWeretigerChildStepHandlers s_BMagicWeretigerChildStepHandlers = {
    {BMagic_WeretigerCopyUpdate, BMagic_WeretigerBurstUpdate, BMagic_WeretigerImageUpdate, BMagic_DispatchEffectStep}
};

/* D_801EEC50 */
static const BMagicWeretigerCopyStepHandlers s_BMagicWeretigerCopyStepHandlers = {
    {BMagic_WeretigerNextStep, BMagic_WeretigerCopyDispatch, Effect_End}
};
/* D_801EEC5C */
static const BMagicWeretigerBurstStepHandlers s_BMagicWeretigerBurstStepHandlers = {
    {BMagic_WeretigerBurstStart, BMagic_WeretigerBurstSpawn, BMagic_WeretigerBurstGrow, BMagic_WeretigerBurstWaitOwner,
     BMagic_WeretigerBurstEnd}
};

/* D_801EEC70 */
static const BMagicWeretigerCopyStepHandlers s_BMagicWeretigerImageStepHandlers = {
    {BMagic_WeretigerImagePlay, BMagic_WeretigerImageNext, BMagic_WeretigerImageEnd}
};

/* D_801F138C */
Offset2S8 g_BMagicWeretigerCenterOffsets[BMAGIC_WERETIGER_FACING_COUNT] = {
    {0,  -24},
    {0,  -24},
    {4,  -20},
    {-4, -20}
};

/* D_801F1394 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {Effect_ClearTimerNextStep, BMagic_WeretigerDimDown,
                                                                 BMagic_WeretigerDimWaitOwner, BMagic_WeretigerDimUp};

/* D_801F13A4 */
Vec2U16 g_BMagicWeretigerSpriteUVs[BMAGIC_WERETIGER_SPRITE_U_V_COUNT] = {
    {0x0000, 0x0000},
    {0x0000, 0x0050},
    {0x0058, 0x0000},
    {0x0058, 0x0050}
};

/* D_801F13B4 */
Magic064Ring g_BMagicWeretigerRings[BMAGIC_WERETIGER_RING_COUNT] = {0};

/* D_801F28B4 */
Magic064Ring* g_BMagicWeretigerActiveRing = 0;
