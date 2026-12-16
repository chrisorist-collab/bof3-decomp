/* func_801F347C (area152), func_801F34EC (area033), func_801F3528 (area151), func_801F35B8 (area016), func_801F35B8
   (area045), func_801F35BC (area115), func_801F35D0 (area121), func_801F35EC (area087), func_801F35F0 (area065),
   func_801F367C (area104), func_801F411C (area088) */
MATCH void Area_Update(void) {
    Actor* work;

    if (g_WorldBannerState == 2) {
        SELF(Actor)->header.step = 3;
    }

    work = SELF(Actor);
    Area_DrawHUD(0x10, work->screen_x);
}

/* Slides the banner x coordinate sixteen pixels left per frame and clears
 * the handler index off the left edge; with screen mode 2 it holds state 1,
 * and draws HUD record 0x10 at the banner x coordinate.
 */
/* func_801F360C (area115), func_801F3620 (area121), func_801F416C * (area088), func_801F363C (area087),
   func_801F3578 (area151), func_801F36CC (area104) */
/* func_801F34CC (area152), func_801F353C (area033), func_801F3578 (area151), func_801F3608 (area016, area045), func_801F360C (area115), func_801F3620 (area121), func_801F363C (area087), func_801F3640 (area065), func_801F36CC (area104), func_801F416C (area088) */
MATCH void Area_SlideHUDBannerLeft(void) {
    Actor* work;
    s16    origin_x;
    u8     mode;

    work           = SELF(Actor);
    origin_x       = work->screen_x - 0x10;
    work->screen_x = origin_x;
    if (origin_x < -47) {
        work->header.step = 0;
    }

    if (g_WorldBannerState != 2) {
        mode              = 1;
        work              = SELF(Actor);
        work->header.step = mode;
    }

    Area_DrawHUD(0x10, SELF(Actor)->screen_x);
}
