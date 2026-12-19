from __future__ import annotations

import subprocess
from pathlib import Path

import pytest
from fixture import put_symbols

from checks import addrs

TABLE = '["exe/slus_004_22"]\nBattle_Run = { addr = 0x801D0000 }\n'


def git(root: Path, *args: str) -> str:
    return subprocess.run(
        ["git", *args], cwd=root, capture_output=True, text=True, check=True
    ).stdout.strip()


def commit(root: Path, table: str, message: str = "x") -> str:
    put_symbols(root, table)
    git(root, "add", "config/symbols")
    git(
        root,
        "-c",
        "user.name=t",
        "-c",
        "user.email=t@t",
        "commit",
        "-q",
        "--allow-empty",
        "-m",
        message,
    )
    return git(root, "rev-parse", "HEAD")


def repo(tmp_path: Path) -> str:
    git(tmp_path, "init", "-q")
    return commit(tmp_path, TABLE)


def test_kept_address_passes_when_its_symbol_is_renamed(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch, capsys
) -> None:
    base = repo(tmp_path)
    head = commit(
        tmp_path,
        '["exe/slus_004_22"]\nBattle_RunRenamed = { addr = 0x801D0000 }\n',
    )
    monkeypatch.chdir(tmp_path)

    assert addrs.main(["addrs.py", base, head]) == 0
    assert (
        capsys.readouterr().out == f"check-addrs: all 1 addresses kept against {base}\n"
    )


def test_lost_address_reports_the_old_symbol_and_alias_fix(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch, capsys
) -> None:
    base = repo(tmp_path)
    head = commit(
        tmp_path,
        '["exe/slus_004_22"]\nBattle_Run = { addr = 0x801D0004 }\n',
    )
    monkeypatch.chdir(tmp_path)

    assert addrs.main(["addrs.py", base, head]) == 1
    out = capsys.readouterr().out
    assert (
        "exe/slus_004_22: 0x801D0000 (Battle_Run) has no row; "
        "keep it as an alias row naming its new member" in out
    )
    assert f"check-addrs: 1 address(es) lost against {base}" in out


def test_rows_added_after_the_branch_point_are_not_counted_as_lost(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    base = repo(tmp_path)
    git(tmp_path, "checkout", "-q", "-b", "ref")
    ref = commit(
        tmp_path,
        '["exe/slus_004_22"]\nBattle_Run = { addr = 0x801D0000 }\n'
        "Battle_Extra = { addr = 0x801D0010 }\n",
    )
    git(tmp_path, "checkout", "-q", "-b", "head", base)
    monkeypatch.chdir(tmp_path)

    assert addrs.main(["addrs.py", ref, "head"]) == 0
