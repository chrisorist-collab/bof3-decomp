#include "engine/slus/slus.h"

const UIModeLocalHandlers g_UIModeLocals = {
    {
     GFX_FadeToBlack,         GFX_FadeFromBlack,     GFX_FadeToBlackFast,     GFX_FadeFromBlackFast,
     GFX_FadeToBlackSlow,     GFX_FadeFromBlackSlow, GFX_FadeToBlackFront,    GFX_FadeFromBlackFront,
     GFX_FadeToWhite,         GFX_FadeFromWhite,     GFX_ZoomToBlackSlow,     GFX_ZoomFromBlackSlow,
     GFX_StartBlackFade,      GFX_FadeToBlackSlower, GFX_FadeFromBlackSlower, GFX_FadeToWhiteSlower,
     GFX_FadeFromWhiteSlower, GFX_ZoomToBlackSlower, GFX_FadeCameraZoomOut,   GFX_FadeToBlackSlowest,
     GFX_SpinToBlack, }
};
