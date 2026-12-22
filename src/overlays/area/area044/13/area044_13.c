#include "area044_13.h"

/* area044: the overlay's own code, ahead of the first recurring or proven edge. */

#define AREA044_MOMO_TOWER_RODATA_PADDING_BYTES 4
#define AREA044_EXITS_BYTES                     192
#define AREA044_UNK_2_C_BYTES                   8
#define AREA044_SETUP_STREAM_BYTES              68
#define AREA044_SCRIPT_0_BYTES                  4
#define AREA044_SCRIPTS_COUNT                   1
#define AREA044_DEF_TARGET_0_COUNT              5
#define AREA044_DEF_TARGET_1_COUNT              12
#define AREA044_DEF_TARGET_2_COUNT              12
#define AREA044_DEF_ROWS_COUNT                  3

/* Place the first two work records at the script row's cells; states 0 and 2 clear the vars and flags. */
/* func_801F2CB0 */
MATCH static void Area_MomoTowerOnLoad(void) {
    u8  mode;
    u8  index;
    u8  row;
    u8* flags;

    mode = g_GameArea.cell_type;
    if (mode == 0 || mode == 2) {
        flags           = g_SaveData.scene_event_flags;
        g_ScriptVars[2] = 0;
        g_ScriptVars[3] = 0;
        SYS_ClearFlag(flags, 0x16);
        SYS_ClearFlag(flags, 0x17);
    } else if (mode == 1) {
        index = g_ScriptVars[3] & 3;
        row   = (g_ScriptVars[3] & 0x30) >> 4;

        COORD_INT(g_PartyActors[0].pos.x)  = g_AreaMomoTowerPlatform0Cells[index].x;
        COORD_FRAC(g_PartyActors[0].pos.x) = COORD_HALF;
        COORD_INT(g_PartyActors[0].pos.y)  = g_AreaMomoTowerPlatform0Cells[index].y;
        COORD_FRAC(g_PartyActors[0].pos.y) = COORD_HALF;
        COORD_INT(g_PartyActors[0].pos.z)  = 0x80;
        g_PartyActors[0].interaction_flags |= 0x80;

        COORD_INT(g_PartyActors[1].pos.x)  = g_AreaMomoTowerPlatform1Cells[row].x;
        COORD_FRAC(g_PartyActors[1].pos.x) = COORD_HALF;
        COORD_INT(g_PartyActors[1].pos.y)  = g_AreaMomoTowerPlatform1Cells[row].y;
        COORD_FRAC(g_PartyActors[1].pos.y) = COORD_HALF;
        COORD_INT(g_PartyActors[1].pos.z)  = 0x80;
        g_PartyActors[1].interaction_flags |= 0x80;
        Area_MomoTowerUpdatePlatformCells();
    }
}

