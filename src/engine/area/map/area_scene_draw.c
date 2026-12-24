/* The area scene draw: the actor and grid actor swap and draw. */
#include "engine/slus/slus.h"
#include "hooks/runtime.h"
#include "hooks/online.h"

/* Switches the stack to the top of the scratchpad, runs the three front-end frame steps, clears the gameui bytes g_AreaDrawActorCount and g_AreaGridActorCount, then restores the interrupted stack pointer. */
/* func_8014BA54 */
MATCH void Area_SceneDraw(void) {
    u32 stack;

    stack = GetSp();
    SetSp(SCRATCH_PAD + SCRATCH_PAD_SIZE);
    Area_BundleRunRecords();
    Area_DrawActors();
    Area_DrawGridActors();
    g_AreaDrawActorCount = 0;
    g_AreaGridActorCount = 0;
    SetSp(stack);
}

/* Swaps two entries of the g_AreaGridActors queue. */
/* func_8014BAB8 */
MATCH void Area_SwapGridActors(s32 first, s32 second) {
    sptr* a;
    sptr* b;
    sptr* base;
    s32   index1;
    s32   index0;
    sptr  held;

    index1 = second & BYTE_MASK;
    base   = g_AreaGridActors;
    b      = &base[index1];
    index0 = first & BYTE_MASK;
    a      = &base[index0];
    held   = *b;
    *b     = *a;
    *a     = held;
}

/* Swaps the two indexed words of the g_AreaDrawActors table. */
/* func_8014BAEC */
MATCH void Area_SwapActors(s32 first, s32 second) {
    Actor** table;
    Actor** a;
    Actor** b;
    s32     ib;
    Actor*  held;

    ib    = second & BYTE_MASK;
    table = g_AreaDrawActors;
    b     = &table[ib];
    a     = &table[first & BYTE_MASK];
    held  = *b;
    *b    = *a;
    *a    = held;
}

/* Sorts the active work-record table by its 0x3E key with a descending bubble pass. */
/* func_8014BB20 */
MATCH void Area_DrawActors(void) {
    s32 count;
    s32 i;
    u8  j;
    s32 start;
    s32 index;

    if (g_AreaDrawFlags & AREA_DRAW_SORTED_RECORDS) {
        count = g_AreaDrawActorCount;
        i     = 0;
        if ((count - 1) > 0) {
            do {
                j     = count - 1;
                index = j & BYTE_MASK;
                if (index >= (i & BYTE_MASK) + 1) {
                    start = (i & BYTE_MASK) + 1;
                    do {
                        if (COORD_INT(g_AreaDrawActors[index]->pos.z) < COORD_INT(g_AreaDrawActors[index - 1]->pos.z)) {
                            Area_SwapActors(index, (j - 1) & BYTE_MASK);
                        }
                        j--;
                        index = j & BYTE_MASK;
                    } while (index >= start);
                }
                i++;
                count = g_AreaDrawActorCount;
            } while ((i & BYTE_MASK) < (count - 1));
        }
        if (g_AreaDrawActorCount != 0) {
            i = 0;
            do {
                SELF_SET(g_AreaDrawActors[i & BYTE_MASK]);
                i++;
                HOOK_BEGIN_FIELD_SPRITE(SELF(Actor));
                Area_DrawObjectSprite();
                HOOK_END_FIELD_DRAW();
            } while ((u8)i < g_AreaDrawActorCount);
        }
    }
}

/* The queue entry at index: g_AreaGridActors holds the actor pointers. */
#define OBJ(i)            ((Actor*)g_AreaGridActors[i])
#define ACTOR_SORT_KEY(a) (*(u16*)&(a)->sort_key)
#define OBJ_KEY(i)        ACTOR_SORT_KEY(OBJ(i))

