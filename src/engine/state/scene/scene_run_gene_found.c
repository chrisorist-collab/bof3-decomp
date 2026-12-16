#include "engine/game/00/game_00.h"

typedef enum SceneGeneFoundStep {
    SCENE_GENE_FOUND_SHOW     = 0,
    SCENE_GENE_FOUND_WAIT_END = 1,
} SceneGeneFoundStep;

/* func_801A83DC */
/* Sets the found gene's flag, shows the found-gene message and plays the XA stream with the BGM paused. */
/* func_801A83DC */
MATCH void Scene_RunGeneFound(void) {
    s8* state;

    state = &g_SaveData.scene_event.step;
    switch (*state) {
        case SCENE_GENE_FOUND_SHOW: {
            u8* game_state;
            game_state = &g_GameRequest;

            if (*game_state != GAME_REQUEST_MESSAGE) {
                /* kept as step + 0xC5C = g_SaveData.found_genes: the member's absolute address lengthens the function */
                SYS_SetFlag(state + 0xC5C, g_SaveData.scene_event.selection);
                strncpy((char*)g_TextVariables[0],
                        (char*)UI_MessageGetText((g_SaveData.scene_event.selection + 0x4172)), 8);
                g_TextVariable0Byte8 = 0;
                UI_MessageRequest(MSG_SYSTEM_FOUND_GENE);
                *game_state = GAME_REQUEST_MESSAGE;
                if (g_SaveData.snd_bgm_id != GAME_NONE) {
                    SND_BGMPause(g_SaveData.snd_bgm_id);
                }
                SND_XAStartStream(9, 1);
                *state = SCENE_GENE_FOUND_WAIT_END;
                return;
            }
            return;
        }
        case SCENE_GENE_FOUND_WAIT_END:
            if ((SND_XAIsIdle() & BYTE_MASK) && (g_GameRequest != GAME_REQUEST_MESSAGE)) {
                if (g_SaveData.snd_bgm_id != GAME_NONE) {
                    SND_BGMResume(g_SaveData.snd_bgm_id);
                }
                g_ScriptActor->header.flags = 0;
                Game_ClearScriptActive();
                g_SaveData.scene_event.mode      = SCENE_EVENT_NONE;
                *state                           = SCENE_GENE_FOUND_SHOW;
                g_SaveData.scene_event.selection = 0;
            }
            break;
    }
}