/* func_801F2DF4 */
MATCH void Area_MomoTowerUpdatePlatformCells(void) {
    u8  state;
    u8  variant;
    u8  i;
    s32 x;
    s32 column;

    state   = g_ScriptVars[3];
    variant = (state & 0x30) >> 4;
    if ((state & 3) == 0) {
        i = 0;
        do {
            x      = i;
            column = x + 0x3C;
            Area_CellSetCode(column, 0xA, 0);
            Area_CellSetCode(column, 0xB, 0);
            x += 0x40;
            Area_CellSetCode(x, 0xA, 0x10);
            Area_CellSetCode(x, 0xB, 0x10);
            Area_CellSetCode(column, 0xE, 0x10);
            Area_CellSetCode(column, 0xF, 0x10);
            i++;
        } while (i < 2);
    } else if ((state & 3) == 1) {
        i = 0;
        do {
            x      = i;
            column = x + 0x40;
            Area_CellSetCode(column, 0xA, 0);
            Area_CellSetCode(column, 0xB, 0);
            x += 0x3C;
            Area_CellSetCode(x, 0xA, 0x10);
            Area_CellSetCode(x, 0xB, 0x10);
            Area_CellSetCode(x, 0xE, 0x10);
            Area_CellSetCode(x, 0xF, 0x10);
            i++;
        } while (i < 2);
    } else {
        i = 0;
        do {
            x      = i;
            column = x + 0x3C;
            Area_CellSetCode(column, 0xE, 0);
            Area_CellSetCode(column, 0xF, 0);
            x += 0x40;
            Area_CellSetCode(x, 0xA, 0x10);
            Area_CellSetCode(x, 0xB, 0x10);
            Area_CellSetCode(column, 0xA, 0x10);
            Area_CellSetCode(column, 0xB, 0x10);
            i++;
        } while (i < 2);
    }
    if (variant == 0) {
        s32 x0;
        s32 column0;

        i = 0;
        do {
            x0      = i;
            column0 = x0 + 0x3E;
            Area_CellSetCode(column0, 0xC, 0);
            Area_CellSetCode(column0, 0xD, 0);
            Area_CellSetCode(column0, 0x8, 0x10);
            Area_CellSetCode(column0, 0x9, 0x10);
            x0 += 0x3A;
            Area_CellSetCode(x0, 0xC, 0x10);
            Area_CellSetCode(x0, 0xD, 0x10);
            i++;
        } while (i < 2);
    } else if (variant == 1) {
        s32 x1;
        s32 column1;

        i = 0;
        do {
            x1      = i;
            column1 = x1 + 0x3E;
            Area_CellSetCode(column1, 0x8, 0);
            Area_CellSetCode(column1, 0x9, 0);
            Area_CellSetCode(column1, 0xC, 0x10);
            Area_CellSetCode(column1, 0xD, 0x10);
            x1 += 0x3A;
            Area_CellSetCode(x1, 0xC, 0x10);
            Area_CellSetCode(x1, 0xD, 0x10);
            i++;
        } while (i < 2);
    } else {
        i = 0;
        do {
            x      = i;
            column = x + 0x3A;
            Area_CellSetCode(column, 0xC, 0);
            Area_CellSetCode(column, 0xD, 0);
            x += 0x3E;
            Area_CellSetCode(x, 0xC, 0x10);
            Area_CellSetCode(x, 0xD, 0x10);
            Area_CellSetCode(x, 0x8, 0x10);
            Area_CellSetCode(x, 0x9, 0x10);
            i++;
        } while (i < 2);
    }
}

/* Starts a party actor walking along a facing; a member already bound to it catches up first. */
/* func_801F318C */
MATCH void Area_MomoTowerSlidePlatform(u8 facing, u8 actor_index) {
    Actor* actor;
    u8     i;
    s8     slot;
    s32    step_y;

    g_PartyActors[actor_index].vel.x = ((Offset2*)g_FacingStepOffsets)[facing].x >> 2;
    step_y                           = g_FacingStepY[facing * 2];
    g_PartyActors[actor_index].vel.z = 0;
    g_PartyActors[actor_index].timer = 32;
    g_PartyActors[actor_index].vel.y = step_y >> 2;
    for (i = 1; i < g_Game.party_size; i++) {
        SELF_SET(&g_Game.members[i]);
        slot = Area_FindOverlappingActor() - 0x1E;
        if (slot != actor_index) {
            continue;
        }
        actor = SELF(Actor);
        if (actor->timer != 0) {
            actor->pos.x.fixed += actor->vel.x * actor->timer;
            actor->pos.y.fixed += actor->vel.y * actor->timer;
            actor->pos.z.fixed += actor->vel.z * actor->timer;
        }
        SELF(Actor)->vel.x       = g_PartyActors[actor_index].vel.x;
        SELF(Actor)->vel.y       = g_PartyActors[actor_index].vel.y;
        SELF(Actor)->vel.z       = g_PartyActors[actor_index].vel.z;
        SELF(Actor)->timer       = 32;
        SELF(Actor)->header.mode = 1;
        SELF(Actor)->header.step = 1;
    }
}

/* Sets the flag bit of the trigger record that matches the two cell coordinates and queues its cue. */
/* func_801F33A8 */
MATCH s32 Area_MomoTowerTryTriggerSwitch(s32 x, s32 y) {
    s32 i;
    u8* mode;
    u8  next_mode;

    i    = 0;
    x    = x & BYTE_MASK;
    y    = y & BYTE_MASK;
    mode = &g_Game.members[0].facing;
    for (; i < AREA044_SWITCH_COUNT; i++) {
        if (x == g_AreaMomoTowerSwitchTriggers[i].x && y == g_AreaMomoTowerSwitchTriggers[i].y &&
            (g_AreaMomoTowerSwitchTriggers[i].facing & 0xF) == *mode) {
            break;
        }
    }
    if (i == AREA044_SWITCH_COUNT) {
        return 0;
    }
    SYS_ToggleFlag(g_SaveData.scene_event_flags, g_AreaMomoTowerSwitchTriggers[i].flag);
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
    Game_SetScriptActive();
    next_mode                   = g_AreaMomoTowerSwitchTriggers[i].scene_mode;
    g_SaveData.scene_event.step = 0;
    g_SaveData.scene_event.mode = next_mode;
    return 1;
}

