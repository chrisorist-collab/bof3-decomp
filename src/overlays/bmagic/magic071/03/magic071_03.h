#ifndef OVERLAY_BMAGIC_MAGIC071_03_H
#define OVERLAY_BMAGIC_MAGIC071_03_H

/* The bmagic/magic071/03 overlay (Healing Herb, Rejuvenate). Only this image includes the file. */

/* The sparkle type this image spawns. */
#define EFFECT_SPARKLE_TYPE BMAGIC_SPARKLE_REJUVENATE

#include "overlays/bmagic/shared/sparkle.h"

void BMagic_SparkleInit(void);
void Effect_ReplacePaletteFade(void);
void Effect_BrightenPalette(void);
void Effect_SparkleWait(void);
void Effect_FadePaletteOut(void);
void Effect_SparkleLaunch(void);
void Effect_SparkleGrow(void);
void Effect_SparkleFade(void);
void Effect_SparkleStep(void);

#endif
