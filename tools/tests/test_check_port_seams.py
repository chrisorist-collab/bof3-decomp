"""Unit tests for tools/checks/port_seams.py."""

from checks.port_seams import check_text


def test_accepts_clean_single_statement_port_and_initializers() -> None:
    src = """
MATCH void f(void) {
    int arr[4] PORT(= {0});
    PORT(if (x == 0) return;)
    PORT(if (divisor != 0))
    val /= divisor;
    Psx_EmiLoadSEOrContinue(dest, &step, &left, ring, CdGetSector);
}
"""
    assert check_text("src/engine/emi/loader/emi.c", src) == []


def test_rejects_multi_statement_and_braced_port_blocks() -> None:
    src = """
MATCH void f(void) {
    PORT(if (1) {
        foo();
        return;
    })
    PORT(x += a; continue;)
    PORT(if (p <= 0) { x = 99; } else)
    x = z / p;
    FIX(if (bad) {
        a = 0;
        return 0;
    })
}
"""
    hits = check_text("src/engine/emi/loader/emi.c", src)
    assert len(hits) == 4


def test_exempts_platform_seam_headers_from_macro_check() -> None:
    src = "#define SeamMacro() PORT(if (1) { a(); b(); })\n"
    assert check_text("include/platform/seams.h", src) == []


def test_requires_provenance_tag_in_platform_and_hooks_headers() -> None:
    bad = """
#ifdef __cplusplus
extern "C" {
#endif
static inline int UntaggedHelper(int x) {
    return x + 1;
}
#ifdef __cplusplus
}
#endif
"""
    hits = check_text("include/platform/seams.h", bad)
    assert len(hits) == 1
    assert "UntaggedHelper" in hits[0]

    good = """
#ifdef __cplusplus
extern "C" {
#endif
PORT_HELPER static inline int TaggedPort(int x) {
    return x + 1;
}
MOD_HELPER static inline int TaggedMod(int x) {
    return x + 2;
}
#ifdef __cplusplus
}
#endif
"""
    assert check_text("include/hooks/bof3_hook_abi.h", good) == []


def test_requires_provenance_tag_under_non_retail_guards_in_src() -> None:
    bad = """
#if !MATCHING
static inline void LocalPortHelper(void) {
}
#endif
#if MATCHING
MATCH void RetailFn(void) {
}
#else
static inline void ElsePortHelper(void) {
}
#endif
"""
    hits = check_text("src/engine/emi/loader/emi.c", bad)
    assert len(hits) == 2
    assert "LocalPortHelper" in hits[0]
    assert "ElsePortHelper" in hits[1]

    good = """
#if !MATCHING
FIX_HELPER static inline void LocalFixHelper(void) {
}
#endif
static inline void RetailSharedInline(void) {
}
"""
    assert check_text("src/engine/emi/loader/emi.c", good) == []


def test_rejects_misplaced_tag_or_match_conflict() -> None:
    bad = """
static inline PORT_HELPER void LateTag(void) {
}
MATCH PORT_HELPER void BothTags(void) {
}
"""
    hits = check_text("include/platform/seams.h", bad)
    assert len(hits) == 2
