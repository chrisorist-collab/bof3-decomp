#include "commu03_06.h"

/* D_801D0C00 */
const OverlayHeader g_EmiOverlayHeader = {ETC_OVERLAY_COMMU03};

static void Fairy_DrawMusicRoom(s16 x, s16 y);

static void Fairy_DrawFontText(s16 x, s16 y, u32 clut, u8* text);

void Fairy_DrawFontText(s16 x, s16 y, u32 clut, u8* text);

/* The commu03 overlay entry: the shared commu step byte selects the handler. */
/* func_801D0C44 */
MATCH void Fairy_RunMusicRoom(void) {
    SYS_DISPATCH_BYTE(g_Commu03StepHandlers, g_CommuStep);
}

/* func_801D0C80 */
MATCH void Fairy_RunMusicRoomOpen(void) {
    SYS_DISPATCH_BYTE(g_Commu03Step0StepHandlers, g_CommuSubStep);
}

/* func_801D0CBC */
MATCH void Fairy_InitMusicRoom(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 7; i++) {
        for (j = 0; j < 5; j++) {
            g_TextVariables[i][j] = g_SaveData.characters[i].name[j];
        }
        g_TextVariables[i][5] = 0;
    }
    g_FairyMusicSlideTimer = FAIRY_MUSIC_SLIDE_FRAMES;
    g_FairyMusicTrackIndex = 0;
    g_FairyMusicSavedBGM   = g_SaveData.snd_bgm_id;
    g_CommuSubStep++;
}

/* func_801D0D60 */
MATCH void Fairy_SlideInMusicRoom(void) {
    u8 tick;

    tick                   = g_FairyMusicSlideTimer - 1;
    g_FairyMusicSlideTimer = tick;
    Fairy_DrawMusicRoom(FAIRY_MUSIC_WINDOW_X,
                        (s16)(FAIRY_MUSIC_WINDOW_Y - ((tick & BYTE_MASK) * FAIRY_MUSIC_SLIDE_STEP_Y)));
    if (g_FairyMusicSlideTimer == 0) {
        g_CommuSubStep = 0;
        g_CommuStep += 1;
    }
}

/* func_801D0DEC */
MATCH void Fairy_RunMusicRoomSelect(void) {
    SYS_DISPATCH_BYTE(g_Commu03Step1StepHandlers, g_CommuSubStep);
}

/* func_801D0E28 */
MATCH void Fairy_SelectMusicTrack(void) {
    volatile u16* pad;
    s32           index;
    s32           count;
    s32           bgm_offset;
    u16           buttons;
    u16           held;
    s16           cue;

    index   = g_SaveData.scene_event.selection;
    count   = g_SaveData.fairy_rooms[(g_SaveData.fairy_jobs[index].type - 1) * 2][3];
    pad     = &g_PadStates[0].pressed;
    buttons = INPUT_REPEATED(*pad, PADLleft | PADLright);
    if (buttons != 0) {
        if ((buttons & PADLright) != 0) {
            g_FairyMusicTrackIndex = g_FairyMusicTrackIndex + 1;
            if (count < (s16)g_FairyMusicTrackIndex) {
                g_FairyMusicTrackIndex = 0;
            }
        } else if ((buttons & PADLleft) != 0) {
            g_FairyMusicTrackIndex = g_FairyMusicTrackIndex - 1;
            if ((s16)g_FairyMusicTrackIndex < 0) {
                g_FairyMusicTrackIndex = count;
            }
        }
        Fairy_DrawMusicRoom(FAIRY_MUSIC_WINDOW_X, FAIRY_MUSIC_WINDOW_Y);
    } else {
        held = *pad;
        if ((held & PADRdown) != 0) {
            if (g_SaveData.snd_bgm_id != BGM_NONE) {
                bgm_offset = g_SaveData.snd_bgm_id * BGM_TRACK_SIZE;
                SND_SeqStop(*(g_SelectionSepSlots + bgm_offset), *(g_SelectionSequences + bgm_offset));
            }
            cue = g_FairyMusicTrackIds[g_FairyMusicTrackIndex];
            if (g_SaveData.snd_bgm_id == cue) {
                g_SaveData.snd_bgm_id = BGM_NONE;
            } else {
                SND_BGMRequest(cue);
                g_CommuSubStep += 1;
            }
        } else if ((held & PADRup) != 0) {
            g_CommuSubStep = 0;
            g_CommuStep += 1;
        }
        Fairy_DrawMusicRoom(FAIRY_MUSIC_WINDOW_X, FAIRY_MUSIC_WINDOW_Y);
    }
}

