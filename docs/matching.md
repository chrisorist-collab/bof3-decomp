# Matching

Match, diagnose and polish one function (`TARGET@0xADDRESS`). The retail bytes are the verdict; a
score, a marker or a disassembler opinion is a lead.

## Route

Every function is matched. To redo or polish one, start from its asm with `m2c`,
`tools/match.sh` and [diagnose](#diagnose).

An `EXACT` draft still needs `check-<image>`, a name from evidence and the
[shared-body](layout.md#shared-code-incc) treatment.

Fix causes before functions:

- Group the open functions by cause (their `INCLUDE_ASM` rows). A shared fix that unblocks a
  group (header type, struct layout, prototype, data declaration, compiler flag) comes before
  per-function tries.
- Reuse matched twins and idioms (`bin/coddog`); a matched twin is shared, not
  lifted again. A cluster is worth a look only while one member is still `INCLUDE_ASM`:
  `bin/coddog cluster <target>` names the lead, `bin/coddog match <target> <lead> -t 0.99` lists
  the members. Every cluster in the 64 area images is fully matched, so the twin route is spent
  there.
- Take functions whose callees are exact first, then the smallest, then the highest scores.
- A reviewed span that is the head of a longer function is fixed by a `splat.yaml` merge.
- An SDK, BIOS or hardware unit is classified (`sdk`, `hand-asm` in `tools/build/objdiff_config.py`) and
  counted, never recovered as game source.

Only the image link proves bytes. A new header, `hand/` file or `NON_MATCHING` marker changes the
build graph ([reconfigure](toolchain.md#reconfigure-triggers)).

## Jump tables

A dense `switch` compiles to a jump table in the unit's `.rodata`. Most overlays keep it in the
leading data run, before any code, so a lift matches only when the image layout puts the C table
there:

1. The assembly names the table `jtbl_<ADDR>`. Each entry is a word that points into the function;
   the table ends at the first word that does not (two tables can share one data unit).
2. In `config/<image>/splat.yaml`, order `.rodata` where retail has the table (usually
   `section_order: [.data, .rodata, .text, .bss]`) and place the table as its own subsegment at its
   file offset: `- [0xOFFSET, .rodata, <function>]`.
3. Delete those bytes from the data unit that held them.
4. Write the `switch`. splat emits the table into the function's own asm file; the compiler's table
   replaces both once the function is `MATCH`.

`tools/match.sh` measures such a function once its `.rodata` row exists but does not compare the
table's contents; `check-<image>` is the proof. Examples: `world04/area168/13@0x801F4A0C`,
`world02/area079/13@0x801F2D20`, `world03/area141/13@0x801F2F14`. An image whose `target.toml` has
a `[[matching.section_placements]]` row repeats the address there (`emi/battle/battle/03`).

### A function in a file with other functions

The row pairs the table with the function's own C file: the linker selects `<function>.c.o(.rodata)`.
A function inside a multi-function unit needs its own file first. Units are contiguous and define
no statics or data, so split the unit at the table functions:

1. One `.c` file and one `c` row per block that defines a table function; adjacent blocks without a
   table stay together in a run named after its first function. Copy the unit's preamble into
   every file and keep each block's comments.
2. Replace the unit's row with one `c` row per piece at the piece's first function address.
3. Place each table as above.

Examples: `scenario/scena06/00` unit `6A0`, `bmagic/magic060/00` unit `BMagic_Effect`. A table in a
different segment from its function does not pair (`etc/start/08`): it needs the table bytes in the
function's own C file until the switch is written.

## Diagnose

`objdiff-cli diff` reports the first hunk; label it. Common causes outside the labels: types and
ABI (widths, signedness, pointer vs array, prototype, argument count, return type), expression
lifetime (hoist, survivor copy, cache vs reread, direct call arguments), storage (`const`,
`volatile`, local vs file-local symbol, declaration order) and the compiler profile (the `cc`
wrapper).

### `branch`

Polarity, if/else order, loop form and the delay slot, which executes before the transfer. If
retail shares a tail that ours cross-jumps, reorder the arms so only the shared instruction merges.
A volatile narrow global read through its non-volatile view (`LOHU`/`LOBU`) can restore a missing
mask.

### `imm`

Shape and registers match, an immediate differs. Try the address spelling first (symbol, pointer
local, `FAKE_VOLATILE`, `MEM`), then access width and signedness, then whether the value is a
position, address, mask, count or index and which symbol owns the base register.

### `insert`

Extra instructions in the candidate. Check access width and symbol spelling before control flow;
compare code size, stack frame and saved registers; separate a slot-count change from register
pressure. If retail loads before the prologue, try if/else of two calls before a ternary. Confirm
the reviewed range and boundary.

### `delete`

Instructions missing from the candidate. Keep the store order of a slot write; otherwise as `insert`.

### `opcode`

Instruction shape differs. Read load width and signedness off the retail bytes; check the declared
global width; keep retail's left-to-right grouping. `lwl/lwr` and `swl/swr` are one aggregate
access, not a byte loop; when retail keeps the source and destination of such a copy in two
registers, write one struct assignment (`chr.base = chr.stats`), not split halves on one base.
A constant table pointer that retail loads in the loop preheader with the offset left in the
displacement is a pointer local assigned inside the loop body. Check constant division/modulo and
multiply-high operand order. COP2 uses the PsyQ `gte_*` macros, never scalar code. A plausible
instruction can be data: confirm the range is code.

### `regalloc`

Shape matches, registers differ. Try a pointer local or an address recomputed from the index, keep
retail's home order for more than four arguments, and write an index initialised once and stepped
in the back-edge delay slot as a `for` counter. Compare frame size and saved-register set; pin a
register only with a FAKE note and byte proof.

#### Replacing a pin or other matching aid

1. Compare candidate and retail before changing code. A frame or opcode mismatch comes before
   register work. A discrepancy that appears only in cc1's `.s` is the assembler's.
2. Read GCC's `.lreg` and `.greg` dumps (`-dl -dg`). For a saved-register swap, find both pseudos,
   their first definitions, uses across calls and conflicts. Change a real source lifetime: split
   a temporary by branch, narrow only at its use, or move an invariant's definition to where it is
   needed. A `register` declaration is a probe, not proof.
3. A branch that jumps to the wrong shared tail: read the jump dump (`-dj`), give genuinely shared
   stores or rejection paths one source block, then try retail's block order. A memory scheduling
   mismatch: test typed member access and the real load/store dependency before a barrier; `-dS`
   shows what the scheduler saw.
4. Measure the alternatives with `MATCH_SRC=FILE tools/match.sh`, shortest clean form first. If
   a candidate matches with aids, remove one aid at a time and compile again, recording the first
   instruction that changes. Land the smallest exact form and run `check-<image>`.

The [GCC 2.7.2 sources](https://ftp.gnu.org/old-gnu/gcc/gcc-2.7.2.tar.gz) explain why this works:
`global.c:allocno_compare` ranks by weighted references, live length and allocation size, with an
allocation-number tie-break; `local-alloc.c:combine_regs` coalesces compatible quantities; `jump.c`
looks for identical tails; `sched.c` builds instruction and memory dependencies. The
[PSX build recipe](https://raw.githubusercontent.com/decompals/old-gcc/0.13/gcc-2.7.2-psx.Dockerfile)
starts from that tarball. None of this promises a register: the pinned compiler and the image check
decide. The current GNU manual limits local hard-register variables to extended asm operands; it is
not the contract of the historical compiler.

### `scheduling`

Same instruction multiset, different order; this label wins over the others. Write commutative
operands in retail load order, move a counter decrement into its branch, keep retail's
load-then-store order of adjacent globals. For one unfilled delay-slot nop, one sinking store or one
merged reread, try `FAKE_BARRIER()` before more reorders. Several no-effect reorders mean a
priority tie.

### `compiler`

Source model, size, control flow and accesses are right; scheduling, allocation or profile remains.
Test one supported profile at a time against the same source ([compiler
chain](toolchain.md#compiler-chain-and-identity)). Never rewrite C to fake an assembler expansion.

## Tactics for GCC 2.7.2

Asm shows, then what to write. The compiler rules behind these, ordered by pass, are in
[compiler rules by pass](#compiler-rules-by-pass).

- `andi a0, 0xff` on an argument → parameter `s32`, cast at the use: `(u8)dir`; with an `andi 0xFF` copy beside the raw use, a `u8` local for the masked uses
- an `andi` mask after a counter update → the local is `u8` (`u16`/`s16` for their shifts); plain `char` is unsigned
- a `u8` stack argument zero-extended (`andi t,t,0xff`) after a call and ranked below a parameter → assign it to an `s32` local before the first call
- a prologue that stores `a0`/`a1` into its own frame and reads them back with `lhu`/`lw`, or copies them in another order, while every caller passes a full word → narrow prototype `f(s16 x, u8 n)`, in the header too, when every caller keeps its bytes; a folded caller sum `(t + 128) << 4` is `(t + 128) * 16`; else wide parameters, `s16 x = raw_x;` locals first
- an argument copied to a second saved register at entry (`move s2,s6`), halfword stores from the copy, arithmetic from the original → the parameter is `s16`/`u8`
- a masked size spilled as a halfword (`sh`, later `lhu`) where the draft keeps a word → copy the `u8` parameter into a `u16` local and extend it differently at the first use (`(s16)width + 1`)
- a halfword value sign-extended in its own register for a call → write the expression at each use, no 16-bit local: a named `s16` splits into a word and a halfword copy
- the callee masks (`andi`) or extends an argument its callers pass whole; the retail unit had no prototype → declare `T name();` with the callee's return type; the defining unit keeps the true prototype; an image whose callers narrow differently keeps its own with a `sig-kept:` note
- the argument setup disagrees with the prototype → cast the callee at the call with a `FAKE:` note; the shared prototype stays
- a callee that reads no argument while its prototype has one → if no caller passes it, the parameter is `void`
- `negu` + `andi 0x7` of a byte flag, retail negating the zero-extended copy → `flag ? 7 : 0`, not `-flag & 7`
- `andi 0xff` then `negu` on a byte member stored back → `u32 m = (u8)member; member = -m;`
- `bgez` + `negu` → `abs(v)` or `ABS(v)` from `<abs.h>`; after one difference `abs(a - b)` (`ABS` recomputes it); when `negu` writes the destination variable `if (v < 0) v = -v;`
- a sum shifted into the same destination (`addu s0,sX,sY; sll s0,s0,N`) → `x = a + b; x <<= N;`
- a masked sum added into the register of its last operand (`addu v1,v1,v0`), retail adding into the first, before `<< 8` → the shift as a multiply, `(x & 0xF) * 256`
- a constant added to its own term first (`addiu v0,v0,72`, then `addu`) → cast the first sum to the store's type: `(s8)(row * 12 + 72) + (height - offset)`
- `col*4 + base`, then `row*112` added → index the real 2-D array, `&g_AreaCells[row][col]`
- a load, an add, a store, then a test of the old value → `val = *p; *p = val + 1; if (val < N)`; decrement, store, test of the new value → `if (--x == 0)`
- a loop with no entry test, its back edge in the delay slot → `i = 0; do { ...; i++; } while (i < N);`
- two loop counters cleared in the other order → both in the `for` header in retail's order, `for (i = 0, count = 0; ...)`; a `count = 0;` statement clears `count` first
- `ptr++` and `i++` order, stack slots, or register order differs → `for (...; ptr++, i++)` fixes the increment order; local declaration order sets the slot order; inline temporaries instead of named locals change the register order
- packet fields at their own offsets from the walking pointer, the draft basing them on a shifted pointer (`sb v0,-17(s0)`) → `p = &prim[j];` each turn, not `p++`
- a loop over records at a fixed offset from a held pointer (`addiu a3,s0,-252` before the loop), the draft folding the offset into each pass → the shifted base in the `for` header, members by index: `for (i = 0, cards = closed - 7; i < 6; i++) cards[i].state = 1;`
- a saved register holds a value set before a loop that a spilled local copies at entry and mid-body (`sw s7,56(sp); lw t0,56(sp)`) → two locals: the register value (`span = timer * 2`) and the spilled copy (`join = span`) set before the loop and where retail stores it
- two loop values derived from `i` in swapped saved registers → assign both inside the `if`, the index first: `j = i + 1; x = (s16)(0x30 + i * 0x20);`
- two loop temporaries swap registers (`lh a2`/`lhu a3`) and no expression order moves them → write `for` or `do`-`while`, never a `goto` loop; compare the ranks in the `-dl` dump
- saved registers off by one value where the repeated block is a `do { ... } while (0)` macro → a plain `{ ... }` block: `do while (0)` counts as a loop
- a fixed-address base (`g_ScratchPadVectors`) loses its saved register to a loop counter → a pointer local set before the loop, the call's other corner arguments taken from it (`RotTransPers4(v, &v[1], &v[2], &v[3], ...)`)
- a flag in a saved register cleared above earlier calls, `li v0,1` beside it for a compare → a `u8` flag set to 1 before the call in the loop
- constants stored by a per-quad loop (`li v1,1`, `li v0,0x20`) held in extra saved registers s3/s4 → name the scratchpad cells as globals, not through a pointer local (check the `-dL` loop dump)
- a register differs through a whole basic block, nothing else does → delete the pin: plain declarator, another width, the computation inline; a `FAKE_BARRIER` between two statements → delete it unless a store or reload order changes
- a frame size no local explains, and the callee takes a buffer → `u8 scratch[N]` passed to it; `FAKE_STACK_PADS` only when no callee takes one
- a frame 8 bytes per read larger than retail, one symbol-plus-index table read twice → cast the second index, `D_TABLE[(s16)(g_Self->unk_06 * 3)]`
- a compare tree of `beq`, `slti`, `beq` whose arms jump to one shared store → `switch` with the cases in descending order, the last arm falling into the shared store
- a `switch` tree tested `==1`, `<2`, `!=0` → `case 0:`, `case 1:`, then `case 2: default:` last
- a `switch` tree whose last test (`bne v1,<n>,default`) falls into one case body → write that case first: bodies follow in source order
- a `beq` chain on a state byte, or a branch layout `if`/`else if` does not give on a 0/1 state byte → `switch` with dense small cases
- two `jal`s with the same arguments → write the call twice, no cached local
- `bne` with a constant in a register for two calls differing in one argument → `if (x) f(1, 2); else f(0, 2);`
- a store, then a reload of the member for the test → `g_Self->m = f(); if (g_Self->m != 0xFF)`
- a store in a branch delay slot → write the store before the test
- one `move v0,s0` return shared by the found path and the path after a call → a `u8` result local and `goto done;` to one `return result;`
- N words copied from rodata to the stack, then `jalr` → `Callback h[N]; __builtin_memcpy(h, TABLE, sizeof(h)); SYS_DISPATCH_BYTE(h, mode);`
- two stores of one value, the later field first (`sb v0,28(s0)` then `sb v0,12(s0)`; `sh v0,6(s0)` then `sh v0,4(s0)`) → a chained assignment, `p->u0 = p->u2 = v;`, `rect->w = rect->h = 16;`: the right-hand store comes first and the base register is the address stored second
- byte stores through `g_Self` that reload it after each store → `t->step = t->unk_03 = t->unk_04 = 0;`; the pointer reloaded per group of stores in its own scratch register → one `Actor*` local per reload group (`task`, `task2`)
- a record pointer reloaded after a byte store through it, kept across word stores (`sb zero,5(v1)`, reload into `a1`, `sw zero,8(v1)`) → a byte store makes cse forget the pointer global, a word member store does not: `rec->word = rec->byte = 0;`, the word a record member (`((View*)rec)->word`)
- a fixed address `g_Battle+0xDE` among other stores → the struct member `g_Battle.unk_DE`: a member orders against other stores as retail does, a raw global does not
- an address built once with `lui`/`ori`, or two addresses related as "register minus N" → `lui`/`ori` is a literal address (`SP_REF`, `MEM`) that GCC keeps in a register; `lui`/`addiu` is a symbol; related addresses are offsets of one symbol
- one address built once and read at `0(reg)` several times while the fields 4 to 16 bytes above it load direct → read the fields through the block starting at the lower symbol (`BLOCK->window.text.x`)
- a global's address kept in a register and later members at `N(base)` (`la v1`, then `12(v1)`), the draft going absolute → each access a direct member of ONE symbol; if cse2 folds back what cse1 related, `FAKE_ORDER_FENCE()` after the first access
- a base register loaded in a block beside `lui at` accesses to other members → a pointer local holding exactly that address of the base's symbol, set in that block and again before its next use (`frame = &g_T[19]; frame->active = 1;`, later `frame = &g_T[19];`); not across a join or a call path
- a store at a fixed offset from an address loaded in the same block (`la v1`, `sb zero,0(v1)`, `sb v0,-36(v1)`), `p[-1].field` storing absolute → step the pointer, `p -= 1; p->field = v;`
- element fields stored through `base + index * stride` with the base in a saved register → `(&g_Table[i])->member`; `g_Table[i].member` folds the symbol into each store
- `lui at` stores to `g_Game.current` beside a separate `lui`/`addiu` of `g_Game`, the draft building the base from the store address (`addiu v1,a0,-960`) → store through an alias symbol (`g_GameState`) or an extern alias at that member's address: two symbols are not related values
- a scalar read-modify-write, both accesses absolute, ordered before a later indexed member access → store through an alias symbol at its address declared as a one-element array (`g_Gauge[0] = D_X - n;`)
- a global re-read for a call's arguments after a test that loaded it (`lw a0,X`, `lw a1,Y` before the `jal`) → one use through the `Coord` alias (`g_AreaScrollTargetCoordX.fixed`), the next through the plain scalar (`g_AreaScrollTargetX`)
- a read of `g_AreaScrollTargetX`/`Y` moved above a store through a task pointer → read and write `g_AreaScrollTargetCoordX.fixed`/`Y`: a union member read stays behind a pointer store
- a load-delay `nop` the scheduler could fill, later loads kept behind a global store → read the member through `LOW()`
- table bytes loaded one by one between the stores that use them → the table is `const`; read it through a plain view, `((u8*)g_Table)[i]`
- a value stored to a scratchpad halfword and shifted again for the call argument (`sll v0,a0,8`, `sh`, `sll a0,a0,8`) → pass the cell, `f(*cell)`
- one `addiu v,i,-3` and stride product for an enemy row read at two members, the draft multiplying again → `slot = index - 3;` in an `s32` local, index `g_BattleEnemyBattlers[slot]`
- an add into a saved register that nothing reads, the register cleared before its next use, flow deleting it in the draft → a `u16` total and `count = (u8)total >> 8;`: flow keeps the add, combine turns the read into the clear; the read is always zero
- parameters copied to saved registers in another order, every other instruction equal (the draft copies the clut first) → `getClut(clut * 16, 494)`, not `(clut & 0x3F) | 0x7B80`
- two `GetGraphType()` calls, then a page constant for type 1/2 and one for the others → `getTPage` decoded from the pair: `0x125`/`0x55` is `getTPage(0, 2, 320, 256)`, `0xA5`/`0x35` is `getTPage(0, 1, 320, 256)`; one value on both sides still decodes (`0xF` is `getTPage(0, 0, 960, 0)`); a mode from variables stays open-coded
- stores to `x0,y0,x1,y1,...`, `r0,g0,b0` or `u0,v0,...` of one primitive in field order → `setXY0/2/3/4`, `setRGB0..3`, `setUV0/3/4`; one corner and a size is `setXYWH`/`setUVWH`; another order is by hand; `b0` first: `p->r0 = p->g0 = p->b0 = v`
- three stores `vx,vy,vz` to one `SVECTOR`/`VECTOR` → `setVector(&v, x, y, z)`; a copy or a run ending in a literal `0` often needs plain assignments
- offsets added to the corners of one primitive in an interleaved order (`x0`, `x1`, `y0`, `x2`, ...) → write the adds in field order: sched interleaves them itself
- a parameter in a higher saved register than the ones stored first, with a raw and a masked use → store the short-lived values first (`setXY0` before `setWH`)
- a twin's body walking two records with one `u8*` local, typed `Character*` locals moving the loop counter → keep the single byte pointer for both records and change only the copy sizes
- a second `sll a0,v0,6` of an angle computed twice, not shared with the scratchpad store → declare the angle source `u16`
- a value kept unmasked and masked at every use (`andi t4,t8,0xff`) → a `u8` local; an `s32` local with `(u8)` casts is set once, so the scheduler moves it
- one `sb` shared by two arms (`j` with `li v0,4` in its delay slot), pointer in a lower register than the draft's → store in each arm (`*flag = 4;` / `*flag = g_Mode;`); a local for the value loads the constant early
- stores through a pointer (`sh t0,8(s2)`) and direct scratchpad stores kept in source order → write the direct stores as members of the scratchpad record (`SPAD(0)->vectors[1].vy`); a scalar store at a fixed address (`SP_REF`) is reordered against them
- an `andi 0xff` after the `andi 0xf` of a `u8` member, before its `sll 8` → `(task->unk_0B & 0xF) * 256`; `<< 8` and casts keep the narrowing
- `addiu v0,v0,7` then `subu a0,v0,s7` where the draft subtracts 7 from the variable first → `(7 - i) * 8 + (7 - phase)`
- a store address summed into a third register (`addu a0,a1,v1`) in two cases of one switch → one pointer local for the final address in both cases (`slot = dst + n; *slot = v;`)
- `beqz` on a count before a loop with a signed `slt` test, where a `while` gives `blez` → `if (count == 0) return; do { ... } while (i < count);`
- a loop call argument `(i<<21)+0x100000 >> 16` with `lui 0x20` re-created each pass → `(i * 0x200000 + 0x100000) >> 16`; a hand-kept `x += 0x200000` is hoisted into a saved register
- a retry loop whose index-0 pass skips the compare (`beqz` over the compare loop) → `do { v = f(); *p = v; if (i == 0) break; for (j = 0; j < i; j++) { if (tbl[j] == v) break; } } while (j != i);`, `i = 0; p = tbl;` as separate statements before a `for (; i < n; i++, p++)`
- a `mult` by a small constant (`li v0,0xE; mult a0,v0`) where the draft emits shifts and adds → the factor in a local in the using block, `s32 k = 0xE;`
- loop bound `start + (count + 9)` added as `addiu v0,v0,9` on the count then `addu` with `s2`, draft adds 9 to the start first → hold the constant in a local set at entry, `rows = 9;`, and write `i < start + (count + rows)`
- a scan constant set in the entry block ahead of the panel base (`li a2,7` after `move a0,zero`) and kept in a register → an `s32` local set right after the counter, `i = 0; terminator = 7;`
- the scratchpad cell loaded before the slot-index store and again for a later member update → store the cell into the slot first, then the byte clear: `slot[i].target.party = g_Self; slot[i].header.mode = 0;`
- a facing byte stored in each arm of a two-level side test, each arm re-reading the actor, one shared tail → four arms, each `g_Self->facing = X->facing [^ 2];`; a local or `?:` merges the arms
- two `Coord` members written as halfword pairs with the table load between the stores → integer part first: `pos.x.part.integer = table[i]; pos.x.part.fraction = 0x8000;`
- an `lbu` from a volatile global used directly in `sltiu` with no `andi` → read the byte through a non-volatile pointer cast into a `u32` local
- a repeated run (`prim = (POLY_G4*)g_GfxPrimCursor; SetPolyG4(prim); SetSemiTrans(prim, 1);`, a `rsin`/`rcos` pair) that a macro would put on one source line → keep it written out: `-g` line notes keep a source line's instructions together, so a macro or joined line changed the code
- statement macros for written-out runs: `setRGB0`..`setRGB3` equal → `GFX_SET_RGB_ALL(poly, r, g, b);`; scratchpad vertex 0 zeroed, 1 copied from 2, 2 from `rsin`/`rcos` of one angle → `GFX_STEP_TRIANGLE_FAN(angle, radius);`; `g_ScriptVars[0]`..`[3]` zeroed → `SCRIPT_VARS_CLEAR_ALL();` (`..._EXCEPT_CHOICE`); `SetDrawMode` then `GFX_AddPrim` of a `DR_MODE` → `GFX_ADD_LAYER_DRAW_MODE(layer, tpage)`, `GFX_ADD_DRAW_MODE(tpage)`, `GFX_ADD_DITHERED_DRAW_MODE(layer, tpage)`; `x = g_Self->unk_09 - 1` stored back → `ACTOR_COUNT_DOWN(remaining, field);`; `UI_MessageStartArea(id)`, `g_GameRequest = GAME_REQUEST_MESSAGE`, scene step → `SCENARIO_MESSAGE_WAIT(id, step)` (`MESSAGE_START_WAIT(id)` without the step); `step_05 = 0; state_04 = 0;` → `SCENARIO_RETURN_TO_START();`
- `bmagic.h` macros: `BMAGIC_EFFECT_COUNT` rows zeroing `header.flags/mode/step` → `BMAGIC_CLEAR_EFFECTS(i);` (keep the loop in `magic003/03`); palette row 26 and arena row 26 into two `u16*` → `BMAGIC_POINT_AT_PALETTE_ROW(dst, src, i);`; `Effect_SetActorMatrix();`, draw, `PopMatrix();` → `BMAGIC_DRAW_IN_ACTOR_MATRIX(draw);`, under `header.flags != 0` → `BMAGIC_DRAW_IF_ALIVE(draw);`, plus `header.step != 0` → `BMAGIC_DRAW_IF_RUNNING(draw);`, after `SYS_DISPATCH_BYTE(table, g_Self->header.step);` → `BMAGIC_DISPATCH_AND_DRAW(table, draw);`; with the effect's own matrix call → `..._IN_OWN_MATRIX(set_matrix, draw)` variants
- `lui 0x1F800044` and a load before every access → a symbol for the cell (`tools/build/symbol.py add`); a cast of a constant address or of `g_ScratchPad` makes GCC hoist the base
- a call result narrowed into a fresh register (`andi a0,v0,0xff`) where the draft narrows in place → declare the slot `u32` and mask the call with `& BYTE_MASK`
- a palette scaler whose green channel is copied unscaled (`andi a1,v1,0x1f`, `sll a1,5`, two `mult`) → scale red and blue, green as `(color & 0xFFFF) >> 5 & 0x1F`; declare `color, red, green, blue, dst, i` in that order, which alone moves the pointer and colour registers
- a byte-or-0xFF copy: load `v0`, test, `li v0,255` in the `beqz` delay slot, reload in the fall-through, one `sb` after the join → an `s32 letter` local: `letter = tbl[...]; if (letter == 0) { letter = 0xFF; } else { letter = tbl[...]; } *dst = letter;`; a `u8` local or `?:` leaves the result in `v1`
- `li -1` for a 0xFF cap (draft `li 255`) or the reverse → an `s8` local gives `li -1`, a `u8` local `li 255`
- a loop over battlers with a hoisted byte offset (`s1 += 0x118`) and a separate counter in `s0` → an `s32` counter, slot id cast at the call, `(u8)(i + 3)`
- a store of the unmultiplied operand between `mult` and `mflo` → keep the raw member in the local and multiply at the use (`step[0] = task->unk_64; cur[0] = to[0] + step[0] * frame;`)
- sprite record stores in retail order (`u0 v0`, `w h`, clut, `0x80` colour bytes last) → permute the store groups with `match.sh` (24 orders), copy the last parameter first (`slot = index;` ahead of the `GetGraphType()` test); same for 3-4 init stores sharing a `g_Self` load
- frame 8 bytes larger in retail, every instruction equal, no callee takes a buffer → `FAKE_STACK_PADS(u8, 8)`; one `Coord x = {value};` on almost any argument gives the same 8 bytes, so replace a pad only when the union count equals the plain-word arguments of its position calls
- frame bytes no local explains, GCC `-dl` lists a pseudo `ST_REGS or none` that no insn uses → an orphan (reload gives it a slot, 4 bytes, 8 when narrow) from an `s16` compare's `sll`/`sra` pair, a symbol-plus-index row read before and after a call, or a `u8 [][3]` table read through a cast record pointer (`((Rgb3*)T)[i].g`) or offset base (`(&T[0][k])[i * 3]`); change the form (read the member after the call through its own byte view with the index narrowed, `D_COUNT[(s16)(i * sizeof(Row))]`; typed table or separate byte symbols), never pad
- frame 8 bytes larger in retail, extra slot above every spill slot, in a function adding a constant to fixed-point members after its projection calls → a brace-built `Coord v = {value};` for the constant in a block opened after the last spilled value is set; before the first `RotTransPers` it takes a lower slot
- frame bytes per call of a small helper → a `static inline` helper whose local is a record or has its address taken: each inline site keeps its own slot
- frame 8 bytes off per narrow counter or member stepped by one → switch `x--` against `x -= 1` (`++` against `+= 1`)
- untouched bytes at the frame bottom above 0x10(sp), calls taking 4 arguments or fewer → a deleted call's outgoing-argument area: a 7 or 8 argument call under a constant-false test; only when a sibling makes that call live
- draft frame 8 bytes per slot larger, every instruction equal, two `Coord` unions set half by half in registers → change the half-store order between probes (`b.part.fraction` before `a.part.fraction`)
- frame bytes no local explains, 8 per fixed-point argument of a call (0x10 per `Area_HeightSample` or `Area_CellAddPrim` call), often with a load or `addiu sp` one cycle off → a brace-initialised union local per argument in a block at the call: `Coord x = {value}; Coord y = {value}; f(x.fixed, y.fixed);`. The constructor leaves a `(clobber (reg x))` no pass deletes, so the pseudo gets an 8-byte slot and fills a scheduler cycle. Never pad
- an unused or oversized array local sizing a draft's frame (`u8 scratch[32]`, `s32 point[8]` for three words) in a function with position calls → the constructors above in disguise: size the array for its use and write `Coord x = {value}; Coord y = {value};` at the call
- a frame 16 bytes larger than locals and calls need in a function that draws or places at a cell, or an empty function with a 16-byte frame → a position pair for a call that compiles to nothing: two unused `Coord x = {v};` reproduce it with any value; keep `FAKE_STACK_PADS(u8, 16)`
- a load on the other side of a store than retail, or two stores swapped (`-dS`): class each access fixed (global plus constant) or varying (register in the address), record (member, element) or plain (name, `*p`, `LOH()`). Fixed and fixed pass when the symbols differ; varying and varying never pass unless each names its own global (`gA[i]`, `(&gB)[i]`, a cast view); fixed and varying pass only when the fixed one is plain (scalar, `LOH(g)`) and the varying one a non-char record access (`p->m`, `p[i]`, `gA[i]`). Store pairs the same
- to hold a load or store behind a store, read the fixed global as a member or element or store through a plain view (`LOH(prim->y3)`); a char-typed varying access passes nothing; to let it pass, the reverse. `volatile` orders only against `volatile`
- an angle byte sign-extended then shifted (`sll a0,v0,24`, `sra a0,a0,16`) ahead of `rsin` → `rsin((s8)phase << 8)`, the scratch cell storing the unsigned `phase << 8`
- a per-actor record read as `lui at; addu at,at,idx; lw lo(at)` for every member → byte arithmetic from the array start, `*(s32*)((u8*)g_Actors + ofs + 0x34)` with `ofs` a `u32`
- two address adds in retail order `addu v1,v0,a1` (offset, base) where the draft emits `addu v1,a1,v0` → write the sum as integers, `(u8*)(offset + (s32)dst_base + i)`
- `y + n * 13 + 26` where retail adds `26` before the base → `base + (n * 13 + 26)`
- two stack words advanced by the same constant at the end of an outer loop, one copied to a saved register before the inner loop → a two-dimensional array indexed by the outer counter (`[row]`, `[row - 1]`)
- a value copied to a second saved register before a loop (`move s5,s0`) while the first goes on with a sum (`addu s0,s0,v0`) → an `s32` stepped and stored (`y += FIXED_MUL(...); v.vy = y;`) and an `s16` copy taken before the step that the loop reads (`centre = y;`)
- two adjacent word globals stored to `x` and `y` members, the second loaded after the first store (`sw v0,52(v1)`, `lw v0,%lo(G+4)`, `sw v0,56(v1)`), draft loads both first → read them as one record, `((AreaScrollTarget*)&g_AreaScrollTargetX)->y`, stores in `x`, `y`, `z` order
- two arms computing the same expression of a parameter separately (incoming register vs its copy), draft merges the stores → make the parameter narrower than `s32` (`s16 degrees`); check the callers' argument code first
- a distance test with the right `bgez`/`negu` but wrong registers (retail `subu v1,v1,a0` into the first operand's register) → `abs(a - b)` with no local; `ABS(d)` or `if (d < 0) d = -d;` is a branch
- a two-part test ending `slt v0`, `move v0,zero` early in the first block, no temporary in `v0` after → `if (a) { if (b) { return 1; } } return 0;`; `return b;`, a result local and `a && b` keep `v0` free
- a global read again after a store to an array element, and the stored element loaded again → store through a pointer local, `p = &table[i]; *p += n;`; `g_Self` reloaded after byte stores to an indexed record: put the word store that reads it first
- a call's constant arguments (`move a0,zero; li a1,491`) above the copies of two `s32` parameters (`move v1,s1; addiu s1,s1,64`) → the parameters are `s16` and the corners one `setXYWH(prim, x, y, w, h)`; `left = x; x += 64;` on `s32` parameters keeps the copies first
- a packed value stored to a global, then its low byte tested from the register → build it in a local first operand first (`v = (a << 15) | (b << 8) | c;`), store it and test `(v & 0xFF)`
- `andi 0xFF` on a `u8` counter before `sll 3`, stored to a byte → `count * 8 + 1`; `count << 3` folds the mask away
- a byte clamp against one level: `sltu`, `beqz`, `move` of the unmasked level, store in the next test's delay slot → `dst[i] = (src[i] < level) ? level : src[i];`; a value local with an `if` gives each channel its own register
- a loop switch case whose own `j top` carries the cursor step in its delay slot, draft one instruction short → end the case with `break` and let the step after the switch run; a second `p++; continue` merges with the tail and drops one jump
- a walking pointer initialised in the loop preheader (`move t1,t0` after the count test) and a count re-read as `lhu 2` → index the outer pointer (`record[i + 1]`, `((u8*)record)[i * 4 + 5]`) and test the count as `(s32)(word >> 16)` with the word re-read at the loop end
- a table address summed in another order (`x*4 + base` first, retail adds the column to `row*4 + base` last) → two statements with a row pointer, `row = base + y * width; cell = (T*)(x * 4 + (u32)row);`
- `lw` of a whole word then `sll`/`sra` pairs, where a draft with 8-bit members or bitfields loads bytes → shift the word: `((w) << 16) >> 24` per byte. Both `||` operands share one early `lw`; a read after a store is narrowed again (`lb -1`, `lhu 2`, `lbu 3`): copy retail's width and cast
- a call's `short` result stored to a byte and tested `sll 24`/`sra 24`, no `sll 16`/`sra 16` → an `s8` local
- one `sll` then two `sra` on one value → an `s16` local set from `(s8)x`
- `lbu`, `sll 24`, `sra 24` for a signed byte factor in a product stored to a halfword → narrow the product: `(s8)table[half] * (s16)actor->screen_y` with `s16` locals
- an `s8` table value shifted left (`lb`, `sll 7`) → multiply: `table[i][0] * 128`
- an `s16` member loaded `lhu` in a sum stored to an `s16` → cast the operand: `error += (u16)delta.vy * 2`
- a position pair stored `addiu` then `sh` of a negative constant and read `lhu`, where `u16` members need `LOH(x)` at every store → keep the declaration needing fewer casts across matched users: signed `DVECTOR` with `(u16)` at `lhu` reads, or `Vec2U16`
- a table byte `lbu`, `sll 24`/`sra 24` into a `mult` with an `lhu` halfword → a 16-bit multiply: `s16 product`, `s16 offset`, an `s16` member; an arm adding the offset writes `corner = base; corner += offset;`
- `addu` operands swapped in a sum with a `short` (`y + height`), or `x + 2 + half` folded to `x + (half + 2)` → `s16` variables on both operands; `(s16)(x + 2) + half` keeps the inner sum
- an absolute difference whose compare loads the second operand first (`lh v1,second`; `lh v0,first`; `slt v0,v0,v1`) → `(second > first) ? second - first : first - second`
- a packed word to a coordinate as `srl 8` and `and 0xFF0000`, where `TO_COORD(word >> 24)` gives `srl 24`/`sll 16` → `(word >> 8) & 0xFF0000`, `word & 0xFF0000`
- `x + 2` in a second saved register copied back (`addiu s1,s4,2`, `move s4,s1`), the second later stepped alone → `x += 2; right = x;` with `x` a `u16` parameter and `right` a `u16` local, then `right + width - 1`
- `andi x,x,0x8000` of a loaded value after the `multu`, quotient in the wrong register → compute the mask into a `u32` local before the division
- a bounds test with two `sltu` or-ed into one branch → `(u32)x >= w | (u32)y >= h`
- two bounds of one value as two `slt` against `lui`/`ori` constants → nest the second bound in its own `if`
- a `lui` constant added after `sll 16` and rebuilt after each call (`sll v0,v0,16; lui v1,0x100; addu`) → sum inside the shift: `TO_COORD(f() + 0x100)`
- a table offset added after the `- 0x80` bias (`addiu v1,v1,-128`, `addu v0,v0,v1`) where retail adds the biased cell to the table byte → `((pos + offset) - 0x80 + table) * 128`; other groupings reorder it
- a `beq` chain where retail has a jump table whose other entries go to the default → empty `case N:` labels until the switch has five case nodes; adjacent labels on one body merge into a range that counts as two, so space them out
- a byte tested `beqz` to one arm, `beq 1` to another, then `j` out → a `switch` with `case 0` and `case 1`, not an `if`/`else if` chain
- `beqz r,case0; beq r,1,out; j default` where the draft's `switch` inverts the first test to `bnez` → `case 1: break;` before `case 0` (which falls into `default`)
- `beqz` to the epilogue with `move v0,zero` in its delay slot, then `bnez` with `li v0,1` in its delay slot and `move v0,zero` after → `if (!a || !b) { return 0; } return 1;`; `if (a) { if (b) return 1; }` folds the second test into `sltiu`
- a 0/1 result in `v0` zeroed before the tests (`move v0,zero` at top) and the last flag computed straight into `v0` → one condition, constant returns: `if (a && b) return 1; return 0;`
- a `.rodata` row then a `bin` row in `splat.yaml`, the table landing after the bin's bytes → `bin` rows link into `.data`: make every row after the first `.rodata` row a `.rodata` row of a C unit
- the timer and the flags it guards reached from one base register (`addiu a0,s0,0x63A`) → members of one symbol (`g_SaveData.scene_event_timer`, `.scene_event_flags`), not two globals
- a callee-saved counter stepped in a call's delay slot or between its argument loads → put the step after the call statement; zero-inits and a parameter copy too
- an `li` in a delay slot after a global store → assign the constant to a local before the global store
- a constant loaded at the head of a run of stores (`li a1,7` above unrelated stores) → a local set twice or more (a once-set pseudo sits right above its first use). The reverse (an argument computed early, retail last) → give that use its own once-set local
- constants loaded at entry for a run of literal stores (`li v1,1`, `li a0,2`, `li a1,-100`), one register reused per value → literal stores in member order, record by record; locals for the constants are folded back
- a constant in the branch delay slot, then the `g_Self` load, a `nop` and the store; the draft with the volatile cell loads `g_Self` first → read through a plain view, keep the volatile cell for the stores: `((Actor*)*(struct Self**)&g_Self)->header.mode = 0x17`
- a prim byte read back right after its constant store (`sb v0,12(s0)`, `lbu t1,12(s0)`), copies stored at the end → plain field statements (`prim->u2 = prim->u0`) with a store to another field between the store and the read; search the order from retail's stores
- an operand of the next test computed in the delay slot of the previous `bnez` (`andi v0,a0,6`) → nest the test, assign that operand to a local first
- a spilled argument reloaded (`lw t1,24(sp)`) between two primitive stores → write the corners as `setXY4`/`setUV4`, or the store order that puts the reload's first user where retail reloads
- a read-modify-write member loaded right after its first store into its own register (`a2`, `a3`) and stored back late → `prim->y2--;`, not `prim->y2 -= 1;`
- two prim fields reloaded into `a2`/`a3` right after their first stores and written back after later adjustments → typed locals stored after the adjustments they span
- a frame 16 bytes larger, row products in stack slots (`mflo t0`, `sw t0,40(sp)`) while loop constants hold the saved registers → store each product once: `prim->y0 = prim->y1 = base - row * step;` in place of `setXY4`, which reads it twice
- saved registers rotate among values that live across calls, or two swap → change a use count (re-read or reuse, inline or a local, an earlier or later last use). Ties go to the lower pseudo: parameters, named locals in declaration order, then temporaries in evaluation order; swap the declarations or operand order
- callee-saved registers saved in another order in the prologue → make one local 8-bit (`u8`, `s8`)
- a parameter lands in a saved register where retail consumes it from `a0`/`a1` (`move s5,a0`, `sw s5,44(sp)`), a pinned copy only adds `move t0,s5` → its pseudo is allocated before any local, so `FAKE_REG` and local copies cannot reach it: lower the pressure around it or accept the frame word
- a 0/1 flag or byte argument made in `v0`/`a0` and copied to an `s` register (`sltu v0`, `move s2,v0` in a delay slot) → declare the flag `u8` (`u8 blocked = F() != -1;`) and the parameter at its stored width (`u8 type` for an `sb`)
- a block-local value in `v1` where retail has `a0` (or `a0` for `a1`) → a value copied to or from a hard register takes it when free: pass it straight as that argument or reuse the parameter
- a value kept in `a0` across an if/else (`andi a0,a0,0xfff` in one arm) → one variable updated in each arm and passed as the argument
- a clamp with the bound in the argument register and the clamped value in `v1` (`move v1,a3`, `andi a3,v1,0xff`) → assign the clamped variable in each arm (`if (limit < box.h) h = limit; else h = box.h;`)
- a case's block-local values one register up before a `j` to the epilogue with `andi v0,...` in its delay slot → `break` to the function's own `return value;`, not `return value;` in the case
- a step-switch local (actor pointer, slot) in a saved register, or in `v1` where retail has `v0`, in only some cases; or a spawned-actor pointer in `a0` where retail has `v0`, set in several arms → declare the local inside each case's or arm's block
- `bnez v0,L` with `ori v0,s0,2` in its delay slot and `move v0,s0` after, a symbol address rebuilt after the join → an `if`/`else` assigning a second local, the first value an `s16`: `odd = f() != 0; if (g() == 0) { row = odd; } else { row = odd | 2; }`
- two arms that each load every argument of one shared `jal`, `(s16)x` shifted in both → two calls with stepped values written from the counter (`left + i * 32`, `table[first + i]`), not a hand-stepped `x += 32` used twice
- an address rebuilt in one arm (`addu v0,t5,a3`, `lw a1,4(v0)`) with the index first → the stepped index in a local
- arguments copied to `t0`/`t1` and a constant base in `t3`, reached by the draft only with register pins → one local per partial address sum, base added last (`cell = column_offset + row_cells`)
- the copy of the second argument (`move s3,a1`) mid first block, just before another value takes `a1` → copy the parameter to a local first, then assign the new value to the parameter
- a call result negated in `v0` and moved to `a0` (`negu v0,v0` ... `sra a0,v0,0x10`) where retail negates straight into `a0`, after two arms that call one function → assign each arm's result to one `s16` local and call once after the `if`/`else`
- an argument copy (`move a0,s1`) after arithmetic on a call result, where retail has it right after the call → assign the bound inside the store expression (`- (lower = offset - 0x40) + 8`)
- constant addresses kept in saved registers across several calls → write each block's stores in member order, not retail's scheduled order (the allocator ranks by live length counted before scheduling)
- one walking register for a row loop, pointing at the row's last written member with negative displacements (`sb a3,-3(a0)`) → index the typed array in every store (`g_Rows[i].active = 1;`) with an `s32` counter tested `(u16)i < n`
- values read again after an `if (c) v = a + 1;` join, where cse carries them across → invert so the copy is the then-arm, `if (!c) v = a; else v = a + 1;`: the join stays and cse stops at it
- a store at an if/else join kept before the next statement's loads or call setup (`sw` then `addiu a0,sp,16`) → write the store in both arms; cross-jumping merges them. Same for a block copy ending both arms, a byte loaded above a joined store (set the default before the branch, read in both arms) and a test exiting by `bne` into another case's identical test (drop the `else`)
- two cases ending in the same variable clears and `j` to a shared reset tail → write each ending in full, no `goto` to the shared label; for counter bumps through one shared `sb`/`addiu`/`sb` tail, write each in place (`step = N;` then `g_ScriptVars[0]++;`), `state_04 = 0;` before `step = 0;` when retail clears it first
- two arms storing through different registers (`sw v0,8(at)` / `sw v1,8(at)`), then one shared load and store after the join → write the shared statement at the end of both arms (`words[2] = x * 4; words[3] = x;` / `words[2] = x * 6; words[3] = x;`)
- an index multiply formed well before the indexed loads (`lui at; addu at,at,t2; lw` much later) → an unused pointer there, `actor = &g_Table[i];`, with reads written `g_Table[i].member`
- a table offset (`sll v1,s3,2`) formed before two nested scans, copied to a saved register for the inner scan only, formed again at the bottom of the outer → `if` + `do`-`while` scans, the offset a local set before the outer scan and after its step (`x++; rect = i * 4;`), and a second local in the inner `if` (`scan = rect;`)
- a record's base hoisted before a loop (`lui`/`addiu s2`, then `lw 8(s2)`) while stores before it use `lui at` → read the global's members directly, no pointer local
- loop setup (`move s4,zero`, hoisted constants) after the stores that precede the loop → an `if`/`else` before the loop whose arms each end with that store; else `FAKE_ORDER_FENCE()` before the `for`
- an `lh` into `v1` copied to a saved register before a loop (`lh v1,54(v0)`, `move s4,v1`), the other coordinate copied too (`move s7,s5`) → `s32` locals with an `(s16)` cast at each use
- the loop preheader computes hoisted invariants (scratchpad addresses, a constant `1`) before the counters' starting values → write each stepped value from the loop counter (`i * 18`, `(i - 1) * 18`) and each constant as a literal
- two inner-loop invariants hoisted in the other order (retail `sltu t5,v1,t8` before the row address) → assign both as locals at the top of the inner loop body in retail's order; give a `u32` + `u8` sum both `u8`
- a loop-invariant address or constant in a saved register (`lui s7; addiu s7`) that retail forms at each use in the loop, or the reverse → `-dL` prints `N real insns`; change N by an instruction combine deletes later (a wide local narrowed at its use adds one, `x + i * 48` adds its multiply)
- the counter kept beside a register stepped by an invariant (`addu s2,s2,s8`), `j * 8` rebuilt from a spilled value each pass → `j = i * steps;` at the loop top, not `j += steps`
- a record member or array element re-read every pass while a global scalar sits in a register, or the reverse → a global scalar is hoisted past array and member stores (`g_Out[i]`, `p[i]`, `p->a`), a member or element only from a loop with no store; a plain `*p` store or a call reloads both
- `lw sym+4(reg)` with the counter gone and the test against `n << 3`, or the counter kept beside a byte offset stepped by the stride → the counter goes only for a power-of-two element size with an `s32`/`u32` counter used only as the index; stride 3, 6, 12 or 36, a second use of `i`, a bound re-read after a call or a `u8`/`s16` counter keeps it
- scratch vector stores `lui at; addu at,at,v1; sh 20(at)` with the offset stepped by 8 → store each member, `g_ScratchPadVectors[j].vx = ...;`, not `setVector(&...[j], ...)` or `SPAD(0)->vectors[j]`; a table read through byte arrays and a hand-stepped row (`row += 3`) → declare it with its real shape
- a global's address held in a register and stepped (`addiu v1,v1,0x30`, `addiu s0,a0,0xB4`) → walk a pointer local: `p = &D_A; i = *p; p += 0x30; state = (s32*)p + i;`. A pointer local to one byte (`bank = &D_B;`, `*bank` at each use) gives a callee-saved address register with a fresh `lbu 0(s0)` per use
- a read-modify-write of a scalar global through a built address (`la v1`, `lhu v0,0(v1)`, `addiu`, `sh v0,0(v1)`) → a pointer local set just before the update (`substate = &g_GameEntrySubstate;`); replaces `FAKE_VOLATILE`
- a counter cell re-read after each slot store through an index (`lh` again before each `g_Actors[n].m = v`) → read it as its record member (`g_ScratchPad.cells.halves[0]`): a fixed member is forgotten at every store through an index, a plain scalar is not
- an index table read that retail keeps below a store through an indexed record (`lbu` of `g_CharSlot[6]` after `sb` to `g_Characters[...]`) → drop `const` from the table's declaration
- back-to-back stores to the task cell kept (`sw` to `0x1F800044` three times, the middle value dead) → store the overwritten value through the untyped view (`*(void**)&g_Self = g_Game.members;`)
- a record set up through one base register at offset 0 (`sb 0(a0)`) and again at a later record's offset (`sb 0x6C(a0)`), every other member by `%lo` → every store through one record pointer stepped to the next record (`panel = &g_UIPanelTasks[16]; ...; panel += 3;`)
- a global read-modified-stored with its own `lui` at every access, or the reverse (one `lui`/`addiu` and `0(reg)`) → the first is a scalar variable, the second a record member or array element (`g_Record.member`, `table[0]`). Spell the address as retail does, not a pointer local or `volatile` cast
- a global loaded again after an `if` whose body only stores to another global → the store is a member store (record, union, array element): it drops every remembered memory value after a skipped block, a scalar store only its own. Store through the record, `((ScriptVarsRecord*)g_ScriptVars)->word = 0`
- a value loaded again in an `else` arm or after a test, and `-fno-cse-follow-jumps -fno-cse-skip-blocks` brings the draft close → retail's label has more than one jump into it: write one condition, `if (a && b) { } else { }`, or nest the later `if` in the earlier. The flags only probe a one-off `tools/harness/cc.py` compile, never a build setting
- `addiu v0,a0,-21` before each table compare after a `cell_x == 22` test, the draft folding it to a constant → write `cell_x - delta[dir][0] == 21`; `delta[dir][0] == cell_x - 21` lets cse fold `cell_x - 21` to 1
- a member read through a pointer or `SELF` loaded again after its store or an earlier load → cse forgets a value at a varying address at the next store of any kind; a scalar or the task pointer word survives word and halfword member stores, not a byte or `*p` store or a call. Put retail's storing statement between the two accesses before any `FAKE_VOLATILE`
- `andi 0xffff` or `sll`/`sra 16` on a stored sum, or a `lhu` reload, the draft doing the opposite → a narrowing store remembers the wide register for every read width and sign; reuse needs no store between (move the read above the next store), a reload needs one
- a value loaded again at the join of a clamp → `if (x > k) { x = k; }` reloads `x`; `x = x > k ? k : x;` keeps the register and stores once
- a global word re-read each loop pass through a hoisted address (`la a2`, `lw v0,0(a2)`), the draft loading once → the pointer is not `const`: a `const T*` load passes every store and is hoisted
- a count global reloaded each pass of a loop that stores through a struct pointer → make the count a struct member (`D_801F6298.count`): a loop store to a struct member lets a plain scalar move out
- a retry loop whose label is one store (`sh v0,144(a3)`) that the first value and the decrement both jump to, the member loaded again after it → store the first value before the label, the decrement at the bottom, read the member after the label
- a panel byte stored after the following load, or an address kept in a register for one store where retail stores absolute → store as a member of the same record as its neighbours (`g_UIPanelTasks[20].active`, not the scalar alias `D_80148600`, which sinks below the next load); type a pointer to the slot before as the record (`frame[1].active`) where cse must not reuse the first address
- a field read through a pointer, stored at once, then the next field read (`lw v0,52(a0)`, `sw`, `lw a2,56(a0)`) → write the first store as a member, `g_SaveData.return_point.x = ...`, not the scalar alias `D_80145040`: a member store can alias the pointer read, so the next read waits
- flag stores to panel records in an order the header's scalar globals never give (two `sb v1` swapped), or a cursor stepped through a pointer local → the globals are members of one record array: `g_UIPanelTasks[18].state = 1;` in retail's order, the first store of a shared constant first, `g_UIPanelTasks[18].unk_0A--;` for the step; member stores keep order where `volatile` scalars do not
- stores to `sym+k` absolute (`lui at`) where retail uses the hoisted base of `sym` (`sh a2,24(s4)`) → read `sym[0].field` a second time just before those stores: cse gives the bare symbol a register at its second offset-0 use
- scratchpad cells read off one saved base (`la s1,0x1F800008`, `-8(s1)`) beside absolute reads, the draft pinning a pointer local with `FAKE_OPAQUE` → every cell read and store as a `g_ScratchPad.cells` member, no pointer local. A record store kept above scratchpad stores by a `volatile` member → `g_ScratchPad.cells.words[n]` members and a plain member store
- one scratchpad cell in a saved register (`la s0,0x1F800006`), the others absolute and reread after each store → a pointer local to that cell's member (`shade = &g_ScratchPad.cells.halves[3]`), every other cell a member, no `volatile`. Its address built first after a call (`lui s1,0x1f80`, `addiu s1,s1,12`) → compute the value first, `tick = timer * 3;`, store `*shade = tick;` after the other cell stores
- a global's address loaded again after a loop, or an address formed from another after a call (`addiu s0,s0,-1616`) → cse relates addresses only inside one extended block: name the global's members before and inside the loop, assign record and row pointers after it, write `(u8*)&g_Global` again after the call
- a loop table load as one `lui at; addu at,at,a1; lbu v0,D(at)`, the draft moving `D + index` out → keep the scaled index in the local (`facing = (direction & 7) * 2;`, `D[facing]`); `D[facing * 2]` expands to a symbol register the loop pass moves
- `lui at; addu at,at,a1; lhu %lo(T)(at)` with `a1` stepped by a record size, or reads at `%lo(T+k)` per field, the draft hoisting one base per field → declare the table as records in the image's header (`Vec3S16 T[3][4]`), read `T[i][j].x`; one symbol per field or `T[i * 3 + k]` gets a base each
- a word store at `lui at` plus an index sum with terms formed apart (`sll a3,s1,2` hoisted before the inner loop) → store through a member of a record cast from the constant address, `((AreaCellCorners*)((MAP_BUNDLE_BASE + 0x30) + (y * w << 2) + (x << 2)))->word = v`: the constant folds into the store and a member store does not alias the fixed scalar reads
- `lhu`/`lbu` plus `andi` on a global, or a `LOHU()`/`LOBU()` view that removes the `andi` and keeps one address register → a shared header declares the global `volatile`: make that declaration plain; the one unit whose bytes need the volatile read defines the header's opt-in macro before its first include (`FAKE_DECL_GAME_AREA_ID_VOLATILE`)
- each arm sets its own call arguments (`move a0,s0; li a1,1`) before a shared tail it jumps into, or error arms each load their own constant (`li v0,45; j L`) before one shared store and call, or a stack argument stored first in a block both arms jump into (`sw v0,16(sp)`) → write the whole tail in each arm (`setRGB0(...); SetSemiTrans(p, 0); Area_CellAddPrim(...);`, `D = 0x2D; SND_SEPlay(se);`), one call per arm with its own last argument; a shared label or message local merges them
- two equal arms (one `lbu`, `slt`, `j`) kept as two copies in retail → read the arm's operand through `FAKE_VOLATILE` in one arm only; a fence or bare block does not stop the merge
- a value set in both arms of an `if` takes a later register than a pointer loaded before the branch (`a0`/`a1` swapped), or an offset built per arm and added after the join lands in `a1` and pushes a `mfhi` to `a2` → one block-scope local per arm (`edge_x`/`edge_y`, `{ s32 offset = (RANDOM_MOD(6) << 16) + C; x = base + offset; }`): each stays in its block, so local allocation gives the first free register
- a row offset stepped after its first use (`addiu s0,s0,16` in a `jal` delay slot) while the block passes it as a constant (`li a1,44`), the draft folding it into `li s0,60` → draw in both arms, `if (n == 1) { Draw(y, Text(A)); } else { Draw(y, Text(B)); }`, then `y += 0x10;`; a `?:` argument folds it
- failure paths branching to one `move v0,zero` with a `return 1` jumping over it (`li v0,1; j epilogue`), the draft if-converting to `sltu v0,zero,v0` → an `if`/`else if` chain whose success arms `return 1` and failures fall out to one final `return 0`; `if ((u8)count != 0) return 1;` in the first arm keeps the branch
- an outer-counter value stepped in one saved register and copied to another before the inner loop (`move s4,s6` ... `addiu s6,s6,512`), or `move s6,s1` / `move s2,s1` copying a value two calls share (`i + 1`) into one more saved register and growing the frame → no local: write the expression at each use (`rsin(j * 0x200 - 0x100)`, `(i % 4) * 0x34`, `(u8)(i + 1)` for an `s32` parameter); cse shares one register
- a constant stored in a loop with a call (`li v0,1` before six `sb`) that the draft moves to one more saved register, the loop one instruction under the threshold (`102 real insns`, `17 * 6`) → a statement the body runs and nothing reads counts at the loop pass and flow deletes it later: `prim++` after the add of a primitive the next turn reloads adds one; `otz = RotTransPers4(...)` does not
- prologue stores step constants of three counters (`li 16`, `li 1`, `li 64`) after the hoisted addresses, the draft first, or two angles stepped by `0x100` in two saved registers with a register swap left after every declaration order → one counter and the values as expressions of it, `(ring + 1) * 16`, `(ring + 4) * 0x100`: induction values are set up after invariants.
- the entry test of a second loop skipped outright (`blez v0` past both loops), the count's address copied before the first loop (`move t1,v1`) → read the count as its record member at every use (`g_UIPanelTasks[n].unk_0A`), no pointer local: the two entry tests are one expression and the jump is threaded past the second
- a value set in both arms of an `if` and copied at the join (`move v1,v0`) before its test, the draft masking it (`andi v1,v0,0xff`) → an inline getter with a `return` in each arm and a narrow return type, tested directly: `static inline s8 Cell(s8 x, s8 y)`, `if (Cell(x, y) == 0xF)`. An `s32` set in the arms and copied to a `u8` local keeps the copy only while the local is read in a later block too
- a `bnez` whose delay slot holds the first instruction of its target (`li v0,3`) and branches one past it, the draft filling from the fall-through (`sll a1,s2,16`) → test the call result as an `s16` local, `height = f(); if (... height >= 0x41)`
- a pointer's address set between a call and the copy of its result (`jal`, `lui s0; addiu s0`, `move v1,v0`) in a saved register though it crosses no call → its own local assigned before that call (`panel = &g_UIPanelTasks[17];`)
- `vy`/`vz` of a scratchpad vector stored through their own symbols (`D_1F800016`) above the `vx` store through the base → write the three through one symbol, `setVector(&g_ScratchPadVectors[0], x, y, z);`. `lui at` stores for `vy`/`vz` of a vector copy where retail uses the base register (`sh v1,2(s2)`) → three member assignments, `v[0].vx = v[1].vx;`; `setVector(&v[0], ...)` makes only `vx` base-relative
- each stored vertex member reloaded right after its own store, the draft hoisting reloads (`y1 = y0 = y`) → each member singly in retail's order, copies read from the stored member: `y0 = y`, `y1 = y`, `x2 = x0 - 4`, `y2 = y0 + 8`, `y3 = y2`. One sum stored at two corners between other members (`sh v1,8(s1)`, `sh v1,24(s1)`), the draft chaining `q[3].vx = q[1].vx = x + w;` → each corner's members in order, the sum written again at each corner
- one value stored to two primitives (`sh v0,8(s0)`, `sh v0,8(s1)`), the second first in the draft → `shadow->x0 = quad->x0 = v;`. A rectangle's width and height stored from one register after reloads for earlier members → `move.h = move.w = d;` after `x` and `y`
- one value stored at several places from a saved register, retail keeping its product in the saved register below it → write the expression whole at each store, `tile->r0 = ((scale << 8) - scale) / 128;`, no local: cse folds repeats onto the first product, so it stays live across the calls and takes the lower register
- three colour channels lowered by 0x10 together (`addiu` on each before the first test), then clamped → subtract all three first, then clamp each as a ternary, `c = (c < 0) ? 0 : ((c < 0x100) ? c : 0xFF);`; `if`/`else if` branches the other way
- an absolute difference kept with `sll`/`sra` to `s16` so returns share one `sra` tail, `if (d < 0) d = -d` dropping the extension → the SDK `ABS(d)` macro
- `p + (r * 3 - 0x4000)` computed as `r * 3`, `addiu -0x4000`, `+ p`, the draft folding the constant into `p` → cast the inner term, `p + (s16)(r * 3 - 0x4000)`; swapping operands is not enough
- a sum with a parameter first (`addu a2,s4,a2`: `x + (r * 100 + 100)`), the parameter's register ranking below the call constants → narrow the inner sum, `x + (s16)(r * 100 + 100)`, and the adjusted parameter its own local, `panel_x = x - 1`
- a row offset `i + 4` formed first (`addiu v0,s1,4`) then added to the row (`addu a3,a1,v0`) in each of two loop nests, the draft adding the 4 to the row first → a local in each loop's own block, `s32 row = i + 4;`, write `y + row`: a function-scope local changes the whole tail's allocation
- an element address added index first, kept in the multiply's register (`addu a0,a0,s0`), where `&p[i]` gives `addu s0,s0,v0` → `&p[i]` and `p + i` expand pointer first; `i * sizeof(T) + (u32)p` puts the product first. A sum of two offsets follows its source order: `index * 8 + row * 0x30`
- a map-bundle cell read whose `addu` chain adds the `0x80104000` base last (`goff*4 + y*w*2`, `+ x*2`, `+ base`) → the grid through the constant pointer, one term per step: `AREA_MAP_GRID_ROW(y)[x]` for `y*w*2` before `x*2`, `*(AREA_MAP_GRID + x + y * width)` for `x*2` first; never `grid[y * w + x]`
- an effect slot's stride (`sll/subu/sll`) before the battler byte load, then the table base → compute the byte offset as `slot * sizeof(g_BattleEffects[0])`, read the battler index, add the offset to the table through a byte pointer; copy through the typed destination (`Battler*`) so the copy uses words
- a table byte read `lbu`, then `sll`/`sra` 24 around later loads, the draft folding load and cast into `lb` → cast the other multiply operand to its width, `(s16)task->screen_y * factor`
- `lbu` then `sll`/`sra` 24 on a byte term of a sum (`(s8)mod`), the draft using `lb` → the sum is 16 bits: an `s16` local or member takes it (`delta = delta + hp + (s8)mod;`, `t->m = (t->m + (s8)p[1]) << 8;`); an `s32` local or a product folds the cast into `lb`. The reverse (`lb` where the draft has `lbu` + `sll`/`sra` before a halfword store) → the sum goes through an `s32` local before the 16-bit store
- `lhu`, `sll 16`, `sra 24` on a halfword member added into another, the draft using `lb` → the member is `s16` and the source shifts it, `track->sample[0] += track->weight[0] >> 8;`; `(s8)(u16 >> 8)` reads only the high byte
- `lbu` and a later `sll`/`sra` 24 with a store or branch between load and signed use → read the byte into an 8-bit local before the store, use it signed after: combine cannot move a load past a store or into another block.
- a halfword sum built in a temporary and copied back (`addiu v1,s1,21`, `addiu v0,v0,-1`, `sll 3`, `addu v1,v1,v0`, `move s1,v1`), the draft updating `s1` in place or folding to `addiu v0,v0,13` → an `s16` local so each narrowing assignment makes a new value and a copy, the sum as two statements, `y = y + 0x15; y = y + (n - 1) * 8;`
- a `divu` of two masked values (`andi v1,s4,0xffff`, `andi a1,s1,0xffff`), its quotient copied (`move v1,a0`) while `mult` uses the quotient; the prologue copies `a0` first → an `s32` parameter masked at each use (`value & HALF_MASK`) where a `u16` one copies last; a `u16` digit from the masked quotient, and `value -= (value & HALF_MASK) / (scale & HALF_MASK) * scale`
- a table index loaded straight into the saved register that takes the product (`lbu s0,rate(at)`, `lb v0,table(s0)`, `mflo s0`) → one local for both, `value = rate; value = table[value] * scale;`
- a parameter copied to a caller-saved then a saved register just before the first call (`move v1,a2` ... `move s3,v1`) → the first call reads the parameter and later code a local copy (`top = y;` at the top, `(u16)(y + 3)` in the first call, `top` after); a table read through a pointer local set before that call is indexed directly (`D_801DB038[row]`)
- a parameter copied to a second saved register before a branch that still uses the parameter, the draft's branch using the copy → reuse the parameter for a later value (`y = (s16)(panel_y + 3);`) so it outlives the copy; an index used as `andi` at each use is a `u8` local
- the same pointer in different registers in two blocks (`a0` after the first allocation, `v0` in the loop), or `move a2,v0` before a record copy → declare the pointer inside each block that uses it: a function-level local is one register for all blocks, allocated after the block's own values
- a sum tested then copied to its variable in the branch delay slot (`addu v1,t0,v0`, `andi v0,v1,0xff`, `sltiu`, `beqz`, `move t0,v1`) → step inside the test, `if ((u8)(x += step[facing]) >= 7)`; `x += ...; if ((u8)x >= 7)` tests the copy
- a record base in a saved register across calls with one store at an offset (`sb v0,252(s1)`), rebuilt after a later call (`addiu v1,s1,252`, `addiu s1,v1,-252`) → a second pointer stepped from the base: `frame = panel + 7; frame->active = 1;` ... `panel = frame; panel -= 7;`
- a frame 8 bytes larger with no stack access: a table read `T[k * 6]` whose address register combine removes leaves `(insn N (use (reg:SI R)))` in the `c` dump, taking a slot → hold the index in its own local, `facing = k * 6; a = T[facing]; b = T[facing + 3];`. `for` loop-entry tests leave the same `use`; retail has those

A `do`-`while` with a counter and a `goto` are allowed where the bytes need them. `FAKE_REG` is
the last resort after these forms; a pin needs its `FAKE:` note and byte proof, and often goes with
its barrier.

## Forms that broke ties

Most used first; the symptom follows the colon.

- A value's own local, or one shared local split in two: two registers rotate, the loser has fewer uses (7).
- A cached local or alias deleted, the expression written in place: one extra `move`, or an address folded to `lui` where retail has `1(s0)` (6).
- `if`/`else` with each arm assigning, not a default then an override: a value in `v1` where retail reuses `v0` (4).
- A record reached through its real member, not a cast or alias pointer: `cse` merges stores retail keeps apart (4).
- `FAKE_BARRIER()`, last: same registers, one load or store early or late (3). It orders memory accesses only.
- A table lookup split into row byte offset, column, then row pointer: `sched1` loads the table base after both indices (`func_801DECDC`). Take the byte pointer from the whole table, not its first row.
- `lui t1; addiu t1,%lo(sym); addu a0,a1,t1` where the draft has the address in `a0`/`v0`: retail's symbol is a loop-hoisted pseudo that spilled and reload rematerialises. Index both arguments off one array (`&list[i]`, `&list[i - 1]`), not two aliases, so the loop pass sees two uses and hoists it (`Area_DrawGridActors`).
- A saved-register tie a plain pin cannot fix (a pinned set stays behind a call's argument moves): `FAKE_USE(x)` in the inner loop adds weighted uses and lifts x's priority (`Area_DrawGridActors`).
- A sound ID loaded before panel setup: a plain local still lets GCC sink the load; the `a0` argument pin and `FAKE_BARRIER()` keep its order relative to the panel number (`Menu_SkillInkChooseCommand`).
- A cached pad word with `FAKE_OPAQUE()` before masking keeps the mask in the call delay slot; hiding a pointer after loading it keeps the same base across a call (`Battle_ChooseAbility`).
- A pointer local per block, not one shared across the function: it lands in `a2` where retail has `v0`.
- `row = (entry = table.rows[index]);` with `entry` never read again: the extra pseudo moves the row base after the argument setup, a scheduling tie no statement order, fence, width or pin moved (`Menu_DrawButtonConfigRow`, found by the permuter).
- `dx = (dx < dy) ? dy : dx`, not `if (dx < dy) dx = dy`: the next `abs()` allocates differently.
- A flag computed through a local keeps `xori` where the inline ternary folds to `li`/`beq`.
- A `Coord` parameter by value, its half updated in place: the frame is 8-16 bytes over.
- A signed halfword copy of a byte loop counter used for message IDs keeps the retail frame; compute the shared baseline through a separate signed halfword offset to keep the operand order (`func_801D2304`).
- A bare `do { } while (0)` around a block: two block-local values swap `v0`/`v1` and no form of the block moves them; each loop level adds one to every reference's weight, which reorders local allocation's `floor_log2(refs) * refs / life` (`Game_LeaderSwitchPlaceMembers`).
- A statement moved ahead of a value's last use: a value takes the register of the value it is computed from where retail copies it out (`move t0,v1` before `abs`); a local born in that register while the value still lives drops the preference (`Game_LeaderSwitchPlaceMembers`).

## Compiler rules by pass

GCC 2.7.2 at `-O2`. A near miss (the same instructions, other registers or order) is a question
about one compiler pass: name the pass, then change what that pass reads; do not permute spellings.
Ask the compiler before guessing:

- Pass `-d<letters>` (`l` local, `g` global allocation, `L` loop, `S` schedule, `c` combine, `s`
  cse, `j` jump) to GCC 2.7.2 to inspect `.lreg` (each pseudo's uses and hard register), `.greg`
  (allocation order, conflicts and spills), and `.loop` (what the loop pass moved out and why).
- Choose one hypothesis and write its alternatives as complete bodies; measure each with
  `MATCH_SRC=variant.c tools/match.sh <target>@0x<ADDR>` (the first differing instruction decides).
  Keep a clean candidate first in input order. For an aid-dependent match,
  [test each aid independently](#replacing-a-pin-or-other-matching-aid) before promoting.
- A row count can rise when a body gets closer but shorter: compare the aligned (difflib) distance
  too. `__builtin_memcpy` is not 1997 source: write a constant copy into a local as
  `memcpy(dst, src, size)`. `FAKE_REG` is not source either: measure the plain, `register`, width,
  declaration-order and inlined forms before keeping one.

Which pass decides what:

- Which saved register a value gets: the allocator, by uses over live length. Count both for the
  two values that swap, then change one value's uses or life.
- Where an instruction sits in a block: the scheduler. An unfilled load-delay `nop` means
  something could not move: a scalar load (`LOW(member)`) stays behind a global store, a struct
  member load does not.
- A reload or reuse of a global pointer: reuse stops at a join. A `for` loop has one after it
  (its entry test) while GCC decides; a `do`-`while` has none.
- Two values derived from the loop counter are set up in reverse statement order; a value assigned
  on every path merges with `i++`, so assign them inside the `if`.
- A register reused as a constant in a compare: reuse does not cross widths; make the flag `u8`.
- One odd instruction after everything else matches: read what the form implies about the source
  (a raw `andi` beside an `andi 0xFF` copy is an `s32` parameter with a `u8` local).
- Frame bytes no local explains: look for a call that takes a fixed-point pair
  (`Area_HeightSample`, `Area_CellAddPrim`) before a `FAKE_STACK_PADS`; `Coord x = {value};` on a
  union held in a register leaves a `(clobber (reg x))` that no pass deletes, so reload gives the
  pseudo an 8-byte slot, 0x10 bytes per call. Pass `x.fixed`.

Each rule below: what the pass does, then the symptom it explains.

### expand and cse

- `TABLE[x * stride]` makes expand load the symbol into its own pseudo, which the loop pass can hoist into a saved register; `TABLE[offset]` with the product in an `s32` local is a legal `sym(reg)` address and leaves nothing to hoist: a table base in `s6` that retail rebuilds per pass (`Fishing_SpawnFish`).
- `cse` follows jumps and skips simple blocks, so a pointer set once to a constant address stays known across an `if`, a `switch`, a one-pass loop or an inline call: reads through it fold to absolute addresses in every such form (20 measured on `Shop_BuyChooseCount`). A join does not keep a base register; only a value `cse` cannot see as constant does.
- A value set before a `do`-`while` and again after the increment exists before the loop pass, so `cse2` reuses it: the base and offset setup swapped ahead of the loop.
- A store to a fixed struct member (`g_UIPanelTasks[9].mode`) may alias a read through a struct pointer and keeps its source place against it; a store to a scalar alias (`D_80148476`) does not and moves freely. Choose each store's spelling to pin it before or after such reads (`Shop_BuyChooseCount`).

### loop

- A loop built with a backward `goto` has no loop notes, so the loop pass leaves its byte offset as one register under `lui at; addu at,reg`, does not reduce it into address givs and drops the loop-depth weight on its references: the form a `FAKE_REG` on a loop offset stands in for.
- The loop pass emits what it moves in the order it scans, after any statement written before the loop. `part = 0; if (part < n) { copy = base; do { } while (++part < n); }` puts a written copy ahead of the hoisted ones: two preheader `move`s in the other order (`Area_DrawCellSpritePairs`). It sets up the values it reduces after the addresses it moves out; write grid loops by index, positions as `(s16)(col * 12 + 132)`.
- A movable moves when savings x threshold x lifetime >= the loop's insn count. The threshold is 1 + the non-fixed registers (doubled when the loop has no call); in a loop with a call it starts at 34 and drops 3 per moved value, and the count doubles for good each time a value already moved out of an inner loop is weighed. A row pointer local computed from `index * 12` lengthens the product's life past the bar, so the product leaves the part loop and spills while retail keeps it inside. Read the `-dL` lines (`savings`, `life`, `cond forces`, `moved to`) before another form (`Area_DrawCellSpritePairs`).
- A value that is the last use of a moved value's register moves for free, whatever its life; a dead store of that register after it (`j = base;` before `for (j = 0; ...)`) ends the chain: a product hoisted and spilled where retail keeps it in the loop (`Area_DrawCellSpritePairs`).
- A local set twice inside a loop is never a movable (the second set may be dead; flow deletes it after the loop pass), and a value set in an inner loop doubles the outer loop's bar when weighed again. Use both to keep a later address inside the loop (`Area_DrawCellSpritePairs`).
- A table base held in a local set once inside a loop and used a few statements later is moved out; with no saved register left it gets none, and reload rebuilds the address at each use in the first unused temporary: a `lui t2; addiu t2` where the plain form has `v0` (`Area_DrawCellSpritePairs`).
- loop.c combines equal once-set temporaries from separate arms into one movable (savings and lives add up), so a sum computed in each arm leaves the loop; one function-level local assigned in each arm is set more than once and stays: a frame 8 bytes over with a hoisted column sum (`func_801DF00C`, the label x).
- A value set once before a loop to a constant that gets no register is reloaded at each use (`move t1,zero` before `bnez t1`); reload reuses a register that holds the same constant earlier in the block (`find_equiv_reg`), and a `FAKE_OPAQUE` on that register stops it: a test on the wrong register (`func_801DF00C`).

### sched1

- `sched1` puts the instruction that sets a once-set value right before its first use and leaves a re-assigned one in place: an address or constant load that retail has late, or early (`record = &table[19] + i`). A once-set whole-word register gets the priority of the block end, so it sinks to the branch; a value set twice, a narrow value or a `FAKE_ORDER_FENCE()` after it keeps source order: an `addiu` in the entry branch delay slot where retail has the loop counter (`func_801DF00C`).
- It takes a ready load or store ahead of equal-priority moves only when the block holds more than one, and code that cross-jumping joins is scheduled per arm: a stacked argument stored before the register arguments means one call per arm.
- It never lifts a load over an earlier store to an address it cannot tell apart (a table indexed by a register), so write a load that retail has first before that store: a later scan's index and offset in the wrong registers (`Fairy_ProgressType5Rooms`, the update count before the room timer store).
- It ranks an instruction by 1 plus the loads in its dependency chain and breaks a tie by source order (the `S` dump's `priority =` lines). One local shared by two values makes the second load wait on the first value's last use, which adds a load to its chain; a register set twice also loses the launch boost, so pin the pair when the reads then swap: two adjacent stores in the wrong order (`Shop_BuyChooseCount`).
- A volatile `asm` (`FAKE_BARRIER`, `FAKE_USE`, `FAKE_CLOBBER`) depends on every earlier register set and use, so it fences register-only instructions too, without the loop notes of `FAKE_ORDER_FENCE`: address and offset setup in the wrong order with nothing in memory between them (`Area_DrawCellSpritePairs`).

### local and global allocation

- A value takes the register preference of the value it dies into unless the two conflict; one function-level local shared by both arms conflicts: a temporary takes the argument register and shifts a pointer by one.
- Local allocation takes only a value that dies once in its block. A byte local reused for several values goes to global allocation, after the block's single-life values took `v0`: two block values in swapped `v0`/`v1` (`Area_DrawCellSpritePairs`).
- A 32-bit local used again takes its saved register; a 16-bit view kept in its own 32-bit local keeps `andi 0xFFFF`: a value in `v1` where retail reuses `s0`, or a `move` where retail masks.
- Global allocation gives a pseudo with no preference the first free register in order (`v0`, `v1`, `a0`...), so a value allocated before the one whose register it should share takes `v1`. Read `.greg` (priority list, conflicts) before trying forms. On this compiler the tie did not move for a nested or chained assignment, a dead store, a duplicated expression, a typed-record read or a 25-minute permuter run (`Fairy_ProgressType5Rooms` divisor).

### jump, cross-jumping and reorg

- jump.c turns `if (c) v = a; else v = b;` into `v = b; if (c) v = a;` at the head of the block, so `v` lives longer, ranks below `b` and takes `b`'s register; with the arms swapped the moved copy is the other value: a clamp result that shares the roll's register where retail keeps both (`Fishing_SpawnFish`).
- A retry store whose value lands in the register of the store before the loop lets cross-jumping share the store, so the loop branches back to it with the subtract in its delay slot (`Fishing_SpawnFish`: a `next` local in `v0`).
- reorg fills a branch slot with the nearest earlier instruction that no instruction in between conflicts with, however far: a `li` from the top of the block in the slot where retail has a mask means the mask's register is reused in between (`UI_WindowDrawOutline`). An index local shared by both arms of an `if` holds its register across the branch; written in each arm, the two copies are block-local and reorg merges them into the slot.
- reorg fills a forward branch from its target first and stops at an asm statement; a `FAKE_BARRIER()` at the head of the arm keeps `li` out of the delay slot, and jump.c folds `x = 0; if (c) x = k;` into a set-on-compare through calls and jumps up to a label (`reg_set_last`): a `nop` slot or a branch retail keeps (`func_801DF00C`).

### Flags

A register tie in cc1's own `.s` (`-S` before maspsx) is allocation, not assembler expansion. A cc1 flag (`-fno-strength-reduce`, `-fno-expensive-optimizations`, `-fno-rerun-cse-after-loop`, `-fno-cse-follow-jumps`, `-fno-schedule-insns`) did not replace a loop-offset pin, and the build has one `-O2` for every unit (`Fairy_ProgressType5Rooms`).

## Known blockers

What already failed or helped; read the lever before a long try.

- the scheduler orders loads, stores or `volatile` `g_Self` accesses unlike retail → every statement order, a local sharing the load, the `volatile` cell macro, `FIELD`; `volatile` stores still let it hoist constant addresses above them
- a saved register goes to another value → the allocator keeps its ranking when uses times life already differ
- no usable draft → a draft from the assembly, structure first with `tools/match.sh --diff`; keep the closest
- frame 8 bytes off, same instructions → most stay "cause unknown"
- a flags read-modify-write that retail loads before the step store → read it into a local, store `bits & ~1` last
- retail `sll` of a sample result with no `sra` → `TO_COORD(Area_HeightSample(...))`
- a case whose last store runs into the next case with no `j` → drop that `break` (`/* fallthrough */`)
- `g_Game.flags` read-modify-write in an `addiu` base, retail `%lo` twice → the scalar alias `g_GameFlags`
- an index global reloaded after each byte store but shared by word stores → the run-ending byte member (`layer`) after the word members
- a table loop ending on `slt` against the table end → an `s32` index to a signed `#define` count; `ARRAY_COUNT` gives `sltu`
- a callee-saved `g_Self` pointer in another register where a shared macro names it → a fresh local per reload
- a byte code, then a computed byte, in separate registers → one `s32` local for both
- timer and offset update loaded timer first → the offset update first, then `if (--timer != 0)`
- a global byte `x++` whose load is hoisted over a nearby global read-modify-write → `x = x + 1`
- a pointer and a halfword counter swap registers → the counter's read-modify-write after the block's stores: `n = g_Counter + 1; g_Counter = n;`
- a `u8` local added to two sums, column second in both `addu` → cast at one use, `text_id += (s16)col`
- a sum made in an argument register and copied to the saved one → the variable is `s16`, the sum one `int` expression
- a masked parameter in `v1` across an `if` in a loop → a local set from the mask before each use, set twice
- an `s32` local from a table byte read only as a loop bound → retail's width (`u16 count`); retype one local at a time by script
- a counted tile loop hoists a scratchpad address retail rebuilds per tile → walk the tile pointer with a label and a signed end comparison
- a difference that looks like another GCC build, flag or ASPSX version → none: 25 GCC builds, 46 flags, 14 maspsx settings and 182 pairs brought no open draft within 3; a flag that frees one helper breaks its image ([chain](toolchain.md#compiler-chain-and-identity))
- fixed-point arguments shifted in place after moving to saved registers, no local coordinate slots → `Coord` by value, integer half updated in place; separate union locals reserve extra frame bytes
- a `volatile` sub-word load keeps the `andi 0xff` mask whatever the destination type, and a `volatile` pointer local is spilled: the frame grows 8 bytes
- two arms that share a tail in retail but differ in the draft → GCC's `jump2` shares only identical tails, so make the arm tails differ enough that it cannot merge them; it never cross-jumps into another case body
- a copy of a value the allocator folds into another (`type` into `facing`) → GCC copy-propagates, so keep the copy only through a use it cannot fold
- `-fno-strength-reduce` exists in this GCC and keeps indexed `(&D_x)[i]` accesses; `-fno-rerun-loop-opt` does not exist; the build has no per-unit flags, so a flag is a profile change, not a fix
- a register pin (`FAKE_REG`) on a value the allocator never ranks does nothing: GCC 2.7.2 ignores the constraint
