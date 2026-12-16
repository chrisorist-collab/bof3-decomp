#include "area008_13.h"

static void Area_TimerDrawTime(void);
static void Area_TimerDrawCount(void);

/* func_801F2C18 */
MATCH static void Area_RunTrialMode(void) {
    SYS_DISPATCH_BYTE(g_AreaModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2C5C */
MATCH static void Area_TrialStart(void) {
    SELF(Actor)->timer       = 0;
    g_AreaTrialDelay         = 0;
    SELF(Actor)->header.mode = 1;
}

/* func_801F2C88 */
MATCH static void Area_TrialBegin(void) {
    volatile Actor* previous;

    if ((g_ScriptVars[3] & 0x80u) != 0u) {
        SELF(Actor)->header.mode = 9;
        return;
    }

    previous       = SELF(Actor);
    g_Game.current = &g_BattlePartyBattlers[1];
    SELF_SET(&g_BattlePartyBattlers[1]);
    g_Game.members[1].u.field.flags |= 0x40;
    Script_Select(0x10);
    g_ScriptVars[2] = 1;
    SELF_SET(previous);
    previous->header.mode = 2;
}

/* func_801F2D24 */
MATCH static void Area_TrialWaitReady(void) {
    volatile Actor* previous;

    if ((g_ScriptVars[3] & 0x80u) != 0u) {
        SELF(Actor)->header.mode = 9;
        return;
    }
    if (g_ScriptVars[1] == 1) {
        g_ScriptVars[2]          = 5;
        g_ScriptVars[1]          = 2;
        SELF(Actor)->header.mode = 6;
        return;
    }
    previous       = SELF(Actor);
    g_Game.current = &g_BattlePartyBattlers[1];
    SELF_SET(&g_BattlePartyBattlers[1]);
    if (g_Game.members[1].script_pc == 4 && g_Game.members[1].anim_delay == 1) {
        g_AreaTrialDelay = g_AreaCueDelays[RANDOM_MASK(7)];
        SELF_SET(previous);
        previous->header.mode = 3;
    }
}

/* func_801F2E1C */
MATCH static void Area_TrialCountdown(void) {
    volatile Actor* previous;
    u8              temp;

    if ((g_ScriptVars[3] & 0x80u) != 0u) {
        SELF(Actor)->header.mode = 9;
        return;
    }
    if (g_ScriptVars[1] == 1) {
        g_ScriptVars[2]          = 5;
        g_ScriptVars[1]          = 2;
        SELF(Actor)->header.mode = 6;
        return;
    }
    temp             = (g_AreaTrialDelay - 1);
    g_AreaTrialDelay = temp;
    if ((temp & BYTE_MASK) < 2) {
        g_ScriptVars[2] = 2;
        previous        = SELF(Actor);
        g_Game.current  = &g_BattlePartyBattlers[1];
        SELF_SET(&g_BattlePartyBattlers[1]);
        Script_Select(1);
        g_AreaTrialDelay = g_AreaCooldownDelays[RANDOM_MASK(3)];
        SELF_SET(previous);
        previous->header.mode = 4;
    }
}

/* func_801F2F24 */
MATCH static void Area_DrawSelectMode(void) {
    Area_FieldSelectDrawMode();
}

/* func_801F2F78 */
MATCH static void Area_TrialCooldown(void) {
    u8   temp;
    u16* halfword;

    if ((g_ScriptVars[3] & 0x80u) != 0u) {
        SELF(Actor)->header.mode = 9;
        return;
    }
    halfword        = g_ScenarioTimer;
    g_ScriptVars[2] = 0;
    if (halfword[0] == GAME_NONE) {
        halfword[0]      = 0;
        g_AreaTrialDelay = 2;
    }
    temp             = (g_AreaTrialDelay - 1);
    g_AreaTrialDelay = temp;
    if (temp < 2) {
        g_ScriptVars[1]          = 0;
        SELF(Actor)->header.mode = 1;
    }
}

/* func_801F3010 */
MATCH static void Area_TrialHit(void) {
    volatile Actor* previous;

    SELF(Actor)->timer = 0;
    if ((g_ScriptVars[3] & 0x80u) != 0u) {
        SELF(Actor)->header.mode = 9;
        return;
    }
    previous       = SELF(Actor);
    g_Game.current = &g_BattlePartyBattlers[1];
    SELF_SET(&g_BattlePartyBattlers[1]);
    g_Game.members[1].u.field.flags |= 0x40;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 14));
    Script_Select(0x57);
    SELF_SET(previous);
    previous->header.mode = 7;
}

