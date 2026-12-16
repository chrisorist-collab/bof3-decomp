/* area037: one source file; the bytes show no boundary inside this image. */
#include "area037_13.h"

static u8  s_AreaWyndiaBannerCellX[AREA037_BANNER_COORD_COUNT];
static u8  s_AreaWyndiaBannerCellY[AREA037_BANNER_COORD_COUNT];
static s16 s_AreaWyndiaBannerZ[AREA037_BANNER_COUNT];
#include "platform/platform.h"

static void Area_WyndiaDrawBanner(void);

/* func_801F2C04 */
MATCH void Area_WyndiaBannerUpdate(void) {
    Actor* work;
    s32    dx;
    s32    dy;
    u8     cell_index;

    if (SELF(Actor)->header.step == 0) {
        SELF(Actor)->param.value = COORD_INT(SELF(Actor)->pos.x);
        work                     = SELF(Actor);
        work->pos.x.fixed        = ((s_AreaWyndiaBannerCellX[work->param.value] - 0x80) << 7) + 0x38;
        work->pos.y.fixed        = (s_AreaWyndiaBannerCellY[work->param.value] - 0x80) << 7;
        work->pos.z.fixed        = s_AreaWyndiaBannerZ[work->param.value];
        work->header.step += 1;
    }
    if (g_AreaDrawFlags & 0x4) {
        cell_index = SELF(Actor)->param.value;
        dx         = COORD_INT(g_AreaCamera.scroll_x) + 6;
        dx -= s_AreaWyndiaBannerCellX[cell_index];
        if (ABS(dx) < 0xB) {
            dy = COORD_INT(g_AreaCamera.scroll_y) + 6;
            dy -= s_AreaWyndiaBannerCellY[cell_index];
            if (ABS(dy) < 0xB) {
                Area_WyndiaDrawBanner();
            }
        }
    }
}

/* Draws the rotating petal fan around the actor: sixteen Gouraud quads whose radius and shade
 * follow the frame count. */
/* func_801F2D44 */
MATCH static void Area_WyndiaDrawBanner(void) {
    SVECTOR   position;
    SVECTOR   rotation;
    MATRIX    matrix;
    POLY_GT4* quad;
    s32       depth;
    s32       flag;
    s32       i;
    s32       angle;
    s32       shade;
    s32       j;
    s32       k;

    PushMatrix();
    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_BATTLE_SCENE, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256));
    rotation.vx = rotation.vy = 0;
    rotation.vz               = 0x40 - abs(0x80 - (s32)((g_FrameCount * 2) & BYTE_MASK));
    position.vx               = SELF(Actor)->pos.x.fixed;
    position.vy               = SELF(Actor)->pos.y.fixed;
    position.vz               = SELF(Actor)->pos.z.fixed;
    RotTrans(&position, (VECTOR*)matrix.t, &flag);
    RotMatrix(&rotation, &matrix);
    MulMatrix2(&g_CameraMatrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    for (i = 0; i < 16; i++) {
        quad = GFX_CURSOR(POLY_GT4);
        SetPolyGT4(quad);
        SetShadeTex(quad, 0);
        quad->tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 704, 256);
        setUV4(quad, 0x20 - i * 2, 0xC0, 0x1E - i * 2, 0xC0, 0x20 - i * 2, 0xD8, 0x1E - i * 2, 0xD8);
        quad->clut = getClut(240, 483);
        shade      = g_FrameCount * 512;
        shade      = rcos(i == 0 ? shade & ANGLE_MASK : (shade + (i - 1) * 512) & ANGLE_MASK);
        if (i == 0) {
            quad->b0 = GFX_COLOR_NEUTRAL;
        } else {
            s32 tint = (shade * (i - 1) >> 11) + 128;
            quad->b0 = tint;
        }
        quad->r0 = quad->g0 = quad->b0 = quad->b0;
        quad->r1 = quad->g1 = quad->b1 = quad->r2 = quad->g2 = quad->b2 =
            (rcos(((i + g_FrameCount) * 512) & 0xE00) * i >> 11) - 128;
        j        = i + 1;
        quad->r3 = quad->g3 = quad->b3 = (rcos(((j + g_FrameCount) * 512) & 0xE00) * j >> 11) - 128;

        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[2].vx = -i * 12;
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[3].vx = -j * 12;
        angle                                                 = g_FrameCount * 512;
        if (i == 0) {
            angle &= ANGLE_MASK;
        } else {
            angle = (angle - (i - 1) * 512) & ANGLE_MASK;
        }
        shade                     = rsin(angle);
        g_ScratchPadVectors[0].vy = i == 0 ? (s16)i : shade * (i - 1) >> 13;
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy =
            (u32)(rsin(((g_FrameCount - i) * 512) & 0xE00) * i) >> 13;
        k                         = i + 1;
        g_ScratchPadVectors[3].vy = rsin(((g_FrameCount - k) * 512) & 0xE00) * k >> 13;
        g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz = -144;
        g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz = 0;
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&quad->x0, (s32*)&quad->x1, (s32*)&quad->x2, (s32*)&quad->x3,
                      &depth, &flag);
        GFX_AddPrim(GFX_LAYER_BATTLE_SCENE, sizeof(POLY_GT4));
    }
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_BATTLE_SCENE, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256));
    PopMatrix();
}

