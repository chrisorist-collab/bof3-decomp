"""Tests for tools/harness/cc.py (hand-asm selection, compile cache keys/hits, lock cleanup)."""

from __future__ import annotations

import os
from pathlib import Path

import pytest

from bof3.resolve.ids import asm_dir
from harness import cc

NEEDS_PSX_GCC = pytest.mark.skipif(
    not os.path.isfile(cc.GCC),
    reason="the GCC 2.7.2 PSX toolchain is not installed",
)


def test_authored_assembly_selects_the_hand_folder(tmp_path: Path) -> None:
    hand = tmp_path / "asm/exe/slus_004_22/hand"
    hand.mkdir(parents=True)
    (hand / "a.s").write_text("")
    assert (
        asm_dir(tmp_path / "src/engine/slus/a.c", tmp_path)
        == "asm/exe/slus_004_22/hand"
    )
    assert (
        asm_dir(tmp_path / "src/engine/slus/b.c", tmp_path)
        == "build/asm/exe/slus_004_22"
    )


def _key(tmp_path: Path, *flags: str) -> str | None:
    plan = cc.parse([*flags, "-c", str(tmp_path / "a.c"), "-o", str(tmp_path / "a.o")])
    env = dict(os.environ, GCC_EXEC_PREFIX=cc.GCC_DIR + "/", COMPILER_PATH=cc.GCC_DIR)
    return cc.cache_key(plan, cc.gcc_arguments(plan), env)


@pytest.mark.slow
@NEEDS_PSX_GCC
def test_a_changed_flag_or_header_changes_the_key(tmp_path: Path) -> None:
    (tmp_path / "a.c").write_text('#include "a.h"\nint f(void) { return N; }\n')
    (tmp_path / "a.h").write_text("#define N 1\n")
    first = _key(tmp_path, "-O2")
    assert first and _key(tmp_path, "-O2") == first
    assert _key(tmp_path, "-O1") != first
    assert _key(tmp_path, "-O2", "-DX") != first
    (tmp_path / "a.h").write_text("#define N 2\n")
    assert _key(tmp_path, "-O2") != first


