#ifndef WORLD00_FAMILY_H
#define WORLD00_FAMILY_H

#include "overlays/area/area.h"
#include "overlays/area/shared/UI_MessageAnswerSelectValue.h"
#include "overlays/area/shared/WorldAreaRequest.h"

/* The work origin offset, step and threshold this overlay advances. */
#define AREA_ORIGIN_OFFSET       0x2E
#define ACTOR_SCREEN_X_STEP      0x10
#define ACTOR_SCREEN_X_THRESHOLD 0x10

/* The variant byte the cancel path stores in the game-overlay state. */
#define AREA_RESET_SELECTION     0xFF

/* func_800F500C */
void  Fishing_ShopUpdate(void);
/* func_801E0C80 */
void  Fishing_SetDrawMode(s32 graphic, s32 layer);
/* func_801E0DCC */
SPRT* Fishing_DrawSprite(s32 icon_index, s32 layer, s16 sprite_x, s16 sprite_y);
/* func_801F3060 */
void  Area_InitSceneSpriteActor(void);
void  func_801F36D0(void);

#endif