/* Draws the eight glowing spokes of the ring at its fixed cell, 32 dots each, while the camera is within ten cells of it. */
/* func_801F31B0 */
MATCH void Area_WyndiaFountainDraw(void) {
    TILE_1* tile;
    s32     i;
    s32     j;
    s32     value;

    if ((g_AreaDrawFlags & AREA_DRAW_CELL_LAYERS) && abs(COORD_INT(g_AreaCamera.scroll_x) - 0x2D) < 0xB &&
        abs(COORD_INT(g_AreaCamera.scroll_y) - 0x23) < 0xB) {
        g_ScratchPad.screen[0] = -0x2980;
        g_ScratchPad.screen[1] = -0x2E80;
        for (j = 0; j < 8; j++) {
            if ((j & 3) == 0) {
                SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256), NULL);
                Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, (j >> 3) == 0, sizeof(DR_MODE));
            }
            for (i = 0; i < 32; i++) {
                tile = GFX_CURSOR(TILE_1);
                SetTile1(tile);
                PSX_SET_SEMI_TRANSPARENT(tile);
                value = (0x17F - ((i << 3) + (g_FrameCount & 0x7))) >> 1;
                setRGB0(tile, value / 4, value / 4, value);
                g_ScratchPadVectors[0].vx =
                    g_ScratchPad.screen[0] +
                    ((u32)(rsin(j * 0x200 - 0x100) * ((i << 4) + (g_FrameCount & 0xF)) * 5) >> 16);
                g_ScratchPadVectors[0].vy =
                    g_ScratchPad.screen[1] +
                    ((u32)(rcos(j * 0x200 - 0x100) * ((i << 4) + (g_FrameCount & 0xF)) * 5) >> 16);
                g_ScratchPadVectors[0].vz = -0x140 - (rsin(((i << 4) + (g_FrameCount & 0xF)) * 5) >> 5);
                gte_ldv0(g_ScratchPadVectors);
                gte_rtps();
                gte_stsxy2(&tile->x0);
                Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, (j >> 3) == 0, sizeof(TILE_1));
            }
        }
    }
}

/* func_801F3464 */
MATCH static void Area_AnswerFollowMe(void) {
    WORLD_ARM_ANSWER_MESSAGE_IDLE(MSG_AREA037_FOLLOW_ME, MSG_AREA037_DECLINED_COME_BACK);
}

/* Area_RingSlotsStart */
/* func_801F34A8 */
MATCH static void Area_AnswerMasterSubStep3(void) {
    WORLD_END_ANSWER_MESSAGE(3);
}

/* Area_StepSceneModes */
/* func_801F34D8 */
MATCH static void Area_AnswerMasterSubStep5(void) {
    WORLD_END_ANSWER_MESSAGE(5);
}

/* func_801F3508 */
MATCH static void Area_AnswerDeclinedComeBack(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA037_DECLINED_COME_BACK);
}

/* func_801F354C */
MATCH static void Area_AnswerComeBack(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA037_DECLINED_COME_BACK);
}

/* func_801F3590 */
MATCH static void Area_AnswerAskSure(void) {
    WORLD_ARM_ANSWER_MESSAGE_IDLE(MSG_AREA037_ASK_SURE, MSG_AREA037_DECLINED_LET_ME_KNOW);
}

/* func_801F35D4 */
MATCH static void Area_AnswerDeclinedLetMeKnow(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA037_DECLINED_LET_ME_KNOW);
}

/* func_801F3618 */
MATCH static void Area_AnswerLetMeKnow(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA037_DECLINED_LET_ME_KNOW);
}

/* func_801F365C */
MATCH static void Area_AnswerThanksGoodLuck(void) {
    WORLD_ARM_ANSWER_MESSAGE_IDLE(MSG_AREA037_THANKS_GOOD_LUCK, MSG_AREA037_DECLINED_SEE_YOU);
}

/* func_801F36A0 */
MATCH static void Area_AnswerDeclinedSeeYou(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA037_DECLINED_SEE_YOU);
}

/* func_801F36E4 */
MATCH static void Area_AnswerSeeYou(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA037_DECLINED_SEE_YOU);
}

/* func_801F3728 */
MATCH static void Area_AnswerAcceptedGoodLuck(void) {
    WORLD_ARM_ANSWER_MESSAGE_IDLE(MSG_AREA037_ACCEPTED_GOOD_LUCK, MSG_AREA037_DECLINED_SEE_AROUND);
}

/* func_801F376C */
MATCH static void Area_AnswerDeclinedSeeAround(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA037_DECLINED_SEE_AROUND);
}

/* func_801F37B0 */
MATCH static void Area_AnswerSeeAround(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA037_DECLINED_SEE_AROUND);
}

/* func_801F37F4 */
MATCH static void Area_AnswerGameInvitation(void) {
    s8 sel;

    sel = g_UIMessageChoice;
    if (sel == 0) {
        MESSAGE_REQUEST_CLEAR();
        g_ScriptVars[3] = 0x64;
        Scene_SetupParty(3);
    } else {
        g_UIMessageState.request = MSG_AREA037_GAME_DECLINED_COME_BACK;
        g_ScriptVars[3]          = 0;
    }
}

/* func_801F3854 */
MATCH static void Area_AnswerHideSeekChoice(void) {
    s8 choice = g_UIMessageChoice;

    if (choice == 0) {
        Game_SetScriptActive();
        g_SaveData.scene_event.mode = AREA_ORIGIN_OFFSET;
        MESSAGE_REQUEST_CLEAR();
    } else if (choice == 1) {
        MESSAGE_REQUEST_CLEAR();
        g_ScriptVars[3] = 0x64;
    } else if (choice == 2) {
        MESSAGE_REQUEST_CLEAR();
        g_ScriptVars[3] = 0x5F;
    }
}

/* func_801F38DC */
MATCH void Area_WyndiaHideSeekEvent(void) {
    s8* state;
    u8* request;

    state = &g_SaveData.scene_event.step;
    switch (*state) {
        case 0:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                SYS_SetFlag(state + 0x63C, 114);
                Game_RequestAreaChange(AREA_ID_WYNDIA_LOWER, TO_COORD_HALF(44), TO_COORD(39), FACING_UP);
                g_GameRequestType = 0xFE;
                *state            = *state + 1;
            }
            break;
        case 1:
            request = &g_GameRequest;
            if (*request == GAME_REQUEST_IDLE) {
                UI_MessageStartArea(MSG_AREA037_GAME_READY);
                *request = GAME_REQUEST_MESSAGE;
                *state   = *state + 1;
            }
            break;
        case 2:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                UI_ModeSet(UI_MODE_FADE_IN);
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                *state          = *state + 1;
            }
            break;
        case 3:
            if (WINDOW_EFFECT_IDLE()) {
                Game_ClearScriptActive();
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                *state                      = 0;
                g_ScriptVars[3]             = 0;
            }
            break;
    }
}

/* func_801F3A34 */
MATCH static s32 Area_StartMasterEvent(void) {
    Game_SetScriptActive();
    g_SaveData.scene_event.mode      = 4;
    g_SaveData.scene_event.selection = 11;
    return 0;
}