@pytest.mark.slow
@NEEDS_PSX_GCC
def test_a_hit_copies_the_object_and_rewrites_the_depfile(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    monkeypatch.setattr(cc, "CACHE_DIR", str(tmp_path / "cache"))
    monkeypatch.delenv("BOF3_CC_CACHE", raising=False)
    (tmp_path / "a.c").write_text("int f(void) { return 1; }\n")
    args = ["-O2", "-gcoff", "-MMD", "-MP", "-MF", "a.d", "-c", str(tmp_path / "a.c")]
    out = []
    for name in ("cold", "warm"):
        monkeypatch.chdir(tmp_path)
        assert cc.main(["--build-dir", str(tmp_path / name), *args, "-o", "a.o"]) == 0
        out.append(tmp_path / name)
    obj = (out[0] / "a.o").read_bytes()
    assert obj == (out[1] / "a.o").read_bytes()
    assert os.fsencode(cc.ROOT) not in obj
    assert len(list((tmp_path / "cache").glob("*/*.obj"))) == 1
    assert (out[1] / "a.d").read_text().startswith("a.o:")


@pytest.mark.parametrize("status", [0, 1])
def test_a_finished_compile_leaves_no_lock(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch, status: int
) -> None:
    cache = tmp_path / "cache"
    monkeypatch.setattr(cc, "CACHE_DIR", str(cache))
    monkeypatch.delenv("BOF3_CC_CACHE", raising=False)
    output = tmp_path / "a.o"

    def compile_one(plan, gcc_args, env, tmp):
        output.write_bytes(b"object")
        return status, []

    monkeypatch.setattr(cc, "cache_key", lambda *_: "ab" + "0" * 38)
    monkeypatch.setattr(cc, "tool_hashes", lambda: ["tools"])
    monkeypatch.setattr(cc, "compile_one", compile_one)
    monkeypatch.setattr(cc, "PRUNE_ONE_IN", 10**9)
    plan = {
        "version": "2.56",
        "div": False,
        "source": str(tmp_path / "a.c"),
        "as": [],
        "output": str(output),
        "depfile": None,
    }
    assert cc.cached_compile(plan, [], {}, str(tmp_path), None) == status
    assert not list(cache.glob("*/*.lock"))
    assert len(list(cache.glob("*/*.obj"))) == (status == 0)


def test_tool_hashes_cover_the_wrapper_imports(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    monkeypatch.setattr(cc, "CACHE_DIR", str(tmp_path / "cache"))
    hashed: list[Path] = []
    monkeypatch.setattr(
        cc, "file_hash", lambda path: hashed.append(Path(path).resolve()) or "hash"
    )
    cc.tool_hashes()
    tools = Path(cc.__file__).resolve().parents[1]
    for rel in (
        "harness/__init__.py",
        "harness/dmpsx.py",
        "bof3/__init__.py",
        "bof3/resolve/__init__.py",
        "bof3/resolve/ids.py",
    ):
        assert tools / rel in hashed


def test_tool_hashes_reuse_unchanged_files(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    monkeypatch.setattr(cc, "CACHE_DIR", str(tmp_path / "cache"))
    tool = tmp_path / "maspsx.py"
    tool.write_text("version 1\n")
    monkeypatch.setattr(cc, "MASPSX", str(tool))
    first = cc.tool_hashes()
    second = cc.tool_hashes()
    assert second == first
    assert (tmp_path / "cache" / ".tools.json").is_file()
    tool.write_text("version 2\n")
    changed = cc.tool_hashes()
    assert changed != first
    assert len(changed) == len(first)


def test_stats_does_not_require_an_existing_cache(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    cache = tmp_path / "missing"
    monkeypatch.setattr(cc, "CACHE_DIR", str(cache))
    assert cc.stats() == f"0 entries, 0 bytes, 0 keys, 0 inodes in {cache}"
    assert not cache.exists()


def test_direct_mode_skips_preprocessing_when_inputs_are_unchanged(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    cache = tmp_path / "cache"
    source_dir = tmp_path / "src"
    out_dir = tmp_path / "out"
    source_dir.mkdir()
    out_dir.mkdir()
    source = source_dir / "a.c"
    header = source_dir / "a.h"
    source.write_text('#include "a.h"\nint f(void) { return N; }\n')
    header.write_text("#define N 1\n")
    output = out_dir / "a.o"
    calls = {"key": 0, "compile": 0}

    def fake_key(plan, gcc_args, env, tools=None, watch=None):
        calls["key"] += 1
        return f"{calls['key']:040x}"

    def fake_compile(plan, gcc_args, env, tmp):
        calls["compile"] += 1
        Path(plan["output"]).write_bytes(b"object")
        return 0, [str(source), str(header)]

    monkeypatch.setattr(cc, "CACHE_DIR", str(cache))
    monkeypatch.setattr(cc, "tool_hashes", lambda: ["tools"])
    monkeypatch.setattr(cc, "cache_key", fake_key)
    monkeypatch.setattr(cc, "compile_one", fake_compile)
    monkeypatch.setattr(cc, "PRUNE_ONE_IN", 10**9)
    monkeypatch.delenv("BOF3_CC_CACHE", raising=False)
    plan = {
        "source": str(source),
        "gcc": [f"-I{source_dir}"],
        "as": [],
        "version": "2.56",
        "div": False,
        "output": str(output),
        "depfile": None,
    }
    args = plan["gcc"]
    assert cc.cached_compile(plan, args, {}, str(tmp_path), None) == 0
    assert calls == {"key": 1, "compile": 1}
    assert cc.cached_compile(plan, args, {}, str(tmp_path), None) == 0
    assert calls == {"key": 1, "compile": 1}
    header.write_text("#define N 2\n")
    assert cc.cached_compile(plan, args, {}, str(tmp_path), None) == 0
    assert calls == {"key": 2, "compile": 2}
    (source_dir / "new.h").write_text("\n")
    assert cc.cached_compile(plan, args, {}, str(tmp_path), None) == 0
    assert calls == {"key": 3, "compile": 3}


def test_direct_mode_refreshes_watch_after_an_object_cache_hit(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    cache = tmp_path / "cache"
    source_dir = tmp_path / "src"
    out_dir = tmp_path / "out"
    source_dir.mkdir()
    out_dir.mkdir()
    source = source_dir / "a.c"
    header = source_dir / "a.h"
    source.write_text('#include "a.h"\nint f(void) { return 1; }\n')
    header.write_text("\n")
    output = out_dir / "a.o"
    calls = {"key": 0, "compile": 0}

    def fake_key(plan, gcc_args, env, tools=None, watch=None):
        calls["key"] += 1
        return "cd" + "0" * 38

    def fake_compile(plan, gcc_args, env, tmp):
        calls["compile"] += 1
        Path(plan["output"]).write_bytes(b"object")
        return 0, [str(source), str(header)]

    monkeypatch.setattr(cc, "CACHE_DIR", str(cache))
    monkeypatch.setattr(cc, "tool_hashes", lambda: ["tools"])
    monkeypatch.setattr(cc, "cache_key", fake_key)
    monkeypatch.setattr(cc, "compile_one", fake_compile)
    monkeypatch.setattr(cc, "PRUNE_ONE_IN", 10**9)
    monkeypatch.delenv("BOF3_CC_CACHE", raising=False)
    plan = {
        "source": str(source),
        "gcc": [f"-I{source_dir}"],
        "as": [],
        "version": "2.56",
        "div": False,
        "output": str(output),
        "depfile": None,
    }
    args = plan["gcc"]
    assert cc.cached_compile(plan, args, {}, str(tmp_path), None) == 0
    source.touch()
    assert cc.cached_compile(plan, args, {}, str(tmp_path), None) == 0
    assert calls == {"key": 2, "compile": 1}
    assert cc.cached_compile(plan, args, {}, str(tmp_path), None) == 0
    assert calls == {"key": 2, "compile": 1}


def test_stats_and_prune_cover_check_cache_folders(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    cache = tmp_path / "cache"
    for name in cc.KEY_SUBDIRS:
        folder = cache / name
        folder.mkdir(parents=True)
        (folder / ("a" * 40)).write_text("key")
    legacy = cache / "plain"
    legacy.mkdir()
    (legacy / "stray").write_text("legacy")
    monkeypatch.setattr(cc, "CACHE_DIR", str(cache))
    assert f"0 entries, 0 bytes, {len(cc.KEY_SUBDIRS)} keys" in cc.stats()
    for name in cc.KEY_SUBDIRS:
        (cache / name / "stray").write_text("stray")
    assert f"removed {len(cc.KEY_SUBDIRS)} stray files and 0 entries" in cc.prune()
    for name in cc.KEY_SUBDIRS:
        folder = cache / name
        assert not (folder / "stray").exists()
        assert (folder / ("a" * 40)).is_file()
    assert (legacy / "stray").is_file()
