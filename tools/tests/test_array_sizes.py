"""Named bounds apply to declarations, never to indexing expressions."""

from collections import Counter

from build import array_sizes


def test_declarations():
    source = """
    extern const u8 table[][0x10U];
    struct Record { short bytes[2]; };
    void (*handlers[3])(void);
    FAKE_ALIAS_DECL(s32 words[]);
    void draw(int rows[4]) {
        static char *names
            [5] = {0};
    }
    """
    assert array_sizes.violations(source) == [
        "table",
        "table",
        "bytes",
        "handlers",
        "words",
        "rows",
        "names",
    ]


def test_named_bounds_and_expressions():
    source = """
    #define READ() table[0]
    /* extern int fake[]; */
    char text[LEN] = "int fake[4];";
    int grid[ROWS][COLS + 1];
    if (grid[1][0]) return table[2];
    int row = table[3];
    """
    assert array_sizes.violations(source) == []


def test_baseline_counts_repeated_names(tmp_path, monkeypatch):
    baseline = tmp_path / "baseline"
    baseline.write_text("test.c:data\n")
    monkeypatch.setattr(array_sizes, "BASELINE", baseline)
    monkeypatch.setattr("sys.argv", ["array_sizes.py"])
    for count, expected in [(0, 1), (1, 0), (2, 1)]:
        monkeypatch.setattr(
            array_sizes, "scan", lambda n=count: Counter({"test.c:data": n})
        )
        assert array_sizes.main() == expected


def test_qualified_array_types():
    source = """
    extern PORT(const) u8 slots[12];
    extern Callback const handlers[];
    Callback const handlers[] = {callback};
    """
    assert array_sizes.violations(source) == ["slots", "handlers", "handlers"]
