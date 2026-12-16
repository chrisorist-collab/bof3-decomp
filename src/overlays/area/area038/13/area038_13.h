#ifndef OVERLAY_WORLD01_AREA038_13_H
#define OVERLAY_WORLD01_AREA038_13_H

/* The world01/area038/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"
#include "sys/exe.h"

#define AREA038_YOUNG_RYU_PARTY_SELECTIONS_BYTES 8

/* Retail calls it with int-width arguments in this image. */

/* Set three map cells in one column to the same byte. */
static inline void Area_CellSetColumn(s32 column, s32 row0, s32 row1, s32 row2, s32 value) {
    Area_CellSetCode(column, row0, value);
    Area_CellSetCode(column, row1, value);
    Area_CellSetCode(column, row2, value);
}

extern u8 g_AreaYoungRyuPartySelections[AREA038_YOUNG_RYU_PARTY_SELECTIONS_BYTES];

#endif
