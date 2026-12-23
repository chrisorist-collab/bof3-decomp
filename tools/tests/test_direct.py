"""Tests for the shared stat-keyed direct cache."""

from __future__ import annotations

from pathlib import Path

from harness import direct


def test_direct_cache_hits_and_invalidates_on_file_or_directory_change(
    tmp_path: Path, monkeypatch
) -> None:
    monkeypatch.setattr(direct, "CACHE_DIR", str(tmp_path / "cache"))
    root = tmp_path / "repo"
    root.mkdir()
    source = root / "a.c"
    header = root / "a.h"
    source.write_text('#include "a.h"\n')
    header.write_text("#define N 1\n")
    cache = direct.DirectCache(root, "check")
    key = cache.key(["flags", "a.c"])
    watch = direct.make_watch(root, "a.c", ["a.c", "a.h"], ["-I."])
    cache.store(key, {"needed": ["a"], "defined": ["b"]}, watch)
    assert cache.load(key) == {"needed": ["a"], "defined": ["b"]}
    header.write_text("#define N 2\n")
    assert cache.load(key) is None
    cache.store(key, {"ok": True}, watch)
    (root / "new.h").write_text("\n")
    assert cache.load(key) is None


def test_direct_cache_namespaces_are_independent(tmp_path: Path, monkeypatch) -> None:
    monkeypatch.setattr(direct, "CACHE_DIR", str(tmp_path / "cache"))
    root = tmp_path / "repo"
    root.mkdir()
    first = direct.DirectCache(root, "one")
    second = direct.DirectCache(root, "two")
    assert first.key(["a"]) != second.key(["a"])
    first.store(first.key(["a"]), "value", [])
    assert first.load(first.key(["a"])) == "value"
    assert second.load(first.key(["a"])) is None
