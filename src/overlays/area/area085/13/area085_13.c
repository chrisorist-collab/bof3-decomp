/* area085: one source file; the bytes show no boundary inside this image. */
#include "area085_13.h"

#define AREA085_GARR_FIGHT_SCRIPT_PICK_PADDING_BYTES 4
#define AREA085_EXITS_BYTES                          12
#define AREA085_UNK_2_C_BYTES                        32
#define AREA085_SETUP_STREAM_BYTES                   140
#define AREA085_SCRIPT_0_BYTES                       4
#define AREA085_SCRIPT_1_BYTES                       36
#define AREA085_SCRIPT_2_BYTES                       100
#define AREA085_SCRIPT_3_BYTES                       28
#define AREA085_SCRIPT_4_BYTES                       40
#define AREA085_SCRIPT_5_BYTES                       96
#define AREA085_SCRIPT_6_BYTES                       20
#define AREA085_SCRIPT_7_BYTES                       20
#define AREA085_SCRIPT_8_BYTES                       20
#define AREA085_SCRIPT_9_BYTES                       8
#define AREA085_SCRIPTS_COUNT                        10
#define AREA085_CAMERA_SCRIPT_0_BYTES                8
#define AREA085_CAMERA_SCRIPT_1_BYTES                48
#define AREA085_CAMERA_SCRIPT_2_BYTES                28
#define AREA085_CAMERA_SCRIPTS_COUNT                 3
#define AREA085_SCRIPT_14_0_BYTES                    8
#define AREA085_SCRIPT_14_1_BYTES                    4
#define AREA085_SCRIPT_14_2_BYTES                    4
#define AREA085_SCRIPT_14_3_BYTES                    4
#define AREA085_SCRIPT_14_4_BYTES                    40
#define AREA085_SCRIPT_14_5_BYTES                    52
#define AREA085_SCRIPT_14_6_BYTES                    52
#define AREA085_SCRIPT_14_8_BYTES                    152
#define AREA085_SCRIPT_14_10_BYTES                   232
#define AREA085_SCRIPT_14_7_BYTES                    4
#define AREA085_SCRIPT_14_9_BYTES                    4
#define AREA085_SCRIPT_14_11_BYTES                   8
#define AREA085_SCRIPTS_14_COUNT                     12
#define AREA085_AREA_SCRIPTS_COUNT                   10
#define AREA085_GARR_FIGHT_PALETTE_SCRIPT_BYTES      40

/* D_801F2C00 */
const EMIModuleId g_AreaModuleId = AREA_MODULE_ID(85);

static void Area_GarrFightRedrawSprites(void);

/* func_801F2C04 */
MATCH static void Area_GarrFightFlashUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaGarrFightFlashModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2C48 */
MATCH void Area_AngelTowerGarrFightFadeStart(void) {
    Actor* work;

    SELF(Actor)->timer       = 12;
    SELF(Actor)->header.mode = 1;
    SELF(Actor)->header.step = 0;
    work                     = SELF(Actor);
    work->tint.rgb.b         = 0;
    work->tint.rgb.g         = 0;
    work->tint.rgb.r         = 0;
    Area_DrawScreenTint();
    Area_GarrFightRedrawSprites();
}

/* func_801F2CB4 */
MATCH static void Area_GarrFightFlashFadeIn(void) {
    SELF(Actor)->timer -= 1;
    if (SELF(Actor)->timer != 0) {
        SELF(Actor)->tint.rgb.r += 4;
        SELF(Actor)->tint.rgb.g += 4;
        SELF(Actor)->tint.rgb.b += 4;
    } else {
        SELF(Actor)->timer       = 12;
        SELF(Actor)->header.mode = 3;
    }
    Area_DrawScreenTint();
    Area_GarrFightRedrawSprites();
}

