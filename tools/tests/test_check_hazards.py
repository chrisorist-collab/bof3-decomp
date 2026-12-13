from __future__ import annotations

from checks.host_c32 import (
    classify,
    family,
    judge,
    judge_compile,
    kept_rows,
    parse,
    sign_only,
)

STDERR = """\
src/a.c: In function 'f':
src/a.c:5:3: warning: control reaches end of non-void function [-Wreturn-type]
src/a.c:9:3: warning: cast between incompatible function types from 'void (*)(u8)' to 'void (*)(s32)' [-Wcast-function-type]
src/a.c: At top level:
src/a.c:20:1: warning: cast between incompatible function types from 'u8 (*)(void)' to 's32 (*)(void)' [-Wcast-function-type]
src/a.c: In function 'g':
src/a.c:30:3: warning: 'x' may be used uninitialized [-Wmaybe-uninitialized]
src/a.c:31:3: warning: unused variable [-Wunused-variable]
"""
SITE = ("src/a.c", "f", "return-type")


def test_a_warning_becomes_a_site_of_its_function_and_class() -> None:
    found = parse(STDERR)
    assert set(found) == {
        SITE,
        ("src/a.c", "f", "cast-function-type"),
        ("src/a.c", "-", "cast-function-type"),
        ("src/a.c", "g", "uninitialized"),
    }


def test_inlined_warnings_belong_to_the_function_that_reads_the_values() -> None:
    stderr = "src/a.c: In function 'previous':\n" + "".join(
        "In function 'draw',\n"
        "    inlined from 'update' at src/a.c:5:4:\n"
        f"src/a.c:12:8: warning: '{name}' may be used uninitialized [-Wmaybe-uninitialized]\n"
        "src/a.c: In function 'update':\n"
        for name in ("x", "y")
    )
    assert parse(stderr) == {
        ("src/a.c", "draw", "uninitialized"): [
            "12: 'x' may be used uninitialized",
            "12: 'y' may be used uninitialized",
        ]
    }


def test_a_site_needs_a_row_with_a_reason() -> None:
    found = {SITE: ["5: control reaches end"]}
    hits, _ = judge(found, "")
    assert len(hits) == 1 and "return-type" in hits[0]
    hits, notes = judge(
        found,
        '[[kept]]\nfile = "src/a.c"\nname = "f"\nkind = "return-type"\nreason = "callers read v0"\n',
    )
    assert not hits and notes == ["kept other: 1 sites"]
    hits, _ = judge(
        found,
        '[[kept]]\nfile = "src/a.c"\nname = "f"\nkind = "return-type"\nreason = ""\n',
    )
    assert any("no reason" in h for h in hits)


def test_a_row_for_a_site_that_no_longer_warns_is_stale() -> None:
    hits, _ = judge(
        {},
        '[[kept]]\nfile = "src/a.c"\nname = "f"\nkind = "return-type"\nreason = "why"\n',
    )
    assert "stale row" in hits[0]


def test_pending_rows_are_listed_by_family() -> None:
    found = {("src/overlays/area/area001/a.c", "f", "return-type"): ["1: x"]}
    row = '[[kept]]\nfile = "src/overlays/area/area001/a.c"\nname = "f"\nkind = "return-type"\nreason = "pending area: x"\n'
    hits, notes = judge(found, row)
    assert not hits and notes == ["pending area: 1 sites"]


def test_family_names_the_overlay_or_the_engine() -> None:
    assert family("src/overlays/plchar/plp034/00/a.c") == "plchar"
    assert family("src/engine/ui/a.c") == "engine"
    assert kept_rows(
        '# c\n\n[[kept]]\nfile = "f"\nname = "g"\nkind = "c"\nreason = "r"\n'
    )[0] == {("f", "g", "c"): "r"}


def test_a_cast_that_differs_only_in_signedness_is_no_site() -> None:
    gcc13 = (
        "src/a.c: In function 'f':\n"
        "src/a.c:8:3: warning: cast between incompatible function types from 'void (*)(s8)' "
        "{aka 'void (*)(signed char)'} to 'void (*)(u8)' {aka 'void (*)(unsigned char)'} "
        "[-Wcast-function-type]\n"
        "src/a.c:9:3: warning: cast between incompatible function types from 'void (*)(u16,  u16,  s32)' "
        "{aka 'void (*)(short unsigned int,  short unsigned int,  int)'} to 'void (*)(s16,  u16,  s32)' "
        "{aka 'void (*)(short int,  short unsigned int,  int)'} [-Wcast-function-type]\n"
    )
    assert parse(gcc13) == {}
    assert not sign_only("from 'void (*)(u8)' to 'void (*)(s32)'")
    assert not sign_only("from 'u8 (*)(void)' to 'void (*)(void)'")
    assert sign_only("from 'void (*)(u8)' to 'void (*)(s8)'")
    assert not sign_only("from 's16 (*)(void)' to 'u16 (*)(void)'")
    assert not sign_only("from 'short int (*)(void)' to 'short unsigned int (*)(void)'")
    assert sign_only("from 's16 (*)(u8)' to 's16 (*)(s8)'")


def test_an_argument_pointer_mismatch_and_an_implicit_call_are_sites_an_assignment_is_not() -> (
    None
):
    err = (
        "src/a.c: In function 'f':\n"
        "src/a.c:3:3: warning: passing argument 1 of 'g' from incompatible pointer type [-Wincompatible-pointer-types]\n"
        "src/a.c:4:3: warning: assignment to 'int *' from incompatible pointer type 'char *' [-Wincompatible-pointer-types]\n"
        "src/a.c:5:3: warning: implicit declaration of function 'h' [-Wimplicit-function-declaration]\n"
        "include/platform/psx/psyq/x.h:1:1: warning: implicit declaration of function 'k' [-Wimplicit-function-declaration]\n"
    )
    assert set(parse(err)) == {
        ("src/a.c", "f", "argument-type"),
        ("src/a.c", "f", "implicit-declaration"),
    }


def test_c32_compile_errors_are_classified_and_never_exempted() -> None:
    assert judge_compile({}) == []
    hits = judge_compile(
        {
            "src/a.c": (
                "static-after-extern",
                "static declaration of 'f' follows non-static",
            )
        }
    )
    assert len(hits) == 1 and "src/a.c" in hits[0] and "static-after-extern" in hits[0]
    assert (
        classify("static declaration of ‘f’ follows non-static declaration")
        == "static-after-extern"
    )
    assert classify("lvalue required as left operand of assignment") == "cast-as-lvalue"
    assert classify("conflicting types for ‘f’") == "conflicting-declaration"
    assert classify("something else") == "other"
