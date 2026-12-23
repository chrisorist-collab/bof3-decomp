#!/usr/bin/env python3
"""Host 32-bit C compile and signature-hazard sweep (no disc needed).

Compiles every tracked C source once with host `gcc -m32 -std=gnu89 -O2` and hazard warnings:
1. Fails if any source does not compile as plain 32-bit C (zero exceptions allowed).
2. Parses signature/hazard warnings and checks every site against `config/kept/signature.toml`.

Usage: tools/checks/host_c32.py [--list] [--count] [--jobs N]
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import subprocess
import sys
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

_TOOLS = str(Path(__file__).resolve().parents[1])
if _TOOLS not in sys.path:
    sys.path.insert(0, _TOOLS)

from bof3.adapters.git import ls_files
from bof3.core.paths import ROOT
from build.native import emit_host_psyq_headers
from harness.direct import DirectCache, compiler_deps, make_watch
from harness.kept_toml import entries

HOST_PSYQ_DIR = ROOT / "build" / "host-psyq"

KEPT = "config/kept/signature.toml"
FLAGS = [
    "gcc",
    "-m32",
    "-std=gnu89",
    "-funsigned-char",
    "-DTARGET_PSX=0",
    "-DLANGUAGE_C",
    "-D_LANGUAGE_C",
    "-Isrc",
    "-Iinclude",
    "-isystem",
    "include/platform/psx/psyq",
    "-O2",
    "-Wreturn-type",
    "-Wcast-function-type",
    "-Wuninitialized",
    "-Wmaybe-uninitialized",
    "-Wincompatible-pointer-types",
    "-Wint-conversion",
    "-Wimplicit-function-declaration",
]
FLAGS_C64 = [
    "gcc",
    "-std=gnu89",
    "-funsigned-char",
    "-DTARGET_PSX=0",
    "-DLANGUAGE_C",
    "-D_LANGUAGE_C",
    "-Isrc",
    "-Iinclude",
    "-isystem",
    str(HOST_PSYQ_DIR),
    "-fsyntax-only",
    "-Werror=pointer-to-int-cast",
    "-Werror=int-to-pointer-cast",
    "-Werror=pointer-compare",
    "-Werror=compare-distinct-pointer-types",
    "-Werror=int-conversion",
]
ERROR_CLASSES = (
    ("static-after-extern", r"static declaration of .* follows non-static"),
    ("cast-as-lvalue", r"lvalue required|using rvalue as lvalue"),
    ("conflicting-declaration", r"conflicting types|conflicting declaration"),
    ("conflicting-qualifiers", r"conflicting type qualifiers"),
    ("other", r"."),
)
ERROR = re.compile(r"^[^:]+:\d+:\d+: (?:fatal )?error: (.*)$")
WARNING_CLASS = {
    "return-type": "return-type",
    "cast-function-type": "cast-function-type",
    "uninitialized": "uninitialized",
    "maybe-uninitialized": "uninitialized",
    "incompatible-pointer-types": "argument-type",
    "int-conversion": "argument-type",
    "implicit-function-declaration": "implicit-declaration",
}
WARNING = re.compile(r"^(\S+?):(\d+):\d+: warning: (.*) \[-W([a-z-]+)\]$")
IN_FUNCTION = re.compile(r"^(?:\S+: )?In function '([^']+)'[:,]$")
TOP = re.compile(r"^\S+: At top level:$")
FAMILY = re.compile(r"^src/(?:overlays/)?([a-z0-9]+)(?:/|$)")
CAST_TYPES = re.compile(
    r"from '([^']*)'(?: \{aka '([^']*)'\})? to '([^']*)'(?: \{aka '([^']*)'\})?"
)
EXPECTED_ARG_TYPES = re.compile(
    r"note: expected '([^']*)'(?: \{aka '([^']*)'\})? but argument is of type '([^']*)'(?: \{aka '([^']*)'\})?"
)
SIGN = re.compile(r"\b(?:unsigned|signed)\b\s*|\b[su](?=(?:8|16|32|64)\b)")
_LONG_INT = re.compile(r"\blong\s+(unsigned\s+)?int\b")


def int_long_only(lines: list[str], index: int) -> bool:
    """Return whether the note following an argument-type warning differs only in 32-bit int vs PsyQ long."""
    for j in range(index + 1, len(lines)):
        line = lines[j]
        if WARNING.match(line) or IN_FUNCTION.match(line) or TOP.match(line):
            break
        m = EXPECTED_ARG_TYPES.search(line)
        if m:
            exp, got = m[2] or m[1], m[4] or m[3]
            return exp != got and _LONG_INT.sub(r"\1int", exp) == _LONG_INT.sub(
                r"\1int", got
            )
    return False


Site = tuple[str, str, str]


def units() -> list[str]:
    return sorted(
        f
        for f in ls_files("src")
        if f.endswith(".c") and not f.endswith(".inc.c") and (ROOT / f).is_file()
    )


def classify(message: str) -> str:
    return next(name for name, pattern in ERROR_CLASSES if re.search(pattern, message))


def sign_only(message: str) -> bool:
    """Return whether a cast-function-type message differs only in parameter signedness."""
    m = CAST_TYPES.search(message)
    if not m:
        return False
    src, dst = m[2] or m[1], m[4] or m[3]
    ret_src, sep, args_src = src.partition(" (*)(")
    ret_dst, _, args_dst = dst.partition(" (*)(")
    if not sep or ret_src != ret_dst:
        return False
    return SIGN.sub("", args_src) == SIGN.sub("", args_dst)


def parse(stderr: str) -> dict[Site, list[str]]:
    """Return (file, function, class) -> messages from one compile's diagnostics."""
    found: dict[Site, list[str]] = {}
    function = "-"
    lines = stderr.splitlines()
    for idx, line in enumerate(lines):
        if m := IN_FUNCTION.match(line):
            function = m[1]
        elif TOP.match(line):
            function = "-"
        elif (m := WARNING.match(line)) and m[4] in WARNING_CLASS:
            if m[1].startswith("include/platform/psx/psyq/"):
                continue
            cls = WARNING_CLASS[m[4]]
            if cls == "argument-type" and not m[3].startswith("passing argument"):
                continue
            if m[4] == "incompatible-pointer-types" and int_long_only(lines, idx):
                continue
            if m[4] == "cast-function-type" and sign_only(m[3]):
                continue
            found.setdefault((m[1], function, cls), []).append(f"{m[2]}: {m[3]}")
    return found


