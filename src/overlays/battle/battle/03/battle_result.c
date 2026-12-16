/* The battle result: the end overlay load and the reload of party sprites, audio and text. */
#include "battle_03.h"

/* func_801D6774 */
MATCH void Battle_UpdateResult(void) {
    g_BattleResultStepHandlers[g_Battle.phase.step]();
}

/* func_801D67B0 */
MATCH void Battle_RunResultFormEnd(void) {
    g_BattleResultFormEndSubStepHandlers[g_Battle.phase.sub_step]();
}

/* func_801D67EC */
MATCH void Battle_ResultFormEndBegin(void) {
    u8 count = g_BattleSubStep;

    g_UIPanelMode           = 0;
    g_Battle.selection      = 0;
    g_Battle.phase.sub_step = count + 1;
}

/* finds the next local battler record with neither the 1 nor the 2 flag, marks it 0x2000, clears the first
 * three slot flags when its state is not 4, records it in the group slot and advances the selection counters.
 */
/* func_801D6818 */
MATCH void Battle_ResultFormEndSpawn(void) {
    u8 index;
    u8 slot;

    if (BATTLE_PARTY_CURSOR < g_BattlePartyCount) {
        do {
            if (Battle_SlotIsBlocked(BATTLE_PARTY_CURSOR) == 0u) {
                if (((g_Game.members[BATTLE_PARTY_CURSOR].u.turn.action_flags.value &
                      BATTLER_ACTION_DRAGON_FORM_QUEUED) != 0u) ||
                    ((g_Game.members[BATTLE_PARTY_CURSOR].u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM) !=
                     0u)) {
                    g_Game.members[BATTLE_PARTY_CURSOR].u.turn.damage_flags.value |= BATTLER_DAMAGE_FORM_EFFECT_PLAYING;
                    if (g_Game.members[BATTLE_PARTY_CURSOR].chr.character_id == CHAR_ID_REI) {
                        slot                               = (u8)Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 11u);
                        g_BattleEffects[slot].target.party = &g_Game.members[BATTLE_PARTY_CURSOR];
                    } else {
                        for (index = 0u; index < BATTLE_PARTY_CHARACTERS_COUNT; index++) {
                            s_BattleBattlerTemplates[index].u.turn.action_flags.value &=
                                ~BATTLER_ACTION_DRAGON_FORM_QUEUED;
                        }
                        slot                               = (u8)Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 12u);
                        g_BattleEffects[slot].target.party = &g_Game.members[BATTLE_PARTY_CURSOR];
                    }
                    BATTLE_PARTY_CURSOR += 1u;
                    BATTLE_ENTRANCE_STEP += 1u;
                    return;
                }
            }
            BATTLE_PARTY_CURSOR += 1u;
        } while (BATTLE_PARTY_CURSOR < g_BattlePartyCount);
    }
    BATTLE_ENTRANCE_STEP += 1u;
}

/* completes the battle setup pass: waits while a record holds the pending bit, backs the state counter off
 * on an inconsistent selection, otherwise resets each local record's presentation, runs the followups and hands the
 * front end to the EMI loader.
 */
/* func_801D6A14 */
MATCH void Battle_LoadEndOverlay(void) {
    u8  i;
    u8* step;

    i = 0u;
    if (g_BattlePartyCount != 0u) {
        do {
            if ((g_Game.members[i].u.turn.damage_flags.value & BATTLER_DAMAGE_FORM_EFFECT_PLAYING) != 0u) {
                return;
            }
            i += 1u;
        } while (i < g_BattlePartyCount);
    }
    if (g_BattleSelection != g_Battle.party_count) {
        g_BattleSubStep -= 1u;
        return;
    }
    if ((g_Battle.outcome.result & BATTLE_RESULT_DEFEAT) == 0u) {
        i = 0u;
        if (i < g_BattleSelection) {
            do {
                PartyMember* work = &g_Game.members[i];

                SELF_SET(work);
                if (HAS_STATUS(g_Game.members[i], STATUS_EGG)) {
                    g_Game.members[i].chr.hp        = g_Game.members[i].chr.stats.max_hp;
                    g_Game.members[i].chr.ap        = g_Game.members[i].chr.stats.max_ap;
                    g_Game.members[i].chr.willpower = g_Game.members[i].chr.stats.willpower;
                    Battle_CureStatus(i, g_Game.members[i].chr.status & ~STATUS_KO);
                }
                Battle_CureStatus(i, g_Game.members[i].chr.status & STATUS_CURE_MASK);
                GFX_PaletteFreeFadeTarget(work);
                Battle_RestoreQueuedItem(i);
                i += 1u;
            } while (i < g_Battle.party_count);
        }
        g_Battle.action_lock = 0u;
    }
    if (BATTLE_IS_RANDOM()) {
        u8 flags = g_Battle.outcome.result;

        if ((flags & 0x1u) != 0u) {
            g_Battle.phase.step = 2u;
        }
        if ((flags & BATTLE_RESULT_VICTORY) != 0u) {
            g_Battle.phase.step = 1u;
        }
    }
    g_BattleChooseEndingHook();
    SND_SetBankLayout(0u);
    step = &g_Battle.phase.step;
    if (*step == 1u) {
        EMI_ArchiveLoad(EMI_SLOT_BATL_END);
    }
    if (*step == 2u) {
        EMI_ArchiveLoad(EMI_SLOT_BATL_OVR);
    }
    g_Battle.phase.sub_step = 0u;
}

