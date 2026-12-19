"""quality counts readability debt per file and gates the files a change touches."""

from __future__ import annotations

from checks import quality

BODY = "MATCH void {name}(void) {{\n    a = 1;\n    b = 2;\n}}\n"


def row(text: str, path: str = "src/a/x.c") -> dict[str, int]:
    return quality.scan({path: text})[path]


def test_address_names_placeholders_and_raw_casts_are_counted_in_bodies() -> None:
    text = (
        "MATCH void func_801EEC10(void) {\n"
        "    *(u8 *)D_801EF000 = unk_1C;\n"
        "    x = ((u8*)p)[1];\n"
        "    y = (u16 *)p + 0x10;\n"
        "    z = p->flag;\n"
        "}\n"
        "MATCH void Named(void) { x = 1; }\n"
        "INCLUDE_ASM(func_801EEC20);\n"
    )
    found = row(text)
    assert (found["funcs"], found["addr"]) == (2, 1)
    assert found["names"] == 2
    assert found["casts"] == 3


def test_a_bare_do_while_zero_block_counts_and_a_loop_or_macro_use_does_not() -> None:
    text = (
        "MATCH void A(void) {\n"
        "    do {\n        x = 1;\n    } while (0);\n"
        "    do { y = 2; } while (i < n);\n"
        "    NAMED_BLOCK(x);\n"
        "}\n"
    )
    assert row(text)["blocks"] == 1
    assert (
        row(
            "MATCH void B(void) { FAKE_ORDER_LOCK(x = 1); FAKE_ORDER_LOCK_BEGIN x = 2; FAKE_ORDER_LOCK_END; }"
        )["blocks"]
        == 2
    )


def test_block_depth_is_advisory_even_with_a_steering_note() -> None:
    nest = "do {\n do {\n do {\n do { x = 1; } while (0);\n } while (0);\n } while (0);\n } while (0);\n"
    found = row(f"MATCH void A(void) {{\n do {{\n {nest} }} while (i < n);\n}}\n")
    assert (found["blocks"], found["harmful"]) == (4, 0)
    noted = "/* FAKE: the loop weight lifts x over y in the allocator. */\n do { x = 1; } while (0);\n"
    assert row(f"MATCH void B(void) {{\n {noted}}}\n")["harmful"] == 0
    old = {"x.c": row("MATCH void A(void) { x = 1; }\n")}
    new = {"x.c": found}
    assert quality.worse(old, new, {"x.c"}) == []
    assert quality.worse(old, new, {"x.c"}, ("blocks",)) == ["x.c: blocks 0 -> 4"]


def test_pasted_needs_two_images_and_a_shared_name() -> None:
    files = {
        "src/o/a/1/x.c": BODY.format(name="func_801EEE3C"),
        "src/o/a/2/x.c": BODY.format(name="func_801EEE3C"),
        "src/o/a/3/x.c": BODY.format(name="func_801EEE40"),
        "src/o/a/4/x.c": "MATCH void F(void) { a = 1; }\n",
        "src/o/a/5/x.c": "MATCH void F(void) { a = 1; }\n",
    }
    rows = quality.scan(files)
    assert [rows[p]["pasted"] for p in sorted(rows)] == [1, 1, 0, 0, 0]
    assert [rows[p]["twins"] for p in sorted(rows)] == [0, 0, 1, 0, 0]


def test_worse_flags_only_touched_files_and_gated_metrics() -> None:
    old = {"a.c": {"casts": 1, "names": 0, "pasted": 0, "harmful": 0}}
    new = {
        "a.c": {"casts": 2, "names": 5, "pasted": 0, "harmful": 0},
        "b.c": {"casts": 9, "names": 0, "pasted": 0, "harmful": 0},
        "c.c": {"casts": 0, "names": 0, "pasted": 1, "harmful": 0},
    }
    assert quality.worse(old, new, {"a.c"}) == ["a.c: casts 1 -> 2"]
    assert quality.worse(old, new, {"c.c"}) == ["c.c: pasted 0 -> 1"]
    assert quality.worse(old, new, {"a.c", "b.c"}, ("names",)) == ["a.c: names 0 -> 5"]
    assert quality.worse(old, old, {"a.c"}) == []


