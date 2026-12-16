#!/usr/bin/env python3
"""Export a self-contained port manifest (``exports/port_manifest.json``) from committed config.

Usage: tools/build/port_manifest.py [--output FILE] [--check]

Describes every non-logo image (``exe/slus_004_22``, ``emi/etc/game/00``, and all EMI overlays)
together with the sorted SDK symbol list so downstream consumers (such as ``bof3-decomp-port``)
read one checked-in JSON file with zero dependency on ``bof3-decomp/tools/`` or ``splat.yaml``.
"""

from __future__ import annotations

import argparse
import bisect
import json
import re
import shutil
import subprocess
import sys
import tempfile
import tomllib
from pathlib import Path

_TOOLS = str(Path(__file__).resolve().parents[1])
if _TOOLS not in sys.path:
    sys.path.insert(0, _TOOLS)

from bof3.core.io import repo_layout, write_atomic
from bof3.link.symbols import imported_map, load
from bof3.resolve.layout import read_splat, source_stem
from bof3.resolve.module_id import extract_module_id
from bof3.resolve.registry import load_target_manifests
from build.emit_images import (
    CODE_TYPES,
    FUNC_NAME,
    FUNCTION_TYPE,
    IMPORTED,
    defined,
    layout_rows,
)

SDK_PROTO = re.compile(r"\b([A-Za-z_]\w*)\s*\(")
SDK_SOURCE = re.compile(r"\bLIB(API|C|C2|CARD|CD|ETC|GPU|GTE|GS|MATH|PRESS|SND|SPU)\b")
ADDR_SYM = re.compile(r"\bD_([0-9A-F]{8})\b")
FUNC_REF_SYM = re.compile(r"\b(func_([0-9A-F]{8}))\b")
C_COMMENT_RE = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)
RESIDENT_IMAGES = frozenset({"exe/slus_004_22", "emi/etc/game/00"})
DEFAULT_OUTPUT = Path("exports/port_manifest.json")
SCHEMA_VERSION = "bof3.port-manifest/v1"

_GROWN_GLOBAL_SPECS: dict[str, tuple[str, int, str]] = {
    # name -> (c_type, ps1_size_fallback, owning_target)
    "g_ScratchPad": ("ScratchPad", 0x400, "exe/slus_004_22"),
    "g_AreaCellPacketLists": (
        "AreaCellPacketList[56][6]",
        56 * 6 * 8,
        "exe/slus_004_22",
    ),
    "g_SysThreads": ("Thread[4]", 0x200, "exe/slus_004_22"),
    "g_SysCurrentThread": ("Thread*", 4, "exe/slus_004_22"),
    "g_GfxBuffers": ("GfxFrame[2]", 0x120, "exe/slus_004_22"),
    "g_GfxCurrentBuffer": ("GfxFrame*", 4, "exe/slus_004_22"),
    "g_ScrollActor": ("ScrollActor", 0x80, "exe/slus_004_22"),
    "g_SpawnedActors": ("SpawnedActor[20]", 20 * 0x74, "exe/slus_004_22"),
    "g_GfxOTHeads": ("OT_TYPE*[8]", 0x20, "exe/slus_004_22"),
    "g_GfxLayerLinks": ("OT_TYPE[2][GFX_LAYER_COUNT]", 64, "exe/slus_004_22"),
    "g_GfxPrimCursor": ("u8*", 4, "exe/slus_004_22"),
    "g_AreaRuntime": ("AreaRuntimePointers", 0x10, "exe/slus_004_22"),
    "g_PaletteFades": ("PaletteFade[32]", 32 * 0x0C, "exe/slus_004_22"),
    "g_PaletteAnimations": ("GraphicsPaletteAnimation[8]", 0x80, "exe/slus_004_22"),
    "g_Game": ("GameState", 0x450, "exe/slus_004_22"),
    "g_Battle": ("BattleState", 0xFC, "exe/slus_004_22"),
    "g_EmiHeaderEntryCount": ("u32*", 4, "exe/slus_004_22"),
    "g_SceneFlags": ("u32*", 4, "exe/slus_004_22"),
    "g_CurrentActor": ("Actor*", 4, "exe/slus_004_22"),
    "g_Actors": ("Actor[34]", 34 * 0x98, "exe/slus_004_22"),
    "g_PanelSortItems": ("PanelSortItem[100]", 100 * 0x0C, "exe/slus_004_22"),
    "g_ScriptActor": ("Actor*", 4, "exe/slus_004_22"),
    "g_ScriptState": ("ScriptState*", 4, "exe/slus_004_22"),
    "g_AreaDrawActors": ("Actor*[30]", 30 * 4, "exe/slus_004_22"),
    "g_AreaGridActors": ("sptr[40]", 40 * 4, "exe/slus_004_22"),
    "g_UIPanelTasks": ("MenuPanelTask[22]", 0x318, "exe/slus_004_22"),
    "g_UIPanelCurrent": ("MenuPanelTask*", 4, "exe/slus_004_22"),
    "g_UIMessageState": ("MessageState", 0x38, "exe/slus_004_22"),
    "g_AreaMap": ("AreaMap", 0x0C, "exe/slus_004_22"),
    "g_AreaCellDrawHandlers": ("CellDrawCallback[77]", 77 * 4, "exe/slus_004_22"),
    "g_BundleOpcodes": ("BundleOpcodeCallback[7]", 7 * 4, "exe/slus_004_22"),
    "g_AreaLoads": ("AreaLoad* const[200]", 200 * 4, "exe/slus_004_22"),
    "g_EncounterZones": ("const EncounterZone* const[200]", 200 * 4, "exe/slus_004_22"),
    "g_AreaMusicChoices": ("ScriptList[15]", 15 * 8, "exe/slus_004_22"),
    "g_SndXACues": ("u16*[3]", 3 * 4, "exe/slus_004_22"),
    "g_CharMasterModifiers": ("u8*[17]", 17 * 4, "exe/slus_004_22"),
    "g_ItemCategoryLabelPointers": ("u8*[5]", 5 * 4, "emi/etc/game/00"),
    "g_ScenarioHandlers": ("ScenarioHandlers*[20]", 20 * 4, "emi/etc/game/00"),
    "g_ScenarioRunHandlers": ("Callback*[20]", 20 * 4, "emi/etc/game/00"),
    "g_ScenarioDispatchHandlers": ("Callback*[20]", 20 * 4, "emi/etc/game/00"),
    "g_SceneObjects": ("SceneActorCallback[66]", 66 * 4, "emi/etc/game/00"),
    "g_EncounterBuildActor": ("ActorBase", 0x74, "emi/etc/game/00"),
    "D_80148A50": ("u8[2 * 4 * SS_SEQ_TABSIZ]", 1376, "exe/slus_004_22"),
    "D_8018E268": ("u8[2 * 4 * SS_SEQ_TABSIZ]", 1376, "exe/slus_004_22"),
    "g_ShopActiveStock": ("u8*", 4, "emi/etc/shop/00"),
    "D_801DA048": ("Actor", 0x78, "emi/etc/shisu/00"),
    "D_801DA0C0": ("Actor", 0x78, "emi/etc/shisu/00"),
    "D_801F2948": ("u8*", 4, "emi/etc/commu00/00"),
    "g_BattleActorTurn": ("BattleTurn*", 4, "emi/battle/battle/03"),
    "D_801EB4DC": ("BattleEventSlot*", 4, "emi/battle/battle/03"),
    "g_BattleEffectBattler": ("PartyMember*", 4, "emi/battle/battle/03"),
    "g_BattleCurrentEnemy": ("EnemyBattler*", 4, "emi/battle/battle/03"),
    "g_BattleEventSlots": ("BattleEventSlot[8]", 8 * 0x0C, "emi/battle/battle/03"),
    "g_BattleEnemyBattlers": ("EnemyBattler[8]", 8 * 0x118, "emi/battle/battle/03"),
    "D_801EC2E0": ("BattleEffect*", 4, "emi/battle/battle/03"),
    "g_BattleEffects": ("BattleEffect[48]", 48 * 0x78, "emi/battle/battle/03"),
}