def _direct_from_payload(
    payload: object,
) -> tuple[tuple[str, str] | None, dict[Site, list[str]]] | None:
    if not isinstance(payload, dict) or "ok" not in payload:
        return None
    if payload["ok"]:
        sites = {tuple(k): v for k, v in payload.get("sites", [])}
        return None, sites
    return (payload["cls"], payload["first"]), {}


def scan_unit(
    unit: str, cache: Path | None, compiler_id: str = ""
) -> tuple[tuple[str, str] | None, dict[Site, list[str]]]:
    """Return (compile_error, hazard_sites) for one unit."""
    base = [*FLAGS, f"-I{Path(unit).parent}"]
    direct = DirectCache(ROOT, "host-c32") if cache is not None else None
    direct_key = direct.key([compiler_id, *base, unit]) if direct else None
    if direct is not None and direct_key is not None:
        hit = _direct_from_payload(direct.load(direct_key))
        if hit is not None:
            return hit

    def remember(payload: dict) -> None:
        if direct is None or direct_key is None:
            return
        deps = compiler_deps(base, unit, cwd=ROOT)
        if deps is None:
            return
        direct.store(direct_key, payload, make_watch(ROOT, unit, deps, base))

    key = None
    if cache is not None:
        text = subprocess.run(
            [*base, "-E", unit], capture_output=True, check=False, cwd=ROOT
        ).stdout
        pre_hash = hashlib.sha1(text).hexdigest()
        key = (
            cache
            / hashlib.sha1(f"hostc32v5\0{compiler_id}\0{pre_hash}".encode()).hexdigest()
        )
        if key.is_file() and key.stat().st_size:
            stored = json.loads(key.read_text(encoding="utf-8"))
            hit = _direct_from_payload(stored)
            assert hit is not None
            remember(stored)
            return hit
    proc = subprocess.run(
        [*base, "-S", "-o", "/dev/null", unit],
        capture_output=True,
        text=True,
        check=False,
        cwd=ROOT,
        env={**os.environ, "LC_ALL": "C"},
    )
    err: tuple[str, str] | None = None
    if proc.returncode != 0:
        syntax = subprocess.run(
            [*base, "-fsyntax-only", unit],
            capture_output=True,
            text=True,
            check=False,
            cwd=ROOT,
            env={**os.environ, "LC_ALL": "C"},
        )
        if syntax.returncode != 0:
            errors = [m[1] for m in map(ERROR.match, syntax.stderr.splitlines()) if m]
            first = errors[0] if errors else "no diagnostic"
            err = (classify(first), first)
            payload = {"ok": False, "cls": err[0], "first": err[1], "sites": []}
            if key is not None:
                key.write_text(json.dumps(payload), encoding="utf-8")
            remember(payload)
            return err, {}
    found = parse(proc.stderr)
    payload = {
        "ok": True,
        "sites": [[list(k), v] for k, v in sorted(found.items())],
    }
    if key is not None:
        key.write_text(json.dumps(payload), encoding="utf-8")
    remember(payload)
    return None, found


