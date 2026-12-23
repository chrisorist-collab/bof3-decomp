#include "area175_13.h"

/* area175: the overlay's own code, ahead of the first recurring or proven edge. */

static void Area_DrawSpinTriangle(const SpinEffect* spin);

/* func_801F2C18 */
MATCH static void Area_RunMode(void) {
    SYS_DISPATCH_BYTE(g_AreaFairyDolphinSpinModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2C5C */
MATCH void Area_FairyVillageDolphinInitSpins(void) {
    SpinEffect* spin;
    s32         i;

    spin = AREA_SPIN_EFFECTS;
    i    = 0;
    do {
        Area_InitSpin(spin);
        i += 1;
        spin++;
    } while ((i & BYTE_MASK) < 0x20U);
    SELF(Actor)->timer = 0;
    SELF(Actor)->header.mode += 1;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_UpdateSpin.inc.c"

/* func_801F2E0C */
MATCH void Area_ClearActor(void) {
    Actor_Clear();
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_DrawSpinTriangle.inc.c"

/* func_801F2E2C */
MATCH static void Area_DrawSpinTriangle(const SpinEffect* spin) {
    Area_DrawSpinTriangleOn(spin, 1);
}

/* area175: code that recurs in other area overlays. */

#define AREA175_EXITS_BYTES           36
#define AREA175_SETUP_STREAM_BYTES    756
#define AREA175_SCRIPT_0_BYTES        12
#define AREA175_SCRIPT_1_BYTES        40
#define AREA175_SCRIPT_2_BYTES        72
#define AREA175_SCRIPT_3_BYTES        52
#define AREA175_SCRIPT_4_BYTES        4
#define AREA175_SCRIPT_5_BYTES        380
#define AREA175_SCRIPT_6_BYTES        36
#define AREA175_SCRIPT_7_BYTES        48
#define AREA175_SCRIPT_8_BYTES        44
#define AREA175_SCRIPT_9_BYTES        32
#define AREA175_SCRIPT_10_BYTES       60
#define AREA175_SCRIPT_11_BYTES       32
#define AREA175_SCRIPT_12_BYTES       4
#define AREA175_SCRIPT_13_BYTES       48
#define AREA175_SCRIPTS_COUNT         14
#define AREA175_SCRIPT_14_0_BYTES     8
#define AREA175_SCRIPT_14_1_BYTES     8
#define AREA175_SCRIPT_14_2_BYTES     8
#define AREA175_SCRIPT_14_3_BYTES     8
#define AREA175_SCRIPT_14_4_BYTES     4
#define AREA175_SCRIPT_14_5_BYTES     64
#define AREA175_SCRIPT_14_6_BYTES     60
#define AREA175_SCRIPT_14_7_BYTES     64
#define AREA175_SCRIPT_14_8_BYTES     268
#define AREA175_SCRIPT_14_9_BYTES     184
#define AREA175_SCRIPT_14_10_BYTES    204
#define AREA175_SCRIPT_14_11_BYTES    52
#define AREA175_SCRIPT_14_12_BYTES    60
#define AREA175_SCRIPT_14_13_BYTES    56
#define AREA175_SCRIPT_14_14_BYTES    12
#define AREA175_SCRIPT_14_15_BYTES    12
#define AREA175_SCRIPT_14_16_BYTES    12
#define AREA175_SCRIPT_14_17_BYTES    28
#define AREA175_SCRIPT_14_18_BYTES    8
#define AREA175_SCRIPTS_14_COUNT      19
#define AREA175_CAMERA_SCRIPT_0_BYTES 52
#define AREA175_CAMERA_SCRIPTS_COUNT  1
#define AREA175_SETUP_CHAIN_0_BYTES   36
#define AREA175_SETUP_CHAIN_1_BYTES   12
#define AREA175_SETUP_CHAIN_2_BYTES   12
#define AREA175_SETUP_CHAIN_3_BYTES   12
#define AREA175_SETUP_CHAIN_4_BYTES   12
#define AREA175_SETUP_CHAIN_5_BYTES   12
#define AREA175_SETUP_CHAIN_6_BYTES   12
#define AREA175_SETUP_CHAIN_7_BYTES   12
#define AREA175_SETUP_CHAIN_8_BYTES   12
#define AREA175_SETUP_CHAIN_9_BYTES   12
#define AREA175_SETUP_CHAIN_10_BYTES  12
#define AREA175_SETUP_CHAIN_11_BYTES  12
#define AREA175_SETUP_LISTS_COUNT     12
#define AREA175_STEPS_COUNT           37

#include "shared/Area_InitSpin.inc.c"

/* func_801F31E4 */
MATCH static void Area_DolphinFadeUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaFairyDolphinFadeModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F3228 */
MATCH static void Area_DolphinFadeStart(void) {
    Actor* work;

    SELF(Actor)->timer       = 16;
    SELF(Actor)->header.mode = 1;
    work                     = SELF(Actor);
    work->tint.rgb.b         = 0;
    work->tint.rgb.g         = 0;
    work->tint.rgb.r         = 0;
}

/* func_801F3264 */
MATCH static void Area_DolphinFadeIn(void) {
    SELF(Actor)->timer -= 1;
    if (SELF(Actor)->timer != 0) {
        SELF(Actor)->tint.rgb.r += 6;
        SELF(Actor)->tint.rgb.g += 6;
        SELF(Actor)->tint.rgb.b += 6;
    } else {
        MESSAGE_START_WAIT(MSG_AREA175_ASK_REPLAY_SCENE);
        SELF(Actor)->header.mode = 2;
    }
    Area_DrawScreenTint();
}

/* func_801F3324 */
MATCH static void Area_DolphinFadeWaitMessage(void) {
    if (g_GameRequest != GAME_REQUEST_MESSAGE) {
        SELF(Actor)->timer       = 16;
        SELF(Actor)->header.mode = 3;
    }
    Area_DrawScreenTint();
}

/* func_801F3374 */
MATCH static void Area_FadeOutScreenTint(void) {
    SELF(Actor)->timer -= 1;
    if (SELF(Actor)->timer != 0) {
        SELF(Actor)->tint.rgb.r -= 6;
        SELF(Actor)->tint.rgb.g -= 6;
        SELF(Actor)->tint.rgb.b -= 6;
    } else {
        SELF(Actor)->header.mode = 4;
    }
    Area_DrawScreenTint();
}

/* func_801F3418 */
MATCH static void Area_DolphinEndFade(void) {
    Actor_Clear();
}

/* Shared code, placed here for link order. */
#include "shared/Area_DrawScreenTint.inc.c"

static void Area_DolphinDrawDisc(s16 x, s16 y, s16 radius);

/* func_801F3438 */
MATCH void Area_DrawScreenTint(void) {
    GFX_DrawTintLayer(GFX_LAYER_EFFECT_FRONT, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, FONT_TPAGE_X, FONT_TPAGE_Y));
}

/* func_801F352C */
MATCH static void Area_RunDolphinDisc(void) {
    SYS_DISPATCH_BYTE(g_AreaFairyDolphinDiscModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F3570 */
MATCH static void Area_DolphinDiscStart(void) {
    SELF(Actor)->timer = 0;
    SELF(Actor)->header.mode++;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 14));
}

/* func_801F35B4 */
MATCH static void Area_DolphinDiscGrow(void) {
    Area_DolphinDrawDisc((s16)SELF(Actor)->screen_x, SELF(Actor)->screen_y, SELF(Actor)->timer);
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->timer >= 31U) {
        SELF(Actor)->timer = 30;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F3644 */
MATCH static void Area_DolphinDiscShrink(void) {
    u8 mode;

    Area_DolphinDrawDisc((s16)SELF(Actor)->screen_x, SELF(Actor)->screen_y, SELF(Actor)->timer);
    ACTOR_COUNT_DOWN(SELF(Actor), mode, timer);
    if (!(mode & BYTE_MASK)) {
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F36BC */
MATCH static void Area_DolphinDiscEnd(void) {
    Actor_Clear();
}

/* Draws a filled disc as a fan of 32 semi-transparent Gouraud triangles around (x, y) with the
 * given radius; the centre corner is white and the rim black. */
/* func_801F36DC */
MATCH static void Area_DolphinDrawDisc(s16 x, s16 y, s16 radius) {
    POLY_G3* packet;
    s32      angle;
    s32      next;
    s32      other;
    s32      scale;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI,
                            GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y) & HALF_MASK);
    angle = 0;
    do {
        packet = GFX_BeginPolyG3(1);
        next   = angle + 128;
        other  = (u16)next;
        setXY2(packet, x, y, (s16)(x + FIXED_MUL(radius, rcos((u16)angle))),
               (s16)(y + FIXED_MUL(radius, rsin((u16)angle))));
        packet->x2 = (s16)(x + FIXED_MUL(radius, rcos(other)));
        scale      = rsin(other);
        PSX_SET_NEUTRAL_RGB(packet);
        setRGB1(packet, 0, 0, 0);
        setRGB2(packet, 0, 0, 0);
        packet->y2 = (s16)(y + FIXED_MUL(radius, scale));
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G3));
        angle = next;
    } while ((u16)angle < ONE);
}

/* func_801F3D60 */
/* func_801F3D94 */
/* func_801F3DB8 */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Fairy_Answers.inc.c"

/* func_801F3D60 */

/* func_801F3D94 */

/* func_801F3DB8 */

/* func_801F3F2C */
MATCH s32 Area_FairyVillageDolphinReturnFromCell(s32 entry_x, s32 entry_y) {
    u8* flag;

    if ((u32)(FIX_INT(entry_x) - 65) < 4 && (u32)(FIX_INT(entry_y) - 20) < 4) {
        flag = &g_FairyReturnArmed;
        if (*flag != 0) {
            *flag = 0;
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 12));
            Game_RequestAreaChange(g_SaveData.return_point.area_id, g_SaveData.return_point.x,
                                   g_SaveData.return_point.y, FACING_DOWN_RIGHT);
        }
    } else {
        g_FairyReturnArmed = 1;
    }
    return 0;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_QueueSelectEffect.inc.c"

/* Area_PinActorToScrollX */
/* Area_PinActorToScrollX */
/* func_801F3FDC */
MATCH void Area_PinActorToScrollX(void) {
    if (g_AreaScrollTargetX <= TO_COORD(46)) {
        SELF(Actor)->pos.x.fixed = g_AreaScrollTargetX;
    }
}

/* func_801F400C */
MATCH static void Area_FairyVillageDolphinShakeDuringMessage(void) {
    if (g_GameRequest == GAME_REQUEST_MESSAGE) {
        SELF(Actor)->pos.x.fixed += g_AreaFairyDolphinFloatOffsets[g_FrameCount & 0xF] << 11;
        SELF(Actor)->pos.y.fixed -= g_AreaFairyDolphinFloatOffsets[g_FrameCount & 0xF] << 11;
        g_CurrentActor->script_cursor -= 2;
    } else {
        COORD_SET_INT(SELF(Actor)->pos.x, 44);
        COORD_SET_INT(SELF(Actor)->pos.y, 92);
        SELF(Actor)->vars[1] = 0;
    }
}

/* func_801F40AC */
MATCH void Area_FairyVillageDolphinSpawnSpins(void) {
    u8 slot;

    SELF(Actor)->param.actor_slot = Actor_FindFreeSpawned();
    slot                          = SELF(Actor)->param.actor_slot;
    if (slot != GAME_NONE) {
        g_SpawnedActors[slot].header.flags                  = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[SELF(Actor)->param.actor_slot].type = 0x1F;
        COORD_SET_INT(g_SpawnedActors[SELF(Actor)->param.actor_slot].pos.x, 46);
        COORD_SET_INT(g_SpawnedActors[SELF(Actor)->param.actor_slot].pos.y, 92);
        COORD_SET_INT(g_SpawnedActors[SELF(Actor)->param.actor_slot].pos.z, 416);
        return;
    }
    g_CurrentActor->script_cursor -= 2;
}

/* func_801F4204 */
MATCH void Area_RunSubStep(void) {
    SYS_DISPATCH_BYTE(g_AreaFairyDolphinShakeStepHandlers, SELF(Actor)->vars[1]);
}

/* func_801F4248 */
MATCH static void Area_FairyVillageDolphinStartShake(void) {
    Actor* work;

    work          = (Actor*)SELF(volatile Actor);
    work->counter = 0x20;
    work          = SELF(Actor);
    work->vars[1] = 1;
}

/* func_801F426C */
MATCH static void Area_FairyVillageDolphinShakeStep(void) {
    Actor* work;
    Actor* check;

    work = SELF(Actor);
    work->counter--;
    if (work->counter != 0) {
        check = SELF(Actor);
        check->pos.x.fixed += g_AreaFairyDolphinShakeOffsets[check->counter & 0xF] << 11;
        check->pos.y.fixed -= g_AreaFairyDolphinShakeOffsets[check->counter & 0xF] << 11;
        g_CurrentActor->script_cursor -= 2;
    } else {
        SELF(Actor)->vars[1] = 0;
    }
}

/* func_801F431C */
MATCH static void Area_FairyVillageDolphinSpawnDisc(void) {
    SpawnedActor* slot;
    s32           index;

    index = Actor_FindFreeSpawned() & BYTE_MASK;
    if (index != GAME_NONE) {
        slot               = &g_SpawnedActors[index];
        slot->header.flags = ACTOR_FLAG_IN_USE;
        slot->type         = 0x39;
        slot->screen_x     = SELF(Actor)->screen_x;
        slot->screen_y     = SELF(Actor)->screen_y;
    }
}

/* func_801F439C */
MATCH void Area_FairyVillageDolphinShowMessage(void) {
    AreaLoad* bank;
    u8**      table;
    u8*       row;

    bank  = g_AreaLoads[g_GameArea.area_id];
    table = bank->scripts;
    row   = table[g_ScriptState->script_index];
    row += g_ScriptState->cursor;
    MESSAGE_START_WAIT(g_AreaFairyDolphinMessages[row[2]]);
    g_ScriptState->flags &= ~0x10;
    g_ScriptState->flags |= 0x20;
    g_ScriptState->cursor++;
}

/* func_801F446C */
MATCH static void Area_FairyVillageDolphinStartRouteScript(void) {
    g_ScriptState->flags |= 0x40;
    SELF(Actor)->option_flags |= ACTOR_OPT_ROUTE_LOCKED;
    SELF(Actor)->header.flags |= ACTOR_FLAG_STEP_MOVE;
    Script_Select(0xAU);
}

/* Area_FairyVillageDisarmReturn */
/* func_801F44D8 */
MATCH static void Area_FairyVillageDisarmReturn(void) {
    if (g_ScenarioState.scenario_id >= SCENARIO_ADULT_DAUNA) {
        Fairy_InitVillage();
    }
    g_FairyReturnArmed = 0;
    if (g_GameArea.cell_type != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 12));
    }
}