_GROWN_FIXED_ADDRS: dict[str, int] = {
    "D_80148A50": 0x80148A50,
    "D_8018E268": 0x8018E268,
    "g_ShopActiveStock": 0x8018E7CC,
    "D_801DA048": 0x801DA048,
    "D_801DA0C0": 0x801DA0C0,
    "D_801EB4DC": 0x801EB4DC,
    "D_801EC2E0": 0x801EC2E0,
    "D_801F2948": 0x801F2948,
}

_ACTOR_BASE_OFFSETS: dict[int, str] = {
    0x00: "header.flags",
    0x01: "header.mode",
    0x02: "header.step",
    0x03: "vars[0]",
    0x04: "vars[1]",
    0x05: "vars[2]",
    0x06: "vars[3]",
    0x07: "option_flags",
    0x08: "direction",
    0x09: "timer",
    0x0A: "counter",
    0x0B: "param.value",
    0x0C: "vel.x",
    0x10: "vel.y",
    0x14: "vel.z",
    0x18: "args[0]",
    0x1C: "args[1]",
    0x20: "gravity",
    0x24: "active_flags",
    0x2E: "screen_x",
    0x30: "screen_y",
    0x32: "sort_key",
    0x34: "pos.x.fixed",
    0x36: "pos.x.part.integer",
    0x38: "pos.y.fixed",
    0x3A: "pos.y.part.integer",
    0x3C: "pos.z.fixed",
    0x3E: "pos.z.part.integer",
    0x40: "scale.x",
    0x44: "scale.y",
    0x4A: "anim_delay",
    0x4B: "script_record",
    0x4C: "sprite_section",
    0x50: "script",
    0x54: "range_54.raw",
    0x58: "script_pc",
    0x5A: "frame_cells",
    0x5C: "tint.rgb.flags",
    0x5D: "tint.rgb.r",
    0x5E: "tint.rgb.g",
    0x5F: "tint.rgb.b",
    0x60: "screen_depth",
    0x70: "voice_flags.raw",
}

_ACTOR_TAIL_OFFSETS: dict[int, str] = {
    0x74: "interaction_flags",
    0x75: "timer_75",
    0x76: "script_count",
    0x77: "script_index",
    0x78: "move_mode",
    0x79: "target_direction",
    0x7A: "callback_index",
    0x7B: "move_timer",
    0x7C: "message_id",
    0x7E: "script_cursor",
    0x80: "walk_dest_x",
    0x84: "walk_dest_y",
    0x88: "best_dist_sq",
    0x8C: "ext.bounds.half_width",
    0x8E: "ext.bounds.half_height",
    0x90: "roll_90",
    0x92: "fish_row",
    0x93: "fade_slot",
    0x94: "action_index",
    0x95: "selector_context",
}

_SCROLL_SCRIPT_OFFSETS: dict[int, str] = {
    0x74: "script_state.flags",
    0x75: "script_state.wait_timer",
    0x76: "script_state.count",
    0x77: "script_state.script_index",
    0x78: "script_state.move_mode",
    0x79: "script_state.direction",
    0x7A: "script_state.callback_index",
    0x7B: "script_state.steps",
    0x7C: "script_state.message_id",
    0x7E: "script_state.cursor",
}

_SPAWNED_ACTOR_OFFSETS: dict[int, str] = {
    0x00: "header.flags",
    0x01: "header.mode",
    0x02: "header.step",
    0x03: "sub_step",
    0x04: "slot_index",
    0x05: "type",
    0x06: "area_slot",
    0x07: "owner_slot",
    0x08: "direction",
    0x09: "layer",
    0x0A: "counter",
    0x0B: "link",
    0x0C: "vx",
    0x10: "selection",
    0x14: "vz",
    0x18: "counter_18",
    0x1C: "counter_1C",
    0x20: "gravity",
    0x24: "active_flags",
    0x27: "clut_select",
    0x28: "palette_8bit",
    0x29: "draw_layer",
    0x2C: "script_section",
    0x2E: "screen_x",
    0x30: "screen_y",
    0x34: "pos.x.fixed",
    0x36: "pos.x.part.integer",
    0x38: "pos.y.fixed",
    0x3A: "pos.y.part.integer",
    0x3C: "pos.z.fixed",
    0x3E: "pos.z.part.integer",
    0x4A: "anim_delay",
    0x4B: "script_record",
    0x4C: "sprite_section",
    0x50: "script",
    0x54: "range_54.raw",
    0x58: "script_pc",
    0x5A: "frame_cells",
    0x5C: "tint.rgb.flags",
    0x5D: "tint.rgb.r",
    0x5E: "tint.rgb.g",
    0x5F: "tint.rgb.b",
    0x64: "camera_angle.x",
    0x68: "camera_angle.y",
    0x6C: "camera_angle.z",
}

_PARTY_MEMBER_OFFSETS: dict[int, str] = {
    0x00: "header.flags",
    0x01: "header.mode",
    0x02: "header.step",
    0x03: "sub.vars",
    0x04: "pick.vars",
    0x05: "slot",
    0x08: "facing",
    0x09: "arg.vars",
    0x0A: "timer",
    0x0B: "param.vars",
    0x2E: "screen_x.value",
    0x30: "screen_y.value",
    0x32: "depth",
    0x34: "pos.x.fixed",
    0x38: "pos.y.fixed",
    0x3C: "pos.z.fixed",
    0x4A: "anim_delay",
    0x58: "script_pc",
    0x5D: "tint.rgb.r",
    0x70: "speed",
    0x74: "chr.name[0]",
    0x79: "chr.character_id",
    0x80: "chr.status",
    0x88: "chr.hp",
    0x8A: "chr.ap",
    0x90: "chr.stats.max_hp",
    0x92: "chr.stats.max_ap",
    0x94: "chr.stats.power",
    0x118: "u.field.flags",
    0x11A: "u.turn.command.id",
    0x11C: "u.turn.hp_change",
    0x11E: "u.turn.ap_change",
    0x120: "u.turn.target_flags",
    0x122: "u.turn.choice",
    0x124: "u.turn.damage_flags.value",
    0x128: "u.turn.action_flags.value",
    0x12C: "status.stat_multipliers[0]",
    0x12D: "status.stat_multipliers[1]",
    0x12E: "status.stat_multipliers[2]",
    0x12F: "status.stat_multipliers[3]",
    0x130: "status.stat_multipliers[4]",
    0x131: "status.stat_multipliers[5]",
    0x132: "status.stat_multipliers[6]",
    0x133: "status.stat_multipliers[7]",
    0x13C: "character_index",
}

_GAME_TAIL_OFFSETS: dict[int, str] = {
    0x3C0: "current",
    0x3C4: "party_size",
    0x3C5: "battle_order",
    0x3C6: "action_cooldown",
    0x3C8: "flags",
    0x3CA: "walk_flags",
    0x3CC: "input",
    0x3D0: "gather.active",
    0x3D1: "gather.mode",
    0x3D2: "gather.member_index",
    0x3D4: "gather.origin_x.part.fraction",
    0x3D6: "gather.origin_x.part.integer",
    0x3D8: "gather.origin_y.part.fraction",
    0x3DA: "gather.origin_y.part.integer",
}

_BATTLE_STATE_OFFSETS: dict[int, str] = {
    0x07: "cursor.gene.row",
    0x0E: "member_index",
    0x16: "command_order[0]",
    0x96: "active_screen_x",
    0x98: "active_screen_y",
    0x9A: "active_screen_depth",
    0xA6: "target_screen_x",
    0xA8: "target_screen_y",
    0xAA: "target_screen_depth",
    0xAC: "selected_actor",
    0xB0: "active_turn",
    0xBC: "actor_self",
    0xD0: "step_counter",
    0xD2: "level",
    0xD4: "level_shown",
    0xD8: "gene_ap_cost",
    0xDA: "preemptive_turn_active",
    0xDE: "work",
    0xE2: "pending_slot_flags",
    0xE8: "ap_cost",
    0xED: "last_action",
    0xF0: "round",
    0xFA: "wake_cure_flags",
}

