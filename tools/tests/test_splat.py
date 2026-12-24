"""Tests for Splat layout rewriting, input digests, and split draft row classification."""

from __future__ import annotations

import json
from pathlib import Path

from fixture import put_symbols

from bof3.resolve.ids import TargetId
from bof3.resolve.layout import outside_sources
from bof3.resolve.manifests import TargetManifest
from build import split
from harness.splat import _from_common_folder, splat_input_digest

SPLAT = "sha1: 00\nsymbol_owners:\n  - exe/other\nsegments: []\n"


def test_rows_of_an_image_with_outside_files_name_them_from_the_common_folder(
    tmp_path: Path,
) -> None:
    (tmp_path / "src/engine/slus").mkdir(parents=True)
    (tmp_path / "src/engine/slus/data_80149800.c").write_text("")
    rows = (
        "      - [0x0, c, ../sound/SND_Init]\n"
        "      - [0x4, c, func_80000004]\n"
        "      - [0x8, .rodata, func_80000004]\n"
        "      - [0xC, .rodata, data_80149800]\n"
        "      - [0x10, .data, D_80000010]\n"
        "      - [0x14, lib, toolchains/psyq/3.7/libspu/s_gks]\n"
    )
    document = {
        "options": {"src_path": "src/engine/slus"},
        "segments": [{"subsegments": [["0x0", "c", "../sound/SND_Init"]]}],
    }
    options = {"src_path": "src/engine/slus"}
    out = _from_common_folder(tmp_path, document, rows, options)
    assert options["src_path"] == "src/engine"
    assert out.splitlines() == [
        "      - [0x0, c, sound/SND_Init]",
        "      - [0x4, c, slus/func_80000004]",
        "      - [0x8, .rodata, slus/func_80000004]",
        "      - [0xC, .rodata, slus/data_80149800]",
        "      - [0x10, .data, D_80000010]",
        "      - [0x14, lib, toolchains/psyq/3.7/libspu/s_gks]",
    ]


def test_rows_named_by_their_path_from_src_resolve_like_relative_rows(
    tmp_path: Path,
) -> None:
    (tmp_path / "src/engine/slus").mkdir(parents=True)
    rows = (
        "      - [0x0, c, engine/sound/SND_Init]\n"
        "      - [0x4, .rodata, engine/sound/SND_Init]\n"
        "      - [0x6, .data, engine/sound/SND_Init]\n"
        "      - [0x8, c, func_80000008]\n"
    )
    document = {
        "options": {"src_path": "src/engine/slus"},
        "segments": [{"subsegments": [["0x0", "c", "engine/sound/SND_Init"]]}],
    }
    options = {"src_path": "src/engine/slus"}
    out = _from_common_folder(tmp_path, document, rows, options)
    assert options["src_path"] == "src/engine"
    assert out.splitlines() == [
        "      - [0x0, c, sound/SND_Init]",
        "      - [0x4, .rodata, sound/SND_Init]",
        "      - [0x6, .data, sound/SND_Init]",
        "      - [0x8, c, slus/func_80000008]",
    ]
    assert outside_sources(document | {"options": {"src_path": "src/engine/slus"}}) == (
        "src/engine/sound/SND_Init.c",
    )


def _stamp_repo(tmp_path: Path, a: str, b: str) -> Path:
    for target in ("a", "b", "other"):
        (tmp_path / "config/exe" / target).mkdir(parents=True, exist_ok=True)
        (tmp_path / "config/exe" / target / "splat.yaml").write_text(SPLAT)
    put_symbols(tmp_path, f'["exe/a"]\n{a}\n["exe/b"]\n{b}\n["exe/other"]\n')
    return tmp_path


def test_splat_digest_tracks_own_rows_and_layout_segments(tmp_path: Path) -> None:
    row = 'F = {{ addr = 0x10, type = "func", source = "{}" }}\n'
    root = _stamp_repo(tmp_path, row.format("x"), row.format("x"))
    before_a = splat_input_digest(root, "exe/a")
    before_b = splat_input_digest(root, "exe/b")
    _stamp_repo(tmp_path, row.format("x").replace("F =", "G ="), row.format("x"))
    assert splat_input_digest(root, "exe/a") != before_a
    assert splat_input_digest(root, "exe/b") == before_b

    before_seg = splat_input_digest(root, "exe/a")
    (root / "config/exe/a/splat.yaml").write_text(
        SPLAT.replace("segments: []", "segments: [[0, bin, x]]")
    )
    assert splat_input_digest(root, "exe/a") != before_seg


