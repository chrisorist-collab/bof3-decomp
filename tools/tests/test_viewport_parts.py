"""Run the viewport emitters against controlled coordinates and audit fixed culls."""

import re
import shutil
import subprocess
from pathlib import Path

import pytest

from bof3.core.paths import ROOT
from build.native import emit_host_psyq_headers

PREFIX = r"""
#include <assert.h>
#include <stdio.h>
#include <string.h>
static int left, right=320, sx, sy=120, packets;
static unsigned char scratch[2048];
#define PSX_ADDR(addr) ((uptr)(scratch + ((addr)-0x1f800000u)))
#define HOOK_VIEWPORT_LEFT() (left)
#define HOOK_VIEWPORT_RIGHT() (right)
#include "engine/slus/slus.h"
#include "hooks/viewport.h"
#include <inline_c.h>
#undef gte_stsxy
#undef gte_stsxy2
#undef gte_stsxy3
static void projected(void *out) {s16 xy[2];xy[0]=sx;xy[1]=sy;memcpy(out,xy,sizeof(xy));}
#define gte_stsxy(p) projected(p)
#define gte_stsxy2(p) projected(p)
#define gte_stsxy3(a,b,c) (projected(a),projected(b),projected(c))
u8 *g_GfxPrimCursor;
u8 g_AreaDrawMode;
u32 g_FrameCount;
const u16 g_SpriteCellHeights[10]={0};
const s16 g_SpriteCellCornerX[54]={0};
const s16 g_SpriteCellCornerY[54]={0};
const u8 g_SpriteCellPartCounts[12]={1};
const u8 g_SpriteCellTopV[20]={0},g_SpriteCellBottomV[20]={0};
const u8 g_SpriteCellLeftU[12]={0},g_SpriteCellRightU[12]={0},g_SpriteCellCluts[12]={0};
void SetPolyFT4(POLY_FT4*p){p->code=0x2c;}
void SetShadeTex(void*p,int tge){(void)p;(void)tge;}
int GetGraphType(void){return 0;}
s8 Area_TestCondition(s32 request){(void)request;return 1;}
void Area_ApplyTileToQuad(u32 word,POLY_FT4 *prim,s32 mode){(void)word;(void)prim;(void)mode;}
void GFX_AddPrim(u32 order,u32 bytes){(void)order;g_GfxPrimCursor+=bytes;++packets;}
s16 Area_HeightSample(s32 x,s32 y){(void)x;(void)y;return 0;}
s32 RotTransPers(SVECTOR *v,s32 *xy,s32 *depth,s32 *flag){(void)v;projected(xy);*depth=0;*flag=0;return 1125;}
s32 RotTransPers3(SVECTOR*a,SVECTOR*b,SVECTOR*c,s32*x,s32*y,s32*z,s32*p,s32*f){(void)a;(void)b;(void)c;projected(x);projected(y);projected(z);*p=0;*f=0;return 1125;}
s32 RotTransPers4(SVECTOR*a,SVECTOR*b,SVECTOR*c,SVECTOR*d,s32*x,s32*y,s32*z,s32*w,s32*p,s32*f){(void)d;projected(w);return RotTransPers3(a,b,c,x,y,z,p,f);}
"""