/* func_801F2D70 */
MATCH static void Area_AngelTowerGarrFightFadeStep(void) {
    SELF(Actor)->timer -= 1;
    if (SELF(Actor)->timer != 0) {
        SELF(Actor)->tint.rgb.r -= 4;
        SELF(Actor)->tint.rgb.g -= 4;
        SELF(Actor)->tint.rgb.b -= 4;
    } else {
        SELF(Actor)->timer       = 12;
        SELF(Actor)->header.mode = 3;
    }
    Area_DrawScreenTint();
    Area_GarrFightRedrawSprites();
}

/* func_801F2E2C */
MATCH static void Area_GarrFightFlashCount(void) {
    u8 step;

    SELF(Actor)->header.step++;
    step = SELF(Actor)->header.step;
    if (step != 5) {
        SELF(Actor)->header.mode = (step & 0x1) + 1;
    } else {
        g_ScriptVars[0]++;
        SELF(Actor)->header.mode = 4;
    }
    Area_DrawScreenTint();
    Area_GarrFightRedrawSprites();
}

/* func_801F2EB0 */
MATCH static void Area_DrawGarrFight(void) {
    Area_DrawScreenTint();
    Area_GarrFightRedrawSprites();
}

/* Shared code, placed here for link order. */
#include "shared/Area_DrawScreenTint.inc.c"

/* func_801F2ED8 */
MATCH void Area_DrawScreenTint(void) {
    GFX_DrawTintLayer(GFX_LAYER_SCENE_BACK, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, FONT_TPAGE_X, FONT_TPAGE_Y));
}

/* func_801F2FCC */
MATCH static void Area_GarrFightRedrawSprites(void) {
    Actor* actor;
    Actor* record;
    s32    i;

    actor = SELF(Actor);
    i     = 0;
    do {
        record = &g_Actors[i & BYTE_MASK];
        SELF_SET(record);
        if (record->header.flags & 0x1) {
            record->draw_layer = 5;
            Area_AddGridActor();
        }
        i += 1;
    } while ((i & BYTE_MASK) < 0x1EU);
    SELF_SET((Actor*)&g_Game);
    g_Game.members[0].draw_layer = 5;
    Area_AddGridActor();
    SELF_SET(actor);
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F309C */
MATCH static void Area_GarrFightBlinkUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaGarrFightBlinkModeHandlers, SELF(Actor)->header.mode);
}

/* Spawns two actors from D_801F3D4C and starts the script D_801F3D70 picks for the party's selector. */
/* func_801F30E0 */
MATCH static void Area_GarrFightBlinkStart(void) {
    Actor* work;
    u8     selector;
    u8     index;
    s16*   scratch;

    SELF(Actor)->vars[0] = Actor_FindFreeField();
    if (SELF(Actor)->vars[0] == GAME_NONE) {
        return;
    }

    g_Actors[SELF(Actor)->vars[0]].header.flags = ACTOR_FLAG_IN_USE;
    SELF(Actor)->vars[1]                        = Actor_FindFreeField();
    if (SELF(Actor)->vars[1] == GAME_NONE) {
        g_Actors[SELF(Actor)->vars[0]].header.flags = 0;
        return;
    }

    g_Actors[SELF(Actor)->vars[1]].header.flags = ACTOR_FLAG_IN_USE;
    work                                        = SELF(Actor);
    if (work->param.value != 0) {
        selector = g_Game.members[0].script_record;
    } else {
        selector = g_Actors[2].script_record;
    }
    for (index = 0; index < 5; index++) {
        if (selector == g_AreaGarrFightScriptPicks[index].selector) {
            break;
        }
    }

    scratch  = (s16*)&g_ScratchPad;
    *scratch = work->vars[0];
    Actor_SpawnFromRecord(g_AreaGarrFightActorSpawns + work->param.value * 17);
    Script_Begin(g_AreaGarrFightScriptPicks[index].script_index, g_AreaGarrFightScriptPicks[index].position);
    *scratch = work->vars[1];
    Actor_SpawnFromRecord(g_AreaGarrFightActorSpawns + work->param.value * 17);
    Script_Begin(g_AreaGarrFightScriptPicks[index].script_index, g_AreaGarrFightScriptPicks[index].position);
    SELF_SET(work);

    g_Actors[work->vars[0]].pos.x.fixed -= ONE;
    g_Actors[work->vars[0]].pos.y.fixed += ONE;
    g_Actors[work->vars[1]].pos.x.fixed += ONE;
    g_Actors[work->vars[1]].pos.y.fixed -= ONE;
    g_Actors[work->vars[0]].pos.z.fixed = g_Actors[work->vars[1]].pos.z.fixed = g_Game.members[0].pos.z.fixed;
    g_Actors[work->vars[0]].header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    g_Actors[SELF(Actor)->vars[1]].header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    g_Actors[SELF(Actor)->vars[0]].tint.rgb.flags = g_Actors[SELF(Actor)->vars[1]].tint.rgb.flags = 0;
    GFX_PaletteAllocFade(&g_Actors[work->vars[0]], 15, 0, 0, 1);
    GFX_PaletteAllocFade(&g_Actors[work->vars[1]], 0, 0, 15, 1);
    SELF(Actor)->timer       = 4;
    SELF(Actor)->header.mode = 1;
}