/* func_801F30B8 */
MATCH static void Area_TrialWaitSwing(void) {
    volatile Actor* previous;

    if ((g_ScriptVars[3] & 0x80u) != 0u) {
        SELF(Actor)->header.mode = 9;
        return;
    }
    previous       = SELF(Actor);
    g_Game.current = &g_BattlePartyBattlers[1];
    SELF_SET(&g_BattlePartyBattlers[1]);
    if (g_Game.members[1].script_pc == 8 && g_Game.members[1].anim_delay == 1) {
        Script_Select(1);
        g_AreaTrialDelay = g_AreaCooldownDelays[RANDOM_MASK(3)];
        SELF_SET(previous);
        previous->header.mode = 8;
    }
}

/* func_801F317C */
MATCH static void Area_RedrawSelectMode(void) {
    Area_FieldSelectDrawMode();
}

/* func_801F31D0 */
MATCH static void Area_TrialEnd(void) {
    volatile Actor* previous;
    u8*             table;

    previous       = SELF(Actor);
    g_Game.current = &g_BattlePartyBattlers[1];
    SELF_SET(&g_BattlePartyBattlers[1]);
    Script_Select(1);
    table        = (u8*)g_GameState;
    table[0x118] = (table[0x118] & 0xBF);
    SELF_SET(previous);
    Actor_Clear();
}

/* func_801F3244 */
MATCH static void Area_RunMode(void) {
    SYS_DISPATCH_BYTE(g_AreaTargetModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F3288 */
MATCH static void Area_TargetStart(void) {
    AREA_TARGET_START();
}

/* func_801F32AC */
MATCH static void Area_TargetArm(void) {
    Actor* e;
    u8     index;

    if ((g_ScriptVars[3] & 0x80u) != 0u) {
        SELF(Actor)->header.mode = 0x0E;
        return;
    }
    if (g_ScriptVars[2] == 1) {
        index = SELF(Actor)->param.value;
        e     = &g_Actors[index];
        e->header.flags &= ~ACTOR_FLAG_HIDDEN;
        SELF(Actor)->header.mode = 2;
    }
}

/* func_801F3344 */
MATCH static void Area_TargetCue(void) {
    Actor* s;
    Actor* e;
    u8     index;

    s     = SELF(Actor);
    index = s->param.value;
    e     = &g_Actors[index];
    SELF_SET(e);
    if ((g_ScriptVars[3] & 0x80u) != 0u) {
        s->header.mode = 0x0E;
    } else if (g_ScriptVars[2] == 2) {
        Script_Select(3);
        s->header.mode = 3;
    } else if (g_ScriptVars[2] == 5) {
        Script_Select(3);
        s->header.mode = 0x0A;
    }
    SELF_SET(s);
}

/* func_801F33F0 */
MATCH static void Area_TargetStrike(void) {
    Actor* s;
    Actor* e;
    u8*    flag;
    u8     step;

    s    = SELF(Actor);
    flag = &g_ScriptVars[3];
    step = *flag;
    e    = &g_Actors[s->param.value];
    SELF_SET(e);
    if ((step & 0x80u) != 0u) {
        s->header.mode = 0x0E;
    } else if (g_ScriptVars[1] == 1) {
        u8 next = (step + 1);

        g_ScriptVars[1] = 2;
        *flag           = next;
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 13));
        if (SELF(Actor)->script_pc < 5u) {
            g_ScenarioTimer[0] = 0xFF;
        }
        Script_Select(2);
        s->header.mode = 7;
    } else if (e->script_pc == 8 && e->anim_delay == 1) {
        Script_Select(4);
        s->header.mode = 4;
    }
    SELF_SET(s);
}

