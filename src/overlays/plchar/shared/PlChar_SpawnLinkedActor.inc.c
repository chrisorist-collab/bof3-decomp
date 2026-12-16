/* Spawns and links a field actor; verify changes in plp016, plp026, plp034, plp056, plp267, plp349, plp467, plp567 and plp678. */
/* func_801CEE24 (plp349), func_801CEE34 (plp678), func_801CF050 (plp467), func_801CF430 (plp567), func_801CF62C (plp267), func_801CFB4C (plp034), func_801CFF30 (plp016), func_801D0158 (plp056), func_801D0354 (plp026) */
MATCH static void PlChar_SpawnLinkedActor(u8 type, s32 x, s32 y, s32 cell_code) {
    u8 slot;

    slot = Actor_FindFreeSpawned();
    if (slot != GAME_NONE) {
        g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[slot].type         = 0x34;
        g_SpawnedActors[slot].header.mode  = type;
        COORD_SET_INT(g_SpawnedActors[slot].pos.x, x);
        COORD_SET_INT(g_SpawnedActors[slot].pos.y, y);
        COORD_INT(g_SpawnedActors[slot].pos.z) =
            Area_HeightSample(g_SpawnedActors[slot].pos.x.fixed, g_SpawnedActors[slot].pos.y.fixed) + 0x200;
        g_SpawnedActors[slot].link = 1;
    }
}