/* func_801F35A0 */
MATCH static void Area_GarrFightBlinkStep(void) {
    PartyMember* battler;
    PartyMember* battler2;

    if (SELF(Actor)->timer != 0) {
        battler = (PartyMember*)&g_Actors[2];
        if (SELF(Actor)->param.value != 0) {
            battler = g_Game.members;
        }
        battler->header.flags |= PARTY_MEMBER_FLAG_HANDLER_BUSY;
        SELF(Actor)->timer -= 1;
        return;
    }
    battler2 = (PartyMember*)&g_Actors[2];
    if (SELF(Actor)->param.value != 0) {
        battler2 = g_Game.members;
    }
    battler2->header.flags &= ~PARTY_MEMBER_FLAG_HANDLER_BUSY;
    g_Actors[SELF(Actor)->vars[0]].header.flags = 0;
    g_Actors[SELF(Actor)->vars[1]].header.flags = 0;
    SELF(Actor)->header.mode                    = 2;
}

/* Shared code, placed here for link order. */
#include "shared/Actor_FreePaletteFades.inc.c"

/* func_801F373C */
MATCH static void Area_GarrFightBeginWalk(void) {
    g_ScriptState->steps = ((s32)(SELF(Actor)->pos.x.fixed + TO_COORD(-22)) >> 0xF);
    Area_SetFacingOffsetX(7);
    g_AreaCameraHeightDelta = 0;
    SELF(Actor)->vel.z      = 0;
    g_ScriptState->flags |= 0x40;
    g_AreaScrollTargetY      = TO_COORD(62);
    SELF(Actor)->pos.y.fixed = TO_COORD(62);
}

/* func_801F37C0 */
MATCH static void Area_GarrFightFollowGarr(void) {
    Actor* work;
    u8     i;

    if (SCENARIO_PROGRESS == 0xC06) {
        SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
        Party_MemberLoadSprite(CHAR_ID_GARR, 2);
        Script_Select(1);
        return;
    }
    for (i = 0; i < g_PartySize; i++) {
        if (g_Game.members[i].chr.character_id == CHAR_ID_GARR) {
            work              = SELF(Actor);
            work->pos.x.fixed = g_Game.members[i].pos.x.fixed;
            work->pos.y.fixed = g_Game.members[i].pos.y.fixed;
            work->pos.z.fixed = g_Game.members[i].pos.z.fixed;
        }
    }
    g_ScriptState->cursor -= 2;
}

/* func_801F38D0 */
MATCH static void Area_GarrFightResetState(void) {
    SELF(Actor)->vars[3]               = 7;
    ((Actor*)g_CurrentActor)->fish_row = 0;
}