/* FAKE: the scene event reads stay on the symbol cells; as record members they moved the schedule. */
/* func_801F34A0 */
MATCH void Area_MomoTowerRunSwitchAScene(void) {
    u8 state;
    u8 state_type;
    u8 slot;

    state      = g_ScriptVars[3];
    state_type = state & 3;
    slot       = (state & 0x30) >> 4;

    switch (g_SaveData.scene_event.step) {
        case 0:
            if (state_type == 0) {
                if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x16) != 0) {
                    Area_MomoTowerSlidePlatform(FACING_RIGHT, 0);
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
                    g_ScriptVars[3]             = (g_ScriptVars[3] & 0xF0) | 1;
                    g_SaveData.scene_event.step = 1;
                    break;
                }
            } else if (state_type == 1) {
                if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x16) == 0) {
                    Area_MomoTowerSlidePlatform(FACING_LEFT, 0);
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
                    g_ScriptVars[3] &= 0xF0;
                    g_SaveData.scene_event.step = 1;
                    break;
                }
            }
            g_SaveData.scene_event.step = 10;
            break;

        case 1:
            if (g_PartyActors[0].timer != 0) {
                break;
            }
            Area_MomoTowerUpdatePlatformCells();
            /* fallthrough */
        case 10: {
            s8* step;

            if (slot == 0) {
                if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x16) != 0) {
                    Area_MomoTowerSlidePlatform(FACING_UP, 1);
                    SND_SEPlay((g_SaveData.scene_event.step == 1) ? EMI_SE_ID(SND_BANK_AREA, 0x0E)
                                                                  : EMI_SE_ID(SND_BANK_AREA, 1));
                    g_ScriptVars[3]             = (g_ScriptVars[3] & 0x0F) | 0x10;
                    g_SaveData.scene_event.step = 11;
                }
            } else if (slot == 1) {
                if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x16) == 0) {
                    Area_MomoTowerSlidePlatform(FACING_DOWN, 1);
                    SND_SEPlay((g_SaveData.scene_event.step == 1) ? EMI_SE_ID(SND_BANK_AREA, 0x0E)
                                                                  : EMI_SE_ID(SND_BANK_AREA, 1));
                    g_ScriptVars[3] &= 0x0F;
                    g_SaveData.scene_event.step = 11;
                }
            }
            step = &g_SaveData.scene_event.step;
            if (*step != 11) {
                if (*step == 1) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
                }
                *step = 20;
            }
        } break;

        case 11:
            if (g_PartyActors[1].timer == 0) {
                Area_MomoTowerUpdatePlatformCells();
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
                g_SaveData.scene_event.step = 20;
            }
            break;

        case 20:
            g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
            g_SaveData.scene_event.step = 0;
            Game_ClearScriptActive();
            break;
    }
}

/* The 4 bytes from 0x801F2C58 to 0x801F2C5C. */
/* D_801F2C58 */
const u8 g_AreaMomoTowerRodataPadding[AREA044_MOMO_TOWER_RODATA_PADDING_BYTES] = {
    0x00,
    0x00,
    0x00,
    0x00,
};

