#include "engine/game/00/game_00.h"

/* func_801A802C */
MATCH void Scene_RunInn(void) {
    u16 id;

    switch (g_SaveData.scene_event.step) {
        case SCENE_INN_REST_FADE_OUT:
            Game_SetScriptActive();
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_SaveData.scene_event.step = SCENE_INN_REST_SLEEP;
            break;
        case SCENE_INN_REST_SLEEP:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            Char_RebuildPartyStats();
            SND_BGMPause(g_SaveData.snd_bgm_id);
            SND_XAStartStream(0, 1);
            g_SaveData.scene_event.step = SCENE_INN_REST_WAKE;
            break;
        case SCENE_INN_REST_WAKE:
            if ((SND_XAIsIdle() & BYTE_MASK) == 0) {
                break;
            }
            SND_BGMResume(g_SaveData.snd_bgm_id);
            UI_ModeSet(UI_MODE_FADE_IN);
            g_AreaDrawFlags             = AREA_DRAW_ALL_FLAGS;
            g_SaveData.scene_event.step = SCENE_INN_REST_FADE_IN;
            break;
        case SCENE_INN_REST_FADE_IN:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_SaveData.scene_event.step = SCENE_INN_SHOW_MESSAGE;
            break;
        case SCENE_INN_SAVE_WAIT_MESSAGE:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            Game_SetScriptActive();
            g_SaveData.scene_event.step = SCENE_INN_SAVE_OPEN;
            break;
        case SCENE_INN_SAVE_OPEN:
            g_MenuFontParam             = -2;
            g_ShopScreenType            = 1;
            g_GameMode                  = GAME_MODE_SHOP;
            g_MenuStep.step             = 0;
            g_ShopStockParam            = 0;
            g_SaveData.scene_event.step = SCENE_INN_SAVE_WAIT_CLOSE;
            break;
        case SCENE_INN_SAVE_WAIT_CLOSE:
            if (g_GameMode != GAME_MODE_FIELD) {
                break;
            }
            g_SaveData.scene_event.step = SCENE_INN_SHOW_MESSAGE;
            break;
        case SCENE_INN_SHOW_MESSAGE:
            id = g_SaveData.scene_event.selection;
            if ((u8)id != GAME_NONE) {
                MESSAGE_START_WAIT(id);
            }
            g_SaveData.scene_event.step = SCENE_INN_DONE;
            break;
        case SCENE_INN_DONE:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            Game_ClearScriptActive();
            g_SaveData.scene_event.mode      = SCENE_EVENT_NONE;
            g_SaveData.scene_event.step      = SCENE_INN_REST_FADE_OUT;
            g_SaveData.scene_event.selection = 0;
            break;
        case SCENE_INN_REST_SAVE_FADE_OUT:
            Game_SetScriptActive();
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_SaveData.scene_event.step = SCENE_INN_REST_SAVE_SLEEP;
            break;
        case SCENE_INN_REST_SAVE_SLEEP:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            Char_RebuildPartyStats();
            SND_BGMPause(g_SaveData.snd_bgm_id);
            SND_XAStartStream(0, 1);
            g_SaveData.scene_event.step = SCENE_INN_REST_SAVE_WAKE;
            break;
        case SCENE_INN_REST_SAVE_WAKE:
            if ((SND_XAIsIdle() & BYTE_MASK) == 0) {
                break;
            }
            SND_BGMResume(g_SaveData.snd_bgm_id);
            UI_ModeSet(UI_MODE_FADE_IN);
            g_AreaDrawFlags             = AREA_DRAW_ALL_FLAGS;
            g_SaveData.scene_event.step = SCENE_INN_REST_SAVE_FADE_IN;
            break;
        case SCENE_INN_REST_SAVE_FADE_IN:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_MenuFontParam             = -2;
            g_ShopScreenType            = 1;
            g_GameMode                  = GAME_MODE_SHOP;
            g_MenuStep.step             = 0;
            g_ShopStockParam            = 0;
            g_SaveData.scene_event.step = SCENE_INN_SAVE_OPEN;
            break;
    }
}