def test_draft_rows_name_only_sources_with_a_draft_function(tmp_path: Path) -> None:
    (tmp_path / "src/a").mkdir(parents=True)
    (tmp_path / "src/a/draft.c").write_text(
        "NON_MATCHING void f(void) {}\n", encoding="utf-8"
    )
    (tmp_path / "src/a/plain.c").write_text(
        "void g(void) {}\n// NON_MATCHING in a comment\n", encoding="utf-8"
    )
    rows = [
        "c\tn1\tsrc/a/draft.c\tasm/a",
        "c\tn2\tsrc/a/plain.c\tasm/a",
        "s\tn3\tasm/x.s",
        "b\tn4\tbin/x.bin",
    ]
    result = split.draft_rows(tmp_path, rows)
    assert len(result) == 1
    d, name, source, asm_dir = result[0].split("\t")
    assert (d, source, asm_dir) == ("d", "src/a/draft.c", "asm/a")
    assert name != "n1" and name.endswith(".o")


def _put(root: Path, rel: str, text: str) -> Path:
    path = root / rel
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text, encoding="utf-8")
    return path


def _cache_repo(tmp_path: Path) -> tuple[Path, TargetManifest]:
    """A minimal tree with two targets; ``exe/a`` links against no other target."""
    for target in ("a", "b"):
        _put(
            tmp_path,
            f"config/exe/{target}/splat.yaml",
            f"sha1: 00\nsymbol_owners:\n  - exe/{target}\nsegments: []\n",
        )
        _put(tmp_path, f"config/symbols/exe+{target}.toml", f'["exe/{target}"]\n')
        _put(tmp_path, f"build/symbols/exe+{target}.splat", "A = 0x80010000;\n")
        _put(tmp_path, f"build/symbols/exe+{target}.link", "A 0x80010000\n")
    _put(tmp_path, "config/link.toml", "resident = []\n")
    _put(tmp_path, "build/asm/exe/a/linker.ld", "LINKER\n")
    _put(tmp_path, "build/asm/exe/a/.splat.stamp", "stamp\n")
    _put(tmp_path, "build/bin/exe/a.bin", "payload-a\n")
    _put(tmp_path, "build/disc/SLUS_004.22", "disc-a\n")
    _put(tmp_path, "src/test/a.c", "void a(void) {}\n")
    manifest = TargetManifest(
        id=TargetId("exe/a", "exe/a"),
        disc_id="SLUS_004.22",
        type="executable",
        source_dir="src/test",
        binary="build/bin/exe/a.bin",
        splat="config/exe/a/splat.yaml",
        load_address=0x80010000,
    )
    return tmp_path, manifest


def _key(root: Path, manifest: TargetManifest, extra: tuple[str, ...] = ()) -> str:
    return split._target_key(root, "exe/a", manifest, "global", split._Digests(), extra)


def _changed(root: Path, rel: str, text: str) -> str:
    """Overwrite ``rel`` with ``text`` and return its previous content."""
    path = root / rel
    previous = path.read_text(encoding="utf-8")
    path.write_text(text, encoding="utf-8")
    return previous


def test_cache_key_tracks_own_symbol_file_only(tmp_path: Path) -> None:
    root, manifest = _cache_repo(tmp_path)
    before = _key(root, manifest)
    assert _key(root, manifest) == before
    previous = _changed(root, "config/symbols/exe+b.toml", '["exe/b"]\nB = {}\n')
    assert _key(root, manifest) == before  # another target's table is not an input
    (root / "config/symbols/exe+b.toml").write_text(previous, encoding="utf-8")
    previous = _changed(root, "config/symbols/exe+a.toml", '["exe/a"]\nA = {}\n')
    assert _key(root, manifest) != before
    (root / "config/symbols/exe+a.toml").write_text(previous, encoding="utf-8")
    assert _key(root, manifest) == before


def test_cache_key_tracks_layout_linker_payload_disc_source_and_extra(
    tmp_path: Path,
) -> None:
    root, manifest = _cache_repo(tmp_path)
    _put(root, "src/other/part.inc.c", "/* included */\n")
    before = _key(root, manifest, ("src/other/part.inc.c",))
    for rel, text in (
        (
            "config/exe/a/splat.yaml",
            "sha1: 00\n# a comment is still a new layout file\n",
        ),
        ("build/asm/exe/a/linker.ld", "LINKER CHANGED\n"),
        ("build/bin/exe/a.bin", "payload-b\n"),
        ("build/disc/SLUS_004.22", "disc-b\n"),
        ("src/test/a.c", "void a(void) {}\n/* changed */\n"),
        ("src/other/part.inc.c", "/* changed */\n"),
    ):
        previous = _changed(root, rel, text)
        assert _key(root, manifest, ("src/other/part.inc.c",)) != before, rel
        (root / rel).write_text(previous, encoding="utf-8")
        assert _key(root, manifest, ("src/other/part.inc.c",)) == before, rel


