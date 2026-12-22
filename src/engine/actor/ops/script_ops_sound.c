#include "engine/game/00/game_00.h"

u32 D_80195CFC = 0;

/* func_801A96E4 */
/* Runs one sound opcode. */
/* func_801A96E4 */
MATCH void Script_OpsRunSound(ScriptState* state, ScriptStream base) {
    switch (*(base + state->cursor)) {
        case ACTOR_SCRIPT_SOUND_PLAY_SE:
            SND_SEPlay(SCRIPT_ARG8(base, state, 1));
            state->cursor += 1;
            break;
        case ACTOR_SCRIPT_SOUND_PLAY_SE_PAGE_1:
            SND_SEPlay(SCRIPT_ARG8(base, state, 1) | SCRIPT_SE_PAGE(1));
            state->cursor += 1;
            break;
        case ACTOR_SCRIPT_SOUND_PLAY_SE_PAGE_2:
            SND_SEPlay(SCRIPT_ARG8(base, state, 1) | SCRIPT_SE_PAGE(2));
            state->cursor += 1;
            break;
        case ACTOR_SCRIPT_SOUND_PLAY_SE_PAGE_3:
            SND_SEPlay(SCRIPT_ARG8(base, state, 1) | SCRIPT_SE_PAGE(3));
            state->cursor += 1;
            break;
        case ACTOR_SCRIPT_SOUND_PLAY_BGM:
            SND_BGMPlay(SCRIPT_ARG8(base, state, 1), BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            state->cursor += 1;
            break;
        case ACTOR_SCRIPT_SOUND_FADE_OUT_BGM:
            SND_BGMFadeOut(SCRIPT_ARG8(base, state, 1), BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            state->cursor += 1;
            break;
        case ACTOR_SCRIPT_SOUND_PLAY_SEQUENCE:
            SND_SeqPlay(SCRIPT_ARG8(base, state, 1), SCRIPT_ARG8(base, state, 2), SCRIPT_ARG8(base, state, 3),
                        SCRIPT_ARG8(base, state, 3));
            state->cursor += 3;
            break;
        case ACTOR_SCRIPT_SOUND_STOP_SEQUENCE:
            SND_SeqStop(SCRIPT_ARG8(base, state, 1), SCRIPT_ARG8(base, state, 2));
            state->cursor += 2;
            break;
        case ACTOR_SCRIPT_SOUND_FADE_IN_SEQUENCE:
            SND_SeqFadeIn(SCRIPT_ARG8(base, state, 1), SCRIPT_ARG8(base, state, 2), SCRIPT_ARG8(base, state, 3),
                          SCRIPT_ARG8(base, state, 4));
            state->cursor += 4;
            break;
        case ACTOR_SCRIPT_SOUND_START_DECRESCENDO:
            SND_StartDecrescendo(SCRIPT_ARG8(base, state, 1), SCRIPT_ARG8(base, state, 2), SCRIPT_ARG8(base, state, 3),
                                 SCRIPT_ARG8(base, state, 4));
            state->cursor += 4;
            break;
        case ACTOR_SCRIPT_SOUND_QUEUE_SE_VOLUME:
            SND_SEQueueVolume(SCRIPT_ARG8(base, state, 2) | (SCRIPT_ARG8(base, state, 1) << 8),
                              SCRIPT_ARG8(base, state, 3), SCRIPT_ARG8(base, state, 4));
            state->cursor += 4;
            break;
        case ACTOR_SCRIPT_SOUND_PLAY_CUE:
            Actor_PlayCueByDistance(SCRIPT_ARG8(base, state, 2) | (SCRIPT_ARG8(base, state, 1) << 8),
                                    SCRIPT_ARG8(base, state, 3));
            state->cursor += 3;
            break;
        case ACTOR_SCRIPT_SOUND_START_BGM:
            SND_BGMStart(SCRIPT_ARG8(base, state, 1), BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            state->cursor += 1;
            break;
        default:
            break;
    }
}
