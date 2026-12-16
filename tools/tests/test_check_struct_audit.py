"""Tests for tools/checks/struct_audit.py."""

from __future__ import annotations

from collections import Counter

from checks import struct_audit


def test_detects_unused_duplicate_and_single_use_types() -> None:
    texts = {
        "include/common/callback.h": """
            typedef void (*Callback)(void);
            typedef struct StepHandlers3 { Callback steps[3]; } StepHandlers3;
        """,
        "include/game/foo.h": """
            typedef struct DeadStruct { u8 a; u8 b; } DeadStruct;
            ASSERT_SIZE(DeadStruct, 2);
            typedef struct LiveStruct { u8 c; u16 d; } LiveStruct;
            typedef enum UsedEnum { USED_VAL = 1 } UsedEnum;
            typedef enum DeadEnum { DEAD_VAL = 2 } DeadEnum;
            typedef struct LocalCb { Callback steps[3]; } LocalCb;
            extern LocalCb g_Local;
            typedef struct PairA { u16 left; u16 right; } PairA;
            typedef struct PairB { u16 left; u16 right; } PairB;
            extern PairA g_A;
            extern PairB g_B;
            typedef struct FlexBuf { u16 offsets[1]; } FlexBuf;
            extern FlexBuf g_Flex;
            enum { DEMO_STEP_COUNT = 3 };
            typedef struct NamedCb { Callback steps[DEMO_STEP_COUNT]; } NamedCb;
            extern NamedCb g_Named;
        """,
        "src/foo.c": """
            typedef struct OneShotArr { u8 bytes[8]; } OneShotArr;
            static OneShotArr s_Buf;
            extern StepHandlers3 g_Shared;
            LiveStruct g_Live;
            NamedCb g_Named;
            int f(void) { return USED_VAL + s_Buf.bytes[0]; }
        """,
    }
    hits = sorted(struct_audit.scan_texts(texts))
    assert hits == [
        "duplicate-wrapper:include/game/foo.h:LocalCb[3]",
        "duplicate-wrapper:include/game/foo.h:PairB==PairA",
        "single-use-wrapper:src/foo.c:OneShotArr",
        "unused-type:include/game/foo.h:DeadEnum",
        "unused-type:include/game/foo.h:DeadStruct",
    ]


def test_detects_flat_2d_arrays_and_lp64_hazards() -> None:
    texts = {
        "include/game/bad.h": """
            typedef void (*MyCb)(void);
            typedef struct HasPtr {
                u32 head;
                u8* ptr;
                u32 tail;
            } HasPtr;
            ASSERT_OFFSET(HasPtr, head, 0x00);
            ASSERT_OFFSET(HasPtr, ptr, 0x04);
            ASSERT_OFFSET(HasPtr, tail, 0x08);
            ASSERT_SIZE(HasPtr, 0x0C);
            typedef union Mix {
                u8* ptr;
                u32 raw;
            } Mix;
            typedef struct HasLong {
                unsigned long value;
                MyCb cb;
            } HasLong;
            ASSERT_PSX_SIZE(HasLong, 8);
            typedef struct SafeArr {
                u8 data[4 * sizeof(u16)];
                u8 tag;
            } SafeArr;
            ASSERT_SIZE(SafeArr, 9);
            extern u16 g_Origins[4][2];
            extern u32 g_Grid3D[2][2][3];
            extern HasPtr g_Hp;
            extern Mix g_Mix;
            extern HasLong g_Hl;
            extern SafeArr g_Safe;
        """,
        "src/bad.c": """
            u32 cast_addr(int x) { return (u32)&x; }
        """,
    }
    hits = sorted(struct_audit.scan_texts(texts))
    assert hits == [
        "flat-2d-array:include/game/bad.h:g_Origins",
        "lp64-hazard:include/game/bad.h:ASSERT_OFFSET(HasPtr.tail)",
        "lp64-hazard:include/game/bad.h:ASSERT_SIZE(HasPtr)",
        "lp64-hazard:include/game/bad.h:HasLong.long",
        "lp64-hazard:include/game/bad.h:union-ptr-int:Mix",
        "lp64-hazard:src/bad.c:addr-to-i32(&x)",
    ]


def test_contiguous_globals_detection(tmp_path) -> None:
    sym_dir = tmp_path / "config/symbols"
    sym_dir.mkdir(parents=True)
    splat_dir = tmp_path / "config/emi/etc/demo/00"
    splat_dir.mkdir(parents=True)
    (splat_dir / "splat.yaml").write_text("name: demo\n", encoding="utf-8")
    (sym_dir / "emi+etc+demo+00.toml").write_text(
        """
["emi/etc/demo/00"]
g_DemoStateA = { addr = 0x801D0000, type = "u8", size = 0x1 }
g_DemoStateB = { addr = 0x801D0001, type = "u8", size = 0x1 }
g_DemoStateC = { addr = 0x801D0002, type = "s16", size = 0x2 }
g_DemoStateAlias = { addr = 0x801D0001, type = "u8", size = 0x1, alias = true }
g_AlignedA = { addr = 0x801D0010, type = "u8", size = 0x1 }
g_AlignedB = { addr = 0x801D0014, type = "u8", size = 0x1 }
g_AlignedC = { addr = 0x801D0018, type = "s16", size = 0x2 }
g_OtherOne = { addr = 0x801D0020, type = "u8", size = 0x1 }
g_OtherTwo = { addr = 0x801D0021, type = "u8", size = 0x1 }
g_LabelOne = { addr = 0x801D0030, type = "u8", size = 0x4 }
g_LabelTwo = { addr = 0x801D0034, type = "u8", size = 0x4 }
g_LabelThree = { addr = 0x801D0038, type = "u8", size = 0x4 }
""",
        encoding="utf-8",
    )
    assert struct_audit.scan_contiguous_globals(tmp_path) == [
        "contiguous-globals:emi/etc/demo/00:g_DemoStateA:3"
    ]


def test_baseline_ratchet_enforces_exact_match(tmp_path, monkeypatch) -> None:
    baseline = tmp_path / struct_audit.BASELINE_REL
    baseline.parent.mkdir(parents=True)
    baseline.write_text("flat-2d-array:include/a.h:g_Pts\n", encoding="utf-8")
    monkeypatch.setattr(struct_audit, "ROOT", tmp_path)

    for count, expected in ((0, 1), (1, 0), (2, 1)):
        monkeypatch.setattr(
            struct_audit,
            "scan",
            lambda _root, n=count: Counter(
                {"flat-2d-array:include/a.h:g_Pts": n} if n else {}
            ),
        )
        assert struct_audit.main([]) == expected