def test_disc_rel_names_the_file_a_missing_binary_is_derived_from() -> None:
    executable = TargetManifest(
        id=TargetId("exe/slus_004_22", "SLUS_004.22"),
        disc_id="SLUS_004.22",
        type="executable",
        source_dir="src/engine/slus",
        binary="build/bin/exe/slus_004_22.bin",
        splat="config/exe/slus_004_22/splat.yaml",
        load_address=0x80096800,
    )
    emi = TargetManifest(
        id=TargetId("emi/battle/battle/03", "BIN/BATTLE/BATTLE.EMI#3"),
        disc_id="BIN/BATTLE/BATTLE.EMI#3",
        type="emi",
        source_dir="src/overlays/battle/battle/03",
        binary="build/bin/emi/battle/battle/03.bin",
        splat="config/emi/battle/battle/03/splat.yaml",
        load_address=0x801D0C00,
    )
    assert split._disc_rel(executable) == "build/disc/SLUS_004.22"
    assert split._disc_rel(emi) == "build/disc/BIN/BATTLE/BATTLE/3.bin"


def test_load_cache_rejects_missing_corrupt_and_foreign_files(tmp_path: Path) -> None:
    cache = tmp_path / split.CACHE_PATH
    assert split._load_cache(tmp_path) is None
    cache.parent.mkdir(parents=True)
    cache.write_text("{ not json", encoding="utf-8")
    assert split._load_cache(tmp_path) is None
    cache.write_text(
        json.dumps({"format": split.CACHE_FORMAT + 999, "targets": {}}),
        encoding="utf-8",
    )
    assert split._load_cache(tmp_path) is None
    cache.write_text(
        json.dumps({"format": split.CACHE_FORMAT, "targets": {}}), encoding="utf-8"
    )
    assert split._load_cache(tmp_path) == {"format": split.CACHE_FORMAT, "targets": {}}


def test_global_key_tracks_tool_and_header_edits(tmp_path: Path) -> None:
    _put(tmp_path, "tools/harness/tool.py", "X = 1\n")
    _put(tmp_path, "include/thing.h", "/* one */\n")
    before = split._global_key(tmp_path, split._Digests())
    assert split._global_key(tmp_path, split._Digests()) == before
    previous = _changed(tmp_path, "tools/harness/tool.py", "X = 2\n")
    assert split._global_key(tmp_path, split._Digests()) != before
    (tmp_path / "tools/harness/tool.py").write_text(previous, encoding="utf-8")
    assert split._global_key(tmp_path, split._Digests()) == before
    _changed(tmp_path, "include/thing.h", "/* two */\n")
    assert split._global_key(tmp_path, split._Digests()) != before


def test_outputs_match_detects_tampering_and_unsafe_paths(tmp_path: Path) -> None:
    _put(tmp_path, "build/ld/exe+a.ld", "script\n")
    digests = split._Digests()
    outputs = {"build/ld/exe+a.ld": digests.get(tmp_path, "build/ld/exe+a.ld")}
    assert split._outputs_match(tmp_path, outputs, digests)
    _put(tmp_path, "build/ld/exe+a.ld", "tampered\n")
    assert not split._outputs_match(tmp_path, outputs, split._Digests())
    assert not split._outputs_match(tmp_path, {"../outside": "00"}, split._Digests())
    assert not split._outputs_match(tmp_path, ["build/ld/exe+a.ld"], split._Digests())


def test_cached_done_rejects_malformed_entries() -> None:
    good = {
        "key": "abc",
        "rows": ["target\texe/a"],
        "sources": [],
        "inputs": [],
        "outputs": {},
    }
    assert split._cached_done(good) is not None
    assert split._cached_done({**good, "inputs": ["../evil"]}) is None
    assert split._cached_done({**good, "rows": [1]}) is None
    assert split._cached_done({"rows": []}) is None
    assert split._cached_done("nope") is None


def test_extra_inputs_record_uncovered_includes_but_not_headers(tmp_path: Path) -> None:
    root, manifest = _cache_repo(tmp_path)
    _put(root, "src/other/part.inc.c", "/* included */\n")
    _put(root, "src/test/a.h", "/* header */\n")
    _changed(
        root,
        "src/test/a.c",
        '#include "../other/part.inc.c"\n#include "a.h"\nvoid a(void) {}\n',
    )
    rows = ("c\tobj\tsrc/test/a.c\tbuild/asm/exe/a",)
    extra = split._extra_inputs(root, manifest, rows)
    assert "src/other/part.inc.c" in extra
    assert "src/test/a.h" not in extra  # headers are in the global key
    assert "src/test/a.c" not in extra  # the folder listing already fingerprints it
