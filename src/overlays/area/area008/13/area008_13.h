#ifndef OVERLAY_WORLD00_AREA008_13_H
#define OVERLAY_WORLD00_AREA008_13_H
#include "overlays/area/worlds/world00.h"
#include "platform/platform.h"

/* The woodchopping trial's score in g_ScriptVars[3]; the top bit ends the trial. */
#define AREA_TRIAL_SCORE_MASK       0x7F

#define WORLD00_AREA008_SCRATCH_PTR SELF(volatile Actor)

/* The world overlay's reading of the shared field work row. */

FAKE_ALIAS_DECL(u16 D_80146876[]);
/* D_801F2C14 */
extern char        g_AreaScoreFormat[3];
/* D_801F4674 */
extern u8          g_AreaCueDelays[12];
/* D_801F4680 */
extern u8          g_AreaCooldownDelays[8];
/* D_801F46B0 */
extern Callback    g_AreaTargetModeHandlers[15];
/* D_801F46EC */
extern Callback    g_AreaMode2ModeHandlers[3];
extern u8          D_801F46F8[3320];
/* D_801F53F0 */
extern u16         g_AreaAnswerScriptMessages[2];
/* D_801F53F4 */
extern volatile u8 g_AreaTrialDelay;
extern u8          D_801F53F5;
extern u8          D_801F53F6;
extern u8          D_801F53F7;
extern char        WORLD00_AREA008_D_801F2C04[];
extern char        WORLD00_AREA008_D_801F2C10[];
extern Callback    g_AreaModeHandlers[10];

/* func_801F3654 */
void Area_DoNothing(void);
void Menu_DrawHeaderBar(s32 x, s32 y, s32 width, s32 height, u8 window_style);

/* Select the work mode from the area flag bytes: mode 9 when bit 7 is set,
 * else mode 5 when the second byte is 3. */
static inline void Area_FieldSelectDrawMode(void) {
    if ((g_ScriptVars[3] & 0x80u) != 0u) {
        SELF(Actor)->header.mode = 9;
        return;
    }
    if (g_ScriptVars[2] == 3) {
        SELF(Actor)->header.mode = 5;
    }
}

/* Clear the mode guard, mark the slot live, point the work pointer at the
 * indexed row and hand control to the area script. */
static inline void Area_FieldActivateActor(void) {
    Actor* s;
    Actor* e;
    s32    index;

    if ((g_ScriptVars[3] & 0x80u) != 0u) {
        SELF(Actor)->header.mode = 0x0E;
        return;
    }
    s = &g_Actors[SELF(Actor)->param.value];
    s->header.flags |= ACTOR_FLAG_HIDDEN;
    s               = SELF(Actor);
    index           = s->param.value;
    g_ScriptVars[2] = 3;
    e               = &g_Actors[index];
    SELF_SET(e);
    Script_Select(1);
    s->header.mode = 1;
    SELF_SET(s);
}

#endif