SUFFIX = r"""static int draw(int kind,int x,int y){
 POLY_FT4 buffer[8];ScenePart parts[6];u8 object[4]={0};u8 sprite[32]={0};
 memset((u8*)buffer,0,sizeof(buffer));memset((u8*)parts,0,sizeof(parts));parts[0].head.count=6;
 g_GfxPrimCursor=(u8*)buffer;packets=0;sx=x;sy=y;object[3]=1;
 sprite[8]=1;sprite[9]=1;sprite[10]=1;sprite[13]=16;sprite[15]=16;
 if(kind==0)Area_DrawPartQuads(parts,128,128);
 else if(kind==1)Area_DrawQuad(parts,128,128);
 else if(kind==2)Area_DrawCellSpritePairs(object,129,128);
 else Area_SceneDrawSprite(sprite,128,128);
 assert(g_GfxPrimCursor == (u8*)buffer + packets * sizeof(POLY_FT4));
 if(packets) assert(buffer[0].code == 0x2c);
 return packets;
}
int main(void){
 int kind,pad,x,expected;int pads[4]={99,59,80,60};
 int capacity=PSX_ABI?1024:2048;
 assert(DECOMP_WS_CELL_CAPACITY==(DECOMP_FEATURE_WIDESCREEN?capacity:1024));
 assert(sizeof(g_AreaCellPrims)/sizeof(g_AreaCellPrims[0])==capacity);
 assert(sizeof(g_AreaCellPrimFreeSlots)/sizeof(g_AreaCellPrimFreeSlots[0])==capacity);
 for(kind=0;kind<4;kind++){
  pad=pads[kind];left=0;right=320;
  for(x=-32768;x<=32767;x++){
   expected=x>=-pad&&x<=320+pad;
   assert((draw(kind,x,120)!=0)==expected);
  }
  left=-120;right=440;
  assert(draw(kind,-pad-1,120)==(DECOMP_FEATURE_WIDESCREEN?(kind==2?2:1):0));
  assert(draw(kind,321+pad,120)==(DECOMP_FEATURE_WIDESCREEN?(kind==2?2:1):0));
  assert(draw(kind,left-pad-1,120)==0);assert(draw(kind,right+pad+1,120)==0);
  assert(draw(kind,0,500)==0);
  left=-40;right=361;
  assert(draw(kind,left-pad,120)==(DECOMP_FEATURE_WIDESCREEN?(kind==2?2:1):0));
  assert(draw(kind,right+pad,120)==(DECOMP_FEATURE_WIDESCREEN?(kind==2?2:1):0));
  assert(draw(kind,left-pad-1,120)==0);assert(draw(kind,right+pad+1,120)==0);
  printf("kind=%d retail_margin=%d margin_packet_count=%d\n",kind,pad,draw(kind,321+pad,120));
 }
 return 0;
}
"""


def _function(source: str, name: str) -> str:
    start = source.index("MATCH void " + name + "(")
    return source[start : source.index("\n}", start) + 2]


@pytest.mark.parametrize("widescreen", [0, 1])
@pytest.mark.skipif(not shutil.which("cc"), reason="requires a host C compiler")
def test_area_part_packets(tmp_path: Path, widescreen: int) -> None:
    sdk = emit_host_psyq_headers(ROOT, tmp_path / "psyq")
    cells = (ROOT / "src/engine/area/map/area_cell_tiles.c").read_text()
    sprites = (ROOT / "src/engine/area/map/area_draw_parts.c").read_text()
    records = sprites[
        sprites.index("typedef struct AreaSceneSpriteRecord {") : sprites.index(
            "/* Draws one sprite of a scene record"
        )
    ]
    functions = "\n".join(
        _function(cells, name)
        for name in ("Area_DrawPartQuads", "Area_DrawQuad", "Area_DrawCellSpritePairs")
    )
    source = tmp_path / "parts.c"
    source.write_text(
        PREFIX
        + records
        + functions
        + "\n"
        + _function(sprites, "Area_SceneDrawSprite")
        + SUFFIX
    )
    exe = tmp_path / "parts"
    subprocess.run(
        [
            "cc",
            "-std=gnu90",
            "-O1",
            "-D_LANGUAGE_C",
            "-DLANGUAGE_C",
            "-DTARGET_PSX=0",
            f"-DDECOMP_FEATURE_WIDESCREEN={widescreen}",
            "-I",
            str(ROOT / "include"),
            "-I",
            str(ROOT / "src"),
            "-isystem",
            str(sdk),
            str(source),
            "-o",
            str(exe),
        ],
        check=True,
        capture_output=True,
        text=True,
    )
    subprocess.run([str(exe)], check=True, capture_output=True, text=True)


QUAKE_HELPERS = r"""
#undef gte_ldv0
#undef gte_ldv3c
#undef gte_rtps
#undef gte_rtpt
#define gte_ldv0(p) ((void)(p))
#define gte_ldv3c(p) ((void)(p))
#define gte_rtps() ((void)0)
#define gte_rtpt() ((void)0)
static s32 BMagic_QuakeSampleWave(s32 x, s32 y){(void)x;(void)y;return 0;}
"""