/* func_801F3A6C */
MATCH static s32 Area_StartMasterLang(void) {
    Game_SetScriptActive();
    g_SaveData.scene_event.mode      = 4;
    g_SaveData.scene_event.selection = 12;
    return 0;
}

/* func_801F3AA4 */
MATCH static s32 Area_StartMasterWynn(void) {
    Game_SetScriptActive();
    g_SaveData.scene_event.mode      = 4;
    g_SaveData.scene_event.selection = 14;
    return 0;
}

/* func_801F3ADC */
MATCH static s32 Area_StartMasterLee(void) {
    Game_SetScriptActive();
    g_SaveData.scene_event.mode      = 4;
    g_SaveData.scene_event.selection = 13;
    return 0;
}

/* func_801F3B14 */
MATCH static void Area_ToggleScrollLock(void) {
    g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
}

/* D_801F3B34 */
static u8  s_AreaWyndiaBannerCellX[AREA037_BANNER_COORD_COUNT] ALIGNED(4) = {26, 27, 0, 0};
/* D_801F3B38 */
static u8  s_AreaWyndiaBannerCellY[AREA037_BANNER_COORD_COUNT] ALIGNED(4) = {46, 33, 0, 0};
/* D_801F3B3C */
static s16 s_AreaWyndiaBannerZ[AREA037_BANNER_COUNT] ALIGNED(4)           = {-840, -1224};
/* D_801F3B40 */
static u32 s_AreaWyndiaUnusedFlags[AREA037_UNUSED_FLAG_COUNT] ALIGNED(4)  = {1, 1, 1, 0, 0, 0, 0, 1};

u8 g_AreaExits[AREA037_EXITS_SIZE] = {
    27,  52,  37,  0,  0,   111, 128, 65,  1,   2,   7,   0,   112, 65,  37,  0,   0,  28, 128, 52,  1,   2,   3,
    0,   27,  49,  37, 0,   0,   111, 128, 58,  1,   2,   7,   0,   112, 58,  37,  0,  0,  28,  128, 49,  1,   2,
    3,   0,   27,  46, 37,  0,   0,   111, 128, 51,  1,   2,   7,   0,   112, 51,  37, 0,  0,   28,  128, 46,  1,
    2,   3,   0,   13, 39,  37,  0,   0,   111, 128, 7,   1,   2,   7,   0,   112, 7,  37, 0,   0,   14,  128, 39,
    1,   2,   3,   0,  102, 2,   37,  0,   0,   76,  128, 57,  1,   2,   7,   0,   77, 57, 37,  0,   0,   103, 128,
    2,   1,   2,   3,  0,   28,  38,  37,  0,   0,   84,  128, 27,  1,   2,   7,   0,  85, 27,  37,  0,   0,   29,
    128, 38,  1,   2,  3,   0,   28,  33,  37,  0,   0,   85,  128, 5,   1,   2,   7,  0,  86,  5,   37,  0,   0,
    29,  128, 33,  1,  2,   3,   0,   49,  24,  37,  0,   0,   111, 128, 31,  1,   2,  7,  0,   112, 31,  37,  0,
    0,   50,  128, 24, 1,   2,   3,   0,   1,   46,  38,  0,   0,   49,  128, 44,  1,  4,  7,   0,   6,   54,  56,
    0,   128, 152, 0,  53,  0,   2,   1,   0,   32,  67,  45,  0,   0,   31,  0,   30, 0,  4,   4,   0};

u8 g_AreaUnk2C[AREA037_UNK2C_SIZE] = {83, 2,  1,   2, 30, 14,  0, 0, 80,  25, 1, 2, 1,  128, 0, 0,
                                      75, 66, 135, 2, 1,  128, 0, 0, 107, 49, 1, 2, 31, 3,   0, 0};

u8 g_AreaSetupStream[AREA037_SETUPSTREAM_SIZE] = {
    244, 0,  246, 1,   246, 2,  246, 3,   246, 4,  246, 5,  246, 6,  246, 7,  244, 8,   246, 0,  16, 0,  252, 0,
    3,   3,  0,   13,  0,   26, 6,   0,   0,   8,  128, 18, 17,  1,  7,   0,  3,   3,   0,   12, 1,  16, 6,   0,
    0,   8,  128, 12,  17,  1,  125, 0,   5,   5,  0,   20, 0,   20, 3,   2,  0,   0,   128, 10, 21, 1,  125, 0,
    5,   5,  0,   28,  0,   23, 3,   2,   0,   0,  0,   8,  17,  1,  4,   0,  3,   3,   0,   18, 0,  15, 6,   0,
    0,   24, 128, 21,  17,  1,  5,   0,   3,   3,  0,   16, 0,   15, 6,   0,  0,   8,   128, 22, 17, 1,  3,   0,
    3,   3,  0,   18,  1,   22, 6,   0,   0,   24, 128, 13, 16,  1,  175, 0,  3,   3,   0,   24, 0,  26, 6,   0,
    0,   8,  128, 20,  17,  1,  9,   0,   3,   3,  0,   36, 1,   21, 6,   0,  0,   24,  128, 11, 16, 1,  0,   0,
    3,   3,  0,   29,  0,   43, 6,   0,   0,   24, 0,   14, 16,  0,  144, 0,  3,   3,   0,   31, 0,  65, 6,   0,
    0,   24, 0,   15,  16,  0,  144, 0,   3,   3,  0,   36, 0,   65, 6,   0,  0,   24,  128, 9,  17, 0,  56,  0,
    3,   3,  1,   22,  1,   40, 6,   0,   0,   8,  0,   17, 16,  1,  3,   0,  3,   3,   0,   50, 0,  53, 6,   0,
    0,   24, 128, 19,  240, 0,  3,   241, 2,   21, 241, 2,  20,  21, 0,   8,  0,   3,   3,   0,  45, 0,  39,  6,
    0,   0,  0,   128, 0,   1,  2,   249, 0,   3,  3,   0,  42,  0,  37,  4,  3,   0,   0,   0,  19, 3,  5,   1,
    183, 0,  3,   3,   0,   48, 0,   33,  4,   3,  0,   0,  0,   20, 4,   1,  2,   250, 0,   3,  3,  0,  46,  0,
    43,  4,  3,   0,   0,   0,  21,  5,   253, 19, 0,   8,  0,   3,  3,   0,  37,  0,   15,  6,  0,  0,  0,   128,
    1,   23, 2,   249, 0,   3,  3,   0,   54,  0,  23,  6,  0,   0,  0,   128};