def scan_unit_c64(
    unit: str, cache: Path | None, compiler_id: str = ""
) -> tuple[str, str] | None:
    """Return compile_error for one unit under native 64-bit -DTARGET_PSX=0."""
    base = [*FLAGS_C64, f"-I{Path(unit).parent}"]
    pre_flags = [
        flag
        for flag in base
        if flag != "-fsyntax-only" and not flag.startswith("-Werror=")
    ]
    direct = DirectCache(ROOT, "host-c64") if cache is not None else None
    direct_key = direct.key([compiler_id, *base, unit]) if direct else None
    if direct is not None and direct_key is not None:
        payload = direct.load(direct_key)
        if isinstance(payload, dict) and "ok" in payload:
            return (payload["cls"], payload["first"]) if not payload["ok"] else None

    def remember(payload: dict) -> None:
        if direct is None or direct_key is None:
            return
        deps = compiler_deps(pre_flags, unit, cwd=ROOT)
        if deps is None:
            return
        direct.store(direct_key, payload, make_watch(ROOT, unit, deps, pre_flags))

    key = None
    if cache is not None:
        text = subprocess.run(
            [*pre_flags, "-E", unit], capture_output=True, check=False, cwd=ROOT
        ).stdout
        pre_hash = hashlib.sha1(text).hexdigest()
        key = (
            cache
            / hashlib.sha1(f"hostc64v2\0{compiler_id}\0{pre_hash}".encode()).hexdigest()
        )
        if key.is_file() and key.stat().st_size:
            stored = json.loads(key.read_text(encoding="utf-8"))
            remember(stored)
            return (stored["cls"], stored["first"]) if not stored["ok"] else None
    proc = subprocess.run(
        [*base, unit],
        capture_output=True,
        text=True,
        check=False,
        cwd=ROOT,
        env={**os.environ, "LC_ALL": "C"},
    )
    if proc.returncode != 0:
        errors = [m[1] for m in map(ERROR.match, proc.stderr.splitlines()) if m]
        first = errors[0] if errors else "no diagnostic"
        err = (classify(first), first)
        payload = {"ok": False, "cls": err[0], "first": err[1]}
        if key is not None:
            key.write_text(json.dumps(payload), encoding="utf-8")
        remember(payload)
        return err
    payload = {"ok": True}
    if key is not None:
        key.write_text(json.dumps(payload), encoding="utf-8")
    remember(payload)
    return None


def family(path: str) -> str:
    m = FAMILY.match(path)
    return m[1] if m else "other"


def kept_rows(text: str) -> tuple[dict[Site, str], list[str]]:
    rows, bad = entries(text, KEPT, ("file", "kind", "reason"))
    return {
        (r["file"], r.get("name", "-"), r["kind"]): r["reason"].strip() for r in rows
    }, bad


def judge_compile(failing: dict[str, tuple[str, str]]) -> list[str]:
    return [
        f"{unit}: does not compile as 32-bit C ({cls}: {first})"
        for unit, (cls, first) in sorted(failing.items())
    ]


