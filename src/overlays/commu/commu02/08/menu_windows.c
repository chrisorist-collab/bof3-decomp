#include "commu02_08.h"

#include "overlays/commu/shared/Commu_CursorTriangle.inc.c"

#include "shared/Menu_DrawPortrait.inc.c"

static void Menu_DrawPanelIcon(u16 x, u16 y, s32 u, s32 v, u16 clut, u8 color);

/* func_801D90D8 */
MATCH void Fairy_DrawMemberWindow(s32 x, s32 y, s32 character, s32 frame_mode) {
    u8  slot;
    s32 frame_x;
    s32 frame_y;
    u8* text;

    slot = character;
    UI_WindowDraw((u16)(x + 3), (u16)(y + 3), 125, 45, UI_WINDOW_STYLE_PLAIN, CHARACTER_BLOCK->window_style);
    Menu_DrawPortrait((u16)(x + 6), (u16)(y + 2), g_SaveData.characters[slot].character_id, 0);
    frame_x = x;
    frame_y = y;
    if ((u8)frame_mode == 0) {
        text = CHARACTER_BLOCK->records[slot];
    } else {
        text = g_Commu02Scratch.bytes;
    }
    UI_TextDraw((s16)(x + 59), (s16)(y + 25), UI_TEXT_NORMAL, 5, text);
    UI_SpriteDrawRun((s16)frame_x, (s16)frame_y, (const SpriteRunPart*)(g_MenuPortraitAtlas + 0x24), 0);
}

/* func_801D9210 */
MATCH void Fairy_DrawMemberGrid(void) {
    s32 drawn;
    u32 i;

    drawn = 0;
    for (i = 0; i < 7; i++) {
        if (g_SaveData.characters[i].party_flags & PARTY_FLAG_JOINED) {
            Fairy_DrawMemberWindow(((drawn & 1) * 0x88) + 0x20, (((u8)drawn >> 1) * 0x38) + 0x2B, (u8)i, 0);
            drawn++;
        }
    }
}

/* func_801D92B0 */
MATCH s32 Fairy_CountJoinedMembers(void) {
    s32 count = 0;
    s32 i;

    for (i = 0; i < 7; i++) {
        if (g_SaveData.characters[i].party_flags & PARTY_FLAG_JOINED) {
            count++;
        }
    }
    return (u8)count;
}

/* func_801D92F4 */
MATCH u8 Party_FindJoinedCharacter(u8 arg) {
    s32 active_count;
    s32 i;

    active_count = 0;
    for (i = 0; i < 7; i++) {
        if (g_SaveData.characters[i].party_flags & PARTY_FLAG_JOINED) {
            if ((active_count & BYTE_MASK) == arg) {
                return (u8)i;
            }
            active_count++;
        }
    }
    return 0xFF;
}

/* Draws the 127 by 53 cursor frame two pixels right of x, blinking when color is set, in the channels frame_mode picks. */
/* func_801D9348 */
MATCH void Fairy_DrawCursorFrame(u16 x, u16 y, s32 color, s32 frame_mode) {
    u8       rgb[VEC3_AXIS_COUNT];
    u8       base;
    u8       i;
    s16      right;
    s32      state;
    LINE_F3* line3;
    LINE_F4* line4;

    if ((u8)color != 0) {
        state = g_FrameCount;
        if (state & 8) {
            base = (u8)((state & 6) << 5 | 0x3F);
        } else {
            base = (u8)((~state & 6) << 5 | 0x3F);
        }
    } else {
        base = 0xFF;
    }

    for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
        if (((u8)frame_mode >> i) & 1) {
            rgb[i] = base;
        } else {
            rgb[i] = 0;
        }
    }

    x += 2;
    right = x;
    line3 = GFX_CURSOR(LINE_F3);
    SetLineF3(line3);
    setXY3(line3, right + 4, y, x, y + 4, x, y + 0x34);
    setRGB0(line3, rgb[2], rgb[1], rgb[0]);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F3));

    line4 = GFX_CURSOR(LINE_F4);
    SetLineF4(line4);
    setXY0(line4, right + 4, y);
    line4->x3 = x;
    line4->y3 = y + 0x34;
    line4->y1 = y;
    line4->y2 = y + 0x34;
    line4->x1 = (line4->x2 = right + 0x7F - 1);
    setRGB0(line4, rgb[2], rgb[1], rgb[0]);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F4));
}

