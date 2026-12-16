/* magic151: the overlay's own code, ahead of the first recurring or proven edge. */
#include "magic151_03.h"
#include "menu/save_data.h"

typedef StepHandlers5 BMagicAccessionCastStepHandlers;

typedef StepHandlers6 BMagicAccessionSequenceStepHandlers;

static const BMagicAccessionCastStepHandlers     s_BMagicAccessionSoloStepHandlers;
static const BMagicAccessionCastStepHandlers     s_BMagicAccessionMergeStepHandlers;
static const BMagicAccessionSequenceStepHandlers s_BMagicAccessionSequenceStepHandlers;

#include "overlays/bmagic/shared/BMagic_DispatchMode.inc.c"

static void BMagic_AccessionMergeUpdate(void);
static void BMagic_AccessionSoloUpdate(void);
static void BMagic_AccessionDrawDome(void);
static void BMagic_AccessionDrawFlare(void);
static void BMagic_AccessionDrawRay(u8 azimuth, u8 polar);

/* func_801EECB0 */
MATCH void BMagic_AccessionInit(void) {
    u8* text;

    Battle_EnterDragonForm();
    g_BattleMessageState = 1;
    text                 = UI_MessageGetText(g_DragonFormMessageIds[g_Battle.dragon_form]);
    SYS_CopyString(g_TextVariable14, text, 8);
    Battle_QueueEvent(1, 1, 0, 60, g_TextVariable14);
    if (g_Battle.dragon_form == 3 || g_Battle.dragon_form == DRAGON_FORM_TIAMAT ||
        g_Battle.dragon_form == DRAGON_FORM_MAMMOTH) {
        SELF(PartyMember)->header.step += 1;
    }
    if (g_Game.members[g_Battle.target_selector].chr.character_id == CHAR_ID_RYU_YOUNG) {
        SELF(PartyMember)->arg.count = 3;
    } else {
        SELF(PartyMember)->arg.count = 30;
    }
    SELF(PartyMember)->header.mode += 1;
}

/* func_801EEDE0 */
MATCH void BMagic_AccessionTransformUpdate(void) {
    Callback handlers[BMAGIC_TASK_PAIR_COUNT] = {BMagic_AccessionSoloUpdate, BMagic_AccessionMergeUpdate};

    SYS_DISPATCH_TASK(handlers, step, g_Self);
}

/* func_801EEE38 */
MATCH static void BMagic_AccessionSoloUpdate(void) {
    BMagicAccessionCastStepHandlers handlers;

    handlers = s_BMagicAccessionSoloStepHandlers;
    SYS_DISPATCH_TASK(handlers.steps, sub_step, g_Self);
}

/* func_801EEEA8 */
MATCH static void BMagic_AccessionCastStart(void) {
    PartyMember* saved_work;
    PartyMember* battler;

    saved_work = SELF(PartyMember);
    battler    = &g_Game.members[g_Battle.active_battler];
    SELF_SET(battler);
    Script_Request((battler->facing + 0x3C) & BYTE_MASK);
    SELF_SET(saved_work);
    saved_work->sub.sub_step += 1;
}

/* func_801EEF24 */
MATCH static void BMagic_AccessionCastWait(void) {
    PartyMember* saved;
    PartyMember* work;
    u8           count;
    s32          cue;
    u32          slot;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        cue = EMI_SE_ID(SND_BANK_COMMON, 0x01);
        if (g_Game.members[g_Battle.target_selector].chr.character_id == CHAR_ID_RYU_YOUNG) {
            cue = EMI_SE_ID(SND_BANK_COMMON, 0x00);
        }
        SND_SEQueueSelection(cue);
    }
    saved = SELF(PartyMember);
    SELF_SET(&g_Game.members[g_Battle.active_battler]);
    if (!(Script_AnimStepOnce() & BYTE_MASK)) {
        SELF_SET(saved);
        return;
    }
    SELF(PartyMember)->header.flags |= PARTY_MEMBER_FLAG_HANDLER_BUSY;
    SELF_SET(saved);
    SELF(PartyMember)->param.timer = 0;
    slot                           = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_ACCESSION) & BYTE_MASK;
    work                           = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = BMAGIC_ACCESSION_EFFECT_SEQUENCE;
    g_BattleEffects[slot].target.party = work;
    SELF(PartyMember)->sub.sub_step += 1;
}

