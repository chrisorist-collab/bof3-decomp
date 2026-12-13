"""Tests for tools/checks/include_layers.py."""

from __future__ import annotations

from pathlib import Path

from checks import include_layers

SAMPLE_CONFIG = """\
[layers]
"types.h" = 1
"common" = 2
"platform" = 2
"sys" = 3
"game" = 5

[format]
headers = ["include/sys/emi.h", "include/sys/str.h"]
allowed_includes = ["types.h"]
"""


def _setup(tmp_path: Path, files: dict[str, str]) -> tuple[Path, Path]:
    cfg = tmp_path / "config/include_layers.toml"
    cfg.parent.mkdir(parents=True, exist_ok=True)
    cfg.write_text(SAMPLE_CONFIG, encoding="utf-8")
    inc = tmp_path / "include"
    inc.mkdir(parents=True, exist_ok=True)
    (inc / "types.h").write_text("typedef unsigned int u32;\n", encoding="utf-8")
    for rel, content in files.items():
        path = inc / rel
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(content, encoding="utf-8")
    return inc, cfg


def test_valid_dag_and_pure_format_header_pass(tmp_path: Path) -> None:
    inc, cfg = _setup(
        tmp_path,
        {
            "common/util.h": '#include "types.h"\n',
            "sys/emi.h": (
                '#include "types.h"\n'
                "typedef struct EMIEntry { u32 size; } EMIEntry;\n"
                "ASSERT_SIZE(EMIEntry, 4);\n"
            ),
            "sys/str.h": '#include "sys/emi.h"\n',
            "game/state.h": '#include "sys/emi.h"\n#include "common/util.h"\n',
        },
    )
    assert include_layers.check_tree(inc, cfg) == []


def test_upward_and_same_layer_cross_folder_includes_fail(tmp_path: Path) -> None:
    inc, cfg = _setup(
        tmp_path,
        {
            "common/util.h": '#include "platform/mem.h"\n',
            "platform/mem.h": '#include "types.h"\n',
            "sys/cd.h": '#include "game/state.h"\n',
            "game/state.h": '#include "types.h"\n',
        },
    )
    problems = include_layers.check_tree(inc, cfg)
    assert len(problems) == 2
    assert any("common/util.h" in p and "platform/mem.h" in p for p in problems)
    assert any("sys/cd.h" in p and "game/state.h" in p for p in problems)


def test_unknown_layer_unit_fails(tmp_path: Path) -> None:
    inc, cfg = _setup(tmp_path, {"mystery/foo.h": '#include "types.h"\n'})
    problems = include_layers.check_tree(inc, cfg)
    assert len(problems) == 1
    assert "unknown include layer unit 'mystery'" in problems[0]


def test_format_header_rejects_extra_includes_externs_and_prototypes(
    tmp_path: Path,
) -> None:
    inc, cfg = _setup(
        tmp_path,
        {
            "common/util.h": '#include "types.h"\n',
            "sys/emi.h": (
                '#include "types.h"\n'
                '#include "common/util.h"\n'
                "extern u32 g_EmiState;\n"
                "void EMI_Init(void);\n"
            ),
        },
    )
    problems = include_layers.check_tree(inc, cfg)
    assert len(problems) == 3
    assert any("format header includes 'common/util.h'" in p for p in problems)
    assert any("declares extern state" in p for p in problems)
    assert any("declares function EMI_Init()" in p for p in problems)


def test_format_header_ignores_comments_and_typedefs(tmp_path: Path) -> None:
    inc, cfg = _setup(
        tmp_path,
        {
            "sys/emi.h": (
                '#include "types.h"\n'
                '/* extern u32 not_real; void NotAProto(void); #include "bad.h" */\n'
                "typedef void (*Callback)(void);\n"
                "ASSERT_SIZE(Callback, 4);\n"
            ),
        },
    )
    assert include_layers.check_tree(inc, cfg) == []
