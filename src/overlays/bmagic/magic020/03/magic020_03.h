#ifndef OVERLAY_BMAGIC_MAGIC020_03_H
#define OVERLAY_BMAGIC_MAGIC020_03_H

/* The bmagic/magic020/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 3

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_DISEMBOWEL_SLASH_SHEET_COUNT 8

/* D_801EEC04 */
extern BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers;

/* D_801EEC3C */
extern u8 g_BMagicDisembowelSlashSheets[BMAGIC_DISEMBOWEL_SLASH_SHEET_COUNT];

/* func_800AFB48 */
u32 Battle_CopyCellPalette(PartyMember* battler);

void BMagic_DisembowelStart(void);
void BMagic_DisembowelDarken(void);
void BMagic_DisembowelFlashFade(void);
void BMagic_DisembowelEnd(void);
void Effect_PlayOnce(void);

#endif
