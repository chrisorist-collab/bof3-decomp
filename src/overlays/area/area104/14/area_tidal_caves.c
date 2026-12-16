/* area104: code that recurs in other area overlays. */
#include "area104_14.h"
#include "overlays/area/shared/Area_UpdateTorchGauge.h"
#include "overlays/area/shared/world_cloud.h"

static void Area_UpdateRunGauge(void);
static void Area_TidalCavesWalkLeaderStep(void);
static u8   Area_StartTurn(s32 direction, s32 previous);
static s32  Area_MinimapClassifyCell(s16 cell_x, s16 cell_y);
static void Area_InteractStep(void);
static bool Area_TryFreeFacingStep(void);
static bool Area_GameRequestMenuOnInput(void);
static void Area_ActorStopMoving(void);
static bool Area_ActorTurnByPad(void);
static void Area_UpdatePanelRun(void);

#include "overlays/area/shared/Area_WorldMapUpdateCloudPair.inc.c"

/* func_801F4238 */
MATCH void Area_UpdateCloudPair(void) {
    AREA_WORLDMAP_UPDATE_CLOUD_PAIR();
}

/* func_801F45BC */
MATCH static void Area_UpdateStepGauge(void) {
    Actor* work = SELF(Actor);

    g_AreaTidalCavesWalkStepHandlers[work->header.step]();
    Area_UpdateRunGauge();
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_WalkByPad.inc.c"

static bool Area_TestViewInput(void);
static void Area_MinimapDrawOverlay(void);
static void Area_MinimapDrawPlayerPulse(void);

/* func_801F4608 */
MATCH void Area_TidalCavesWalkLeaderByPad(s32 input) {
    AREA_WALK_BY_PAD(Area_TryFreeFacingStep, Area_TestViewInput, Area_InteractStep);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ActorFacingToward.inc.c"

/* The probe loop matches area121 func_801F5028 but keeps a separate body: the functions have different names, addresses and parameter forms. */
/* func_801F4AE4 */
MATCH static u8 Area_TurnToFreeFacing(s32 x, s32 y, s32 dir) {
    s32 tries;

    if ((u8)dir != 0xFF) {
        tries                  = 0;
        SELF(Actor)->direction = Area_ActorFacingToward(x, y, dir);
        do {
            if (Actor_StepWalk() == 0 && Actor_FindInRange(x, y, 0) == -1) {
                break;
            }
            SELF(Actor)->direction = (SELF(Actor)->direction + 1) & 0x7;
            tries++;
        } while (tries < 8);
        if (tries < 8) {
            return 1;
        }
    }
    return 0;
}

/* func_801F4BB0 */
/* func_801F4D24 */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_InteractSteps.inc.c"

/* func_801F4BB0 */

/* func_801F4D24 */

/* func_801F4DE0 */
MATCH void Area_TidalCavesStepLeaderMove(void) {
    u8 count;

    g_Game.current->u.field.mode.unsigned_value = 1;
    count                                       = SELF(Actor)->timer;
    if (count == 0) {
        Area_TidalCavesWalkLeaderStep();
    } else {
        SELF(Actor)->timer = count - 1;
        Actor_MovementUpdate();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_WalkStep.inc.c"

/* func_801F4E3C */
MATCH static void Area_TidalCavesWalkLeaderStep(void) {
    AREA_WALK_STEP(Area_TidalCavesWalkLeaderByPad);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_GameRequestMenuOnInput.inc.c"

/* func_801F50A8 */
MATCH static bool Area_TestViewInput(void) {
    if ((g_Game.flags & 0x2000) != 0) {
        return 0;
    }
    if ((g_Game.input & g_InputMasks[WORLD_INPUT_VIEW]) == 0) {
        return 0;
    }
    g_GameRequest            = GAME_REQUEST_CAMERA_LOOK;
    SELF(Actor)->header.step = 0;
    return 1;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunGauge.inc.c"

/* func_801F53D4 */
MATCH static void Area_RunTorchMode(void) {
    SYS_DISPATCH_BYTE(g_AreaTidalCavesTorchModeHandlers, SELF(Actor)->header.mode);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_TorchGaugeDraw.inc.c"

/* func_801F564C */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_TorchTurnUpdate.inc.c"

/* func_801F5B24 */
MATCH void Area_WaitAndDrawRisingQuad(void) {
    Actor* work;
    u8     count;

    work  = SELF(Actor);
    count = work->counter;
    if (count == 0) {
        work->pos.x.fixed = g_Game.members[0].pos.x.fixed;
        work->pos.y.fixed = g_Game.members[0].pos.y.fixed;
        work->pos.z.fixed = g_Game.members[0].pos.z.fixed + TO_COORD(128);
        Area_DrawRisingGroundQuad();
        SELF(Actor)->header.mode += 1;
        return;
    }
    work->counter = count - 1;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_DrawRisingGroundQuad.inc.c"

/* func_801F5BB0 */
MATCH void Area_DrawRisingGroundQuad(void) {
    AREA_DRAW_RISING_GROUND_QUAD();
}

/* func_801F5E4C */
MATCH void Area_TidalCavesRunEvent(void) {
    s8* state;
    s8* step;
    s8* flags;
    u8* request;
    s8  actor_index;
    s32 message;

    state = &g_SaveData.scene_event.step;
    switch (*state) {
        case 0:
            request = &g_GameRequest;
            if (*request == GAME_REQUEST_IDLE) {
                UI_MessageStartArea(MSG_AREA104_TIDE_BLOCKS_PATH);
                *request = GAME_REQUEST_MESSAGE;
                (*state)++;
            }
            break;
        case 1:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                Game_RequestAreaChange(AREA_ID_STEEL_BEACH_MAP, TO_COORD(25), TO_COORD(45), FACING_LEFT);
                g_GameFlags &= ~(GAME_FLAG_SCRIPT_ACTIVE | GAME_FLAG_MENU_LOCK);
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                *state                      = 0;
            }
            break;
        case 2:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                flags = &state[0x63C];
                if (SYS_TestFlag(flags, 0x5B) == 0) {
                    SYS_SetFlag(flags, 0x5B);
                    message = 2;
                } else {
                    message = 3;
                }
                MESSAGE_START_WAIT(message);
                step = &g_SaveData.scene_event.step;
                (*step)++;
            }
            break;
        case 3:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                g_GameFlags &= ~GAME_FLAG_SCRIPT_ACTIVE;
                actor_index = Actor_FindFreeSpawned();
                if (actor_index != (s8)GAME_NONE) {
                    g_SpawnedActors[actor_index].header.flags++;
                    g_SpawnedActors[actor_index].type             = 0x6A;
                    g_SpawnedActors[actor_index].layer            = 0x19;
                    g_SpawnedActors[actor_index].counter          = 0;
                    COORD_INT(g_SpawnedActors[actor_index].pos.x) = COORD_INT(g_Game.members[0].pos.x);
                    COORD_INT(g_SpawnedActors[actor_index].pos.y) = COORD_INT(g_Game.members[0].pos.y);
                }
                SND_SeqStop(g_BGMTracks[g_SaveData.snd_bgm_id].sep_slot, g_BGMTracks[g_SaveData.snd_bgm_id].sequence);
                SND_BGMPlay(0x94, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                *state                      = 0;
            }
            break;
    }
}

/* Counts the timer down, changes area at zero and draws the seconds, tenths and a jittering last digit. */
/* func_801F60C0 */
MATCH void Area_TidalCavesUpdateTimer(void) {
    s8 digit;

    if (g_GameRequest == GAME_REQUEST_AREA_CHANGE) {
        g_GameFlags &= ~GAME_FLAG_MENU_LOCK;
        Actor_Clear();
    } else if (g_GameRequest == GAME_REQUEST_IDLE && g_Game.members[0].header.mode == 0xC) {
        if (SELF(Actor)->counter == 0) {
            if (SELF(Actor)->timer == 0) {
                Game_RequestAreaChange(AREA_ID_STEEL_BEACH_MAP, 0x190000, 0x2D0000, FACING_LEFT);
                g_GameFlags &= ~GAME_FLAG_MENU_LOCK;
                Actor_Clear();
                return;
            }
            SELF(Actor)->timer--;
            SELF(Actor)->counter = 0x1D;
        } else {
            SELF(Actor)->counter--;
        }
    }
    /* Retail called UI_WindowDraw unprototyped; prototyping turns (s8) lb into lbu. */
    FAKE_NO_PROTO(UI_WindowDraw)
    (126, 46, 72, 17, UI_WINDOW_OPEN_ALL | UI_WINDOW_STYLE_TRANSLUCENT, (s8)g_SaveData.window_style);
    UI_WindowDrawFrame(128, 48, 68, 13, UI_WINDOW_STYLE_TRANSLUCENT);
    if (g_GameRequest == GAME_REQUEST_IDLE) {
        digit = RANDOM_MASK(3);
        digit = digit < 0 ? 0 : digit < 3 ? digit : 2;
    } else {
        digit = 0;
    }
    digit += (u8)(SELF(Actor)->counter % 3) * 3;
    digit = digit < 0 ? 0 : digit < 10 ? digit : 9;
    TEXT_Format(g_UITextFormatBuffer, g_AreaTidalCavesTimerFormat, SELF(Actor)->timer, (u8)(SELF(Actor)->counter / 3),
                digit);
    g_UITextFormatBuffer[2] = 0x8F;
    if (SELF(Actor)->timer < 10 && (g_FrameCount & 4)) {
        UI_TextDrawASCII(142, 48, UI_TEXT_HIGHLIGHT, g_UITextFormatBuffer);
    } else {
        UI_TextDrawASCII(142, 48, UI_TEXT_NORMAL, g_UITextFormatBuffer);
    }
    Area_MinimapDrawOverlay();
    Area_MinimapDrawPlayerPulse();
}

/* Draws a pulsing fan of 24 translucent red triangles around the leader's screen position. */
/* func_801F6368 */
MATCH static void Area_MinimapDrawPlayerPulse(void) {
    POLY_F3* prim;
    s32      angle;
    s32      i;
    s32      centre_x;
    s32      centre_y;
    s32      x;
    s32      y;
    s32      radius;
    s32      shade;
    s32      tpage;

    x        = COORD_INT(g_Game.members[0].pos.x) - 0x25;
    y        = COORD_INT(g_Game.members[0].pos.y) - 0x2D;
    centre_x = FIXED_MUL((x - y), rcos(ANGLE_45)) + 0xFA;
    centre_y = FIXED_MUL((x + y), rcos(ANGLE_45)) + 0xAF;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 896, 256);
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT_FRONT, tpage);

    radius = 8 - ((g_FrameCount >> 1) & 7);
    shade  = ~(radius * 0x1E);
    i      = 0;
loop:
    prim = GFX_CURSOR(POLY_F3);
    setPolyF3(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    angle = i * 0xAA;
    setXY2(prim, centre_x, centre_y, centre_x + FIXED_MUL(radius, rcos(angle)),
           centre_y + FIXED_MUL(radius, rsin(angle)));
    i++;
    angle    = i * 0xAA;
    prim->x2 = centre_x + FIXED_MUL(radius, rcos(angle));
    prim->y2 = centre_y + FIXED_MUL(radius, rsin(angle));
    setRGB0(prim, shade, 0, 0);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_F3));
    if (i < 0x18) {
        goto loop;
    }
}

/* func_801F656C */
MATCH void Area_BuildMinimap(void) {
    u8*  cursor;
    u16* header;
    s32  col;
    s32  row;

    cursor  = MEM_PTR(u8, AREA_CODE_BASE);
    header  = (u16*)cursor;
    *header = 20;
    cursor += 2;
    header  = (u16*)cursor;
    *header = 68;
    cursor += 2;
    for (row = 13; row < 0x52; row++) {
        for (col = 5; col < 0x55; col += 2) {
            *cursor++ = Area_MinimapClassifyCell(col, row) | (Area_MinimapClassifyCell(col + 1, row) << 4);
        }
    }
    PORT(if (g_GfxTransferCount < 20)) {
        g_GfxTransferDestParams[g_GfxTransferCount]      = 0x380;
        g_GfxTransferDestParams[g_GfxTransferCount + 20] = 0x100;
        g_GfxTransferSources[g_GfxTransferCount]         = PSX_PACK_ADDR(MEM_PTR(u8, AREA_CODE_BASE));
        g_GfxTransferCount++;
    }
    g_AreaPaletteMirrorSlot3[0] = 0xFE10;
    g_AreaPaletteMirrorSlot3[1] = 0xDC00;
    g_AreaPaletteMirrorSlot3[2] = 0x8908;
    g_AreaPaletteMirrorSlot3[3] = 0x85F;
    g_GfxPalettePending++;
}

/* func_801F66D0 */
MATCH static s32 Area_MinimapClassifyCell(s16 cell_x, s16 cell_y) {
    switch (Area_CellGetCode(cell_x, cell_y) & BYTE_MASK) {
        case 0x00:
        case 0xAF:
        case 0xC0:
            return 0;
        case 0x10:
        case 0x50:
            return 2;
        case 0x40:
            return 1;
        case 0x51: /* the switch tree splits here, so the blocked run needs a case */
            return 3;
        default:
            return 3;
    }
}

/* func_801F6774 */
MATCH static void Area_MinimapDrawOverlay(void) {
    POLY_FT4* prim;
    POLY_F3*  triangle;
    s32       i;
    u16       tpage;
    u32       layer;
    u32       size;

    prim = GFX_CURSOR(POLY_FT4);
    setPolyFT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    tpage       = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 896, 256);
    layer       = GFX_LAYER_EFFECT_FRONT;
    size        = sizeof(*prim);
    prim->tpage = tpage;
    prim->clut  = getClut(96, 495);
    prim->u1 = 0x40, prim->u3 = 0x40, prim->v2 = 0x40, prim->v3 = 0x40;
    prim->u0 = 0, prim->u2 = 0, prim->v0 = 0, prim->v1 = 0;
    prim->x0 = 255;
    prim->x1 = 300;
    prim->x2 = 210;
    prim->y0 = 134;
    prim->y2 = prim->y1 = 179;
    prim->y3            = 224;
    prim->x3            = 255;
    PSX_SET_NEUTRAL_RGB(prim);
    GFX_AddPrim(layer, size);

    for (i = 0; i < 4; i++) {
        triangle = GFX_CURSOR(POLY_F3);
        setPolyF3(triangle);
        PSX_SET_SEMI_TRANSPARENT(triangle);
        triangle->x0 = g_AreaTidalCavesMinimapFrameTriangles[i][0];
        triangle->x1 = g_AreaTidalCavesMinimapFrameTriangles[i][1];
        triangle->x2 = g_AreaTidalCavesMinimapFrameTriangles[i][2];
        triangle->y0 = g_AreaTidalCavesMinimapFrameTriangles[i][3];
        triangle->y1 = g_AreaTidalCavesMinimapFrameTriangles[i][4];
        triangle->y2 = g_AreaTidalCavesMinimapFrameTriangles[i][5];
        setRGB0(triangle, 0, 0, 0xB8);
        GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_F3));
    }

    if ((g_FrameCount & 7) == 0) {
        if ((g_FrameCount & 8) == 0) {
            g_AreaPaletteMirrorSlot3Color3 = 8;
        } else {
            g_AreaPaletteMirrorSlot3Color3 = 0x109F;
        }
        g_GfxPalettePending++;
    }
}