/* func_801D6C84 */
MATCH void Battle_RunResultVictory(void) {
    g_BattleResultVictorySubStepHandlers[g_Battle.phase.sub_step]();
}

/* func_801D6CC0 */
MATCH void Battle_ResultVictoryStart(void) {
    if (ACTOR_IN_USE(g_Game.members[0])) {
        g_Game.members[0].header.mode = 2u;
    }
    if (ACTOR_IN_USE(g_Game.members[1])) {
        g_Game.members[1].header.mode = 2u;
    }
    if (ACTOR_IN_USE(g_Game.members[2])) {
        g_Game.members[2].header.mode = 2u;
    }
    if ((g_Battle.outcome.options & BATTLE_OPT_KEEP_BGM) == 0u) {
        SND_SeqStopAll();
        SND_SeqPlay(0, 1, 0x64, 0x64);
    }
    Battle_OpenPanel();
    Battle_PlayVictorySE();
    g_Battle.phase.sub_step += 1u;
}

/* func_801D6D90 */
MATCH void Battle_ResultVictoryWait(void) {
    if ((EMI_IsReady() != 0) && (g_PadStates[0].pressed != 0)) {
        volatile u8* state = &g_Battle.phase.sub_step;

        *state += 1;
    }
}

/* func_801D6DE4 */
MATCH void Battle_RunResultDefeat(void) {
    g_BattleResultDefeatSubStepHandlers[g_Battle.phase.sub_step]();
}

/* func_801D6E20 */
MATCH void Battle_ResultDefeatStart(void) {
    if ((g_Battle.outcome.options & BATTLE_OPT_KEEP_BGM) == 0u) {
        SND_SeqStopAll();
        SND_SeqPlay(0, 2, 0x64, 0x64);
    }
    Battle_OpenPanel();
    Battle_SetSlotEvent(0, 2, 0, 0, 255, UI_MessageGetText(0x11));
    g_Battle.phase.sub_step += 1u;
}

/* func_801D6EAC */
MATCH void Battle_ResultDefeatWait(void) {
    if (EMI_IsReady() != 0) {
        volatile u8* state = &g_Battle.phase.sub_step;

        *state += 1;
    }
}

/* func_801D6EEC */
MATCH void Battle_RunResultReload(void) {
    g_BattleResultReloadSubStepHandlers[g_Battle.phase.sub_step]();
}

/* func_801D6F28 */
MATCH void Battle_ReloadPartySprites(void) {
    u8 i;

    i = 0u;
    if (g_BattlePartyCount != 0u) {
        do {
            if ((g_Game.members[i].u.turn.damage_flags.value & BATTLER_DAMAGE_FORM_EFFECT_PLAYING) != 0u) {
                return;
            }
            i += 1u;
        } while (i < g_BattlePartyCount);
    }
    if (g_Battle.selection != g_Battle.party_count) {
        g_BattleSubStep -= 1u;
        return;
    }
    SND_SetBankLayout(0u);
    i = 0u;
    if (g_BattlePartyCount != 0u) {
        do {
            Battle_CureStatus(i, g_Game.members[i].chr.status & STATUS_CURE_MASK);
            GFX_PaletteFreeFadeTarget(&g_Game.members[i]);
            i += 1u;
        } while (i < g_Battle.party_count);
    }
    for (i = 0u; i < g_BattlePartyCount; i++) {
        if (ACTOR_IN_USE(g_Game.members[i])) {
            PartyMember* work = &g_Game.members[i];
            u16          half = work->script_pc;

            SELF_SET(work);
            Script_Stage(work->script_record, (u16)(half - 2u), MEM_PTR(u8, BATTLE_SCRIPT_TABLE), 0x1800);
        }
    }
    EMI_ArchiveLoadFamily(g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK, EMI_FAMILY_PL);
    {
        volatile u8* state = &g_Battle.phase.sub_step;

        *state += 1u;
    }
}