/* Draws every queued grid actor per scene layer. */
/* FAKE: retail reserves four stack words no local explains; the pad restores its 0x58 frame. */
/* func_8014BC70 */
MATCH void Area_DrawGridActors(void) {
    s32    layer;
    u8     scene;
    u8     actor;
    u8     packet_index;
    s32    scan;
    s32    count;
    s32    sum_a;
    s32    sum_b;
    P_TAG* merged;
    s32    before;
    s32    limit;
    s32    panel;
    s16    key;
    Actor* a2;
    Actor* a3;
    Actor* obj;
    u32    word;
    s32    first;
    u32    packet;
    u32    cell;
    s8     rows;
    s8     row;
    s8     other;
    s32    lowest;
    s32    tpage;
    u32*   packet_slot;
    u32    actor_key;
    FAKE_STACK_PADS(u8, 16);

    count = g_AreaGridActorCount;
    scene = 0;
    if ((count - 1) > 0) {
        do {
            actor = count - 1;
            scan  = actor;
            first = scene + 1;
            if (scan >= first) {
                lowest = first;
                do {
                    a2 = OBJ(scan);
                    a3 = OBJ(scan - 1);
                    if ((ACTOR_SORT_KEY(a2) < ACTOR_SORT_KEY(a3)) ||
                        ((ACTOR_SORT_KEY(a2) == ACTOR_SORT_KEY(a3)) &&
                         ((sum_a = a2->pos.x.fixed + a2->pos.y.fixed, sum_b = a3->pos.x.fixed + a3->pos.y.fixed,
                           (sum_a < sum_b)) ||
                          ((sum_a == sum_b) && (a2->pos.z.fixed < a3->pos.z.fixed))))) {
                        Area_SwapGridActors(scan, (u8)(actor - 1));
                    }
                    actor -= 1;
                    scan = actor;
                } while (scan >= lowest);
            }
            scene += 1;
            count = g_AreaGridActorCount;
        } while (scene < (count - 1));
    }
    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_FIELD_SCENE, tpage);
    scene        = 0;
    actor        = 0;
    packet_index = 0;
    do {
        if (g_AreaDrawFlags & AREA_DRAW_CELL_LAYERS) {
            Area_CellDrawLayer(scene);
        }
        if (g_AreaDrawFlags & AREA_DRAW_APPEND_AREA_PRIMITIVES) {
            merged = g_AreaCellPacketLists[scene][g_GfxBufferIndex + 4].head;
            if (merged != NULL) {
                OT_TYPE** slot = &g_GfxOTHeads[g_AreaDrawMode];
                OT_TYPE*  head = *slot;
                setaddr(head, merged);
                *slot = (OT_TYPE*)g_AreaCellPacketLists[scene][g_GfxBufferIndex + 4].tail;
            }
        }
        layer = scene;
#ifdef AVOID_UB
        /* Retail reads OBJ_KEY(actor) and g_AreaCellPackets[packet_index] before checking their counts. */
        while (((actor < g_AreaGridActorCount) && ((OBJ_KEY(actor) >> 8) == layer)) ||
               ((packet_index < g_AreaCellPacketCount) && ((g_AreaCellPackets[packet_index] >> 0x18) == layer)))
#else
        while ((((OBJ_KEY(actor) >> 8) == layer) && (actor < g_AreaGridActorCount)) ||
               (((g_AreaCellPackets[packet_index] >> 0x18) == layer) && (packet_index < g_AreaCellPacketCount)))
#endif
        {
#ifdef AVOID_UB
            /* Retail reads g_AreaCellPackets[packet_index] and OBJ_KEY(actor) unconditionally even at their counts. */
            if ((packet_index < g_AreaCellPacketCount) &&
                ((actor == g_AreaGridActorCount) || (((g_AreaCellPackets[packet_index] >> 0x18) == layer) &&
                                                     (OBJ_KEY(actor) >= (g_AreaCellPackets[packet_index] >> 0x10)))))
#else
            word = g_AreaCellPackets[packet_index];
            if ((((word >> 0x18) == layer) && (packet_index < g_AreaCellPacketCount) &&
                 (OBJ_KEY(actor) >= (word >> 0x10))) ||
                (actor == g_AreaGridActorCount))
#endif
            {
                if (g_AreaDrawFlags & AREA_DRAW_CELL_LAYERS) {
                    cell = packet_index;
                    CatPrim(g_GfxOTHeads[g_AreaDrawMode],
                            &g_AreaCellPrims[g_AreaCellPackets[cell] & 0xFFF][g_GfxBufferIndex]);
                    g_GfxOTHeads[g_AreaDrawMode] =
                        (OT_TYPE*)&g_AreaCellPrims[g_AreaCellPackets[cell] & 0xFFF][g_GfxBufferIndex];
                }
                packet_index += 1;
            }
#ifdef AVOID_UB
            /* Retail reads OBJ_KEY(actor) and g_AreaCellPackets[packet] before checking their counts. */
            packet    = packet_index;
            rows      = 0;
            actor_key = (actor < g_AreaGridActorCount) ? OBJ_KEY(actor) : 0;
            while ((actor < g_AreaGridActorCount) &&
                   ((packet == g_AreaCellPacketCount) || (OBJ_KEY(actor) < (u16)(g_AreaCellPackets[packet] >> 16))))
#else
            actor_key   = OBJ_KEY(actor);
            packet      = packet_index;
            packet_slot = &g_AreaCellPackets[packet];
            rows        = 0;
            before      = actor_key < HIHU(*packet_slot);
            while (before || (packet == g_AreaCellPacketCount))
#endif
            {
                obj = OBJ(actor);
                key = ACTOR_SORT_KEY(obj);
                if ((u8)(key >> 8) != layer) {
                    break;
                }
                if (!(actor < g_AreaGridActorCount)) {
                    break;
                }
                if (g_AreaDrawMode != GFX_LAYER_FIELD_SCENE) {
                    if (g_AreaDrawMode != GFX_LAYER_BATTLE_SCENE) {
                        break;
                    }
                    if ((s16)actor_key != key) {
                        break;
                    }
                }
                SELF_SET(obj);
                if (obj->active_flags & ACTOR_ACTIVE_READY) {
                    HOOK_BEGIN_FIELD_MODEL(obj);
                    rows += SYS_ProjectPanelQuads(&g_PanelSortItems[rows]);
                    HOOK_END_FIELD_DRAW();
                } else {
                    panel = rows;
                    rows++;
                    g_PanelSortItems[panel].primitive = (u8*)obj;
                    PanelSort_SetDepth(panel, obj->screen_depth | WORD_SIGN_BIT);
                }
                actor += 1;
#ifdef AVOID_UB
                /* Retail reads OBJ_KEY(actor) and g_AreaCellPackets[packet] unconditionally after stepping actor. */
#else
                FAKE_USE(actor); /* FAKE: raises actor over the row-sort bound so actor keeps s4; 17 rows without it. */
                before = HIHU(*packet_slot) > OBJ_KEY(actor);
#endif
            }
            for (row = 0; row < (rows - 1); row++) {
                for (other = rows - 1; other >= (row + 1); other--) {
                    if ((s16)g_PanelSortItems[other].z > (s16)g_PanelSortItems[other - 1].z) {
                        MATH_SwapVectors(&g_PanelSortItems[other], &g_PanelSortItems[other - 1]);
                    }
                }
            }
            row = 0;
            if (rows > 0) {
                limit = rows;
                do {
                    if (PanelSort_GetDepth(row) < 0) {
                        if (g_AreaDrawFlags & AREA_DRAW_NEGATIVE_DEPTH) {
                            SELF_SET(g_PanelSortItems[row].primitive);
                            HOOK_BEGIN_FIELD_SPRITE(SELF(Actor));
                            HOOK_ONLINE_DRAW_FIELD_SPRITE();
                            HOOK_END_FIELD_DRAW();
                        }
                    } else if (g_AreaDrawFlags & AREA_DRAW_APPEND_ACTOR_PRIMITIVES) {
                        SELF_SET(g_PanelSortItems[row].work);
                        CatPrim(g_GfxOTHeads[SELF(Actor)->draw_layer], g_PanelSortItems[row].primitive);
                        g_GfxOTHeads[SELF(Actor)->draw_layer] = (OT_TYPE*)g_PanelSortItems[row].primitive;
                    }
                    row++;
                } while (row < limit);
            }
        }
        if (g_AreaDrawFlags & AREA_DRAW_CELL_LAYERS) {
            Area_SceneAddPrim(scene);
        }
        scene += 1;
    } while (scene < 0x37U);
}
