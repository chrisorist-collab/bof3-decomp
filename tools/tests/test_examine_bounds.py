"""Exercise native field bounds: NULL examine records, area requests past the table, an unplaced Black Ship marker."""

from __future__ import annotations

import shutil
import subprocess
from pathlib import Path

import pytest

from bof3.core.paths import ROOT
from build.native import emit_host_psyq_headers

HARNESS = """\
#include <assert.h>
#include <stddef.h>
#include "engine/game/00/game_00.h"

static ScratchPad scratch;
uptr TestAddress(unsigned long address) {
    assert(address == SCRATCH_PAD);
    return (uptr)&scratch;
}

static Actor actor;
static AreaLoad empty_area;
static AreaLoad valid_area;
static PartyMember current_member;
GameState g_Game;
GameAreaState g_GameArea;
SaveData g_SaveData;
Thread g_SysThreads[SYS_THREAD_COUNT];
Actor* g_CurrentActor = &actor;
PadState g_PadStates[2];
u16 g_InputMasks[INPUT_SLOT_COUNT];
u8 s_RouteStepScratch[32];
s8 D_80181B00[8][2] = {{0, -1}, {1, -1}, {1, 0}, {1, 1}, {0, 1}, {-1, 1}, {-1, 0}, {-1, -1}};
s8 D_80181B01[16] = {-1, 0, -1, 1, 0, 1, 1, 0, 1, -1, 0, -1, -1, -1, -1, 0};
u8 g_TextVariables[16][0x20];
Actor g_Actors[ACTOR_COUNT + PARTY_ACTOR_COUNT];
u8 s_RouteSlotAlternates[12];
char g_GameRewardZennyFormat[] = "%d";
#undef g_AreaLoads
AreaLoad* const g_AreaLoads[AREA_COUNT] = {&empty_area, &valid_area};

static s32 last_message;
static int message_calls;

u32 Script_Request(u8 index) { (void)index; return 0; }
s32 Area_FindInteractTarget(void) { return -1; }
s32 Game_ScenarioCall(u16 a, u16 b) { (void)a; (void)b; return 0; }
void Area_RunSetupRecords(u8* entry) { (void)entry; }
void UI_MessageRequest(s32 id) { last_message = id; message_calls++; }
void UI_MessageStartArea(s32 id) { last_message = id; message_calls++; }
s32 SYS_TestFlag(void* bits, s32 idx) { (void)bits; (void)idx; return 0; }
void SYS_SetFlag(void* bits, u32 idx) { (void)bits; (void)idx; }
void SND_SEPlay(u16 id) { (void)id; }
s32 Party_AddZenny(s32 amount, s32 skip_earned) { (void)amount; (void)skip_earned; return 0; }
u8* Item_GetRecord(s32 cat, s32 id) { (void)cat; (void)id; return g_SaveData.chest_flags; }
bool Item_Add(s32 cat, u8 id, s32 amount, s32 unused) {
    (void)cat; (void)id; (void)amount; (void)unused; return 1;
}

void Area_PickEntryRequestType(void) {}
void Area_SelectEntryMusic(s16 x, s16 y, u16 area_id) { (void)x; (void)y; assert(area_id < AREA_COUNT); }

s32 Area_TestCellCodeAhead(u8 code) {
    if (code == 0x50) {
        actor.direction = 0;
        return 1;
    }
    return 0;
}

int main(void) {
    TileRun run;

    SELF_SET(&actor);
    g_Game.current = &current_member;
    g_Game.action_cooldown = 0;
    g_InputMasks[FIELD_INPUT_INTERACT] = 1;
    g_PadStates[0].pressed = 1;
    COORD_INT(actor.pos.x) = 10;
    COORD_FRAC(actor.pos.x) = 0;
    COORD_INT(actor.pos.y) = 10;
    COORD_FRAC(actor.pos.y) = 0;
    actor.voice_flags.scene_flag = 0;

    /* 1. NULL tile_runs (areas 175-185): no crash, caller restores direction and state. */
    empty_area.tile_runs = NULL;
    empty_area.last_run = 0;
    g_GameArea.area_id = 0;
    actor.direction = 3;
    actor.header.mode = 2;
    actor.header.step = 5;
    assert(Actor_FindExamineRecord() == NULL);
    assert(Game_RequestInteract() == 0);
    assert(actor.direction == 3);
    assert(actor.header.mode == 2 && actor.header.step == 5);

    /* 2. Valid TileRun with mismatched direction: restores saved direction, returns 0. */
    run.x = 10;
    run.y = 9;
    run.length = 1;
    run.flags = 2;
    valid_area.tile_runs = (u8*)&run;
    valid_area.last_run = 0;
    g_GameArea.area_id = 1;
    actor.direction = 3;
    actor.header.mode = 2;
    actor.header.step = 5;
    assert(Game_RequestInteract() == 0);
    assert(actor.direction == 3);
    assert(actor.header.mode == 2 && actor.header.step == 5);

    /* 3. Valid TileRun with matching direction: enters examine mode 7, clears step, returns 1. */
    run.flags = 0;
    actor.direction = 3;
    actor.header.mode = 2;
    actor.header.step = 5;
    assert(Game_RequestInteract() == 1);
    assert(actor.direction == 0);
    assert(actor.header.mode == 7 && actor.header.step == 0);

    /* 4. Actor_LeaderExamineStart and Actor_LeaderExamineChest tolerate NULL record safely. */
    g_GameArea.area_id = 0;
    g_GameRequest = GAME_REQUEST_IDLE;
    actor.header.step = 0;
    message_calls = 0;
    Actor_LeaderExamineStart();
    assert(message_calls == 1 && last_message == MSG_SYSTEM_000);
    assert(g_GameRequest == GAME_REQUEST_MESSAGE && actor.header.step == 1);

    g_GameRequest = GAME_REQUEST_IDLE;
    actor.header.step = 0;
    message_calls = 0;
    Actor_LeaderExamineChest();
    assert(message_calls == 1 && last_message == 1);
    assert(g_GameRequest == GAME_REQUEST_MESSAGE && actor.header.step == 2);

    /* 5. A request for no area (last area 0xFFFF after a load) is dropped; a real area is requested. */
    g_GameRequest = GAME_REQUEST_IDLE;
    Game_RequestAreaChange(0xFFFF, 0, 0, FACING_DOWN_RIGHT);
    assert(g_GameRequest == GAME_REQUEST_IDLE);
    Game_RequestAreaChange(1, 0, 0, FACING_DOWN_RIGHT);
    assert(g_GameRequest == GAME_REQUEST_AREA_CHANGE && g_GameEntryAreaId == 1);
    return 0;
}
"""


