from __future__ import annotations

import pytest

from checks.portability import judge, kept_rows, scan

SRC = "src/a.c"


@pytest.mark.parametrize(
    ("path", "text", "rule", "count"),
    [
        (SRC, "#include<libcd.h>", "direct-sdk", 1),
        ("src/game/local.h", '#include "platform/psx/psyq/libgte.h"', "direct-sdk", 1),
        ("include/sys/cd.h", '#include "platform/sdk.h"', "direct-sdk", 1),
        (SRC, '#include "platform/platform.h"', "direct-sdk", 0),
        ("include/platform/sdk.h", "#include <libcd.h>", "direct-sdk", 0),
        (SRC, "GFX_AddPrim(layer, 0x10);", "packet-size", 1),
        (SRC, "Area_CellAddPrim(X(a, b), y, 0, sizeof(POLY_FT4));", "packet-size", 0),
        (SRC, "Battle_CellAddPrims(x, y, d, p, 8, 28, 2);", "packet-size", 1),
        (SRC, "#if TARGET_PSX\nint x;\n#endif\n", "conditional", 1),
        (SRC, "#if !TARGET_PSX\nint x;\n#endif\n", "conditional", 1),
        (SRC, "#ifdef MATCHING\nint x;\n#endif\n", "conditional", 1),
        (SRC, "#if defined(BOF3_PORT) || FOO\n#endif\n", "conditional", 1),
        (SRC, "#if PSX_ABI\n", "conditional", 1),
        (SRC, "#if X || \\\n defined(DECOMP_FEATURE_WIDESCREEN)\n", "conditional", 1),
        (SRC, "#if USE_ASM\n#endif\n", "conditional", 0),
        (SRC, "#ifndef FAKE_DECL_X\n#endif\n", "conditional", 0),
        (SRC, "/* #ifdef MATCHING */\n", "conditional", 0),
        (SRC, "#ifndef AVOID_UB\n#endif\n", "avoid-ub", 1),
        (SRC, "#if !defined AVOID_UB\n#endif\n", "avoid-ub", 1),
        (SRC, "#if defined(AVOID_UB) && AVOID_UB\n#endif\n", "avoid-ub", 1),
        (SRC, "#if X\n#elif \\\n AVOID_UB\n#endif\n", "avoid-ub", 1),
        (SRC, "#if X /* AVOID_UB */\n#endif\n", "avoid-ub", 0),
        ("include/match/match.h", "#if TARGET_PSX\n#endif\n", "conditional", 0),
        ("include/match/match.h", "#ifdef MATCHING\n#endif\n", "conditional", 0),
        ("include/match/match.h", "#ifndef PORT_X_HOOK\n#endif\n", "conditional", 1),
        ("include/platform/config.h", "#if TARGET_PSX\n#endif\n", "conditional", 0),
        (
            "include/platform/config.h",
            "#ifndef PORT_X_HOOK\n#endif\n",
            "conditional",
            1,
        ),
        ("include/hooks/hooks.h", "#if TARGET_PSX\n#endif\n", "conditional", 0),
        ("include/hooks/hooks.h", "#ifndef PORT_X_HOOK\n#endif\n", "conditional", 1),
        ("include/match/bss_aliases.h", "#if !TARGET_PSX\n#endif\n", "conditional", 0),
        (
            "include/platform/psx/gpu_types.h",
            "#if TARGET_PSX\n#endif\n",
            "conditional",
            0,
        ),
        (SRC, "u8 x __attribute__((aligned(4)));\n", "dialect", 1),
        (SRC, "u8 x ALIGNED(4);\n", "dialect", 0),
        (SRC, 'asm(".globl x");\n', "dialect", 1),
        (SRC, "int y = ({ 1; });\n", "dialect", 1),
        (SRC, "typeof(x) y;\n", "dialect", 1),
        (SRC, "/* asm( in a comment */\n", "dialect", 0),
        (
            "include/platform/attributes.h",
            "#define ALIGNED(n) __attribute__((aligned(n)))\n",
            "dialect",
            0,
        ),
        (SRC, 'puts("http://x"); p = (u8*)0x1f800044;', "address", 1),
        (SRC, 'puts("0x800E4000 asm( )");', "address", 0),
        (SRC, "#define BAD ((u8*)PSX_ARENA_TEXT)", "address", 1),
        (SRC, "#define BAD ((u8*)0xa0010000)", "address", 1),
        (SRC, "#define CALL(args...) f(args)", "dialect", 1),
        (SRC, "#define CALL(...) f(__VA_ARGS__)", "dialect", 0),
        (SRC, "x = __builtin_ctz(v);", "dialect", 1),
        (SRC, "p = (u8*)0x800E4000u;\n", "address", 1),
        (SRC, "f = (Callback)0x80151C00u;\n", "address", 1),
        (SRC, "n = 0x800E4000u + k;\n", "address", 1),
        (SRC, "p = (u16*)(AREA_WORK_AS(u8) + 2);", "address", 0),
        (SRC, "p = MEM_PTR(u8, (u8*)0x800E4000u);", "address", 1),
        (SRC, "p = MEM_PTR(u8, 0x800E4000u);\n", "address", 0),
        (SRC, "v = HW_REF(u32, 0x1F801070u);\n", "address", 0),
        (SRC, "#define AREA_WORK 0x800E4800u\n", "address", 0),
        (SRC, "/* 0x800E4000 */\n", "address", 0),
        (SRC, "x = 0x7FFFFFFF;\n", "address", 0),
        (
            "include/platform/mem.h",
            "#define K 0x1F800000u\n#define Z (u8*)0x80000000u\n",
            "address",
            0,
        ),
    ],
)
def test_scan_counts_each_rule(path: str, text: str, rule: str, count: int) -> None:
    assert scan(path, text)[rule] == count


def test_a_listed_count_must_match_exactly() -> None:
    kept = kept_rows(
        '[[kept]]\nkind = "address"\nfile = "src/a.c"\ncount = 2\nreason = "why"\n'
    )
    assert judge({("address", "src/a.c"): 2}, kept) == []
    assert "new" in judge({("address", "src/a.c"): 3}, kept)[0]
    assert "stale row" in judge({("address", "src/a.c"): 1}, kept)[0]
    assert "stale row" in judge({}, kept)[0]


def test_an_unlisted_violation_and_a_row_without_a_reason_fail() -> None:
    assert "new" in judge({("dialect", "src/b.c"): 1}, {})[0]
    assert (
        "no reason"
        in judge(
            {("dialect", "src/b.c"): 1},
            kept_rows(
                '[[kept]]\nkind = "dialect"\nfile = "src/b.c"\ncount = 1\nreason = ""\n'
            ),
        )[0]
    )