def judge(found: dict[Site, list[str]], kept_text: str) -> tuple[list[str], list[str]]:
    kept, hits = kept_rows(kept_text)
    notes: list[str] = []
    pending: Counter[str] = Counter()
    held: Counter[str] = Counter()
    for site, messages in sorted(found.items()):
        file, function, cls = site
        if site not in kept:
            hits.append(f"{file}: {function}: {cls}: {messages[0]}")
        elif kept[site].startswith("pending"):
            pending[family(file)] += 1
        else:
            held[family(file)] += 1
    for file, function, cls in sorted(set(kept) - set(found)):
        hits.append(f"{KEPT}: stale row: {file} {function} {cls} no longer warns")
    for name, count in sorted(held.items()):
        notes.append(f"kept {name}: {count} sites")
    for name, count in sorted(pending.items()):
        notes.append(f"pending {name}: {count} sites")
    return hits, notes


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("--list", action="store_true", help="print every site as a row")
    parser.add_argument(
        "--count", action="store_true", help="print the sites by family and class"
    )
    parser.add_argument(
        "--jobs",
        type=int,
        default=int(os.environ.get("HEAVY_JOBS", 0)) or os.cpu_count() or 4,
    )
    args = parser.parse_args()
    probe = subprocess.run(
        ["gcc", "-m32", "-x", "c", "-fsyntax-only", "-"],
        input="#include <stddef.h>\n",
        capture_output=True,
        text=True,
        check=False,
    )
    if probe.returncode:
        print("host-c32: no 32-bit gcc; skipped")
        return 0
    cache = None
    cache64 = None
    if os.environ.get("BOF3_CC_CACHE") != "0":
        cache_root = Path(
            os.environ.get("BOF3_CC_CACHE_DIR", Path.home() / ".cache/bof3-cc")
        )
        cache = cache_root / "host-c32"
        cache64 = cache_root / "host-c64"
        cache.mkdir(parents=True, exist_ok=True)
        cache64.mkdir(parents=True, exist_ok=True)
    ver = subprocess.run(
        ["gcc", "--version"], capture_output=True, text=True, check=False
    )
    compiler_id = ver.stdout.splitlines()[0] if ver.stdout else "gcc"
    emit_host_psyq_headers(ROOT, HOST_PSYQ_DIR)
    every = units()
    with ThreadPoolExecutor(args.jobs) as pool:
        results = list(pool.map(lambda u: scan_unit(u, cache, compiler_id), every))
        results64 = list(
            pool.map(lambda u: scan_unit_c64(u, cache64, compiler_id), every)
        )
    failing: dict[str, tuple[str, str]] = {}
    failing64: dict[str, tuple[str, str]] = {}
    found: dict[Site, list[str]] = {}
    for unit, (err, sites), err64 in zip(every, results, results64, strict=True):
        if err:
            failing[unit] = err
        if err64:
            failing64[unit] = err64
        found.update(sites)
    if args.list:
        for unit, (cls, first) in sorted(failing.items()):
            print(f"{unit}\tcompile-error\t{cls}\t{first}")
        for unit, (cls, first) in sorted(failing64.items()):
            print(f"{unit}\tcompile-error-64\t{cls}\t{first}")
        for (file, function, cls), messages in sorted(found.items()):
            print(f"{file}\t{function}\t{cls}\t{messages[0]}")
        return 0
    if args.count:
        by = Counter((family(f), c) for f, _, c in found)
        for (fam, cls), n in sorted(by.items()):
            print(f"{fam}\t{cls}\t{n}")
        return 0
    compile_hits = judge_compile(failing) + [
        f"{unit}: does not compile as 64-bit C ({cls}: {first})"
        for unit, (cls, first) in sorted(failing64.items())
    ]
    path = ROOT / KEPT
    hazard_hits, notes = judge(
        found, path.read_text(encoding="utf-8") if path.is_file() else ""
    )
    for note in notes:
        print(f"host-c32: {note}")
    for hit in compile_hits + hazard_hits:
        print(f"host-c32: {hit}", file=sys.stderr)
    print(
        f"host-c32: {len(every) - len(failing)} of {len(every)} 32-bit and "
        f"{len(every) - len(failing64)} of {len(every)} 64-bit units compile; "
        f"{len(found)} sites, {len(compile_hits) + len(hazard_hits)} faults"
    )
    return 1 if (compile_hits or hazard_hits) else 0


if __name__ == "__main__":
    sys.exit(main())
