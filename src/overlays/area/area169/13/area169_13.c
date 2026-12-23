#include "area169_13.h"
#include "overlays/area/shared/Area_FindTriggerBox.h"

/* area169: the overlay's own code, ahead of the first recurring or proven edge. */

/* func_801F2C04 */
MATCH static void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(g_AreaHealDoorStepHandlers, SELF(Actor)->header.step);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StartEntryCell.inc.c"

/* func_801F2C48 */
MATCH void Area_HealDoorStart(void) {
    Actor* work;
    Actor* cell;
    Actor* actor;
    s32    entry;
    s32    pair;
    s16    screen_y;
    work                   = SELF(Actor);
    entry                  = COORD_INT(work->pos.x);
    pair                   = entry * 2;
    work->direction        = COORD_INT(work->pos.y) == 0;
    cell                   = SELF(Actor);
    COORD_INT(cell->pos.x) = AREA_PAYLOAD_FIELD(g_AreaHealDoorSpawns, u8, 4, pair);
    COORD_INT(cell->pos.y) = AREA_PAYLOAD_FIELD(g_AreaHealDoorSpawns, u8, 5, pair);
    COORD_INT(cell->pos.z) = AREA_PAYLOAD_FIELD(g_AreaHealDoorSpawns, u16, 0, pair);
    cell->screen_y         = 0;
    cell->header.step += 1;
    AREA_ENTRY_CELL_AWAY_STEP(192, 1)
    Area_Update();
}

/* func_801F2DCC */
#include "overlays/area/shared/Area_ActorAdvanceWhenPartyNear.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_ActorAdvanceWhenPartyAway.inc.c"

/* The screen slide and area update shared by the area overlays. */

#include "overlays/area/shared/Area_SlideScreenDown16.inc.c"

/* Draws the area169 floor quad twice, once per sprite row: the corners start level
 * with the work record's ground, then each pass spreads them by the row's scale and
 * queues its cell primitive. */
/* func_801F30E8 */
MATCH void Area_Update(void) {
    POLY_FT4*    prim;
    s32          depth;
    s32          flag;
    s32          i;
    s16          product;
    s16          offset;
    s16          corner;
    s8           bias;
    volatile u8* scale;

    if (SELF(Actor)->direction != 0) {
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy =
            ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x80) << 7) | 0x40;
    } else {
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx =
            ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x80) << 7) | 0x40;
    }

    g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz = (u16)COORD_INT(SELF(Actor)->pos.z) - 0x180;
    g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz = (u16)COORD_INT(SELF(Actor)->pos.z);

    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_FIELD_SCENE, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256));
    scale = g_AreaHealDoorQuadScales;
    for (i = 0; i < 2; i++) {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        if (SELF(Actor)->direction != 0) {
            bias    = (s8)scale[i];
            product = SELF(Actor)->screen_y * bias;
            offset  = product + 0x40;
            corner  = ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x7F) << 7);
            corner += offset;
            g_ScratchPadVectors[0].vx = g_ScratchPadVectors[2].vx = corner;
            bias                                                  = (s8)scale[i];
            product                                               = SELF(Actor)->screen_y * bias;
            offset                                                = product - 0x40;
            corner                                                = ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x80) << 7);
            corner += offset;
            g_ScratchPadVectors[1].vx = g_ScratchPadVectors[3].vx = corner;
        } else {
            bias    = (s8)scale[i];
            product = SELF(Actor)->screen_y * bias;
            offset  = product + 0x40;
            corner  = ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x7F) << 7);
            corner += offset;
            g_ScratchPadVectors[0].vy = g_ScratchPadVectors[2].vy = corner;
            bias                                                  = (s8)scale[i];
            product                                               = SELF(Actor)->screen_y * bias;
            offset                                                = product - 0x40;
            corner                                                = ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x80) << 7);
            corner += offset;
            g_ScratchPadVectors[1].vy = g_ScratchPadVectors[3].vy = corner;
        }
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        Area_ApplyTileToQuad((SELF(Actor)->direction << 21) | (0x1251 << 16) | (0x10C - i), prim, 1);
        GFX_AddPrim(GFX_LAYER_FIELD_SCENE, sizeof(POLY_FT4));
    }
}

/* area169: code that recurs in other area overlays. */

#include "overlays/area/shared/Area_PlantPulseDraw.inc.c"

/* func_801F3524 */
MATCH void Area_ClearCellEventFlag(void) {
    if (g_GameArea.cell_type != 1) {
        SYS_ClearFlag(g_SaveData.scene_event_flags, 116);
    }
}

/* func_801F355C */
MATCH static u8 Area_FindTriggerBox(u8 member) {
    AREA_FIND_TRIGGER_BOX_FOR(member, g_AreaHealRoomTriggerBoxes, 2);
}

#include "overlays/area/shared/Area_TriggerWalkSync.inc.c"

/* func_801F3628 */
MATCH void Area_SyncTriggerWalk(void) {
    AREA_TRIGGER_WALK_SYNC_DIRECT(Area_FindTriggerBox, g_AreaHealRoomTriggerBoxes);
}

/* func_801F390C */
MATCH void Area_RunHealRoomEvent(void) {
    s8* state;

    state = &g_SaveData.scene_event.step;
    switch (*state) {
        case 0:
            UI_ModeSet(UI_MODE_WHITE_OUT);
            *state = 1;
            return;
        case 1:
            if (WINDOW_EFFECT_IDLE()) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x02));
                Char_RebuildPartyStats();
                UI_ModeSet(UI_MODE_WHITE_IN);
                *state = 2;
            }
            return;
        case 2:
            if (WINDOW_EFFECT_IDLE()) {
                MESSAGE_START_WAIT(MSG_AREA169_PARTY_HEALED);
                *state = 3;
            }
            return;
        case 3:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                SYS_SetFlag(state + 0x63C, 116);
                g_SaveData.scene_event.mode = 0;
                *state                      = 0;
            }
            break;
    }
}

/* func_801F3A28 */
MATCH static s32 Area_TestCellEventTrigger(void) {
    if (g_GameArea.cell_type == 1) {
        if (!SYS_TestFlag(g_SaveData.scene_event_flags, 116)) {
            Scene_StartEvent(0x2F, 0);
            return 1;
        }
    }
    return 0;
}