/* func_801F38F0 */
MATCH static void Area_GarrFightSpawnBlinkLeader(void) {
    u8 slot;

    SELF(Actor)->param.actor_slot = Actor_FindFreeSpawned();
    slot                          = SELF(Actor)->param.actor_slot;
    if (slot != GAME_NONE) {
        g_SpawnedActors[slot].header.flags                  = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[SELF(Actor)->param.actor_slot].type = 0x47;
        g_SpawnedActors[SELF(Actor)->param.actor_slot].link = 1;
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
        return;
    }
    g_ScriptState->cursor -= 2;
}

/* func_801F39F4 */
MATCH static void Area_GarrFightSpawnBlinkGarr(void) {
    u8 slot;

    SELF(Actor)->param.actor_slot = Actor_FindFreeSpawned();
    slot                          = SELF(Actor)->param.actor_slot;
    if (slot != GAME_NONE) {
        g_SpawnedActors[slot].header.flags                  = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[SELF(Actor)->param.actor_slot].type = 0x47;
        g_SpawnedActors[SELF(Actor)->param.actor_slot].link = 0;
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
        return;
    }
    g_ScriptState->cursor -= 2;
}

/* func_801F3AF8 */
MATCH static void Area_AngelTowerGarrFightSelectScript(void) {
    SELF(Actor)->active_flags &= 0xFE;
    Area_SceneSelectRecord(0x184);
    Script_Select(0);
    SELF(Actor)->mirror = 1;
    SELF(Actor)->header.flags |= ACTOR_FLAG_STEP_MOVE;
}

/* func_801F3B5C */
MATCH void Area_AngelTowerGarrFightStartPaletteAnimation(void) {
    GFX_PaletteFreeSlotOwner(SELF(Actor));
    GFX_PaletteStartAnimation(SELF(u8), (u8*)g_AreaGarrFightPaletteFrames);
    Script_Select(0);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ActorFreePalette.inc.c"

/* func_801F3BCC */
MATCH static void Area_GarrFightLiftActor(void) {
    Actor* actor;

    actor = SELF(Actor);
    COORD_INT(actor->pos.z) += 24;
}

/* func_801F3BEC */
MATCH static void Area_AngelTowerGarrFightPlaySound(void) {
    if (g_GameRequest != GAME_REQUEST_AREA_CHANGE) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
    }
}

/* func_801F3C1C */
MATCH static void Area_AngelTowerGarrFightFadePaletteDown(void) {
    Area_AngelTowerGarrFightFadePalette(-8);
}

/* func_801F3C3C */
MATCH void Area_AngelTowerGarrFightFadePalette(s32 delta) {
    u16* src;
    u16* dest;
    u16  color;
    s32  r;
    s32  g;
    s32  b;

    dest = g_AreaPaletteCopy[6];
    src  = g_AreaPaletteArena[6];
    do {
        color = *src;
        r     = color & 0x1F;
        g     = (color >> 5) & 0x1F;
        b     = (color >> 10) & 0x1F;
        if (r != 0) {
            r += delta;
            if (r <= 0) {
                r = 0;
            }
            if (!(r < 0x20)) {
                r = 0x1F;
            }
        }
        if (g != 0) {
            g += delta;
            if (g <= 0) {
                g = 0;
            }
            if (!(g < 0x20)) {
                g = 0x1F;
            }
        }
        if (b != 0) {
            b += delta;
            if (b <= 0) {
                b = 0;
            }
            if (!(b < 0x20)) {
                b = 0x1F;
            }
        }
        *dest = (*src & PSX_COLOR_STP_BIT) | (b << 0xA) | (g << 5) | r;
        dest += 1;
        src += 1;
    } while ((sptr)dest < (sptr)MEM_PTR(u16, AREA_PALETTE_WORK + 7 * AREA_PALETTE_ROW));
    g_GfxPalettePending = 1;
}

