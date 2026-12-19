from __future__ import annotations

import sys
from pathlib import Path

import pytest

from checks import mod_hooks

SOURCE = """\
void Item_Add(s32 value);
#define GIVE_ITEM(x) Item_Add(x)
void Reward(void) {
    // Item_Add(ignored);
    Item_Add(HOOK_VALUE(HOOK_REWARD_ITEM_COUNT, 1));
}
void Declared(void);
void Pay(void) {
    Party_AddZenny(10);
}
void Write(void) {
    g_SaveData.zenny = 5;
}
s32 Item_Add(s32 value) {
    return value;
}
"""
DOC = """\
# Hooks

## Inventory

| Site | Call | Classification | Hook |
| --- | --- | --- | --- |
| `src/a.c:GIVE_ITEM:2` | `Item_Add` | not a reward: macro | — |
| `src/a.c:Reward:5` | `Item_Add` | reward (test): item | `HOOK_REWARD_ITEM_COUNT` |
| `src/a.c:Pay:9` | `Party_AddZenny` | not a reward: sale | — |
| `src/a.c:Write:12` | `g_SaveData.zenny` | not a reward: write | — |
"""


def setup_tree(
    tmp_path: Path,
    monkeypatch: pytest.MonkeyPatch,
    source: str = SOURCE,
    doc: str = DOC,
) -> None:
    source_path = tmp_path / "src/a.c"
    source_path.parent.mkdir(parents=True)
    source_path.write_text(source, encoding="utf-8")
    (tmp_path / "include").mkdir()
    doc_path = tmp_path / "docs/mod-hooks.md"
    doc_path.parent.mkdir(parents=True)
    doc_path.write_text(doc, encoding="utf-8")
    monkeypatch.setattr(mod_hooks, "ROOT", tmp_path)
    monkeypatch.setattr(mod_hooks, "DOC", doc_path)
    monkeypatch.setattr(sys, "argv", ["mod_hooks.py"])


def test_sites_finds_calls_macros_and_zenny_writes(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    setup_tree(tmp_path, monkeypatch)

    assert mod_hooks.sites() == [
        ("src/a.c", "GIVE_ITEM", 2, "Item_Add", "Item_Add(x)"),
        (
            "src/a.c",
            "Reward",
            5,
            "Item_Add",
            "Item_Add(HOOK_VALUE(HOOK_REWARD_ITEM_COUNT, 1))",
        ),
        ("src/a.c", "Pay", 9, "Party_AddZenny", "Party_AddZenny(10)"),
        ("src/a.c", "Write", 12, "g_SaveData.zenny", "g_SaveData.zenny = 5;"),
    ]


def test_main_accepts_a_matching_inventory(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch, capsys
) -> None:
    setup_tree(tmp_path, monkeypatch)

    assert mod_hooks.main() == 0
    assert capsys.readouterr().out == "mod-hooks: 4 sites listed\n"


def test_main_rejects_a_missing_inventory_row(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch, capsys
) -> None:
    setup_tree(tmp_path, monkeypatch)
    doc = mod_hooks.DOC.read_text(encoding="utf-8")
    mod_hooks.DOC.write_text(
        "\n".join(line for line in doc.splitlines() if "`src/a.c:Pay:9`" not in line)
        + "\n",
        encoding="utf-8",
    )

    assert mod_hooks.main() == 1
    assert (
        "src/a.c: Pay has 1 Party_AddZenny site(s), docs/mod-hooks.md lists 0"
        in capsys.readouterr().err
    )


def test_main_rejects_a_reward_call_without_its_hook_tag(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch, capsys
) -> None:
    setup_tree(
        tmp_path,
        monkeypatch,
        source=SOURCE.replace(
            "Item_Add(HOOK_VALUE(HOOK_REWARD_ITEM_COUNT, 1))", "Item_Add(1)"
        ),
    )

    assert mod_hooks.main() == 1
    assert (
        "src/a.c:5: Reward is a reward site but its Item_Add call has no "
        "HOOK_VALUE reward tag" in capsys.readouterr().err
    )
