#include "magic131_03.h"
#include "menu/save_data.h"

#define BMAGIC_KAISER_BREATH_MODE_COUNT        8
#define BMAGIC_KAISER_BREATH_DRAGON_STEP_COUNT 8
#define BMAGIC_KAISER_BREATH_FLASH_STEP_COUNT  5
#define BMAGIC_MAGIC131_MODE_COUNT             8

static const Callback s_BMagicKaiserBreathModeHandlers[BMAGIC_KAISER_BREATH_MODE_COUNT];
static PORT(const) Callback s_BMagicKaiserBreathDragonStepHandlers[BMAGIC_KAISER_BREATH_DRAGON_STEP_COUNT];
static PORT(const) Callback s_BMagicKaiserBreathFlashStepHandlers[BMAGIC_KAISER_BREATH_FLASH_STEP_COUNT];
static PORT(const) Callback s_BMagicKaiserBreathRingsStepHandlers[BMAGIC_KAISER_BREATH_RINGS_STEP_COUNT];
static void BMagic_KaiserBreathUpdateParticle(void);
static u8   BMagic_KaiserBreathAllocParticle(void);
static void BMagic_KaiserBreathDrawFlash(void);
static void BMagic_KaiserBreathDrawRings(void);
static void BMagic_KaiserBreathDrawBeam(void);
static void BMagic_KaiserBreathSetBeamMatrix(void);
static void BMagic_KaiserBreathProjectParticle(void);
static void BMagic_KaiserBreathDrawGlow(void);
static void BMagic_KaiserBreathFreeParticle(void);

/* func_801EEC24 */
MATCH static void BMagic_KaiserBreathUpdate(void) {
    Callback     handlers[BMAGIC_MAGIC131_MODE_COUNT];
    PartyMember* saved_battler;
    s32          tpage;
    u8           i;

    memcpy(handlers, s_BMagicKaiserBreathModeHandlers, sizeof(handlers));
    SYS_DISPATCH_BYTE(handlers, SELF(PartyMember)->header.mode);
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_FOREGROUND, tpage);
    for (i = 0; i < ARRAY_COUNT(g_BMagicKaiserBreathParticles); i++) {
        if (g_BMagicKaiserBreathParticles[i].header.flags & BMAGIC_EFFECT_IN_USE) {
            saved_battler                = g_BattleEffectBattler;
            g_BMagicKaiserBreathParticle = &g_BMagicKaiserBreathParticles[i];
            g_BattleEffectBattler        = g_BMagicKaiserBreathParticles[i].battler;
            BMagic_KaiserBreathUpdateParticle();
            g_BattleEffectBattler = saved_battler;
        }
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_FOREGROUND, tpage);
}

/* func_801EEDEC */
MATCH static void BMagic_KaiserBreathInit(void) {
    PartyMember* target;
    u16*         src;
    u16*         dest;
    u16          i;
    u32          slot;

    for (i = 0; i < ARRAY_COUNT(g_BMagicKaiserBreathParticles); i++) {
        g_BMagicKaiserBreathParticles[i].header.flags = 0;
        g_BMagicKaiserBreathParticles[i].header.mode  = 0;
        g_BMagicKaiserBreathParticles[i].header.step  = 0;
    }
    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    Battle_CenterCamera();
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 10;
    SELF(PartyMember)->timer       = 0;
    SELF(PartyMember)->header.mode += 1;
    slot   = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_KAISER_BREATH) & BYTE_MASK;
    target = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = BMAGIC_KAISER_BREATH_EFFECT_FLASH;
    g_BattleEffects[slot].target.party = target;
    SELF(PartyMember)->param.timer += 1;
    BMAGIC_BRIGHTEN_PALETTE_ROW(dest, src, i);
    g_GfxPalettePending = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x02));
}

/* Loads the archive of the current dragon form once the step timer runs out. */
/* func_801EEF64 */
MATCH static void BMagic_KaiserBreathLoadDragon(void) {
    u32 archive;
    u8  timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        switch (g_Battle.dragon_form) {
            case DRAGON_FORM_WILDFIRE:
            default:
                archive = EMI_SLOT_KAIZAR_N;
                break;
            case DRAGON_FORM_FAILURE_KAISER:
                archive = EMI_SLOT_KAIZAR_F;
                break;
            case DRAGON_FORM_BERSERK_KAISER:
                archive = EMI_SLOT_KAIZAR_D;
                break;
        }
        EMI_ArchiveLoad(archive);
        SELF(PartyMember)->header.mode += 1;
    }
}

/* func_801EF000 */
MATCH static void BMagic_KaiserBreathStartDragon(void) {
    u16          i;
    u32          slot;
    PartyMember* work;

    if (!EMI_IsReady()) {
        return;
    }
    g_Game.members[0].header.flags = 0;
    g_Game.members[1].header.flags = 0;
    g_Game.members[2].header.flags = 0;
    slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_KAISER_BREATH) & BYTE_MASK;
    work = SELF(PartyMember);
    g_BattleEffects[slot].pick.variant = 0x21;
    g_BattleEffects[slot].header.mode  = BMAGIC_KAISER_BREATH_EFFECT_DRAGON;
    g_BattleEffects[slot].arg.count    = 0x18;
    g_BattleEffects[slot].target.party = work;
    SELF(PartyMember)->param.timer += 1;
    for (i = 0; i < AREA_PALETTE_COLORS; i++) {
        g_AreaPaletteCopy[AREA_PALETTE_BMAGIC_ROW][i] = g_AreaPaletteArena[AREA_PALETTE_BMAGIC_ROW][i];
    }
    g_GfxPalettePending = 1;
    SELF(PartyMember)->header.mode += 1;
}

