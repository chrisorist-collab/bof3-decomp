# SPDX-License-Identifier: MIT
# CD sector checksums adapted from psx-formats/src/sector.rs at:
# https://github.com/raulcorreia7/bof3-player/commit/1f5ea0813551d552b3aca89a2b1f64bcb5099b3b
# See ../LICENSE.MIT.
"""Read and patch the raw Mode 2 data track described by the verified US disc manifest."""

from __future__ import annotations

from collections.abc import Mapping
from pathlib import Path
from typing import BinaryIO

from bof3.core.io import is_safe_relative_path, write_atomic
from bof3.errors import Bof3Error

RAW_SIZE = 2352
USER_AT = 24
USER_SIZE = 2048
USER_END = USER_AT + USER_SIZE
XA_AT = 16
XA_SIZE = RAW_SIZE - XA_AT
P_AT = USER_END + 4
Q_AT = P_AT + 172


def _edc_table() -> list[int]:
    table = []
    for value in range(256):
        for _ in range(8):
            value = (value >> 1) ^ (0xD8018001 if value & 1 else 0)
        table.append(value)
    return table


def _parity_tables() -> tuple[list[int], list[int]]:
    forward = [(value << 1) ^ (0x11D if value & 0x80 else 0) for value in range(256)]
    backward = [0] * 256
    for value, doubled in enumerate(forward):
        backward[value ^ doubled] = value
    return forward, backward


EDC = _edc_table()
FORWARD, BACKWARD = _parity_tables()


def _parity(
    data: memoryview, majors: int, minors: int, multiplier: int, step: int
) -> bytes:
    length = majors * minors
    out = bytearray(2 * majors)
    for major in range(majors):
        index = (major // 2) * multiplier + (major % 2)
        a, b = 0, 0
        for _ in range(minors):
            byte = data[index]
            index = (index + step) % length
            a = FORWARD[a ^ byte]
            b ^= byte
        a = BACKWARD[FORWARD[a] ^ b]
        out[major] = a
        out[majors + major] = a ^ b
    return bytes(out)


def _seal(sector: bytearray) -> None:
    checksum = 0
    for byte in sector[XA_AT:USER_END]:
        checksum = (checksum >> 8) ^ EDC[(checksum ^ byte) & 0xFF]
    sector[USER_END:P_AT] = checksum.to_bytes(4, "little")
    # The parity treats the sector address and mode as zero, and Q includes P.
    address = sector[12:XA_AT]
    sector[12:XA_AT] = b"\x00" * 4
    data = memoryview(sector)[12:]
    sector[P_AT:Q_AT] = _parity(data, 86, 24, 2, 86)
    sector[Q_AT:] = _parity(data, 52, 43, 86, 88)
    sector[12:XA_AT] = address


def _read_sector(track: BinaryIO, lba: int) -> bytes:
    track.seek(lba * RAW_SIZE)
    sector = track.read(RAW_SIZE)
    if len(sector) != RAW_SIZE or sector[15] != 2:
        raise Bof3Error(f"disc: sector {lba} is not a complete Mode 2 sector")
    return sector


def extract_files(manifest: dict, data_track: Path, folder: Path) -> None:
    """Extract the manifest's files from the verified track, keeping XA stream sectors raw."""
    root = folder.resolve()
    with data_track.open("rb") as track:
        for entry in manifest["iso"]["files"]:
            name, lba, size = entry["path"], entry["lba"], entry["size"]
            output = root / name
            if not is_safe_relative_path(
                name
            ) or not output.parent.resolve().is_relative_to(root):
                raise Bof3Error(f"disc: invalid output path {name!r}")
            first = _read_sector(track, lba)
            # The verified image includes a mixed-mode STR whose first sector is Form 1.
            offset, width = (
                (XA_AT, XA_SIZE) if name.endswith(".STR") else (USER_AT, USER_SIZE)
            )
            contents = bytearray(first[offset : offset + min(width, size)])
            for i in range(1, (size + width - 1) // width):
                sector = _read_sector(track, lba + i)
                contents += sector[offset : offset + min(width, size - len(contents))]
            write_atomic(output, bytes(contents))


def patch_files(
    manifest: dict, data_track: Path, replacements: Mapping[str, Path]
) -> None:
    """Replace fixed-size files and seal changed sectors in a copy of the verified track."""
    entries = {entry["path"]: entry for entry in manifest["iso"]["files"]}
    for name, source in replacements.items():
        if name not in entries:
            raise Bof3Error(f"disc: no file {name} in the manifest")
        want = entries[name]["size"]
        got = source.stat().st_size
        if want != got:
            raise Bof3Error(f"disc: {name} has size {got}, expected {want}")
    with data_track.open("r+b") as track:
        for name, source in replacements.items():
            lba = entries[name]["lba"]
            with source.open("rb") as stream:
                _patch_extent(track, lba, stream)


def _patch_extent(track: BinaryIO, lba: int, source: BinaryIO) -> None:
    while payload := source.read(USER_SIZE):
        sector = bytearray(_read_sector(track, lba))
        if sector[18] & 0x20:
            raise Bof3Error(f"disc: sector {lba} is an XA stream")
        end = USER_AT + len(payload)
        if sector[USER_AT:end] != payload:
            sector[USER_AT:end] = payload
            _seal(sector)
            track.seek(lba * RAW_SIZE)
            track.write(sector)
        lba += 1