/* D_801F3D2C */
PORT(const)
Callback g_AreaGarrFightFlashModeHandlers[AREA085_GARR_FIGHT_FLASH_MODE_HANDLERS_COUNT] = {
    Area_AngelTowerGarrFightFadeStart, Area_GarrFightFlashFadeIn, Area_AngelTowerGarrFightFadeStep,
    Area_GarrFightFlashCount, Area_DrawGarrFight};

/* D_801F3D40 */
PORT(const)
Callback g_AreaGarrFightBlinkModeHandlers[AREA085_GARR_FIGHT_BLINK_MODE_HANDLERS_COUNT] = {
    Area_GarrFightBlinkStart, Area_GarrFightBlinkStep, Actor_FreePaletteFades};

/* D_801F3D4C */
u8 g_AreaGarrFightActorSpawns[AREA085_GARR_FIGHT_ACTOR_SPAWNS_BYTES] = {
    2, 1,   170, 0, 3, 3, 1,  37, 0,  65, 4, 2, 0,   104, 255, 255, 9, 1,
    1, 130, 0,   3, 3, 1, 37, 0,  65, 6,  2, 0, 104, 255, 255, 0,   0, 0};

/* D_801F3D70 */
Area085ScriptPick g_AreaGarrFightScriptPicks[AREA085_GARR_FIGHT_SCRIPT_PICKS_COUNT] = {
    {2,   0, 0 },
    {5,   0, 0 },
    {99,  0, 6 },
    {100, 1, 0 },
    {101, 2, 10}
};

/* D_801F3D80 */
u8 g_AreaGarrFightScriptPickPadding[AREA085_GARR_FIGHT_SCRIPT_PICK_PADDING_BYTES] = {0, 0, 120, 101};

u8 g_AreaExits[AREA085_EXITS_BYTES] = {37, 28, 83, 0, 128, 56, 0, 51, 0, 2, 1, 0};

u8 g_AreaUnk2C[AREA085_UNK_2_C_BYTES] = {37, 42, 5, 2, 3, 128, 1, 0, 47, 51, 135, 2, 4, 128, 1, 0,
                                         37, 61, 1, 2, 6, 128, 1, 0, 28, 51, 131, 2, 5, 128, 1, 0};

u8 g_AreaSetupStream[AREA085_SETUP_STREAM_BYTES] = {
    240, 0,  7,  241, 2,   9,   97,  2,   3,   3,  0, 18,  0,   42,  4,   2,   0,   193, 255, 255, 2,   2,   0,   1,
    192, 0,  3,  3,   1,   39,  0,   65,  4,   2,  0, 137, 255, 255, 1,   253, 1,   1,   132, 0,   3,   3,   0,   18,
    0,   42, 4,  2,   0,   88,  255, 255, 3,   0,  1, 192, 0,   3,   3,   0,   39,  0,   65,  4,   2,   0,   137, 255,
    255, 4,  0,  1,   170, 128, 3,   3,   1,   37, 0, 65,  4,   2,   0,   137, 255, 255, 5,   254, 254, 240, 0,   14,
    240, 2,  19, 241, 2,   20,  17,  1,   132, 0,  3, 3,   5,   37,  0,   70,  6,   0,   0,   120, 255, 255, 16,  1,
    130, 0,  3,  3,   5,   37,  0,   65,  6,   0,  0, 72,  255, 255, 254, 254, 254, 255, 0,   0};

u8 g_AreaScript0[AREA085_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA085_SCRIPT_1_BYTES] = {196, 2,   1,  0,   1, 0,  192, 0, 0, 0,   1,   161,
                                            10,  235, 95, 195, 2, 0,  8,   0, 8, 2,   250, 31,
                                            162, 161, 13, 178, 4, 14, 1,   0, 0, 253, 162, 230};