/* Area_FairyVillageCheckEventCell */
/* func_801F4528 */
MATCH s32 Area_FairyVillageCheckEventCell(u16 handler_x, u16 handler_y) {
    if (handler_x == 0x3F && handler_y == 0xE && g_Game.members[0].facing == FACING_UP) {
        if (g_ScenarioState.scenario_id >= SCENARIO_ADULT_DAUNA) {
            g_SaveData.scene_event.mode = 0x1A;
        } else {
            g_SaveData.scene_event.mode = SCENE_EVENT_MESSAGE;
        }
        return 1;
    }
    return 0;
}

/* func_801F4594 */
MATCH void Area_FairyVillageDolphinSetupScene(Actor* actor) {
    actor->header.mode   = 4;
    actor->move_mode     = 2;
    actor->script_index  = 0xD;
    actor->script_cursor = 0;
    SYS_SetFlag(g_SaveData.scene_event_flags, 149);
    Scene_SetupParty(4);
    g_ScriptVars[0] = 0;
}

/* D_801F45EC */
PORT(const)
Callback g_AreaFairyDolphinSpinModeHandlers[AREA175_FAIRY_DOLPHIN_SPIN_MODE_HANDLERS_COUNT] = {
    Area_FairyVillageDolphinInitSpins, Area_UpdateSpin, Area_ClearActor};