/* Draws one page of the name-entry letter grid in a window at (left, top) and its cursor. */
/* func_801D94D0 */
MATCH void Fairy_DrawNameGrid(s32 raw_page, s32 raw_left, s32 raw_top, s32 raw_cursor_col, s32 raw_cursor_row) {
    u8  page       = raw_page;
    s16 left       = raw_left;
    u16 top        = raw_top;
    u8  cursor_col = raw_cursor_col;
    u8  cursor_row = raw_cursor_row;
    u8  tags[NAME_ENTRY_TAG_BYTES];
    u8* cell;
    u16 x;
    u16 y;
    u16 row;
    u16 col;

    memcpy(tags, g_NameEntryTagLabels, sizeof(tags));
    UI_WindowDraw(left, top, 272, 123, UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
    cell = g_NameEntryGrid[page][0];
    y    = top + 6;
    for (row = 0; row < 8; row++) {
        x = left + 4;
        for (col = 0; col < 12; col++) {
            if (col == 10 && row >= 3) {
                switch (*cell) {
                    case 1:
                        UI_TextDraw(x, y, UI_TEXT_CAUTION, 5, tags);
                        break;
                    case 2:
                        UI_TextDraw(x, y, UI_TEXT_CAUTION, 5, tags + 5);
                        break;
                    case 3:
                        UI_TextDraw(x, y, UI_TEXT_HIGHLIGHT, 5, tags + 10);
                        break;
                    case 4:
                        UI_TextDraw(x, y, UI_TEXT_HIGHLIGHT, 5, tags + 15);
                        break;
                }
            } else if (col != 11 || row < 3) {
                UI_TextDraw(x, y, UI_TEXT_NORMAL, 1, cell);
            }
            if (col == 4 || col == 9) {
                x += 28;
            } else {
                x += 20;
            }
            cell++;
        }
        y += 14;
    }
    x = left + 6 + cursor_col * 20;
    y = top + 8;
    y += cursor_row * 14;
    if (cursor_col >= 5) {
        x += 8;
    }
    if (cursor_col >= 10) {
        x += 8;
    }
    if (cursor_col == 11 && cursor_row >= 3) {
        x -= 20;
    }
    UI_CursorDraw(x, y, 0);
}

/* Draws the stat legend panel at (x, y): five labels, their dot leaders, the four stat icons and the two arrows. */
/* func_801D97C8 */
MATCH void Fairy_DrawStatLegend(s32 unused, s32 x, s32 y) {
    const u8* dots;
    u16       row;
    u16       column;
    u16       clut;
    s32       tpage;
    u16       left;
    u16       top;

    left = x;
    top  = y;
    UI_WindowDraw((u16)(x + 3), (u16)(y + 3), 77, 47, UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
    for (row = 0; row < 5; row++) {
        UI_TextDrawString((s16)(x + 42), (s16)(top + (row * 8) + 6), UI_TEXT_NORMAL, MENU_LABEL_LENGTH,
                          g_NameEntryLegendLabels[row]);
    }
    for (row = 0; row < 5; row++) {
        for (column = 0; column < 3; column++) {
            dots = g_NameEntryDotLeader;
            UI_TextDrawString((s16)(left + (column * 4) + 26), (s16)(top + (row * 8) + 6), UI_TEXT_NORMAL, 1, dots);
        }
    }

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y);
    GFX_ADD_DRAW_MODE(tpage);

    clut = GetClut(0x30, 0x1E0);
    Menu_DrawPanelIcon((s16)(left + 0x0E), (s16)(top + 6), 0x1D, 0, clut, 0x7F);
    clut = GetClut(0x30, 0x1E0);
    Menu_DrawPanelIcon((s16)(left + 0x0E), (s16)(top + 0x0E), 0x1C, 0, clut, 0x7F);
    clut = GetClut(0x30, 0x1E0);
    Menu_DrawPanelIcon((s16)(left + 0x0E), (s16)(top + 0x16), 0x1B, 0, clut, 0x7F);
    clut = GetClut(0x30, 0x1E0);
    Menu_DrawPanelIcon((s16)(left + 0x0E), (s16)(top + 0x1E), 0x1E, 0, clut, 0x7F);
    clut = GetClut(0, 0x1E0);
    Menu_DrawPanelIcon((s16)(left + 0x0A), (s16)(top + 0x26), 4, 2, clut, 0x7F);
    clut = GetClut(0, 0x1E0);
    Menu_DrawPanelIcon((s16)(left + 0x12), (s16)(top + 0x26), 5, 2, clut, 0x7F);
    UI_SpriteDrawRun((s16)left, (s16)top, (const SpriteRunPart*)(g_MenuPortraitAtlas + 0xC8), 0);
}

/* func_801D9AC8 */
MATCH static void Menu_DrawPanelIcon(u16 x, u16 y, s32 u, s32 v, u16 clut, u8 color) {
    UI_DrawPanelIcon(x, y, u, v, clut, color);
}

/* func_801D9B80 */
MATCH void Fairy_DrawWindowFrame(s32 x, s32 y, s32 width, s32 height) {
    RECT  window;
    SPRT* sprite;
    s32   columns;
    s32   rows;
    u8    edge;
    RECT  unused_window; /* Unused 8-byte slot after the window rectangle. */

    /* not setRECT: retail stores h before w */
    window.x = 112;
    window.y = 152;
    window.w = window.h = 8;
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 832, 256), &window);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(DR_MODE));
    sprite = GFX_CURSOR(SPRT);
    SetSprt(sprite);
    setXY0(sprite, x + 16, y);
    setUV0(sprite, 0, 0);
    edge = 8;
    setWH(sprite, ((u8)width - 4) * 8, edge);
    setClut(sprite, 176, STAGE_PALETTE_Y + 1);
    PSX_SET_NEUTRAL_RGB(sprite);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));

    window.x = 152;
    window.y = 160;
    window.w = window.h = edge;
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 832, 256), &window);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(DR_MODE));
    sprite = GFX_CURSOR(SPRT);
    SetSprt(sprite);
    setXY0(sprite, x + 16, y + ((u8)height - 1) * 8);
    setUV0(sprite, 0, 0);
    edge = 8;
    setWH(sprite, ((u8)width - 4) * 8, edge);
    setClut(sprite, 176, STAGE_PALETTE_Y + 1);
    PSX_SET_NEUTRAL_RGB(sprite);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));

    window.x = 176;
    window.y = 152;
    window.w = window.h = edge;
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 832, 256), &window);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(DR_MODE));
    sprite = GFX_CURSOR(SPRT);
    SetSprt(sprite);
    setXY0(sprite, x, y + 16);
    setUV0(sprite, 0, 0);
    edge = 8;
    setWH(sprite, edge, ((u8)height - 4) * 8);
    setClut(sprite, 176, STAGE_PALETTE_Y + 1);
    PSX_SET_NEUTRAL_RGB(sprite);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));

    window.x = 176;
    window.y = 160;
    window.w = window.h = edge;
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 832, 256), &window);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(DR_MODE));
    sprite = GFX_CURSOR(SPRT);
    SetSprt(sprite);
    setXY0(sprite, x + ((u8)width - 1) * 8, y + 16);
    setUV0(sprite, 0, 0);
    edge = 8;
    setWH(sprite, edge, ((u8)height - 4) * 8);
    setClut(sprite, 176, STAGE_PALETTE_Y + 1);
    PSX_SET_NEUTRAL_RGB(sprite);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));

    window.x = 112;
    window.y = 160;
    window.w = window.h = edge;
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 832, 256), &window);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(DR_MODE));
    sprite = GFX_CURSOR(SPRT);
    SetSprt(sprite);
    setXY0(sprite, x + 8, y + 8);
    setUV0(sprite, 0, 0);
    setWH(sprite, ((u8)width - 2) * 8, ((u8)height - 2) * 8);
    setClut(sprite, 176, STAGE_PALETTE_Y + 1);
    PSX_SET_NEUTRAL_RGB(sprite);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));

    window.x = window.y = 0;
    window.w = window.h = 256;
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 832, 256), &window);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(DR_MODE));

    UI_SpriteDraw((s16)x, (s16)y, UI_SPRITE_BOX_TOP_LEFT, UI_SPRITE_ALT_PAGE);
    columns = (u8)width - 2;
    UI_SpriteDraw((s16)(x + columns * 8), (s16)y, UI_SPRITE_BOX_TOP_RIGHT, UI_SPRITE_ALT_PAGE);
    rows = (u8)height - 2;
    UI_SpriteDraw((s16)x, (s16)(y + rows * 8), UI_SPRITE_BOX_BOTTOM_LEFT, UI_SPRITE_ALT_PAGE);
    UI_SpriteDraw((s16)(x + columns * 8), (s16)(y + rows * 8), UI_SPRITE_BOX_BOTTOM_RIGHT, UI_SPRITE_ALT_PAGE);
}