u8 g_AreaScript2[AREA085_SCRIPT_2_BYTES] = {
    222, 1,   187, 0,   0,   100, 8,   95,  227, 7,  185, 0,   0,   162, 161, 4,   13,  37,  128, 65,
    0,   14,  106, 0,   0,   253, 14,  76,  0,   0,  161, 12,  14,  78,  0,   0,   253, 14,  76,  0,
    0,   162, 161, 14,  95,  95,  40,  228, 200, 5,  130, 227, 9,   95,  162, 62,  60,  227, 10,  14,
    107, 0,   0,   253, 14,  74,  0,   0,   95,  95, 227, 11,  228, 200, 1,   2,   227, 12,  201, 2,
    14,  77,  0,   0,   253, 162, 161, 17,  222, 5,  238, 201, 1,   227, 13,  162, 222, 2,   255, 0};

u8 g_AreaScript3[AREA085_SCRIPT_3_BYTES] = {13, 37, 128, 70, 0,   14,  1,   1,  1,   161, 33, 153, 0, 40,
                                            14, 4,  1,   0,  159, 162, 161, 40, 203, 2,   68, 0,   0, 255};

u8 g_AreaScript4[AREA085_SCRIPT_4_BYTES] = {196, 2,  1,   0,  1,   0, 192, 0, 0,   0,   1,   161, 22, 235,
                                            95,  95, 95,  90, 195, 2, 0,   8, 0,   8,   2,   250, 31, 162,
                                            161, 24, 178, 7,  14,  1, 0,   0, 253, 162, 230, 0};

u8 g_AreaScript5[AREA085_SCRIPT_5_BYTES] = {
    3,  6,   244, 4, 128, 0,  196, 2,   1,   0,   1,  0,   192, 0,   0,   0, 0,   193, 28,  28,  28,  161, 35,  178,
    4,  235, 195, 2, 0,   8,  0,   8,   2,   250, 31, 195, 0,   0,   0,   0, 0,   193, 254, 254, 254, 83,  2,   251,
    13, 205, 178, 8, 14,  2,  0,   0,   253, 227, 19, 222, 4,   159, 178, 8, 162, 192, 0,   0,   0,   0,   193, 1,
    1,  1,   80,  2, 251, 13, 162, 178, 4,   3,   8,  195, 2,   255, 254, 0, 2,   2,   248, 127, 222, 7,   230, 0};

u8 g_AreaScript6[AREA085_SCRIPT_6_BYTES] = {233, 0, 0, 0, 0, 252, 0, 255, 0, 3, 9, 14, 1, 0, 0, 253, 230, 0, 0, 0};

u8 g_AreaScript7[AREA085_SCRIPT_7_BYTES] = {233, 0, 0, 0, 0, 252, 0, 255, 0, 3, 9, 160, 40, 14, 1, 0, 0, 253, 230, 0};

u8 g_AreaScript8[AREA085_SCRIPT_8_BYTES] = {233, 0, 0, 0, 0, 252, 0, 255, 0, 3, 9, 160, 41, 14, 1, 0, 0, 253, 230, 0};

u8 g_AreaScript9[AREA085_SCRIPT_9_BYTES] = {244, 4, 128, 0, 255, 0, 0, 0};

u8* g_AreaScripts[AREA085_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1, g_AreaScript2, g_AreaScript3, g_AreaScript4,
                                            g_AreaScript5, g_AreaScript6, g_AreaScript7, g_AreaScript8, g_AreaScript9};

u8 g_AreaCameraScript0[AREA085_CAMERA_SCRIPT_0_BYTES] = {161, 1, 61, 161, 0, 216, 0, 0};

u8 g_AreaCameraScript1[AREA085_CAMERA_SCRIPT_1_BYTES] = {
    232, 4,   161, 2, 222, 0, 162, 161, 4,   250, 3,   31, 3,  0, 162, 250, 3,   39, 3, 0, 162, 161, 7,   232,
    2,   250, 6,   6, 3,   0, 232, 4,   161, 8,   250, 7,  26, 3, 0,   162, 250, 7,  7, 3, 0,   162, 239, 0};