/* D_801F45F8 */
PORT(const)
Callback g_AreaFairyDolphinFadeModeHandlers[AREA175_FAIRY_DOLPHIN_FADE_MODE_HANDLERS_COUNT] = {
    Area_DolphinFadeStart, Area_DolphinFadeIn, Area_DolphinFadeWaitMessage, Area_FadeOutScreenTint,
    Area_DolphinEndFade};

/* D_801F460C */
PORT(const)
Callback g_AreaFairyDolphinDiscModeHandlers[AREA175_FAIRY_DOLPHIN_DISC_MODE_HANDLERS_COUNT] = {
    Area_DolphinDiscStart, Area_DolphinDiscGrow, Area_DolphinDiscShrink, Area_DolphinDiscEnd};

u8 g_AreaExits[AREA175_EXITS_BYTES] = {52, 10, 175, 0, 128, 45, 0,  96, 0,  2, 1, 0,  45, 97, 175, 0, 128, 52,
                                       0,  11, 0,   2, 5,   0,  63, 25, 87, 0, 0, 38, 0,  38, 0,   2, 4,   0};

u8 g_AreaSetupStream[AREA175_SETUP_STREAM_BYTES] = {
    240, 0,   7,   240, 8,   1,   241, 2,   1,   241, 2,   0,   5,   1,   134, 0,   3,   3,   1,   45,  0,   93,  4,
    2,   0,   0,   255, 255, 1,   5,   1,   135, 0,   3,   3,   0,   44,  0,   92,  4,   2,   0,   0,   255, 255, 2,
    5,   1,   136, 0,   3,   3,   0,   47,  0,   92,  4,   2,   0,   0,   255, 255, 3,   253, 21,  1,   134, 0,   3,
    3,   1,   45,  0,   93,  6,   2,   0,   0,   0,   13,  21,  1,   135, 0,   3,   3,   0,   45,  0,   92,  3,   2,
    0,   0,   0,   14,  21,  1,   136, 0,   3,   3,   0,   46,  0,   92,  3,   2,   0,   0,   0,   15,  254, 29,  2,
    220, 0,   3,   3,   0,   42,  0,   92,  6,   2,   0,   8,   0,   16,  253, 241, 2,   2,   5,   1,   134, 0,   3,
    3,   1,   45,  0,   92,  4,   2,   0,   0,   255, 255, 9,   5,   1,   135, 0,   3,   3,   0,   42,  0,   93,  4,
    2,   0,   132, 255, 255, 10,  13,  2,   220, 0,   3,   3,   0,   42,  0,   92,  4,   2,   0,   8,   0,   16,  11,
    253, 21,  1,   134, 0,   3,   3,   1,   45,  0,   92,  6,   0,   0,   0,   0,   51,  23,  1,   135, 0,   3,   3,
    0,   43,  0,   92,  6,   0,   0,   0,   0,   52,  21,  1,   136, 0,   3,   3,   0,   48,  0,   93,  3,   2,   0,
    0,   0,   53,  19,  2,   220, 0,   3,   3,   0,   42,  0,   92,  6,   0,   0,   0,   0,   54,  254, 254, 254, 240,
    8,   0,   241, 2,   1,   240, 9,   1,   5,   0,   204, 0,   3,   3,   0,   33,  0,   32,  4,   2,   0,   0,   255,
    255, 4,   0,   1,   190, 0,   3,   3,   0,   34,  0,   32,  4,   2,   0,   8,   255, 255, 4,   117, 1,   133, 3,
    3,   0,   45,  0,   44,  4,   2,   0,   1,   255, 255, 5,   0,   5,   1,   134, 0,   3,   3,   0,   36,  0,   22,
    4,   2,   0,   129, 255, 255, 6,   5,   1,   135, 0,   3,   3,   0,   37,  0,   21,  4,   2,   0,   129, 255, 255,
    7,   5,   1,   136, 0,   3,   3,   0,   35,  0,   21,  4,   2,   0,   129, 255, 255, 8,   254, 253, 241, 2,   2,
    23,  1,   136, 0,   3,   3,   0,   57,  1,   15,  6,   0,   0,   0,   0,   44,  254, 254, 254, 254, 241, 14,  7,
    19,  1,   135, 0,   3,   3,   0,   49,  0,   12,  6,   0,   0,   0,   0,   0,   19,  1,   136, 0,   3,   3,   0,
    49,  0,   12,  6,   0,   0,   0,   0,   0,   19,  1,   135, 0,   3,   3,   0,   49,  0,   12,  6,   0,   0,   0,
    0,   0,   19,  1,   136, 0,   3,   3,   0,   49,  0,   12,  6,   0,   0,   0,   0,   0,   19,  1,   135, 0,   3,
    3,   0,   49,  0,   12,  6,   0,   0,   0,   0,   0,   19,  1,   136, 0,   3,   3,   0,   49,  0,   12,  6,   0,
    0,   0,   0,   0,   19,  1,   135, 0,   3,   3,   0,   49,  0,   12,  6,   0,   0,   0,   0,   0,   19,  1,   136,
    0,   3,   3,   0,   49,  0,   12,  6,   0,   0,   0,   0,   0,   19,  1,   135, 0,   3,   3,   0,   49,  0,   12,
    6,   0,   0,   0,   0,   0,   19,  1,   136, 0,   3,   3,   0,   49,  0,   12,  6,   0,   0,   0,   0,   0,   19,
    1,   135, 0,   3,   3,   0,   49,  0,   12,  6,   0,   0,   0,   0,   0,   19,  1,   136, 0,   3,   3,   0,   49,
    0,   12,  6,   0,   0,   0,   0,   0,   19,  1,   135, 0,   3,   3,   0,   49,  0,   12,  6,   0,   0,   0,   0,
    0,   19,  1,   136, 0,   3,   3,   0,   49,  0,   12,  6,   0,   0,   0,   0,   0,   19,  1,   135, 0,   3,   3,
    0,   49,  0,   12,  6,   0,   0,   0,   0,   0,   19,  1,   136, 0,   3,   3,   0,   49,  0,   12,  6,   0,   0,
    0,   0,   0,   19,  1,   135, 0,   3,   3,   0,   49,  0,   12,  6,   0,   0,   0,   0,   0,   19,  1,   136, 0,
    3,   3,   0,   49,  0,   12,  6,   0,   0,   0,   0,   0,   19,  1,   135, 0,   3,   3,   0,   49,  0,   12,  6,
    0,   0,   0,   0,   0,   19,  1,   136, 0,   3,   3,   0,   49,  0,   12,  6,   0,   0,   0,   0,   0,   21,  1,
    134, 0,   3,   3,   0,   49,  0,   12,  6,   0,   0,   0,   192, 0,   254, 241, 9,   1,   240, 8,   0,   3,   1,
    134, 0,   3,   3,   0,   39,  0,   38,  4,   2,   0,   129, 0,   0,   0,   254, 254, 255, 0,   0};