/* func_801DA114 */
MATCH s8 Fairy_UpdateNameEntry(void) {
    s32 pressed;
    u8* cell;
    s8  i;
    u16 count;
    u16 pad;

    pressed = INPUT_GetRepeatedButtons(g_PadStates[0].pressed & (INPUT_DIRECTIONAL | PADL1 | PADL2 | PADR1 | PADR2));
    cell    = &g_NameEntryGrid[g_NameEntryPage][(s8)g_NameEntryRow][(s8)g_NameEntryColumn];
    if (pressed & PADLup) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        do {
            g_NameEntryRow -= 1;
            if ((s8)g_NameEntryRow < 0) {
                g_NameEntryRow = 7;
            }
        } while (g_NameEntryGrid[g_NameEntryPage][(s8)g_NameEntryRow][(s8)g_NameEntryColumn] == 0);
    } else if (pressed & PADLdown) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        do {
            g_NameEntryRow += 1;
            if ((s8)g_NameEntryRow >= 8) {
                g_NameEntryRow = 0;
            }
        } while (g_NameEntryGrid[g_NameEntryPage][(s8)g_NameEntryRow][(s8)g_NameEntryColumn] == 0);
    } else if (pressed & PADLleft) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        if (*cell != 0 && *cell < 6) {
            g_NameEntryColumn = 9;
        } else {
            do {
                g_NameEntryColumn -= 1;
                if ((s8)g_NameEntryColumn < 0) {
                    g_NameEntryColumn = 11;
                }
            } while (g_NameEntryGrid[g_NameEntryPage][(s8)g_NameEntryRow][(s8)g_NameEntryColumn] == 0);
        }
    } else if (pressed & PADLright) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        if (*cell != 0 && *cell < 6) {
            g_NameEntryColumn = 0;
        } else {
            do {
                g_NameEntryColumn += 1;
                if ((s8)g_NameEntryColumn >= 12) {
                    g_NameEntryColumn = 0;
                }
            } while (g_NameEntryGrid[g_NameEntryPage][(s8)g_NameEntryRow][(s8)g_NameEntryColumn] == 0);
        }
    }

    pad = g_PadStates[0].pressed;
    if (pad & PADRdown) {
        cell = &g_NameEntryGrid[g_NameEntryPage][(s8)g_NameEntryRow][(s8)g_NameEntryColumn];
        switch (*cell) {
            case 1:
                if (g_NameEntryPosition < 4) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                    g_NameEntryPosition += 1;
                } else {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                }
                break;
            case 2:
                if (g_NameEntryPosition != 0) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                    g_NameEntryPosition -= 1;
                } else {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                }
                break;
            case 3:
                g_CommuSubSubStep += 1;
                return 0;
            case 4:
                g_PadStates[0].pressed = pad | PADstart;
                break;
            default:
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                g_Commu02Scratch.bytes[g_NameEntryPosition] = *cell;
                if (g_NameEntryPosition < 4) {
                    g_NameEntryPosition += 1;
                }
                break;
        }
    }

    if ((g_PadStates[0].pressed & PADRright) || (pressed & (PADR1 | PADR2))) {
        if (g_NameEntryPosition < 4) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            g_NameEntryPosition += 1;
        }
        return 0;
    } else if (g_PadStates[0].pressed & PADRleft) {
        if (g_NameEntryPosition != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            g_NameEntryPosition -= 1;
        }
        return 0;
    } else if (pressed & PADL1) {
        if (g_NameEntryPosition != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            g_NameEntryPosition -= 1;
        }
        return 0;
    } else if (pressed & PADL2) {
        if (g_NameEntryPosition != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            g_NameEntryPosition -= 1;
        }
        return 0;
    }
    if (g_PadStates[0].pressed & PADRup) {
        u8 slot = g_NameEntryPosition;

        if (slot != 0 && (g_Commu02Scratch.bytes[slot] == 0xFF || g_Commu02Scratch.bytes[slot] == 0)) {
            g_NameEntryPosition = slot - 1;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_Commu02Scratch.bytes[g_NameEntryPosition] = 0xFF;
    } else if (g_PadStates[0].pressed & PADstart) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
        count = 5;
        for (i = 4; i >= 0; i--) {
            if (g_Commu02Scratch.bytes[i] != 0xFF) {
                break;
            }
            count--;
        }
        if (count < 5) {
            for (i = 4; i >= 0; i--) {
                if (g_Commu02Scratch.bytes[i] != 0xFF) {
                    break;
                }
                g_Commu02Scratch.bytes[i] = 0;
            }
        }
        g_CommuSubSubStep += 1;
        return 1;
    }
    return 0;
}