_PANEL_TASK_OFFSETS: dict[int, str] = {
    0x00: "active",
    0x01: "panel",
    0x02: "mode",
    0x03: "state",
    0x04: "pos.vx",
    0x06: "pos.vy",
    0x08: "v.vars[0]",
    0x09: "v.vars[1]",
    0x0A: "v.vars[2]",
    0x0B: "v.vars[3]",
    0x0C: "v.vars[4]",
    0x0D: "flags",
    0x0E: "ap_extra_bar",
    0x0F: "layer",
    0x10: "u.addr.cells[0]",
    0x12: "u.addr.cells[1]",
    0x14: "u.addr.cells[2]",
    0x16: "u.addr.cells[3]",
    0x18: "u.addr.cells[4]",
    0x1A: "u.addr.cells[5]",
    0x1C: "u.addr.cells[6]",
    0x1E: "u.addr.cells[7]",
    0x20: "item_table",
}

_MESSAGE_STATE_OFFSETS: dict[int, str] = {
    0x00: "state",
    0x01: "step",
    0x02: "choice_mode",
    0x03: "choice_step",
    0x04: "flags",
    0x06: "count",
    0x07: "return_count",
    0x08: "request",
    0x0A: "choice_timer",
    0x0C: "entry",
    0x10: "cursor",
    0x14: "return_cursor",
    0x18: "phase",
    0x19: "index",
    0x1A: "dx",
    0x1B: "dy",
    0x1C: "window.text.x",
    0x1E: "window.text.y",
    0x20: "window.origin.x",
    0x22: "window.origin.y",
    0x24: "window.step_id",
    0x25: "window.panel_index",
    0x26: "window.last_row",
    0x27: "window.selection_index",
    0x28: "window.cue_counter",
    0x2A: "window.cue_timer",
    0x2E: "panel_placement",
    0x2F: "choice_row_y[0]",
    0x37: "pad_37",
}

_SCRATCH_PAD_OFFSETS: dict[int, str] = {
    0x00: "cells.bytes[0]",
    0x10: "area_load_record",
    0x14: "vectors[0].vx",
    0x34: "screen[0]",
    0x38: "screen[2]",
    0x3A: "screen[3]",
    0x3C: "screen[4]",
    0x40: "rim_screen.xy[0]",
    0x44: "self",
    0x48: "work[0]",
}

_THREAD_OFFSETS: dict[int, str] = {
    0x00: "state",
    0x04: "entry",
    0x50: "tail.game_entry.state",
    0x52: "tail.game_entry.substate",
    0x70: "tail.game_entry.request",
}

_AREA_MAP_OFFSETS: dict[int, str] = {
    0x00: "cell_codes",
    0x04: "tile_origin_x",
    0x06: "tile_origin_y",
    0x08: "grid_column",
    0x0A: "grid_row",
}

_GROWN_ELEM_OFFSETS: dict[str, dict[int, str]] = {
    "g_ScratchPad": _SCRATCH_PAD_OFFSETS,
    "g_AreaCellPacketLists": {0x00: "head", 0x04: "tail"},
    "g_SysThreads": _THREAD_OFFSETS,
    "g_ScrollActor": {
        **{off: f"base.{name}" for off, name in _ACTOR_BASE_OFFSETS.items()},
        **_SCROLL_SCRIPT_OFFSETS,
    },
    "g_SpawnedActors": _SPAWNED_ACTOR_OFFSETS,
    "g_Game": {
        **{
            m_idx * 0x140 + off: f"members[{m_idx}].{name}"
            for m_idx in range(3)
            for off, name in _PARTY_MEMBER_OFFSETS.items()
        },
        **_GAME_TAIL_OFFSETS,
        **{
            0x3DC + off: f"indicator.{name}"
            for off, name in _ACTOR_BASE_OFFSETS.items()
        },
    },
    "g_Battle": _BATTLE_STATE_OFFSETS,
    "g_Actors": {**_ACTOR_BASE_OFFSETS, **_ACTOR_TAIL_OFFSETS},
    "g_PanelSortItems": {0x00: "primitive", 0x04: "z", 0x06: "tagged_z", 0x08: "work"},
    "g_UIPanelTasks": _PANEL_TASK_OFFSETS,
    "g_UIMessageState": _MESSAGE_STATE_OFFSETS,
    "g_AreaMap": _AREA_MAP_OFFSETS,
    "g_AreaMusicChoices": {0x00: "list", 0x04: "count"},
    "g_EncounterBuildActor": _ACTOR_BASE_OFFSETS,
}

_ARRAY_DIM_RE = re.compile(r"\[([^\]]+)\]")


def _classify_grown_type(c_type: str, ps1_size: int) -> tuple[str, list[int], int]:
    """Classify a grown global C type into ``(kind, dims, elem_size)``."""
    raw_dims = _ARRAY_DIM_RE.findall(c_type)
    base = _ARRAY_DIM_RE.sub("", c_type).strip()
    dims: list[int] = []
    for d in raw_dims:
        if d.strip().isdigit():
            dims.append(int(d.strip()))
    total_elems = 1
    for d in dims:
        total_elems *= d
    is_ptr_base = "*" in base or base.endswith("Callback") or base == "sptr"
    if not raw_dims:
        if is_ptr_base:
            return "ptr", [], 4
        return "struct", [], ps1_size
    if base in ("u8", "s8", "char") and not is_ptr_base:
        return "bytes", dims if dims else [ps1_size], 1
    if is_ptr_base:
        return "ptr_array", dims, 4
    elem_size = ps1_size // total_elems if total_elems else ps1_size
    return "struct_array", dims, elem_size


def _grown_struct_layouts(
    grown_globals: list[dict[str, object]],
    aliases: dict[str, dict[str, object]],
) -> dict[str, dict[str, object]]:
    """Build complete subfield layout metadata for every grown global."""
    aliases_by_parent: dict[str, list[tuple[int, str]]] = {}
    for entry in aliases.values():
        parent = str(entry.get("parent", ""))
        if not parent:
            continue
        aliases_by_parent.setdefault(parent, []).append(
            (int(entry["addr"]), str(entry["field"]))  # type: ignore[arg-type]
        )

    out: dict[str, dict[str, object]] = {}
    for g in grown_globals:
        name = str(g["name"])
        addr = int(g["addr"])  # type: ignore[arg-type]
        size = int(g["size"])  # type: ignore[arg-type]
        c_type = str(g["type"])
        owner = _GROWN_GLOBAL_SPECS.get(name, ("", 0, ""))[2]
        kind, dims, elem_size = _classify_grown_type(c_type, size)
        field_map: dict[int, str] = dict(_GROWN_ELEM_OFFSETS.get(name, {}))
        if kind == "struct":
            prefix = f"{name}."
            for a_addr, a_field in sorted(aliases_by_parent.get(name, ())):
                off = a_addr - addr
                if 0 <= off < size and a_field.startswith(prefix):
                    field_map.setdefault(off, a_field[len(prefix) :])
        fields = [[off, expr] for off, expr in sorted(field_map.items())]
        out[name] = {
            "addr": addr,
            "dims": dims,
            "elem_size": elem_size,
            "fields": fields,
            "kind": kind,
            "owner": owner,
            "size": size,
            "type": c_type,
        }
    return out


def _data_only_overlays(images: list[dict[str, object]]) -> list[dict[str, object]]:
    """Return sorted descriptors for every overlay with zero functions."""
    out: list[dict[str, object]] = []
    for img in images:
        if img["funcs"]:  # type: ignore[index]
            continue
        code = img["code"]  # type: ignore[index]
        out.append(
            {
                "disc_id": img["disc_id"],
                "has_c_units": bool(img["units"]),
                "id": img["id"],
                "load": img["load"],
                "module_id": img["module_id"],
                "size": int(code[1]) - int(code[0]),  # type: ignore[index]
            }
        )
    return sorted(out, key=lambda r: str(r["id"]))


def _overlay_slots(
    images: list[dict[str, object]],
) -> dict[str, list[dict[str, object]]]:
    """Group non-resident overlays by PS1 load address for static slot-table emission."""
    grouped: dict[int, list[dict[str, object]]] = {}
    for img in images:
        img_id = str(img["id"])
        if img_id in RESIDENT_IMAGES:
            continue
        load = int(img["load"])  # type: ignore[arg-type]
        code = img["code"]  # type: ignore[index]
        grouped.setdefault(load, []).append(
            {
                "data_only": not bool(img["funcs"]),
                "disc_id": img["disc_id"],
                "id": img_id,
                "module_id": img["module_id"],
                "size": int(code[1]) - int(code[0]),  # type: ignore[index]
            }
        )
    out: dict[str, list[dict[str, object]]] = {}
    for load in sorted(grouped):
        rows = sorted(
            grouped[load],
            key=lambda r: (
                r["module_id"] is None,
                int(r["module_id"]) if r["module_id"] is not None else 0,  # type: ignore[arg-type]
                str(r["id"]),
            ),
        )
        out[f"0x{load:08X}"] = rows
    return out


