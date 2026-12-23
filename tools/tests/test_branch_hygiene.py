"""Tests for tools/checks/branch_hygiene.py."""

from __future__ import annotations

import subprocess
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parents[1]
if str(TOOLS) not in sys.path:
    sys.path.insert(0, str(TOOLS))

from checks import branch_hygiene  # noqa: E402


def test_hook_guard_with_else_passes(tmp_path: Path) -> None:
    header = tmp_path / "include/hooks/sample.h"
    header.parent.mkdir(parents=True)
    header.write_text(
        "#if !HOOK_PROVIDER_ENABLED\n"
        "#define FOO(x) (x)\n"
        "#else\n"
        "#define FOO(x) HOOK_VALUE(HOOK_FOO, (x))\n"
        "#endif\n",
        encoding="utf-8",
    )
    assert branch_hygiene.check_tree(tmp_path) == []


def test_hook_guard_missing_else_fails(tmp_path: Path) -> None:
    header = tmp_path / "include/hooks/sample.h"
    header.parent.mkdir(parents=True)
    header.write_text(
        "#if HOOK_PROVIDER_ENABLED\n#define FOO(x) HOOK_VALUE(HOOK_FOO, (x))\n#endif\n",
        encoding="utf-8",
    )
    errors = branch_hygiene.check_tree(tmp_path)
    assert len(errors) == 1
    assert "missing #else fallback" in errors[0]


def test_hook_macro_without_include_fails(tmp_path: Path) -> None:
    src = tmp_path / "src/sample.c"
    src.parent.mkdir(parents=True)
    src.write_text("int f(int x) { return HOOK_VALUE(HOOK_X, x); }\n", encoding="utf-8")
    errors = branch_hygiene.check_tree(tmp_path)
    assert len(errors) == 1
    assert "without including a hooks/*.h header" in errors[0]


def test_hook_macro_with_include_or_comment_passes(tmp_path: Path) -> None:
    src_ok = tmp_path / "src/ok.c"
    src_ok.parent.mkdir(parents=True)
    src_ok.write_text(
        '#include "hooks/mods.h"\nint f(int x) { return HOOK_VALUE(HOOK_X, x); }\n',
        encoding="utf-8",
    )
    src_comment = tmp_path / "src/comment.c"
    src_comment.write_text(
        "/* mentions HOOK_VALUE(x) in a comment only */\nint g(void) { return 0; }\n",
        encoding="utf-8",
    )
    assert branch_hygiene.check_tree(tmp_path) == []


def test_diff_scope_flags_unexpected_drift(tmp_path: Path) -> None:
    subprocess.run(["git", "init", "-b", "main"], cwd=tmp_path, check=True)
    subprocess.run(
        ["git", "config", "user.email", "test@example.com"], cwd=tmp_path, check=True
    )
    subprocess.run(["git", "config", "user.name", "Test"], cwd=tmp_path, check=True)
    (tmp_path / "include/hooks").mkdir(parents=True)
    (tmp_path / "include/hooks/mods.h").write_text("int a;\n", encoding="utf-8")
    (tmp_path / "CONTRIBUTING.md").write_text("base\n", encoding="utf-8")
    subprocess.run(["git", "add", "."], cwd=tmp_path, check=True)
    subprocess.run(["git", "commit", "-m", "base"], cwd=tmp_path, check=True)

    (tmp_path / "include/hooks/mods.h").write_text("int b;\n", encoding="utf-8")
    (tmp_path / "CONTRIBUTING.md").write_text("drift\n", encoding="utf-8")
    subprocess.run(["git", "add", "."], cwd=tmp_path, check=True)
    subprocess.run(["git", "commit", "-m", "head"], cwd=tmp_path, check=True)

    errors = branch_hygiene.check_diff_scope(tmp_path, "HEAD~1", "HEAD")
    assert errors == [
        "CONTRIBUTING.md: drifted outside enhanced seam allowlist relative to HEAD~1"
    ]


def test_src_positive_guard_allowed_and_negative_without_else_fails(
    tmp_path: Path,
) -> None:
    src_pos = tmp_path / "src/pos.c"
    src_pos.parent.mkdir(parents=True)
    src_pos.write_text(
        "#if HOOK_PROVIDER_ENABLED\nvoid wrap(void) {}\n#endif\n", encoding="utf-8"
    )
    assert branch_hygiene.check_tree(tmp_path) == []

    src_neg = tmp_path / "src/neg.c"
    src_neg.write_text(
        "#if !HOOK_PROVIDER_ENABLED\nvoid only_retail(void) {}\n#endif\n",
        encoding="utf-8",
    )
    errors = branch_hygiene.check_tree(tmp_path)
    assert len(errors) == 1
    assert "neg.c:1" in errors[0]


def test_src_local_header_including_hooks_passes(tmp_path: Path) -> None:
    src = tmp_path / "src/area/a.c"
    src.parent.mkdir(parents=True)
    (src.parent / "local.h").write_text('#include "hooks/mods.h"\n', encoding="utf-8")
    src.write_text(
        '#include "local.h"\nint f(int x) { return HOOK_CAP(stat, x); }\n',
        encoding="utf-8",
    )
    assert branch_hygiene.check_tree(tmp_path) == []