/* func_801EF110 */
MATCH static void BMagic_KaiserBreathWaitDragon(void) {
    PartyMember* work;
    u32          slot;

    if (SELF(PartyMember)->param.timer == 0) {
        slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_KAISER_BREATH) & BYTE_MASK;
        work = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = BMAGIC_KAISER_BREATH_EFFECT_FLASH;
        g_BattleEffects[slot].target.party = work;
        SELF(PartyMember)->param.timer++;
        SELF(PartyMember)->arg.count = 10;
        SELF(PartyMember)->header.mode++;
    }
}

/* func_801EF1C0 */
MATCH static void BMagic_KaiserBreathLoadCharacter(void) {
    u8 count;
    u8 found;
    u8 i;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    found                        = 0;
    if (count != 0) {
        return;
    }
    for (i = 0; i < g_Game.party_size; i++) {
        if (g_Game.members[i].chr.character_id == CHAR_ID_REI &&
            (g_Game.members[i].u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM_QUEUED)) {
            found = 1;
        }
    }
    if (found) {
        if (g_SaveData.emi_loaded_character_index == 7) {
            EMI_ArchiveLoad((g_Battle.scroll_dir & 0x2) ? EMI_SLOT_BRTU247 : EMI_SLOT_BRTD247);
        }
        if (g_SaveData.emi_loaded_character_index == 0xD) {
            EMI_ArchiveLoad((g_Battle.scroll_dir & 0x2) ? EMI_SLOT_BRTU457 : EMI_SLOT_BRTD457);
        }
        if (g_SaveData.emi_loaded_character_index == 0xE) {
            EMI_ArchiveLoad((g_Battle.scroll_dir & 0x2) ? EMI_SLOT_BRTU467 : EMI_SLOT_BRTD467);
        }
        if (g_SaveData.emi_loaded_character_index == 0xF) {
            if (g_Battle.scroll_dir & 0x2) {
                EMI_ArchiveLoad(EMI_SLOT_BRTU478);
            } else {
                EMI_ArchiveLoad(EMI_SLOT_BRTD478);
            }
        }
    } else {
        if (g_Battle.scroll_dir & 0x2) {
            EMI_ArchiveLoadFamily(g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK, EMI_FAMILY_BPLU);
        } else {
            EMI_ArchiveLoadFamily(g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK, EMI_FAMILY_BPLD);
        }
    }
    SELF(PartyMember)->header.mode += 1;
}

/* func_801EF3D0 */
MATCH static void BMagic_KaiserBreathLoadCharacterForm(void) {
    if (!EMI_IsReady()) {
        return;
    }
    if (g_Battle.scroll_dir & 0x2) {
        EMI_ArchiveLoad(g_BattleDragonArchives[g_Battle.dragon_form][1][g_SaveData.emi_loaded_character_index]);
    } else {
        EMI_ArchiveLoad(g_BattleDragonArchives[g_Battle.dragon_form][0][g_SaveData.emi_loaded_character_index]);
    }
    SELF(PartyMember)->header.mode += 1;
}