def _resolve_grown_addr(addr: int) -> tuple[str, str, int | None] | None:
    """Resolve an address inside a pointer-bearing resident struct to ``(parent, c_field, ptr_index)``."""
    # g_ScratchPad (0x1F800000..0x1F800400)
    if 0x1F800000 <= addr < 0x1F800400:
        sub = addr - 0x1F800000
        if 0x00 <= sub < 0x10:
            return "g_ScratchPad", f"g_ScratchPad.cells.bytes[{sub}]", None
        if sub == 0x10:
            return "g_ScratchPad", "g_ScratchPad.area_load_record", None
        if 0x14 <= sub < 0x34:
            v_idx, v_sub = divmod(sub - 0x14, 8)
            v_mem = {0: "vx", 2: "vy", 4: "vz", 6: "pad"}.get(v_sub)
            if v_mem is not None:
                return "g_ScratchPad", f"g_ScratchPad.vectors[{v_idx}].{v_mem}", None
            return (
                "g_ScratchPad",
                f"((u8*)&g_ScratchPad.vectors[{v_idx}])[{v_sub}]",
                None,
            )
        if 0x34 <= sub < 0x40:
            if (sub - 0x34) % 2 == 0:
                return "g_ScratchPad", f"g_ScratchPad.screen[{(sub - 0x34) // 2}]", None
            return "g_ScratchPad", f"((u8*)g_ScratchPad.screen)[{sub - 0x34}]", None
        if 0x40 <= sub < 0x44:
            return (
                "g_ScratchPad",
                f"g_ScratchPad.rim_screen.xy[{(sub - 0x40) // 2}]",
                None,
            )
        if sub == 0x44:
            return "g_ScratchPad", "g_ScratchPad.self", None
        if 0x48 <= sub < 0x400:
            return "g_ScratchPad", f"g_ScratchPad.work[{sub - 0x48}]", None
    # g_AreaCellPacketLists[56][6] (0x80142CC0..0x80143740)
    if 0x80142CC0 <= addr < 0x80143740:
        row, rem = divmod(addr - 0x80142CC0, 0x30)
        col, sub = divmod(rem, 8)
        if sub == 0:
            return (
                "g_AreaCellPacketLists",
                f"g_AreaCellPacketLists[{row}][{col}].head",
                None,
            )
        if sub == 4:
            return (
                "g_AreaCellPacketLists",
                f"g_AreaCellPacketLists[{row}][{col}].tail",
                None,
            )
    # g_SysThreads[4] (0x80143B40..0x80143D40)
    if 0x80143B40 <= addr < 0x80143D40:
        idx, sub = divmod(addr - 0x80143B40, 0x80)
        if sub == 0x00:
            return "g_SysThreads", f"g_SysThreads[{idx}].state", None
        if sub == 0x04:
            return "g_SysThreads", f"g_SysThreads[{idx}].entry", None
        if sub == 0x50:
            return "g_SysThreads", f"g_SysThreads[{idx}].tail.game_entry.state", None
        if sub == 0x52:
            return "g_SysThreads", f"g_SysThreads[{idx}].tail.game_entry.substate", None
        if sub == 0x70:
            return "g_SysThreads", f"g_SysThreads[{idx}].tail.game_entry.request", None
        if 0x71 <= sub < 0x80:
            return (
                "g_SysThreads",
                f"g_SysThreads[{idx}].tail.game_entry.pad_29[{sub - 0x71}]",
                None,
            )
    # g_ScrollActor (0x80143F48..0x80143FC8)
    if 0x80143F48 <= addr < 0x80143FC8:
        sub = addr - 0x80143F48
        if sub < 0x74:
            member = _ACTOR_BASE_OFFSETS.get(sub)
            if member is not None:
                return "g_ScrollActor", f"g_ScrollActor.base.{member}", None
            return "g_ScrollActor", f"((u8*)&g_ScrollActor.base)[{sub}]", None
        member = _SCROLL_SCRIPT_OFFSETS.get(sub)
        if member is not None:
            return "g_ScrollActor", f"g_ScrollActor.{member}", None
        return (
            "g_ScrollActor",
            f"((u8*)&g_ScrollActor.script_state)[{sub - 0x74}]",
            None,
        )
    # g_SpawnedActors[20] (0x80143FC8..0x801448D8, 20 * 0x74)
    if 0x80143FC8 <= addr < 0x801448D8:
        idx, sub = divmod(addr - 0x80143FC8, 0x74)
        member = _SPAWNED_ACTOR_OFFSETS.get(sub)
        if member is not None:
            return "g_SpawnedActors", f"g_SpawnedActors[{idx}].{member}", None
        return "g_SpawnedActors", f"((u8*)&g_SpawnedActors[{idx}])[{sub}]", None
    # g_GfxOTHeads[8] (0x801459D0..0x801459F0)
    if 0x801459D0 <= addr < 0x801459F0 and (addr - 0x801459D0) % 4 == 0:
        idx = (addr - 0x801459D0) // 4
        return "g_GfxOTHeads", f"g_GfxOTHeads[{idx}]", idx
    # g_Game (0x80145E90..0x801462E0)
    if 0x80145E90 <= addr < 0x801462E0:
        sub = addr - 0x80145E90
        if sub < 0x3C0:
            m_idx, m_sub = divmod(sub, 0x140)
            member = _PARTY_MEMBER_OFFSETS.get(m_sub)
            if member is not None:
                return "g_Game", f"g_Game.members[{m_idx}].{member}", None
            if 0x74 <= m_sub < 0x118:
                return (
                    "g_Game",
                    f"((u8*)&g_Game.members[{m_idx}].chr)[{m_sub - 0x74}]",
                    None,
                )
            return "g_Game", f"((u8*)&g_Game.members[{m_idx}])[{m_sub}]", None
        member = _GAME_TAIL_OFFSETS.get(sub)
        if member is not None:
            return "g_Game", f"g_Game.{member}", None
        if 0x3DC <= sub < 0x450:
            member = _ACTOR_BASE_OFFSETS.get(sub - 0x3DC)
            if member is not None:
                return "g_Game", f"g_Game.indicator.{member}", None
            return "g_Game", f"((u8*)&g_Game.indicator)[{sub - 0x3DC}]", None
    # g_Battle (0x801462E0..0x801463DC)
    if 0x801462E0 <= addr < 0x801463DC:
        sub = addr - 0x801462E0
        member = _BATTLE_STATE_OFFSETS.get(sub)
        if member is not None:
            return "g_Battle", f"g_Battle.{member}", None
        return "g_Battle", f"((u8*)&g_Battle)[{sub}]", None
    # g_Actors (0x80146888..0x80147CB8, 34 * 0x98)
    if 0x80146888 <= addr < 0x80147CB8:
        idx, sub = divmod(addr - 0x80146888, 0x98)
        member = _ACTOR_BASE_OFFSETS.get(sub) or _ACTOR_TAIL_OFFSETS.get(sub)
        if member is not None:
            return "g_Actors", f"g_Actors[{idx}].{member}", None
        return "g_Actors", f"((u8*)&g_Actors[{idx}])[{sub}]", None
    # g_PanelSortItems PanelSortItem[100] (0x80147D08..0x801481B8, stops before D_801481B8 MATRIX)
    if 0x80147D08 <= addr < 0x801481B8:
        idx, sub = divmod(addr - 0x80147D08, 0x0C)
        if sub == 0:
            return "g_PanelSortItems", f"g_PanelSortItems[{idx}]", None
        if sub == 4:
            return "g_PanelSortItems", f"g_PanelSortItems[{idx}].z", None
        if sub == 6:
            return "g_PanelSortItems", f"g_PanelSortItems[{idx}].tagged_z", None
        if sub == 8:
            return "g_PanelSortItems", f"g_PanelSortItems[{idx}].work", None
    # g_UIPanelTasks[22] (0x80148330..0x80148648)
    if 0x80148330 <= addr < 0x80148648:
        idx, sub = divmod(addr - 0x80148330, 0x24)
        member = _PANEL_TASK_OFFSETS.get(sub)
        if member is not None:
            return "g_UIPanelTasks", f"g_UIPanelTasks[{idx}].{member}", None
        if 0x10 <= sub < 0x20:
            return (
                "g_UIPanelTasks",
                f"((u8*)&g_UIPanelTasks[{idx}].u.addr)[{sub - 0x10}]",
                None,
            )
        return "g_UIPanelTasks", f"((u8*)&g_UIPanelTasks[{idx}])[{sub}]", None
    # g_UIMessageState (0x801490A0..0x801490D8)
    if 0x801490A0 <= addr < 0x801490D8:
        sub = addr - 0x801490A0
        member = _MESSAGE_STATE_OFFSETS.get(sub)
        if member is not None:
            return "g_UIMessageState", f"g_UIMessageState.{member}", None
        if 0x2C <= sub < 0x2E:
            return "g_UIMessageState", f"g_UIMessageState.pad_2C[{sub - 0x2C}]", None
        if 0x2F <= sub < 0x37:
            return (
                "g_UIMessageState",
                f"g_UIMessageState.choice_row_y[{sub - 0x2F}]",
                None,
            )
    # g_AreaDrawActors[30] (0x80148214..0x8014828C)
    if 0x80148214 <= addr < 0x8014828C and (addr - 0x80148214) % 4 == 0:
        idx = (addr - 0x80148214) // 4
        return "g_AreaDrawActors", f"g_AreaDrawActors[{idx}]", idx
    # g_AreaGridActors[40] (0x8014828C..0x8014832C)
    if 0x8014828C <= addr < 0x8014832C and (addr - 0x8014828C) % 4 == 0:
        idx = (addr - 0x8014828C) // 4
        return "g_AreaGridActors", f"g_AreaGridActors[{idx}]", idx
    # g_BundleOpcodes[7] (0x8017F8F0..0x8017F90C)
    if 0x8017F8F0 <= addr < 0x8017F90C and (addr - 0x8017F8F0) % 4 == 0:
        idx = (addr - 0x8017F8F0) // 4
        return "g_BundleOpcodes", f"g_BundleOpcodes[{idx}]", idx
    # g_AreaMusicChoices ScriptList[15] (0x80181E40..0x80181EB8)
    if 0x80181E40 <= addr < 0x80181EB8:
        idx, sub = divmod(addr - 0x80181E40, 8)
        if sub == 0:
            return "g_AreaMusicChoices", f"g_AreaMusicChoices[{idx}].list", None
        if sub == 4:
            return "g_AreaMusicChoices", f"g_AreaMusicChoices[{idx}].count", None
    # g_EncounterBuildActor ActorBase (0x801CD8D0..0x801CD944)
    if 0x801CD8D0 <= addr < 0x801CD944:
        sub = addr - 0x801CD8D0
        member = _ACTOR_BASE_OFFSETS.get(sub)
        if member is not None:
            return "g_EncounterBuildActor", f"g_EncounterBuildActor.{member}", None
        return "g_EncounterBuildActor", f"((u8*)&g_EncounterBuildActor)[{sub}]", None
    return None