QUAKE_SUFFIX = r"""static int draw(int x,int y){
 POLY_FT4 buffer[8];ScenePart parts[6];
 memset((u8*)buffer,0,sizeof(buffer));memset((u8*)parts,0,sizeof(parts));parts[0].head.count=6;
 g_GfxPrimCursor=(u8*)buffer;packets=0;sx=x;sy=y;
 BMagic_QuakeDrawTile(parts,128,128);
 assert(g_GfxPrimCursor == (u8*)buffer + packets * sizeof(POLY_FT4));
 if(packets) assert(buffer[0].code == 0x2c);
 return packets;
}
int main(void){
 int x,expected;
 left=0;right=320;
 for(x=-32768;x<=32767;x++){
  expected=(u16)(x+0x63)<0x207U;
  assert((draw(x,120)!=0)==expected);
 }
 left=-53;right=373;
 assert(draw(-120,120)==DECOMP_FEATURE_WIDESCREEN);
 assert(draw(450,120)==DECOMP_FEATURE_WIDESCREEN);
 assert(draw(-53-99-1,120)==0);assert(draw(373+99+1,120)==0);
 left=-120;right=440;
 assert(draw(-200,120)==DECOMP_FEATURE_WIDESCREEN);
 assert(draw(500,120)==DECOMP_FEATURE_WIDESCREEN);
 assert(draw(-120-99-1,120)==0);assert(draw(440+99+1,120)==0);
 left=0;right=320;
 assert(draw(120,500)==0);
 return 0;
}
"""


@pytest.mark.parametrize("widescreen", [0, 1])
@pytest.mark.skipif(not shutil.which("cc"), reason="requires a host C compiler")
def test_quake_tile_packets(tmp_path: Path, widescreen: int) -> None:
    sdk = emit_host_psyq_headers(ROOT, tmp_path / "psyq")
    quake = (ROOT / "src/overlays/bmagic/magic102/03/quake.c").read_text()
    source = tmp_path / "quake.c"
    source.write_text(
        PREFIX + QUAKE_HELPERS + _function(quake, "BMagic_QuakeDrawTile") + QUAKE_SUFFIX
    )
    exe = tmp_path / "quake"
    subprocess.run(
        [
            "cc",
            "-std=gnu90",
            "-O1",
            "-D_LANGUAGE_C",
            "-DLANGUAGE_C",
            "-DTARGET_PSX=0",
            f"-DDECOMP_FEATURE_WIDESCREEN={widescreen}",
            "-I",
            str(ROOT / "include"),
            "-I",
            str(ROOT / "src"),
            "-isystem",
            str(sdk),
            str(source),
            "-o",
            str(exe),
        ],
        check=True,
        capture_output=True,
        text=True,
    )
    subprocess.run([str(exe)], check=True, capture_output=True, text=True)


RAW_HORIZONTAL_CULL = re.compile(
    r"\bif\b.*(?:prim->x0|screen\[0\]|screen_x(?:\.signed_value)?|"
    r"SPAD_SCREEN_U16\[0\]|D_1F800034\[0\])\s*\+"
)
RAW_HORIZONTAL_CULL_ALLOWED = {
    # Mount Zublo pillar SE: an audible cue only, not a draw cull.
    (
        "src/overlays/area/area102/13/area102_13.c",
        "if ((u16)(g_ScratchPad.screen[0] + 0x14) >= 0x169 || "
        "(u16)(g_ScratchPad.screen[1] + 0x14) >= 0x169) {",
    ),
}


def test_no_fixed_horizontal_draw_culls() -> None:
    found = []
    for source in sorted((ROOT / "src").rglob("*.c")):
        relative = source.relative_to(ROOT).as_posix()
        if (
            "overlay_data" in source.name
            or source.name == "data.c"
            or "_data" in source.name
        ):
            continue
        for lineno, line in enumerate(source.read_text().splitlines(), 1):
            stripped = line.strip()
            if stripped.startswith(("/*", "*")):
                continue
            if (relative, stripped) in RAW_HORIZONTAL_CULL_ALLOWED:
                continue
            if RAW_HORIZONTAL_CULL.search(stripped):
                found.append(f"{relative}:{lineno}: {stripped}")
    assert not found, (
        "fixed horizontal screen bounds bypass DECOMP_WS_*:\n" + "\n".join(found)
    )