/* func_801EF488 */
MATCH static void BMagic_KaiserBreathShowParty(void) {
    PartyMember* prev;
    PartyMember* battler;
    s32          i;
    s32          slot;

    if (EMI_IsReady() != 0) {
        i = 0;
        if (g_Game.party_size != 0) {
            do {
                slot                              = i & BYTE_MASK;
                g_Game.members[slot].header.flags = ACTOR_FLAG_IN_USE;
                prev                              = SELF(PartyMember);
                battler                           = &g_Game.members[slot];
                SELF_SET(battler);
                Script_Select((battler->facing + 4) & BYTE_MASK);
                if (g_Game.members[slot].chr.status & (STATUS_LOW_HP | STATUS_POISONED)) {
                    Script_Select((SELF(PartyMember)->facing + 0x18) & BYTE_MASK);
                }
                if (g_Game.members[slot].chr.status & STATUS_EGG) {
                    Script_Select((SELF(PartyMember)->facing + 0x30) & BYTE_MASK);
                }
                if (Battle_SlotIsBlocked(slot) & BYTE_MASK) {
                    Script_Select((SELF(PartyMember)->facing + 0x1C) & BYTE_MASK);
                }
                i++;
                SELF_SET(prev);
            } while ((u32)(i & BYTE_MASK) < g_PartySize);
        }
        SELF(PartyMember)->header.mode++;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StartOnZeroTick.inc.c"

/* func_801EF668 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* Runs the effect step with g_Scripts on the character sprites, then cycles nine colours of the battle magic palette row every fourth frame. */
/* func_801EF6AC */
MATCH static void BMagic_KaiserBreathUpdateDragon(void) {
    u16* dest;
    u16* src;
    u8   i;

    g_Scripts = CHARACTER_SPRITES_BASE;
    SYS_DISPATCH_BYTE(s_BMagicKaiserBreathDragonStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        Area_AddGridActor();
        if ((g_FrameCount & 3) == 0) {
            i    = 0;
            dest = g_AreaPaletteCopy[AREA_PALETTE_BMAGIC_ROW];
            src  = g_AreaPaletteArena[AREA_PALETTE_BMAGIC_ROW];
            for (; i < 9; i++) {
                dest[i + 0x21] = src[SELF(PartyMember)->pick.variant + i] | PSX_COLOR_STP_BIT;
            }
            g_GfxPalettePending = 1;
            SELF(PartyMember)->pick.variant += 9;
            if (SELF(PartyMember)->pick.variant >= 0x7B) {
                SELF(PartyMember)->pick.variant = 0x21;
            }
        }
    }
    g_Scripts = AREA_SCRIPT_TABLE;
}

/* func_801EF7FC */
MATCH static void BMagic_KaiserBreathDragonStart(void) {
    PartyMember* member;
    PartyMember* task;
    PartyMember* actor;
    u8           count;
    u8           i;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (count != 0) {
        return;
    }
    if (g_Battle.scroll_dir == 0 || g_Battle.scroll_dir == 3) {
        SELF(PartyMember)->screen_x.value = 0x3D;
        SELF(PartyMember)->screen_y.value = 0x46;
        SELF(PartyMember)->vars[0]        = -4;
        SELF(PartyMember)->vars[1]        = -4;
        SELF(PartyMember)->vars[3]        = -1;
        SELF(PartyMember)->vars[4]        = -1;
        SELF(PartyMember)->mirror         = 1;
    } else {
        SELF(PartyMember)->screen_x.value = 0x103;
        SELF(PartyMember)->screen_y.value = 0x46;
        SELF(PartyMember)->vars[0]        = 4;
        SELF(PartyMember)->vars[1]        = -4;
        SELF(PartyMember)->vars[3]        = 1;
        SELF(PartyMember)->vars[4]        = -1;
        SELF(PartyMember)->mirror         = 0;
    }
    member = SELF(PartyMember);
    for (i = 0; i < 16; i++) {
        member->vars[0] += member->vars[3];
        member->vars[1] += member->vars[4];
        member->screen_x.value += member->vars[0];
        member->screen_y.value += member->vars[1];
    }
    task                            = SELF(PartyMember);
    task->vars[0]                   = ~task->vars[0] + 1;
    task->sheet_page                = 5;
    task->vars[1]                   = ~task->vars[1] + 1;
    SELF(PartyMember)->sheet_row    = 0;
    SELF(PartyMember)->clut_select  = 2;
    SELF(PartyMember)->palette_8bit = 1;
    SELF(PartyMember)->active_flags = 0x80;
    actor                           = SELF(PartyMember);
    actor->scale_flag               = 0;
    actor->scale.x                  = 0x10000;
    actor->scale.y                  = 0x10000;
    SELF(PartyMember)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    SELF(PartyMember)->tint.rgb.flags       = 0;
    SELF(PartyMember)->tint.rgb.r           = 0;
    SELF(PartyMember)->tint.rgb.g           = 0;
    SELF(PartyMember)->tint.rgb.b           = 0;
    SELF(PartyMember)->draw_layer           = 2;
    SELF(PartyMember)->script_section.value = 0;
    SELF(PartyMember)->rotation             = 0;
    Script_Select(0);
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x01));
    SELF(PartyMember)->arg.count = 0x10;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EFA68 */
MATCH static void BMagic_KaiserBreathDragonFlyIn(void) {
    u8 count;

    SELF(PartyMember)->screen_x.value += SELF(PartyMember)->vars[0];
    SELF(PartyMember)->screen_y.value += SELF(PartyMember)->vars[1];
    SELF(PartyMember)->vars[0] += SELF(PartyMember)->vars[3];
    SELF(PartyMember)->vars[1] += SELF(PartyMember)->vars[4];
    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (count & BYTE_MASK) {
        return;
    }
    if (g_Battle.scroll_dir == 0 || g_Battle.scroll_dir == 3) {
        SELF(PartyMember)->vars[0] = 4;
        SELF(PartyMember)->vars[1] = 4;
        SELF(PartyMember)->vars[3] = -1;
        SELF(PartyMember)->vars[4] = -1;
    } else {
        SELF(PartyMember)->vars[0] = -4;
        SELF(PartyMember)->vars[1] = 4;
        SELF(PartyMember)->vars[3] = 1;
        SELF(PartyMember)->vars[4] = -1;
    }
    SELF(PartyMember)->arg.count = 6;
    SELF(PartyMember)->header.step++;
}

/* func_801EFB64 */
MATCH static void BMagic_KaiserBreathDragonSettle(void) {
    PartyMember* member = SELF(PartyMember);
    u8           timer  = member->arg.count - 1;
    member->vars[0] += member->vars[3];
    member->arg.count = timer;
    member->vars[1] += member->vars[4];
    member->screen_x.value += member->vars[0];
    member->screen_y.value += member->vars[1];
    if (timer == 0) {
        SELF(PartyMember)->arg.count = 0x24;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EFBF8 */
MATCH static void BMagic_KaiserBreathDragonHover(void) {
    u8 count;

    Script_AnimStepLoop();
    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        Script_Select(1U);
        SELF(PartyMember)->arg.count = 0x29;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EFC74 */
MATCH static void BMagic_KaiserBreathDragonBreathe(void) {
    PartyMember* battler;
    PartyMember* ring_battler;
    PartyMember* spark_battler;
    u8           i;
    u8           slot;
    u8           timer;

    Script_AnimStepOnce();
    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer != 0) {
        return;
    }
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x00));
    Battle_ApplyDamageFlags(g_Battle.target_selector, 16);
    slot    = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_KAISER_BREATH) & BYTE_MASK;
    battler = g_BattleEffectBattler;
    g_BattleEffects[slot].header.mode  = BMAGIC_KAISER_BREATH_EFFECT_RINGS;
    g_BattleEffects[slot].target.party = battler;
    g_BattleEffectBattler->param.timer += 1;
    slot    = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_KAISER_BREATH) & BYTE_MASK;
    battler = g_BattleEffectBattler;
    g_BattleEffects[slot].header.mode  = BMAGIC_KAISER_BREATH_EFFECT_BEAM;
    g_BattleEffects[slot].target.party = battler;
    g_BattleEffectBattler->param.timer += 1;
    for (i = 0; i < BMAGIC_KAISER_BREATH_ORB_COUNT; i++) {
        slot = BMagic_KaiserBreathAllocParticle();
        if (slot == GAME_NONE) {
            continue;
        }
        ring_battler                                    = g_BattleEffectBattler;
        g_BMagicKaiserBreathParticles[slot].header.mode = BMAGIC_KAISER_BREATH_PARTICLE_ORB;
        g_BMagicKaiserBreathParticles[slot].header.step = 0;
        g_BMagicKaiserBreathParticles[slot].index       = i;
        g_BMagicKaiserBreathParticles[slot].battler     = ring_battler;
        g_BattleEffectBattler->param.timer += 1;
    }
    for (i = 0; i < BMAGIC_KAISER_BREATH_SPARK_COUNT; i++) {
        slot = BMagic_KaiserBreathAllocParticle();
        if (slot == GAME_NONE) {
            continue;
        }
        spark_battler                                   = g_BattleEffectBattler;
        g_BMagicKaiserBreathParticles[slot].header.mode = BMAGIC_KAISER_BREATH_PARTICLE_SPARK;
        g_BMagicKaiserBreathParticles[slot].header.step = 0;
        g_BMagicKaiserBreathParticles[slot].index       = i;
        g_BMagicKaiserBreathParticles[slot].battler     = spark_battler;
        g_BMagicKaiserBreathParticles[slot].delay_timer = (i < 16) ? ((i & 0xF) >> 1) + 1 : (i & 0xF) + 1;
        g_BattleEffectBattler->param.timer += 1;
    }
    SELF(PartyMember)->header.step++;
}

