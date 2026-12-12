# SPDX-License-Identifier: MIT
# EMI table and packing adapted from emi/src/emi.rs and crates/rebof3-emi/src/pack.rs:
# https://github.com/raulcorreia7/bof3-player/commit/1f5ea0813551d552b3aca89a2b1f64bcb5099b3b
# https://github.com/raulcorreia7/bof3-tools/commit/8bdcf1ad72ca36719d61d9af21cce2a9d10534b8
# See ../LICENSE.MIT.
"""Extract and repack the sector-aligned EMI archives of the verified US disc."""

from __future__ import annotations

import json
from pathlib import Path
from struct import Struct

from bof3.core.io import is_safe_relative_path, read_json, write_atomic
from bof3.errors import Bof3Error

SECTOR = 0x800
MAGIC = b"MATH_TBL"
HEADER = Struct("<II8s")
ENTRY = Struct("<II4sHH")
MAX_ENTRIES = (SECTOR - HEADER.size) // ENTRY.size


def _padding(size: int) -> int:
    return (-size) % SECTOR


def extract(source: Path, folder: Path) -> None:
    """Write the numbered payloads and an EMI manifest for the matching build."""
    data = source.read_bytes()
    if len(data) < SECTOR:
        raise Bof3Error(f"emi: {source} has no table sector")
    count, version, magic = HEADER.unpack_from(data)
    if count > MAX_ENTRIES or magic != MAGIC:
        raise Bof3Error(f"emi: {source} has an invalid table")
    root = folder.resolve()
    if not root.is_relative_to(source.parent.resolve()):
        raise Bof3Error(f"emi: output folder escapes {source.parent}: {folder}")
    offset = SECTOR
    entries = []
    for index in range(count):
        at = HEADER.size + index * ENTRY.size
        size, pointer, first, kind, _ = ENTRY.unpack_from(data, at)
        end = offset + size
        if end > len(data):
            raise Bof3Error(f"emi: entry {index} in {source} is truncated")
        name = f"{index}.bin"
        write_atomic(root / name, data[offset:end])
        entries.append(
            {
                "first4": int.from_bytes(first, "little"),
                "index": index,
                "name": name,
                "ram_ptr": pointer,
                "size": size,
                "type": kind,
            }
        )
        offset = end + _padding(size)
    manifest = {"archive_version": version, "entries": entries, "version": 1}
    write_atomic(root / "emi.json", json.dumps(manifest, indent=2) + "\n")


def pack(folder: Path, output: Path, built: dict[int, Path]) -> None:
    """Pack the manifest's payloads, with built images substituted by table index."""
    root = folder.resolve()
    manifest = read_json(root / "emi.json")
    entries = manifest.get("entries")
    if not isinstance(entries, list) or not 1 <= len(entries) <= MAX_ENTRIES:
        raise Bof3Error(f"emi: {folder}/emi.json has an invalid entry count")
    table = bytearray(
        HEADER.pack(len(entries), manifest.get("archive_version", 0), MAGIC)
    )
    contents = bytearray()
    if built.keys() - range(len(entries)):
        raise Bof3Error(f"emi: replacement index out of range in {folder}")
    for index, item in enumerate(entries):
        if not isinstance(item, dict):
            raise Bof3Error(f"emi: invalid entry {index} in {folder}/emi.json")
        name = item.get("name")
        if item.get("index") != index or not is_safe_relative_path(name):
            raise Bof3Error(f"emi: invalid entry {index} in {folder}/emi.json")
        source = (root / name).resolve()
        if not source.is_relative_to(root):
            raise Bof3Error(f"emi: entry {index} resolves outside {root}")
        payload = built.get(index, source).read_bytes()
        table += ENTRY.pack(
            len(payload),
            item.get("ram_ptr", 0),
            payload[:4],
            item.get("type", 0),
            0x2E2E,
        )
        contents += payload
        contents += b"_" * _padding(len(payload))
    table += b"." * _padding(len(table))
    write_atomic(output, bytes(table + contents))
