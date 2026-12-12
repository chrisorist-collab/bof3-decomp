"""Verify each reviewed EMI target against the extracted disc and copy its payload."""

from __future__ import annotations

import os
import re
import tempfile
from pathlib import Path
from typing import Any

from bof3.core.hashing import file_digest
from bof3.core.io import read_json
from bof3.core.paths import BUILD
from bof3.resolve import load_target_manifests, normalize_target_id

TARGET_RE = re.compile(r"^(?P<archive>.+?)(?:\.EMI)?#(?P<slot>\d+)$", re.IGNORECASE)


def _split_id(identifier: str) -> tuple[str, int]:
    """Return ``(archive_id, slot)`` for a disc id or an EMI target id."""
    try:
        normalized = normalize_target_id(identifier)
    except ValueError:
        normalized = None
    if normalized is not None and normalized.value.startswith("emi/"):
        _, family, archive, slot = normalized.value.split("/", 3)
        return f"{family}/{archive}".upper(), int(slot)
    match = TARGET_RE.fullmatch(identifier.replace("\\", "/"))
    if match is None:
        raise ValueError("entry must look like BIN/BATTLE/BATTLE.EMI#3")
    archive = match.group("archive").removesuffix(".EMI")
    archive = archive[4:] if archive.upper().startswith("BIN/") else archive
    return archive.upper(), int(match.group("slot"))


def _payload_type(entry_type: int, asset_type: str) -> str:
    """Map the container type and any optional registry label to the payload kind."""
    if entry_type == 3 or asset_type in {"texture", "palette"}:
        return "image"
    if entry_type in {6, 7, 8, 10} or asset_type.startswith("audio-"):
        return "audio"
    return "ram" if entry_type == 0 else "unresolved"


def entry_for(root: Path, identifier: str) -> dict[str, Any]:
    """Return the extracted disc entry an identifier names."""
    archive_id, slot = _split_id(identifier)
    folder = root / BUILD / "disc" / "BIN" / archive_id
    manifest = folder / "emi.json"
    if not manifest.is_file():
        raise ValueError(f"missing extracted EMI archive: {manifest}")
    entries = read_json(manifest).get("entries", [])
    matches = [
        raw
        for raw in entries
        if isinstance(raw, dict) and int(raw.get("index") or 0) == slot
    ]
    if len(matches) != 1:
        raise ValueError(
            f"expected one extracted EMI entry for {identifier}; found {len(matches)}"
        )
    raw = matches[0]
    payload = folder / str(raw.get("name") or f"{slot}.bin")
    if not payload.is_file():
        raise ValueError(f"missing extracted EMI payload for {identifier}: {payload}")
    entry_type = int(raw.get("type") or 0)
    load_address = int(raw.get("ram_ptr") or 0)
    size = payload.stat().st_size
    return {
        "payload_path": payload,
        "load_address": load_address,
        "size": size,
        "payload_type": _payload_type(entry_type, raw.get("asset_type", "")),
    }


def verify_copy_relations(root: Path) -> list[dict[str, Any]]:
    """Return declared copies whose disc payload agrees with their source."""
    relations: list[dict[str, Any]] = []
    for manifest in load_target_manifests(root).values():
        if not manifest.copies:
            continue
        source = entry_for(root, manifest.disc_id)
        source_hash = file_digest(Path(source["payload_path"]), "sha256")
        source_size = int(source["size"])
        for copy in manifest.copies:
            entry = entry_for(root, copy.disc_id)
            digest = file_digest(Path(entry["payload_path"]), "sha256")
            if digest != source_hash:
                raise ValueError(
                    f"copy payload differs from its source: {copy.disc_id}"
                )
            if int(entry["load_address"]) != manifest.load_address:
                raise ValueError(
                    f"copy load address differs from its source: {copy.disc_id}"
                )
            if int(entry["size"]) != source_size:
                raise ValueError(f"copy size differs from its source: {copy.disc_id}")
            relations.append(
                {
                    "source": manifest.id.value,
                    "copy": copy.target.value,
                    "disc_id": copy.disc_id,
                    "payload_sha256": digest,
                    "load_address": manifest.load_address,
                    "size": source_size,
                }
            )
    return sorted(relations, key=lambda item: (item["source"], item["copy"]))


def _write_new(path: Path, content: bytes) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    if path.exists():
        raise ValueError(f"refusing to overwrite: {path}")
    descriptor, temporary_name = tempfile.mkstemp(
        dir=path.parent, prefix=f".{path.name}."
    )
    temporary = Path(temporary_name)
    try:
        with os.fdopen(descriptor, "wb") as stream:
            stream.write(content)
            stream.flush()
            os.fsync(stream.fileno())
        os.link(temporary, path)
    finally:
        temporary.unlink(missing_ok=True)


def materialize_reviewed_targets(*, root: Path) -> list[Path]:
    """Copy each reviewed EMI target's payload from the extracted disc."""
    verify_copy_relations(root)
    images: list[Path] = []
    for manifest in sorted(
        load_target_manifests(root).values(), key=lambda item: item.id.value
    ):
        if manifest.type != "emi":
            continue
        entry = entry_for(root, manifest.disc_id)
        if manifest.load_address != int(entry["load_address"]):
            raise ValueError(
                f"load address differs from {manifest.disc_id}: "
                f"manifest=0x{manifest.load_address:08X}, "
                f"payload=0x{int(entry['load_address']):08X}"
            )
        image = root / manifest.binary
        if not image.is_file():
            _write_new(image, Path(entry["payload_path"]).read_bytes())
        images.append(image)
    return images