/* func_801EFEF0 */
MATCH static void BMagic_KaiserBreathDragonBreatheEnd(void) {
    if (Script_AnimStepOnce() != 0u) {
        SELF(PartyMember)->arg.count   = 0xF;
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    }
}

/* func_801EFF48 */
MATCH static void BMagic_KaiserBreathDragonLeave(void) {
    u32 direction;
    u8  timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        Battle_MarkDamaged(g_Battle.target_selector);
        direction = LOBU(g_Battle.scroll_dir);
        if (direction == 0 || direction == 3) {
            SELF(PartyMember)->vars[0] = 8;
            SELF(PartyMember)->vars[1] = -1;
            SELF(PartyMember)->vars[3] = 1;
            SELF(PartyMember)->vars[4] = -1;
        } else {
            SELF(PartyMember)->vars[0] = -8;
            SELF(PartyMember)->vars[1] = -1;
            SELF(PartyMember)->vars[3] = -1;
            SELF(PartyMember)->vars[4] = -1;
        }
        SELF(PartyMember)->arg.count = 0;
        SELF(PartyMember)->timer     = 30;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F0034 */
MATCH static void BMagic_KaiserBreathDragonEnd(void) {
    u8           timer;
    u8           count;
    PartyMember* member;

    if (g_FrameCount & 0x1) {
        count = SELF(PartyMember)->arg.count;
        if (count < 8U) {
            SELF(PartyMember)->arg.count = count + 1;
            SELF(PartyMember)->vars[1] += SELF(PartyMember)->vars[4];
        }
    }
    member        = SELF(PartyMember);
    timer         = member->timer - 1;
    member->timer = timer;
    member->screen_x.value += member->vars[0];
    member->screen_y.value += member->vars[1];
    if (!(timer & BYTE_MASK)) {
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

/* func_801F0100 */
MATCH static void BMagic_KaiserBreathUpdateFlash(void){
    BMAGIC_DISPATCH_AND_CALL_RUNNING(s_BMagicKaiserBreathFlashStepHandlers, BMagic_KaiserBreathDrawFlash)}
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_ClearTimerNextStep.inc.c"

#include "overlays/bmagic/shared/Effect_CountUpByTwoAndStep.inc.c"

/* func_801F01F8 */
MATCH static void BMagic_KaiserBreathFlashHold(void) {
    if ((g_BattleEffectBattler->arg.count == 0) && (EMI_IsReady() != 0)) {
        SELF(PartyMember)->timer = 8;
        SELF(PartyMember)->header.step += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountDownAndStep.inc.c"

#include "overlays/bmagic/shared/Effect_TickOnTimerZero.inc.c"

#include "overlays/bmagic/shared/Effect_DrawFullScreenQuad.inc.c"

/* func_801F030C */
MATCH static void BMagic_KaiserBreathDrawFlash(void) {
    POLY_F4* prim;
    s32      shade;
    s32      tpage;

    EFFECT_DRAW_FULL_SCREEN_QUAD(BMAGIC_LAYER_FOREGROUND);
}

/* func_801F0438 */
MATCH static void BMagic_KaiserBreathRunRings(void) {
    BMAGIC_DISPATCH_AND_DRAW(s_BMagicKaiserBreathRingsStepHandlers, BMagic_KaiserBreathDrawRings);
}

/* func_801F04C0 */
MATCH static void BMagic_KaiserBreathRingsStart(void) {
    PartyMember* work;
    PartyMember* active;
    s32          x;
    s32          z;

    work                           = SELF(PartyMember);
    x                              = g_AreaScrollTargetCoordX.fixed;
    active                         = g_BattleEffectBattler;
    work->pos.x.fixed              = x;
    work->pos.y.fixed              = g_AreaScrollTargetCoordY.fixed;
    z                              = active->pos.z.fixed;
    work->tint.rgb.r               = 16;
    work->pos.z.fixed              = z;
    SELF(PartyMember)->arg.count   = 32;
    SELF(PartyMember)->timer       = 8;
    SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
}

/* func_801F053C */
MATCH static void BMagic_KaiserBreathRingsGrow(void) {
    EFFECT_ADVANCE_AT_COUNT(4, 0x40);
}

/* func_801F058C */
MATCH void BMagic_KaiserBreathRingsEnd(void) {
    PartyMember* work;
    PartyMember* active;
    s8           count;

    work = SELF(PartyMember);
    work->arg.count += 2;
    work             = SELF(PartyMember);
    count            = work->tint.rgb.r - 4;
    work->tint.rgb.r = count;
    if (count == 0) {
        active = g_BattleEffectBattler;
        active->param.timer--;
        Effect_Reset();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* Draws the effect as 8 rings of 16 textured quads around the party member. */
/* func_801F06B4 */
MATCH static void BMagic_KaiserBreathDrawRings(void) {
    POLY_FT4* poly;
    s32       depth;
    s32       flag;
    s32       tpage;
    u8        ring;
    u8        i;
    s16       angle;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_EFFECT, tpage);

    g_ScratchPad.cells.halves[4] = (s8)SELF(PartyMember)->tint.rgb.r * 8;
    g_ScratchPad.cells.halves[5] = (s8)SELF(PartyMember)->tint.rgb.r * 8;
    g_ScratchPad.cells.halves[6] = (s8)SELF(PartyMember)->tint.rgb.r * 8;
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->timer * 16;
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->arg.count * 16;
    g_ScratchPadVectors[1].vz    = -FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]);
    for (ring = 1; ring < 9; ring++) {
        g_ScratchPad.cells.halves[2] = g_ScratchPad.cells.halves[1];
        g_ScratchPad.cells.halves[1] = g_ScratchPad.cells.halves[2] - 0x40;
        g_ScratchPadVectors[3].vx    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[2]);
        g_ScratchPadVectors[3].vy    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[2]);
        g_ScratchPadVectors[2].vz    = g_ScratchPadVectors[1].vz;
        g_ScratchPadVectors[3].vz    = g_ScratchPadVectors[1].vz;
        g_ScratchPadVectors[1].vx    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[1]);
        g_ScratchPadVectors[1].vy    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[1]);
        g_ScratchPadVectors[0].vz    = -FIXED_MUL(rsin(ring << 8), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vz    = g_ScratchPadVectors[0].vz;
        for (i = 1; i < 17; i++) {
            angle = i;
            angle &= 0xF;
            g_ScratchPad.cells.halves[3] = angle << 8;
            g_ScratchPadVectors[0].vx    = g_ScratchPadVectors[1].vx;
            g_ScratchPadVectors[0].vy    = g_ScratchPadVectors[1].vy;
            g_ScratchPadVectors[1].vx    = FIXED_MUL(rsin(angle << 8), g_ScratchPad.cells.halves[1]);
            g_ScratchPadVectors[1].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[3]), g_ScratchPad.cells.halves[1]);
            g_ScratchPadVectors[2].vx    = g_ScratchPadVectors[3].vx;
            g_ScratchPadVectors[2].vy    = g_ScratchPadVectors[3].vy;
            g_ScratchPadVectors[3].vx    = FIXED_MUL(rsin(g_ScratchPad.cells.halves[3]), g_ScratchPad.cells.halves[2]);
            g_ScratchPadVectors[3].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[3]), g_ScratchPad.cells.halves[2]);
            poly                         = GFX_CURSOR(POLY_FT4);
            SetPolyFT4(poly);
            PSX_SET_SEMI_TRANSPARENT(poly);
            poly->tpage = GetTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 0x340, 0x100);
            poly->clut  = GetClut(0, 0x1FA);
            setUV4(poly, ((i & 1) + (ring - 1) / 4 * 2) << 6, g_BMagicRingUvRows[ring - 1],
                   (((i & 1) + (ring - 1) / 4 * 2) << 6) + 0x3F, g_BMagicRingUvRows[ring - 1],
                   ((i & 1) + (ring - 1) / 4 * 2) << 6, g_BMagicRingUvRows[ring + 7] - 1 + g_BMagicRingUvRows[ring - 1],
                   (((i & 1) + (ring - 1) / 4 * 2) << 6) + 0x3F,
                   g_BMagicRingUvRows[ring + 7] - 1 + g_BMagicRingUvRows[ring - 1]);
            RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                          &g_ScratchPadVectors[3], (s32*)&poly->x0, (s32*)&poly->x1, (s32*)&poly->x2, (s32*)&poly->x3,
                          &depth, &flag);
            setRGB0(poly, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
            if ((u8)(i - 10) >= 2) {
                GFX_AddPrim(GFX_LAYER_EFFECT, sizeof(POLY_FT4));
            }
        }
    }
}