u8 g_AreaExits[AREA044_EXITS_BYTES] = {
    2,   8,  44, 0, 128, 55,  0,   4,  0, 2, 5, 0, 55,  3,  44, 0, 128, 2,   0,   7,  0, 2, 1, 0,
    43,  14, 44, 0, 128, 131, 0,   22, 0, 2, 1, 0, 131, 23, 44, 0, 128, 43,  0,   15, 0, 2, 5, 0,
    131, 1,  44, 0, 128, 88,  0,   37, 0, 2, 1, 0, 88,  38, 44, 0, 128, 131, 0,   2,  0, 2, 5, 0,
    66,  3,  44, 0, 128, 151, 0,   20, 0, 2, 1, 0, 151, 21, 44, 0, 128, 66,  0,   4,  0, 2, 5, 0,
    148, 15, 44, 0, 0,   117, 128, 33, 1, 2, 7, 0, 118, 33, 44, 0, 0,   149, 128, 15, 1, 2, 3, 0,
    148, 4,  44, 0, 0,   178, 128, 34, 1, 2, 7, 0, 179, 34, 44, 0, 0,   149, 128, 4,  1, 2, 3, 0,
    65,  20, 44, 0, 128, 105, 0,   2,  0, 2, 5, 0, 105, 1,  44, 0, 128, 65,  0,   19, 0, 2, 1, 0,
    86,  8,  40, 0, 128, 50,  0,   18, 0, 2, 1, 0, 16,  26, 48, 0, 0,   24,  128, 27, 1, 2, 7, 0};

u8 g_AreaUnk2C[AREA044_UNK_2_C_BYTES] = {109, 34, 135, 2, 1, 128, 1, 0};

u8 g_AreaSetupStream[AREA044_SETUP_STREAM_BYTES] = {
    244, 8, 246, 1,   181, 1,   60, 1,   10,  4,   3,   0, 128, 1,  0,  0,   255, 255, 181, 1,   62,  1,  12,
    4,   3, 0,   128, 2,   0,   1,  255, 255, 248, 246, 5, 144, 0,  75, 0,   0,   88,  0,   32,  37,  15, 0,
    0,   0, 248, 246, 7,   144, 0,  75,  0,   0,   175, 0, 35,  36, 20, 255, 0,   0,   248, 245, 255, 0};