/* Loads the character archive the active battler's facing selects from the dragon-form row once the sequence has marked the task ready (byte 0x0B is 1), then advances byte 0x03. */
/* func_801EF070 */
MATCH static void BMagic_AccessionSoloLoad(void) {
    s32 archive_id;

    if (SELF(PartyMember)->param.timer == 1) {
        if (g_BattleEffectBattler->facing < 2) {
            archive_id = g_BattleDragonArchives[g_Battle.dragon_form][0][g_SaveData.emi_loaded_character_index];
        } else {
            archive_id = g_BattleDragonArchives[g_Battle.dragon_form][1][g_SaveData.emi_loaded_character_index];
        }
        EMI_ArchiveLoad(archive_id);
        SELF(PartyMember)->sub.sub_step += 1;
    }
}

/* Installs the active party member as the work record, releases its fades, copies its template byte, loads its action-block palette and status, requests its facing script, then restores the previous record. */
/* func_801EF138 */
MATCH static void BMagic_AccessionSoloShow(void) {
    PartyMember* saved;

    if (EMI_IsReady()) {
        if (g_Battle.flags & BATTLE_STATE_INFLUENCE) {
            if (g_Battle.influence_battler == g_Battle.active_battler) {
                g_Battle.flags &= ~BATTLE_STATE_INFLUENCE;
            }
        }
        saved = SELF(PartyMember);
        SELF_SET(&g_Game.members[g_Battle.active_battler]);
        GFX_PaletteFreeFadeTarget(g_Self);
        s_BattleBattlerTemplates[g_Battle.active_battler].clut_select =
            g_Game.members[g_Battle.active_battler].clut_select;
        GFX_PaletteLoad((SELF(PartyMember)->slot << 6) + BATTLE_ACTION_BLOCK_TABLE, g_Battle.dragon_palette);
        Battle_StartStatusFade(g_Game.members[g_Battle.active_battler].chr.status);
        GFX_PaletteUploadRows();
        Script_Request((SELF(PartyMember)->facing + 4) & BYTE_MASK);
        SELF_SET(saved);
        saved->sub.sub_step += 1;
    }
}

/* func_801EF2A0 */
MATCH static void BMagic_AccessionTransformEnd(void) {
    PartyMember* saved_work;
    PartyMember* battler;

    saved_work = SELF(PartyMember);
    battler    = &g_Game.members[g_Battle.active_battler];
    SELF_SET(battler);
    battler->header.flags &= ~PARTY_MEMBER_FLAG_HANDLER_BUSY;
    SELF_SET(saved_work);
    saved_work->header.mode += 1;
    SELF(PartyMember)->header.step  = 0;
    SELF(PartyMember)->sub.sub_step = 0;
}

/* func_801EF318 */
MATCH static void BMagic_AccessionMergeUpdate(void) {
    BMagicAccessionCastStepHandlers handlers;

    handlers = s_BMagicAccessionMergeStepHandlers;
    SYS_DISPATCH_TASK(handlers.steps, sub_step, g_Self);
}

/* Once the sequence has marked the task ready (byte 0x0B is 1), marks every party member's handler busy and loads the dragon-form archive the battler's facing selects. */
/* func_801EF388 */
MATCH static void BMagic_AccessionMergeLoad(void) {
    s32 archive_id;
    u8  i;

    if (SELF(PartyMember)->param.timer == 1) {
        for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
            g_Game.members[i].header.flags |= PARTY_MEMBER_FLAG_HANDLER_BUSY;
        }
        if (g_BattleEffectBattler->facing < 2) {
            archive_id = g_BattleDragonArchives[g_Battle.dragon_form][0][0];
        } else {
            archive_id = g_BattleDragonArchives[g_Battle.dragon_form][1][0];
        }
        EMI_ArchiveLoad(archive_id);
        SELF(PartyMember)->sub.sub_step += 1;
    }
}

