/* Draw a light pillar at the current task's position. */
/* Area_DrawActorLightPillar (area100 0x801F3D28, area112 0x801F3EA4, area116 0x801F2F30, area143 0x801F3F94,
 * area146 0x801F2E20) */
/* func_801F2E20 (area146), func_801F2F30 (area116), func_801F3D28 (area100), func_801F3EA4 (area112), func_801F3F94 (area143) */
MATCH void Area_DrawActorLightPillar(void) {
    s32    pos[VEC3_AXIS_COUNT];
    Actor* work = SELF(Actor);

    pos[0] = work->pos.x.fixed;
    pos[1] = work->pos.y.fixed;
    pos[2] = work->pos.z.fixed;
    Area_DrawLightPillar(pos);
}
