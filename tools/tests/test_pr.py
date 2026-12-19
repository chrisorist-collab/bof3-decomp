from __future__ import annotations

import pytest

from checks import pr

VALID_BODY = """\
## What

Change the tool.

## Why

Keep the rule visible.

## Checks

- `make test`
"""


def test_valid_title_and_body_pass() -> None:
    assert pr.problems("docs: refresh tool docs", VALID_BODY) == []
    commented = "<!-- Claude -->\n" + VALID_BODY
    assert pr.problems("docs: refresh tool docs", commented) == []
    assert (
        pr.problems(
            "docs: update Claude.md",
            VALID_BODY.replace("Change the tool.", "See Claude.md."),
        )
        == []
    )


@pytest.mark.parametrize(
    "title, body, fragment",
    [
        (
            "docs: refresh tool docs.",
            VALID_BODY,
            "title",
        ),
        (
            "Docs: refresh tool docs",
            VALID_BODY,
            "title",
        ),
        (
            "docs: refresh tool docs",
            "## What\n\nChange.\n\n## Checks\n\n- test\n",
            "body sections",
        ),
        (
            "docs: refresh tool docs",
            "## What\n\n## Why\n\nReason.\n\n## Checks\n\n- test\n",
            "body section What is empty",
        ),
        (
            "docs: refresh tool docs",
            "## What\n\nChange.\n\n## Checks\n\n- test\n\n## Why\n\nReason.\n",
            "body sections",
        ),
    ],
)
def test_invalid_title_or_section_shape_fails(
    title: str, body: str, fragment: str
) -> None:
    assert any(fragment in problem for problem in pr.problems(title, body))


def test_attribution_is_rejected_in_title_and_body() -> None:
    title_problems = pr.problems("fix: add Codex parser", VALID_BODY)
    assert any(
        "title" in problem and "no attribution" in problem for problem in title_problems
    )
    body_problems = pr.problems(
        "docs: refresh tool docs",
        VALID_BODY.replace("Keep the rule visible.", "Generated with Claude Code."),
    )
    assert any(
        "body" in problem and "no attribution" in problem for problem in body_problems
    )


def test_main_reads_the_pull_request_environment(
    monkeypatch: pytest.MonkeyPatch, capsys
) -> None:
    monkeypatch.setenv("PR_TITLE", "docs: refresh tool docs")
    monkeypatch.setenv("PR_BODY", VALID_BODY)
    assert pr.main() == 0
    assert capsys.readouterr().err == ""

    monkeypatch.setenv("PR_TITLE", "bad title.")
    assert pr.main() == 1
    assert "check_pr:" in capsys.readouterr().err