/* Sets the battle up for the loaded party. */
/* func_801EF484 */
MATCH static void BMagic_AccessionMerge(void) {
    PartyMember* task;
    u8           i;
    s32          index;
    s16          panel_x;
    s16          panel_y;

    if (!EMI_IsReady()) {
        return;
    }
    for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
        if (g_Game.members[i].header.flags & 1) {
            GFX_PaletteFreeFadeTarget(&g_Game.members[i]);
            s_BattleBattlerTemplates[i].u.turn.command.type       = BATTLE_COMMAND_EXAMINE;
            s_BattleBattlerTemplates[i].u.turn.damage_flags.value = 0;
            s_BattleBattlerTemplates[i].clut_select               = g_Game.members[i].clut_select;
            Battle_RestoreQueuedItem(i);
            Battle_CancelTurn(i);
        }
    }
    Battle_ClearSlotPending(g_Battle.active_battler);
    g_Game.members[0]                  = g_Game.members[g_Battle.active_battler];
    g_Game.members[0].slot             = 0;
    g_Game.members[0].pos.x.fixed      = g_EncounterOriginX;
    g_Game.members[0].pos.y.fixed      = g_EncounterOriginY;
    COORD_INT(g_Game.members[0].pos.z) = Area_HeightSample(g_EncounterOriginX, g_EncounterOriginY);
    D_801EC364                         = g_EncounterOriginX;
    D_801EC368                         = g_EncounterOriginY;
    D_801EC36C = TO_COORD(Area_HeightSample(g_Game.members[0].pos.x.fixed, g_Game.members[0].pos.y.fixed));
    g_Game.members[1].header.flags = 0;
    g_Game.members[2].header.flags = 0;
    g_Battle.active_battler        = 0;
    g_Battle.flags |= BATTLE_STATE_RELOAD_PARTY;
    g_Battle.saved_party_count  = g_Battle.party_count;
    g_Battle.party_count        = 1;
    g_Battle.living_party_count = 1;
    for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
        if (g_Game.members[i].header.flags & 1) {
            UI_PanelOpenTask(i + 0xD, 3);
            g_BattlePanels[i + 0xD].mode_00 = 5;
            g_BattlePanels[i + 0xD].state   = 0;
            index                           = g_Game.members[i].facing * 2 + g_Game.members[i].chr.character_id * 8;
            panel_x                         = g_Game.members[i].screen_x.value + D_801EB0B0[index];
            panel_x                         = D_801EAEA4[(g_Battle.scroll_dir & 0xFE) ^ 0x2] + panel_x;
            g_BattlePanels[i + 0xD].x_02    = panel_x;
            index                           = g_Game.members[i].facing * 2 + g_Game.members[i].chr.character_id * 8;
            panel_y                         = g_Game.members[i].screen_y.value + D_801EB0B1[index] + 0xC;
            g_BattlePanels[i + 0xD].y_04    = panel_y;
            g_BattlePanels[i + 0xD].battler = i;
            g_BattlePanels[i + 0xD].w       = 0;
            g_BattlePanels[i + 0xD].h       = 0;
        }
    }
    g_BattlePanels[1].x_02    = 0x70;
    g_BattlePanels[1].battler = g_Battle.party_count;
    g_Battle.flags &= ~BATTLE_STATE_INFLUENCE;
    task = SELF(PartyMember);
    SELF_SET(&g_Game.members[g_Battle.active_battler]);
    Battle_SetSlotPending(SELF(PartyMember)->slot);
    SELF(PartyMember)->header.flags &= ~PARTY_MEMBER_FLAG_HANDLER_BUSY;
    Party_MemberLoadSprite(g_PartyArchiveMembers[g_SaveData.emi_loaded_character_index][0], 0);
    GFX_PaletteLoad(GAME_PALETTE_STAGE + SELF(PartyMember)->slot * 0x40, g_Battle.dragon_palette);
    Battle_StartStatusFade(g_Game.members[g_Battle.active_battler].chr.status);
    GFX_PaletteUploadRows();
    Script_Request((u8)(SELF(PartyMember)->facing + 4));
    SELF_SET(task);
    task->sub.sub_step += 1;
}

/* func_801EF938 */
MATCH void BMagic_AccessionEnd(void) {
    if (SELF(PartyMember)->param.timer == 2) {
        g_Battle.flags |= BATTLE_STATE_EFFECT_PLAYING;
        g_Game.members[g_Battle.active_battler].u.turn.action_flags.value |= BATTLER_ACTION_UNK_5;
        g_Game.members[g_Battle.active_battler].u.turn.action_flags.value &= ~BATTLER_ACTION_ABILITY_ALT_POSE;
        Effect_Reset();
    }
}

