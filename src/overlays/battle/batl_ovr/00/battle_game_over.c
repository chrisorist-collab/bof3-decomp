/* The game over screen: the party falls, the screen fades to black and the title returns. */
#include "hooks/viewport.h"
#include "batl_ovr_00.h"

static void Battle_DrawGameOverWipe(s32 x);

static void Battle_DrawGameOverArt(s32 shade);

static void Battle_DrawGameOverBanner(s32 shade);

static void Battle_DrawBlackScreen(void);

/* func_801EEC04 */
MATCH void Battle_DispatchGameOverStep(void) {
    SYS_DISPATCH_BYTE(g_BattleGameOverStepHandlers, g_Battle.ui_step);
}

/* GFX_PaletteCopy(0x1A) copies palette row 26 (0x80036C00), the BATL_OVR bank, into the
 * working palette and marks it for upload. */
/* func_801EEC40 */
MATCH static void Battle_StartGameOver(void) {
    u8* counter = &g_Battle.ui_step;

    UI_ModeSet(0x13);
    GFX_PaletteCopy(26);

    *counter += 1;
}

/* Puts the three party members on the game-over screen: gives each its script, its
 * start position from the table, and marks it drawn, then fades in and advances. */
/* func_801EEC7C */
MATCH static void Battle_PlaceGameOverParty(void) {
    u8* count;
    u8* step;

    if (!WINDOW_EFFECT_IDLE()) {
        return;
    }
    count                    = &g_BattlePartyCount;
    g_UIPanelTasks[0].active = 0;
    if (*count != 0) {
        SELF_SET(&g_Game.members[0]);
        Script_Request(g_Game.members[0].facing + 0x1C);
        g_Game.members[0].active_flags |= 0x80;
        g_Game.members[0].screen_x.value = g_BattleGameOverPartyPositions[*count - 1][0][0];
        g_Game.members[0].screen_y.value = g_BattleGameOverPartyPositions[*count - 1][0][1];
        g_Game.members[0].draw_layer     = 1;
        GFX_PaletteFreeFadeTarget(&g_Game.members[0]);
        if (*count >= 2) {
            SELF_SET(&g_Game.members[1]);
            Script_Request(g_Game.members[1].facing + 0x1C);
            g_Game.members[1].active_flags |= 0x80;
            g_Game.members[1].screen_x.value = g_BattleGameOverPartyPositions[*count - 1][1][0];
            g_Game.members[1].screen_y.value = g_BattleGameOverPartyPositions[*count - 1][1][1];
            g_Game.members[1].draw_layer     = 1;
            GFX_PaletteFreeFadeTarget(&g_Game.members[1]);
            if (*count == 3) {
                SELF_SET(&g_Game.members[2]);
                Script_Request(g_Game.members[2].facing + 0x1C);
                g_Game.members[2].active_flags |= 0x80;
                g_Game.members[2].screen_x.value = g_BattleGameOverPartyPositions[*count - 1][2][0];
                g_Game.members[2].screen_y.value = g_BattleGameOverPartyPositions[*count - 1][2][1];
                g_Game.members[2].draw_layer     = 1;
                GFX_PaletteFreeFadeTarget(&g_Game.members[2]);
            }
        }
    }
    Battle_ClearEnemyBattlers();
    Battle_ClearEffectSlots();
    UI_ModeSet(UI_MODE_LONG_FADE_IN);
    step = &g_BattleUIStep;
    *step += 1;
}

/* func_801EEEB8 */
MATCH static void Battle_WaitGameOverFade(void) {
    Battle_DrawBlackScreen();
    Battle_DrawGameOverArt(128);

    if (WINDOW_EFFECT_IDLE()) {
        g_Battle.step_counter = 44;
        g_BattleUIStep += 1;
    }
}

/* Grows the defeat bar and, on a held button, greys the battle overlay's palette row and its mirror before the long
 * fade out. */
/* func_801EEF10 */
MATCH static void Battle_RunDefeatFade(void) {
    u16* fade;
    u8*  step;
    u16  i;

    Battle_DrawBlackScreen();
    Battle_DrawGameOverArt(128);
    Battle_DrawGameOverBanner(128);

    fade = &g_Battle.step_counter;
    if (*fade < 244) {
        *fade += 4;
    }
    Battle_DrawGameOverWipe(*fade);

    if (g_PadStates[0].held != 0) {
        for (i = 0; i < AREA_PALETTE_COLORS; i++) {
            u16 color;
            u32 gray;
            u16 value;

            color = g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][i];
            gray  = (PSX_COLOR_R(color) + PSX_COLOR_G(color) + PSX_COLOR_B(color)) / 3U;
            value = gray | ((color & PSX_COLOR_STP_BIT) | (gray << 10) | (gray << 5));
            g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][i] = value;
        }
        for (i = 0; i < AREA_PALETTE_COLORS; i++) {
            u16 color;
            u32 gray;
            u16 value;

            color                      = GAME_PALETTE_MIRROR_U16[i];
            gray                       = (PSX_COLOR_R(color) + PSX_COLOR_G(color) + PSX_COLOR_B(color)) / 3U;
            value                      = gray | ((color & PSX_COLOR_STP_BIT) | (gray << 10) | (gray << 5));
            GAME_PALETTE_MIRROR_U16[i] = value;
        }
        g_GfxPalettePending = 1;
        UI_ModeSet(UI_MODE_LONG_FADE_OUT);
        step = &g_BattleUIStep;
        (*step)++;
    }
}