/* func_801D7108 */
MATCH void Battle_ReloadAreaAudio(void) {
    if (EMI_IsReady() != 0) {
        volatile u8* state = &g_Battle.phase.sub_step;

        g_EmiStreamFlags |= 0x20u;
        EMI_ArchiveLoad(g_GameArea.area_id + EMI_SLOT_AREA);
        *state += 1u;
    }
}

/* func_801D716C */
MATCH void Battle_WaitAreaReload(void) {
    if (EMI_IsReady() != 0) {
        g_Battle.phase.step     = 4;
        g_Battle.phase.sub_step = 0;
    }
}

/* func_801D71A4 */
MATCH void Battle_RunResultWriteBack(void) {
    g_BattleResultWriteBackSubStepHandlers[g_Battle.phase.sub_step]();
}

/* func_801D71E0 */
MATCH void Battle_ReloadFieldText(void) {
    /* FAKE: volatile-drop cast lets the scheduler hoist the
     * epilogue load above the store. */
    u8* state = (u8*)&g_Battle.phase.sub_step;

    Battle_SaveMemberStats(0);
    Battle_SaveMemberStats(1);
    Battle_SaveMemberStats(2);
    UI_PanelResetTasks();
    EMI_ArchiveLoad(EMI_SLOT_AFLDKWA);
    *state = *state + 1;
}

/* func_801D7234 */
MATCH void Battle_ReloadMusicBank(void) {
    u32          action;
    u8           unk_02;
    u8           unk_03;
    u8           state;
    u8           flag;
    u16          template_id;
    volatile u8* counter;

    if (EMI_IsReady() != 0) {
        g_Battle.end_hook();
        if ((g_Battle.outcome.options & BATTLE_OPT_KEEP_BGM) == 0u) {
            SND_SeqStopAll();
            action = g_SaveData.snd_bgm_id;
            if (action != 0xFFu) {
                unk_02               = g_BGMTracks[action].sep_slot;
                state                = g_EmiStreamFlags;
                flag                 = g_Battle.outcome.result;
                g_EmiPendingSepSlot  = unk_02;
                unk_03               = g_BGMTracks[action].sequence;
                g_EmiStreamFlags     = state | 0x20u;
                g_EmiPendingSequence = unk_03;
                if ((flag & 0x10u) != 0u) {
                    g_EmiStreamFlags = state | 0x60u;
                }
                template_id           = g_BGMTracks[action].bank_slot;
                g_Battle.step_counter = template_id;
                EMI_ArchiveLoad(template_id);
            } else {
                g_Battle.outcome.result |= BATTLE_RESULT_NO_BGM;
            }
        }
        counter = &g_Battle.phase.sub_step;
        *counter += 1u;
    }
}

/* arms every active local battler's queued action, clears the battle
 * state bundle, and advances the shared scene counter.
 */
/* func_801D7350 */
MATCH void Battle_WriteBackParty(void) {
    s32           i;
    u32           index;
    u32           off;
    u32           rec;
    u8            value;
    volatile u16* counter;
    u16           count;

    Battle_ClearEnemyBattlers();
    i = 0;
    Battle_ClearEffectSlots();
    if (g_Battle.party_count != 0) {
        do {
            index = i & BYTE_MASK;
            off   = index * sizeof(PartyMember);
            if ((g_Game.members[index].chr.status & STATUS_KO) != 0u) {
                rec                                  = g_Game.members[index].character_index;
                value                                = g_SaveData.characters[rec].fatigue;
                g_SaveData.characters[rec].hp        = 1;
                g_SaveData.characters[rec].willpower = 1;
                if (value < 5u) {
                    g_SaveData.characters[rec].fatigue = value + 1;
                }
                g_SaveData.characters[rec].status &= ~STATUS_KO;
                g_SaveData.characters[rec].party_flags &= 0xFBu;
                Char_RebuildStats(&g_SaveData.characters[rec]);
            }
            i += 1;
        } while ((u32)(i & BYTE_MASK) < g_Battle.party_count);
    }
    Battle_CopyCharactersToMembers();
    counter                      = &g_GameEntrySubstate;
    count                        = *counter;
    g_Battle.outcome.event_flags = 0;
    g_Battle.phase.mode          = BATTLE_MODE_ENTRANCE;
    g_Battle.phase.step          = 0;
    g_Battle.phase.sub_step      = 0;
    g_Battle.ui_step             = 0;
    g_Battle.ui_mode             = 0;
    *counter                     = count + 1;
}

/* func_801D74D4 */
MATCH void Battle_ResultWaitWindow(void) {
    volatile u8* counter;
    u8           steps;

    if (WINDOW_EFFECT_IDLE()) {
        counter         = &g_Battle.phase.sub_step;
        steps           = *counter;
        g_AreaDrawFlags = 0;
        *counter        = steps - 1;
    }
}