/* func_801EF9F0 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EFA34 */
MATCH void BMagic_AccessionSequenceUpdate(void) {
    BMagicAccessionSequenceStepHandlers handlers;

    BMAGIC_DISPATCH_STEP_HANDLERS(s_BMagicAccessionSequenceStepHandlers, header.step);
}

/* func_801EFAAC */
MATCH static void BMagic_AccessionSequenceSpawnBand(void) {
    PartyMember* work;
    s32          y;
    u32          effect_index;

    SELF(PartyMember)->facing           = g_BattleSelectedActor->facing;
    SELF(PartyMember)->pos.x.fixed      = g_EncounterOriginX;
    y                                   = g_EncounterOriginY;
    SELF(PartyMember)->pos.y.fixed      = y;
    COORD_INT(SELF(PartyMember)->pos.z) = Area_HeightSample(SELF(PartyMember)->pos.x.fixed, y);
    SELF(PartyMember)->param.timer      = 0;
    SELF(PartyMember)->arg.count        = 4;
    SELF(PartyMember)->header.step += 1;
    effect_index = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_ACCESSION) & BYTE_MASK;
    work         = SELF(PartyMember);
    g_BattleEffects[effect_index].header.mode  = BMAGIC_ACCESSION_EFFECT_BAND;
    g_BattleEffects[effect_index].arg.count    = 1;
    g_BattleEffects[effect_index].target.party = work;
    SELF(PartyMember)->param.timer += 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x02));
}

/* func_801EFBAC */
MATCH static void BMagic_AccessionSequenceSpawnGlow(void) {
    u8           count;
    u32          slot;
    PartyMember* work;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (count == 0) {
        slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_ACCESSION) & BYTE_MASK;
        work = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = BMAGIC_ACCESSION_EFFECT_GLOW;
        g_BattleEffects[slot].target.party = work;
        SELF(PartyMember)->param.timer += 1;
        SELF(PartyMember)->arg.count = 4;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EFC68 */
MATCH static void BMagic_AccessionSequenceSpawnDome(void) {
    PartyMember* work;
    PartyMember* task;
    u32          slot;

    if (--SELF(PartyMember)->arg.count == 0) {
        slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_ACCESSION) & BYTE_MASK;
        work = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = BMAGIC_ACCESSION_EFFECT_DOME;
        task                               = SELF(PartyMember);
        g_BattleEffects[slot].target.party = work;
        task->param.timer += 1;
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x03));
        SELF(PartyMember)->arg.count = 20;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EFD24 */
MATCH static void BMagic_AccessionSequenceWait(void) {
    u8 count;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (count == 0) {
        g_BattleEffectBattler->param.timer = 1;
        SELF(PartyMember)->header.step     = SELF(PartyMember)->header.step + 1;
    }
}

/* Steps the sequence once the effect battler's mode is 2. */
/* func_801EFD80 */
MATCH static void BMagic_AccessionWaitPhase(void) {
    PartyMember* active;
    PartyMember* work;

    active = g_BattleEffectBattler;
    if (active->header.mode == 2) {
        work              = SELF(PartyMember);
        work->header.step = work->header.step + 1;
    }
}

/* func_801EFDC0 */
MATCH static void BMagic_AccessionSequenceEnd(void) {
    if (SELF(PartyMember)->param.timer == 0) {
        g_BattleEffectBattler->param.timer = 2;
        Effect_Reset();
    }
}

/* func_801EFE00 */
MATCH void BMagic_AccessionDomeUpdate(void) {
    SYS_DISPATCH_BYTE(g_BMagicAccessionDomeStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        Effect_SetActorMatrix();
        BMagic_AccessionDrawDome();
        BMagic_AccessionDrawFlare();
        PopMatrix();
    }
}

