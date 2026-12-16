ASSERT_OFFSET(Cell2, x, 0);
ASSERT_OFFSET(Cell2, y, 1);
ASSERT_SIZE(Cell2, 2);

/* D_80145FB8 declared in game/state.h. */
extern Cell2 g_AreaSpawnPositions[AREA_SPAWN_SLOT_COUNT];
extern u8    g_AreaSpawnWeights[AREA_SPAWN_SLOT_COUNT];

/* func_801F2C04 (area020, area029, area063, area064, area072, area073, area110, area124), func_801F3504 (area125) */
MATCH static void Area_SpawnWeightedActor(void) {
    u8  roll;
    s32 count;
    u8  weight;
    s32 i;
    s32 pick;
    s32 y;

    roll  = RANDOM_MASK(0x3F);
    count = 0;
pick_weight:
    weight = g_AreaSpawnWeights[count];
    if (roll >= weight) {
        count += 1;
        roll -= weight;
        if (count < 8) {
            goto pick_weight;
        }
    }
    for (i = 0; i < 8; i++) {
        if (i != count) {
            g_Actors[i].header.flags = 0;
        }
    }
    if (count < 8) {
        pick                             = rand();
        g_Actors[count].pos.x.fixed      = TO_COORD(g_AreaSpawnPositions[pick & 7].x);
        y                                = g_AreaSpawnPositions[pick & 7].y << 16;
        g_Actors[count].pos.y.fixed      = y;
        COORD_INT(g_Actors[count].pos.z) = Area_HeightSample(g_Actors[count].pos.x.fixed, y);
    }
    g_EncounterSteps = g_EncounterStepThreshold - 5;
}