u8 g_AreaScript0[AREA175_SCRIPT_0_BYTES] = {222, 0, 10, 0, 222, 1, 1, 64, 0, 0, 0, 0};

u8 g_AreaScript1[AREA175_SCRIPT_1_BYTES] = {244, 255, 224, 0,   161, 9,  14,  9,   1, 1,  227, 8,  162, 161,
                                            11,  95,  228, 162, 161, 14, 14,  8,   1, 0,  253, 14, 8,   1,
                                            0,   253, 228, 88,  227, 11, 162, 226, 0, 13, 255, 0};

u8 g_AreaScript2[AREA175_SCRIPT_2_BYTES] = {
    161, 3,   200, 3,  130, 227, 3,   162, 161, 5,   200, 1,   130, 200, 3,   130, 14,  10, 0,   1,   227, 5, 228, 162,
    161, 7,   149, 0,  40,  159, 236, 227, 7,   222, 2,   236, 162, 232, 3,   41,  14,  11, 0,   0,   222, 3, 82,  178,
    8,   159, 90,  95, 162, 232, 2,   161, 10,  13,  45,  0,   92,  0,   228, 95,  200, 5,  130, 162, 226, 0, 14,  255};

u8 g_AreaScript3[AREA175_SCRIPT_3_BYTES] = {
    161, 4, 200, 1,   2, 200, 5, 2,  14, 9,   1,   1, 227, 4,  162, 161, 6,  228, 200, 1, 130, 200, 7,  130, 147, 0, 40,
    227, 6, 162, 161, 8, 232, 3, 73, 73, 235, 232, 2, 161, 10, 235, 228, 95, 200, 5,   2, 226, 0,   15, 255, 0};