/* func_801F0B44 */
MATCH static void BMagic_KaiserBreathRunBeam(void) {
    BMAGIC_DISPATCH_AND_DRAW_IN_OWN_MATRIX(g_BMagicKaiserBreathBeamStepHandlers, BMagic_KaiserBreathSetBeamMatrix,
                                           BMagic_KaiserBreathDrawBeam);
}

/* func_801F0BCC */
MATCH void BMagic_KaiserBreathBeamStart(void) {
    PartyMember* member;
    PartyMember* source;

    member                       = SELF(PartyMember);
    source                       = g_BattleEffectBattler;
    member->pos.x.fixed          = g_AreaScrollTargetCoordX.fixed;
    member->pos.y.fixed          = g_AreaScrollTargetCoordY.fixed;
    member->pos.z.fixed          = source->pos.z.fixed;
    member->vars[2]              = 0x40;
    member->param.timer          = 0;
    SELF(PartyMember)->arg.count = 0x10;
    SELF(PartyMember)->timer     = 1;
    SELF(PartyMember)->header.step++;
}

/* func_801F0C4C */
MATCH void BMagic_KaiserBreathBeamGrow(void) {
    s32 radius;

    radius                     = SELF(PartyMember)->vars[2] + 0x20;
    SELF(PartyMember)->vars[2] = radius;
    if (radius == 0x200) {
        SELF(PartyMember)->param.timer = 1;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F0C98 */
MATCH static void BMagic_KaiserBreathBeamHold(void) {
    BMAGIC_COUNT_DOWN_AND_STEP();
}

/* func_801F0CE4 */
MATCH void BMagic_KaiserBreathBeamEnd(void) {
    PartyMember* member = SELF(PartyMember);
    u8           timer;

    member->vars[2] += 0x10;

    timer             = member->arg.count - 2;
    member->arg.count = timer;
    if (timer == 0) {
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

/* func_801F0D44 */
MATCH static void BMagic_KaiserBreathSetBeamMatrix(void) {
    SVECTOR pos;
    SVECTOR rot;
    MATRIX  matrix;
    s32     flags;

    BMAGIC_SET_ACTOR_MATRIX();
}

/* func_801F0DF4 */
MATCH static void BMagic_KaiserBreathDrawBeam(void) {
    POLY_FT4* prim;
    s32       depth;
    s32       flag;
    s32       i;
    s32       tpage;
    s32       u;

    tpage = getTPage(TPAGE_DEPTH_4BIT, SELF(PartyMember)->param.timer, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_OVER_BATTLERS, tpage);
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->vars[2];
    g_ScratchPad.cells.halves[4] = SELF(PartyMember)->arg.count << 3;
    g_ScratchPad.cells.halves[5] = SELF(PartyMember)->arg.count << 3;
    g_ScratchPad.cells.halves[6] = SELF(PartyMember)->arg.count << 3;
    g_ScratchPadVectors[1].vx    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[1].vy    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]);
    for (i = 1; i <= 16; i++) {
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[0].vz = -1024;
        g_ScratchPadVectors[2].vx = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[2].vy = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[2].vz = 0;
        g_ScratchPadVectors[1].vx = FIXED_MUL(rsin(i << 8), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vy = FIXED_MUL(rcos(i << 8), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vz = -1024;
        g_ScratchPadVectors[3].vx = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[3].vy = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[3].vz = 0;
        prim                      = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetSemiTrans(prim, SELF(PartyMember)->param.timer);
        prim->tpage = GetTPage(TPAGE_DEPTH_8BIT, SELF(PartyMember)->param.timer, 832, 256);
        prim->clut  = GetClut(0, 506);
        u           = (i & 1) << 6;
        setUV4(prim, u, 0, u + 63, 0, u, 191, u + 63, 191);
        setRGB0(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        if (i < 7 || i > 14) {
            GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(POLY_FT4));
        }
    }
}

/* func_801F10F4 */
MATCH static void BMagic_KaiserBreathUpdateParticle(void) {
    SYS_DISPATCH_TASK(g_BMagicKaiserBreathParticleModeHandlers, mode, g_BMagicKaiserBreathParticle);
}

/* func_801F1138 */
MATCH void BMagic_KaiserBreathUpdateOrb(void) {
    SYS_DISPATCH_BYTE(g_BMagicKaiserBreathOrbStepHandlers, g_BMagicKaiserBreathParticle->header.step);
    if (g_BMagicKaiserBreathParticle->header.flags != 0 && g_BMagicKaiserBreathParticle->header.step != 0) {
        BMagic_KaiserBreathProjectParticle();
        BMagic_KaiserBreathDrawGlow();
    }
}

/* func_801F11B8 */
MATCH void BMagic_KaiserBreathOrbStart(void) {
    s16* angle_cell;
    s32  z;
    u8   phase;

    phase                                     = g_BMagicKaiserBreathOrbPhases[g_BMagicKaiserBreathParticle->index];
    angle_cell                                = &g_ScratchPad.cells.halves[3];
    *angle_cell                               = phase << 7;
    g_BMagicKaiserBreathParticle->pos.x.fixed = g_AreaScrollTargetX + ((rsin(phase << 7) << 6) >> 3);
    g_BMagicKaiserBreathParticle->pos.y.fixed = g_AreaScrollTargetY + ((rcos(*angle_cell) << 6) >> 3);
    z                                         = g_BattleEffectBattler->pos.z.fixed;
    g_BMagicKaiserBreathParticle->pos.z.fixed = z;
    g_BMagicKaiserBreathParticle->phase_0C    = 0x40;
    g_BMagicKaiserBreathParticle->timer_05    = 16;
    g_BMagicKaiserBreathParticle->radius      = 20;
    g_BMagicKaiserBreathParticle->header.step++;
}

/* func_801F12A0 */
MATCH void BMagic_KaiserBreathOrbGrow(void) {
    s16* angle_cell;
    u8   phase;

    MAGIC131_ORBIT_GROW(g_BMagicKaiserBreathOrbPhases, 7);
}

/* func_801F13A4 */
MATCH void BMagic_KaiserBreathOrbEnd(void) {
    s16* angle_cell;
    u8   phase;
    u8   timer;

    MAGIC131_ORBIT_CLOSE(g_BMagicKaiserBreathOrbPhases, 7);
}

/* func_801F14A0 */
MATCH void BMagic_KaiserBreathUpdateSpark(void) {
    s16 timer;

    SYS_DISPATCH_BYTE(g_BMagicKaiserBreathSparkStepHandlers, g_BMagicKaiserBreathParticle->header.step);
    timer = g_BMagicKaiserBreathParticle->delay_timer;
    if (timer != 0) {
        g_BMagicKaiserBreathParticle->delay_timer = timer - 1;
        return;
    }
    if (g_BMagicKaiserBreathParticle->header.flags != 0 && g_BMagicKaiserBreathParticle->header.step != 0) {
        BMagic_KaiserBreathProjectParticle();
        BMagic_KaiserBreathDrawGlow();
    }
}

/* func_801F153C */
MATCH void BMagic_KaiserBreathSparkStart(void) {
    s16* angle_cell;
    u8   phase;

    phase                                     = g_BMagicKaiserBreathSparkPhases[g_BMagicKaiserBreathParticle->index];
    angle_cell                                = &g_ScratchPad.cells.halves[3];
    *angle_cell                               = phase << 6;
    g_BMagicKaiserBreathParticle->pos.x.fixed = g_AreaScrollTargetX + ((rsin(phase << 6) << 6) >> 3);
    g_BMagicKaiserBreathParticle->pos.y.fixed = g_AreaScrollTargetY + ((rcos(*angle_cell) << 6) >> 3);
    g_BMagicKaiserBreathParticle->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed;
    COORD_INT(g_BMagicKaiserBreathParticle->pos.z) +=
        g_BMagicKaiserBreathSparkDepths[g_BMagicKaiserBreathParticle->index] << 6;
    g_BMagicKaiserBreathParticle->phase_0C = 0x40;
    g_BMagicKaiserBreathParticle->timer_05 = 16;
    g_BMagicKaiserBreathParticle->radius   = 8;
    g_BMagicKaiserBreathParticle->header.step += 1;
}

/* func_801F1644 */
MATCH void BMagic_KaiserBreathSparkGrow(void) {
    s16* angle_cell;
    u8   phase;

    MAGIC131_ORBIT_GROW(g_BMagicKaiserBreathSparkPhases, 6);
}

/* func_801F1748 */
MATCH void BMagic_KaiserBreathSparkEnd(void) {
    s16* angle_cell;
    u8   phase;
    u8   timer;

    MAGIC131_ORBIT_CLOSE(g_BMagicKaiserBreathSparkPhases, 6);
}

/* func_801F1844 */
MATCH static void BMagic_KaiserBreathDrawGlow(void) {
    POLY_G3* prim;
    s32      shade;
    u8       i;

    g_ScratchPad.cells.halves[0] = g_BMagicKaiserBreathParticle->radius + RANDOM_MASK(3);
    if (g_BMagicKaiserBreathParticle->header.mode != 0) {
        shade = (RANDOM_MASK(3) + 4) * g_BMagicKaiserBreathParticle->timer_05;
    } else {
        shade = g_BMagicKaiserBreathParticle->timer_05 * 14;
    }
    g_ScratchPad.cells.halves[6] = g_BMagicKaiserBreathParticle->screen_x;
    g_ScratchPad.cells.halves[7] = g_BMagicKaiserBreathParticle->screen_y;
    for (i = 0; i < 8; i++) {
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY0(prim, g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[7]);
        g_ScratchPad.cells.halves[3] = (i << 9) & ANGLE_MASK;
        prim->x1 =
            g_ScratchPad.cells.halves[6] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[3]), g_ScratchPad.cells.halves[0]);
        prim->y1 =
            g_ScratchPad.cells.halves[7] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[3]), g_ScratchPad.cells.halves[0]);
        g_ScratchPad.cells.halves[3] = ((i + 1) << 9) & ANGLE_MASK;
        prim->x2 =
            g_ScratchPad.cells.halves[6] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[3]), g_ScratchPad.cells.halves[0]);
        prim->y2 =
            g_ScratchPad.cells.halves[7] + FIXED_MUL(rcos(g_ScratchPad.cells.halves[3]), g_ScratchPad.cells.halves[0]);
        setRGB0(prim, shade, shade, shade);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, 1, 1, 1);
        GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(POLY_G3));
    }
}