/* func_801EFE90 */
MATCH void BMagic_AccessionDomeStart(void) {
    PartyMember* work  = SELF(PartyMember);
    PartyMember* actor = g_BattleEffectBattler;
    s32          z;

    work->pos.x.fixed               = actor->pos.x.fixed;
    work->pos.y.fixed               = actor->pos.y.fixed;
    z                               = actor->pos.z.fixed;
    work->tint.rgb.r                = 0x10;
    work->pos.z.fixed               = z;
    SELF(PartyMember)->tint.rgb.g   = 0x10;
    SELF(PartyMember)->tint.rgb.b   = 0x24;
    SELF(PartyMember)->pick.variant = 0;
    SELF(PartyMember)->param.timer  = 0;
    SELF(PartyMember)->arg.count    = 0;
    SELF(PartyMember)->timer        = 30;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EFF44 */
MATCH void BMagic_AccessionDomeGrow(void) {
    u8 timer;

    BMAGIC_STEP_TIMER(arg.count, 2, 32);
}

/* func_801EFF94 */
MATCH void BMagic_AccessionDomeSpawnRays(void) {
    u32          slot;
    PartyMember* work;

    if ((g_FrameCount & 0x3) == 0) {
        slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_ACCESSION) & BYTE_MASK;
        work = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = BMAGIC_ACCESSION_EFFECT_RAY;
        g_BattleEffects[slot].target.party = work;
        g_BattleEffects[slot].pick.variant = SELF(PartyMember)->pick.variant & 0xF;
        SELF(PartyMember)->param.timer += 1;
        SELF(PartyMember)->pick.variant += 1;
    }
    if (g_BattleEffectBattler->header.step == 5) {
        if (--SELF(PartyMember)->timer == 0) {
            SELF(PartyMember)->header.step += 1;
        }
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StepOnZeroTick.inc.c"

/* func_801F00E8 */
MATCH void BMagic_AccessionDomeDim(void) {
    u8 count;

    count                         = SELF(PartyMember)->tint.rgb.r - 1;
    SELF(PartyMember)->tint.rgb.r = count;
    if ((s8)count == 8) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F013C */
MATCH void BMagic_AccessionDomeEnd(void) {
    s8 count;
    u8 count_next;

    count = SELF(PartyMember)->tint.rgb.r;
    if (count != 0) {
        SELF(PartyMember)->tint.rgb.r = count - 1;
    }
    count_next                    = SELF(PartyMember)->tint.rgb.g - 1;
    SELF(PartyMember)->tint.rgb.g = count_next;
    if ((count_next << 0x18) == 0) {
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* func_801F026C */
MATCH static void BMagic_AccessionDrawDome(void) {
    POLY_F4* prim;
    s32      depth;
    s32      flag;
    s32      tpage;
    s32      x;
    s32      y;
    u8       ring;
    u8       i;

    g_ScratchPad.cells.halves[5] = (s8)SELF(PartyMember)->tint.rgb.r * 15;
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->arg.count * 16;
    g_ScratchPad.cells.halves[1] = FIXED_MUL(rsin(ANGLE_90), g_ScratchPad.cells.halves[0]);
    g_ScratchPad.cells.halves[3] = FIXED_MUL(rcos(ANGLE_90), g_ScratchPad.cells.halves[0]);
    for (ring = 9; ring <= 16; ring++) {
        g_ScratchPad.cells.halves[2] = g_ScratchPad.cells.halves[1];
        g_ScratchPad.cells.halves[4] = g_ScratchPad.cells.halves[3];
        g_ScratchPad.cells.halves[1] = FIXED_MUL(rsin(ring << 7), g_ScratchPad.cells.halves[0]);
        g_ScratchPad.cells.halves[3] = FIXED_MUL(rcos(ring << 7), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vx    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[1]);
        g_ScratchPadVectors[1].vy    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[1]);
        g_ScratchPadVectors[0].vz    = g_ScratchPad.cells.halves[3];
        g_ScratchPadVectors[1].vz    = g_ScratchPad.cells.halves[3];
        g_ScratchPadVectors[3].vx    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[2]);
        g_ScratchPadVectors[3].vy    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[2]);
        g_ScratchPadVectors[2].vz    = g_ScratchPad.cells.halves[4];
        g_ScratchPadVectors[3].vz    = g_ScratchPad.cells.halves[4];
        for (i = 1; i <= 16; i++) {
            g_ScratchPad.cells.halves[7] = (i & 15) * 256;
            g_ScratchPadVectors[0].vx    = g_ScratchPadVectors[1].vx;
            g_ScratchPadVectors[0].vy    = g_ScratchPadVectors[1].vy;
            g_ScratchPadVectors[1].vx    = FIXED_MUL(rsin(g_ScratchPad.cells.halves[7]), g_ScratchPad.cells.halves[1]);
            g_ScratchPadVectors[1].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[7]), g_ScratchPad.cells.halves[1]);
            g_ScratchPadVectors[2].vx    = g_ScratchPadVectors[3].vx;
            g_ScratchPadVectors[2].vy    = g_ScratchPadVectors[3].vy;
            g_ScratchPadVectors[3].vx    = FIXED_MUL(rsin(g_ScratchPad.cells.halves[7]), g_ScratchPad.cells.halves[2]);
            g_ScratchPadVectors[3].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[7]), g_ScratchPad.cells.halves[2]);
            x                            = (g_ScratchPadVectors[3].vx << 9) + SELF(PartyMember)->pos.x.fixed;
            y                            = (g_ScratchPadVectors[3].vy << 9) + SELF(PartyMember)->pos.y.fixed;
            tpage                        = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256);
            SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
            Area_CellAddPrim(x, y, 1, sizeof(DR_MODE));
            prim = GFX_CURSOR(POLY_F4);
            SetPolyF4(prim);
            PSX_SET_SEMI_TRANSPARENT(prim);
            RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                          &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                          &depth, &flag);
            setRGB0(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5]);
            Area_CellAddPrim(x, y, 1, sizeof(POLY_F4));
        }
    }
}