u8 g_AreaScript4[AREA175_SCRIPT_4_BYTES] = {242, 3, 26, 230};

u8 g_AreaScript5[AREA175_SCRIPT_5_BYTES] = {
    14,  14,  1,  1,   244, 1,   64,  0,   161, 4,  217, 235, 178, 0,   250, 6,   14,  1,   64,  235, 178, 13,  162,
    161, 10,  13, 42,  0,   49,  0,   244, 1,   64, 0,   178, 0,   14,  16,  0,   0,   235, 250, 0,   6,   1,   64,
    14,  15,  0,  0,   250, 1,   6,   1,   64,  14, 16,  0,   0,   250, 0,   2,   1,   64,  14,  15,  1,   0,   250,
    7,   6,   1,  64,  14,  14,  1,   0,   250, 6,  4,   1,   64,  14,  13,  1,   0,   250, 5,   6,   1,   64,  14,
    12,  0,   0,  250, 4,   2,   1,   64,  14,  13, 0,   0,   250, 3,   2,   1,   64,  14,  14,  0,   0,   250, 2,
    2,   1,   64, 14,  15,  0,   0,   250, 1,   2,  1,   64,  162, 250, 1,   6,   1,   64,  14,  16,  0,   0,   250,
    1,   16,  1,  64,  178, 13,  14,  3,   0,   1,  210, 161, 17,  178, 9,   95,  162, 244, 0,   224, 0,   245, 161,
    21,  14,  4,  0,   0,   253, 14,  6,   0,   1,  238, 162, 161, 25,  14,  5,   0,   1,   161, 28,  14,  7,   0,
    1,   95,  95, 162, 161, 30,  178, 2,   14,  8,  0,   0,   253, 14,  7,   0,   1,   238, 227, 28,  162, 161, 32,
    14,  8,   0,  1,   10,  5,   254, 2,   2,   6,  33,  3,   64,  5,   64,  6,   10,  6,   253, 14,  7,   0,   1,
    238, 10,  0,  80,  6,   35,  3,   64,  0,   64, 1,   10,  1,   4,   50,  3,   64,  3,   64,  2,   10,  2,   161,
    41,  14,  6,  0,   1,   161, 42,  14,  7,   0,  1,   95,  95,  162, 161, 44,  178, 2,   14,  8,   0,   0,   253,
    14,  7,   0,  1,   238, 227, 32,  162, 161, 46, 14,  8,   0,   1,   10,  7,   254, 2,   2,   6,   47,  3,   64,
    7,   64,  8,  10,  8,   253, 14,  7,   0,   1,  238, 10,  3,   161, 51,  149, 0,   20,  159, 161, 52,  217, 227,
    36,  14,  6,  0,   1,   162, 161, 54,  147, 0,  20,  159, 162, 161, 58,  178, 5,   14,  9,   0,   1,   162, 161,
    61,  178, 6,  14,  10,  0,   1,   162, 161, 63, 178, 7,   14,  11,  0,   0,   162, 161, 65,  222, 4,   178, 10,
    162, 14,  0,  0,   1,   227, 42,  162, 255, 0,  0,   0};

u8 g_AreaScript6[AREA175_SCRIPT_6_BYTES] = {161, 50,  235, 60,  62,  145, 0,   40, 217, 162, 227, 35,
                                            161, 62,  60,  227, 41,  162, 161, 66, 232, 3,   200, 1,
                                            128, 200, 5,   128, 200, 1,   128, 31, 31,  31,  230, 0};

u8 g_AreaScript7[AREA175_SCRIPT_7_BYTES] = {161, 50, 235, 62,  62, 161, 53,  60, 200, 7,   130, 227, 37,  162, 161, 56,
                                            200, 5,  2,   227, 38, 162, 161, 60, 58,  227, 40,  162, 161, 66,  232, 3,
                                            200, 1,  128, 200, 5,  128, 200, 1,  128, 31,  31,  31,  230, 0,   0,   0};

u8 g_AreaScript8[AREA175_SCRIPT_8_BYTES] = {161, 50, 235, 62,  62,  161, 57,  62,  227, 39,  162, 161, 66, 232, 3,
                                            200, 1,  128, 200, 5,   128, 200, 1,   128, 31,  31,  31,  13, 57,  0,
                                            15,  1,  72,  211, 226, 0,   44,  232, 2,   228, 255, 0,   0,  0};

u8 g_AreaScript9[AREA175_SCRIPT_9_BYTES] = {161, 8, 200, 1,   130, 200, 5,  130, 227, 48,  162, 161, 12, 227, 49,  162,
                                            200, 7, 130, 162, 161, 15,  77, 200, 4,   130, 227, 50,  95, 95,  162, 255};

u8 g_AreaScript10[AREA175_SCRIPT_10_BYTES] = {161, 1,   200, 4,   130, 145, 0,  40,  159, 232, 3,   162, 227, 45,  52,
                                              42,  162, 178, 3,   14,  16,  0,  0,   253, 162, 161, 5,   228, 217, 200,
                                              0,   1,   162, 232, 2,   18,  28, 200, 5,   130, 236, 227, 46,  162, 161,
                                              9,   74,  200, 4,   130, 14,  0,  0,   0,   18,  162, 255, 0,   0,   0};

u8 g_AreaScript11[AREA175_SCRIPT_11_BYTES] = {161, 13, 192, 0, 0, 0,  1,   222, 5,   193, 1, 1,   1,  2,   252, 28,
                                              95,  14, 5,   0, 1, 95, 193, 255, 255, 255, 2, 252, 28, 162, 255, 0};