/* func_801F1A58 */
MATCH static u8 BMagic_KaiserBreathAllocParticle(void) {
    u8 i;

    for (i = 0; i < BMAGIC_KAISER_BREATH_PARTICLE_COUNT; i++) {
        if (!(g_BMagicKaiserBreathParticles[i].header.flags & BMAGIC_EFFECT_IN_USE)) {
            g_BMagicKaiserBreathParticles[i].header.flags |= BMAGIC_EFFECT_IN_USE;
            return i;
        }
    }
    return GAME_NONE;
}

/* func_801F1AC4 */
MATCH static void BMagic_KaiserBreathFreeParticle(void) {
    g_BMagicKaiserBreathParticle->header.flags = 0;
    g_BMagicKaiserBreathParticle->header.mode  = 0;
    g_BMagicKaiserBreathParticle->header.step  = 0;
    g_BMagicKaiserBreathParticle->color_index  = 0;
    g_BMagicKaiserBreathParticle->sparkle_type = 0;
}

/* func_801F1B14 */
MATCH static void BMagic_KaiserBreathProjectParticle(void) {
    BMagicEffect* work;
    s16           vec[QUAD_VERTEX_COUNT];
    TILE_1*       prim;

    work   = g_BMagicKaiserBreathParticle;
    vec[0] = (work->pos.x.fixed >> 9) - AREA_CELL_ORIGIN;
    prim   = GFX_CURSOR(TILE_1);
    vec[1] = (work->pos.y.fixed >> 9) - AREA_CELL_ORIGIN;
    vec[2] = -(COORD_INT(work->pos.z) / 2);
    SetTile1(prim);
    RotTransPers((SVECTOR*)vec, (s32*)&prim->x0, (s32*)vec, (s32*)&vec[2]);
    g_BMagicKaiserBreathParticle->screen_x = prim->x0;
    g_BMagicKaiserBreathParticle->screen_y = prim->y0;
}

