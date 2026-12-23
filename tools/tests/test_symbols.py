from __future__ import annotations

from pathlib import Path

import pytest
from fixture import put_symbols

from bof3.link import symbols
from bof3.link.symbols import LinkError, Scan


def table(tmp_path: Path, body: str) -> Path:
    (tmp_path / "config/exe/a").mkdir(parents=True)
    (tmp_path / "config/exe/a/splat.yaml").write_text("name: a\n")
    put_symbols(tmp_path, body)
    return tmp_path


@pytest.mark.parametrize(
    "body, fix",
    [
        (
            '["exe/a"]\nA = { addr = 0x10, size = 0x10 }\nB = { addr = 0x14 }\n',
            "overlaps A",
        ),
        ('["exe/b"]\nA = { addr = 0x10 }\n', "names no target"),
    ],
)
def test_a_bad_row_names_the_row_and_the_fix(
    tmp_path: Path, body: str, fix: str
) -> None:
    with pytest.raises(LinkError, match=fix):
        symbols.load(table(tmp_path, body))


def maps(tmp_path: Path, **files: str) -> list[str]:
    (tmp_path / "build/symbols").mkdir(parents=True)
    for name, text in files.items():
        (tmp_path / f"build/symbols/{name}.link").write_text(text)
    return [f"build/symbols/{name}.link" for name in files]


def scan(*needed: str) -> Scan:
    return Scan(frozenset(), {name: "x.o" for name in needed})


def test_resolve_fails_for_an_unknown_name_and_for_two_addresses(
    tmp_path: Path,
) -> None:
    listed = maps(tmp_path, **{"exe+a": "g_Two 0x10\n", "exe+b": "g_Two 0x20\n"})
    with pytest.raises(LinkError, match=r"g_Two .* 2 addresses"):
        symbols.resolve(tmp_path, "exe/a", listed, scan("g_Two"), frozenset(), {})
    with pytest.raises(LinkError, match="g_Nope .* no address"):
        symbols.resolve(tmp_path, "exe/a", listed, scan("g_Nope"), frozenset(), {})


def test_a_draft_takes_the_image_own_row_when_a_resident_image_shares_the_name(
    tmp_path: Path,
) -> None:
    listed = maps(tmp_path, **{"exe+a": "g_Two 0x10\n", "exe+b": "g_Two 0x20\n"})
    found = symbols.resolve(
        tmp_path, "exe/a", listed, scan("g_Two"), frozenset(), {}, partial=True
    )
    assert found == {"g_Two": 0x10}


def test_own_rows_are_proven_against_the_linked_address(tmp_path: Path) -> None:
    (tmp_path / "build/symbols").mkdir(parents=True)
    (tmp_path / "build/symbols/exe+a.link").write_text(
        "g_One 0x80100000\ng_Two 0x80100004\n"
    )
    maps = ["build/symbols/exe+a.link"]
    lines = symbols.own_checks(tmp_path, "exe/a", maps, frozenset({"g_One", "g_Other"}))
    assert len(lines) == 1
    assert lines[0].startswith("ASSERT(g_One == 0x80100000,")
    linked = tmp_path / "a.map"
    linked.write_text(
        " .text          0x80100000        0x10 src+a.c.o\n"
        "                0x80100000                g_One\n"
        "                0x80100008                g_Two\n"
    )
    [message] = symbols.explain(tmp_path, "exe/a", linked)
    assert "g_Two" in message
    assert "0x80100004" in message
    assert "0x80100008" in message


def test_merge_driver_unions_rows_in_address_order(tmp_path) -> None:
    from build import merge_symbols

    def write(name: str, *rows: str) -> str:
        path = tmp_path / name
        path.write_text('["a/00"]\n' + "".join(f"{row}\n" for row in rows))
        return str(path)

    one, two, three = (
        f"{n} = {{ addr = 0x{a} }}"
        for n, a in (("One", "10"), ("Two", "20"), ("Three", "30"))
    )
    base = write("base", one)
    ours = write("ours", one, three)
    assert merge_symbols.main(base, ours, write("theirs", one, two)) == 0
    assert (tmp_path / "ours").read_text() == f'["a/00"]\n{one}\n{two}\n{three}\n'


def test_symtab_add_and_update_row_keep_address_and_key_order() -> None:
    from bof3.symbols import symtab

    text = "\n".join(
        [
            '["exe/a"]',
            'A = { addr = 0x00000010, alias = true, source = "a view" }',
            "C = { addr = 0x30 }",
            "",
            '["exe/c"]',
            "Z = { addr = 0x1 }",
            "",
        ]
    )
    row = symtab.format_row("B", 0x20, type="func", size=8, source="seen at x")
    out = symtab.add_row(text, "exe/a", "B", row, 0x20).split("\n")
    assert [line[:1] for line in out[1:4]] == ["A", "B", "C"]
    updated = symtab.update_row(text, "exe/a", "A", type="u16", size=4, field=None)
    assert updated is not None
    assert (
        updated.split("\n")[1]
        == 'A = { addr = 0x00000010, type = "u16", size = 0x4, alias = true, source = "a view" }'
    )
    assert symtab.update_row(text, "exe/a", "Z", size=4) is None


def test_link_symbols_build_all_skips_unchanged_targets(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    from build import link_symbols

    root = tmp_path / "root"
    build = tmp_path / "build"
    root.mkdir()
    build.mkdir()
    stamps = {"a": "stamp-a", "b": "stamp-b"}
    calls: list[str] = []

    def fake_job(job):
        target = job[2]
        calls.append(target)
        return target, stamps[target], f"script {target}\n"

    class SequentialPool:
        def __init__(self, *args, **kwargs):
            pass

        def __enter__(self):
            return self

        def __exit__(self, *args):
            pass

        def map(self, function, items, chunksize=1):
            return [function(item) for item in items]

    monkeypatch.setattr(
        link_symbols, "_stamp", lambda _root, _build, target: stamps[target]
    )
    monkeypatch.setattr(link_symbols, "_job", fake_job)
    monkeypatch.setattr("concurrent.futures.ProcessPoolExecutor", SequentialPool)
    assert link_symbols.build_all(root, build, ["a", "b"]) == 0
    assert calls == ["a", "b"]
    assert (build / "a.syms.ld").read_text() == "script a\n"
    assert (build / "b.syms.ld").read_text() == "script b\n"
    assert link_symbols.build_all(root, build, ["a", "b"]) == 0
    assert calls == ["a", "b"]
    stamps["a"] = "stamp-a2"
    assert link_symbols.build_all(root, build, ["a", "b"]) == 0
    assert calls == ["a", "b", "a"]


def test_overlaps_reports_real_overlap_behind_covering_alias() -> None:
    from bof3.symbols import Entry, overlaps

    entries = [
        Entry("g_First", 0x80100000, size=0x20),
        Entry("g_Alias", 0x80100000, size=0x40, alias=True),
        Entry("g_Second", 0x80100010, size=0x10),
    ]
    problems = overlaps("exe/a", entries)
    assert len(problems) == 1
    assert "g_Second" in problems[0]
    assert "g_First" in problems[0]