/* func_801DA7A4 */
MATCH void Fairy_ApplyMemberName(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        g_TextVariables[0][i] = g_SaveData.characters[Party_FindJoinedCharacter(g_Commu02Selection)].name[i];
    }
    g_TextVariables[0][5] = 0;
    for (i = 0; i < 6; i++) {
        g_TextVariables[1][i] = g_Commu02Scratch.bytes[i];
    }
    for (i = 0; i < 5; i++) {
        g_SaveData.characters[Party_FindJoinedCharacter(g_Commu02Selection)].name[i] = g_Commu02Scratch.bytes[i];
    }
    MESSAGE_START_WAIT(MSG_AREA175_NICKNAME_REMINDER);
    g_CommuStep       = 3;
    g_CommuSubStep    = 0;
    g_CommuSubSubStep = 0;
}

/* func_801DA8E8 */
MATCH void Fairy_ApplyFairyName(void) {
    s32 i;
    u8  started;
    u8* src;
    u8(*jobs)[5];

    started = 0;
    for (i = 4; i >= 0; i--) {
        if (g_FairySavedNames[Fairy_FindActiveJob(g_Commu02Selection)][i] == 0xFF && started == 0) {
            g_TextVariables[0][i] = 0;
        } else {
            started               = 1;
            g_TextVariables[0][i] = g_FairySavedNames[Fairy_FindActiveJob(g_Commu02Selection)][i];
        }
    }
    g_TextVariables[0][5] = 0;
    for (i = 0; i < 6; i++) {
        g_TextVariables[1][i] = g_Commu02Scratch.bytes[i];
    }
    i    = 0;
    jobs = g_FairySavedNames;
    src  = g_Commu02Scratch.bytes;
    for (; i < 5; i++, src++) {
        if (*src == 0) {
            jobs[Fairy_FindActiveJob(g_Commu02Selection)][i] = 0xFF;
        } else {
            jobs[Fairy_FindActiveJob(g_Commu02Selection)][i] = *src;
        }
    }
    MESSAGE_START_WAIT(MSG_AREA175_NICKNAME_REMINDER);
    g_CommuStep       = 3;
    g_CommuSubStep    = 0;
    g_CommuSubSubStep = 0;
}