u8 g_AreaScript0[AREA044_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8* g_AreaScripts[AREA044_SCRIPTS_COUNT] = {g_AreaScript0};

PanelPiece g_AreaDefTarget0[AREA044_DEF_TARGET_0_COUNT] = {
    {3,
     {{-128, -128, 0}, {128, -128, 0}, {-128, -128, -64}, {128, -128, -64}},
     {0, -ONE, 0},
     {0xF79F, 0xF781, 0xF09F, 0xF081}},
    {3,
     {{128, 128, 0}, {-128, 128, 0}, {128, 128, -64}, {-128, 128, -64}},
     {0, ONE, 0},
     {0xF79F, 0xF781, 0xF09F, 0xF081}},
    {3,
     {{128, 128, 0}, {128, 128, -64}, {128, -128, 0}, {128, -128, -64}},
     {ONE, 0, 0},
     {0xF781, 0xF081, 0xF79F, 0xF09F}},
    {3,
     {{-128, 128, 0}, {-128, -128, 0}, {-128, 128, -64}, {-128, -128, -64}},
     {-ONE, 0, 0},
     {0xF79F, 0xF780, 0xF09F, 0xF080}},
    {3,
     {{-128, 128, -64}, {-128, -128, -64}, {128, 128, -64}, {128, -128, -64}},
     {0, 0, -ONE},
     {0xD09F, 0xEF9F, 0xD080, 0xEF80}},
};

PanelPiece g_AreaDefTarget1[AREA044_DEF_TARGET_1_COUNT] = {
    {5, {{0, 128, 0}, {0, 128, -64}, {128, 128, 0}, {128, 128, -64}},    {0, ONE, 0},  {0xF717, 0xEF17, 0xF726, 0xEF26}},
    {5, {{0, 128, -64}, {0, 0, -64}, {128, 128, -64}, {128, 0, -64}},    {0, 0, -ONE}, {0xD017, 0xDF17, 0xD008, 0xDF08}},
    {5, {{0, -128, -64}, {128, -128, -64}, {0, 0, -64}, {128, 0, -64}},  {0, 0, -ONE}, {0xEF18, 0xEF08, 0xDF17, 0xDF08}},
    {5, {{-128, 128, -64}, {-128, 0, -64}, {0, 128, -64}, {0, 0, -64}},  {0, 0, -ONE}, {0xD027, 0xDF27, 0xD017, 0xDF17}},
    {5,
     {{-128, -128, -64}, {0, -128, -64}, {-128, 0, -64}, {0, 0, -64}},
     {0, 0, -ONE},
     {0xEF27, 0xEF18, 0xDF27, 0xDF17}                                                                                  },
    {5, {{128, 128, 0}, {128, 128, -64}, {128, 0, 0}, {128, 0, -64}},    {ONE, 0, 0},  {0xF708, 0xEF08, 0xF717, 0xEF17}},
    {5,
     {{-128, 0, 0}, {-128, 0, -64}, {-128, 128, 0}, {-128, 128, -64}},
     {-ONE, 0, 0},
     {0xF717, 0xEF17, 0xF726, 0xEF26}                                                                                  },
    {5, {{-128, 128, 0}, {-128, 128, -64}, {0, 128, 0}, {0, 128, -64}},  {0, ONE, 0},  {0xF708, 0xEF08, 0xF717, 0xEF17}},
    {5, {{128, -128, 0}, {128, 0, 0}, {128, -128, -64}, {128, 0, -64}},  {ONE, 0, 0},  {0xF726, 0xF717, 0xEF26, 0xEF17}},
    {5,
     {{0, -128, 0}, {128, -128, 0}, {0, -128, -64}, {128, -128, -64}},
     {0, -ONE, 0},
     {0xF717, 0xF708, 0xEF17, 0xEF08}                                                                                  },
    {5,
     {{-128, 0, 0}, {-128, -128, 0}, {-128, 0, -64}, {-128, -128, -64}},
     {-ONE, 0, 0},
     {0xF717, 0xF708, 0xEF17, 0xEF08}                                                                                  },
    {5,
     {{-128, -128, 0}, {0, -128, 0}, {-128, -128, -64}, {0, -128, -64}},
     {0, -ONE, 0},
     {0xF726, 0xF717, 0xEF26, 0xEF17}                                                                                  },
};

PanelPiece g_AreaDefTarget2[AREA044_DEF_TARGET_2_COUNT] = {
    {6, {{0, 128, 0}, {0, 128, -64}, {128, 128, 0}, {128, 128, -64}},    {0, ONE, 0},  {0xF73F, 0xEF3F, 0xF74E, 0xEF4E}},
    {6, {{0, 128, -64}, {0, 0, -64}, {128, 128, -64}, {128, 0, -64}},    {0, 0, -ONE}, {0xD03F, 0xDF3F, 0xD030, 0xDF30}},
    {6, {{0, -128, -64}, {128, -128, -64}, {0, 0, -64}, {128, 0, -64}},  {0, 0, -ONE}, {0xEF40, 0xEF30, 0xDF3F, 0xDF30}},
    {6, {{-128, 128, -64}, {-128, 0, -64}, {0, 128, -64}, {0, 0, -64}},  {0, 0, -ONE}, {0xD04F, 0xDF4F, 0xD03F, 0xDF3F}},
    {6,
     {{-128, -128, -64}, {0, -128, -64}, {-128, 0, -64}, {0, 0, -64}},
     {0, 0, -ONE},
     {0xEF4F, 0xEF40, 0xDF4F, 0xDF3F}                                                                                  },
    {6, {{128, 128, 0}, {128, 128, -64}, {128, 0, 0}, {128, 0, -64}},    {ONE, 0, 0},  {0xF730, 0xEF30, 0xF73F, 0xEF3F}},
    {6,
     {{-128, 0, 0}, {-128, 0, -64}, {-128, 128, 0}, {-128, 128, -64}},
     {-ONE, 0, 0},
     {0xF73F, 0xEF3F, 0xF74E, 0xEF4E}                                                                                  },
    {6, {{-128, 128, 0}, {-128, 128, -64}, {0, 128, 0}, {0, 128, -64}},  {0, ONE, 0},  {0xF730, 0xEF30, 0xF73F, 0xEF3F}},
    {6, {{128, -128, 0}, {128, 0, 0}, {128, -128, -64}, {128, 0, -64}},  {ONE, 0, 0},  {0xF74E, 0xF73F, 0xEF4E, 0xEF3F}},
    {6,
     {{0, -128, 0}, {128, -128, 0}, {0, -128, -64}, {128, -128, -64}},
     {0, -ONE, 0},
     {0xF73F, 0xF730, 0xEF3F, 0xEF30}                                                                                  },
    {6,
     {{-128, 0, 0}, {-128, -128, 0}, {-128, 0, -64}, {-128, -128, -64}},
     {-ONE, 0, 0},
     {0xF73F, 0xF730, 0xEF3F, 0xEF30}                                                                                  },
    {6,
     {{-128, -128, 0}, {0, -128, 0}, {-128, -128, -64}, {0, -128, -64}},
     {0, -ONE, 0},
     {0xF74E, 0xF73F, 0xEF4E, 0xEF3F}                                                                                  },
};

AreaDefRow g_AreaDefRows[AREA044_DEF_ROWS_COUNT] = {
    {{4, 0, 0, 128},    g_AreaDefTarget0},
    {{12, 254, 1, 160}, g_AreaDefTarget1},
    {{12, 254, 1, 160}, g_AreaDefTarget2}
};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       NULL,
                       g_AreaDefRows,
                       NULL,
                       g_AreaScripts,
                       NULL,
                       NULL,
                       NULL,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       15,
                       0,
                       0,
                       0,
                       NULL,
                       NULL,
                       NULL,
                       Area_MomoTowerOnLoad};

