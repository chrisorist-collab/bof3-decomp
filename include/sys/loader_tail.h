#ifndef SYS_LOADER_TAIL_H
#define SYS_LOADER_TAIL_H

#include "types.h"

#define SCENE_FLAG_COUNT      798 /* scene ids with a flag pair */

/* Two flag bytes per scene id, indexed by the scene id (@source: wiki:data/records). */
#define SCENE_FLAG_PAIR_BYTES 2

typedef struct SceneFlagPair {
    u8 flags[SCENE_FLAG_PAIR_BYTES]; /* 0x00 */
} SceneFlagPair;

ASSERT_SIZE(SceneFlagPair, 2);

/* The records behind the main executable's loader pointer lists: a halfword
 * key with two bytes, and a record list with its count. func_8014D6DC passes
 * the halfword to func_8014DD3C and stores the byte at +2 in the work
 * record. */
typedef struct ScriptEntry {
    u16 scene_id;      /* 0x00 - passed to Area_SceneSelectRecord */
    u8  script_record; /* 0x02 - stored in SELF(Actor)->script_record */
    u8  mirror;        /* 0x03 - stored in SELF(Actor)->mirror */
} ScriptEntry;

ASSERT_SIZE(ScriptEntry, 0x04);

/* Each of the first count triples holds a BGM id, scene flag row and flag index.
 * The next byte supplies the fallback BGM if no flag matches. */
typedef struct ScriptList {
    const u8* list;
    u32       count;
} ScriptList;

ASSERT_PSX_SIZE(ScriptList, 0x08);

#endif