u8 g_AreaScript12[AREA175_SCRIPT_12_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript13[AREA175_SCRIPT_13_BYTES] = {
    241, 145, 0,   40,  159, 222, 6, 0,   217, 162, 161, 2, 3,   7,   222, 6, 1,  217, 162, 161, 4,   228, 222, 6,
    2,   217, 162, 161, 6,   3,   7, 215, 2,   222, 6,   3, 217, 226, 192, 0, 56, 228, 160, 0,   255, 0,   0,   0};

u8* g_AreaScripts[AREA175_SCRIPTS_COUNT] = {
    g_AreaScript0, g_AreaScript1, g_AreaScript2, g_AreaScript3,  g_AreaScript4,  g_AreaScript5,  g_AreaScript6,
    g_AreaScript7, g_AreaScript8, g_AreaScript9, g_AreaScript10, g_AreaScript11, g_AreaScript12, g_AreaScript13};

u8 g_AreaScript14_0[AREA175_SCRIPT_14_0_BYTES] = {3, 0, 1, 5, 0, 1, 2, 0};

u8 g_AreaScript14_1[AREA175_SCRIPT_14_1_BYTES] = {51, 0, 1, 5, 3, 4, 5, 0};

u8 g_AreaScript14_2[AREA175_SCRIPT_14_2_BYTES] = {3, 0, 1, 5, 6, 7, 8, 0};

u8 g_AreaScript14_3[AREA175_SCRIPT_14_3_BYTES] = {3, 0, 1, 5, 9, 10, 11, 0};

u8 g_AreaScript14_4[AREA175_SCRIPT_14_4_BYTES] = {195, 12, 13, 13};

u8 g_AreaScript14_5[AREA175_SCRIPT_14_5_BYTES] = {
    13,  44,  0,   95, 0,  24,  161, 1,  227, 2,  162, 147, 0,   28,  159, 162, 161, 5,   147, 0,  28,  159,
    161, 8,   147, 0,  28, 159, 161, 12, 147, 0,  28,  159, 161, 13,  14,  37,  0,   0,   227, 10, 162, 161,
    17,  228, 32,  80, 40, 80,  161, 18, 14,  31, 0,   0,   83,  228, 227, 12,  133, 162, 239, 0};

u8 g_AreaScript14_6[AREA175_SCRIPT_14_6_BYTES] = {13,  47, 0,   95,  0, 24,  161, 2,   147, 0,   28, 159, 161, 5,  147,
                                                  0,   28, 159, 161, 8, 147, 0,   28,  159, 161, 12, 147, 0,   28, 159,
                                                  227, 9,  88,  200, 7, 2,   162, 161, 16,  14,  35, 0,   0,   83, 14,
                                                  7,   0,  0,   83,  2, 246, 1,   88,  162, 161, 19, 162, 239, 0,  0};

u8 g_AreaScript14_7[AREA175_SCRIPT_14_7_BYTES] = {
    13,  45, 1,   95,  0,  24,  14,  52,  0,   0, 161, 2,   147, 0,  40,  159, 161, 5,  147, 0,  40, 159,
    161, 8,  147, 0,   40, 159, 161, 12,  147, 0, 40,  159, 161, 15, 228, 32,  80,  40, 80,  14, 31, 0,
    0,   82, 162, 161, 17, 228, 82,  200, 7,   2, 14,  35,  0,   0,  82,  162, 161, 20, 162, 239};

u8 g_AreaScript14_8[AREA175_SCRIPT_14_8_BYTES] = {
    13,  38,  0,   28,  0,   56,  14,  54,  0,   0,   161, 2,   149, 0,   28,  159, 228, 232, 3,   162, 50, 58,  161,
    5,   13,  34,  0,   32,  0,   161, 6,   200, 1,   2,   162, 161, 8,   14,  29,  0,   0,   81,  14,  1,  0,   0,
    81,  228, 200, 5,   130, 162, 238, 14,  72,  0,   0,   161, 10,  14,  71,  0,   0,   161, 15,  178, 11, 95,  162,
    161, 18,  14,  72,  0,   0,   161, 20,  228, 80,  48,  80,  46,  48,  80,  56,  162, 14,  54,  0,   0,  161, 23,
    147, 0,   28,  159, 161, 24,  228, 200, 3,   2,   227, 25,  162, 161, 27,  200, 2,   2,   95,  24,  95, 16,  95,
    72,  161, 29,  200, 5,   2,   162, 95,  14,  128, 0,   1,   161, 31,  147, 0,   28,  159, 95,  227, 29, 162, 95,
    227, 30,  162, 95,  95,  162, 10,  0,   80,  6,   35,  3,   64,  0,   64,  1,   10,  1,   4,   50,  3,  64,  3,
    64,  2,   10,  2,   161, 41,  228, 32,  95,  24,  95,  16,  95,  72,  161, 43,  200, 5,   2,   162, 95, 14,  128,
    0,   1,   161, 45,  147, 0,   28,  159, 95,  227, 33,  162, 95,  227, 34,  162, 95,  95,  160, 50,  10, 3,   161,
    51,  14,  132, 0,   0,   253, 228, 200, 1,   130, 161, 53,  14,  45,  0,   0,   161, 55,  228, 200, 5,  2,   162,
    161, 64,  147, 0,   28,  159, 162, 161, 66,  147, 0,   28,  14,  13,  0,   1,   28,  56,  228, 161, 67, 95,  95,
    147, 0,   28,  159, 227, 43,  162, 130, 162, 131, 162, 95,  95,  239, 0};

u8 g_AreaScript14_9[AREA175_SCRIPT_14_9_BYTES] = {
    13,  38,  0,   29, 0,   24,  14,  52,  0,   0,   161, 2,   149, 0,   28, 159, 228, 200, 5,   2,  232, 3,   58,
    161, 5,   13,  38, 0,   32,  0,   161, 6,   200, 1,   2,   161, 8,   14, 29,  0,   0,   81,  14, 1,   0,   0,
    81,  228, 200, 5,  2,   161, 10,  56,  161, 16,  162, 161, 23,  147, 0,  28,  159, 227, 24,  14, 33,  0,   0,
    82,  228, 82,  2,  249, 1,   95,  95,  162, 161, 25,  14,  88,  0,   0,  253, 227, 26,  228, 80, 200, 0,   130,
    162, 161, 27,  20, 242, 7,   24,  162, 10,  0,   80,  6,   35,  3,   64, 0,   64,  1,   10,  1,  4,   50,  3,
    64,  3,   64,  2,  10,  2,   161, 41,  13,  38,  0,   32,  0,   16,  20, 242, 7,   24,  162, 10, 3,   28,  161,
    51,  242, 3,   18, 50,  161, 57,  14,  40,  0,   0,   84,  14,  4,   0,  0,   84,  14,  48,  0,  0,   84,  14,
    4,   0,   0,   84, 2,   236, 1,   161, 66,  149, 0,   28,  159, 161, 68, 130, 131, 161, 69,  95, 95,  239, 0};

u8 g_AreaScript14_10[AREA175_SCRIPT_14_10_BYTES] = {
    13,  36,  0,   30,  0,   56,  161, 1,   227, 18,  95,  95,  14, 97,  0,   0,   253, 95,  145, 0,   40,  159, 162,
    236, 227, 19,  161, 5,   236, 13,  36,  0,   30,  0,   161, 6,  228, 161, 7,   227, 20,  14,  68,  0,   0,   87,
    238, 162, 161, 10,  161, 14,  162, 161, 18,  56,  228, 161, 19, 95,  95,  227, 21,  14,  41,  0,   0,   82,  14,
    5,   0,   0,   82,  14,  49,  0,   0,   82,  14,  5,   0,   0,  82,  2,   236, 1,   227, 22,  162, 161, 22,  145,
    0,   40,  159, 227, 23,  162, 147, 0,   40,  159, 161, 26,  14, 33,  0,   0,   82,  228, 227, 27,  162, 200, 7,
    130, 242, 7,   24,  10,  0,   80,  6,   35,  3,   64,  0,   64, 1,   10,  1,   4,   50,  3,   64,  3,   64,  2,
    10,  2,   161, 41,  13,  36,  0,   30,  0,   72,  242, 7,   24, 10,  3,   28,  161, 51,  95,  242, 3,   20,  162,
    161, 54,  14,  82,  0,   0,   253, 145, 0,   40,  159, 161, 57, 228, 200, 4,   130, 161, 59,  14,  48,  0,   0,
    162, 161, 62,  228, 161, 66,  14,  79,  0,   0,   253, 161, 68, 130, 131, 161, 69,  95,  95,  239};

u8 g_AreaScript14_11[AREA175_SCRIPT_14_11_BYTES] = {
    13,  0, 0,  0,  0, 24, 130, 13,  45, 1,  97,  1,   131, 29,  162, 161, 2,  200, 7, 2,  147, 0,  28,  159, 161, 4,
    201, 1, 14, 88, 0, 0,  42,  178, 4,  41, 162, 161, 17,  201, 0,   228, 13, 45,  1, 94, 0,   56, 161, 18,  239, 0};

u8 g_AreaScript14_12[AREA175_SCRIPT_14_12_BYTES] = {
    13, 0,   0,   0,  0,  24,  130, 161, 3,   13,  46, 0,  97, 1, 131, 27,  161, 6,   14,  37,
    0,  0,   146, 0,  28, 159, 161, 7,   228, 161, 11, 14, 45, 0, 0,   162, 161, 14,  145, 0,
    28, 159, 228, 16, 80, 74,  18,  161, 17,  13,  46, 1,  96, 0, 72,  161, 18,  239, 0,   0};

u8 g_AreaScript14_13[AREA175_SCRIPT_14_13_BYTES] = {13,  0,  0,   0,   0,   24,  130, 161, 3,   13,  45,  0,   97, 1,
                                                    131, 27, 161, 7,   236, 227, 47,  28,  217, 236, 162, 161, 10, 14,
                                                    45,  0,  0,   162, 161, 14,  145, 0,   28,  159, 14,  0,   0,  0,
                                                    161, 17, 228, 13,  44,  1,   96,  0,   40,  161, 18,  160, 0,  239};

u8 g_AreaScript14_14[AREA175_SCRIPT_14_14_BYTES] = {13, 45, 1, 94, 0, 56, 161, 18, 239, 0, 0, 0};

u8 g_AreaScript14_15[AREA175_SCRIPT_14_15_BYTES] = {13, 46, 1, 96, 0, 72, 161, 18, 239, 0, 0, 0};

u8 g_AreaScript14_16[AREA175_SCRIPT_14_16_BYTES] = {228, 13, 44, 1, 96, 0, 40, 161, 18, 160, 0, 239};

u8 g_AreaScript14_17[AREA175_SCRIPT_14_17_BYTES] = {161, 1,   140, 148, 159, 162, 161, 3, 140, 147, 159, 162, 161, 5,
                                                    140, 147, 159, 98,  82,  228, 82,  2, 252, 1,   162, 161, 0,   239};

u8 g_AreaScript14_18[AREA175_SCRIPT_14_18_BYTES] = {161, 1, 161, 0, 239, 0, 0, 0};

u8* g_AreaScripts14[AREA175_SCRIPTS_14_COUNT] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,
    g_AreaScript14_5,  g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9,
    g_AreaScript14_10, g_AreaScript14_11, g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14,
    g_AreaScript14_15, g_AreaScript14_16, g_AreaScript14_17, g_AreaScript14_18};

