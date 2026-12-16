#ifndef OVERLAY_BMAGIC_MAGIC072_03_H
#define OVERLAY_BMAGIC_MAGIC072_03_H

/* The bmagic/magic072/03 overlay (Restore). Only this image includes the file. */

/* The sparkle type this image spawns. */
#define EFFECT_SPARKLE_TYPE BMAGIC_SPARKLE_RESTORE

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
