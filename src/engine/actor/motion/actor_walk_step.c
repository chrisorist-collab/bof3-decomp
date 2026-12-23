#include "engine/game/00/game_00.h"

/* D_80195F90 */
char g_UIListCountFormat[UI_LIST_COUNT_FORMAT_SIZE]            = "*%2d";
/* The format that prints an ability row's cost. */
/* D_80195F98 */
char g_UIListAbilityRowFormat[UI_LIST_ABILITY_ROW_FORMAT_SIZE] = "%2d";

/* Steps the current actor along its facing, tests the cell it reaches and returns the walk result: 0 to 6, or 0xFF when the step is blocked in mode 2. */
/* Actor_StepWalk */
/* func_801B0E44 */
MATCH u8 Actor_StepWalk(void) {
    u8         saved_dir;
    s32        diff;
    u8         divisor;
    GameState* game;
    s32        x;
    s32        y;
    u8         result;
    s32        height;

    saved_dir = SELF(Actor)->direction;
    result    = Party_GetWalkType();
    if ((SELF(Actor)->direction == FACING_UP_RIGHT) || (SELF(Actor)->direction == FACING_DOWN_LEFT)) {
        SELF(Actor)->timer = 32;
    } else {
        SELF(Actor)->timer = 16;
    }
    divisor            = g_RouteSpeedScale[g_Game.current->u.field.counter.unsigned_value];
    SELF(Actor)->timer = (u8)(SELF(Actor)->timer / (u32)(divisor & BYTE_MASK));
    if (SELF(Actor)->voice_flags.scene_flag == 0) {
        g_ScratchPad.cells.words[2] =
            SELF(Actor)->pos.x.fixed + g_FacingOffsets[SELF(Actor)->direction].x * divisor * SELF(Actor)->timer;
        g_ScratchPad.cells.words[3] =
            SELF(Actor)->pos.y.fixed + g_FacingOffsets[SELF(Actor)->direction].y * divisor * SELF(Actor)->timer;
    } else {
        g_ScratchPad.cells.words[2] =
            SELF(Actor)->pos.x.fixed + g_FacingOffsets[SELF(Actor)->direction].x * divisor * SELF(Actor)->timer * 2;
        g_ScratchPad.cells.words[3] =
            SELF(Actor)->pos.y.fixed + g_FacingOffsets[SELF(Actor)->direction].y * divisor * SELF(Actor)->timer * 2;
    }
    if (g_GameRequest != GAME_REQUEST_SCENE_CAMERA) {
        Coord step_x = {g_ScratchPad.cells.words[2]};
        Coord step_y = {g_ScratchPad.cells.words[3]};

        if (Area_IsStepBlocked(step_x.fixed, step_y.fixed) != 0) {
            result = 0;
            if (SELF(Actor)->header.mode == 2) {
                return 0xFF;
            }
        }
    }
    switch (result & BYTE_MASK) {
        case 2:
            /* FAKE: The caller truncates the height after the scratch flag test. */
            {
                Coord sample_x = {g_ScratchPad.cells.words[2]};
                Coord sample_y = {g_ScratchPad.cells.words[3]};

                height = Area_HeightReadStep(sample_x.fixed, sample_y.fixed, SELF(Actor)->direction);
            }
            Actor_StageScratchpadCell();
            if (g_ScratchPad.cells.bytes[0] != 0) {
                if ((s16)height >= 0x41) {
                    if (!(Area_RequestLinkAtCell(g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[3]) &
                          BYTE_MASK) &&
                        (g_Self == (void*)g_Game.members)) {
                        if (Area_CellSetPalette(COORD_INT(g_Game.members[0].pos.x),
                                                COORD_INT(g_Game.members[0].pos.y)) &
                            BYTE_MASK) {
                            SND_SEPlay(g_AreaExitSounds[g_ScratchPad.cells.bytes[1]]);
                            Script_Request((SELF(Actor)->direction >> 1) + 0x10);
                        } else {
                            Script_Request(SELF(Actor)->direction);
                        }
                        g_GameRequest = GAME_REQUEST_AREA_CHANGE;
                    }
                    g_AreaCameraSpeed = 0;
                    return 4;
                }
                x = g_ScratchPad.cells.halves[2];
                y = g_ScratchPad.cells.halves[3];
            } else {
                diff = COORD_INT(SELF(Actor)->pos.z) - (s16)height;
                diff = ABS(diff);
                if (diff >= 0x81) {
                    if (!(Area_RequestLinkAtCell(g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[3]) &
                          BYTE_MASK)) {
                        g_GameRequest = GAME_REQUEST_AREA_CHANGE;
                    }
                    g_AreaCameraSpeed = 0;
                    return 1;
                }
                x = g_ScratchPad.cells.halves[2];
                y = g_ScratchPad.cells.halves[3];
            }
            if (!(Area_RequestLinkAtCell(x, y) & BYTE_MASK)) {
                game          = &g_Game;
                g_GameRequest = GAME_REQUEST_AREA_CHANGE;
                game->walk_flags |= 0x20 | AREA_WALK_ENTRY_PENDING;
            }
            return 0;
        case 3:
            /* FAKE: The caller truncates the height after the scratch flag test. */
            {
                Coord sample_x = {g_ScratchPad.cells.words[2]};
                Coord sample_y = {g_ScratchPad.cells.words[3]};

                height = Area_HeightReadStep(sample_x.fixed, sample_y.fixed, SELF(Actor)->direction);
            }
            if (g_ScratchPad.cells.bytes[0] != 0) {
                if ((s16)height >= 0x41) {
                    g_AreaCameraSpeed      = 0;
                    SELF(Actor)->direction = saved_dir;
                    return 1;
                }
                {
                    Coord sample_x = {g_ScratchPad.cells.words[2]};
                    Coord sample_y = {g_ScratchPad.cells.words[3]};

                    Area_HeightRead(sample_x.fixed, sample_y.fixed);
                }
                return 0;
            }
            return 0;
        case 4:
            Actor_StageScratchpadCell();
            if (!(Area_RequestLinkAtCell(g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[3]) & BYTE_MASK)) {
                game = &g_Game;
                game->walk_flags |= 0x80 | AREA_WALK_ENTRY_PENDING;
                return 2;
            }
            return 1;
        case 5:
            Actor_StageScratchpadCell();
            if (!(Area_RequestLinkAtCell(g_ScratchPad.cells.halves[2], g_ScratchPad.cells.halves[3]) & BYTE_MASK)) {
                game = &g_Game;
                game->walk_flags |= 0x100 | AREA_WALK_ENTRY_PENDING;
                return 3;
            }
            return 1;
        case 6:
            return 5;
        case 7:
            return 6;
        case 0:
            return 1;
        default:
            return 0;
    }
}