def test_a_function_that_gains_placeholders_fails_the_names_ratchet() -> None:
    old = {"src/a/x.c": "MATCH void F(void) { a = D_801EF000; }\n"}
    new = {"src/a/x.c": "MATCH void F(void) { a = D_801EF000; b = unk_1C; }\n"}
    assert quality.ratchet(old, new, {"src/a/x.c"}) == ["F: names 1 -> 2"]
    assert quality.ratchet(new, old, {"src/a/x.c"}) == []


def test_a_moved_body_that_gains_placeholders_fails_the_names_ratchet() -> None:
    old = {"src/a/x.c": "MATCH void F(void) { a = D_801EF000; }\n", "src/a/F.h": ""}
    new = {
        "src/a/x.c": "",
        "src/a/F.h": "MATCH void F(void) { a = D_801EF000; b = unk_1C; }\n",
    }
    assert quality.ratchet(old, new, {"src/a/x.c", "src/a/F.h"}) == ["F: names 1 -> 2"]


def test_a_new_match_is_exempt_from_addr_and_names() -> None:
    old = {"src/a/x.c": "MATCH void F(void) { a = 1; }\nINCLUDE_ASM(func_801EEC20);\n"}
    new = {
        "src/a/x.c": "MATCH void F(void) { a = 1; }\n"
        "MATCH void func_801EEC20(void) { b = D_801EF000; c = 2; }\n"
    }
    assert quality.ratchet(old, new, {"src/a/x.c"}) == []


def test_a_named_body_renamed_back_to_an_address_fails_the_addr_ratchet() -> None:
    old = {"src/a/x.c": "MATCH void Actor_Wake(void) { a = 1; b = 2; }\n"}
    new = {"src/a/x.c": "MATCH void func_801EEC20(void) { a = 1; b = 2; }\n"}
    assert quality.ratchet(old, new, {"src/a/x.c"}) == [
        "func_801EEC20: addr named -> func_<ADDR>"
    ]
    assert quality.ratchet(old, new, set()) == []


def test_an_address_named_body_merged_into_another_file_is_not_a_rename() -> None:
    old = {
        "src/a/x.c": "MATCH void Actor_Wake(void) { a = 1; b = 2; }\n",
        "src/a/func_801EEC20.c": "MATCH void func_801EEC20(void) { a = 1; b = 2; }\n",
    }
    new = {
        "src/a/x.c": "MATCH void Actor_Wake(void) { a = 1; b = 2; }\n"
        "MATCH void func_801EEC20(void) { a = 1; b = 2; }\n",
        "src/a/func_801EEC20.c": "",
    }
    assert quality.ratchet(old, new, {"src/a/x.c", "src/a/func_801EEC20.c"}) == []


def test_a_draft_body_does_not_count() -> None:
    draft = (
        "#ifdef NON_MATCHING\n"
        "NON_MATCHING void func_801EEC10(void) {\n"
        "    *(u8 *)D_801EF000 = unk_1C;\n"
        "}\n"
        "#else\nINCLUDE_ASM(func_801EEC10);\n#endif\n"
    )
    found = row(draft)
    assert (found["funcs"], found["addr"], found["names"], found["casts"]) == (
        0,
        0,
        0,
        0,
    )


def test_literal_args_counts_bare_literals_at_enum_parameters() -> None:
    header = (
        "typedef enum Mode { MODE_A, MODE_B } Mode;\n"
        "void Mode_Set(u8 x, Mode mode);\n"
        "void Plain_Set(u8 x, s32 mode);\n"
    )
    body = (
        "MATCH void F(void) {\n"
        "    Mode_Set(0, 1);\n"
        "    Mode_Set(0, MODE_B);\n"
        "    Mode_Set(Mode_Get(1), 0x2u);\n"
        "    Plain_Set(0, 1);\n"
        "}\n"
    )
    rows = quality.scan({"src/a/m.h": header, "src/a/x.c": body})
    assert rows["src/a/x.c"]["literal_args"] == 2
    assert quality.literal_args(body, {"Plain_Set": (1,)}) == 1
    assert quality.literal_args(body, {}) == 0