/* D_801F3DC4 */
u8 g_AreaWyndiaLowerSetupStream1[AREA037_WYNDIALOWERSETUPSTREAM1_SIZE] = {
    2,   23, 1,  183, 0,   3,  3, 0,   23, 0,   43,  6,   0,  0,   0,  128, 3,  21, 2,  250, 0,   3,  3, 0,
    23,  0,  58, 6,   0,   0,  0, 128, 4,  254, 253, 240, 3,  1,   5,  0,   8,  0,  3,  3,   0,   45, 0, 39,
    4,   3,  0,  0,   0,   47, 6, 253, 21, 0,   8,   0,   3,  3,   0,  45,  0,  39, 6,  0,   0,   0,  0, 47,
    254, 1,  2,  249, 0,   3,  3, 0,   42, 0,   37,  4,   3,  0,   0,  0,   48, 1,  5,  1,   183, 0,  3, 3,
    0,   48, 0,  33,  4,   3,  0, 0,   0,  49,  2,   17,  2,  250, 0,  3,   3,  0,  46, 0,   43,  3,  3, 0,
    0,   0,  50, 254, 253, 21, 0, 8,   0,  3,   3,   0,   45, 0,   39, 6,   0,  0,  0,  128};

/* D_801F3E50 */
u8 g_AreaWyndiaLowerSetupStream2[AREA037_WYNDIALOWERSETUPSTREAM2_SIZE] = {
    15,  1,   2,   249, 0,   3,   3,   0,   42,  0,   37,  4,   3,   0,   0,   128, 16,  1,   5,   1,   183, 0,   3,
    3,   0,   48,  0,   33,  4,   3,   0,   0,   128, 17,  2,   17,  2,   250, 0,   3,   3,   0,   46,  0,   43,  3,
    3,   0,   0,   0,   21,  254, 248, 246, 1,   16,  0,   254, 0,   3,   3,   0,   80,  0,   2,   6,   0,   0,   24,
    128, 7,   16,  0,   255, 0,   3,   3,   0,   77,  0,   4,   6,   0,   0,   8,   128, 8,   248, 246, 2,   83,  0,
    5,   3,   3,   0,   78,  0,   27,  6,   0,   0,   64,  0,   24,  0,   0,   5,   248, 246, 3,   16,  0,   33,  0,
    3,   3,   0,   84,  0,   66,  6,   0,   0,   8,   128, 14,  248, 246, 4,   80,  0,   253, 3,   3,   0,   107, 0,
    3,   6,   0,   0,   88,  0,   1,   0,   1,   5,   16,  1,   156, 0,   3,   3,   0,   107, 0,   8,   6,   0,   0,
    72,  128, 6,   17,  1,   6,   0,   3,   3,   0,   106, 0,   8,   6,   0,   0,   88,  128, 5,   248, 246, 5,   80,
    1,   191, 3,   3,   0,   107, 0,   30,  6,   0,   0,   88,  0,   28,  0,   3,   0,   248, 246, 6,   246, 7,   246,
    8,   80,  0,   32,  3,   3,   0,   105, 0,   50,  6,   0,   0,   72,  0,   25,  0,   0,   2,   80,  0,   251, 3,
    3,   0,   105, 0,   57,  6,   0,   0,   72,  0,   26,  0,   0,   3,   80,  1,   9,   3,   3,   0,   105, 0,   66,
    6,   0,   0,   72,  0,   27,  0,   0,   4,   248, 245, 248, 246, 8,   246, 9,   246, 10,  246, 11,  246, 12,  246,
    13,  246, 14,  246, 15,  244, 8,   246, 0,   16,  0,   144, 0,   3,   3,   0,   36,  0,   65,  6,   0,   0,   24,
    0,   65,  16,  0,   144, 0,   3,   3,   0,   31,  0,   65,  6,   0,   0,   24,  0,   66,  16,  1,   0,   0,   3,
    3,   0,   23,  0,   57,  6,   0,   0,   24,  0,   68,  17,  0,   176, 0,   3,   3,   5,   18,  0,   18,  6,   0,
    0,   0,   0,   69,  17,  0,   56,  0,   3,   3,   1,   22,  0,   40,  6,   0,   0,   8,   0,   73,  19,  1,   125,
    0,   10,  10,  0,   30,  0,   20,  3,   2,   0,   0,   0,   63,  17,  1,   125, 0,   7,   7,   0,   21,  0,   21,
    3,   2,   0,   0,   0,   64,  16,  0,   252, 0,   3,   3,   0,   15,  5,   22,  6,   0,   0,   8,   0,   78,  21,
    0,   8,   0,   3,   3,   0,   27,  5,   62,  3,   3,   0,   0,   0,   79,  21,  0,   6,   0,   3,   3,   5,   12,
    5,   27,  6,   0,   0,   0,   0,   80,  5,   1,   183, 0,   3,   3,   5,   13,  5,   27,  4,   3,   0,   0,   0,
    81,  7,   16,  0,   32,  0,   3,   3,   0,   12,  0,   14,  6,   0,   0,   24,  0,   82,  17,  1,   7,   0,   3,
    3,   0,   11,  0,   16,  6,   0,   0,   8,   0,   83,  17,  1,   4,   0,   3,   3,   5,   18,  0,   15,  6,   0,
    0,   24,  0,   67,  16,  0,   33,  0,   3,   3,   0,   31,  0,   16,  6,   0,   0,   24,  0,   86,  16,  1,   156,
    0,   3,   3,   0,   26,  5,   19,  6,   0,   0,   24,  0,   75,  16,  0,   255, 0,   3,   3,   0,   50,  0,   53,
    6,   0,   0,   24,  0,   77,  241, 12,  114, 0,   2,   161, 0,   3,   3,   1,   44,  0,   39,  4,   2,   0,   88,
    0,   172, 8,   0,   2,   163, 0,   3,   3,   0,   43,  0,   38,  4,   2,   0,   88,  0,   184, 9,   0,   2,   164,
    0,   3,   3,   0,   46,  0,   38,  4,   2,   0,   88,  0,   183, 10,  0,   2,   162, 0,   3,   3,   1,   47,  0,
    38,  4,   2,   0,   88,  0,   182, 11,  253, 241, 12,  113, 240, 12,  109, 16,  2,   161, 0,   3,   3,   1,   44,
    0,   39,  6,   0,   0,   88,  192, 27,  254, 240, 12,  110, 16,  2,   163, 0,   3,   3,   0,   43,  0,   38,  6,
    0,   0,   88,  192, 28,  254, 240, 12,  111, 16,  2,   164, 0,   3,   3,   0,   46,  0,   38,  6,   0,   0,   88,
    192, 29,  254, 240, 12,  112, 16,  2,   162, 0,   3,   3,   1,   47,  0,   38,  6,   0,   0,   88,  192, 30,  254,
    253, 16,  2,   161, 0,   3,   3,   1,   44,  0,   39,  6,   0,   0,   88,  192, 23,  16,  2,   163, 0,   3,   3,
    0,   43,  0,   38,  6,   0,   0,   88,  192, 24,  16,  2,   164, 0,   3,   3,   0,   46,  0,   38,  6,   0,   0,
    88,  192, 25,  16,  2,   162, 0,   3,   3,   1,   47,  0,   38,  6,   0,   0,   88,  192, 26,  254, 254, 248, 246,
    1,   16,  0,   154, 0,   3,   3,   0,   79,  0,   5,   6,   0,   0,   72,  0,   74,  248, 246, 2,   83,  0,   5,
    3,   3,   0,   78,  5,   28,  6,   0,   0,   64,  0,   76,  0,   0,   5,   23,  0,   58,  0,   3,   3,   0,   80,
    5,   29,  6,   0,   0,   64,  0,   62,  248, 246, 3,   16,  0,   154, 0,   3,   3,   0,   86,  0,   66,  6,   0,
    0,   72,  0,   85,  248, 246, 4,   17,  1,   4,   0,   3,   3,   5,   107, 0,   8,   6,   0,   0,   88,  0,   84,
    80,  0,   253, 3,   3,   5,   106, 0,   3,   6,   0,   0,   88,  0,   72,  0,   1,   5,   248, 246, 5,   80,  1,
    191, 3,   3,   5,   106, 0,   30,  6,   0,   0,   88,  0,   87,  0,   3,   0,   248, 246, 6,   246, 7,   246, 8,
    80,  0,   32,  3,   3,   0,   105, 5,   49,  6,   0,   0,   72,  0,   88,  0,   0,   2,   80,  0,   251, 3,   3,
    0,   105, 5,   56,  6,   0,   0,   72,  0,   89,  0,   0,   3,   80,  1,   9,   3,   3,   0,   105, 5,   66,  6,
    0,   0,   72,  0,   90,  0,   0,   4,   248, 245, 248, 245, 240, 8,   0,   224, 24,  0,   0,   0,   0,   25,  224,
    24,  0,   1,   0,   0,   25,  224, 24,  0,   45,  0,   35,  104, 254, 255};