/* func_801F34FC */
MATCH static void Area_TargetWaitMiss(void) {
    Actor* s;
    Actor* e;
    u8     index;

    s     = SELF(Actor);
    index = s->param.value;
    e     = &g_Actors[index];
    SELF_SET(e);
    if ((g_ScriptVars[3] & 0x80u) != 0u) {
        s->header.mode = 0x0E;
    } else if ((e->script_pc == 2) && (e->anim_delay == 1)) {
        s->header.mode = 5;
    }
    SELF_SET(s);
}

/* func_801F357C */
MATCH static void Area_TargetRearm(void) {
    Area_FieldActivateActor();
}

/* func_801F3654 */
MATCH void Area_DoNothing(void) {
}

/* func_801F365C */
MATCH static void Area_TargetWaitSplit(void) {
    Actor* s;
    Actor* e;
    u8     index;

    s     = SELF(Actor);
    index = s->param.value;
    e     = &g_Actors[index];
    SELF_SET(e);
    if ((g_ScriptVars[3] & 0x80u) != 0u) {
        s->header.mode = 0x0E;
    } else if ((e->script_pc == 8) && (e->anim_delay == 1)) {
        s->header.mode = 8;
    }
    SELF_SET(s);
}

/* func_801F36DC */
MATCH static void Area_TargetResetSplit(void) {
    Area_FieldActivateActor();
}

/* func_801F37B4 */
MATCH static void Area_DoNothing9(void) {
}

/* func_801F37BC */
MATCH static void Area_TargetRecoil(void) {
    Actor* s;
    Actor* e;
    u8     index;

    s     = SELF(Actor);
    index = s->param.value;
    e     = &g_Actors[index];
    SELF_SET(e);
    if ((g_ScriptVars[3] & 0x80u) != 0u) {
        s->header.mode = 0x0E;
    } else if ((e->script_pc == 8) && (e->anim_delay == 1)) {
        Script_Select(4);
        s->header.mode = 0x0B;
    }
    SELF_SET(s);
}

/* func_801F385C */
MATCH static void Area_TargetWaitRecoil(void) {
    Actor* s;
    Actor* e;
    u8     index;

    s     = SELF(Actor);
    index = s->param.value;
    e     = &g_Actors[index];
    SELF_SET(e);
    if ((g_ScriptVars[3] & 0x80u) != 0u) {
        s->header.mode = 0x0E;
    } else if ((e->script_pc == 2) && (e->anim_delay == 1)) {
        s->header.mode = 12;
    }
    SELF_SET(s);
}

/* func_801F38DC */
MATCH static void Area_TargetResetRecoil(void) {
    Area_FieldActivateActor();
}

/* func_801F39B4 */
MATCH static void Area_DoNothing13(void) {
}

/* func_801F39BC */
MATCH static void Area_TargetEnd(void) {
    Actor* s;
    Actor* e;
    s32    index;

    s = &g_Actors[SELF(Actor)->param.value];
    s->header.flags |= ACTOR_FLAG_HIDDEN;
    s     = SELF(Actor);
    index = s->param.value;
    e     = &g_Actors[index];
    SELF_SET(e);
    Script_Select(1);
    SELF_SET(s);
    Actor_Clear();
}

/* func_801F3A64 */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_UpdateMode2.inc.c"

/* Thirty-second field countdown: Area_TimerStart starts it, Area_TimerTick
 * advances it at 30 frames per second, and Area_TimerDrawTime draws
 * seconds/hundredths. The work row's tint bytes hold it (0x5D and 0x5E). */
/* func_801F3AA8 */
MATCH static void Area_TimerStart(void) {
    SELF(Actor)->tint.delta.r = 0;
    SELF(Actor)->tint.delta.g = 30;
    SELF(Actor)->header.mode  = SELF(Actor)->header.mode + 1;
}