def test_packed_counts_arrays_that_hold_four_retail_addresses() -> None:
    as_bytes = "u8 D_801F0000[16] = {0xA0, 0x2C, 0x1F, 0x80, 0x64, 0x2E, 0x1F, 0x80, 0xA4, 0x2F, 0x1F, 0x80, 0x20, 0x30, 0x1F, 0x80};\n"
    as_words = "s32 Table[4] = {-2145428224, -2145428220, -2145428216, -2145428212};\n"
    as_hex = "u32 Other[4] = {0x801F2CA0, 0x801F2E64, 0x801F2FA4, 0x801F3020};\n"
    few = "u32 Few[3] = {0x801F2CA0, 0x801F2E64, 0x10101010};\n"
    flags = "u8 Flags[16] = {0x80, 0x00, 0x00, 0x80, 0x80, 0x01, 0x00, 0x00, 1, 2, 3, 4, 5, 6, 7, 8};\n"
    assert row(as_bytes)["packed"] == 1
    assert row(as_words)["packed"] == 1
    assert row(as_hex)["packed"] == 1
    assert row(few + flags)["packed"] == 0


def test_workaround_ledger_counts_source_sites_and_groups_in_path_order() -> None:
    files = {
        "src/engine/area/b.h": "extern int Shared;\n#define Read FAKE_CALL_WORD2(Read)",
        "src/engine/area/a.c": """
extern int Shared;
/* INCLUDE_ASM(Missing); FAKE_REG(x) */
MATCH void F(void) {
    volatile s32 unused;
    /*
    #ifndef AVOID_UB
    */
#if defined(AVOID_UB)
    unused = 0;
#endif
    do { data = ((u8*)words)[3]; } while (0);
    if ((i++, j)) goto done;
    mask |= 0x80;
    invoke(i, j);
    done: FAKE_CALL_EXTRA_ARG(rand, s32, s32, 1);
}
INCLUDE_ASM(Hand);
""",
    }
    rows = quality.scan(files)
    groups = quality.by_subsystem(rows, quality.LEDGER_METRICS)
    group = groups["Area engine"]
    assert group["call_views"] == 2
    assert group["harmful"] == 0
    for key in (
        "asm_stubs",
        "avoid_ub",
        "volatile",
        "dummy",
        "blocks",
        "casts",
        "gotos",
        "comma",
        "magic",
        "externs",
    ):
        assert group[key] == 1, key
    assert quality.ledger_text(rows) == quality.ledger_text(
        quality.scan(dict(reversed(files.items())))
    )


def test_ledger_rejects_growth_even_after_a_decrease_elsewhere() -> None:
    old = {"Area": {"gotos": 1}, "Menu": {"gotos": 2}}
    new = {"Area": {"gotos": 2}, "Menu": {"gotos": 1}}
    assert quality.ledger_rises(old, new) == ["Area: gotos 1 -> 2"]
    assert not quality.ledger_rises(old, {"Area": {"gotos": 1}})


def test_freshness_rejects_a_stale_ledger_or_debt_table() -> None:
    document = f"{quality.TABLE_BEGIN}\n{quality.TABLE_END}\n"
    rows: dict[str, dict[str, int]] = {}
    current = quality.markdown_document(document, rows)
    assert quality.freshness_problems(quality.ledger_text(rows), current, rows) == []
    assert quality.freshness_problems("stale\n", current, rows) == [
        "config/kept/workarounds.tsv: stale; regenerate with tools/checks/quality.py --ledger > config/kept/workarounds.tsv"
    ]
    assert quality.freshness_problems(quality.ledger_text(rows), document, rows) == [
        "docs/subsystems.md: stale; run tools/checks/quality.py --markdown --update"
    ]
    assert quality.freshness_problems("", "", rows) == [
        "config/kept/workarounds.tsv: stale; regenerate with tools/checks/quality.py --ledger > config/kept/workarounds.tsv",
        "docs/subsystems.md: stale; run tools/checks/quality.py --markdown --update",
    ]