u8 g_AreaCameraScript2[AREA085_CAMERA_SCRIPT_2_BYTES] = {161, 37, 244, 3,  128, 8,   244, 7, 128, 64,  244, 11, 128, 64,
                                                         244, 13, 128, 32, 162, 244, 3,   0, 30,  162, 216, 0,  0,   0};

u8* g_AreaCameraScripts[AREA085_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0, g_AreaCameraScript1, g_AreaCameraScript2};

u8 g_AreaScript14_0[AREA085_SCRIPT_14_0_BYTES] = {51, 2, 0, 128, 0, 1, 2, 0};

u8 g_AreaScript14_1[AREA085_SCRIPT_14_1_BYTES] = {49, 0, 4, 1};

u8 g_AreaScript14_2[AREA085_SCRIPT_14_2_BYTES] = {49, 0, 6, 2};

u8 g_AreaScript14_3[AREA085_SCRIPT_14_3_BYTES] = {1, 10, 7, 0};

u8 g_AreaScript14_4[AREA085_SCRIPT_14_4_BYTES] = {13,  0,  0,   0,  0,   56, 130, 13,  37,  128, 26,  0,  131, 62,
                                                  162, 61, 161, 2,  200, 1,  130, 227, 1,   162, 161, 6,  14,  29,
                                                  0,   0,  82,  14, 1,   0,  0,   82,  162, 161, 0,   239};

u8 g_AreaScript14_5[AREA085_SCRIPT_14_5_BYTES] = {
    13,  0, 0,   0,  0,  56, 130, 95, 88, 13, 37, 128, 26, 0,   131, 60, 60,  161, 3, 14, 25,  0,   0, 95,  95, 228,
    200, 1, 130, 14, 29, 0,  0,   82, 14, 1,  0,  0,   82, 162, 161, 5,  228, 200, 5, 2,  162, 161, 0, 239, 0,  0};

u8 g_AreaScript14_6[AREA085_SCRIPT_14_6_BYTES] = {
    13,  0,  0,  0, 0, 56, 130, 95, 88, 95, 88, 13,  37,  128, 26,  0,  131, 62,  162, 161, 3, 140, 146, 161, 4, 140,
    148, 14, 33, 0, 0, 82, 14,  5,  0,  0,  82, 228, 200, 1,   129, 30, 130, 162, 13,  0,   0, 0,   0,   230, 0, 0};

u8 g_AreaScript14_8[AREA085_SCRIPT_14_8_BYTES] = {
    161, 1,   145, 0,   28,  159, 180, 70, 162, 161, 4,   13,  37,  128, 62,  0,   72,  161, 5,   156, 8,   22,
    159, 200, 3,   2,   161, 6,   227, 8,  162, 161, 9,   153, 0,   28,  159, 48,  82,  56,  161, 11,  157, 0,
    28,  159, 162, 161, 13,  57,  14,  18, 0,   0,   161, 14,  228, 161, 15,  14,  33,  0,   0,   82,  14,  5,
    0,   0,   82,  161, 16,  156, 8,   24, 159, 14,  49,  0,   0,   82,  14,  5,   0,   0,   82,  14,  41,  0,
    0,   82,  14,  5,   0,   0,   82,  2,  236, 1,   162, 161, 18,  14,  49,  0,   0,   82,  14,  5,   0,   0,
    82,  14,  41,  0,   0,   82,  14,  5,  0,   0,   82,  95,  14,  49,  0,   0,   82,  14,  5,   0,   0,   82,
    14,  41,  0,   0,   82,  14,  5,   0,  0,   82,  2,   236, 1,   227, 14,  162, 255, 0,   0,   0};

