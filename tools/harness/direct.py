"""Stat-keyed direct cache for compiler checks.

Entries live beside the compiler object cache under ``.direct``. A hit requires every
watched file and include directory to keep the same size and mtime, so a check can reuse
its stored result without preprocessing the source again.
"""

from __future__ import annotations

import contextlib
import hashlib
import json
import os
import stat
import subprocess
import threading
from pathlib import Path

CACHE_DIR = os.environ.get("BOF3_CC_CACHE_DIR") or os.path.expanduser(
    "~/.cache/bof3-cc"
)
DIRECT_DIR = ".direct"
VERSION = 1


def _watch_rel(root: Path, path: str | Path) -> str:
    absolute = (
        os.path.abspath(path)
        if os.path.isabs(path)
        else os.path.abspath(os.path.join(root, path))
    )
    try:
        relative = os.path.relpath(absolute, root)
    except ValueError:
        return absolute
    if relative == os.pardir or relative.startswith(os.pardir + os.sep):
        return absolute
    return relative


def _watch_abs(root: Path, relative: str) -> str:
    return relative if os.path.isabs(relative) else os.path.join(root, relative)


def _path_sig(path: str, kind: str) -> list[int] | None:
    try:
        info = os.stat(path)
    except OSError:
        return None
    if kind == "d" and not stat.S_ISDIR(info.st_mode):
        return None
    if kind == "f" and not stat.S_ISREG(info.st_mode):
        return None
    return [info.st_size, info.st_mtime_ns]


def include_dirs(args: list[str], source: str, root: Path) -> list[str]:
    """Return every directory the compiler searches for includes, including source's folder."""
    source_path = source if os.path.isabs(source) else os.path.join(root, source)
    dirs = [os.path.dirname(os.path.abspath(source_path)) or str(root)]
    items = iter(args)
    for arg in items:
        if arg in ("-I", "-isystem", "-iquote", "-idirafter"):
            value = next(items, None)
            if value is not None:
                dirs.append(value)
        elif arg.startswith("-I") and len(arg) > 2:
            dirs.append(arg[2:])
        elif arg.startswith("-isystem") and len(arg) > len("-isystem"):
            dirs.append(arg[len("-isystem") :])
    return dirs


def make_watch(
    root: Path, source: str, deps: list[str] | None, args: list[str]
) -> list[list[object]]:
    """Return the watched files and directories for one compiler input."""
    paths: list[list[object]] = []
    seen: set[tuple[str, str]] = set()

    def add(path: str | Path, kind: str) -> None:
        relative = _watch_rel(root, path)
        marker = (relative, kind)
        if marker in seen:
            return
        seen.add(marker)
        paths.append([relative, kind, _path_sig(_watch_abs(root, relative), kind)])

    add(source, "f")
    for dep in deps or []:
        add(dep, "f")
        parent = os.path.dirname(dep)
        if parent:
            add(parent, "d")
    for directory in include_dirs(args, source, root):
        add(directory, "d")
    return paths


def compiler_deps(
    command: list[str], source: str, cwd: Path | None = None
) -> list[str] | None:
    """Return the dependency paths GCC reports with ``-MM``, or None on failure."""
    try:
        proc = subprocess.run(
            [*command, "-MM", source],
            capture_output=True,
            text=True,
            check=False,
            cwd=cwd,
        )
    except OSError:
        return None
    if proc.returncode:
        return None
    if ":" not in proc.stdout:
        return None
    return proc.stdout.split(":", 1)[1].replace("\\\n", " ").split()


class DirectCache:
    """A namespace in the shared direct-mode cache."""

    def __init__(self, root: Path, namespace: str, version: int = VERSION) -> None:
        self.root = Path(root).resolve()
        self.namespace = namespace
        self.version = version
        self.folder = Path(CACHE_DIR) / DIRECT_DIR

    def key(self, parts: list[str]) -> str:
        digest = hashlib.sha1()
        digest.update(f"{self.namespace}-{self.version}\0".encode())
        for part in parts:
            digest.update(part.encode() + b"\0")
        return digest.hexdigest()

    def _path(self, key: str) -> Path:
        return self.folder / key

    def load(self, key: str) -> object | None:
        try:
            entry = json.loads(self._path(key).read_text(encoding="utf-8"))
        except (OSError, ValueError):
            return None
        if (
            not isinstance(entry, dict)
            or entry.get("version") != self.version
            or entry.get("namespace") != self.namespace
            or not isinstance(entry.get("watch"), list)
        ):
            return None
        for item in entry["watch"]:
            if not isinstance(item, list) or len(item) != 3:
                return None
            relative, kind, signature = item
            if not isinstance(relative, str) or kind not in ("f", "d"):
                return None
            if _path_sig(_watch_abs(self.root, relative), kind) != signature:
                return None
        with contextlib.suppress(OSError):
            os.utime(self._path(key))
        return entry.get("payload")

    def store(self, key: str, payload: object, watch: list[list[object]]) -> None:
        try:
            self.folder.mkdir(parents=True, exist_ok=True)
            temporary = self._path(key).with_name(
                f"{key}.{os.getpid()}.{threading.get_ident()}.tmp"
            )
            temporary.write_text(
                json.dumps(
                    {
                        "version": self.version,
                        "namespace": self.namespace,
                        "payload": payload,
                        "watch": watch,
                    },
                    sort_keys=True,
                ),
                encoding="utf-8",
            )
            os.replace(temporary, self._path(key))
        except OSError:
            pass