u8 g_AreaCameraScript0[AREA175_CAMERA_SCRIPT_0_BYTES] = {
    232, 2,  161, 3,   250, 5,   28, 1,  64, 95, 162, 232, 3, 161, 5, 250, 1,   28,  1, 64, 162, 161, 9,   250, 5, 28,
    1,   64, 162, 161, 11,  250, 1,  12, 1,  64, 162, 250, 1, 8,   1, 64,  162, 250, 1, 8,  1,   64,  162, 239, 0, 0};

u8* g_AreaCameraScripts[AREA175_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0};

u8 g_AreaSetupChain0[AREA175_SETUP_CHAIN_0_BYTES] = {240, 1,   175, 240, 12,  149, 208, 0,   0, 207, 208, 8,
                                                     128, 2,   253, 208, 0,   255, 255, 208, 8, 128, 64,  254,
                                                     253, 208, 0,   0,   207, 208, 8,   128, 2, 254, 255, 0};

u8 g_AreaSetupChain1[AREA175_SETUP_CHAIN_1_BYTES] = {208, 0, 255, 255, 208, 8, 128, 3, 255, 0, 0, 0};

u8 g_AreaSetupChain2[AREA175_SETUP_CHAIN_2_BYTES] = {208, 0, 255, 255, 208, 8, 128, 4, 255, 0, 0, 0};