/* func_801EF0A8 */
MATCH static void Battle_UpdateGameOver(void) {
    Battle_DrawBlackScreen();
    Battle_DrawGameOverArt(128);
    Battle_DrawGameOverBanner(128);

    if (WINDOW_EFFECT_IDLE()) {
        PartyMember* members = g_Game.members;

        GFX_PaletteFreeFadeTarget(&members[0]);
        GFX_PaletteFreeFadeTarget(&members[1]);
        GFX_PaletteFreeFadeTarget(&members[2]);
        UI_PanelResetTasks();
        g_Battle.outcome.event_flags = 0;
        g_Battle.outcome.options     = 0;
        g_Battle.encounter           = BATTLE_ENC_RANDOM;
        g_Battle.phase.mode          = BATTLE_MODE_ENTRANCE;
        g_Battle.phase.step          = 0;
        g_Battle.phase.sub_step      = 0;
        g_Battle.ui_step             = 0;
        g_Battle.ui_mode             = 0;
        Battle_ClearEnemyBattlers();
        Battle_ClearEffectSlots();
        SND_Exit();
        SYS_ThreadReplace(SYS_StartFrontend);
    }
}

/* func_801EF180 */
MATCH static void Battle_DrawGameOverArt(s32 shade) {
    SPRT* sprt;
    s16   y;
    /* FAKE: keeps the last two sprites' x coordinate in retail register s1. */
    FAKE_REG(s16, x, "s1");

    y = 60;
    x = 272;

    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT_FRONT, GetTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 832, 256));

    sprt       = GFX_CURSOR(SPRT);
    sprt->clut = GetClut(0, 0x1FA);
    sprt->x0   = 16;
    sprt->v0   = 96;
    sprt->w    = 256;
    setRGB0(sprt, shade, shade, shade);
    sprt->y0 = y;
    sprt->u0 = 0;
    sprt->h  = 160;
    SetSprt(sprt);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(SPRT));

    sprt       = GFX_CURSOR(SPRT);
    sprt->clut = GetClut(0, 0x1FA);
    setRGB0(sprt, shade, shade, shade);
    setXY0(sprt, x, y);
    setUV0(sprt, 192, 0);
    setWH(sprt, 32, 96);
    SetSprt(sprt);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(SPRT));

    sprt       = GFX_CURSOR(SPRT);
    sprt->clut = GetClut(0, 0x1FA);
    setRGB0(sprt, shade, shade, shade);
    setXY0(sprt, x, 156);
    setUV0(sprt, 224, 0);
    setWH(sprt, 32, 64);
    SetSprt(sprt);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(SPRT));
}

/* func_801EF318 */
MATCH static void Battle_DrawBlackScreen(void) {
    TILE* tile;

    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT_FRONT,
                            GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    tile = GFX_CURSOR(TILE);
    SetTile(tile);
    setXY0(tile, HOOK_VIEWPORT_LEFT(), 0);
    setWH(tile, HOOK_VIEWPORT_WIDTH(), SCREEN_HEIGHT);
    setRGB0(tile, 0, 0, 0);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(TILE));
}

/* func_801EF3B4 */
MATCH static void Battle_DrawGameOverBanner(s32 shade) {
    SPRT* sprt;

    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT_FRONT, GetTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 832, 256));

    sprt       = GFX_CURSOR(SPRT);
    sprt->clut = GetClut(0, 0x1FA);
    setXY0(sprt, 76, 48);
    sprt->w = 168;
    setRGB0(sprt, shade, shade, shade);
    setUV0(sprt, 0, 0);
    sprt->h = 24;
    SetSprt(sprt);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(SPRT));
}

/* func_801EF47C */
MATCH static void Battle_DrawGameOverWipe(s32 x) {
    TILE*    tile;
    POLY_G4* poly;

    GFX_ADD_DRAW_MODE(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));

    tile = GFX_CURSOR(TILE);
    SetTile(tile);
    setXY0(tile, x + 32, 48);
    setWH(tile, 168, 24);
    setRGB0(tile, 0, 0, 0);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));

    GFX_ADD_DRAW_MODE(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, FONT_TPAGE_X, FONT_TPAGE_Y));

    poly = GFX_CURSOR(POLY_G4);
    SetPolyG4(poly);
    setRGB0(poly, 0, 0, 0);
    setRGB1(poly, 0xFF, 0xFF, 0xFF);
    setRGB2(poly, 0, 0, 0);
    setRGB3(poly, 0xFF, 0xFF, 0xFF);
    setXY4(poly, x, 48, x + 34, 48, x, 72, x + 34, 72);
    PSX_SET_SEMI_TRANSPARENT(poly);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
}

/* D_801EF5F8 */
Callback g_BattleGameOverStepHandlers[BATTLE_GAME_OVER_STEP_COUNT] = {
    Battle_StartGameOver, Battle_PlaceGameOverParty, Battle_WaitGameOverFade,
    Battle_RunDefeatFade, Battle_UpdateGameOver,
};

/* D_801EF60C */
s32 g_BattleGameOverPartyPositions[BATTLE_PARTY_CHARACTERS_COUNT][BATTLE_PARTY_CHARACTERS_COUNT]
                                  [BATTLE_GAME_OVER_COORD_COUNT] = {
                                      {{160, 132}, {0, 0},     {0, 0}    },
                                      {{128, 152}, {192, 112}, {0, 0}    },
                                      {{160, 122}, {112, 156}, {208, 148}}
};
