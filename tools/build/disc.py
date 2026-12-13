#!/usr/bin/env python3
"""Write or check the disc manifest ``config/disc.toml``.

  disc.py manifest   write the manifest from a disc dump and its extracted files
  disc.py verify     check the dump, the extracted files and the code images against it
  disc.py pack       pack one EMI archive from its extracted entries and the built images
  disc.py rebuild    patch a copy of the disc with the packed archives and the executables, check it

The manifest lists the version, the CUE sheet, both tracks and every ISO 9660 file with its
size and hashes. ``tools/build/setup.py`` runs the same checks and names each file that differs.
"""

from __future__ import annotations

import argparse
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

_TOOLS = str(Path(__file__).resolve().parents[1])
if _TOOLS not in sys.path:
    sys.path.insert(0, _TOOLS)

from bof3.adapters.cli import bof3_cli_override, run_main
from bof3.core import disc, disc_image
from bof3.core.paths import ROOT
from bof3.emi import archive

SERIAL = re.compile(r"cdrom:\\?([A-Z]{4})_(\d{3})\.(\d{2})", re.I)
REGIONS = {
    "SLUS": "NTSC-U",
    "SCUS": "NTSC-U",
    "SLES": "PAL",
    "SCES": "PAL",
    "SLPS": "NTSC-J",
}


def _find_cue(given: str | None) -> tuple[Path, list[Path]]:
    if given:
        cue = Path(given)
        found = disc.disc_set(cue.parent) if cue.is_file() else None
        if found is None or found[0].resolve() != cue.resolve():
            sys.exit(f"disc: {given} is not a complete cue/bin set")
        return found
    found = disc.disc_set(ROOT / disc.MEDIA)
    if found is None:
        sys.exit(f"disc: no cue/bin set under {disc.MEDIA}; pass --cue")
    return found


def _tracks(cue: Path) -> list[tuple[int, str]]:
    """Return ``(number, type)`` for each TRACK line of the cue sheet."""
    text = cue.read_text(encoding="utf-8", errors="ignore")
    return [
        (int(n), kind.upper())
        for n, kind in re.findall(r"^\s*TRACK\s+(\d+)\s+(\S+)", text, re.M)
    ]


def manifest(args: argparse.Namespace) -> int:
    """Hash the dump and the extracted files, then write the manifest."""
    cue, bins = _find_cue(args.cue)
    folder = ROOT / disc.EXTRACTED
    project = folder / f"{cue.stem}.xml"
    if not (folder / "SYSTEM.CNF").is_file():
        sys.exit(f"disc: {folder} is not an extracted disc; run tools/setup.sh first")
    serial = SERIAL.search((folder / "SYSTEM.CNF").read_text(errors="ignore"))
    if serial is None:
        sys.exit("disc: SYSTEM.CNF has no BOOT line")
    prefix = serial[1].upper()
    client = bof3_cli_override() or shutil.which("bof3")
    if client is None:
        sys.exit(
            "disc: regenerating the manifest requires an external bof3 CLI; set BOF3_CLI"
        )
    with tempfile.TemporaryDirectory() as temp:
        table = Path(temp) / "lba.json"
        subprocess.run(
            [client, "disc", "lba-json", "-q", "-i", str(cue), "-o", str(table),
             "-x", str(folder), "-p", str(project)],
            check=True,
        )  # fmt: skip
        entries = json.loads(table.read_text())["entries"]
    files = []
    for entry in sorted(entries, key=lambda item: item["lba"]):
        path = Path(entry["source_path"]).resolve().relative_to(folder.resolve())
        got = disc.digest_file(folder / path)
        files.append((path.as_posix(), entry["lba"], got.size, got.sha1))
    text = disc.render(
        title="Breath of Fire III",
        region=REGIONS.get(prefix, prefix),
        serial=f"{prefix}-{serial[2]}{serial[3]}",
        redump=cue.stem,
        cue=(cue.name, disc.digest_file(cue)),
        tracks=[
            (number, path.name, kind, disc.digest_file(path))
            for (number, kind), path in zip(_tracks(cue), bins, strict=True)
        ],
        files=files,
    )
    Path(args.output).write_text(text)
    print(f"disc: wrote {args.output} ({len(files)} files, {len(bins)} tracks)")
    return 0


def verify(args: argparse.Namespace) -> int:
    """Report every mismatch by path; exit 1 when there is one."""
    data = disc.load_manifest(ROOT)
    problems = []
    found = disc.disc_set(ROOT / disc.MEDIA)
    if found is None:
        print("disc: no cue/bin set; skipped the tracks")
    else:
        problems += disc.verify_tracks(data, found[1])
    folder = ROOT / disc.EXTRACTED
    if (folder / "SYSTEM.CNF").is_file():
        problems += disc.verify_files(data, folder)
    else:
        print(f"disc: {disc.EXTRACTED} is not extracted; skipped the files")
    if not args.no_images:
        problems += disc.verify_images(ROOT)
    for line in problems:
        print(f"disc: {line}", file=sys.stderr)
    if problems:
        print(f"disc: {len(problems)} mismatch(es)", file=sys.stderr)
        return 1
    print(
        f"disc: {len(data['iso']['files'])} files and {len(data['disc']['tracks'])} tracks match"
    )
    return 0


def archive_file(path: str, build_dir: Path | None = None) -> Path:
    """The packed archive of the disc file ``path``, as CMake names it."""
    base = (
        build_dir
        if build_dir is not None
        else ROOT / os.environ.get("BUILD_DIR", "build/cmake")
    )
    return base / ("archive+" + path.replace("/", "+"))