/* func_801F0648 */
MATCH static void BMagic_AccessionDrawFlare(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      tpage;
    s32      x;
    s32      y;
    u8       i;

    g_ScratchPad.cells.halves[5] = (s8)SELF(PartyMember)->tint.rgb.g * 12;
    g_ScratchPad.cells.halves[6] = (s8)SELF(PartyMember)->tint.rgb.g * 8;
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->arg.count * 16;
    g_ScratchPad.cells.halves[2] = FIXED_MUL(rsin(ANGLE_90), g_ScratchPad.cells.halves[0]);
    g_ScratchPad.cells.halves[4] = FIXED_MUL(rcos(ANGLE_90), g_ScratchPad.cells.halves[0]);
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->arg.count * 18;
    g_ScratchPad.cells.halves[7] = ((s8)SELF(PartyMember)->tint.rgb.b + RANDOM_MASK(3)) * 32;
    g_ScratchPad.cells.halves[1] = FIXED_MUL(rsin(g_ScratchPad.cells.halves[7]), g_ScratchPad.cells.halves[0]);
    g_ScratchPad.cells.halves[3] = FIXED_MUL(rcos(g_ScratchPad.cells.halves[7]), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[1].vx    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[1]);
    g_ScratchPadVectors[1].vy    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[1]);
    g_ScratchPadVectors[0].vz    = g_ScratchPad.cells.halves[3];
    g_ScratchPadVectors[1].vz    = g_ScratchPad.cells.halves[3];
    g_ScratchPadVectors[3].vx    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[2]);
    g_ScratchPadVectors[3].vy    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[2]);
    g_ScratchPadVectors[2].vz    = g_ScratchPad.cells.halves[4];
    g_ScratchPadVectors[3].vz    = g_ScratchPad.cells.halves[4];
    for (i = 1; i <= 16; i++) {
        g_ScratchPad.cells.halves[7] = (i & 15) * 256;
        g_ScratchPadVectors[0].vx    = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[0].vy    = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[1].vx    = FIXED_MUL(rsin(g_ScratchPad.cells.halves[7]), g_ScratchPad.cells.halves[1]);
        g_ScratchPadVectors[1].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[7]), g_ScratchPad.cells.halves[1]);
        g_ScratchPadVectors[2].vx    = g_ScratchPadVectors[3].vx;
        g_ScratchPadVectors[2].vy    = g_ScratchPadVectors[3].vy;
        g_ScratchPadVectors[3].vx    = FIXED_MUL(rsin(g_ScratchPad.cells.halves[7]), g_ScratchPad.cells.halves[2]);
        g_ScratchPadVectors[3].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[7]), g_ScratchPad.cells.halves[2]);
        x                            = (g_ScratchPadVectors[3].vx << 9) + SELF(PartyMember)->pos.x.fixed;
        y                            = (g_ScratchPadVectors[3].vy << 9) + SELF(PartyMember)->pos.y.fixed;
        tpage                        = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
        Area_CellAddPrim(x, y, 1, sizeof(DR_MODE));
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        setRGB0(prim, 1, 1, 1);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[5]);
        setRGB3(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[5]);
        Area_CellAddPrim(x, y, 1, sizeof(POLY_G4));
    }
}