BLACK_SHIP_HARNESS = """\
#include <assert.h>
#include "overlays/area/area135/14/area135_14.h"

static ScratchPad scratch;
uptr TestAddress(unsigned long address) {
    assert(address == SCRATCH_PAD);
    return (uptr)&scratch;
}

Actor g_Actors[ACTOR_COUNT + PARTY_ACTOR_COUNT];
GameAreaState g_GameArea;
SaveData g_SaveData;
ActorTurnRamp g_ActorTurnRamps[ACTOR_TURN_RAMP_COUNT];
SpawnedActor g_SpawnedActors[ACTOR_SLOT_COUNT];
u8 g_ScriptVars[4];
u8 g_AreaDrawMode;
u16 g_ActorFacingAngles[8];
Actor* g_CurrentActor;
u8 g_AreaBlackShipMarkerSpawn[16] = {[0x0B] = 3};
static AreaDefRow marker_row = {{0, 0, 0, 0x20}};
static AreaLoad black_ship = {.def_rows = &marker_row};
#undef g_AreaLoads
AreaLoad* const g_AreaLoads[AREA_COUNT] = {&black_ship};

void Actor_ProjectVisible(void) {}
void Actor_ResetMotion(void) {}
void Actor_TurnRampClear(u8 index) { (void)index; }
s16 Area_HeightSample(s32 x, s32 y) { (void)x; (void)y; return 0; }
void Actor_SetOptionFlags(u8* flags) { (void)flags; }
void SYS_ClearFlag(void* bits, u32 bit_index) { (void)bits; (void)bit_index; }
u8 Actor_FindFreeSpawned(void) { return GAME_NONE; }

int main(void) {
    g_GameCellType = 6;
    g_GameLastCellType = 0;
    Area_BlackShipInit();
    assert(g_PartyActors[3].range_54.table == (s8*)&marker_row);
    Area_UpdateParty();
    assert(g_PartyActors[3].draw_layer == 6);
    return 0;
}
"""


def build_and_run(tmp_path: Path, harness_text: str, sources: list[str]) -> None:
    sdk = emit_host_psyq_headers(ROOT, tmp_path)
    prelude = tmp_path / "scratch.h"
    prelude.write_text(
        "extern __UINTPTR_TYPE__ TestAddress(unsigned long);\n"
        "#define PSX_ADDR(address) TestAddress(address)\n"
    )
    harness = tmp_path / "harness.c"
    harness.write_text(harness_text)
    exe = tmp_path / "field-bounds"
    cmd = [
        "gcc",
        "-std=gnu89",
        "-DTARGET_PSX=0",
        "-D_LANGUAGE_C",
        "-DLANGUAGE_C",
        "-funsigned-char",
        "-ffunction-sections",
        "-fdata-sections",
        "-Wl,--gc-sections",
        "-Isrc",
        "-Iinclude",
        "-isystem",
        str(sdk),
        "-include",
        str(prelude),
        *sources,
        str(harness),
        "-o",
        str(exe),
    ]
    build = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, check=False)
    assert build.returncode == 0, build.stderr
    run = subprocess.run([exe], capture_output=True, text=True, check=False)
    assert run.returncode == 0, run.stderr


@pytest.mark.skipif(shutil.which("gcc") is None, reason="no host GCC")
def test_actor_find_examine_record_and_callers(tmp_path: Path) -> None:
    build_and_run(
        tmp_path,
        HARNESS,
        [
            "src/engine/actor/motion/actor_route_request.c",
            "src/engine/state/mode/game_action_requests.c",
            "src/engine/actor/task/actor_turn_step.c",
            "src/engine/state/mode/game_area_change.c",
        ],
    )


@pytest.mark.skipif(shutil.which("gcc") is None, reason="no host GCC")
def test_black_ship_marker_placed_before_draw(tmp_path: Path) -> None:
    build_and_run(
        tmp_path,
        BLACK_SHIP_HARNESS,
        [
            "src/overlays/area/area135/14/area135_14.c",
            "src/engine/area/map/area_party_update.c",
            "src/engine/actor/task/actor_project_for_draw.c",
            "src/engine/actor/task/actor_spawn_party.c",
            "src/engine/sys/boot/sys_scratchpad.c",
        ],
    )
