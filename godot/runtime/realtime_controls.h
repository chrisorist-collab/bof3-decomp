#ifndef BOF3_REALTIME_CONTROLS_H
#define BOF3_REALTIME_CONTROLS_H
#include "realtime_combat.h"

#define BOF3_RT_BANKS 2u
#define BOF3_RT_SHORTCUTS 3u
enum Bof3RtSide { RT_SIDE_PARTY, RT_SIDE_ENEMY };
enum Bof3RtTargetRule { RT_TARGET_HOSTILE, RT_TARGET_FRIENDLY, RT_TARGET_SELF, RT_TARGET_REVIVE };
typedef struct Bof3RtCandidate {
    Bof3RtId id;
    uint8_t side, present, living, defeated;
} Bof3RtCandidate;
typedef struct Bof3RtFocus {
    Bof3RtId selected;
    Bof3RtId remembered[2];
    uint8_t side;
} Bof3RtFocus;
typedef struct Bof3RtShortcuts {
    uint32_t action[BOF3_RT_BANKS][BOF3_RT_SHORTCUTS];
    uint8_t bank, legacy_turns;
} Bof3RtShortcuts;
/* Candidates are supplied in the formation's deterministic navigation order.
 * Defeated allies remain focusable for revival; dead enemies do not. */
void Bof3RtFocus_Init(Bof3RtFocus *);
Bof3RtId Bof3RtFocus_Cycle(Bof3RtFocus *, const Bof3RtCandidate *, unsigned count, int direction);
Bof3RtId Bof3RtFocus_SelectSide(Bof3RtFocus *, const Bof3RtCandidate *, unsigned count, unsigned side);
Bof3RtId Bof3RtFocus_Resolve(const Bof3RtFocus *, const Bof3RtCandidate *, unsigned count,
                           Bof3RtId caster, enum Bof3RtTargetRule);
void Bof3RtShortcuts_Init(Bof3RtShortcuts *);
int Bof3RtShortcuts_Assign(Bof3RtShortcuts *, unsigned bank, unsigned slot, uint32_t key);
void Bof3RtShortcuts_Switch(Bof3RtShortcuts *);
uint32_t Bof3RtShortcuts_Get(const Bof3RtShortcuts *, unsigned slot);
#endif