u8 g_AreaScript0[AREA037_SCRIPT0_SIZE] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA037_SCRIPT1_SIZE] = {58, 46, 46, 30, 30, 78, 78, 62, 60, 11, 0, 0};

u8 g_AreaScript2[AREA037_SCRIPT2_SIZE] = {26, 78, 78, 62, 62, 46, 46, 30, 28, 11, 0, 0};

u8 g_AreaScript3[AREA037_SCRIPT3_SIZE] = {57, 4,   2,  3,  64, 10, 64,  0,  10, 0,   2, 246, 1,  41, 4,   2,   3,  64,
                                          10, 64,  1,  10, 1,  2,  246, 11, 25, 4,   2, 3,   64, 10, 64,  2,   10, 2,
                                          2,  246, 11, 73, 4,  2,  3,   64, 10, 64,  3, 10,  3,  2,  246, 11,  57, 4,
                                          2,  3,   64, 10, 64, 4,  10,  4,  2,  246, 9, 11,  10, 10, 56,  255, 0,  0};

u8 g_AreaScript4[AREA037_SCRIPT4_SIZE] = {25, 4,   2,  3,  64, 10, 64,  0,  10, 0,   2, 246, 1,  73, 4,   2,   3,  64,
                                          10, 64,  1,  10, 1,  2,  246, 11, 57, 4,   2, 3,   64, 10, 64,  2,   10, 2,
                                          2,  246, 11, 41, 4,  2,  3,   64, 10, 64,  3, 10,  3,  2,  246, 11,  25, 4,
                                          2,  3,   64, 10, 64, 4,  10,  4,  2,  246, 9, 11,  10, 10, 56,  255, 0,  0};

u8 g_AreaScript5[AREA037_SCRIPT5_SIZE] = {10, 0, 231, 3, 4, 2, 3, 64, 1, 64, 0, 10, 1, 24, 95, 227, 31, 162, 255, 0};

u8 g_AreaScript6[AREA037_SCRIPT6_SIZE] = {161, 4,  72, 95,  227, 41,  56,  95, 227, 42, 162, 161, 7, 72,
                                          161, 11, 56, 227, 45,  162, 161, 15, 226, 0,  47,  255, 0, 0};

u8 g_AreaScript7[AREA037_SCRIPT7_SIZE] = {26, 76, 60, 44, 26, 11, 0, 0};

u8 g_AreaScript8[AREA037_SCRIPT8_SIZE] = {10,  0,   173, 100, 14,  1,   1,  1,  227, 174, 10,  1,   14,  0, 1,   1,
                                          172, 99,  10,  2,   80,  4,   95, 6,  64,  3,   64,  4,   10,  3, 217, 227,
                                          189, 172, 0,   226, 0,   172, 1,  64, 0,   10,  4,   6,   100, 6, 64,  2,
                                          64,  5,   10,  5,   217, 14,  1,  1,  1,   227, 180, 227, 175, 1, 64,  1};

u8 g_AreaScript9[AREA037_SCRIPT9_SIZE] = {173, 99, 14, 1, 1, 1, 227, 176, 14, 0, 1, 1, 172, 98, 226, 0, 184, 11, 0, 0};

