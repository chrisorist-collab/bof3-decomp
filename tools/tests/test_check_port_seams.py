"""Unit tests for tools/checks/port_seams.py."""

from checks.port_seams import check_text


def test_accepts_clean_single_statement_port_and_initializers() -> None:
    src = """
void f(void) {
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
void f(void) {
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


def test_exempts_platform_seam_headers() -> None:
    src = "PORT(if (1) { a(); b(); })\n"
    assert check_text("include/platform/seams.h", src) == []
