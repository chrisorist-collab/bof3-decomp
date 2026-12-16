/* Project the focus point and keep the result as the work height. */
/* func_801F2D5C (area036), func_801F2DD4 (area146), func_801F2EE4 (area116), func_801F3014 (area059), func_801F3CDC
   (area100), func_801F3E58 (area112), func_801F3F48 (area143) */
MATCH void Area_ActorSnapToGround(void) {
    Actor* work;
    Actor* depth_target;
    s32    result;

    work         = SELF(Actor);
    result       = Area_HeightSample(work->pos.x.fixed, work->pos.y.fixed);
    depth_target = SELF(Actor);
    COORD_SET_INT(depth_target->pos.z, result);
    depth_target->header.mode++;
}