u8 g_AreaScript10[AREA037_SCRIPT10_SIZE] = {173, 98, 14,  1,  1,   1, 227, 177, 14, 0,
                                            1,   1,  172, 97, 226, 0, 183, 11,  0,  0};

u8 g_AreaScript11[AREA037_SCRIPT11_SIZE] = {173, 97, 14,  1,  1,   1,   227, 178, 14,  0,
                                            1,   1,  172, 96, 227, 179, 226, 0,   182, 11};

u8* g_AreaScripts[AREA037_SCRIPTS_SIZE] = {g_AreaScript0, g_AreaScript1, g_AreaScript2,  g_AreaScript3,
                                           g_AreaScript4, g_AreaScript5, g_AreaScript6,  g_AreaScript7,
                                           g_AreaScript8, g_AreaScript9, g_AreaScript10, g_AreaScript11};

u8 g_AreaScript14_0[AREA037_SCRIPT14_0_SIZE] = {194, 0, 1, 0};

u8 g_AreaScript14_1[AREA037_SCRIPT14_1_SIZE] = {2, 0, 1, 2, 3, 0, 0, 0};

u8 g_AreaScript14_2[AREA037_SCRIPT14_2_SIZE] = {2, 0, 1, 4, 5, 0, 0, 0};

u8 g_AreaScript14_3[AREA037_SCRIPT14_3_SIZE] = {195, 6, 6, 6};

u8 g_AreaScript14_4[AREA037_SCRIPT14_4_SIZE] = {3, 8, 4, 7, 7, 8, 9, 0};

u8 g_AreaScript14_5[AREA037_SCRIPT14_5_SIZE] = {145, 0,   35,  159, 227, 30, 162, 147, 0,   28,
                                                159, 162, 161, 3,   147, 0,  28,  159, 162, 255};

u8 g_AreaScript14_6[AREA037_SCRIPT14_6_SIZE] = {161, 1, 147, 0, 28, 159, 161, 3, 147, 0, 28, 159, 255, 0, 0, 0};

u8 g_AreaScript14_7[AREA037_SCRIPT14_7_SIZE] = {13, 45, 0,   40, 0,   24, 161, 6,   147, 0,   28,  159,
                                                95, 95, 227, 34, 145, 0,  28,  159, 14,  29,  0,   0,
                                                82, 14, 1,   0,  0,   82, 2,   246, 1,   162, 216, 0};

u8 g_AreaScript14_8[AREA037_SCRIPT14_8_SIZE] = {13, 45, 0,  38,  0,  24,  161, 5, 218, 32, 80,  40, 80, 48,
                                                80, 56, 80, 227, 33, 162, 161, 7, 160, 0,  239, 0,  0,  0};

u8 g_AreaScript14_9[AREA037_SCRIPT14_9_SIZE] = {13,  45,  0,   40,  0, 24,  161, 2,  227, 39,  162, 161, 5,   149, 0,
                                                28,  159, 162, 161, 8, 147, 0,   28, 159, 162, 161, 10,  72,  162, 161,
                                                12,  14,  35,  0,   0, 82,  14,  7,  0,   0,   82,  2,   246, 1,   162,
                                                161, 14,  14,  35,  0, 0,   82,  14, 7,   0,   0,   82,  162, 216, 0};

u8 g_AreaScript14_10[AREA037_SCRIPT14_10_SIZE] = {
    13,  43,  0, 40,  0,  24, 161, 3,   26, 40,  14, 31,  0,   0,   82,  14,  3,   0,  0,   82,  227, 40,
    162, 161, 6, 147, 0,  28, 159, 227, 43, 162, 95, 227, 44,  162, 161, 9,   228, 58, 42,  162, 161, 13,
    14,  31,  0, 0,   82, 14, 3,   0,   0,  82,  95, 24,  228, 227, 46,  162, 161, 15, 239, 0};

u8 g_AreaScript14_11[AREA037_SCRIPT14_11_SIZE] = {173, 0, 239, 0};

u8 g_AreaScript14_12[AREA037_SCRIPT14_12_SIZE] = {
    13, 32,  0,  63,  0,   24,  30,  30, 222, 0,   28,  28,  228, 32,  40,  48, 56,  227, 208, 162, 161, 2,   14,
    33, 0,   0,  84,  14,  5,   0,   0,  82,  227, 209, 162, 161, 4,   14,  83, 0,   0,   253, 162, 161, 7,   14,
    88, 0,   0,  253, 88,  162, 161, 10, 14,  5,   0,   0,   253, 162, 161, 13, 14,  92,  0,   0,   253, 162, 161,
    17, 228, 48, 162, 161, 19,  14,  32, 0,   0,   84,  14,  4,   0,   0,   82, 160, 25,  161, 25,  239, 0,   0};

u8 g_AreaScript14_14[AREA037_SCRIPT14_14_SIZE] = {
    13, 31,  5,   64,  5,   24, 31,  26,  31,  26,  161, 1,  146, 0,   38,  159, 161, 3,  148, 0,
    36, 159, 161, 5,   147, 0,  38,  159, 162, 161, 9,   32, 40,  161, 11,  14,  47,  0,  0,   84,
    14, 3,   0,   0,   82,  14, 39,  0,   0,   84,  14,  3,  0,   0,   82,  162, 161, 14, 228, 32,
    24, 161, 15,  147, 0,   38, 159, 14,  29,  0,   0,   84, 14,  1,   0,   0,   82,  14, 29,  0,
    0,  84,  14,  1,   0,   0,  82,  228, 16,  72,  64,  56, 63,  63,  235, 162, 161, 25, 239, 0};

u8 g_AreaScript14_13[AREA037_SCRIPT14_13_SIZE] = {
    13,  33,  5,   64,  5,   24, 31,  26,  31,  26,  161, 1,   146, 0,   44,  159, 162, 161, 3,   148,
    0,   40,  159, 14,  107, 0,  0,   253, 227, 210, 14,  1,   0,   0,   82,  162, 161, 6,   228, 16,
    72,  162, 161, 8,   16,  24, 227, 211, 162, 161, 9,   16,  72,  162, 161, 12,  147, 0,   48,  159,
    162, 161, 14,  16,  24,  95, 227, 213, 162, 161, 16,  16,  72,  64,  56,  14,  103, 0,   0,   253,
    95,  95,  162, 161, 18,  14, 107, 0,   0,   253, 227, 214, 162, 161, 25,  239};

