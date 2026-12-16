/* area092: one source file; the bytes show no boundary inside this image. */
#include "area092_13.h"

/* func_801F2C1C */
MATCH void Area_AnswerSetScenarioStep(void) {
    s8 choice = g_UIMessageChoice;

    g_UIMessageState.request = g_AreaBeydTrainingScenarioMessages[choice];
    switch (choice) {
        case 2:
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 10;
            break;
        case 3:
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 30;
            break;
        case 4:
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 20;
            break;
        case 0:
        case 1:
        case 5:
        default:
            return;
    }
    g_ScriptVars[0]      = 0;
    g_ScriptVars[1]      = 0;
    g_ScriptVars[2]      = 0;
    g_ScriptVars[3]      = 0;
    g_ScenarioState.step = 8;
}

/* func_801F2CD8 */
MATCH void Area_AnswerRunStep0(void) {
    s8 choice;

    choice                   = g_UIMessageChoice;
    g_UIMessageState.request = g_AreaBeydTrainingStep0Messages[choice];
    if (choice == 0) {
        Game_SetScriptActive();
        g_ScriptVars[0]          = 0;
        g_ScriptVars[1]          = 0;
        g_ScriptVars[2]          = 0;
        g_ScriptVars[3]          = 0;
        g_ScenarioState.sub_step = 0;
        g_ScenarioState.step     = 8;
    }
}

/* func_801F2D54 */
MATCH void Area_AnswerBeydTrainingStart(void) {
    s8 choice;

    choice                   = g_UIMessageChoice;
    g_UIMessageState.request = g_AreaBeydTrainingStartMessages[choice];
    if (choice == 0) {
        Game_SetScriptActive();
        g_ScenarioState.sub_step = 0x28;
        g_ScriptVars[0]          = 0;
        g_ScriptVars[1]          = 0;
        g_ScriptVars[2]          = 0;
        g_ScriptVars[3]          = 0;
        g_ScenarioState.step     = 8;
    }
}

/* func_801F2DD4 */
MATCH void Area_AnswerRunByFlag27(void) {
    s8 choice;
    u8 event;

    choice                   = g_UIMessageChoice;
    g_UIMessageState.request = g_AreaBeydTrainingFlag27Messages[choice];
    switch (choice) {
        case 0:
            Game_SetScriptActive();
            event = 60;
            break;
        case 1:
            if (SYS_TestFlag(g_SceneFlags, 27) == 0) {
                Game_SetScriptActive();
                event = 18;
            } else {
                Game_SetScriptActive();
                event = 35;
            }
            break;
        default:
            return;
    }
    g_ScenarioState.sub_step = event;
    g_ScriptVars[0]          = 0;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.step     = 7;
}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

/* Give the first party member a field actor: claim a free slot and seed its row from the member. */
/* func_801F2E9C */
MATCH void Area_BeydSpawnType4AtMember0(void){ACTOR_SEED_PARTY_SLOT(0, g_AreaBeydTrainingType4Selections, 6, 4)}
/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

/* Give the first party member a field actor: claim a free slot and seed its row from the member. */
/* func_801F304C */
MATCH void Area_BeydSpawnType3AtMember0(void){ACTOR_SEED_PARTY_SLOT(0, g_AreaBeydTrainingType3Selections, 6, 3)}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

/* Give the second party member a field actor: claim a free slot and seed its row from the member. */
/* func_801F31FC */
MATCH void Area_BeydSpawnType3AtMember1(void){ACTOR_SEED_PARTY_SLOT(1, g_AreaBeydTrainingType3Selections, 6, 3)}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

/* Give the third party member a field actor: claim a free slot and seed its row from the member. */
/* func_801F33AC */
MATCH void Area_BeydSpawnType3AtMember2(void){ACTOR_SEED_PARTY_SLOT(2, g_AreaBeydTrainingType3Selections, 6, 3)}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

/* Give the first party member a field actor: claim a free slot and seed its row from the member. */
/* func_801F355C */
MATCH void Area_BeydSpawnType1AtMember0(void){ACTOR_SEED_PARTY_SLOT(0, g_AreaBeydTrainingType1Selections, 6, 1)}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

/* Give the second party member a field actor: claim a free slot and seed its row from the member. */
/* func_801F3708 */
MATCH void Area_BeydSpawnType1AtMember1(void){ACTOR_SEED_PARTY_SLOT(1, g_AreaBeydTrainingType1Selections, 6, 1)}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

/* Give the third party member a field actor: claim a free slot and seed its row from the member. */
/* func_801F38B4 */
MATCH void Area_BeydSpawnType1AtMember2(void){ACTOR_SEED_PARTY_SLOT(2, g_AreaBeydTrainingType1Selections, 6, 1)}

/* func_801F3A60 */
MATCH void Area_BeydPlayBGM3D(void) {
    SND_BGMPlay(0x3D, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
}