u8 g_AreaScript14_10[AREA085_SCRIPT_14_10_BYTES] = {
    13,  37,  128, 63, 0,   56,  218, 95,  227, 15,  60,  14,  18,  0,   0,   95, 95,  228, 145, 0,   28,  159,
    162, 161, 21,  95, 72,  82,  16,  82,  24,  82,  32,  82,  40,  82,  156, 8,  24,  159, 161, 23,  14,  47,
    0,   0,   82,  14, 3,   0,   0,   82,  14,  39,  0,   0,   82,  14,  3,   0,  0,   82,  95,  95,  14,  47,
    0,   0,   82,  14, 3,   0,   0,   82,  14,  39,  0,   0,   82,  14,  3,   0,  0,   82,  2,   236, 1,   162,
    161, 25,  95,  95, 236, 227, 16,  228, 48,  82,  56,  82,  217, 236, 95,  14, 49,  0,   0,   82,  14,  5,
    0,   0,   82,  14, 41,  0,   0,   82,  14,  5,   0,   0,   82,  2,   236, 3,  162, 161, 27,  14,  49,  0,
    0,   82,  14,  5,  0,   0,   82,  14,  41,  0,   0,   82,  14,  5,   0,   0,  82,  2,   236, 1,   222, 3,
    159, 162, 161, 29, 14,  99,  0,   0,   253, 222, 3,   159, 95,  95,  222, 3,  159, 162, 95,  95,  95,  95,
    222, 3,   159, 14, 100, 0,   1,   238, 95,  95,  222, 3,   159, 95,  222, 3,  159, 162, 161, 32,  14,  101,
    0,   0,   161, 34, 222, 3,   159, 162, 192, 0,   0,   0,   1,   193, 1,   1,  1,   2,   252, 30,  196, 2,
    0,   2,   0,   2,  2,   250, 95,  235, 255, 0,   0,   0};

u8 g_AreaScript14_7[AREA085_SCRIPT_14_7_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript14_9[AREA085_SCRIPT_14_9_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript14_11[AREA085_SCRIPT_14_11_BYTES] = {13, 0, 0, 0, 0, 255, 0, 0};

u8* g_AreaScripts14[AREA085_SCRIPTS_14_COUNT] = {
    g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2, g_AreaScript14_3, g_AreaScript14_4,  g_AreaScript14_5,
    g_AreaScript14_6, g_AreaScript14_7, g_AreaScript14_8, g_AreaScript14_9, g_AreaScript14_10, g_AreaScript14_11};

PORT(const)
Callback g_AreaAreaScripts[AREA085_AREA_SCRIPTS_COUNT] = {Area_GarrFightBeginWalk,
                                                          Area_GarrFightFollowGarr,
                                                          Area_GarrFightResetState,
                                                          Area_GarrFightSpawnBlinkLeader,
                                                          Area_GarrFightSpawnBlinkGarr,
                                                          Area_AngelTowerGarrFightSelectScript,
                                                          Area_AngelTowerGarrFightStartPaletteAnimation,
                                                          Area_ActorFreePalette,
                                                          Area_GarrFightLiftActor,
                                                          Area_AngelTowerGarrFightPlaySound};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       NULL,
                       g_AreaAreaScripts,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[4],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       0,
                       3,
                       0,
                       0,
                       NULL,
                       NULL,
                       g_AreaAreaScripts,
                       Area_AngelTowerGarrFightFadePaletteDown};

/* D_801F4308 */
u8 g_AreaGarrFightPaletteScript[AREA085_GARR_FIGHT_PALETTE_SCRIPT_BYTES] = {
    33, 42, 9, 3, 33, 51, 9, 3, 33, 60,  9, 3, 33, 69,  9, 3, 33,  78, 9, 3,
    33, 87, 9, 3, 33, 96, 9, 3, 33, 105, 9, 3, 33, 114, 9, 3, 255, 9,  0, 0};

/* D_801F4330 */
u8* g_AreaGarrFightPaletteFrames[AREA085_GARR_FIGHT_PALETTE_FRAMES_COUNT] = {
    g_AreaGarrFightPaletteScript, g_AreaGarrFightPaletteScript, g_AreaGarrFightPaletteScript};