u8* g_AreaScripts14[AREA037_SCRIPTS14_SIZE] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,
    g_AreaScript14_5,  g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9,
    g_AreaScript14_10, g_AreaScript14_11, g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14};

u8 g_AreaSetupChain0[AREA037_SETUPCHAIN0_SIZE] = {208, 0, 0, 29, 208, 8, 128, 0, 255, 0, 0, 0};

u8 g_AreaSetupChain1[AREA037_SETUPCHAIN1_SIZE] = {208, 0, 0, 35, 208, 8, 128, 1, 255, 0, 0, 0};

u8 g_AreaSetupChain2[AREA037_SETUPCHAIN2_SIZE] = {208, 0, 0, 36, 208, 8, 128, 2, 255, 0, 0, 0};

u8 g_AreaSetupChain3[AREA037_SETUPCHAIN3_SIZE] = {208, 0, 0, 37, 208, 8, 128, 3, 255, 0, 0, 0};

u8 g_AreaSetupChain4[AREA037_SETUPCHAIN4_SIZE] = {208, 0, 0, 38, 208, 8, 128, 4, 255, 0, 0, 0};

u8 g_AreaSetupChain5[AREA037_SETUPCHAIN5_SIZE] = {244, 0, 246, 1,   246, 2, 246, 3,  246, 4,   246, 5, 208, 0,
                                                  0,   3, 248, 247, 208, 0, 0,   52, 248, 245, 255, 0, 0,   0};

u8 g_AreaSetupChain6[AREA037_SETUPCHAIN6_SIZE] = {244, 0, 246, 1,   246, 2, 246, 3,  246, 4,   246, 5, 208, 0,
                                                  0,   2, 248, 247, 208, 0, 0,   53, 248, 245, 255, 0, 0,   0};

u8 g_AreaSetupChain7[AREA037_SETUPCHAIN7_SIZE] = {244, 0,  246, 1,   246, 2, 246, 3,  246, 4,   246, 5, 208, 0,
                                                  0,   22, 248, 247, 208, 0, 0,   54, 248, 245, 255, 0, 0,   0};

u8 g_AreaSetupChain8[AREA037_SETUPCHAIN8_SIZE] = {244, 0,  246, 1,   246, 2, 246, 3,  246, 4,   246, 5, 208, 0,
                                                  0,   23, 248, 247, 208, 0, 0,   55, 248, 245, 255, 0, 0,   0};

u8 g_AreaSetupChain9[AREA037_SETUPCHAIN9_SIZE] = {244, 0,  246, 1,   246, 2, 246, 3,  246, 4,   246, 5, 208, 0,
                                                  0,   16, 248, 247, 208, 0, 0,   56, 248, 245, 255, 0, 0,   0};

u8 g_AreaSetupChain10[AREA037_SETUPCHAIN10_SIZE] = {
    244, 0,   246, 1, 246, 2,   246, 3, 246, 4, 246, 5,  208, 0,   0,   7, 248, 246, 6,   246, 7,   246,
    8,   208, 0,   0, 57,  248, 246, 9, 208, 0, 0,   64, 248, 247, 208, 0, 255, 255, 248, 245, 255, 0};

u8 g_AreaSetupChain11[AREA037_SETUPCHAIN11_SIZE] = {244, 0,   246, 1,  246, 2,   246, 3, 246, 4,  246, 5,   208, 0,   0,
                                                    13,  248, 246, 6,  246, 7,   246, 8, 208, 0,  0,   58,  248, 246, 9,
                                                    208, 0,   0,   68, 248, 247, 208, 0, 0,   13, 248, 245, 255, 0};

u8 g_AreaSetupChain12[AREA037_SETUPCHAIN12_SIZE] = {
    244, 0,   246, 1, 246, 2,   246, 3, 246, 4, 246, 5,  208, 0,   0,   6, 248, 246, 6,   246, 7,   246,
    8,   208, 0,   0, 61,  248, 246, 9, 208, 0, 0,   63, 248, 247, 208, 0, 255, 255, 248, 245, 255, 0};

u8 g_AreaSetupChain13[AREA037_SETUPCHAIN13_SIZE] = {244, 0,  246, 1,   246, 2, 246, 3,  246, 4,   246, 5, 208, 0,
                                                    0,   11, 248, 247, 208, 0, 0,   60, 248, 245, 255, 0, 0,   0};

u8 g_AreaSetupChain14[AREA037_SETUPCHAIN14_SIZE] = {244, 0, 246, 1,   246, 2, 246, 3,  246, 4,   246, 5, 208, 0,
                                                    0,   4, 248, 247, 208, 0, 0,   59, 248, 245, 255, 0, 0,   0};

u8 g_AreaSetupChain15[AREA037_SETUPCHAIN15_SIZE] = {244, 0,   246, 1,   246, 2, 246, 3,   246, 4,   246, 5,   246, 6,
                                                    246, 7,   246, 8,   208, 0, 0,   20,  248, 246, 9,   208, 0,   0,
                                                    70,  248, 247, 208, 0,   0, 20,  248, 245, 255, 0,   0};

u8 g_AreaSetupChain16[AREA037_SETUPCHAIN16_SIZE] = {244, 0,   246, 1,   246, 2, 246, 3,   246, 4,   246, 5,   246, 6,
                                                    246, 7,   246, 8,   208, 0, 0,   19,  248, 246, 9,   208, 0,   0,
                                                    71,  248, 247, 208, 0,   0, 19,  248, 245, 255, 0,   0};

u8 g_AreaSetupChain17[AREA037_SETUPCHAIN17_SIZE] = {244, 0,   246, 1,   246, 2, 246, 3,   246, 4,   246, 5,   246, 6,
                                                    246, 7,   246, 8,   208, 0, 0,   20,  248, 246, 9,   208, 0,   0,
                                                    72,  248, 247, 208, 0,   0, 20,  248, 245, 255, 0,   0};

u8 g_AreaSetupChain18[AREA037_SETUPCHAIN18_SIZE] = {244, 0, 246, 1,   246, 2,   246, 3, 246, 4,   246, 5,   246, 5,
                                                    246, 6, 246, 7,   246, 8,   208, 0, 0,   5,   248, 246, 9,   208,
                                                    0,   0, 62,  248, 247, 208, 0,   0, 59,  248, 245, 255};