u8 g_AreaSetupChain3[AREA175_SETUP_CHAIN_3_BYTES] = {208, 0, 255, 255, 208, 8, 128, 5, 255, 0, 0, 0};

u8 g_AreaSetupChain4[AREA175_SETUP_CHAIN_4_BYTES] = {208, 0, 255, 255, 208, 8, 128, 6, 255, 0, 0, 0};

u8 g_AreaSetupChain5[AREA175_SETUP_CHAIN_5_BYTES] = {208, 0, 0, 109, 208, 8, 128, 7, 255, 0, 0, 0};

u8 g_AreaSetupChain6[AREA175_SETUP_CHAIN_6_BYTES] = {208, 0, 0, 109, 208, 8, 128, 8, 255, 0, 0, 0};

u8 g_AreaSetupChain7[AREA175_SETUP_CHAIN_7_BYTES] = {208, 0, 0, 237, 208, 8, 128, 9, 255, 0, 0, 0};

u8 g_AreaSetupChain8[AREA175_SETUP_CHAIN_8_BYTES] = {208, 0, 0, 199, 208, 8, 128, 10, 255, 0, 0, 0};

u8 g_AreaSetupChain9[AREA175_SETUP_CHAIN_9_BYTES] = {208, 0, 0, 89, 208, 8, 128, 11, 255, 0, 0, 0};

u8 g_AreaSetupChain10[AREA175_SETUP_CHAIN_10_BYTES] = {208, 0, 255, 255, 208, 8, 128, 12, 255, 0, 0, 0};

u8 g_AreaSetupChain11[AREA175_SETUP_CHAIN_11_BYTES] = {208, 0, 2, 160, 208, 8, 128, 62, 255, 0, 0, 0};

u8* g_AreaSetupLists[AREA175_SETUP_LISTS_COUNT] = {
    g_AreaSetupChain0, g_AreaSetupChain1, g_AreaSetupChain2, g_AreaSetupChain3, g_AreaSetupChain4,  g_AreaSetupChain5,
    g_AreaSetupChain6, g_AreaSetupChain7, g_AreaSetupChain8, g_AreaSetupChain9, g_AreaSetupChain10, g_AreaSetupChain11};

PORT(const)
Callback g_AreaSteps[AREA175_STEPS_COUNT] = {Fairy_AnswerWaitForNightfall,
                                             Fairy_AnswerReplayScene,
                                             FairyMusician_AnswerPlaySongs,
                                             FairyCopyShop_AnswerGiveItem,
                                             FairyCopyShop_AnswerConfirmItem,
                                             FairyCopyShop_AnswerChooseOther,
                                             FairyCasino_AnswerPlayGames,
                                             FairyCasino_AnswerHighLowRulesKnown,
                                             FairyCasino_AnswerHighLowRulesUnderstood,
                                             FairyCasino_AnswerHighLowKeepPlaying,
                                             FairyCasino_AnswerGameChoice,
                                             FairyCasino_AnswerNumbersRulesNeeded,
                                             FairyCasino_AnswerNumbersRulesUnderstood,
                                             FairyCasino_AnswerNumbersGiveUp,
                                             FairyCasino_AnswerNumbersPlayAgain,
                                             FairyCasino_AnswerPickNumbersInvite,
                                             FairyCasino_AnswerPickNumbersRulesRemembered,
                                             FairyCasino_AnswerPickNumbersRulesUnderstood,
                                             FairyCasino_AnswerPickNumbersTryAgain,
                                             FairyFortuneTeller_AnswerPreviousLifeName,
                                             FairyCasino_AnswerHighLowPlayAgain,
                                             FairyNickname_AnswerHelpNicknames,
                                             FairyNickname_AnswerWhoGivesNicknames,
                                             FairyNickname_AnswerThinkNewNickname,
                                             FairyNickname_AnswerLikeNickname,
                                             FairyNickname_AnswerKeepMakingNicknames,
                                             Fairy_AnswerKnowsWhatToDo,
                                             UI_MessageAnswerSet,
                                             FairySinger_AnswerHearSong,
                                             Area_QueueSelectEffect,
                                             Area_PinActorToScrollX,
                                             Area_FairyVillageDolphinShakeDuringMessage,
                                             Area_FairyVillageDolphinSpawnSpins,
                                             Area_RunSubStep,
                                             Area_FairyVillageDolphinSpawnDisc,
                                             Area_FairyVillageDolphinShowMessage,
                                             Area_FairyVillageDolphinStartRouteScript};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       &g_AreaSteps[29],
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[5],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       NULL,
                       2,
                       0,
                       16,
                       0,
                       g_AreaSteps,
                       NULL,
                       &g_AreaSteps[29],
                       Area_FairyVillageDisarmReturn};

/* D_801F5360 */
s8 g_AreaFairyDolphinFloatOffsets[AREA175_FAIRY_DOLPHIN_FLOAT_OFFSETS_BYTES] = {-1, 0, 1, 0, -1, 0, 1, 0,
                                                                                -1, 0, 1, 0, -1, 0, 1, 0};

/* D_801F5370 */
PORT(const)
Callback g_AreaFairyDolphinShakeStepHandlers[AREA175_FAIRY_DOLPHIN_SHAKE_STEP_HANDLERS_COUNT] = {
    Area_FairyVillageDolphinStartShake, Area_FairyVillageDolphinShakeStep};

/* D_801F5378 */
s8 g_AreaFairyDolphinShakeOffsets[AREA175_FAIRY_DOLPHIN_SHAKE_OFFSETS_BYTES] = {-1, 0, 1, 0, -1, 0, 1, 0,
                                                                                -1, 0, 1, 0, -1, 0, 1, 0};

/* D_801F5388 */
s16 g_AreaFairyDolphinMessages[AREA175_FAIRY_DOLPHIN_MESSAGES_COUNT] = {674, 675, 676, 671};