/* func_801F3AE8 */
MATCH static void Area_TimerTick(void) {
    Area_TimerDrawTime();
    Area_TimerDrawCount();

    SELF(Actor)->tint.delta.r = (SELF(Actor)->tint.delta.r - 1);
    if (SELF(Actor)->tint.delta.r < 0) {
        SELF(Actor)->tint.delta.r = 0x1D;
        SELF(Actor)->tint.delta.g = (SELF(Actor)->tint.delta.g - 1);
    }
    if (SELF(Actor)->tint.delta.g < 0) {
        SELF(Actor)->tint.delta.r = 0;
        SELF(Actor)->tint.delta.g = 0;
        SELF(Actor)->header.mode  = (SELF(Actor)->header.mode + 1);
    }
}

/* func_801F3BB4 */
MATCH static void Area_TimerEnd(void) {
    u8* p;
    u8  flag;

    p    = &g_ScriptVars[3];
    flag = *p;
    if (flag >= 0x10) {
        *p = (flag | 0x80);
        g_ScriptVars[2] |= 0x80;
        SND_SeqStop(0, 2);
    } else {
        *p = (flag | 0x80);
        SND_SeqStop(0, 2);
    }
    Actor_Clear();
}

/* func_801F3C2C */
MATCH static void Area_TimerDrawTime(void) {
    Actor* scratch;
    char*  buf;

    Menu_DrawHeaderBar(120, 56, 70, 20, 1u);

    scratch = (Actor*)WORLD00_AREA008_SCRATCH_PTR;
    buf     = (char*)g_UITextFormatBuffer;
    TEXT_Format(buf, g_AreaTimeFormat, scratch->tint.delta.g, (scratch->tint.delta.r * 100) / 30);

    UI_TextDrawASCII(134, 59, UI_TEXT_NORMAL, buf);

    buf[0] = STRING_PERIOD;
    buf[1] = STRING_END;

    UI_TextDraw(151, 53, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, buf);
    UI_TextDraw(151, 57, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, buf);
}

/* func_801F3D18 */
MATCH static void Area_TimerDrawCount(void) {
    char* buffer;
    char* fmt;
    u8    count;

    buffer = (char*)g_UITextFormatBuffer;
    Menu_DrawHeaderBar(200, 160, 34, 20, 1u);
    count = g_ScriptVars[3];
    fmt   = g_AreaCountFormat;
    TEXT_Format(buffer, fmt, count);
    UI_TextDrawASCII(209, 163, UI_TEXT_NORMAL, buffer);
}

/* Shared code, placed here for link order. */
#include "shared/Menu_DrawHeaderBar.inc.c"

PORT(const)
Callback g_AreaModeHandlers[AREA008_MODE_HANDLERS_COUNT] = {
    Area_TrialStart,    Area_TrialBegin, Area_TrialWaitReady, Area_TrialCountdown,   Area_DrawSelectMode,
    Area_TrialCooldown, Area_TrialHit,   Area_TrialWaitSwing, Area_RedrawSelectMode, Area_TrialEnd,
};
/* D_801F46B0 */
PORT(const)
Callback g_AreaTargetModeHandlers[AREA008_TARGET_MODE_HANDLERS_COUNT] = {
    Area_TargetStart,  Area_TargetArm,        Area_TargetCue,         Area_TargetStrike,     Area_TargetWaitMiss,
    Area_TargetRearm,  Area_DoNothing,        Area_TargetWaitSplit,   Area_TargetResetSplit, Area_DoNothing9,
    Area_TargetRecoil, Area_TargetWaitRecoil, Area_TargetResetRecoil, Area_DoNothing13,      Area_TargetEnd,
};
/* D_801F46EC */
PORT(const)
Callback g_AreaMode2ModeHandlers[AREA008_MODE_2_MODE_HANDLERS_COUNT] = {
    Area_TimerStart,
    Area_TimerTick,
    Area_TimerEnd,
};
