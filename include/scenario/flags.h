#ifndef SCENARIO_FLAGS_H
#define SCENARIO_FLAGS_H

#include "types.h"

#ifndef SCENARIO_COUNT
  #define SCENARIO_COUNT 20 /* SCENA00 to SCENA19 */
#endif
#define SCENE_FLAG_ROW_BYTES 8 /* 64 flag bits per scenario, tested with SYS_TestFlag */

/* The scenario chapter (SCENA00 to SCENA19), indexing g_ScenarioHandlers and g_SaveData.scene_flag_rows. */
typedef enum ScenarioId {
    SCENARIO_NEW_GAME        = 0,  /* Dauna Mine intro; Menu_StartNewGame starts it */
    SCENARIO_CEDAR_WOODS     = 1,  /* Cedar Woods, Bunyan, Mt. Glaus and Nue */
    SCENARIO_MCNEIL_MANOR    = 2,  /* McNeil Manor, Amalgam and Balio/Sunder capture */
    SCENARIO_WYNDIA          = 3,  /* Mt. Boumore, Wyndia and Genmel */
    SCENARIO_MOMO_TOWER      = 4,  /* Momo's Tower and rocket launch */
    SCENARIO_CONTEST         = 5,  /* Plant, Dump and Contest of Champions */
    SCENARIO_RHAPALA         = 6,  /* Maekyss Gorge, Rhapala, Beyd and Lighthouse */
    SCENARIO_ANGEL_TOWER     = 7,  /* Urkan Tapa, Mt. Zublo, Fairy Village and Angel Tower */
    SCENARIO_ADULT_DAUNA     = 8,  /* Adult Ryu time skip: Dauna Mine, Ogre Road and Cedar Woods */
    SCENARIO_HIDDEN_FACTORY  = 9,  /* Wyndia basement, Hidden Factory and Momo's Tower */
    SCENARIO_JUNK_TOWN       = 10, /* Junk Town, Cliff Gaist, Deis and Machine Guild Dock */
    SCENARIO_SHISU           = 11, /* Shisu ingredients, Parch, Cafe and Zig's boat */
    SCENARIO_BLACK_SHIP      = 12, /* Black Ship crossing and Ammonite */
    SCENARIO_DRAGNIER        = 13, /* Kombinat, Colony, Dragnier and Elder */
    SCENARIO_DESERT_OF_DEATH = 14, /* Oasis, Desert of Death, Caer Xhan and Dragon Lord */
    SCENARIO_MYRIA_STATION   = 15, /* Myria Station, Samples, Eden, Teepo and Myria */
    SCENARIO_TITLE           = 16, /* title attract scene; chapter advance skips it */
    SCENARIO_ENDING          = 17, /* ending credits roll and end-game save */
    SCENARIO_UNUSED_18       = 18, /* unused stub overlay */
    SCENARIO_UNUSED_19       = 19, /* unused stub overlay */
} ScenarioId;

/* Bits of the SCENARIO_DESERT_OF_DEATH row that one meaning covers; the other bits stay numbers. */
typedef enum DesertFlag {
    DESERT_FLAG_INTRO =
        1, /* set while the crossing's opening scene runs (scena15 steps 1 to 7); the Desert of Death map marks the leader while it is set */
} DesertFlag;

#endif
