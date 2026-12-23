#!/usr/bin/env python3
"""Compile every emitted native unit under Clang (-fsyntax-only) with strict -Werror flags.

GCC-only native builds miss Clang/macOS hard errors such as
``-Werror=incompatible-pointer-types-discards-qualifiers`` and ``-Werror=return-mismatch``.
Reuses the wrappers already emitted into ``<build-dir>/native`` so there is no configure cost.

Usage: python3 tools/checks/native_clang.py <build-dir> [target-triple]

With a target triple, compile freestanding objects without linking a platform runtime.
"""

from __future__ import annotations

import os
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path


def _available_cpus() -> int:
    """Return the CPUs this process may run on."""
    count = os.cpu_count() or 1
    try:
        return max(1, min(count, len(os.sched_getaffinity(0))))
    except (AttributeError, OSError):
        return count


def main(argv: list[str]) -> int:
    if len(argv) not in (2, 3):
        print("usage: native_clang.py <build-dir> [target-triple]", file=sys.stderr)
        return 2

    target = argv[2] if len(argv) == 3 else None
    clang = shutil.which("clang")
    if not clang:
        if target:
            print("native-clang: cross compilation requires clang", file=sys.stderr)
            return 1
        print("native-clang: clang not found on PATH; skipping", file=sys.stderr)
        return 0

    native_dir = Path(argv[1]).resolve() / "native"
    sources = native_dir / "sources.tsv"
    flags = native_dir / "clang.rsp"
    for path in (sources, flags):
        if not path.is_file():
            print(
                f"native-clang: missing {path}, configure CMake first", file=sys.stderr
            )
            return 1

    base_cmd = [
        clang,
        f"@{flags}",
        "-Isrc",
        "-Iinclude",
        f"-I{native_dir}",
        "-isystem",
        str(native_dir / "psyq"),
    ]
    if target:
        base_cmd += [f"--target={target}", "-ffreestanding", "-nostdlibinc"]
        base_cmd += ["-c", "-o", os.devnull]
    else:
        base_cmd.append("-fsyntax-only")

    units = [
        line.split("\t", 2)
        for line in sources.read_text(encoding="utf-8").splitlines()
        if line.strip()
    ]

    if not units:
        print(f"native-clang: empty source list in {sources}", file=sys.stderr)
        return 1

    def check_one(item: list[str]) -> tuple[str, str] | None:
        wrapper, unit_dir, _image = item
        cmd = [*base_cmd, f"-I{unit_dir}", str(native_dir / wrapper)]
        proc = subprocess.run(cmd, capture_output=True, text=True, check=False)
        if proc.returncode != 0:
            return wrapper, proc.stderr.strip()
        return None

    # Syntax-only clang is CPU-light; leave headroom on large hosts.
    workers = max(1, min(16, _available_cpus()))
    for name in ("HEAVY_JOBS", "JOBS"):
        value = os.environ.get(name)
        if not value:
            continue
        try:
            limit = int(value)
        except ValueError:
            limit = 1
        workers = min(workers, max(1, limit))

    with ThreadPoolExecutor(max_workers=workers) as pool:
        failures = [res for res in pool.map(check_one, units) if res]

    if failures:
        for wrapper, err in failures[:20]:
            print(f"native-clang: FAILED {wrapper}\n{err}", file=sys.stderr)
        print(
            f"native-clang: {len(failures)}/{len(units)} unit(s) failed under Clang",
            file=sys.stderr,
        )
        return 1

    print(f"native-clang: {len(units)} units clean under Clang ({target or 'host'})")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
