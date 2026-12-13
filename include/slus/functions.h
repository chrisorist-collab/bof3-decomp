#ifndef SLUS_FUNCTIONS_H
#define SLUS_FUNCTIONS_H

#include "types.h"
#include "platform/platform.h"
#include "platform/runtime.h"
#include "audio/bgm.h"
#include "audio/se.h"
#include "gfx/palette.h"
#include "slus/actor.h"
#include "slus/area.h"
#include "slus/party.h"
#include "slus/sound.h"
#include "slus/system.h"
#include "slus/ui.h"
#include "engine/state/mode/mode.h"

Actor* func_800AC754(u8 entry_id);
/* func_8015C214 */
void   Actor_StartMemberFloorDamage(s32 slot, u8 value);
/* 0x40-byte palette staging entries; GFX_PaletteLoad copies them out, the second copy lands 0x4000 above. */
#define GAME_PALETTE_STAGE      MEM_PTR(u8, PSX_ARENA_PALETTE + 0x1E00u)
#define GAME_PALETTE_MIRROR     MEM_PTR(u8, PSX_ARENA_PALETTE_WORK + 0x1E00u)
#define GAME_PALETTE_MIRROR_U16 ((u16*)GAME_PALETTE_MIRROR)
#define GAME_PALETTE_STAGE_U16  ((u16*)GAME_PALETTE_STAGE)

#endif
