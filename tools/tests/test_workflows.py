from __future__ import annotations

import os
import subprocess
from pathlib import Path

import yaml

from bof3.core.io import repo_layout


def test_github_workflows_are_valid_and_release_is_manual_only() -> None:
    wf_dir = repo_layout().root / ".github/workflows"
    for name in ("ci.yml", "pr.yml", "release.yml"):
        doc = yaml.safe_load((wf_dir / name).read_text(encoding="utf-8"))
        assert isinstance(doc, dict), name
    ci = yaml.safe_load((wf_dir / "ci.yml").read_text(encoding="utf-8"))
    assert "concurrency" in ci
    assert ci["concurrency"]["cancel-in-progress"]
    rel_text = (wf_dir / "release.yml").read_text(encoding="utf-8")
    rel = yaml.safe_load(rel_text)
    triggers = rel[True] if True in rel else rel["on"]
    assert "pull_request" not in triggers
    assert "push" not in triggers
    assert "workflow_dispatch" in triggers
    assert triggers["workflow_dispatch"] is None or not triggers[
        "workflow_dispatch"
    ].get("inputs")
    assert "gh release" not in rel_text


def test_disc_free_always_validates_docs_and_defaults_to_full_checks() -> None:
    path = repo_layout().root / ".github/workflows/ci.yml"
    doc = yaml.safe_load(path.read_text(encoding="utf-8"))
    triggers = doc.get("on", doc.get(True))
    assert "paths-ignore" not in triggers["pull_request"]
    assert triggers["pull_request"]["types"] == ["labeled"]
    assert "workflow_dispatch" in triggers and "workflow_call" in triggers
    job = doc["jobs"]["disc-free"]
    assert "needs" not in job
    assert "github.event_name != 'pull_request'" in job["if"]
    assert "contains(github.event.pull_request.labels.*.name, 'ci')" in job["if"]
    steps = job["steps"]
    changes = next(s for s in steps if s.get("id") == "changes")
    assert "ci_changes.py" in changes["run"]
    assert "github.event.pull_request.base.sha" in changes["env"]["BASE"]
    assert "github.event.before" in changes["env"]["BASE"]
    dprint_action = next(s for s in steps if "dprint/check@" in str(s))
    assert dprint_action.get("if") == "runner.environment != 'self-hosted'"
    dprint_local = next(
        s
        for s in steps
        if s.get("name") == "Check formatting with the preinstalled dprint"
    )
    assert dprint_local.get("if") == "runner.environment == 'self-hosted'"
    assert "docs_only" not in dprint_local["if"]
    no_sdk = next(s for s in steps if "No SDK object in the tree" in str(s))
    assert "if" not in no_sdk
    setup_uv = next(s for s in steps if "setup-uv@" in str(s))
    assert setup_uv["if"] == (
        "steps.changes.outputs.docs_only != 'true' && runner.environment != 'self-hosted'"
    )
    for token in ("tools/setup.sh --dev", "tools/pre_push.sh"):
        step = next(s for s in steps if token in str(s))
        assert step["if"] == "steps.changes.outputs.docs_only != 'true'"


def test_no_fast_path_if_classifier_is_missing_empty_or_fails(tmp_path: Path) -> None:
    path = repo_layout().root / ".github/workflows/ci.yml"
    doc = yaml.safe_load(path.read_text(encoding="utf-8"))
    steps = doc["jobs"]["disc-free"]["steps"]
    script = next(s["run"] for s in steps if s.get("id") == "changes")
    classifier = tmp_path / "tools/checks/ci_changes.py"
    classifier.parent.mkdir(parents=True)
    output = tmp_path / "output"
    env = {**os.environ, "GITHUB_OUTPUT": str(output), "BASE": "a" * 40}
    for contents in (None, "", 'print("docs")\nraise SystemExit(1)'):
        if contents is not None:
            classifier.write_text(contents, encoding="utf-8")
        subprocess.run(["bash", "-ec", script], cwd=tmp_path, env=env, check=True)
    assert output.read_text().splitlines() == ["docs_only=false"] * 3
