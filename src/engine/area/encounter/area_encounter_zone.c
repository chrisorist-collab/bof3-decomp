/* The encounter zone lookup and the actor drawing beside it. */
#include "engine/game/00/game_00.h"

/* func_801A0490 */
MATCH u8* Area_EncounterFindZoneOf(s32 map_x, s32 map_y, s32 table_index) {
    s32 x;
    s32 y;
    u8* entry;
    u8* cursor;

    entry  = (u8*)g_EncounterZones[table_index & HALF_MASK];
    x      = map_x & BYTE_MASK;
    y      = map_y & BYTE_MASK;
    cursor = entry + 3;
scan_loop:
    if (x < *entry) {
        goto advance;
    }
    if (y < cursor[-2]) {
        goto advance;
    }
    if (cursor[-1] < x) {
        goto advance;
    }
    if (*cursor < y) {
    advance:
        cursor += MAP_ZONE_SIZE;
        entry += MAP_ZONE_SIZE;
        goto scan_loop;
    }
    return entry;
}

/* func_801A0514 */
MATCH void Area_QueueActors(void) {
    s32    index;
    s32    slot_u8;
    Actor* entity;
    u32    next_u8;

    index = 0;

    do {
        slot_u8 = index & BYTE_MASK;

        entity = &g_Actors[slot_u8];

        SELF_SET(entity);

        if (ACTOR_IN_USE(*entity)) {
            if (entity->vars[3] != 9) {
                if (entity->active_flags & 0x10) {
                    entity->draw_layer = 4;
                } else {
                    entity->draw_layer = g_AreaDrawMode;
                }

                goto next_step; /* the slot's state byte is already set */
            }

            if (g_AreaDrawMode != GFX_LAYER_BATTLE_SCENE) {
            next_step:
                {
                    Actor* actor;
                    s32    type;
                    actor = SELF(Actor);
                    type  = actor->vars[3];
                    if (type == 10) {
                        index += 1;
                        Actor_ProjectForDraw();
                        next_u8 = index & BYTE_MASK;
                    } else {
                        Area_AddGridActor();
                        goto after_check;
                    }
                }
            } else {
                goto after_check;
            }
        } else {
        after_check:
            index += 1;
            next_u8 = index & BYTE_MASK;
        }
    } while (next_u8 < ENTITY_MAX);
}

/* func_801A061C */
MATCH void Area_QueueBattleActors(void) {
    u32    index;
    Actor* entity;
    u32    type;

    index = 0;

    do {
        entity = &g_Actors[index & BYTE_MASK];
        SELF_SET(entity);
        type = entity->vars[3];

        if (type >= 8 || type == 7) {
            if (ACTOR_IN_USE(*entity)) {
                if (type == 10) {
                    index += 1;
                    Actor_ProjectForDraw();
                    continue;
                }
                if (type != 9) {
                    Area_SetDrawMode();
                }
            }
        }
        index += 1;
    } while ((index & BYTE_MASK) < ENTITY_MAX);
}