/* func_801D1000 */
MATCH void Fairy_PlayMusicTrack(void) {
    if (EMI_IsReady()) {
        s16 index = g_FairyMusicTrackIndex;
        u8  cue   = g_FairyMusicTrackIds[index];
        SND_BGMPlay(cue, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
        g_CommuSubStep = 0;
    }
    Fairy_DrawMusicRoom(FAIRY_MUSIC_WINDOW_X, FAIRY_MUSIC_WINDOW_Y);
}

/* func_801D1058 */
MATCH void Fairy_RunMusicRoomClose(void) {
    SYS_DISPATCH_BYTE(g_Commu03Step2StepHandlers, g_CommuSubStep);
}

/* func_801D1094 */
MATCH void Fairy_RestoreMusicRoomBGM(void) {
    s32 bgm_offset;

    if (g_SaveData.snd_bgm_id != BGM_NONE) {
        if (g_SaveData.snd_bgm_id != g_FairyMusicSavedBGM) {
            bgm_offset = g_SaveData.snd_bgm_id * BGM_TRACK_SIZE;
            SND_SeqStop(*(g_SelectionSepSlots + bgm_offset), *(g_SelectionSequences + bgm_offset));
        }
    }
    SND_BGMRequest(g_FairyMusicSavedBGM);
    Fairy_DrawMusicRoom(FAIRY_MUSIC_WINDOW_X, FAIRY_MUSIC_WINDOW_Y);
    g_CommuSubStep += 1;
}

/* func_801D1124 */
MATCH void Fairy_PlayRestoredBGM(void) {
    if (EMI_IsReady() != 0) {
        SND_BGMPlay(g_FairyMusicSavedBGM, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
        g_FairyMusicSlideTimer = 0;
        g_CommuSubStep += 1;
    }
    Fairy_DrawMusicRoom(FAIRY_MUSIC_WINDOW_X, FAIRY_MUSIC_WINDOW_Y);
}

/* func_801D1184 */
MATCH void Fairy_SlideOutMusicRoom(void) {
    u8 count;

    count                  = g_FairyMusicSlideTimer + 1;
    g_FairyMusicSlideTimer = count;
    Fairy_DrawMusicRoom(FAIRY_MUSIC_WINDOW_X, (s16)(FAIRY_MUSIC_WINDOW_Y - count * FAIRY_MUSIC_SLIDE_STEP_Y));
    if (g_FairyMusicSlideTimer == FAIRY_MUSIC_SLIDE_FRAMES) {
        MESSAGE_START_WAIT(MSG_AREA175_THANKS_COME_BACK);
        g_CommuSubStep += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/commu/shared/Fairy_EndCommuScene.inc.c"

/* Draws the fairy's leave-taking screen: the cue's text in the two windows, the
 * volume labels and the left and right volume bars. */
/* func_801D1250 */
MATCH static void Fairy_DrawMusicRoom(s16 x, s16 y) {
    s16       vol_l;
    s16       vol_r;
    s32       i;
    s32       sums[FAIRY_MUSIC_CHANNEL_COUNT];
    POLY_FT4* prim;

    /* Retail called UI_WindowDraw unprototyped; prototyping turns (s8) lb into lbu. */
    FAKE_NO_PROTO(UI_WindowDraw)
    (x, y, FAIRY_MUSIC_WINDOW_WIDTH, FAIRY_MUSIC_WINDOW_HEIGHT, UI_WINDOW_OPEN_ALL, (s8)g_SaveData.window_style);
    UI_WindowDrawOutline(x + 4, y + 4, 210, 102, UI_WINDOW_OUTLINE_PLAIN);
    UI_WindowDrawOutline(x + 8, y + 8, 202, 94, UI_WINDOW_OUTLINE_PLAIN);
    UI_WindowDrawOutline(x + 16, y + 18, 188, 34, UI_WINDOW_OUTLINE_BLEND);

    if (g_SaveData.snd_bgm_id == g_FairyMusicTrackIds[g_FairyMusicTrackIndex]) {
        UI_TextDraw(x + 20, y + 23, UI_TEXT_HIGHLIGHT, TEXT_LENGTH_MAX,
                    MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, g_FairyMusicTrackIndex + FAIRY_MUSIC_TRACK_MESSAGE_BASE));
    } else {
        UI_TextDraw(x + 20, y + 23, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                    MESSAGE_TABLE_TEXT(AREA_MESSAGE_TABLE, g_FairyMusicTrackIndex + FAIRY_MUSIC_TRACK_MESSAGE_BASE));
    }

    /* Retail called UI_WindowDraw unprototyped; prototyping turns (s8) lb into lbu. */
    FAKE_NO_PROTO(UI_WindowDraw)(x + 72, y + 60, 124, 14, UI_WINDOW_STYLE_DARK, (s8)g_SaveData.window_style);
    UI_WindowDrawOutline(x + 72, y + 60, 124, 14, UI_WINDOW_OUTLINE_BLEND);

    if (g_SndMono == 0) {
        Fairy_DrawFontText(x + 16, y + 64, UI_TEXT_NORMAL, g_FairyMusicStereoLabel);
    } else {
        Fairy_DrawFontText(x + 16, y + 64, UI_TEXT_NORMAL, g_FairyMusicMonoLabel);
    }
    Fairy_DrawFontText(x + 32, y + 84, UI_TEXT_NORMAL, g_FairyMusicControlsLabel);
    UI_TextDrawString(x + 68, y + 84, UI_TEXT_NORMAL, 3, g_FairyMusicArrowLabel);
    UI_TextDrawString(x + 92, y + 84, UI_TEXT_ACCENT, 1, g_FairyMusicPlayGlyph);
    UI_TextDrawString(x + 148, y + 84, UI_TEXT_NORMAL, 3, g_FairyMusicArrowLabel);
    UI_TextDrawString(x + 172, y + 84, UI_TEXT_ACCENT, 1, g_FairyMusicExitGlyph);

    sums[0] = 0;
    sums[1] = 0;
    for (i = 0; i < SND_VOICE_COUNT; i++) {
        if (SpuGetKeyStatus(SPU_KEYCH(i)) != SPU_OFF) {
            SpuGetVoiceVolume(i, &vol_l, &vol_r);
            sums[0] += (s16)(vol_l / 300);
            sums[1] += (s16)(vol_r / 300);
        }
    }
    sums[0] = (sums[0] < 0) ? 0 : ((sums[0] >= 0x7B) ? 0x7A : sums[0]);
    sums[1] = (sums[1] < 0) ? 0 : ((sums[1] >= 0x7B) ? 0x7A : sums[1]);

    for (i = 0; i < 2; i++) {
        prim = (POLY_FT4*)g_GfxPrimCursor;
        SetPolyFT4(prim);
        prim->x0 = (s16)(x + 0x49);
        prim->x1 = (s16)(x + 0x49) + sums[i];
        prim->y1 = prim->y0 = y + 0x3F + i * 4;
        prim->u0            = 0x98;
        prim->u1            = 0x9C;
        prim->v1 = prim->v0 = 0xD8;
        prim->clut          = getClut(176, 480);
        prim->x2            = prim->x0;
        prim->y2            = prim->y0 + 4;
        prim->y3            = prim->y2;
        PSX_SET_NEUTRAL_RGB(prim);
        prim->u2    = prim->u0;
        prim->u3    = prim->u1;
        prim->v2    = prim->v0 + 8;
        prim->v3    = prim->v2;
        prim->x3    = prim->x1;
        prim->tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
    }
}

/* func_801D1714 */
MATCH static void Fairy_DrawFontText(s16 x, s16 y, u32 clut, u8* text) {
    POLY_FT4* poly;
    u16       color;
    u8        c;
    u8        u;

    color = (clut & TEXT_PALETTE_CLUT_MASK) | STAGE_PALETTE_CLUT;
    c     = *text;
    while (c != 0) {
        if (c != ' ') {
            poly = GFX_CURSOR(POLY_FT4);
            SetPolyFT4(poly);
            poly->x0 = x + 4;
            poly->x1 = x + 0xC;
            poly->y0 = y;
            poly->y1 = y;
            poly->x2 = poly->x0 - 4;
            poly->x3 = poly->x1 - 4;
            poly->y2 = poly->y0 + 8;
            poly->y3 = poly->y2;
            u        = ((*text - ' ') % 32) * 8;
            poly->u0 = u;
            poly->u1 = u + 7;
            poly->u2 = poly->u0;
            poly->u3 = poly->u1;
            poly->v1 = poly->v0 = ((*text - ' ') / 32) * 8;
            PSX_SET_NEUTRAL_RGB(poly);
            poly->clut = color;
            poly->v3 = poly->v2 = poly->v0 + 8;
            poly->tpage         = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y);
            GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
        }
        text += 1;
        x += 8;
        c = *text;
    }
}

/* func_801D18AC */
MATCH static void Fairy_AdvanceMusicEventStep(void) {
    COMMU_STEP_SCENE_EVENT();
}

/* Text strings of the scene, ahead of its code. */
static const char s_FairyMusicExitText[FAIRY_MUSIC_SHORT_LABEL_BYTES]    = "EXIT";
static const char s_FairyMusicNavText[FAIRY_MUSIC_LONG_LABEL_BYTES]      = "BWD  PLAY  FWD";
static const char s_FairyMusicControlsText[FAIRY_MUSIC_LONG_LABEL_BYTES] = "PLAY      EXIT";
static const char s_FairyMusicMonoText[FAIRY_MUSIC_SHORT_LABEL_BYTES]    = "MONO";
static const char s_FairyMusicStereoText[FAIRY_MUSIC_SHORT_LABEL_BYTES]  = "STEREO";
static const char s_FairyMusicTitleText[FAIRY_MUSIC_SHORT_LABEL_BYTES]   = "TITLE";

void Fairy_EndCommuScene(void);

/* D_801D18C8 */
Callback   g_Commu03StepHandlers[COMMU03_STEP_COUNT]        = {Fairy_RunMusicRoomOpen, Fairy_RunMusicRoomSelect,
                                                               Fairy_RunMusicRoomClose};
/* D_801D18D4 */
Callback   g_Commu03Step0StepHandlers[COMMU03_STEP0_COUNT]  = {Fairy_InitMusicRoom, Fairy_SlideInMusicRoom};
/* D_801D18DC */
Callback   g_Commu03Step1StepHandlers[COMMU03_STEP1_COUNT]  = {Fairy_SelectMusicTrack, Fairy_PlayMusicTrack};
/* D_801D18E4 */
Callback   g_Commu03Step2StepHandlers[COMMU03_STEP2_COUNT]  = {Fairy_RestoreMusicRoomBGM, Fairy_PlayRestoredBGM,
                                                               Fairy_SlideOutMusicRoom, Fairy_EndCommuScene};
/* D_801D18F4 */
u8         g_FairyMusicArrowLabel[FAIRY_MUSIC_GLYPH_LENGTH] = ">>>";
/* D_801D18F8 */
u8         g_FairyMusicPlayGlyph[FAIRY_MUSIC_GLYPH_LENGTH]  = {STRING_BTN_CROSS, STRING_END, STRING_END, STRING_END};
/* D_801D18FC */
u8         g_FairyMusicExitGlyph[FAIRY_MUSIC_GLYPH_LENGTH]  = {STRING_BTN_TRIANGLE, STRING_END, STRING_END, STRING_END};
static u8* s_FairyMusicTitleLabel                           = (u8*)s_FairyMusicTitleText;
/* D_801D1904 */
u8*        g_FairyMusicStereoLabel                          = (u8*)s_FairyMusicStereoText;
/* D_801D1908 */
u8*        g_FairyMusicMonoLabel                            = (u8*)s_FairyMusicMonoText;
/* D_801D190C */
u8*        g_FairyMusicControlsLabel                        = (u8*)s_FairyMusicControlsText;
static u8* s_FairyMusicNavLabel                             = (u8*)s_FairyMusicNavText;
static u8* s_FairyMusicExitLabel                            = (u8*)s_FairyMusicExitText;
/* D_801D1918 */
u8         g_FairyMusicTrackIds[FAIRY_MUSIC_TRACK_COUNT]    = {
    0x00, 0x07, 0x0B, 0x0E, 0x42, 0x28, 0x47, 0x09, 0x1F, 0x25, 0x30, 0x20, 0x5B, 0x39,
    0x3F, 0x55, 0x66, 0x83, 0x41, 0x7D, 0x11, 0x1B, 0x08, 0x23, 0x2D, 0x17, 0x33, 0x8B,
    0x74, 0x86, 0x18, 0x1A, 0x0F, 0x38, 0x50, 0x52, 0x3C, 0x6B, 0x6F, 0x8E,
};
/* D_801D1940 */
s16                     g_FairyMusicTrackIndex = 0;
/* D_801D1944 */
u8 g_FairyMusicSavedBGM ALIGNED(4)             = 0x00;
static u8               s_gap_801D1945         = 0x00;
static u8               s_gap_801D1946         = 0x00;
static u8               s_gap_801D1947         = 0x00;
/* D_801D1948 */
u8                      g_FairyMusicSlideTimer = 0x00;