def _aliases(root: Path, tables: dict) -> dict[str, dict[str, object]]:
    """Build ``{"0xADDR": {"field": ..., "parent": ..., "symbol": ...}}`` for subfield aliases."""
    out: dict[str, dict[str, object]] = {}
    # 1. Explicit `field = "..."` annotations in config/symbols/*.toml (slus wins on ties).
    ordered_targets = sorted(
        tables, key=lambda t: (0 if t == "exe/slus_004_22" else 1, t)
    )
    for target in ordered_targets:
        for e in tables[target]:
            if not e.field:
                continue
            key = f"0x{e.addr:08X}"
            if key in out:
                continue
            parent = e.field.split(".", 1)[0].split("[", 1)[0]
            if parent not in _GROWN_GLOBAL_SPECS:
                continue
            out[key] = {
                "addr": e.addr,
                "field": e.field,
                "parent": parent,
                "symbol": e.name,
            }
    # 2. Named resident symbols inside grown spans (e.g. g_BundleRecordOpcodes, g_PanelSortItems, D_801459E8).
    for target in ("exe/slus_004_22", "emi/etc/game/00"):
        for e in tables.get(target, ()):
            if e.type == "func" or e.name in _GROWN_GLOBAL_SPECS:
                continue
            key = f"0x{e.addr:08X}"
            if key in out:
                continue
            resolved = _resolve_grown_addr(e.addr)
            if resolved is not None:
                parent, field, ptr_idx = resolved
                row: dict[str, object] = {
                    "addr": e.addr,
                    "field": field,
                    "parent": parent,
                    "symbol": e.name,
                }
                if ptr_idx is not None:
                    row["index"] = ptr_idx
                    row["ptr_stride"] = True
                out[key] = row
    # 3. Any D_<HEX> address-named symbol referenced in src/ or include/ inside grown structs.
    seen_addrs: set[int] = set()
    for base in (root / "src", root / "include"):
        if not base.is_dir():
            continue
        for path in base.rglob("*"):
            if path.suffix not in (".c", ".h") or not path.is_file():
                continue
            for m in ADDR_SYM.finditer(path.read_text(errors="replace")):
                seen_addrs.add(int(m[1], 16))
    for addr in sorted(seen_addrs):
        key = f"0x{addr:08X}"
        if key in out:
            continue
        resolved = _resolve_grown_addr(addr)
        if resolved is not None:
            parent, field, ptr_idx = resolved
            row = {
                "addr": addr,
                "field": field,
                "parent": parent,
                "symbol": f"D_{addr:08X}",
            }
            if ptr_idx is not None:
                row["index"] = ptr_idx
                row["ptr_stride"] = True
            out[key] = row
    return out


def _grown_globals(tables: dict) -> list[dict[str, object]]:
    """Export pointer-bearing resident globals whose host size exceeds their PS1 size."""
    if not tables:
        return []
    by_target = {
        t: {e.name: e for e in tables.get(t, ())}
        for t in ("exe/slus_004_22", "emi/etc/game/00", "emi/battle/battle/03")
    }
    out: list[dict[str, object]] = []
    for name, (c_type, fallback_size, target) in _GROWN_GLOBAL_SPECS.items():
        entry = by_target.get(target, {}).get(name)
        addr = entry.addr if entry is not None else _GROWN_FIXED_ADDRS.get(name)
        if addr is None:
            continue
        size = entry.size if (entry is not None and entry.size) else fallback_size
        out.append(
            {
                "addr": addr,
                "name": name,
                "size": size,
                "type": c_type,
            }
        )
    return sorted(out, key=lambda row: int(row["addr"]))  # type: ignore[arg-type]


_PTR_ARRAY_DEF = re.compile(
    r"^\s*(?:static\s+)?(?:(?:const|PORT\(\s*const\s*\))\s+)?(?:(?:[A-Za-z_]*Callback)|(?:(?:(?:const|PORT\(\s*const\s*\))\s+)?[A-Za-z_]\w*\s*\*))\s+([A-Za-z_]\w*)\s*\[(\d*)\]\s*(?:ALIGNED\(\d+\)\s*)?=",
    re.M,
)