/* D_801EEC04 */
static const Callback s_BMagicKaiserBreathModeHandlers[BMAGIC_KAISER_BREATH_MODE_COUNT] = {
    BMagic_KaiserBreathInit,          BMagic_KaiserBreathLoadDragon,
    BMagic_KaiserBreathStartDragon,   BMagic_KaiserBreathWaitDragon,
    BMagic_KaiserBreathLoadCharacter, BMagic_KaiserBreathLoadCharacterForm,
    BMagic_KaiserBreathShowParty,     Effect_StartOnZeroTick};

/* D_801F1BC4 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {
    BMagic_KaiserBreathUpdateDragon, BMagic_KaiserBreathUpdateFlash, BMagic_KaiserBreathRunRings,
    BMagic_KaiserBreathRunBeam};

/* D_801F1BD4 */
static PORT(const) Callback s_BMagicKaiserBreathDragonStepHandlers[BMAGIC_KAISER_BREATH_DRAGON_STEP_COUNT] = {
    BMagic_KaiserBreathDragonStart, BMagic_KaiserBreathDragonFlyIn,   BMagic_KaiserBreathDragonSettle,
    BMagic_KaiserBreathDragonHover, BMagic_KaiserBreathDragonBreathe, BMagic_KaiserBreathDragonBreatheEnd,
    BMagic_KaiserBreathDragonLeave, BMagic_KaiserBreathDragonEnd};