u8 g_AreaSetupChain19[AREA037_SETUPCHAIN19_SIZE] = {244, 0,   246, 1,   246, 2, 246, 3,   246, 4,   246, 5,   246, 6,
                                                    246, 7,   246, 8,   208, 0, 0,   18,  248, 246, 9,   208, 0,   0,
                                                    65,  248, 247, 208, 0,   0, 18,  248, 245, 255, 0,   0};

u8 g_AreaSetupChain20[AREA037_SETUPCHAIN20_SIZE] = {244, 0,   246, 1,   246, 2, 246, 3,   246, 4,   246, 5,   246, 6,
                                                    246, 7,   246, 8,   208, 0, 0,   12,  248, 246, 9,   208, 0,   0,
                                                    66,  248, 247, 208, 0,   0, 12,  248, 245, 255, 0,   0};

u8 g_AreaSetupChain21[AREA037_SETUPCHAIN21_SIZE] = {244, 0,   246, 1,   246, 2, 246, 3,   246, 4,   246, 5,   246, 6,
                                                    246, 7,   246, 8,   208, 0, 0,   9,   248, 246, 9,   208, 0,   0,
                                                    69,  248, 247, 208, 0,   0, 9,   248, 245, 255, 0,   0};

u8 g_AreaSetupChain22[AREA037_SETUPCHAIN22_SIZE] = {244, 0,   246, 1,   246, 2, 246, 3,   246, 4,   246, 5,   246, 6,
                                                    246, 7,   246, 8,   208, 0, 0,   10,  248, 246, 9,   208, 0,   0,
                                                    67,  248, 247, 208, 0,   0, 9,   248, 245, 255, 0,   0};

u8 g_AreaSetupChain23[AREA037_SETUPCHAIN23_SIZE] = {208, 0, 255, 255, 208, 8, 128, 45, 255, 0, 0, 0};

u8 g_AreaSetupChain24[AREA037_SETUPCHAIN24_SIZE] = {208, 0, 255, 255, 208, 8, 128, 46, 255, 0, 0, 0};

u8 g_AreaSetupChain25[AREA037_SETUPCHAIN25_SIZE] = {208, 0, 255, 255, 208, 8, 128, 47, 255, 0, 0, 0};

u8 g_AreaSetupChain26[AREA037_SETUPCHAIN26_SIZE] = {208, 0, 255, 255, 208, 8, 128, 48, 255, 0, 0, 0};

u8 g_AreaSetupChain27[AREA037_SETUPCHAIN27_SIZE] = {241, 12, 110, 208, 0,   0, 191, 253, 241, 12,  112, 208,
                                                    0,   0,  192, 253, 208, 0, 0,   193, 254, 254, 255, 0};

u8 g_AreaSetupChain28[AREA037_SETUPCHAIN28_SIZE] = {241, 12, 112, 208, 0,   0, 194, 253, 241, 12,  111, 208,
                                                    0,   0,  195, 253, 208, 0, 0,   196, 254, 254, 255, 0};

u8 g_AreaSetupChain29[AREA037_SETUPCHAIN29_SIZE] = {241, 12, 110, 208, 0,   0, 197, 253, 241, 12,  112, 208,
                                                    0,   0,  198, 253, 208, 0, 0,   199, 254, 254, 255, 0};

u8 g_AreaSetupChain30[AREA037_SETUPCHAIN30_SIZE] = {241, 12, 110, 208, 0,   0, 200, 253, 241, 12,  111, 208,
                                                    0,   0,  201, 253, 208, 0, 0,   202, 254, 254, 255, 0};

u8* g_AreaSetupLists[AREA037_SETUPLISTS_SIZE] = {
    g_AreaSetupChain0,  g_AreaSetupChain1,  g_AreaSetupChain2,  g_AreaSetupChain3,  g_AreaSetupChain4,
    g_AreaSetupChain5,  g_AreaSetupChain6,  g_AreaSetupChain7,  g_AreaSetupChain8,  g_AreaSetupChain9,
    g_AreaSetupChain10, g_AreaSetupChain11, g_AreaSetupChain12, g_AreaSetupChain13, g_AreaSetupChain14,
    g_AreaSetupChain15, g_AreaSetupChain16, g_AreaSetupChain17, g_AreaSetupChain18, g_AreaSetupChain19,
    g_AreaSetupChain20, g_AreaSetupChain21, g_AreaSetupChain22, g_AreaSetupChain23, g_AreaSetupChain24,
    g_AreaSetupChain25, g_AreaSetupChain26, g_AreaSetupChain27, g_AreaSetupChain28, g_AreaSetupChain29,
    g_AreaSetupChain30};

PORT(const)
Callback g_AreaSteps[AREA037_STEPS_SIZE] = {
    Area_AnswerFollowMe,          Area_AnswerMasterSubStep3, Area_AnswerMasterSubStep5,
    Area_AnswerDeclinedComeBack,  Area_AnswerComeBack,       Area_AnswerAskSure,
    Area_AnswerMasterSubStep3,    Area_AnswerMasterSubStep5, Area_AnswerDeclinedLetMeKnow,
    Area_AnswerLetMeKnow,         Area_AnswerThanksGoodLuck, Area_AnswerMasterSubStep3,
    Area_AnswerMasterSubStep5,    Area_AnswerDeclinedSeeYou, Area_AnswerSeeYou,
    Area_AnswerAcceptedGoodLuck,  Area_AnswerMasterSubStep3, Area_AnswerMasterSubStep5,
    Area_AnswerDeclinedSeeAround, Area_AnswerSeeAround,      Area_AnswerGameInvitation,
    Area_AnswerHideSeekChoice};

u8 g_AreaCameraScript0[AREA037_CAMERASCRIPT0_SIZE] = {13, 32, 0, 57, 0, 131, 160, 1, 239, 0, 0, 0};

u8* g_AreaCameraScripts[AREA037_CAMERASCRIPTS_SIZE] = {g_AreaCameraScript0};

PORT(const) Callback g_AreaAreaScripts[AREA037_AREASCRIPTS_SIZE] = {Area_ToggleScrollLock};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaAreaScripts,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[5],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       18,
                       3,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};