def _image_ptr_aliases(
    root: Path,
    units: list[dict[str, object]],
    data: list[list[int | str]],
    imports: list[list[int | str]],
) -> list[list[int | str]]:
    """Return ``[[addr, name, parent, index], ...]`` for pointer-array interior aliases in one image."""
    sizes = {str(name): int(size) for _, name, size in data}
    local_arrs: dict[str, tuple[int, bool]] = {}
    for u in units:
        p = root / str(u["file"])
        if not p.is_file():
            continue
        text = p.read_text(errors="replace")
        for m in _PTR_ARRAY_DEF.finditer(text):
            if m.group(2):
                cnt = int(m.group(2))
                if sizes.get(m[1], 0) > cnt * 4:
                    raise ValueError(
                        f"{u['file']}: {m[1]} exceeds its {cnt} PS1 pointers"
                    )
            else:
                brace = text.find("{", m.end())
                end = text.find("};", brace)
                cnt = (
                    len([x for x in text[brace + 1 : end].split(",") if x.strip()])
                    if brace != -1 and end != -1
                    else 0
                )
            if cnt >= 2:
                local_arrs[m.group(1)] = cnt, bool(m.group(2))
    data_map = {str(name): int(addr) for addr, name, _ in data}
    all_syms = sorted(
        {(int(a), str(n)) for a, n, _ in data} | {(int(a), str(n)) for a, n in imports}
    )
    out: list[list[int | str]] = []
    for name, (cnt, explicit) in sorted(local_arrs.items()):
        start = data_map.get(name)
        if start is None:
            continue
        end = start + cnt * 4
        for oaddr, oname in all_syms:
            if start < oaddr < end and (oaddr - start) % 4 == 0:
                if explicit and oaddr + sizes.get(oname, 0) > end:
                    raise ValueError(f"{oname} extends past the end of {name}")
                out.append([oaddr, oname, name, (oaddr - start) // 4])
    return sorted(out, key=lambda r: (int(r[0]), str(r[1])))


def _code_trampolines(
    root: Path,
    extra_funcs: dict[int, str] | None = None,
) -> list[list[int | str]]:
    """Return ``[[addr, name], ...]`` for overlay code targets cast from data-named externs or imported by address."""
    targets: dict[int, str] = {}
    if extra_funcs:
        targets.update(extra_funcs)
    sources = (
        ("src/engine/game/00/data.c", "g_SceneObjects"),
        ("src/engine/slus/actor_owner_run_data_2.c", "g_AreaCellDrawHandlers"),
        ("src/engine/slus/ui_window_line_data_2.c", "g_UIPanels"),
    )
    for rel, arr_name in sources:
        p = root / rel
        if not p.is_file():
            continue
        text = p.read_text(errors="replace")
        m = re.search(rf"\b{arr_name}(?:\[\d*\])?\s*=\s*\{{(.*?)\}};", text, re.S)
        if not m:
            continue
        for sym in re.findall(r"&(D_[0-9A-F]{8})\b", m.group(1)):
            targets[int(sym[2:], 16)] = sym
    return [[addr, name] for addr, name in sorted(targets.items())]


def _addr_data_symbols(root: Path) -> list[list[int | str]]:
    """Return ``[[addr, name], ...]`` for every ``D_<HEX>`` symbol referenced in ``src/`` or ``include/``."""
    seen: dict[int, str] = {}
    for base in (root / "src", root / "include"):
        if not base.is_dir():
            continue
        for path in base.rglob("*"):
            if path.suffix not in (".c", ".h") or not path.is_file():
                continue
            text = C_COMMENT_RE.sub("", path.read_text(errors="replace"))
            for m in ADDR_SYM.finditer(text):
                addr = int(m.group(1), 16)
                seen.setdefault(addr, f"D_{addr:08X}")
    return [[addr, name] for addr, name in sorted(seen.items())]


def _check_grown_span_coverage(
    root: Path,
    grown_struct_layouts: dict[str, dict[str, object]],
    aliases: dict[str, dict[str, object]],
) -> list[str]:
    """Return error messages for any D_<HEX> symbol inside a grown resident span lacking an alias."""
    spans = [
        (name, int(g["addr"]), int(g["size"]))  # type: ignore[arg-type]
        for name, g in grown_struct_layouts.items()
        if int(g["size"]) > 0  # type: ignore[arg-type]
        and str(g.get("owner", "")) in ("exe/slus_004_22", "emi/etc/game/00")
    ]
    seen: set[int] = set()
    for base in (root / "src", root / "include"):
        if not base.is_dir():
            continue
        for p in base.rglob("*"):
            if p.suffix not in (".c", ".h") or not p.is_file():
                continue
            for m in ADDR_SYM.finditer(p.read_text(errors="replace")):
                seen.add(int(m[1], 16))
    missing: list[str] = []
    for addr in sorted(seen):
        key = f"0x{addr:08X}"
        if key in aliases:
            continue
        for name, start, size in spans:
            if start < addr < start + size:
                missing.append(
                    f"port-manifest: D_{addr:08X} lies inside grown global {name} (+0x{addr - start:X}) with no alias"
                )
                break
    grown_names = set(grown_struct_layouts)
    for key, entry in sorted(aliases.items()):
        parent = str(entry.get("parent", ""))
        if parent and parent not in grown_names:
            missing.append(
                f"port-manifest: alias {key} ({entry.get('symbol', '')}) references parent {parent!r} not in grown_struct_layouts"
            )
    return missing


_GROWN_STRUCT_TYPES = frozenset(
    {
        "ActorBase",
        "Actor",
        "GameState",
        "BattleState",
        "ScrollActor",
        "SpawnedActor",
        "MenuPanelTask",
        "MessageState",
        "AreaMap",
        "Thread",
        "GfxFrame",
        "PaletteFade",
        "GraphicsPaletteAnimation",
        "ScratchPad",
        "PartyMember",
        "EnemyBattler",
        "BattleEffect",
        "BattleEventSlot",
        "AreaCellPacketList",
        "PanelSortItem",
        "ScriptList",
    }
)


def _check_grown_types_registered(
    root: Path,
    grown_struct_layouts: dict[str, dict[str, object]],
) -> list[str]:
    """Fail if a non-alias resident row has a grown/pointer type missing from grown_struct_layouts."""
    tables = load(root)
    if not tables:
        return []
    registered = set(grown_struct_layouts)
    errors: list[str] = []
    for target in ("exe/slus_004_22", "emi/etc/game/00"):
        for e in tables.get(target, ()):
            if e.alias or e.field or e.type == "func":
                continue
            if (e.type in _GROWN_STRUCT_TYPES or e.type.endswith("*")) and (
                e.name not in registered
            ):
                errors.append(
                    f"port-manifest: {target} {e.name} (type={e.type}) is not in _GROWN_GLOBAL_SPECS"
                )
    return errors


def _check_c_field_paths(
    root: Path,
    grown_struct_layouts: dict[str, dict[str, object]],
    aliases: dict[str, dict[str, object]],
) -> list[str]:
    """Compile-check every manifest struct field and alias expression against the real C headers."""
    if (not grown_struct_layouts and not aliases) or not (
        root / "include" / "game.h"
    ).is_file():
        return []
    from build.native import emit_host_psyq_headers
    from checks.host_c32 import FLAGS_C64, HOST_PSYQ_DIR

    emit_host_psyq_headers(root, HOST_PSYQ_DIR)
    cc = FLAGS_C64[0]
    if shutil.which(cc) is None:
        return [f"port-manifest: host compiler {cc!r} not found for field-path check"]
    lines = [
        '#include "game.h"',
        '#include "battle/records.h"',
        '#include "engine/slus/slus.h"',
        "static void check_port_manifest_fields(void) {",
        "    uptr off = 0;",
    ]
    for name, layout in sorted(grown_struct_layouts.items()):
        c_type = str(layout.get("type", ""))
        base_type = _ARRAY_DIM_RE.sub("", c_type).strip()
        for entry in layout.get("fields", ()):  # type: ignore[union-attr]
            field_expr = str(entry[1])  # type: ignore[index]
            lines.append(
                f"    off += DECOMP_OFFSETOF({base_type}, {field_expr}); /* {name} */"
            )
    for key, entry in sorted(aliases.items()):
        field_expr = str(entry.get("field", ""))
        if field_expr:
            lines.append(f"    (void)&({field_expr}); /* {key} */")
    lines.append("    (void)off;")
    lines.append("}")
    with tempfile.TemporaryDirectory(prefix="port_manifest_check_") as tmp:
        probe = Path(tmp) / "check_fields.c"
        probe.write_text("\n".join(lines) + "\n", encoding="utf-8")
        run = subprocess.run(
            [*FLAGS_C64, str(probe)],
            cwd=root,
            capture_output=True,
            text=True,
            check=False,
        )
    if run.returncode == 0:
        return []
    return [
        "port-manifest: manifest field/alias paths failed C header check:",
        *(line for line in run.stderr.splitlines()[:25] if line.strip()),
    ]


def _subsegments(document: dict) -> list[list[int | str]]:
    """Return ``[vram_start, vram_end, kind, stem]`` spans from a parsed splat document."""
    segments = document.get("segments", [])
    end_rom: int | None = None
    for seg in segments:
        if isinstance(seg, list) and len(seg) == 1:
            end_rom = int(seg[0])

    parsed: list[tuple[int, int, list[tuple[int, str, str]]]] = []
    for seg in segments:
        if not isinstance(seg, dict):
            continue
        if "start" not in seg or "vram" not in seg:
            continue
        subs_raw = seg.get("subsegments") or []
        subs: list[tuple[int, str, str]] = []
        for row in subs_raw:
            if isinstance(row, dict):
                off = int(row["start"])
                kind = str(row.get("type", ""))
                stem = str(row.get("name", "") or "")
            elif isinstance(row, list) and len(row) >= 2:
                off = int(row[0])
                kind = str(row[1])
                stem = str(row[2]) if len(row) > 2 and row[2] is not None else ""
            else:
                continue
            subs.append((off, kind, stem))
        parsed.append((int(seg["start"]), int(seg["vram"]), subs))

    out: list[list[int | str]] = []
    for i, (seg_start, seg_vram, subs) in enumerate(parsed):
        if not subs:
            continue
        seg_end = parsed[i + 1][0] if i + 1 < len(parsed) else end_rom
        if seg_end is None:
            continue
        delta = seg_vram - seg_start
        for j, (off, kind, stem) in enumerate(subs):
            next_off = subs[j + 1][0] if j + 1 < len(subs) else seg_end
            out.append([off + delta, next_off + delta, kind, stem])
    return out


def _image_units(root: Path, document: dict) -> list[dict[str, object]]:
    """Return relative-path unit descriptors for every C source in the layout."""
    src_dir = document["options"]["src_path"]
    seen: set[str] = set()
    for segment in document.get("segments", []):
        subs = segment.get("subsegments") if isinstance(segment, dict) else [segment]
        for row in subs or []:
            if isinstance(row, dict):
                name = row.get("name")
            elif isinstance(row, list) and len(row) >= 3:
                name = row[2]
            else:
                continue
            if name is None or str(name).startswith("."):
                continue
            rel = f"{source_stem(src_dir, str(name))}.c"
            if (root / rel).is_file():
                seen.add(rel)
    return [
        {
            "file": rel,
            "includes": ["src", "include", Path(rel).parent.as_posix()],
            "key": rel,
        }
        for rel in sorted(seen)
    ]


def _sdk_names(root: Path) -> list[str]:
    """Return sorted SDK symbol names from sdk_units.jsonl, include/platform/psx/psyq, and symbols/*.toml."""
    names: set[str] = set()
    psyq_dir = root / "include/platform/psx/psyq"
    if psyq_dir.is_dir():
        for h in psyq_dir.rglob("*.h"):
            names |= set(SDK_PROTO.findall(h.read_text(errors="replace")))
    lib_units = root / "config" / "sdk_units.jsonl"
    if lib_units.is_file():
        for line in lib_units.read_text().splitlines():
            if not line.strip():
                continue
            row = json.loads(line)
            if row.get("symbol"):
                names.add(str(row["symbol"]))
    for toml_path in sorted((root / "config" / "symbols").glob("*.toml")):
        for table in tomllib.loads(toml_path.read_text()).values():
            if not isinstance(table, dict):
                continue
            for name, row in table.items():
                if isinstance(row, dict) and SDK_SOURCE.search(
                    str(row.get("source", ""))
                ):
                    names.add(name)
    return sorted(names)


def _describe_image(
    root: Path, target: str, manifest, tables: dict
) -> dict[str, object]:
    """Build the manifest dictionary for one image."""
    document = read_splat(root / manifest.splat)[1]
    src_dir = document["options"]["src_path"]
    rows = layout_rows(document)
    own = tables.get(target, ())
    by_name = {e.name: e.addr for e in own}
    starts: dict[int, str] = {}
    hand = tuple(
        (label, None)
        for path in sorted((root / "asm" / target / "hand").glob("*.s"))
        for label in FUNCTION_TYPE.findall(path.read_text(errors="replace"))
    )
    for i, (address, kind, name) in enumerate(rows):
        if kind not in CODE_TYPES:
            continue
        end = next((a for a, _, _ in rows[i + 1 :] if a > address), address)
        if kind == "asm":
            starts[address] = name
            continue
        source = root / f"{source_stem(src_dir, name)}.c"
        for label, crumb in defined(source.resolve(), root) + hand:
            spelled = FUNC_NAME.match(label)
            at = by_name.get(label, int(spelled[1], 16) if spelled else crumb)
            if at is not None and address <= at < end:
                starts[at] = label
    bounds = sorted(set(starts) | {a for a, _, _ in rows})
    funcs = [
        [at, bounds[bisect.bisect_right(bounds, at)] - at, starts[at]]
        for at in sorted(starts)
    ]
    data = [
        [e.addr, e.name, e.size]
        for e in sorted(own, key=lambda e: (e.addr, e.name))
        if e.type != "func"
    ]
    imported = {
        m[1]: int(m[2], 16) for m in IMPORTED.finditer(imported_map(root, target))
    } | {
        e.name: e.addr
        for e in own
        if e.type == "func" and (e.alias or e.name not in starts.values())
    }
    imports = [
        [addr, name]
        for name, addr in sorted(imported.items(), key=lambda kv: (kv[1], kv[0]))
    ]
    units = _image_units(root, document)
    return {
        "code": [rows[0][0], rows[-1][0]],
        "data": data,
        "disc_id": manifest.disc_id,
        "funcs": funcs,
        "id": target,
        "imports": imports,
        "load": rows[0][0],
        "module_id": extract_module_id(root, src_dir, rows),
        "ptr_aliases": _image_ptr_aliases(root, units, data, imports),
        "subsegments": _subsegments(document),
        "units": units,
    }


def _check_scenario_handlers(images: list[dict[str, object]]) -> None:
    """Verify every scenario overlay exports g_ScenarioNNHandlers matching emi/etc/game/00."""
    by_id = {str(img["id"]): img for img in images}
    if "emi/etc/game/00" not in by_id and not any(
        k.startswith("emi/scenario/scena") for k in by_id
    ):
        return
    game_img = by_id.get("emi/etc/game/00")
    if game_img is None:
        raise ValueError("port-manifest: missing emi/etc/game/00 image")
    game_refs: dict[str, int] = {
        name: addr
        for addr, name, _ in game_img["data"]  # type: ignore[union-attr]
    }
    for addr, name in game_img["imports"]:  # type: ignore[union-attr]
        game_refs.setdefault(name, addr)
    errors: list[str] = []
    for i in range(20):
        img_id = f"emi/scenario/scena{i:02d}/00"
        sym = f"g_Scenario{i:02d}Handlers"
        scena_img = by_id.get(img_id)
        if scena_img is None:
            errors.append(f"port-manifest: missing {img_id}")
            continue
        scena_data = {
            name: addr
            for addr, name, _ in scena_img["data"]  # type: ignore[union-attr]
        }
        if sym not in scena_data:
            errors.append(f"port-manifest: {img_id} does not export {sym} in data")
            continue
        game_addr = game_refs.get(sym)
        if game_addr != scena_data[sym]:
            errors.append(
                f"port-manifest: {sym} address mismatch: {img_id} has "
                f"0x{scena_data[sym]:08X}, emi/etc/game/00 has "
                f"{f'0x{game_addr:08X}' if game_addr is not None else 'missing'}"
            )
    if errors:
        raise ValueError("\n".join(errors))


def _external_func_imports(
    root: Path,
    img: dict[str, object],
    all_funcs_by_addr: dict[int, list[str]],
) -> list[list[object]]:
    """Return ``[[addr, name, providing_images], ...]`` for external ``func_<HEX>`` refs in ``img``."""
    img_id = str(img.get("id", ""))
    own_addrs = {int(row[0]) for row in img.get("funcs", ())}  # type: ignore[union-attr]
    refs: dict[int, tuple[str, list[str]]] = {}
    for unit in img.get("units", ()):  # type: ignore[union-attr]
        path = root / str(unit["file"])  # type: ignore[index]
        if not path.is_file():
            continue
        text = C_COMMENT_RE.sub("", path.read_text(errors="replace"))
        for match in FUNC_REF_SYM.finditer(text):
            addr = int(match.group(2), 16)
            if addr in own_addrs or addr in refs:
                continue
            providers = [
                pid for pid in all_funcs_by_addr.get(addr, ()) if pid != img_id
            ]
            if providers:
                refs[addr] = (match.group(1), providers)
    return [
        [addr, name, providers]
        for addr, (name, providers) in sorted(
            refs.items(), key=lambda kv: (kv[0], kv[1][0])
        )
    ]


def build_manifest(root: Path) -> dict[str, object]:
    """Build the complete port manifest dictionary."""
    tables = load(root)
    manifests = load_target_manifests(root)
    images = [
        _describe_image(root, target, manifests[target], tables)
        for target in sorted(manifests)
        if target != "exe/logo"
    ]
    _check_scenario_handlers(images)
    # Deduplicate overlay imports that are already present in any image's
    # exported funcs/data or in the resident images' imports.
    known: set[tuple[int, str]] = set()
    func_providers: dict[int, set[str]] = {}
    resident_exact_funcs: set[tuple[int, str]] = set()
    for img in images:
        img_id = str(img["id"])
        is_resident = img_id in RESIDENT_IMAGES
        for addr, _, name in img["funcs"]:  # type: ignore[union-attr]
            known.add((addr, name))
            func_providers.setdefault(int(addr), set()).add(img_id)
            if is_resident:
                resident_exact_funcs.add((int(addr), str(name)))
        for addr, name, _ in img["data"]:  # type: ignore[union-attr]
            known.add((addr, name))
        if is_resident:
            for addr, name in img["imports"]:  # type: ignore[union-attr]
                known.add((addr, name))
    all_funcs_by_addr = {addr: sorted(ids) for addr, ids in func_providers.items()}
    trampoline_funcs: dict[int, str] = {}
    for img in images:
        img_id = str(img["id"])
        if img_id not in RESIDENT_IMAGES:
            img["imports"] = [
                pair
                for pair in img["imports"]  # type: ignore[union-attr]
                if (pair[0], pair[1]) not in known
            ]
        ext_imports = _external_func_imports(root, img, all_funcs_by_addr)
        if ext_imports:
            for row in ext_imports:
                r_addr, r_name = int(row[0]), str(row[1])
                if (r_addr, r_name) not in resident_exact_funcs:
                    trampoline_funcs.setdefault(r_addr, r_name)
            seen = {(int(row[0]), str(row[1])) for row in ext_imports}
            merged: list[list[object]] = [
                pair
                for pair in img["imports"]  # type: ignore[union-attr]
                if (int(pair[0]), str(pair[1])) not in seen
            ]
            merged.extend(ext_imports)
            img["imports"] = sorted(merged, key=lambda r: (int(r[0]), str(r[1])))
    aliases = _aliases(root, tables)
    grown_globals = _grown_globals(tables)
    return {
        "addr_data_symbols": _addr_data_symbols(root),
        "aliases": aliases,
        "code_trampolines": _code_trampolines(root, trampoline_funcs),
        "data_only_overlays": _data_only_overlays(images),
        "grown_struct_layouts": _grown_struct_layouts(grown_globals, aliases),
        "images": images,
        "overlay_slots": _overlay_slots(images),
        "schema": SCHEMA_VERSION,
        "sdk_names": _sdk_names(root),
    }


def _compact(value: object) -> str:
    return json.dumps(value, sort_keys=True, separators=(",", ":"))


def _format_dict_entries(d: dict[str, object], indent: str) -> list[str]:
    if not d:
        return ["{}"]
    inner = indent + "  "
    keys = sorted(d)
    lines = ["{"]
    for idx, k in enumerate(keys):
        comma = "," if idx + 1 < len(keys) else ""
        lines.append(f"{inner}{_compact(k)}:{_compact(d[k])}{comma}")
    lines.append(f"{indent}}}")
    return lines


def _format_list_items(items: list[object], indent: str) -> list[str]:
    if not items:
        return ["[]"]
    inner = indent + "  "
    lines = ["["]
    for idx, item in enumerate(items):
        comma = "," if idx + 1 < len(items) else ""
        lines.append(f"{inner}{_compact(item)}{comma}")
    lines.append(f"{indent}]")
    return lines


def _format_image(img: dict[str, object], indent: str) -> list[str]:
    inner = indent + "  "
    keys = sorted(img)
    lines = ["{"]
    multiline_fields = {
        "data",
        "funcs",
        "imports",
        "ptr_aliases",
        "subsegments",
        "units",
    }
    for idx, k in enumerate(keys):
        comma = "," if idx + 1 < len(keys) else ""
        v = img[k]
        if k in multiline_fields and isinstance(v, list) and v:
            sub = _format_list_items(v, inner)
            lines.append(f"{inner}{_compact(k)}:{sub[0]}")
            lines.extend(sub[1:-1])
            lines.append(f"{sub[-1]}{comma}")
        elif k in multiline_fields and isinstance(v, dict) and v:
            sub = _format_dict_entries(v, inner)
            lines.append(f"{inner}{_compact(k)}:{sub[0]}")
            lines.extend(sub[1:-1])
            lines.append(f"{sub[-1]}{comma}")
        else:
            lines.append(f"{inner}{_compact(k)}:{_compact(v)}{comma}")
    lines.append(f"{indent}}}")
    return lines


def format_manifest(manifest: dict[str, object]) -> str:
    """Serialize the port manifest as deterministic, merge-friendly multi-line JSON."""
    keys = sorted(manifest)
    lines = ["{"]
    for idx, k in enumerate(keys):
        comma = "," if idx + 1 < len(keys) else ""
        v = manifest[k]
        if k == "images" and isinstance(v, list) and v:
            lines.append(f'  "{k}":[')
            for i_idx, img in enumerate(v):
                i_comma = "," if i_idx + 1 < len(v) else ""
                sub = _format_image(img, "    ")  # type: ignore[arg-type]
                lines.append(f"    {sub[0]}")
                lines.extend(sub[1:-1])
                lines.append(f"{sub[-1]}{i_comma}")
            lines.append(f"  ]{comma}")
        elif isinstance(v, dict) and v:
            sub = _format_dict_entries(v, "  ")
            lines.append(f'  "{k}":{sub[0]}')
            lines.extend(sub[1:-1])
            lines.append(f"{sub[-1]}{comma}")
        elif isinstance(v, list) and v:
            sub = _format_list_items(v, "  ")
            lines.append(f'  "{k}":{sub[0]}')
            lines.extend(sub[1:-1])
            lines.append(f"{sub[-1]}{comma}")
        else:
            lines.append(f'  "{k}":{_compact(v)}{comma}')
    lines.append("}")
    return "\n".join(lines) + "\n"


def render_manifest(root: Path) -> str:
    """Serialize the port manifest as deterministic multi-line JSON."""
    return format_manifest(build_manifest(root))


def main() -> int:
    """Write or verify ``exports/port_manifest.json``."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, default=DEFAULT_OUTPUT)
    parser.add_argument(
        "--check",
        action="store_true",
        help="fail if the output file differs from the regenerated manifest",
    )
    args = parser.parse_args()
    root = repo_layout().root
    output = args.output if args.output.is_absolute() else root / args.output
    manifest = build_manifest(root)
    text = format_manifest(manifest)
    if args.check:
        errors = [
            *_check_grown_span_coverage(
                root,
                manifest["grown_struct_layouts"],  # type: ignore[arg-type]
                manifest["aliases"],  # type: ignore[arg-type]
            ),
            *_check_grown_types_registered(
                root,
                manifest["grown_struct_layouts"],  # type: ignore[arg-type]
            ),
            *_check_c_field_paths(
                root,
                manifest["grown_struct_layouts"],  # type: ignore[arg-type]
                manifest["aliases"],  # type: ignore[arg-type]
            ),
        ]
        if errors:
            for line in errors:
                print(line, file=sys.stderr)
            return 1
        with tempfile.TemporaryDirectory(prefix="port_manifest_tmp_") as tmp:
            regen = Path(tmp) / output.name
            write_atomic(regen, text)
            if not output.is_file() or output.read_text() != regen.read_text():
                print(
                    f"port-manifest: {output.relative_to(root)} is stale; run python3 tools/build/port_manifest.py",
                    file=sys.stderr,
                )
                return 1
        return 0
    write_atomic(output, text)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