def pack(args: argparse.Namespace) -> int:
    """Pack one archive: each entry is a built image where ``--built`` names it, else the retail one."""
    folder = ROOT / args.folder
    built = {int(index): Path(image) for index, image in args.built}
    client = bof3_cli_override()
    if client is None:
        archive.pack(folder, Path(args.output), built)
        return 0
    with tempfile.TemporaryDirectory() as temp:
        stage = Path(temp)
        for item in json.loads((folder / "emi.json").read_text())["entries"]:
            source = built.get(item["index"], folder / item["name"])
            shutil.copyfile(source, stage / item["name"])
        shutil.copyfile(folder / "emi.json", stage / "emi.json")
        subprocess.run(
            [client, "emi", "pack", "-q", "-J", stage / "emi.json", "-o", Path(args.output).absolute(), stage],
            check=True,
        )  # fmt: skip
    return 0


def rebuild(args: argparse.Namespace) -> int:
    """Patch a copy of the disc with the packed archives and the built executables, then compare it."""
    from bof3.resolve import load_target_manifests

    data = disc.load_manifest(ROOT)
    found = disc.disc_set(ROOT / disc.MEDIA)
    if found is None:
        sys.exit("disc: no cue/bin set; the rebuild patches a copy of your disc")
    cue, tracks = found
    problems = disc.verify_tracks(data, tracks)
    if problems:
        for line in problems:
            print(f"disc: {line}", file=sys.stderr)
        return 1
    client = bof3_cli_override()
    out = (ROOT / args.output).resolve()
    build_dir = Path(args.build_dir)
    if not build_dir.is_absolute():
        build_dir = ROOT / build_dir
    executables = {}
    for target, manifest in load_target_manifests(ROOT).items():
        if manifest.type == "executable":
            executables[manifest.disc_id] = build_dir / (
                target.replace("/", "+") + ".bin"
            )
    files = {}
    for entry in data["iso"]["files"]:
        path = entry["path"]
        image = (
            archive_file(path, build_dir)
            if path.endswith(".EMI")
            else executables.get(path)
        )
        if image is None:
            continue
        if not image.is_file():
            rel = image.relative_to(ROOT) if image.is_relative_to(ROOT) else image
            sys.exit(f"disc: {rel} is missing; run cmake --build {args.build_dir}")
        files[path] = image
    if any(
        path.resolve().is_relative_to(out)
        for path in (ROOT, cue, *tracks, *files.values())
    ):
        sys.exit(f"disc: rebuild output would overwrite an input: {out}")
    shutil.rmtree(out, ignore_errors=True)
    patched = out / "disc"
    extracted = out / "files"
    if client:
        subprocess.run(
            [client, "assets", "import", "disc", cue, "-o", patched]
            + [arg for path, image in files.items() for arg in ("--file", f"{path}={image}")],
            check=True,
        )  # fmt: skip
    else:
        patched.mkdir(parents=True)
        for path in (cue, *tracks):
            shutil.copyfile(path, patched / path.name)
        disc_image.patch_files(data, patched / tracks[0].name, files)
    rebuilt_tracks = [patched / track.name for track in tracks]
    problems = disc.verify_tracks(data, rebuilt_tracks)
    for want, path in zip(data["disc"]["tracks"], rebuilt_tracks, strict=True):
        got = disc.file_digest(path, "sha1")
        print(f"disc: track {want['number']} SHA-1 {got}, retail {want['sha1']}")
    if disc.file_digest(patched / cue.name, "sha1") != data["disc"]["cue"]["sha1"]:
        problems.append(f"{cue.name}: SHA-1 differs")
    if client:
        subprocess.run(
            [client, "disc", "extract", "-i", patched / cue.name, "-o", extracted],
            check=True,
        )
    else:
        disc_image.extract_files(data, rebuilt_tracks[0], extracted)
    problems += disc.verify_files(data, extracted)
    for line in problems:
        print(f"disc: {line}")
    if problems:
        print(f"disc: {len(problems)} mismatch(es)")
        return 1
    print(f"disc: all {len(data['iso']['files'])} files and both tracks match")
    return 0


def main(argv: list[str] | None = None) -> int:
    """Run the verb."""
    parser = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    sub = parser.add_subparsers(dest="verb", required=True)
    make = sub.add_parser("manifest", help="write config/disc.toml from a disc dump")
    make.add_argument(
        "--cue", help="the cue sheet (default: the set under inputs/external)"
    )
    make.add_argument("--output", default=str(ROOT / disc.MANIFEST))
    make.set_defaults(run=manifest)
    check = sub.add_parser("verify", help="check the dump, extracted files and images")
    check.add_argument("--no-images", action="store_true", help="skip the code images")
    check.set_defaults(run=verify)
    one = sub.add_parser("pack", help="pack one EMI archive")
    one.add_argument("folder", help="repo-relative extracted folder of the archive")
    one.add_argument("--output", required=True)
    one.add_argument(
        "--built", nargs=2, action="append", default=[], metavar=("SLOT", "IMAGE")
    )
    one.set_defaults(run=pack)
    again = sub.add_parser("rebuild", help="rebuild the disc from the packed archives")
    again.add_argument("--output", default="build/disc-rebuild", help="repo-relative")
    again.add_argument(
        "--build-dir",
        default=os.environ.get("BUILD_DIR", "build/cmake"),
        help="CMake build directory",
    )
    again.set_defaults(run=rebuild)
    args = parser.parse_args(argv)
    return args.run(args)


if __name__ == "__main__":
    raise SystemExit(run_main(main))