/* D_801F3FB4 */
Cell2 g_AreaMomoTowerPlatform0Cells[AREA044_PLATFORM_CELL_COUNT] ALIGNED(4) = {
    {60, 10},
    {64, 10},
    {60, 14},
    {0,  0 },
};
/* D_801F3FBC */
Cell2 g_AreaMomoTowerPlatform1Cells[AREA044_PLATFORM_CELL_COUNT] ALIGNED(4) = {
    {62, 12},
    {62, 8 },
    {58, 12},
    {0,  0 },
};
/* D_801F3FC4 */
Area044SwitchTrigger g_AreaMomoTowerSwitchTriggers[AREA044_SWITCH_COUNT] ALIGNED(4) = {
    {54, 8,  7, 22, 8},
    {68, 15, 3, 22, 8},
    {54, 10, 7, 23, 9},
    {68, 17, 3, 23, 9},
};

/* area044: a second object, set off by its own .rodata. */

/* FAKE: the scene event reads stay on the symbol cells; as record members they moved the schedule. */
/* func_801F3740 */
MATCH void Area_MomoTowerRunSwitchBScene(void) {
    u8 state;
    u8 state_type;
    u8 slot;

    state      = g_ScriptVars[3];
    state_type = state & 3;
    slot       = (state & 0x30) >> 4;

    switch (g_SceneEventStep) {
        case 0:
            if (slot == 0) {
                if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x17) != 0) {
                    Area_MomoTowerSlidePlatform(FACING_LEFT, 1);
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
                    g_ScriptVars[3]  = (g_ScriptVars[3] & 0x0F) | 0x20;
                    g_SceneEventStep = 1;
                    break;
                }
            } else if (slot == 2) {
                if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x17) == 0) {
                    Area_MomoTowerSlidePlatform(FACING_RIGHT, 1);
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
                    g_ScriptVars[3] &= 0x0F;
                    g_SceneEventStep = 1;
                    break;
                }
            }
            g_SceneEventStep = 10;
            break;

        case 1:
            if (g_PartyActors[1].timer != 0) {
                break;
            }
            Area_MomoTowerUpdatePlatformCells();
            /* fallthrough */
        case 10: {
            s8* step;

            if (state_type == 0) {
                if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x17) != 0) {
                    Area_MomoTowerSlidePlatform(FACING_DOWN, 0);
                    g_ScriptVars[3] = (g_ScriptVars[3] & 0xF0) | 2;
                    goto advance;
                }
            } else if (state_type == 2) {
                if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x17) == 0) {
                    Area_MomoTowerSlidePlatform(FACING_UP, 0);
                    g_ScriptVars[3] &= 0xF0;
                    goto advance;
                }
            }
            goto tail;
        advance:
            SND_SEPlay((g_SceneEventStep == 1) ? EMI_SE_ID(SND_BANK_AREA, 0x0E) : EMI_SE_ID(SND_BANK_AREA, 1));
            g_SceneEventStep = 11;
        tail:
            step = &g_SaveData.scene_event.step;
            if (*step != 11) {
                if (*step == 1) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
                }
                *step = 20;
            }
        } break;

        case 11:
            if (g_PartyActors[0].timer == 0) {
                Area_MomoTowerUpdatePlatformCells();
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
                g_SceneEventStep = 20;
            }
            break;

        case 20:
            g_SceneEventMode = SCENE_EVENT_NONE;
            g_SceneEventStep = 0;
            Game_ClearScriptActive();
            break;
    }
}
