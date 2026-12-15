#ifndef HOOKS_MODS_H
#define HOOKS_MODS_H

#include "platform/config.h"

/* Mod hooks: a generic pair a host defines before this header.
 *
 *   HOOK_VALUE(id, value, context...)  a filter: returns value, possibly changed, of value's type
 *   HOOK_EVENT(id, context...)         a notification: nonzero cancels where the site allows it
 *
 * Without a host HOOK_VALUE is value and HOOK_EVENT is 0, so the build is the retail game. id is
 * one enum HookId; the context values only identify the site (a reward source, a battler slot, an
 * item's category and id) and must not be written. Reward sources are tagged at the caller, never
 * inside Item_Add or Party_AddZenny. docs/mod-hooks.md lists every site and its context. */

#if MATCHING && (defined(HOOK_VALUE) || defined(HOOK_EVENT))
#  error "Host mod hooks are invalid in a matching build"
#endif

/* Only hosts with a provider need draw-local context across calls. */
#if defined(HOOK_VALUE) || defined(HOOK_EVENT)
#  define HOOK_PROVIDER_ENABLED 1
#else
#  define HOOK_PROVIDER_ENABLED 0
#endif

enum HookId {
    /* rewards; context: enum HookSource, then the item's category and id for items */
    HOOK_REWARD_EXP        = 0,
    HOOK_REWARD_ZENNY      = 1,
    HOOK_REWARD_ITEM_COUNT = 2,
    /* clamp ceilings; no context */
    HOOK_LIMIT_DAMAGE      = 3, /* damage and healing, both signs */
    HOOK_LIMIT_HP          = 4, /* max HP */
    HOOK_LIMIT_AP          = 5, /* max AP */
    HOOK_LIMIT_STAT        = 6, /* power, defense, agility, intelligence */
    HOOK_LIMIT_ZENNY       = 7,
    HOOK_LIMIT_EXP         = 8,
    HOOK_LIMIT_ITEM        = 9, /* one inventory stack */
    /* battle values */
    HOOK_DAMAGE            = 10, /* context: attacker, target, element */
    HOOK_HIT_HP            = 11, /* context: target */
    HOOK_HIT_AP            = 12, /* context: target */
    HOOK_STATUS            = 13, /* context: target; value: the status bits to inflict */
    HOOK_DROP_CHANCE       = 14, /* context: enemy type, drop slot */
    HOOK_AP_COST           = 15, /* context: character, ability */
    /* field and economy values */
    HOOK_ENCOUNTER         = 16, /* context: steps; value: the steps a random battle needs */
    HOOK_PRICE_BUY         = 17, /* context: category, id */
    HOOK_PRICE_SELL        = 18, /* context: category, id */
    /* growth */
    HOOK_LEVEL_UP          = 19, /* context: character, level, enum HookStat; value: the gain */
    HOOK_STATS             = 20, /* event; context: the Character record, which may be edited */
    /* battle lifecycle events */
    HOOK_BATTLE_BEFORE     = 21, /* context: encounter index */
    HOOK_BATTLE_START      = 22,
    HOOK_ROUND_START       = 23,
    HOOK_ROUND_END         = 24,
    HOOK_TURN_START        = 25, /* context: acting battler */
    HOOK_TURN_END          = 26, /* context: acting battler */
    HOOK_ENEMY_SPAWN       = 27, /* context: enemy slot; its record may be edited */
    HOOK_ENEMY_DEFEATED    = 28, /* context: battler slot */
    HOOK_BATTLE_END        = 29, /* context: 1 victory, 2 defeat, 3 escape or scripted exit */
    /* field events */
    HOOK_FIELD_STEP        = 30, /* context: the step counter */
    HOOK_ITEM_USE          = 31, /* context: user (HOOK_USER_FIELD outside battle), target, category, id */
    HOOK_TEXT_GET          = 32, /* event: source, family, group, slot, area */
    HOOK_TEXT_ADVANCE      = 33, /* pixels: glyph, style, source */
    HOOK_TEXT_WRAP         = 34, /* break before glyph: x, y, left, style, source */
    HOOK_TEXT_DRAW         = 35  /* event: x, y, glyph, style, palette, source, layer */
};

enum HookTextFamily {
    HOOK_TEXT_DIALOGUE = 0,
    HOOK_TEXT_SHARED   = 1,
    HOOK_TEXT_LINK     = 2,
    HOOK_TEXT_FIXED    = 3
};

enum HookTextGroup {
    /* Fixed groups 0 through 4 are item categories. */
    HOOK_TEXT_PARTY    = 5,
    HOOK_TEXT_LEADER   = 6,
    HOOK_TEXT_VARIABLE = 7
};

enum HookTextStyle {
    HOOK_TEXT_NORMAL    = 0,
    HOOK_TEXT_NUMBER    = 1,
    HOOK_TEXT_SMALL     = 2,
    HOOK_TEXT_SMALL_ALT = 3,
    HOOK_TEXT_ASCII     = 4,
    HOOK_TEXT_GLYPH     = 5,
    HOOK_TEXT_ANIMATED  = 6
};

/* Where a reward comes from. */
enum HookSource {
    SOURCE_BATTLE   = 0,
    SOURCE_CHEST    = 1,
    SOURCE_PICKUP   = 2, /* a coin or part found on the map */
    SOURCE_SEARCH   = 3,
    SOURCE_EVENT    = 4, /* a scripted gift */
    SOURCE_CASINO   = 5,
    SOURCE_MINIGAME = 6,
    SOURCE_FISHING  = 7,
    SOURCE_FAIRY    = 8,
    SOURCE_MASTER   = 9,
    SOURCE_FORAGE   = 10, /* a field action that digs or picks up an item */
    SOURCE_STEAL    = 11
};

/* The stat of a HOOK_LEVEL_UP gain. */
enum HookStat {
    STAT_HP           = 0,
    STAT_AP           = 1,
    STAT_POWER        = 2,
    STAT_DEFENSE      = 3,
    STAT_AGILITY      = 4,
    STAT_INTELLIGENCE = 5
};

#define HOOK_USER_FIELD 0xFF

/* GCC 2.7.2 predates standard variadic macros. */
#if PSX_ABI
#  ifndef HOOK_VALUE
#    define HOOK_VALUE(id, value, context...) (value)
#  endif
#  ifndef HOOK_EVENT
#    define HOOK_EVENT(id, context...) (0)
#  endif
#else
#  ifndef HOOK_VALUE
#    define HOOK_VALUE(id, value, ...) (value)
#  endif
#  ifndef HOOK_EVENT
#    define HOOK_EVENT(id, ...) (0)
#  endif
#endif

/* Filters a stored value in place where the game has no expression to wrap. A self-assignment
 * still emits a load and a store under GCC 2.7.2, so a matching build drops it. A host defines
 * only HOOK_VALUE. */
#if MATCHING
#  if PSX_ABI
#    define HOOK_UPDATE(id, lvalue, context...) ((void)0)
#  else
#    define HOOK_UPDATE(id, lvalue, ...) ((void)0)
#  endif
#elif PSX_ABI
#  define HOOK_UPDATE(id, lvalue, context...) ((lvalue) = HOOK_VALUE(id, lvalue, ##context))
#else
#  define HOOK_UPDATE(id, lvalue, ...) ((lvalue) = HOOK_VALUE(id, lvalue, ##__VA_ARGS__))
#endif

#endif /* HOOKS_MODS_H */