/* Runs the ray's step; once it has started sets the actor matrix. */
/* func_801F0AC8 */
MATCH void BMagic_AccessionRayUpdate(void) {
    PartyMember* member;

    SYS_DISPATCH_BYTE(g_BMagicAccessionRayStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        Effect_SetActorMatrix();
        member = SELF(PartyMember);
        member->arg.count += 2;
        member->vars[0] += 1;
        BMagic_AccessionDrawRay(g_BMagicAccessionRayAngles[SELF(PartyMember)->pick.variant].azimuth +
                                    SELF(PartyMember)->arg.count,
                                g_BMagicAccessionRayAngles[SELF(PartyMember)->pick.variant].polar);
        PopMatrix();
    }
}

/* func_801F0BA8 */
MATCH void BMagic_AccessionRayStart(void) {
    PartyMember* member;
    s32          value;

    SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed;
    SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed;
    value                          = RANDOM_MASK(0x1F);
    member                         = SELF(PartyMember);
    member->tint.rgb.r             = 0x10;
    member->vars[0]                = value;
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->timer       = 4;
    SELF(PartyMember)->header.step += 1;
}

/* func_801F0C50 */
MATCH void BMagic_AccessionRayGrow(void) {
    u8 timer_next;

    timer_next               = SELF(PartyMember)->timer + 4;
    SELF(PartyMember)->timer = timer_next;
    if ((timer_next & BYTE_MASK) >= 0x20U) {
        SELF(PartyMember)->param.timer = 1;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F0CB0 */
MATCH void BMagic_AccessionRayFade(void) {
    PartyMember* work;
    s8           timer;

    work             = SELF(PartyMember);
    timer            = work->tint.rgb.r - 2;
    work->tint.rgb.r = timer;
    if (timer == 0) {
        work              = g_BattleEffectBattler;
        work->param.timer = work->param.timer - 1;
        Effect_Reset();
    }
}

/* func_801F0D0C */
MATCH static void BMagic_AccessionDrawRay(u8 azimuth, u8 polar) {
    LINE_F2* prim;
    s32      depth;
    s32      flag;
    s32      tpage;
    s32      x;
    s32      y;
    u8       i;

    g_ScratchPad.cells.halves[5] = (s8)SELF(PartyMember)->tint.rgb.r * 12;
    g_ScratchPad.cells.halves[0] = 0x200;
    g_ScratchPad.cells.halves[1] = FIXED_MUL(rsin(polar << 4), g_ScratchPad.cells.halves[0]);
    setVector(&g_ScratchPadVectors[1], FIXED_MUL(rsin(azimuth << 4), g_ScratchPad.cells.halves[1]),
              FIXED_MUL(rcos(azimuth << 4), g_ScratchPad.cells.halves[1]),
              FIXED_MUL(rcos(polar << 4), g_ScratchPad.cells.halves[0]));
    for (i = 0; i < SELF(PartyMember)->timer; i++) {
        g_ScratchPadVectors[0].vx    = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[0].vy    = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[0].vz    = g_ScratchPadVectors[1].vz;
        g_ScratchPad.cells.halves[2] = RANDOM_MASK(3) + 4;
        g_ScratchPad.cells.halves[7] = ((SELF(PartyMember)->vars[0] + i) & 0x1F) * 128;
        g_ScratchPad.cells.halves[7] =
            (polar + FIXED_MUL(rsin(g_ScratchPad.cells.halves[7]), g_ScratchPad.cells.halves[2])) << 4;
        g_ScratchPad.cells.halves[1] = FIXED_MUL(rsin(g_ScratchPad.cells.halves[7]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vz    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[7]), g_ScratchPad.cells.halves[0]);
        azimuth += RANDOM_MASK(7);
        g_ScratchPadVectors[1].vx = FIXED_MUL(rsin(azimuth << 4), g_ScratchPad.cells.halves[1]);
        g_ScratchPadVectors[1].vy = FIXED_MUL(rcos(azimuth << 4), g_ScratchPad.cells.halves[1]);
        x                         = (g_ScratchPadVectors[1].vx << 9) + SELF(PartyMember)->pos.x.fixed;
        y                         = (g_ScratchPadVectors[1].vy << 9) + SELF(PartyMember)->pos.y.fixed;
        tpage                     = getTPage(TPAGE_DEPTH_4BIT, SELF(PartyMember)->param.timer, 320, 256);
        SetDrawMode((DR_MODE*)g_GfxPrimCursor, 0, 1, tpage, NULL);
        Area_CellAddPrim(x, y, 2, sizeof(DR_MODE));
        prim = GFX_CURSOR(LINE_F2);
        SetLineF2(prim);
        SetSemiTrans(prim, SELF(PartyMember)->param.timer);
        RotTransPers(&g_ScratchPadVectors[0], (s32*)&prim->x0, &depth, &flag);
        RotTransPers(&g_ScratchPadVectors[1], (s32*)&prim->x1, &depth, &flag);
        setRGB0(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5]);
        Area_CellAddPrim(x, y, 2, sizeof(LINE_F2));
    }
}

/* Runs the step's handler, projects the battle range and, once the effect is live, sets the rolled actor matrix and draws its three bands. */
/* func_801F10E8 */
MATCH void BMagic_AccessionBandUpdate(void) {
    SYS_DISPATCH_BYTE(g_BMagicAccessionBandStepHandlers, SELF(PartyMember)->header.step);
    Battle_ProjectRange();
    if (SELF(PartyMember)->header.step != 0 && SELF(PartyMember)->header.flags != 0) {
        Effect_SetActorMatrixQuarterRoll();
        BMagic_AccessionDrawBand(32, 32, 0x7);
        SELF(PartyMember)->param.timer += 4;
        BMagic_AccessionDrawBand(16, 64, 0xF);
        SELF(PartyMember)->param.timer += 4;
        BMagic_AccessionDrawBand(16, 96, 0x1F);
        SELF(PartyMember)->param.timer -= 8;
        PopMatrix();
    }
}

/* func_801F11E0 */
MATCH void BMagic_AccessionBandStart(void) {
    u8 count;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed;
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed;
        SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed;
        SELF(PartyMember)->param.timer = RANDOM_MASK(0xF);
        SELF(PartyMember)->arg.count   = 0;
        SELF(PartyMember)->timer       = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F129C */
MATCH void BMagic_AccessionBandGrow(void) {
    SELF(PartyMember)->param.timer += 1;
    SELF(PartyMember)->timer += 4;
    if (SELF(PartyMember)->timer == 16) {
        SELF(PartyMember)->arg.count = 8;
        SELF(PartyMember)->header.step += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_Wait.inc.c"

#include "overlays/bmagic/shared/Effect_CountDownByTwoAndEnd.inc.c"

/* D_801EEC10 */
static const BMagicAccessionCastStepHandlers s_BMagicAccessionSoloStepHandlers = {
    {BMagic_AccessionCastStart, BMagic_AccessionCastWait, BMagic_AccessionSoloLoad, BMagic_AccessionSoloShow,
     BMagic_AccessionTransformEnd}
};

/* D_801EEC24 */
static const BMagicAccessionCastStepHandlers s_BMagicAccessionMergeStepHandlers = {
    {BMagic_AccessionCastStart, BMagic_AccessionCastWait, BMagic_AccessionMergeLoad, BMagic_AccessionMerge,
     BMagic_AccessionTransformEnd}
};

/* D_801EEC38 */
static const BMagicAccessionSequenceStepHandlers s_BMagicAccessionSequenceStepHandlers = {
    {BMagic_AccessionSequenceSpawnBand, BMagic_AccessionSequenceSpawnGlow, BMagic_AccessionSequenceSpawnDome,
     BMagic_AccessionSequenceWait, BMagic_AccessionWaitPhase, BMagic_AccessionSequenceEnd}
};