/* D_801F1BF4 */
static PORT(const) Callback s_BMagicKaiserBreathFlashStepHandlers[BMAGIC_KAISER_BREATH_FLASH_STEP_COUNT] = {
    Effect_ClearTimerNextStep, Effect_CountUpByTwoAndStep, BMagic_KaiserBreathFlashHold, Effect_CountDownAndStep,
    Effect_TickOnTimerZero};

/* D_801F1C08 */
static PORT(const) Callback s_BMagicKaiserBreathRingsStepHandlers[BMAGIC_KAISER_BREATH_RINGS_STEP_COUNT] = {
    BMagic_KaiserBreathRingsStart, BMagic_KaiserBreathRingsGrow, BMagic_KaiserBreathRingsEnd};

/* D_801F1C14 */
u8 g_BMagicRingUvRows[BMAGIC_RING_UV_ROW_COUNT] ALIGNED(4) = {0x78, 0x30, 0x10, 0x00, 0x00, 0x10, 0x30, 0x78,
                                                              0x48, 0x48, 0x20, 0x10, 0x10, 0x20, 0x48, 0x48};

/* D_801F1C24 */
PORT(const)
Callback g_BMagicKaiserBreathBeamStepHandlers[BMAGIC_KAISER_BREATH_BEAM_STEP_COUNT] = {
    BMagic_KaiserBreathBeamStart, BMagic_KaiserBreathBeamGrow, BMagic_KaiserBreathBeamEnd};

/* D_801F1C30 */
PORT(const)
Callback g_BMagicKaiserBreathParticleModeHandlers[BMAGIC_KAISER_BREATH_PARTICLE_MODE_COUNT] = {
    BMagic_KaiserBreathUpdateOrb, BMagic_KaiserBreathUpdateSpark};

/* D_801F1C38 */
u8 g_BMagicKaiserBreathOrbPhases[BMAGIC_KAISER_BREATH_ORB_PHASE_COUNT] = {
    0x1E, 0x00, 0x02, 0x04, 0x06, 0x08, 0x0A, 0x0C, 0x07, 0x08, 0x09, 0x0A, 0x00, 0x00, 0x00, 0x00};

/* D_801F1C48 */
PORT(const)
Callback g_BMagicKaiserBreathOrbStepHandlers[BMAGIC_KAISER_BREATH_ORB_STEP_COUNT] = {
    BMagic_KaiserBreathOrbStart, BMagic_KaiserBreathOrbGrow, BMagic_KaiserBreathOrbEnd};

/* D_801F1C54 */
u8 g_BMagicKaiserBreathSparkPhases[BMAGIC_KAISER_BREATH_SPARK_PHASE_COUNT] = {
    0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
    0x3A, 0x3C, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D};

/* D_801F1C74 */
u8 g_BMagicKaiserBreathSparkDepths[BMAGIC_KAISER_BREATH_SPARK_DEPTH_COUNT] = {
    0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15,
    0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C};

/* D_801F1C94 */
PORT(const)
Callback g_BMagicKaiserBreathSparkStepHandlers[BMAGIC_KAISER_BREATH_SPARK_STEP_COUNT] = {
    BMagic_KaiserBreathSparkStart, BMagic_KaiserBreathSparkGrow, BMagic_KaiserBreathSparkEnd};

/* D_801F1CA0 */
BMagicEffect g_BMagicKaiserBreathParticles[BMAGIC_KAISER_BREATH_PARTICLE_COUNT] ALIGNED(4) = {{0}};
/* D_801F24E0 */
BMagicEffect* g_BMagicKaiserBreathParticle ALIGNED(4)                                      = NULL;
