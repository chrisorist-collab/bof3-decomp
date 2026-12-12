"""Compile callers with retail-only argument or return conventions against host declarations."""

from __future__ import annotations

import shutil
import subprocess
from pathlib import Path

import pytest

from bof3.core.paths import ROOT
from build.native import emit_host_psyq_headers
from checks.host_c32 import FLAGS_C64, HOST_PSYQ_DIR


@pytest.mark.skipif(not shutil.which("gcc"), reason="gcc not installed")
def test_native_call_types(tmp_path: Path) -> None:
    headers = emit_host_psyq_headers(ROOT, tmp_path)
    flags = [str(headers) if f == str(HOST_PSYQ_DIR) else f for f in FLAGS_C64]
    sources = [
        "src/engine/actor/task/actor_screen_sprite.c",
        "src/engine/actor/task/actor_turn_random.c",
        "src/engine/area/map/area_scroll_route.c",
        "src/engine/state/mode/game_action_requests.c",
        "src/engine/state/mode/game_world_map_request.c",
        "src/engine/ui/message/ui_message_rows.c",
        "src/overlays/area/area052/13/area052_13.c",
        "src/overlays/area/area067/14/area067_14.c",
        "src/overlays/area/area086/13/area086_13.c",
        "src/overlays/area/area108/14/area108_14.c",
        "src/overlays/area/area148/13/area_lift_beam.c",
        "src/overlays/area/area150/13/area150_13.c",
        "src/overlays/area/area170/13/area170_13.c",
        "src/overlays/area/area172/13/area172_13.c",
        "src/overlays/area/area193/13/area193_13.c",
        "src/overlays/battle/battle/15/battle_range.c",
        "src/overlays/boss/boss028/16/boss028_16.c",
        "src/overlays/menu/start/08/menu_start.c",
        "src/overlays/scenario/scena08/00/scene_frame.c",
    ]
    result = subprocess.run(
        [*flags, "-Wcast-function-type", "-Werror", *sources],
        cwd=ROOT,
        text=True,
        capture_output=True,
        check=False,
    )
    assert result.returncode == 0, result.stderr
