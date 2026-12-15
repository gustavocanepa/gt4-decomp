# ee-gcc 2.96 codegen map: residual pattern -> pass -> source lever

For drafts whose logic is right but whose registers or instruction order differ. Each entry names
the compiler pass that makes the decision (read in the gcc 2000-10-03 snapshot, ../gcc-20001003,
the era Sony's 2.96-ee-001003-1 derives from), what the decision is computed from, the C-level
levers, and the functions it was checked on with the instruments below. Rule of the Musashi
decompilation that holds here too: read the allocation ORDER before touching a register; most
register residuals went away once the source shape (which pseudos exist, their refs and lifetimes)
was right. Compiler-rule knowledge that predates this map is in knowledge/ee-gcc-2.96.md; this file
explains the mechanisms behind those rules and adds the instruments.

## Instruments

- `python tools/rtl_dumps.py ADDR|FILE [--as ADDR] [--ls]` compiles with the source's compiler
  profile plus `-da -S` (the compiler accepts every gcc 2.9x `-d` letter) and keeps one dump per
  pass in build/rtl/ADDR/: `SRC.00.rtl .01.sibling .02.jump .03.cse .04.addressof .08.gcse .09.loop
  .10.cse2 .11.cfg .13.life .14.combine .15.ce .16.regmove .17.sched .19.lreg .20.greg .21.flow2
  .22.ce2 .25.sched2 .27.jump2 .28.mach .29.dbr`, plus out.s and out.o. (Sony's build numbers the
  passes differently from the snapshot: no ssa/dce dumps, an unnamed index 18 before lreg, so
  address passes by name, not number.) The formats are the snapshot's: the greg dump prints the
  global allocator's order and dispositions, lreg the per-pseudo statistics global.c reads, sched
  and sched2 the ready lists and a clock table per block, dbr reorg's counts, life the loop tree.
- `python tools/alloc_table.py ADDR [FILE] [--insns] [--diff] [--sched1] [--sched] [--dbr]`
  prints the allocator's view: one row per pseudo in allocation order (global first, in global.c's
  order; then local-alloc's), with its role (compact RTL of its first definition), refs, live
  length, sets, calls crossed, the priority global.c computes, the hard register it got, and what
  the original holds in that register where the judge's listing differs (`$s1x5` in the `orig`
  column of the row that got `$s0`: five differing instructions have `$s1` where mine has `$s0`).
  `--insns` lists the pre-allocation insns with their REG_DEAD notes (the sched dump), `--diff`
  the judge's side-by-side listing, `--sched1/--sched` the clock tables, `--dbr` reorg's summary.
  Dumps are cached per (address, source path, mtime).

## The allocators, from the source

Order of passes that matter here: cse -> gcse (constant/copy propagation) -> loop (invariant
motion, strength reduction) -> cse2 -> flow (life analysis: REG_N_REFS, REG_LIVE_LENGTH,
REG_N_CALLS_CROSSED, REG_DEAD notes) -> combine -> regmove -> sched1 (haifa, on pseudos, with
interblock motion) -> local-alloc -> global -> reload -> flow2 -> sched2 (hard registers) ->
jump2 -> reorg (delay slots) -> final.

- **Pseudos.** Every user variable and every temporary that lives in a register is a pseudo.
  Parameters are pseudos copied from `$a0..` in the prologue. The function's return value is NOT a
  pseudo: DECL_RESULT is the hard register `$v0` itself (`(set (reg 2) ...)` at every `return`),
  which is why return-value residuals behave differently from variable residuals.
- **local-alloc.c** runs first, one basic block at a time, on pseudos that live inside one block.
  It numbers the quantities in the order they are first set while scanning the block forwards,
  sorts them by `floor(log2(refs)) * refs * size / (death - birth)` (ties: lower quantity number
  first), and gives each the first free hard register in numeric order (`$v0, $v1, $a0...`, then
  `$t`, then `$s0..` only for quantities crossing a call), skipping registers live over its range;
  quantities with a copy-suggested register (the pseudo is copied from or to a hard register, e.g.
  an argument or `$v0`) are placed first and get that register if it is free.
  Two details that decide most local residuals (local-alloc.c `block_alloc`, `combine_regs`,
  `QTY_CMP_PRI`): (a) the length in the priority is the quantity's span in half-insn units of the
  scheduled block (birth 2*i of the setting insn, death 2*i of the last use), NOT lreg's
  "across N insns" (REG_LIVE_LENGTH, which update_equiv_regs even doubles for REG_EQUIV pseudos
  such as a constant base); alloc_table.py's `pri` column now uses the span for local rows.
  (b) an insn whose output is a pseudo and one of whose register operands dies in it ties the two
  into one quantity (operand 1 first, then any other operand; arithmetic too, not only copies):
  the tied quantity sums both pseudos' refs and spans both lives, so a quotient tied to its
  dividend can out-rank everything (func_003DDEC8: end + end/step = 4 refs over 8 = 10000).
  Calls do not end a block here (-fno-exceptions): a value live across a call in straight-line
  code is still local-alloc's, taking `$s0..` in local priority order (func_004A4050).
- **global.c** then takes the pseudos that span blocks: priority `floor(log2(refs)) * refs /
  live_length * 10000 * size` (lreg's "used N times across M insns"), ties by pseudo number, printed
  as `;; N regs to allocate: ...` in the greg dump. `find_reg` tries hard registers in numeric
  order; pass 0 only among registers already in use (all call-clobbered ones count as "in use",
  plus whatever local-alloc took), never one another pseudo prefers; a pseudo crossing a call
  excludes the call-clobbered set, so the first such pseudo takes `$s0`, the next `$s1`... A hard
  register set while the pseudo is live (a call's `$v0` result, a return value, an argument
  register) is a conflict and is skipped. Copy preferences (`pref $a0`) only redirect among
  registers of the same class after a free one was found.
- **reload** gives the rest stack slots and rematerialises constants (`reg_equiv_constant`).

So two s-registers swapped = the two pseudos' priority order swapped; a value in `$v1` where the
original has `$v0` = `$v0` was in use or conflicting at that point; `$a2` for a temporary = the
`$v`/`$a0`/`$a1` registers were busy over its range.

## Residual classes

### 1. `$v0`/`$v1` swapped on a returned value or a temporary after a call
- Pass: local-alloc (same block) or global (conflicts with hard register 2).
- Mechanism: `$v0` is the first register in allocation order, so the first temporary takes it
  unless `$v0` is live there: a call that returns a value sets `(reg 2)` (a callee declared
  `void` does not), a `return v;` that was expanded as `(set (reg 2) ...)` keeps `$v0` live from
  there to the end, and a global pseudo whose copy to `$v0` is its last use prefers `$v0` but only
  gets it if no local quantity took it first.
- Levers: the callee's real return type (`void` vs `int`: knowledge/ee-gcc-2.96.md `void_returns`);
  where the result is set: `return 0;` at a site puts `(reg 2) = 0` in that block, a `result = 0;`
  variable at the top makes a pseudo that is copied at the end (extra `move`); a block-local
  compare or index temporary gets `$v0` before any global pseudo can.
- Evidence: func_00447828 (switch returning byte fields): the draft `u8 v = 0; switch {...; case 5:
  v = r->v90; break;} return v;` made `v` a global pseudo (3 refs/8, pri 3750) allocated after the
  local `sltiu` temporary, so `v` got `$v1` plus a final `move`; the form `if (index >= 6) return
  0; switch (index) { case k: return field; }` sets `$v0 = 0` in its own block right after the
  compare, the switch's duplicate range check is threaded away, reorg moves the zero into the
  `beqz` slot and the compare lands in `$v1`: MATCH (src/func_00447828.cpp). The same guard +
  `switch` of direct returns matched its siblings func_00447778 and func_004477D0 (1-based
  index: `if (index < 1 || index > 5) return 0;`), which had 12 and 1 failed diary entries.
- ee-gcc 2.9-991111 (`/* compiler: ee-gcc2.9-991111 */`) local-alloc differs: a pseudo that dies
  inside the MEM address of an insn conflicts with that insn's output (`lui $v1; lw $v0,
  lo($v1)` instead of `lui $v0; lw $v0`), so `return D_x;` straight into `$v0` puts the `%hi` in
  `$v1`, while the same load into a result pseudo (copied to `$v0` at the end) keeps `$v0`; a
  directly used operand that dies (`srl $v0, $tmp, 6`) is instead tied to the hard `$v0` by
  suggestion. Open family (0058CF88, 0058CFD8, 0058D0A8, 00585928): retail mixes both behaviours
  in one function; no C shape found yet.

### 2. s-register role swaps (callee-saved homes exchanged)
- Pass: global.c `allocno_compare`, then `find_reg` in numeric order.
- Mechanism: the pseudo with the highest `floor(log2(refs))*refs/live_length` that crosses a
  call takes `$s0`. Refs count every appearance (sets and uses), live_length the insns the value is
  live in (after sched1 reordered them). `log2` is floored: 2-3 refs weigh 1, 4-7 weigh 2, 8-15
  weigh 3, so one extra use can double a pseudo's priority exactly at 4 or 8 refs.
- Levers: give the pseudo that should be lower more uses or a shorter life (assign it later, use
  it twice), the other one fewer uses or a longer life (keep it to the end: return it, use it after
  the last call); split a variable into two pseudos (a parameter tested and then replaced becomes
  short-lived parameter + result pseudo with a ternary or a mem-initializer); merge two into one.
- Evidence: func_004B0960 (constructor with a default-name parameter): `if (n == 0) n = D_x;`
  kept `n` as one pseudo (4 refs/14 insns, pri 5714) below `this` (5/11, 9090) -> `this` in `$s0`;
  the original has name `$s0`, this `$s1`, c `$s2`, b `$s3`. `: name(n ? n : D_x), mAC(b) { mC =
  c; }` makes the parameter short-lived and a result pseudo that out-ranks `this`: MATCH
  (src/func_004B0960.cpp). The probe build/rtl/probe0.cpp shows the order directly: greg prints
  `5 regs to allocate: 86 97 85 84 87` = refs/length 7/8, 7/9, 4/13, 2/4, 6/24 (84 and 87 tie at
  5000 and sort by number).

### 3. Float register order (`$f1`/`$f2` swapped, `$f0`/`$f3` swapped)
- Pass: local-alloc (FP temporaries rarely cross blocks), with sched1 deciding births and deaths.
- Mechanism: same priority, ties by first-set order in the scheduled block; the first free FP
  register in numeric order over the quantity's range. sched1's order of the loads is set by the
  critical path (a value feeding two operations ranks above one feeding one), register weight,
  dependents, then source order (`rank_for_schedule`), so the births are not simply source order.
- Levers: change which value has the longer path or more consumers (reassociate, compute a
  product into a named local first, read a field into a local before the expression); change a
  value's life (a load used sooner); split or merge pseudos (two reads of a field instead of one
  CSE'd pseudo need something between them that CSE cannot see through).
- Lever that worked (twice): the pre-scheduling REG_DEAD position. sched1's tie-break after the
  critical path is INSN_REG_WEIGHT, computed from the notes of the source-order insns: the load
  that is the last use of a pointer (`a`'s REG_DEAD) weighs 0 and is issued first, so the field
  read LAST in source order is loaded FIRST and lives longest. func_00423EE0: `a.x*b.x + b.y*a.y`
  loads a.y first (a.y 2/8 -> f3); `f32 ay = a->f.y;` before `d = a->f.x*b->f.x + ay*b->f.y`
  moves a's death to the a.x load, a.y is loaded late and its tied quantity takes f0: MATCH (6
  diary entries of operand orders had failed). func_0048D000: a generated sweep of local
  declarations (`vx`, `vy`, `p1 = m0*vx`, `m6`; 119 shapes judged with `match.py check-many`)
  found `f32 vx = v->x(); f32 p1 = m->m[0]*vx; f32 vy = v->y(); f32 p2 = m->m[3]*vy;`: MATCH.
  When operand orders are exhausted, sweep statement/local shapes mechanically.
- Evidence (explained, not matched): func_003DDEC8 `end` (2 refs/3, 6666) is allocated before
  `step` (3/5, 6000) because `step` feeds both `div.s` and therefore is always loaded first by
  sched1 (depend-count tie-break): a single `step` pseudo cannot come first; five rewrites of the
  arithmetic stay at 7 differ. func_0048D000: `v.y` and `m[6]` tie at 2500, `v.y` is set first and
  takes `$f2`; the original has `m[6]` first. func_00423EE0: `b.y` (2/4) before `a.y` (2/8); the
  original has `a.y` in `$f0`. Each needs a shape that changes the lengths, not the operand order
  (the diaries say every operand order was tried).

### 4. One pseudo where the original had two (or the reverse): an extra or missing `move`
- Pass: cse (merges equal loads into one pseudo), loop (hoists an invariant load into a NEW
  pseudo, leaving the guard test on the first load), regmove, combine.
- Mechanism: `for (i = 0; i < t->count; i++)` with no store in the loop: the exit-test copy at the
  top uses the first `lhu`; loop.c moves the loop's own load out and gives it a fresh pseudo, which
  is the `daddu $a2, $v0` the original shows. A `count = t->count` local is one pseudo for both.
- Levers: write the bound inline vs as a local; read a field again after a call instead of
  caching; a second user variable (`next = n->next; n = next`) is a second pseudo.
- Evidence: func_004298E0, 4 differ -> MATCH (src/func_004298E0.cpp).
- CSE jump equivalences pick the substitute register: after `if (x != K) return;` cse records
  x == K on the fall-through, and later uses of K (or x) become the class's canonical register,
  which cse.c `make_regs_eqv` makes the one living longest beyond the current block.
  func_00612C70: `tag0 != -1` then `tag1 == -1` used tag0's register in the final xor (ours) where
  retail uses the -1 register; `int none = -1;` set one basic block EARLIER (before the previous
  range test) keeps `none` a pseudo across blocks, it becomes canonical and tag0 stays
  block-local: MATCH. (The same set in the compare's own block is folded back to the constant.)
- Refs from a "useless" statement: func_00579438 (Mersenne Twister init_genrand, 5 differ, v0/v1
  swapped in the loop tail) matched once the reference source's no-op `mt[mti] &= 0xffffffffUL;`
  was restored: the extra reload and store change the loop block's quantities. Library code:
  write it as the reference source does, no-ops included.

### 5. A load stuck below a store (or hoisted above one)
- Pass: sched1/sched2 dependence analysis (`sched_analyze_2` -> `true_dependence` ->
  alias.c `alias_sets_conflict_p`), with -fstrict-aliasing on (the game's flags).
- Mechanism: a load may move above a store only when their alias sets cannot conflict: `int`
  versus `float` versus distinct struct types, `const` data; a `char *`/`void *` access or an
  `M2C_FIELD` byte-arithmetic access aliases everything. The expat library was built with
  -fno-strict-aliasing, where nothing moves.
- Levers: declare the real types of the fields and pointers; `const` tables; the
  `ee-gcc2.96-no-strict-aliasing` profile for library code (knowledge/ee-gcc-2.96.md, Statement
  order section, validated by many matches).
- A register residual can be this class: func_0055B478 had `&self->s` in `$t1` instead of `$a1`
  because sched1 hoisted the argument load `$a1 = self->m28` above the stream store (`*s->p++`),
  keeping `$a1` busy. Under no-strict-aliasing nothing crosses the store, so the source order
  must give retail's order: call arguments are expanded right to left (the `*p++` argument
  before `self->m28`), and `s32 mode = self->m34 & 0xF;` before the call puts that load above
  the store: MATCH with the nsa profile.

### 6. Store order runs and other equal-priority reorderings
- Pass: sched1 `rank_for_schedule`: priority (critical path), then INSN_REG_WEIGHT before reload
  (registers born minus registers dying in the insn: a store where its value register dies weighs
  -1 and goes first), then relation to the last scheduled insn (independent insns first, then
  anti-dependent, then data-dependent), then the number of dependents, then LUID (source order).
  sched2 uses the same without the weight.
- Levers: which store is the last use of its register (move that statement), hoisted constants
  (`lui/ori` values are ready first), a temporary that makes a value die earlier. The rotated
  zero-store runs, "last use goes first", and the division-order rules in knowledge/ee-gcc-2.96.md
  are instances.
- Evidence: func_0032B798's two argument moves before a `jal` are equal in every criterion down
  to LUID: the original emitted `a2 = value` before `a1 = fmt`; no statement reordering changes
  emission order inside one call, so the residual is in how the value reached its register
  (open).

### 7. Delay-slot filler choices and branch-likely
- Pass: reorg.c. `fill_simple_delay_slots` first (an insn from before the branch, or after it for
  non-jumps), then `fill_eager_delay_slots` for conditional jumps: it takes from the target thread
  when `mostly_true_jump` says taken (REG_BR_PROB >= 90% "very likely", >= 50% likely, loop
  back-edges and tests of loops very likely, a branch out of a loop unlikely), else from the
  fall-through; an insn taken from one thread that is not safe on the other is annulled = the
  `...l` branch-likely forms. The liveness scan (resource.c) stops at calls without a nothrow mark.
- Levers: `__builtin_expect` on the tested value (knowledge/ee-gcc-2.96.md, mSceneViewFace), the
  polarity of the test (which arm is the fall-through), `throw()`/earlier definition of callees,
  a return-value set in its own block (class 1) that reorg can move into a slot.
- Evidence: func_00447828 (the `$v0 = 0` of the guard's return block in the `beqz` slot).

### 8. Interblock (speculative) motion: argument moves hoisted above a conditional branch
- Pass: sched1 with interblock scheduling (`-fsched-interblock`, default): cheap safe insns of a
  likely successor block move up into the branch block ("Procedure interblock/speculative motions"
  in the sched dump).
- Evidence (open): func_002D0AD8's `daddu $a0, $s0` sits above the `bne` and `a1 = 0` in its slot
  in the original, with the loaded field in `$a2`; `__builtin_expect` on either polarity, a third
  argument, and a local for the field do not reproduce it (5-16 differ). The branch probabilities
  come from the `bp` pass (predict.c) and the dump `.12.bp` is the place to compare.
- When the original did NOT hoist (args set after the branch, the tested field in a low register):
  haifa-sched.c only schedules a loop-free function as one interblock region while it has at most
  `MAX_RGN_BLOCKS` = 10 basic blocks (and 100 insn luids); above that every block is its own
  region and no motion happens. So the source had one block more: count `Start of basic block` in
  the `.16.regmove` dump (10 = hoists, 11 = does not). func_002D09D8 (mScrollArrow::onButtonPress):
  `if (window) { if/else of four tail calls } return 0;` matches, `if (!window) return 0;` first has
  10 blocks and hoists. A function that falls off the end gets an extra block too (`clobber v0`).
  Other ways out: `is_cfg_nonregular` (a non-jump insn with a REG_LABEL note, computed gotos, EH).

### 8c. `beql`/`bnel` (annulled) where the original has a plain branch, or the reverse
- Pass: dbr (reorg.c `fill_slots_from_thread`), with liveness from resource.c
  `mark_target_live_regs`. An insn taken from the branch target goes in without annulling only
  when it sets nothing live on the fallthrough path. That liveness is approximate: it starts at the
  basic block that `find_basic_block` finds by scanning back to the previous BARRIER (none: the
  function start, block 0) and walks forward to the fallthrough insn, and a REG_DEAD note only
  takes effect at the next CODE_LABEL. So a register that died in the branch (`$v0` compared and
  dead) still counts as live when no label or barrier lies between, and the slot is annulled.
- Lever: the layout before the fallthrough. Separate statements with their own early return
  (`if (a) return 0; if (f()) return 0;`) put a jump + BARRIER before the next test and give plain
  branches; one `a || f()` condition gives the annulled form (func_00564990: both forms seen, the
  registers of the separate form still differ there).

### 8b. Functions that behave as if sched1 never ran (experimental profile ee-gcc2.96-nosched1)
- Symptom: alloc_table shows a pseudo losing its suggested argument register because sched1
  hoisted the argument copy (`$a2 = r95`) above the pseudo's other uses, or loads/param copies in an
  order no source shape reproduces under the default flags. With `-fno-schedule-insns` the copy
  stays at the call, becomes the pseudo's last use, and the pseudo takes the argument register.
- Evidence: func_00484A90 (constructor passing `&l80`, 13 differ after a permutation search)
  matched with `ee-gcc2.96-nsa-nosched1` plus the list-init store order prev, count, next (source
  order is output order without sched1). func_004A2930 (22 -> 0) with `ee-gcc2.96-nosched1`. A
  sweep of every unmatched cpu_solve draft with <= 14 differ under nosched1 matched 12 raw m2c
  drafts (their statement order is retail's instruction order); those may be a store-order
  shortcut rather than the real flags. Improved but open: 004796B8 (19 -> 2), 003EC2B8 (7 -> 4,
  fixes the s0/s1 swap), 00447DD0 (5 -> 3), 004A2C58 (17 -> 4).
- How to use: after the default profile plateaus on scheduling/allocation order, judge the draft
  under both nosched1 profiles (`match.py check-many`); without sched1, write statements in the
  original's instruction order.

### 9. Spill and frame slot order
- Pass: reload1.c `alter_reg` assigns stack slots to spilled pseudos in increasing pseudo number
  (creation order); addressable locals get their slots at expansion (declaration order); the MIPS
  frame puts locals below the register saves (`$s0` lowest, `$ra` highest). Read from the source,
  no reproducer run yet: when a frame residual appears, dump the greg pass (reload's
  `Spilling for insn` lines) and compare slot numbers with pseudo numbers before trusting this.

### 10. Constant rematerialised per use vs held in a callee-saved register
- Pass: gcse constant propagation (`cprop_insn`) folds a pseudo set once from a constant into the
  memory operands that stay valid (MIPS accepts constant addresses: the assembler expands them to
  `lui $at; sw lo($at)`), so the register disappears and each use gets its own `lui`; what cprop
  cannot fold stays a pseudo, and if that pseudo crosses a call it is kept in an s-register;
  local-alloc.c `update_equiv_regs` lowers the priority of once-set constant pseudos and reload
  rematerialises those that got no register.
- Levers: the diary shows `-fno-gcse` keeps the scratchpad base (0x70002000) in an s-register
  (func_004A4050), so the original's base was something cprop could not substitute: an address
  that is not a literal to the compiler (loaded from a global, a parameter, computed), or uses
  cprop cannot rewrite into a valid insn (a `sq`/`lq`, a 64-bit `sd` with an out-of-range sum).
  Open family (0x4A0000 scratchpad functions): compare the `.08.gcse` dump of the draft, which
  prints each constant propagation, against the retail register use.
- Checked on func_004A2D20 (base passed to two calls): it is CSE pass 1 (`.03.cse`), not gcse,
  that turns `$a0 = base` into `$a0 = 0x70002000`: mips.h CONST_COSTS returns 0 for every
  CONST_INT (non-MIPS16), a REG costs 0 too, and cse takes the constant on a tie. So `-fno-gcse`
  keeps the base only where it sits in MEM addresses (func_004A4050, whose remaining residual is
  the class-2 order of base vs. the parameter in local-alloc: the parameter needs >= 8 refs to
  out-rank the 8-ref base over the same span); a base passed as an argument must have been
  opaque to cse in retail (another extended basic block with -fno-gcse, or not a literal).

## Worked examples (attempts diary "only the register choice differs")

| function | class | table said | lever | result |
|---|---|---|---|---|
| func_004298E0 | 4 | `count` one pseudo (`zext lhu`, 4 refs) in `$a2` where the original tests `$v0` then copies to `$a2` | `i < t->count` inline, no local | MATCH |
| func_00447828 | 1, 7 | global `v` (pri 3750) after local `sltiu` temp -> `$v1` + move | guard `if (index >= 6) return 0;` + `return field` cases | MATCH |
| func_004B0960 | 2 | `n` 5714 < `this` 9090 -> this in `$s0` | ternary in the mem-initializer list | MATCH |
| func_003DDEC8 | 3 | `end` 6666 before `step` 6000 (sched1 loads step first: two consumers) | 5 arithmetic shapes | 7 differ, open |
| func_0048D000 | 3 | `v.y`/`m[6]` tie at 2500, first-set order | (all operand orders already tried) | 4 differ, open |
| func_00423EE0 | 3 | `b.y` 5000 before `a.y` 2500 | needs a.y later / b.y earlier | 2 differ, open |
| func_0032B798 | 6 | two arg moves equal down to LUID | none by statement order | 2 differ, open |
| func_002D0AD8 | 8 | original hoists `a0 = self` above the `bne`, field in `$a2` | `__builtin_expect`, 3rd arg, local | 5-16 differ, open |
| func_002D09D8 | 8 | mine hoists `a0`/`a1` above the `bne`, original does not | 11 basic blocks (`if (w) {...} return 0;`) | MATCH |
| func_00359A38 | - | the recorded draft is a different function (32/32 differ): no register problem to read | | skip |
| build/rtl/probe0.cpp | 2 | demo: greg order 86 97 85 84 87 = `$s0..$s3` + `$a0` | | - |
| func_00423EE0 | 3/6 | a.y loaded first (pointer a dies there), 2500 vs 5000 | `f32 ay = a->f.y;` first | MATCH |
| func_0048D000 | 3 | v.y / m[6] tie, v.y set first | local-declaration sweep (check-many) | MATCH |
| func_00612C70 | 4 | final xor uses tag0's register (cse canonical) | `int none = -1;` one block earlier | MATCH |
| func_00447778, func_004477D0 | 1/7 | result pseudo loses `$v0` to the `sltiu` temp | 00447828's guard + `switch` returns | MATCH |
| func_0055B478 | 5 | `$a1` busy: m28 load hoisted above the `*p++` store | nsa + `mode` local before the call | MATCH |
| func_00579438 | 4 | loop-tail v0/v1 | reference MT19937 source incl. its no-op `&=` | MATCH |
| func_004A4050 | 2 (local) | base 8 refs vs parameter 6 refs over one span | 8-ref parameter fixes the s-regs, not the shape | 10 differ, open |
| func_003DDEC8 | 3 (local) | end tied with its quotient (10000) > step (3750) | step needs a 4th ref | 7 differ, open |
| func_004A2D20 | 10 | cse folds the argument copy to the constant | (opaque base unknown) | open |
| func_00484A90 | 8b | sched1 hoists the `$a2 = &l80` copy, &l80 loses `$a2` | ee-gcc2.96-nsa-nosched1 + store order | MATCH |
| func_004A2930 | 8b | constant 0xFF loses `$v0` | ee-gcc2.96-nosched1 + `mask = 0; if (r) mask = 0xFF;` | MATCH |
| func_005528A8 | 1 | result variable must be its own pseudo (a0), not the call result | `if (e != 0) ret = e; else { ret = 0; ... }` | MATCH |

## What a cheaper agent should do with this

1. For a near miss whose diff is registers only: `python tools/alloc_table.py ADDR DRAFT --diff`.
   Read the `orig` column: it names the pseudo whose register the original has elsewhere.
2. If that pseudo is `global#k` and the swap is between s-registers: compare its `pri` with the
   pseudo that holds the original's register; change refs or live length of one of them in the
   source (class 2 levers) until the order flips; re-run the table, then the judge.
3. If it is `local` and the swap is `$v0`/`$v1`/`$a*`: look for the hard register that was busy
   (`--insns`: a `$v0 = ...` set, a call result, an argument copy with `sugg`) and move the
   statement that sets it (class 1), or make the temporary block-local / global as the original.
4. If it is FP (`$f*`): print `--sched1`, read the order of the loads in the clock table, and
   change which value has more consumers or a shorter life (class 3); operand-order permutations
   alone do not change priorities.
5. If no register differs but instructions are reordered: `--sched` shows the ready lists; equal
   priorities fall to register weight (last use first) and source order (class 6); loads below
   stores are alias sets (class 5); slot contents are reorg (class 7).
6. Log the table's reading in the diary (`attempts.py log ... --hypothesis "alloc_table: ..."`)
   even when the function stays open, so the next agent starts from the mechanism.
7. When the mechanism says "this value must be loaded later / live shorter" but no single edit
   does it, generate the shapes (local declarations, statement orders, operand orders, inline
   helpers) with a small script into one directory and judge them in one call:
   `python tools/match.py check-many LIST --jobs 2` (LIST = lines `ADDR FILE`), 100+ shapes a
   minute. func_0048D000 matched this way; the sweeps for 00425770, 00397FF8, 00415608 and
   004A4050 are recorded in their diaries.
8. ee-gcc 2.9-991111 sources: rtl_dumps.py/alloc_table.py read its unnumbered dumps too
   (SRC.lreg, SRC.greg ...); when several drafts share build/rtl/ADDR/, the newest source's dumps
   are used.

## Type-shape residuals: what the "same length, 1-6 instructions off" pool really is (2026-10-11)

The whole pool of cpu_solve near misses recorded as `same_length` with 1-6 differing instructions
was judged again (tools/nearfix_types.py, 3 jobs) and every genuine diff read. Three findings.

**1. Most of the pool is not a near miss.** Of the 1,162 records at 1-3 off, 1,100 belong to
functions already matched; of the 181 unmatched drafts at 1-6 off, 108 (60%) are *truncated*:
m2c lost part of the body (an `if (...) {}` with nothing inside, a stub) and the draft returns
early, so the judge trims the original to the draft's length and prints `(original N, mine N)`
with N the trimmed length. `same_length` in results.jsonl is therefore only meaningful when N is
the inventory's span (`match.function_span(addr) // 4`, padding aside); the tool skips those
drafts. At <= 12 off the same holds (436 of 966 unmatched drafts). The other previous robots'
low yield (regsearch: 2 of 1,162) was mostly this: there was nothing to permute.

**2. The genuine residuals fall into type-level classes, not register recipes.** The 82 genuine
drafts at <= 6 off (a draft can be in several classes):

| class | drafts | what the diff shows | lever |
|---|---|---|---|
| same instructions, other order (stores, a store vs the epilogue loads or an argument copy) | 17 | class 5/6 above | store statement order, `nsa` profile, open |
| `$v0`/`$v1` choice on a block-local temporary | 16 | class 1 above | `void` callee when the result is dropped (near_fix.void_returns); the rest open |
| literal that is a global's address (`lui/ori` vs `lui/addiu`, a store through `lui $at`) | 12 | %lo relocation on one side only | near_fix.addresses / derefs re-applied (the drafts were remade after near_fix ran) |
| other register choice | 11 | operand order, tied quantities | regsearch recipes, open |
| access width (`sw` where the draft has `sb`, `lw` vs `lhu`, `ld` vs `lwu`) | 10 | same offset and base, other opcode | width + alias set 0, below |
| float (constant place, `$f` order, `cvt.w.s` where the original reads an int) | 8 | class 3 above, or a field typed f32 by another function | open |
| branch kind (`beqz` vs `beql`, `bnel` target, a return value set in a block) | 7 | class 7 above | open |
| virtual call through the old-ABI vtable entry | 6 (+3 with the delta typed s32) | `addiu $v1, $v1, 0x68; lh 0($v1); lw 4($v1)` vs `lh 0x68($v1); lw 0x6C($v1)` | `VEntry *e_` statement expression, below |
| parameter declared narrower than the original's | 1 | `andi $s3, $a1, 0xFFFF` where the original copies `$a1` | the parameter as s32 |

**3. The two new mechanisms, proven with the judge.**

- *Access width and alias set 0.* m2c types a `sw` of 0 as `s8` (func_00391930, 0033CE70,
  003E09A8, 003BFA28...). Widening the type to `s32` makes the diff worse (1 -> 4-9): the
  following loads (`lw $a0, 0x20($a1)`, pointers and ints alike) move above the store, and cse
  stops reloading the pointer after it, while the original keeps them below. Only an access of
  alias set 0 keeps every load below the store, and in the game's C++ that is what a member of
  class type gets: gcc 2.96 c-common.c `lang_get_alias_set` returns 0 for every AGGREGATE_TYPE
  under `clk_cplusplus` ("It's not yet safe to use alias sets for classes in C++ because the
  TYPE_FIELDs list for a class doesn't mention base classes"), while an int or pointer member
  gets its own set. So a 4-byte handle/wrapper member stored by value is a word access that
  aliases everything. In a C source the same thing is an access through a union member (the
  `UNION_TYPE` rule of the same function): `M2C_FIELD(p, union AliasAny *, 0x10).w = v` with
  `union AliasAny { s8 b; u8 ub; s16 h; u16 uh; s32 w; u32 uw; s64 d; f32 f; }`. MATCH on
  func_00391930, 0033CE70, 003E09A8, 00336338, 0044E3B0 (two fields); the nsa profile matched
  only 2 of the first 3, so the union is the mechanism, not a flag. Lesson for drafts: when the
  judge shows a wider store at the right offset and the loads after it stay put in the original,
  it is a class-typed member, not a char.
- *Virtual call entries.* m2c writes `M2C_FIELD((vptr + OFF), T (**)(...), 4)(obj +
  M2C_FIELD(vptr, s16 *, OFF), args)`: the entry address is folded into two offsets, the original
  computes it (`addiu`) and loads `delta` and `fn` from it, as the matched sources' `VEntry *e_ =
  (VEntry *)((char *)vptr + OFF); ((T (*)(...))e_->fn)((char *)obj + e_->delta, args)` does
  (tools/dtors.py, src/ VCALL macro). MATCH on func_00343270, 003DDA58, 001BF058 (with the
  dropped result's type `void`, which frees `$v0` for the entry: `jalr $v1` with the vptr in
  `$v0`, the reverse when the result is used), 002797F8, 00336D90 (with `nosib`). Open residual
  of the same shape (func_002F1098, 00195270, alloc_table): the object pseudo has `sugg $a2` but
  sched1 hoists the copy `$a2 = r89` above the `$a0 = r89 + delta` add, so r89 lives past the
  copy and gets `$a3` plus a `daddu`; in retail the object is loaded straight into its argument
  register and the vptr fetch and the adjustment read it. Neither a local for the adjusted
  `this`, nor the object temporary inlined (so cse would substitute the argument register), nor
  `void` changes it; the ordering of the copy against the add is the open question (the RTL
  before sched1 is the same in both; class 6 tie-breaks).

Instrument note: the judge's count is positional, so one inserted instruction makes every row
after it "differ" (26 of 32 for one `daddu`). nearfix_types ranks candidates by an alignment
distance (instructions outside the longest common alignment of the two columns) and only the
judge's MATCH counts.

Yield over the pool (<= 12 off, 530 genuine drafts): 37 matched, 21 by the type rules alone
(width 5, vcall 4, literal 8, void callee 4, this passed through 3, parameter 4; several
combined) and 16 only together with the compiler profile the diff points at (near_fix.profiles_for:
`nosib` 10, `no-strict-aliasing` 5, 2.9 SDK 1); 155 drafts got closer and wait in
build/auto/nearfix_types/work/ADDR_best.c for the register and order levers of the classes above.

## Short drafts: why 3.3 K kept m2c drafts were shorter than their function (2026-10-11)

The "truncated" pool (the kept draft's judged width below the inventory's span: GT4 3,316 of
6,402 unmatched differing drafts, 400 at <= 12 off; TT 3,154 of 7,736, 453 at <= 12 off; GT3 0,
see below) was traced on a sample of 33 by re-running m2c and reading its output. Causes, with
the share of the sample and what was changed (tools/cpu_solve.py, tools/match.py,
tools/patches/m2c-passthrough-args.patch; the same files copied to ../TT and ../GT3):

1. **The pipeline kept the shorter draft (12 of 33).** The judge trims the original to the
   draft's length when the draft returns where the original goes on (a glued function may
   follow), so `--void` variants, context drafts whose callee prototype dropped an argument or
   the result, and any draft that lost code scored `2 of 2` against a complete `14 of 14` and
   were kept (results.jsonl `how`: 2,770 `kept`, 449 `m2c+types`, 65 `m2c --void+types`).
   Fix: `differs_by(res, addr)` adds twice the instructions the judge left out; rows carry
   `full`. Nothing was lost by m2c in these: a fresh plain draft was complete.
2. **Complete draft, shorter code (8 of 33).** The C has everything; gcc's shape is shorter
   (a tail call `j` for `jal; ld; jr`, a folded vtable entry, one literal shape). These are
   ordinary near misses of a different length, not truncation; nearfix_types sees them now.
3. **`cvt.w.s` exported as `.word` (3 of 33, 736 sites in GT4).** rabbitizer prints the valid
   instruction as `.word X # cvt.w.s $f1, $f0`; m2c skips a `.word` silently, so the draft kept
   the register's old value (`func(..., 0x3F000000)` for `(s32)(x + 0.5f)`). Fix: `mnemonic_text`
   in match.gnu_asm (the `vclipw` forms too).
4. **An untouched argument register before a set one (2 of 33).** m2c skipped `$a0` as "not an
   argument" and shifted the later ones down: `f(0x800, 0x2000, 0x20)` for a call that sets
   `$a3, $a4, $a5` and passes `$a0-$a2` through. Fix: the EE ABI patch (integer registers only;
   o32 untouched).
5. **Stack locals as separate scalars (1,137 of the 3,316 drafts).** When the frame's address
   escapes (`sp` passed to a callee: an object constructed on the stack, an array), m2c's
   `s32 sp10; ... sp10 = v; f(sp)` stores are dead and gcc drops them: the draft lost the code
   (func_0019B3A0: 67 of 110 instructions). Fix: `stack_frame` declares one
   `struct StackFrame_ADDR { s8 pad0[4]; s32 sp4; ... } sp_` over the local area (below the
   callee-saved registers, `frame_extent`), `sp` -> `(s8 *)&sp_`, `spNN` -> `sp_.spNN`
   (func_0019B3A0: 106 of 110). m2c's own `--stack-structs` round trip fails on its overlapping
   `M2C_UNK` fields, so the struct is built from the draft's declarations.
6. **Variadic prologue (11 of 3,316).** `sd $a2..$a7; swc1 $f12..$f19` to the frame are
   `va_start`; m2c writes dead stores. Open (write `...` and a `va_list`).

Result of the redraft (`cpu_solve.py --only ... --context types`, 3 jobs, ~1.6 s per
function): GT4 862 of 3,316 drafts now complete (142 at <= 12 off), 893 kept their old draft
(it was the best under the new score too), 15 judge MATCHes from the redraft and 12 more from
nearfix_types over the 142 (27, build/auto/m2cfix/matched.txt); TT 926 complete (153 at
<= 12 off), 20 + 14 matches (34). The drafts still short are of kind 2 (complete C, shorter
code) or 5 with the frame's shape still wrong, or variadic.

GT3 has no truncated drafts because almost no GT3 draft compiles: the latest verdict of 4,981
functions is `does not compile` (ctx types), 704 of them from `saved_reg_gp` undeclared (GT3
addresses its globals through `$gp`: `M2C_FIELD(saved_reg_gp, s32 *, -0x6EC8)`), the rest other
context errors. A GT3 draft pipeline needs a `$gp` base rule first (open).

### 11. Delay-slot fill and interblock motion defeated by a loop head
- Symptom: retail leaves `nop` (or its own instruction) in a branch delay slot and keeps
  the following instruction after the branch; gcc instead moves the first instruction of
  the fall-through block into the slot (a `lui` address load, a `-1` return constant, an
  `addiu`). The branch offset is then one short and every later row shifts.
- Mechanism: sched2 / `fill_delay_slots` only moves an instruction into the slot when its
  block has no other incoming edge. A block that is also a loop head has an incoming
  back-edge, so its first instruction cannot be moved.
- Lever: make the affected block the head of a loop (`do { ... } while (0);`). Only legal
  where the block is a self-contained statement group, and it does not change semantics.
- Evidence: func_00547428 (0x40-byte copy from `D_0064C380`): five earlier tiers stalled at
  35-37/40 on exactly this (register homes plus a filled `beqz` slot); every plain source
  shape tried here (early return, if/else, result variable, `?:`, src pointer local,
  nsa-g/nsa/default) also stalled. Wrapping the copy in a loop head under an inverted guard
  fixed the delay slot and the allocation at once (base `$v0`, pointer `$a3`, temps
  `$v1/$a1/$a2`): MATCH, 40 instructions. func_0057FBEC (two copied blocks) improved
  67/70 -> 14/70 because the same lever stopped the second symbol's `lui` being hoisted
  into slot 1; its residue is a `$v0`/`$v1` allocator swap the lever does not reach.
- Counter-example: func_004B2CF8 regressed (5/14 -> 12/13), and on func_004AB318 the loop
  head fixed the slot content (`addiu $a3,$a3,8`) but flipped a plain `beqz` into `beql`
  (section 8c). Apply only when retail's branch is already the plain form.
- Style: `AGENTS.md` discourages `do { } while (0)` written only to move an instruction.
  Treat this as a last resort for a block that is genuinely a statement group, and say in
  the source comment why the loop head is there.

### 12. A pointer hoisted above the first call: interblock motion, not a local at the top
- Symptom: retail computes `sub = self + N` in the prologue zone (own saved register, frame
  one slot larger) although the first use is many calls later, behind a branch. A draft with
  `Sub *sub = &self->sub;` at the top issues the add after the first call, tied to `self`'s
  register (frame one slot smaller, every later row shifted).
- Mechanism: a function without loops is ONE haifa region (`rgn 0 nr_blocks N` in the
  `-fsched-verbose=5` dump). An add that lives in a later, control-equivalent block has no
  dependence on the calls before it (its source is still call-crossing at flow time), so
  sched1 moves it up into block 0 and issues it at t=1. The same add written in block 0 has
  no in-block consumer, priority 1, and is issued after the call.
- Lever: do not declare the local. Write `&self->sub` at the late use sites; cse joins them
  into one pseudo in that block and the scheduler hoists it.
- Evidence: func_001737B8 (mMCFileActor vslot 54), eight failed entries since 10/13
  (101/103, or 1/105 with the item read through the sub-object): MATCH with
  `func_00105728(&self->texture)` / `func_001055C0(&self->texture)` and no local.
- Dead ends measured there: `do { } while (0)` around the first call is a sched1 barrier
  that also fixes the frame but stays in sched2 and reorders the prologue saves (9 off); a
  copy `me = self` kept alive by a later dead store makes `self` non-call-crossing, which
  anchors the add before the call (`sched_before_next_call`), but the copy has priority +1
  and is issued first, so `self` stays in `$a0` (2 off).

### 13. `sub.s` into the dying home, then `mov.s` to the argument register
- Symptom: retail computes an argument as `sub.s $f20,$f20,$f21` and copies it to `$f19`;
  the draft combines the subtraction straight into the argument register.
- Mechanism: combine never merges across a call. The subtraction was written before an
  intervening call, in place on a user variable (two sets, so the pseudo crosses the call
  and sched1 is free to sink the insn below it).
- Lever: `height -= inset;` before the call whose result is another argument, then pass
  `height`. func_002182E0: 38 -> 14 rows (rest: allocation order of two float homes and
  the issue order of the argument loads).

### 14. Argument loads issued `a1, a2, a0`
- sched2 ties the loads of one call on priority, class and dependents; INSN_LUID decides.
  A load that comes first in retail was a fresh pseudo dying at the load: it gets the
  argument register by copy preference and its copy sits before the glued group. A
  function-scope variable assigned in both arms (`count = space;` / `count = length;`)
  does this for the arm where cse keeps the copy (func_00227BE0, a2 proven, a1 open).

### 15. Live length doubled per constant set; a redundant set that survives to sched2 (2026-11-16)
- Pass 1, local-alloc.c `update_equiv_regs` (read in GCC_COPY/gcc-20001003/gcc/local-alloc.c):
  scanning insns in stream order, every set of a multi-set pseudo whose REG_EQUAL note is a
  constant does `REG_LIVE_LENGTH (regno) *= 2`, until the first set without a constant note calls
  `no_equiv`. So lreg's "across N insns" is the real live count x1, x2, x4... (measured on
  func_00465078: ratios 1.03 / 2.05 / 4.10 against an exact per-insn count of the sched dump).
  This decides global.c priority: `steer` (34 refs) with one `steer = 0` before its first
  non-constant set is x2 (pri 2168, outranks curveLimit, f25/f26 swapped); with two constant
  sets it is x4 (pri ~1115) and lands between curveLimit and lock as retail. A CSE'd self-copy
  `(set r r)` with a REG_EQUAL constant counts too; reload deletes it later.
- Pass 2, ifcvt.c `find_if_case_1`: `if (!c) x = K; else { ... }` with a small THEN block hoists
  `x = K` above the branch and leaves the ELSE block's label with 0 uses. cselib (reload_cse)
  clears its table at any CODE_LABEL, so a second `x = K` after that label survives reload_cse;
  the jump pass after reload deletes the unused label; sched2 then still sees the second set
  (an insn that reads x is held after it); jump2 `delete_noop_moves` finally deletes it because
  `find_equiv_reg` scans back across jumps (it stops only at labels) to the first `x = K`.
  Net effect: an invisible insn that orders sched2. Without the 0-use label, reload_cse deletes
  the second set before sched2 and the reader moves up one slot.
- Evidence: func_00465078 (6.8 KB AI driver controller): `if (sign == 0) { steer = 0.0f; } else
  if (dir == 1) { steer = 0.0f; ...setup... } else {...}` fixed both the steer/curveLimit swap
  and the lock copy `mov.s $f27,$f26` order at once: MATCH. The same source as `if (sign) {...}
  else steer = 0.0f;` (case 2 conversion, no 0-use label) stays 1 off.
- Diagnosis: compare lreg's live length with the per-insn count (build/work/465078/lv/live.py
  SCHED LREG REG) to see the multiplier; `grep "\[0 uses\]"` in the .15.ce/.20.greg dumps for
  labels ifcvt left behind.

### 16. Equal-span FP quantities: an inline reference layer adds the stage retail had (2026-11-18)
- Symptom: three values loaded, negated and stored in one block (a conjugate quaternion) take
  `$f0,$f1,$f2` in load order in the draft, but retail gives `$f0` to the last-loaded one and
  still loads them in the same order.
- Mechanism (local-alloc 2*refs/span, sched1 2-issue): when every cycle of the block is full
  (here 3 loads + 3 negs + 4 stores + 6 ALU address/argument insns), each load+neg+store
  quantity spans the same number of insns and the quantity order (first set) decides. Retail
  had one extra 1-cycle stage between each `neg` and its store, which bunches the stores at the
  end: spans 15/15/14, so the last component wins `$f0`.
- Lever: write the result through a setter with a reference parameter instead of field stores:
  `static inline void setQ(Quat &r, f32 x, f32 y, f32 z, f32 w) { r.x = x; ... }` and
  `makeQuat(...) { Quat r; setQ(r, x, y, z, w); return r; }`. Field stores, store-order
  permutations, `operator[]` (char*) stores, const/ref parameters and 576 load-order x store-order
  combinations did not do it.
- Method that found it: `build/work/41d140/simL.py`, a small model of haifa's list scheduler for
  one block (units memory/alu x2/flop, issue rate 2, rank = priority, weight, class, dependents,
  luid; priorities copied from the `-fsched-verbose=5` dependence table) plus local-alloc's
  priority. Validated against the real schedule, then brute-forced over block changes (drop or
  add an insn, add a dependence, permute luids) to see which inputs give retail's registers; the
  surviving change ("one extra stage per component") pointed at an inline layer.
- Evidence: func_0041D140 fixed-L block, 13 -> 4 differ.

### 17. Two rematerialised addresses at one call issued in the "wrong" order (open, 2026-11-18)
- Symptom: before a `jal`, retail issues `addiu $v1,$sp,X` (for a3) before `addiu $v0,$sp,Y`
  (for a0), and the f13 copy before the a0 copy; the draft issues them in argument order.
- Facts read from the source (reload1.c, haifa-sched.c) and checked on dumps:
  - spill registers are taken round-robin per insn (`last_spill_reg`, advanced in
    set_reload_reg; find_equiv_reg/inheritance hits do not advance it) and skip the insn's own
    hard registers; observed order here v0, v1, a0, a1. The registers a later call gets
    therefore reveal the order the reloads were processed in.
  - input reloads are emitted immediately before their insn, so sched2's luid of the two
    reloads equals the sched1 order of the two argument copies.
  - sched2 ties them on priority, class and dependents, so luid decides; a reload register that
    is reused by a later argument load gets a longer chain and wins (that is why the IK calls
    issue `&endL`'s reload first).
  - sched1 puts an argument copy first only if its source dies there (INSN_REG_WEIGHT counts
    REG_DEAD/REG_UNUSED); argument copies are otherwise in prototype order, and every copy is
    anti/output dependent on the previous call (all class 2).
  - cse1 forgets `(plus $1 c)` frame addresses across calls ($1 is call-used) but keeps the
    pseudo that held one; gcse's single PRE pass plus the final cprop pass merge every later
    pseudo set of the same frame address into the first one, so an address pseudo never dies
    early while a later call still needs the address.
  - MIPS has no ADJUST_PRIORITY/MD_SCHED hooks; machine_dependent_reorg only runs for MIPS16;
    Sony's sce-patch changes none of haifa/reload/local-alloc/gcse.
- Open case: func_0041D140 call 28 (4 rows): retail's next call proves the a0 copy was reloaded
  first, yet sched2 issued the a3 reload first; no source form found (about 1,500 variants:
  wrappers, reference layers, pointer variables, assignment forms, IK prototypes, random
  combinations). Retail's sched2 block must contain something the draft's lacks (compare
  section 15's invisible redundant set).
- Progress (z34, 3 left): wrapping the debug stores after the call as
  `do { if (dbg) { ... } } while (0);` (or `for (;;) { ...; break; }`) fixed retail's
  `mov.s $f13` between the a3 and a0 copies. The loop notes make the first insn after them (the
  dbg pointer reload) a sched2 barrier: it becomes a dependent of every earlier insn that reads
  a register still live (here f20 and sp), so the f13 copy gains one dependent and ties with the
  a0 copy (4/4), and luid then puts f13 first. The two reloads stay 6 (v0) / 5 (v1): the barrier
  insn is also the only later v1 user, so v1 gains nothing. `build/work/41d140/deps28.py DUMP`
  prints these counts from a `-fsched-verbose=5` sched2 dump.

### 18. A global FP pseudo blocked by local-alloc's hard registers, not by global priority (2026-11-18)
- Symptom: a value that spans blocks (`h = car->m40`, used before and after an `if`) takes `$f3`
  where retail has `$f2`, and a 0.0 constant in the `if` takes `$f2`; global priorities show
  the constant first (3 refs over 9 insns, doubled to 18 by REG_EQUIV, against h's 3/19).
- Read the greg dump's `;; N conflicts:` line for the pseudo: the hard registers at its end
  (`32 33 34` = f0-f2) are the registers local-alloc already gave to block-local temporaries
  overlapping it in the merge block. Fixing the global order alone does nothing while f2 stays a
  hard conflict, so check both.
- Levers (func_00361908, 16 -> 2): (1) read the field twice (`car->m40` in both statements, no
  local): gcse PRE loads it on each path (as it did for m44), giving one pseudo with 2 sets and
  4 refs that outranks the constant; reorg then merges the two loads into the branch delay slot;
  (2) reorder independent statements in the merge block (`m1060 = ...` before `m103C = m48 *
  9.8`) so sched1's order gives the overlapping local (`m20`) `$f3` and frees `$f2`.
- Related, loop preheader order: loop.c emits hoisted movables in loop-body order, so an
  invariant (`0x80` of `0x80 - x`) comes before another (a base-register copy for the second
  byte read) only if its expression comes first in the body: `int angle = 0x80 - a[j]; u8 r =
  b[j];` instead of reading both bytes first (func_00361908, 2 -> 0).
- A constant that the first loop pass rejects (`threshold * savings * lifetime < insn_count`)
  but the rerun accepts (fewer insns by then) is emitted after every first-pass movable. The
  lifetime is counted in luids, and NOTE_INSN_BLOCK notes get luids. So an inline helper's
  by-value parameter (set before the inline block's BEG note) lives one luid longer than a
  `const float &` parameter. Pitmen__update (003CFA98): `fmax(const float &, const float &)`
  for `max.s` brought 0.01's combined life*savings from 12 to 9. With threshold 49 and 509 loop
  insns it then moved only in the rerun, after 1.0f, as in retail. Read the `.09.loop` dump:
  `Insn N: regno R (life L), move-insn savings S` and which pass moved it.

### 19. Stack-slot layout and rules from a 4.9 KB match (func_004173B0, 2026-11-18)
- Temp slots (function.c assign_stack_temp_for_type) are reused only by the SAME machine mode,
  most recently freed first. A struct with a union holding a u128 and an int[2] array are both
  BLKmode (reuse each other's freed 16-byte slots, no split below 16 bytes); a plain f32 is SFmode
  (fresh 4-byte slots). A one-float class WITH a user copy constructor (the unit's `Angle`) is
  TREE_ADDRESSABLE, hence BLKmode: its temporaries bound to `const Angle &` are stored to 16-byte
  slots; without the copy constructor it stays SFmode in a register. Compile a 10-line probe with
  build/work/4173b0/cc.sh to settle such questions before guessing.
- By-value parameters of an inline that are passed on by reference (`clampMap(m, v, lo, hi)` ->
  `clampf(.., lo, hi)`) are stored to SF stack slots; literals bound directly to `const f32 &`
  are not. Two inline expansions get their two param slots in reverse order (freed slot reuse).
- gcc 2.96 gcse kills every memory expression in a block that contains ANY store (no alias
  analysis, mem_set_in_block): a load reused across an `if` (PRE) in the draft but reloaded in
  retail means retail had a store between the two loads in RTL order (here: `s32 active =
  p->active;` read before the `arm = ...` stores).
- A value retail reaches through one pseudo across calls (the same `$fp` for every access) is a
  reference or pointer variable in the source (`Vec &arm = shoulderPos;`); cse forgets frame
  addresses at calls, so a plain local is re-addressed from `$sp` after each call.
- Store via `4(s0)` but load via `0x44(t0)` (t0 = a spilled base reloaded) = the unit's
  `x = (*this)[0] + v[0]` operator+= form: member store, char*-arithmetic load whose address
  pseudo reload rematerialises from the spilled base.
- In C++ gcc 2.96 the vptr goes after the class's own data members: a padding member declared
  after the virtual functions moves the vptr; space subobjects with a wrapper struct instead.
- flow's redundant-store removal (mem_set_list) is flushed by an inline asm (min.s/max.s clamp):
  `a = K - a; a2 = K - a2;` before both clamps lets the raw `a2` store die as in retail.

### 20. A redundant store as an invisible reference; a pointer copy kept for one arm (func_00412C78, 2026-11-18)
- **s-register rotation of struct-address pseudos with equal asm refs** (`&b`/`&c` homes swapped,
  same number of uses in both listings): flow counts a reference the final code no longer has.
  `fix(&x, 0, 0, 0.5)` right after `integrate(&x, dt)` (which ends with `acc = 0`) stores `acc = 0`
  again in the same block: flow counts the store (16 refs instead of 15, floor_log2 jumps from 3
  to 4), global.c ranks that pseudo first, and reload_cse deletes the store as a no-op (cselib
  knows the slot holds `$f20`). Look for a helper call whose extra store is redundant in its block.
- **`daddu v0,s0` at the top of a block, used only by one arm's store** (the other arm and the
  block itself use `$s0`): a pointer with two sets. `f32 *p = vel;` before the test, the positive
  arm stores through `p`, the negative arm reassigns `p = vel;` first. A plain copy (an inline
  parameter, a fresh local) never survives: gcse cprop finds it available in the arm, and cse2's
  last path through the block gives the block and the arm one canonical register
  (make_regs_eqv). Same rule as the float copy of func_0040DDC0 (ee-gcc-2.96.md, "One variable
  shared by two arms"); here it applied to one of three inlined copies of the same spring, so that
  case got its own helper.
- A cross-jumped tail can hide a wrong constant: once registers matched, the only difference left
  was a `b` into another case's `sw; jal; li.s 2.0; swc1` tail (the source stored 1.0f).

### 21. C or C++, `throw()`, and statement expressions in conditions (func_005999B8, 2026-11-18)
- libio's `_IO_dtoa` (4.8 KB, public floatconv.c) matched only as C++ with every earlier helper
  declared `throw()`. The same body as C stayed at 55 of 1196, all branch-likely and delay-slot
  choices. Why: `can_throw()` (except.c) counts any call without a `REG_EH_REGION <= 0` note as
  throwing, in C as well, and resource.c's `find_dead_or_set_registers` stops its liveness scan
  there. A call gets that note only when the callee is `TREE_NOTHROW`: declared `throw()`, or
  compiled earlier in the same unit with nothing in it that can throw (toplev.c). C++ headers
  declare malloc/free `throw()`, so in a C++ unit the allocating helpers are nothrow too. The
  smaller toplev-only set (leaf helpers) was worse (37).
- g++ 2.96 wraps every `if` condition in `CLEANUP_POINT_EXPR`. fold pushes it inward past `&&`
  operands only when `has_cleanups()` is false, and a statement expression is a language-specific
  tree code (`has_cleanups` = -1). So `if (!word1(d) && ...)` with the statement-expression
  `word0/word1` macros is computed as a value (`sltiu`, then `beqz`), while C branches directly. Inline
  accessor functions fix that, but then fold rewrites `!(word1(d) & 1)` into a computed bit
  test (`xori; andi; beqz`): writing `(word1(d) & 1) == 0` gives retail's `andi; bnez`.
- C++ gives addressable locals (`&be`, `&bbits` passed to d2b) their frame slots in declaration
  order. C assigns them late, at the first address-taken use. Retail's frame had the Bigint buffers
  first, then `be`, then `bbits`.

### 22. SGI iterator vs const_iterator slots; declaration order inside a block (func_004E8F58, 2026-11-18)
- In the original the `begin()`/`end()` results of a map or list went through the same 16-byte
  BLKmode slots as the string temporaries, while the loop variable sat in its own 4-byte slot.
  SGI STL explains it: `_Rb_tree_iterator(const iterator &)` (and `_List_iterator`'s) is the copy
  constructor of `iterator`, so `iterator` is TREE_ADDRESSABLE and BLKmode, but it is only a
  converting constructor for `const_iterator`, which stays SImode. So write the loop as
  `const_iterator it = m.begin()` over a non-const container, and give the two iterator structs
  those constructors. Giving both a copy constructor puts the loop variables into the low
  BLKmode slots; giving neither one keeps the temporaries in registers.
- One block-scope local declared before its neighbour's temporaries moves every slot after it.
  Retail's `char buf[128]; Str cred = a + ":" + b; Base64 enc;` gave buf 0x90, the temporaries
  of the `+` chain (one new slot at 0x110), then enc 0x120. Declaring `enc` before `cred` added a
  slot and a pseudo, and that pseudo pushed a 14-reference `this` (priority
  floor_log2(refs) * refs / live length) out of `$fp` onto the stack.

### 23. Correction to 21: the floatconv unit is C; group sources give the nothrow context (2026-11-18)
- except.c `nothrow_function_p()` returns 1 when `!flag_exceptions`, so in a C unit built with
  -fno-exceptions every function compiled earlier in the file becomes TREE_NOTHROW, and calls to
  it carry the REG_EH_REGION 0 note that reorg's liveness scan needs. A one-function C source that
  only declares its callees loses that note. Section 21's C++ + `throw()` form imitates it, but
  C++ changes other things: frame slots in declaration order, statement-expression conditions,
  and `(void)&x` making `x` a stack variable where C's ADDRESSOF purge gives it back a register.
- The faithful form is a group source: the real earlier bodies in one C file, judged from the
  first function's address (match.py judges everything the object puts after it), as libmatch's
  source_groups do. _IO_strtod matched this way, verbatim, appended to the Binit..d2b group
  together with ratio (0x5978E8-0x599788, 1960 instructions); build.py lets a group replace later
  source starts.
- floatconv was built with the EE's `FLT_ROUNDS 0`, not the project's `<float.h>` stand-in value 1:
  `_IO_strtod`'s fast path (`nd <= DBL_DIG && FLT_ROUNDS == 1`) is missing in retail. The group
  compiles under ee-gcc2.96-g (no filled soft-float call delay slots), like newlib.

### 24. PRE-made frame-address pseudos and local-alloc ties (func_00402320, 3904 B, 2026-11-18)
- gcse PRE turns every `(plus $sp-base c)` that several blocks compute into one reaching
  register, inserting copies on the edges where it is missing (`PRE/HOIST: edge (a,b), copy
  expression N` in the .08.gcse dump). These pseudos then compete in global alloc with
  priority floor_log2(refs) * refs / live length. Retail kept only the ones with the most uses
  (here &pos, &dir in $s4/$s3, with no register for sp+0x70), and that was decided by how many
  inline members reach each object through `this`: a by-value `put()`, reference accessors
  `f32 &X()`, a member `up()` for a choice made on the vector.
- Two function-scope vectors reused for two jobs (case 5's position and normal, later the eye
  vector and the rotated vector) gave retail's shared slots 0x40/0x50 and its two long-lived
  address registers; separate block locals did not.
- A last v0/v1 swap inside a two-armed member came from local-alloc.c QTY_CMP_PRI: PRE inserted
  dead address copies into one arm, sched1 dual-issued them into the lui -> addiu -> lq stalls,
  the address quantity's life grew, and the TI data quantity (size 2) outranked it. What fixed
  it was the other arm's form: stores through `X() = ...` instead of `x = ...`. That changes the
  expressions the arm makes available, and so the insertions. `oracle.py force --set` certified
  the decision first; a generated combination search over the helper forms (variants.py, 47
  variants) found the source.

### 25. CSE's zero holders, wider-mode constants and a sched barrier from cross-jumped arms (func_00368628, 3752 B, 2026-11-18)
- **A float 0.0 kept in a callee-saved register across a call and copied into later locals**
  (`mov.s $f22, $f0` in a `jal` slot, then `mov.s $f2, $f22`, `mov.s $f29, $f22`): mips CONST_COSTS
  prices a CONST_DOUBLE at 2 insns and a REG at 0, so cse replaces every later `x = 0.0f` (and
  the 0.0 operand of a compare) with any register it knows holds 0. Which register: make_regs_eqv
  keeps as class head the one whose REGNO_LAST_UID is latest, so the holder is a variable set to
  0 before the call that is used (or set again) late in the function (here `extra`). It also
  costs a 13th FP register, which is what pushed `dt` onto the stack as in retail.
- **A fresh `mtc1 $zero` where yours reuses a register known to be 0**: cse lost the
  equivalence. Two ways retail does it: the path skipped around a block that sets the holder
  (invalidate_skipped_block: `rate = 0; if (A && B) rate = K; else if (C && D) rate = K;`, two
  `rate = K` arms that jump2 merges back into one), or the statements are in an order that
  makes the copy go the other way (`extra = out; out = rest; load = 0.0f;` keeps `load`'s own
  zero; `load = 0.0f; out = rest;` gives `out = load`). gcse's CONST-PROP turns copies back into
  constants but cse2 redoes them, so the cse1/cse2 dumps decide, not gcse.
- **A spilled int flag with one reference more than retail** (it outranked two flags retail
  kept in `$s7`/`$fp`): `pos = 1; rec->flags = 1;` lets cse store `(subreg:QI pos)` through
  src_related (a CONST_INT already in a wider-mode register), which counts as a use. Retail's
  `li v0,1; sw v0,pos; sb v0,flags` came from the store first through an inline setter with a
  by-value parameter (`setFlags(rec, 1); pos = 1;`): the parameter is an SImode pseudo, so reload
  finds `$v0 == 1` for the spilled `pos = 1`, and sched2 still puts the `sw` before the `sb` the
  cut arm cross-jumps into. `u8`/`bool` locals change nothing here (PROMOTE_MODE widens them).
- **Two independent insns issued in the "wrong" order at the head of a block** (`mtc1 $zero`
  before a `c.lt.s` that has the higher priority): retail had a block boundary between them.
  Writing the zero in both arms of the preceding `if` (`if (clipped) { ...; rate = 0.0f; } else
  { rate = 0.0f; }`) gives that boundary, and jump2 cross-jumps the two copies into retail's
  single `mtc1`. regsearch.py found the same effect with `do { } while (0)`, which AGENTS.md
  does not accept as a source form.
- A value computed before a call and kept in a callee-saved register that is reused for the
  next steps (`sub.s $f22,$f22,$f24` before `jal`, then `div.s $f22`, `div.s $f22`) is one
  variable updated in place (`extra -= power; extra = extra * 1000 / f(); extra = dt * extra /
  23400;`); a separate `delta` local takes another register.

## 16. Mechanisms from the 2026-11-25 worker pass

- **Post-call group**: after a call, consecutive simple hard-reg/pseudo moves are glued to it in
  expand order (the `+` rows in `-fsched-verbose`). Where no group forms, the second issue slot of
  the call's cycle goes to the lowest-position dependent that is immediately ready (002C34B0,
  002182E0).
- **Cross-jump blocker**: flow inserts `(use (const_int 0))` after a call that ends a block before
  a label, and `find_cross_jump` stops on it, so a call written in both arms is never tail-merged.
- **Stale branch probability**: reorg's choice of thread for a delay slot follows the REG_BR_PROB
  note; a plain EQ test gets 40% and fills from the fall-through.
- **Clobber count**: the number of leading clobber insns in an aggregate initialiser changes
  sched1's two-per-cycle packing and, through it, local-alloc spans (0026F630).
- **Alias set 0 for a union member**: a store to a member of an anonymous union has alias set 0 and
  keeps its order against calls and other stores (0053C2F0).
- **A statement between two loops** stops loop.c's "multiple entry points" bail-out so the buffer
  address is hoisted (0054B1A8); an ascending `for` is reversed by loop.c.
- **cse1 flushes its hash table every 1000 insns**: a constant held in a register across two
  statements means the flush falls between them (004242F0, open).
- **Accessors taking `unsigned x` and masking `x & 0xFF`** match where a `u8` parameter does not
  (SAFER 0044B900, 0044BBD8).
- 00445B88 compares five fields against -1 that leave no code; only their number is recoverable,
  so the source uses `f[33..35]` and says so in a comment.

## 17. Mechanisms from the second 2026-11-25 pass (variable reuse, alias sets, flat chains)

Four near misses of the deferred list closed with source-shape levers that no earlier entry had
(func_00417110, func_004B9438, func_0053A178, func_0050E6E8); one old rule was confirmed. Each rule
names the pass that decides and what to look for in the listing.

- **One scratch variable for several values** (the strongest lever of the pass). A user variable
  set in more than one block is ONE pseudo for all its values: global.c allocates it once, with
  the conflicts and preferences of all its ranges, and local-alloc never ties it into a quantity.
  Signs in the listing: unrelated values in the same register one after the other where the
  draft's separate variables take the lowest free register each (`x`, `abs(...)`, an `Angle`
  value all in `$f2`); a `load T; copy n = T` pair where the draft has one register (the copy's
  destination is the reused variable: it keeps the register of its earlier value and cse cannot
  fold the copy because the pseudo is not the temp's class); a local-alloc "near tie" between two
  temp chains (the chain whose last link is assigned to the reused variable loses that link's
  two refs: func_00417110, k-chain 30/46 -> 24/38 against 14/22).
  - func_00417110: `v` = constant term of the quadratic, then the chosen cosine, then
    `abs(PI/2 - acos(v))`, then the angle. It conflicts with hard `$f12` (the `PI - v` argument),
    so prune_preferences drops its `$f12` preference and it takes `$f2`.
  - func_0053A178: `n` = address of the counts table, then the count read from it
    (`n = (*count)++`): retail's `lw a0; daddu a3,a0` with the limit test on `a0`.
  The original programmers reuse `t`, `n`, parameters: when a register "moves" between unrelated
  values, try one variable before anything else.
- **Flat `else if` chain against nested ifs for a selected value** (func_00417110): with
  `if (A) x = r[0]; else if (B) x = r[1]; else if (C) x = min(...); else return;` the variable is
  only set at the three success points, so it does not conflict with gcse's reaching register of
  the `r[0]` loads; global.c `expand_preferences` then passes the argument-register preference
  through the copy `x = r0` and the load pseudo takes `$f12`. A nested form that assigns
  `x = r[1]` before testing it makes the two conflict and swaps the homes. Do not judge the two
  forms by the diff count while another allocation residual is open: the flat chain was 100 off
  before the scratch variable and exact after it.
- **global.c details read on this function** (GCC_COPY/gcc-20001003/gcc/global.c):
  `set_preference` also takes the FIRST operand of an arithmetic source (`r = a * b` prefers
  the hard register local-alloc gave `a`); in `find_reg` a copy preference beats that plain
  preference; `prune_preferences` first removes preferred registers the pseudo conflicts with
  (a call-argument preference dies when the argument register is set while the value is live)
  and pass 0 skips registers a lower-priority conflicting pseudo prefers.
- **A directly accessed global scalar has alias set 0** (func_0050E6E8). `extern int g; g = x;`
  is `(mem/f (lo_sum ..) 0)`: it conflicts with every load, so every later load through a
  pointer depends on the store and the store gets a high sched1/sched2 priority. A struct member
  (`blk.arg = x`) or a dereference carries the alias set of its type: a pointer-typed member
  store does not conflict with `int` loads, has priority 1 and is issued as a filler when the
  memory unit is idle. Retail's `sh zero,g1; sw cb,g2; lw; lw; sw; sw; sw arg,g3` needed g1
  plain (first), g2 and g3 pointer members of two block structs, and the two loads in locals
  (a load after a store through the other base keeps its dependence). Symptom to look for: a
  global store that the draft issues early and retail leaves for the end of the block (or the
  reverse), with its `lui` late as well. Under `-fno-strict-aliasing` none of this applies.
- **No named temporary for an element that is tested and updated** (func_004B9438):
  `if (s[i] >= 0x3040 && s[i] <= 0x309F) s[i] += 0x60;`. fold turns the range test on the
  `unsigned short` lvalue into `(u16)(x + 0xCFC0) < 0x60` in the narrow type: the constant is
  the zero-extended `0xCFC0` (hoisted by loop.c into a register, `ori`) followed by
  `andi 0xFFFF`; a test written on an `int` copy gives `addiu -0x3040; sltiu`. With no user
  pseudo for the character, the count and loop.c's pointer get retail's homes (a named `u16 c`
  swaps them). A length helper that indexes (`while (s[n]) n++`) keeps the pointer copy in the
  loop preheader; one that walks its own copy of the pointer puts the copy before the first
  test, where reorg takes it into the branch's slot.
- **`throw()` on a later callee decides an earlier branch-likely** (confirmed, section 7):
  func_00417110's `bc1f` with the return-value copy in its slot needed `throw()` on the tangent
  callee that the fall-through path calls: resource.c's forward scan only learns that `$f0` is
  clobbered when it may cross that call.
- **`xori reg,reg,0` before `movz/movn`** (func_00529770, open): mips `gen_conditional_move`
  always emits `cmp = op0 XOR op1`, also for a comparison with 0. if_convert runs three times
  before reload (after jump1, right before cse2 inside `.10.cse2`, and `.15.ce` after combine);
  only a conversion made by the third call keeps the xor. So the source arm was not a single
  insn until combine (or its else block had a second predecessor until thread_jumps): every
  plain if/else or `?:` is converted earlier and loses the `xori`.
- **Reading sched1 ties** (func_00417110, func_0052C640): among equal priorities the weight
  comes first, then the class against the last scheduled insn, then the NUMBER of dependents
  (a product used twice is issued before one used once, whatever the source order), then luid.
  local-alloc's spans are counted in sched1's order, which sched2 hides: when only a quantity
  priority is off, look for the insn whose sched1 slot can move, not at the final listing.
- Tools: `tools/schedtrace.py` cannot compile on a Windows mount; the same dump comes from
  `bash tools/rtl_wsl.sh FILE OUTDIR "<compiler command> -fsched-verbose=5"` (the `.17.sched`
  and `.25.sched2` files then carry the dependence tables and ready lists). `tools/oracle.py`
  needs the venv Python of setup_linux.sh (`~/.local/share/gt4/venv/bin/python3`).

## 18. Mechanisms from the 2026-11-26 worker pass

- Callee return type steers sched2: declaring a tail-call wrapper as `int` makes the call a SET of `$2`, which empties the `$v0` use list and moves the dependent store into the delay slot (005293D0).
- sched2 has no weight criterion after reload: ties go by class against the last scheduled insn, then dependent count, then luid. An `int` store after an `int` load depends through alias sets; a pointer-typed field (`void *user`) breaks that (005319A8).
- An accessor returning bool (`h.isValid()`) gives the branch REG_BR_PROB 5000 and makes reorg fill the `beqz` delay slot from the target; a plain `p != 0` gives 3999 and takes the fall-through. `__builtin_expect` fixes the slot but adds a DI pseudo and swaps `v0`/`v1` (002127E8).
- Stores through a bare `(mem (reg))` cursor stop cse from merging stack-slot loads; indexed stores share one load and lose the `mov.s` copies (0021F6C8).
- A temporary used after its copy (`next = weight + 2.0f; weight = next;`) reproduces `add.s; mov.s`; `weight += 2.0f` adds in place (00216748).
- Units around 0x3C8xxx-0x3D6xxx use the no-strict-aliasing profile (003D6D30, 003C8668).
- A variable assigned twice in a loop (`n_times_set == 2`) is not a giv: loop.c reduces only `self + i*stride`. The loop pass runs twice and trivially-dead-insn deletion runs between them, so dead copies count only in the first pass; this shifts the hoist threshold (64, minus 3 per moved insn) (003C8668).
- A derived giv only accumulates benefit if its source register has a single use.
- local-alloc tries a "false" life widened by one insn on each side; moving one slot in sched1 (already-shifted index before the calls, x/y/z read after the products) fixed 003E8610.
- Ternary `h ? 8.0f : 16.0f` keeps `li 3; or`; `float y = 8; if (!h) y = 16;` lets cse1 fold it into `li 3` (0049B850, still open at 13 off).
- Variadic allocator declaration `int f(void *out, ...)` is the only form that gives both `sll` for `u16*4` and `dsll32/dsrl32` for the unsigned product (005237C8, open).

## 26. A hoisted then-arm against an earlier constant; asm-built constants and local-alloc (func_0057DE48, open, 2026-11-25)
Custom vprintf, 930 instructions, 12 differing (draft build/work/57de48/r/best_12.cpp; diary in
attempts.jsonl and build/work/57de48/NOTES.md).
- **ifcvt find_if_case_1 inserts the hoisted then-arm right before `earliest`**, which is the jump
  itself when the condition is a plain register (`if (!fixed)`): an earlier `char *dot = 0;`
  stays ahead of the hoisted `size = i`, sched2 ties the two (priority 1, dependents 1) and luid
  keeps `dot = 0` first, so reorg slots `size = i`. Retail has the reverse order.
  BRANCH_COST is 1 for the EE (mips.h gives 2 only to R4000/R6000), so `{ size = i; dot = 0; }`
  is never hoisted.
- **Writing the copy before the branch instead** (`size = i; dot = 0; if (fixed) {...}`) gives
  the order but makes cse1 canonicalise i to `size` in the arm whenever size's REGNO_LAST_UID is
  later than i's (make_regs_eqv). Ending size's uses earlier makes i canonical and fixes the
  rows, but moves preferences that hang on those uses (`size = ndig - last` hands size's `$a0`
  preference to ndig through expand_preferences). An arm that reassigns size first
  (`size = prec; if (i >= prec) size = i;`) keeps i, but the first jump pass already builds
  `(if_then_else (ne slt 0) prec i)`, so reload ties i (`movn`) where retail ties prec (`movz`).
- **Unfolded 64-bit constants** (`li 0x380; dsll32 20`, both `li`s before both shifts): every C
  form folds to `dli` (CONST_COSTS is 0 for any CONST_INT, so cse always folds); a one-insn
  `dsll32` asm helper reproduces them. With `__asm__ __volatile__` the asm is a sched1/sched2
  barrier: insns written before it stay before it, and the load scheduled ahead of the `li`s
  (longest latency) decides local-alloc's overlaps. update_equiv_regs moves a once-set constant
  pseudo's init next to its single use, so writing the constant early does not keep it early;
  a variable set twice (in-place `"+r"`) does.
- Method: oracle `rec['local']` (block, pseudos, birth/death, refs, result) gives local-alloc's
  quantity order directly; priority = floor_log2(refs) * refs / (death - birth). Forcing the
  F-block locals to retail's registers (oracle force --at alloc) left one sched2 pick, which
  proves the remaining work is the quantity order, not the logic.

## 27. A copy before a branch whose arm must keep reading the source register (func_0057DE48, 2026-11-25)
- Retail `daddu s0,s1` (size = i) before `beqz fixed`, an unrelated insn in the slot, and the arm
  computing `max(i, prec)` from `s1`: write the copy before the `if` and **store to the copy's
  destination first in the arm** with a value that is used (`size = prec; dot = q - size - 1;
  size = (i < size) ? size : i;`). The store kills cse1's `size == i` equivalence (otherwise
  make_regs_eqv makes the longer-lived `size` canonical and the arm reads `s0`).
- Cmove orientation decides reload's tie: the jump-time if_convert(0) (inside `.02.jump`, before
  cse1) builds a two-value select `x = c ? a : b` as `(if_then_else (eq slt 0) i prec)` and a
  reassign-first `x = b; if (c) x = a;` as `(if_then_else (ne slt 0) b a)`. movsi_on_si's first
  alternative ties operand 3 to the output, so the first gives `daddu x,prec; movz x,i` and the
  second `movn x,prec` with `i` tied. Use the form whose operand 3 is the register retail copies
  into the output first. Same lever for a DImode select (`bias = neg; if (!negative) bias = pos;`
  gives `movn pos,neg`).
- Sony's backend (GCC_COPY SCE296 `mips.h`): CONST_COSTS is 0 for every CONST_INT, and cc1 has a
  64-bit HOST_WIDE_INT, so a shifted 64-bit constant is always folded and printed as one `dli`.

## 28. Stack-slot reuse decided by a class's size (func_002A6D10, 2026-11-25)
Symptom: every block-local slot after one point is 0x10 off and the frame is 0x10 smaller than
retail; one temporary sits in a free hole where retail opens a new slot.
Mechanism (function.c, gcc-20001003, the same file in the ee tree): block locals and temporaries
are temp slots. `assign_stack_temp_for_type` reuses a free slot only if the modes are equal (a
class is BLKmode only with a non-trivial copy constructor, cp/class.c), and splits a BLKmode slot
when `size - CEIL_ROUND(request, 16) >= 16`. `combine_temp_slots` (no-strict-aliasing only)
merges adjacent free BLKmode slots by adding the **requested** sizes (`p->size += q->size`), not
their 16-byte footprints. So a 4-byte object in a 16-byte slot contributes 4, and whether a
later split leaves a reusable remainder depends on the exact sizeof of each earlier object.
Lever: the sizeof of the classes involved. In mInputTextFace::onKeyPress a 16-byte MethodHandle
left a 0x1C remainder (split off at 0x210, where the next SymID temporary landed); with an
8-byte MethodHandle (`s32 p; s32 pad;`) the handle takes the whole remainder and the SymID
opens a new slot, as in retail. When a slot shift starts after a large array reuses earlier
blocks' slots, recompute the combined size from the requested sizes before trying statement
orders.

## 29. Untied constants, reused C89 variables and sched barriers at calls (func_00393D20, 3312 B, 2026-11-26)
- **A product left untied from its dying constant** (retail `lui/ori/mtc1 $f0; mul.s $f12, $f1, $f0`
  where the draft gives `mtc1 $f12; mul.s $f12, $f1, $f12`): local-alloc's block_alloc ties operand
  0 with a dying operand (operand 1 first, then the others), and combine_regs refuses when either
  pseudo is not block-local (`reg_qty < 0`). Retail's product is a global pseudo: the source
  reuses one variable across branches (C89 style), e.g. the small-camera scale product stored in
  the variable the other branch uses for `cosv`, and the scale itself in the other branch's `root`
  (00393D20: 18 -> 8 rows). A `const f32 k = 0.85f` at function scope does not help (cse propagates
  it). The same reuse explains two different values in one register in two arms (`half` = fw*0.5
  then sx*0.5, both `$f13`).
- **Insns forced before the next call** (haifa-sched.c sched_analyze): an insn reading a pseudo
  with REG_N_CALLS_CROSSED == 0 is chained before the next call (sched_before_next_call), and a
  call depends on every pending memory read (flush_pending_lists). Otherwise a conversion or a
  shift whose result crosses calls sinks below a call that has the longer chain (calls in a long
  straight-line block carry priority ~100, conversions < 60). Placement of `w2 = w*2` relative to
  a call in the source still decides global-alloc's live length (h2 vs w2 taking s1/s2).
- **Real C++ virtual calls vs a named entry pointer**: `VEntry *ve = ...; ve->fn(obj + ve->delta)`
  gives other v0/v1 choices than `obj->slotN()`; declare the class with real virtuals (slot k at
  `+8*(k+1)`, vptr after the leading fields).
- **Matched (2026-11-26, 8 -> 0) by three more levers**, each read in the gcc source:
  - **Arm tails cross-jumped after sched2.** jump2 (the only `JUMP_CROSS_JUMP` pass) runs after
    sched2 (toplev.c). Writing the same tail in both arms (`cosv = fh / sy * 0.85f;` /
    `cosv = fw / sx * 0.85f;`) lets sched2 schedule the constant load and the multiply inside each
    arm; jump2 then merges them into the join, whose own schedule starts with the product already
    ready. Retail's `li 0.85; mul.s; li 1.0` (mul before the second constant) came out of this; any
    single join-block form issues the 1.0 load first (the mul waits for the 0.85 load's latency).
    A fresh `aspect = fw / fh` local for the compare (not a reused C89 variable) kept d2 in f4.
  - **Keeping an insn below a call in sched1.** sched_analyze_1 gives the SET of a pseudo with
    REG_N_CALLS_CROSSED == 0 an anti dependence on the previous call; a set of a call-crossing
    pseudo has none and floats above the call. `r *= 0.5f` after the call (r crosses calls) was
    hoisted back; `f32 r = fw / zoom * 0.5f;` written after the call (a new value that crosses no
    call, divide included) stays below it, and the divide's latency issues r*r after c*c and the
    add, so local-alloc sees h*h, c*c, r, add, r*r, sub: r*r has the shortest span, takes f0,
    then c*c f1, h*h f2 as retail. (With equal spans the earlier-born quantity wins: an r*r tied
    with c*c on priority always lost on qty number.)
  - **Global preferences follow dying values.** global.c expand_preferences merges the preference
    sets of a global set in an insn and a global that dies in it, and set_preference only looks at
    operand 0 of an arithmetic source. `r = c * r` (in place) merged r's and c's preferences into
    the root's chain and gave root f2; keeping the product in its own local (`f32 cr = c * r;
    cosv = (cr + root) / d2;`) gave root f1 as retail.

## 30. Ordering local-alloc quantities through sched1's tie-breaks (func_004013E8, 3464 B, 2026-11-26)
Five spring channels, each clamped with asm `max.s`/`min.s`; retail keeps the position update and
the clamp temporary both in `$f1` and the velocity reload in `$f0`. 38 -> 0 by three levers:
- **Local-alloc needs the right quantity placed first, and sched1's order decides it.** With
  INSN_SCHEDULING, find_free_reg first tries each quantity's range widened by one insn on each side
  (local-alloc.c fake_birth/fake_death) and marks that range, so the quantity allocated second
  avoids an adjacent one's register. Retail's registers need the velocity chain (load, max, min,
  store) issued completely before the temporary's load: the velocity quantity is then short
  (30000, placed first, `$f0`), the position update next to it is pushed to `$f1`, and the
  temporary, no longer adjacent to the update, also gets `$f1`.
- **A load through a pointer waits for a store sched1 cannot disambiguate.** alias.c knows a
  pointer's value only from a REG_EQUAL/REG_EQUIV note, and local-alloc adds REG_EQUIV after
  sched1, so `*(float *)px` must follow every earlier store, while a direct frame access does not.
  Writing the velocity clamp and its store first, then reading the position through the pointer
  (`v = clamp(*pv); st.v = v; t = mx(*(float *)px, lo); x = mn(t, hi); st.x = x;`) produces that
  order. Equal-priority loads otherwise tie-break on dependents count (rank_for_schedule): a direct
  frame load collects more memory dependents and wins.
- The same in a vector subtraction (`to -= mine`, components in a row): retail's component
  quantities are not adjacent. A pointer to `mine` taken where it is declared (so cse no longer
  folds it to a frame address by the time it is used) and each component read into a temporary
  before its subtraction (`float my = pm[1]; to.Y() -= my;`) separates them.
- **A zero compare's register can be a variable's.** The last register was the 0.0 of
  `if (0 < v) ... else if (v < 0)`: retail had `float rate = 0.0f;` before the tests, with
  `rate = ...` in both arms. cse substitutes the register known to hold 0 (rate's) into both
  compares, and rate lives in `$f1` through the arms. No source order of the tests moves a plain
  constant zero off `$f0`.

## 19. Mechanisms from the second 2026-11-26 worker pass

- A pass-through inline for the start value keeps the arm at two insns until combine, so if-convert happens only in the `ce` pass (`xori` + `movz`), and gcse PRE then stops hoisting the load above the join (004C2830).
- Indexed presence tests (`&fonts->data` with `i*11`) keep `(plus base idx)` away from cse/gcse; combine splits it into `addu v1,base,idx; lw 4(v1)` (004C2830).
- Declaring `int count` before `u8 i` decides a global-alloc priority tie in favour of the lower pseudo number (004C2830).
- A scratch pointer reused for two roles becomes one global pseudo with a copy preference for `$a1`, which pushes the table base to `$t0`; the default (strict aliasing) profile also changes sched2 store order against nsa (005178D8).
- gcse does PRE on memory loads in this version: re-reading a field through an inline accessor at the start of each arm keeps the reload; a chained assignment `angle = x = state(self)->angle` keeps the `mov.s` that cprop otherwise folds (003485D0).
- gas 2.10 (as2004 profile) assembles `l.s $f2,sym($3)` after another `l.s` with `lwc1` instead of `lui`; one-line near misses of that shape may only need the as2004 profile (003485D0).
- Writing negation `v = -v` inside each arm instead of once before the test leaves only the `side` store shared, so tail merging yields the retail `bc1tl` (003513F8).
- Still open: 002B7310 stays at 2/104; 00516B40 needs related-value addressing off one symbol (&D_00854038 + offsets).

## 20. Mechanisms from the third 2026-11-26/27 worker pass

- `003EA098`: the minimum of three readings written as a full three-element sort with one shared swap temporary. The third, codeless compare-and-swap keeps the swapped-out values live, so every THEN block has three sets at each if_convert pass and no `movn` is made; the retail `sltu` + `bnel` + move appears.
- `002A38A0` (no-strict-aliasing): each coordinate stored through a single-use reference accessor (`uv[i].X() = ...`), no temporaries. The reference pseudo hides the store address from alias.c until combine, so nothing is CSE'd before reload; reload_cse then produces the retail copies.
- `004C2048` (sibling of 004C2830): data-member presence test, inline error exits, and `last = start = p` in a two-insn arm block movz if-conversion.
- `00227BE0`: the frame-wait call duplicated in the partial arm adds one call to the sched2 block, giving the a1/a2 copies four dependents against a0's three; jump2 cross-jumps the copies back.
- `001F5850`: take `&row` directly at every use (one PRE pseudo hoisted after the temporary), a single return, and declare `func_00314B20` as value-returning so the call SETs `$v0` and decides the sched2 order of the two address reloads.
- `001DFE60`: a `text()` virtual call as a member of the string struct (one address pseudo for the call result and the `c_str` this), with a string/handle union slot and an inline `set_bool`.
- Fable usage limit note: three parallel Fable workers exhaust the limit in about 3 hours; stagger them or use two.

## 21. Pass of 2026-11-27 (wA4 / wB4)

- Odd retail address forms such as `(obj+4)+(i*44+0x20)` are plain `obj->elems[i].field`: gcc 2.96 puts the 16-byte-aligned part of the field offset into the index term and folds the remainder into the base.
- `if (to < from) for (...) else for (...)` (a `for` in each arm) stops cse1 from sharing `i*44`, as retail does; a do-while or a shared `j = from` before the `if` does not.
- Function-scope scratch variables shared by two passes become one pseudo each and get higher allocation priority than block-local ones; this reproduces retail's a0/a2 layout.
- A variable assigned twice in a loop body (`it = &items[i]; if (more[i]) it = more[i];`) is not strength-reduced; a separate variable is (40 off).
- The same full expression written in both arms raises allocation priority through extra references; jump2 merges the tails back.
- An inline ref constructor fed an implicit temporary gives one 4-byte stack slot per temporary and call-crossing locals that spill like retail.
- `handled = 1` written after the byte store of 1 stops cse from reusing its register.
- gcse: a reg-reg copy is not recorded for copy propagation if its source or destination is set again later in the same basic block.
- Open: 004BDB48 (2 off, `sw zero,0(s7)` vs spill of `count`), 00251300, 0031A6A0, 004C81D8.

## 22. Second pass of 2026-11-28 (wA5 / wB5)

- Sum grouping follows inline boundaries: an inline `rows(t)` returning `data + (a+b)*6` indexed `rows(t)[i].b[k]` gives `off + (data + n6)`; macros reassociate to `(off + n6) + data`. An inline `row(base, i)` with the `n*6` term inside the memory index gives retail's `n6 + (data + off)` (004BF938).
- One shared `return -1` block: `if (p == 0 || p >= END - 1) return -1;` keeps the failure block multi-predecessor and stops `li v0,-1` being hoisted (004BC978).
- An early `Desc *pd = &d;` is an invisible sched1 filler: reload deletes its init and rematerialises `daddu a2,sp` at each use, pushing `count = 0` one cycle down (004BDB48; same idiom as `Rec *pr = &rec` in 004BF4D0).
- `s16 k = node->score; score = k;` with `int bestScore` gives `lh` + `sh` of one register; plain assignment gives `lhu` (004C6C90).
- Real out-of-line ctors/dtors via `__asm__("func_XXXXXXXX")` names (ABI passes in-charge 2 itself) plus a declared copy constructor give a 16-byte BLKmode slot; fixed the s3/s4 swap in 0031ADF8 and matched 0031E830, 00319040, 0022FBE0.
- A non-inline ctor of a temporary evaluates its argument before the temporary's address, so the address pseudo is born late.
- A `const T &` inline parameter hides a load from cse1 (bound temporary is an addressof store): `left.get() == 0 || isNull(right.get())` with `isNull(Object *const &)` gives retail's `daddu a3,v1` copy (0031A6A0). Only the right operand through the reference works.
- loop.c hoist order depends on the first-pass insn count: a life-1 `high` moves only while threshold (64, minus 3 per move) >= insn count. A bool accessor `it->isNull()` supplies the missing insn (002EEA88).
- cse1 swaps `A = expr; B = A` into `B = expr; A = B` when B's last mention is later; a function-scope scratch reused after the loop keeps A canonical (00328DD0).
- `throw()` on an earlier same-unit callee turns a branch-slot `nop` into the fallthrough insn (00328DD0).
- `++count`, not `count++`, on a member (post-increment builds an address pseudo).
- Open: 002F4A10 (3 off; dtor address unified with the this-copy in cse1), 004C81D8 (1 off), 004C6C90 (38 off).

## 23. Third pass of 2026-11-28 (wA6 / wB6)

- An `s16` return on an inline hides a recompute from cse1: the wide arm's `return count * 40` is not folded into a copy of `base` (004C81D8).
- gcse's final copy propagation only reaches other basic blocks; a PRE-made copy and its same-block uses keep the copy register. A test gcse folds away still ends the block (002F4A10; the match needs a never-set local flag that leaves no code).
- A set block written three times in an if / else-if chain is forwarded from the stores by cse1 (no frame reloads) and merged back by jump2; compares must use a scratch copy (004C6C90, 3 off).
- A pass-through inline on an address (`same(&n->header)`) delays if-conversion to the ce pass and keeps `xori reg,reg,0` + `movz` (00529770, 23 off). A local without a register is computed by reload straight into the argument register and stored to its slot. A 4-byte header declared as a word-aligned union takes a 4-byte slot; `{u16,u16}` struct is BLKmode and rounds to 16.
- An inline-constructed temporary has its address taken before the new-expression is evaluated; a pointer temp bound to `T *const &` computes it late (002B4A00). Inline ctor body order: vtable store, then fields.
- Temp-slot sharing between types (`assign_stack_temp`) only happens under no-strict-aliasing, so two types in one 16-byte slot signals an nsa unit.
- Unused 16-byte slots are dead by-value return slots of inline wrappers (00165390).
- An inline accessor at every use makes each switch case reload the handle; a named reference lets gcse keep the checked value (002AD388). Conversely one named reference for a far member keeps `lui/ori; addu; lb` instead of a folded big-offset load (00165390).
- `bool x : 8` gives the word and/or store; unsigned/int/enum `: 8` give `sb`.
- Jump tables need the empty `case N:` labels; four labels give a compare tree.
- Index the array, not a pointer copy: `buf[i]` keeps `daddu t0,s0` (002AD388).
- Open: 0023E740 and 002B7310 (2 off each), 0026F0A8 (3 off), 004C6C90 (3 off), 00529770 (23 off), 0052C640 (2 off).

## 24. Fourth pass of 2026-11-28 (wA7 / wB7)

- A guarded call (`if (e) f(n, &x);` where cse folds the guard away) followed by a label keeps flow's `(use (const_int 0))`, lengthening the live range of every pseudo live across it by one insn; this fixed an s0/s1 priority swap (00529770).
- A load from a union member has alias set 0, so later stores become its dependents and it issues first in sched2; `struct { u16; u16; } __attribute__((aligned(4)))` keeps the 4-byte SImode slot with a u16 alias set and ties the counts (00529770). A plain two-u16 struct is BLKmode in a 16-byte slot.
- A 64-bit scratch (`long m = length;`) is not unified by cse (one mode per class) and shows up as a plain `daddu` copy (004C6C90).
- `struct Node : Link, Entry` with `e = n->used ? (Entry *)n : 0` equals the inline null-checked cast (00529770).
- Reference local vs pointer local in a loop: `ReplayCar &rc = r->cars[i];` keeps an unbiased cursor; a pointer local is strength-reduced and biases the cursor (00388E38). Block-move scratch registers are reload registers taken round-robin from the spill pool.
- `int` accessor into a `u8` keeps `lw` + `sb`; a direct `u8 = int field` narrows to `lbu` at expand.
- Float constants as early locals: cse1 merges per-call constant pseudos into one callee-saved register; gcse cprop undoes it only if the single set is in another block than the use. `float w = 640.0f;` before an earlier `if` gives `li.s` at each call (00342B28). Pointer locals for `base + K` arguments are placed early by sched1.
- `spin / 2.0f` always folds to `* 0.5f`; `spin / (float)(passes - 1)` with `int passes = 3` keeps `div.s` with the constant loaded in the loop (003E0FF8). Members read through an inline `get()` get their `this` address hoisted by loop.c.
- A const member through a ctor-`this` register survives calls in cse; at `sp+N` it is reloaded.
- Open: 00338088 (32 off), 0039A908 (22 off), 0052C640, 0023E740, 00214D28, 002B7310 (2 off each).

## 25. Large-function round (2026-12-02), gcc 2.96

- `if (c < -1) c += 0x10000;` produces the `slt` + `mult` shape.
- A pointer taken after a loop recreates the `b` + `lbu` exit.
- `if (x == 0) v = 1.0f; else v = x * k;` keeps the reloads.
- `throw()` on a callee changes the delay-slot branch (`bnez` vs `bnel`).
- `*const` on stack-passed pointer parameters marks the argument reloads unchanging, so sched2 hoists them.
- `int idx = s[strlen(s) - 1] - '1';` as its own statement avoids folding.
- Literals bound to `const f32 &` create temporaries right to left.
- `(unsigned)(x - 1) < 2` gives `addiu` / `sltiu`.
- A duplicated tail in both arms lets sched2 order the arguments per arm before jump2 merges them.
- gcse PRE orders loop-hoisted addresses by the first set of each address pseudo.
- A POD `struct Iter { Entry *p; }` with inline `operator*` / `operator++` keeps the iterator in a stack slot. A plain pointer loses the slot.
- `operator!=(Entry *const &)` against an `end()` returning `Entry *` fixes a v0/v1 swap at the loop tail.
- A virtual prototype written float-first, `fn(this, f32, s32...)`, keeps the EABI registers but changes argument evaluation order.
- `s32 *p = &self->field;` declared inside the loop body is hoisted to the preheader and spilled; declared before the loop it is set before the guard.
- Identical tail calls in two switch cases add weighted references (shifting register allocation) while jump2 still merges the code.
- Flag bytes inside a `u64` overlapping the next field: `*(u64 *)&f` with two separate `&= ~mask` statements. Bitfields emit `sb`.

## 26. Online script event dispatch, func_001FADB0 (PR #90, mellotroniac-collab)

- Handlers that run in sequence and reuse one stack area: a `union` of per-handler frame structs, with a size assertion.
- Placement-new of a `Value[N]` array into frame storage recovers the register assignment that pointer arithmetic does not.
- Reusing an existing pointer local for a callback result, while taking the argument array directly from its frame, only works in combination: each change alone left the diff score unchanged.

## 27. Mid-size round (2026-12-02), func_003AB570 / 0049B850

- Which use of a shared variable comes last decides the scheduler's tie-break (the dying use is favoured). Moving the last use changes issue order and with it the float register assignments. This closed 003AB570 after a 600 s permuter run found nothing.
- Where an expression's first use sits can fix where its instructions land (a `nreg << 60` moved inside the first block that uses it placed the `dsll32`).
- Recomputing a cursor after the stores, or an inline helper around the tag write, does not keep a separate copy of the cursor.
## func_001FADB0 (3256 B, 2026-12-02): retail `addiu $s2,$sp,N; daddu $s6,$s2; jal f; daddu $a0,$s6`

- Pass: regmove `optimize_reg_copy_1`. For a copy `dst = src` where `src` does not die, it scans
  forward in the basic block; if `src` dies before `src` or `dst` is set again, every use of
  `src` in between becomes `dst`. That is how retail's call reads the copy (`$s6`) while the
  first pseudo (`$s2`) holds the address.
- Source that gives it: `target = &h; ph = target; f(target); ...; target = 0;` with `target` a
  function-scope scratch pointer reused later (here as the argument string's address in two blocks).
  The reset in the same basic block does two things. gcse records no copy whose source is set
  again in its block, so cprop leaves `ph` alone. And `target` dies at the call argument, which
  lets regmove fire. Life deletes the reset, so it leaves no code. The later reuses keep `target`
  live across calls (a saved register) and make it cse's class head, so cse1 leaves `f(target)`
  alone. Without the reset, cprop folds `ph` into `target` (811 instead of 813 instructions).
  Without the later reuse, combine merges the copy.
- Allocation: the extra reference from `a0 = ph` lifts `ph`'s priority above `hi(D_00645570)`;
  without it the two swap `$s6`/`$s7`.
- The same file also needed `func_002FA120` declared as returning `void *` (it fixes the v0/v1
  swaps in the string constructors), `new (pa) Value[2]` with `&args[1]` taken before the
  string conversion, and an `if / else if / else` chain for a constant chosen around a wait loop.
  A shared `msg = X` before the inner `if` makes gcse keep the constant's high half in a saved
  register.

### Two zero holders across an if/else: cse path TAKEN vs AROUND (func_0037FFB0, 2026-12-02)
- Symptom: retail keeps 0.0 in two registers (`mtc1 $zero,$fA` before a call, `mov.s $fB,$fA` after
  it); early compares read `$fB`, while the compare and `x = 0` inside an else arm read `$fA`.
- cse.c cse_end_of_basic_block follows a conditional jump as TAKEN when its label comes after a
  BARRIER (an else arm). That path invalidates nothing, so the class head is the same in both
  arms. Only an AROUND skip (a branch around a block with no barrier in front of the label) calls
  invalidate_skipped_block. For the else arm to fall back to `$fA`, the head holder `$fB` must be
  set inside that arm, before the use.
- Source that reproduced it: the holder is a zero-initialised local declared after the call
  (cse turns it into a copy of the earlier zero). Its last mention falls after the other zero's
  (so it becomes the head at the early compares) and before the arm's result variable's (so
  `holder = a + b; result = holder;` in the arm leaves `result` as head and combine folds the
  copy). 0037FFB0 went from 22 to 14 differing lines.
- regmove optimize_reg_copy_1 turns `t = load; a = t; b = t;` into `b = a` when `t` dies at
  `b = t` in the same block. That lets sched move `b`'s copy past a call. Setting `t` in both
  arms of a preceding if/else and copying `b = t` after the join puts a block end between the
  copies, so `b` keeps reading `t`.
  - Why the copy moves (haifa-sched.c): sched1 pins a use of a pseudo that crosses no call before
    the next call (`sched_before_next_call`, REG_N_CALLS_CROSSED == 0). `b = t` reads `t`, which
    crosses no call, so it stays before the call. After regmove `b = a` reads `a`, which lives
    across calls, so nothing pins it and the copy waits for `a`'s latency, past the call.
  - Knock-on in reload: once `t` dies at the first copy, its hard register (here `$f0`) is free at
    the next spilled load, and reload takes it. Retail's `$f1` there shows `t` was still live.
  - Stop conditions (regmove.c `optimize_reg_copy_1`, `perhaps_ends_bb_p`): the scan stops at a
    label, a jump, a new set of `t` or `a`, or a call (only with exceptions on or nonlocal gotos).
    Statement order inside the block does not matter; neither do chained forms (`a = b = t`). A
    later use of `t` only moves its death, and regmove rewrites that use too.
  - Seen in func_0037FFB0, open at 17/807. The arms form above stops the rewrite, but it loads
    `t` in the arms, so the copies issue before the call's argument load (retail loads `t` after
    the join). Loading `t` after the join brings the rewrite back.
  - Related cse1 swap (cse.c, end of cse_insn): for `(set REG0 REG1)` where REG0 is the class
    head, cse rewrites the pair `REG1 = load; REG0 = REG1` into `REG0 = load; REG1 = REG0`, but only
    when the copy immediately follows the insn that sets REG1. One statement between them keeps the
    source's direction (`b = load; other; a = b;`). That decides which of the two gcse cprop can fold.
- Reload picks reload registers round-robin (reload1.c allocate_reload_reg): the search starts
  after `last_spill_reg`, the spill register the previous reload took (integer ones count too),
  "to use all spill regs equally". A spilled pseudo loaded and stored right away
  (`lwc1 $fN; swc1 $fN,slot`) therefore takes `$f0` or `$f1` depending on the reloads before it,
  not on what is live. If retail and yours differ only in that register, look for one reload more
  or less earlier on: a spilled
  pseudo set straight from a load costs an output reload, while a copy from a register pseudo
  costs none. (func_0037FFB0: `panXBase = o->x` instead of `x = o->x; panXBase = x` moved fov's
  reload from `$f0` to `$f1`, as in retail.)
- (0037FFB0, cont.) `f32 roll = orbit.z; ...; f32 startRoll = roll;` lets gcse cprop rewrite the
  later `startRoll` compares and adds to `roll` ("COPY-PROP: Replacing reg S ... with reg R" in the
  .08.gcse dump). Retail keeps them on the copy (`lwc1 $f25; mov.s $f22,$f25`, compares on
  `$f22`). Reading the second value through a pointer cse1 cannot resolve (`startRoll = o->z`
  with `Vec4 *o = &orbit`) means the copy only appears in cse2, after gcse. Resets in the same
  block (`roll = startRoll;`) do nothing, because cse1 deletes them first.
- Two virtual calls in a row through one reused `VEntry *e` tie the second call's `fn` to the
  entry's register (`jalr $v0`); retail has the entry in `$v0` and `jalr $v1`. Separate locals
  (or a block for each call) give retail's form.
- Check a callee's return type against matched sources before chasing a `$v0`/`$v1` swap after
  the call: an `int` prototype for a `void` function (func_004A06F0) swapped the registers of the
  next two insns.
- **Two zero holders with separate final values** (func_0037FFB0, open): retail keeps a zero in
  Z (set before a call) and its copy H (after the call) while the later `dx`/`dy` live in other
  registers. Write Z as `f32 rest = 0.0f;` before the call, H as `f32 delta = rest;` after it,
  and give H a late dead store (`delta = 0.0f;` near the end): cse/cse2 compare REGNO_LAST_UID,
  so the dead store keeps H the class head for every `!= 0.0f` until H is reassigned, and flow
  deletes the store before allocation (H's life ends where retail's does). Without it, cse2 makes
  the zero pseudo it created for a later compare the head and copies H into it.
- **One C variable reused for unrelated values raises its global priority** (func_0037FFB0):
  retail `$f21` holds the 0.05 constant, the zoom input and then the X stick. A separate stick
  local (3 refs) is allocated late; reusing the zoom-input variable for it adds the refs
  (floor_log2(refs)*refs/len over the union) and lands it in `$f21` ahead of longer-lived values.
- **An argument pointer computed before the branches that decide another argument**
  (`char *panRamp = self + 0x1B0;` before `s32 panning = 0; if (x || y) panning = 1;`): retail's
  `addiu $a0` sits in the block before the tests; writing `self + 0x1B0` in the call puts it in
  the call block.

## 28. Near-miss round (2026-12-02), no new matches

- 00376638 (12 -> 2 of 302): moving the `fmt` declaration after the `func_00400BA0` call. Left: order of two argument copies before a `jal` (sched2 tie broken by insn order).
- 0023E740: sched1 shows retail's order needs the a1 copy not ready, or after a2; a plain call emits argument registers in order.
- cse1 starts a pass at a loop exit test and follows the jump back into the body when the body label has a single use, folding addresses through equivalences set at the test. A second use of the label, or something before it, would block this (00338088).
- 00338088: an `s32 n` inline parameter passed on to `pop(n)` lets cse reuse a saved register for a later `== 1` compare.

## 29. Quad aggregate initialization, func_00453A58

- With sched2 enabled, local-alloc's widened fake lifetimes can prevent reuse of a floating-point register even when the true lifetimes do not overlap.
- A single-level aggregate initializer emits a code-free memory CLOBBER in store_constructor. The BLK reference conservatively depends on earlier scalar stores; it consumes a sched1 issue slot, separating the sine's final use from the first corner's birth. Flattening the four Point subobjects into eight float fields leaves exactly one such CLOBBER and closes this 5/85 residual.
- Causal controls with the original compiler under GDB: one canonical BLK CLOBBER inserted before sched1 gives 85/85, two give 23/85 differences. These are diagnostic only; the submitted aggregate initialization matches without debugger intervention or changed flags. Nested aggregates emit multiple CLOBBERs and can move other allocations.

## 30. Fable near-miss round (2026-12-03): 00376638, 0023E740, 00411628

- A draft that calls the float-to-double libcall explicitly (as m2c shows it) misorders arguments. Pass the float straight to the varargs function (00376638).
- `path`/`name` initialised to 0 and read through an inline `text_of(Value *)` before the call gives retail's argument copy order (0023E740).
- A redundant store of a value already in the slot survives to sched1 and local-alloc and leaves no code; it takes an issue slot and delays the next load, which can equalise two pointer lifetimes. Here it is a plausible `fix(...); *t = 0.0f;` (00411628).
- A pre-call `T *p = array;` used after the call takes a sched1 ALU slot and leaves no code when it gets no register (003CA698, still 3/268).
- A hard-register first operand blocks local-alloc tying (`px = $1 + k4` against `px = pw + k4`).
- regmove rewrites `w2 = w + 16` into `w2 = t + 16` after `t = w` only if the destination is a different pseudo (read in regmove.c, 0049B850).
- Not adopted: 0052C640 and 00214D28 match the judge only through zero offsets such as `((v | M) - M)` and `(x & 1) >> 1` written to steer scheduling. No plausible source contains them, so they stay unmatched.
- The judge does not compare jump tables, so a MATCH can still send a case to the wrong body. The full build catches it ("differs from the original"): in 00376638 `case -1` is `goto done`, not part of `default`. Check that the function links before counting it.

## 31. Worker fU2 round (2026-12-03): 003D4C38 (8/291), 003CAAC8 (26/256), no new matches

- **sched1 flushes its memory lists every 33 references.** `sched_analyze_1` (haifa-sched.c): a store reached with
  `pending_lists_length > 32` (pending reads + writes of the block, in insn order before scheduling) becomes a
  barrier: it depends on every pending reference, and every later memory insn depends on it. Reading it in a listing:
  in a long straight-line block of stores, one cheap store (a constant or an already loaded value) that is NOT used
  as a filler right after the preceding load, but waits for the computed stores written before it in source order,
  while the stores after it float freely again. Count the block's memory reads and writes in source order: the 34th
  reference, if a store, is the barrier (a block copy counts 2). When the barrier sits N references earlier than in
  the draft with the same instructions, retail's RTL had N more memory references before it (loads cse did not merge
  that a later pass removed, or a different statement order). 003CAAC8: barrier is y's `w[7] = 0.6f`, the draft's is
  two stores later.
- **A `float` field set to `0.0f` is stored as `sw $zero`** when the constant is not shared into a hoisted FP
  register (one 0.0 per straight-line fill): no FP register appears, and as a float store it still makes the next
  float load through a pointer wait two clocks. An `int` field gives the same instruction but no dependence, so the
  first load is scheduled before it (003CAAC8: this alone orders the top of the block).
- **Stores to a union-typed stack object are alias set 0**: a later `lw` from an int array at a variable index depends
  on them with latency 2 (store unit), so they stay ahead of the address computation and other loads fill the gap.
  Two listings that differ only in "float store before or after the next int array load" = union or plain struct
  (003D4C38: `union Vec` for the two stack points and for the destination pair fixes 20 rows).
- **Hoisted-constant order names the inline helper.** loop.c emits the moved constant loads in order of first use, and
  a weight passed to an inline `lerp(a, b, t) { return a * (1.0f - t) + b * t; }` appears as `t`, then `1.0`, then the
  folded `1 - t`. A `1.0` load between two unrelated constants, and pairs such as 0.333/0.667 in "t first" order, mean
  the folded value came from such a helper; writing both products with literal weights gives another order. The folded
  constant with a short lifetime (`1.0f - 0.9f`, used once right after) is not hoisted (loop.c's
  `threshold * savings * lifetime >= insn_count` test) and stays in the body.
- Decimal literals are truncated, not rounded, by this compiler for these values: `0.4f` = 0x3ECCCCCC, `0.6f` =
  0x3F199999, `0.1f` = 0x3DCCCCCC, `0.333f` = 0x3EAA7EF9, `0.666f` = 0x3F2A7EF9; `1.0f - 0.9f` folds to 0x3DCCCCD0 and
  `1.0f - 0.666f` to 0x3EAB020E. Such "off by one ulp" constants are plain decimal source literals.
- Stack slots are not shared between named locals, nested-block locals, inline-function locals, constructor
  temporaries or by-value argument copies in any of 20 forms probed (each BLKmode object gets its own 0x40 slot). A
  listing that builds at slot N+1 and copies to slot N three times in a row (003CAAC8) is reproduced only by four
  named objects `a, b, c, d` with `fill(b); a = b; fill(c); b = c; fill(d); c = d;`.
- `x = px; if (...) r = x - w; else r = x + w; p.x = r;` loads once before the branch and keeps the result in its own
  register; writing `p.x - w` in both arms loads in each arm (reorg may still hoist one copy into the delay slot, which
  looks the same for the second of two such tests but changes local-alloc's spans).
- Open (003D4C38): `addr v0 / value v1` against `addr v1 / value v0` for `lw; andi; bnez` = whether the value+andi
  quantity spans 2 or 3 insns after sched1; retail has one more insn (the next FP load) between `lw` and `andi`.

## 32. Worker fU1 round (2026-12-03): matched 00501C68, 004C7478, 00508840; 00533790 left at 61/341

- Several lock guards sharing ONE stack slot (sp+0) = the guard object lives inside an inline method
  (`void clear() { Guard g(mutex); a = 0; b = 0; c = 0; }`) compiled under no-strict-aliasing. The strict compiler
  gives each inlined guard its own slot, addressed through a saved register.
- `addiu tmp,sN,K; sw tmp,slot` copies of `&self->member` set in several branches (gcse-PRE leftovers) = the member is
  reached through inline member wrappers (`self->list.add(n)`, `.remove()`, `.find()`, `.first()`): the wrapper's
  `this` pseudo is PRE'd and spilled. Passing `&self->list` straight to the extern gives `addiu a0,sN,K` at each call.
- `daddu v1,a0,zero` right after `lw a0`, one copy sign-tested (`bltz`) and the other used by `div` = an extra `long`
  copy of the int: `long lidx = idx; if (lidx >= 0) r = idx % n;`. The SI->DI extension is emitted as a plain move.
- Stack slots of spilled pseudos follow pseudo creation order: declare locals at first use to order the slots.
- Back branch testing `next` instead of `n` (`daddu s1,s2; bnel s2,...`) = `if (n) do { ...; n = next; } while (next);`.
  `for (...; n; n = next)` tests `n`.
- Stores in the first basic block are permuted by sched: three zero stores written a,b,c come out a,c,b; four stores
  written [204,A8,AC,A4] come out [AC,204,A8,A4]. Try permutations of the source order before anything else.
- `while (n-- != 0) { if (skip) { p++; continue; } ...; p++; }` (explicit increments) gives the increment in each
  continue-branch delay slot and `bnel` + first loop insn in the back-branch slot. `for (; n-- != 0; p++)` lets reorg
  put the increment into the back-branch slot (plain `bne`).
- `addiu v0,sp,N; daddu aK,v0` at every use of a local struct's address (never CSE'd into a saved register) =
  function-scope pointer variable `Entry *e1 = &e1s;`: the invariant pseudo stays unallocated and reload
  rematerialises it at each use. Direct `&local` gives `addiu aK,sp,N`.
- `best = -1;` written AFTER `n1 = -1; n2 = -1;` keeps a separate `addiu v0,zero,-1` for the stores; written before
  them, cse reuses best's register for the stores.
- Per-arm `sll v0,X,16` joined by one `sra`, with `lh` loads = one conditional expression assigned to a short:
  `score = best + (c1 ? 0 : (c2 ? e->hC : e->h8));`. if/else assignments give `lhu` and a different shape.
- One function-scope variable used in every arm (e.g. `u16 tag`) gets one saved register; block-scoped copies get
  temporaries.
- A store sitting in a `beqz` delay slot after the load that feeds the test (`lw flags; andi; beqz; sw`) under
  no-strict-aliasing = the tested bit was read into a block-scoped local BEFORE the store
  (`int has = p->flags & 2; blk->id = 1; if (has)`), with a second local `flags = p->flags` kept in a register across
  later stores. const pointer, `*const` parameter, const member and bitfield do not produce it (C or C++).
- Block copies: `struct { int d[25]; }` assignment = `lw/sw` tail with a runtime `& 7` alignment check;
  `struct { char d[100]; }` = `lwl/lwr` tail. 7/9-byte `ldl/lwl` copies from rodata = `strcpy(dst, "literal")`.
  `D[cnt++] = x` reuses the loaded count.
- A label that follows a barrier (`b`, `jr`) is aligned to 8 bytes, so a stray `nop` between two arms of an if/else
  chain moves when the code before it is one instruction too long or short. Fix the length first; the nop is not a
  source difference.
- An IGNORED non-void result still shapes local-alloc. `lw v1,D; lw v0,off(v1); jalr v0` (table in v1, function in
  v0) followed by the next test using v1 (`lw v1,..; beqz v1`) = the callee is declared returning `int` and the result
  is dropped. Declared `void`, the table goes to v0 and the function to v1, and the following test uses v0. Same for a
  direct `jal` followed by `lw v1,local; sltiu v1,...`.
- Deciding the aliasing mode from load/store order: under no-strict-aliasing a load through one pointer never moves
  above a store through another, so `lw A; lw B; sw A'; sw B'` needs source temporaries. Under the strict compiler it
  needs only DIFFERENT FIELD TYPES (function pointer against int, enum against int): sched1 floats loads up to the
  last same-typed store, in pairs because of the load latency. A union member store (alias set 0) pins a later load
  of any type. Typing the fields (callbacks as function pointers) took 00533790 from 322/353 to 61/341.
- Open (00533790, draft `build/swarm/fU1/strict61.c`): stores stay in source order while loads float in pairs
  (`sw 15C; lw B4; lw sock; sw 104; sw 160; lw B8; lw d34; sw 134; sw 148; sw 138; ...`). A grid over field types
  (int / `void *` / enum / same or distinct function-pointer types) stays at 60; the Event fill
  (`li 3; lw arg; li 1; sw f8; sw fC; sw f10; sw f0; sw f4; lw notify; jalr`) resists all 24 store permutations.

## 33. Worker fU3 round (2026-12-03), library lane: matched 00564C10, 005666E0, 0057A680

- `lhu` + `sll 16` + `sra 16` left unfolded on every value of a group (instead of `lh`) = the load and the sign
  extension could not be combined: a store or call lies between them, or the pseudo is used in more than one block.
  Source that gives it: a `u16` array element read as `(s16)items[k]` and passed (twice) to small static inline
  helpers that modify their `int` parameter in place and return early
  (`static inline int below(int n) { n = 0x7F - n; if (n < 0) return 0; return n; }`). The early return keeps the
  clamp a branch until the post-combine `ce` pass, so the values are multi-block pseudos: `sra` into a fresh
  register plus a `daddu` copy, as in the original (00564C10).
- Compare order `beq x,1 / beqz x / slti x,6` with one shared tail = a `switch` with fallthrough
  (`case 2: case 3: case 4: case 5: {...} case 1: {...}`), not a flag or `do {} while (0)`. `beql` where an
  `if (t < 4 && t != 0)` gives `beqz` + a fallthrough delay slot = `switch (t) { case 1: case 2: case 3: ... }`.
- `x.flags &= p->flags` with v0/v1 swapped against the original: pass the loaded value through an `int`
  (`int f = p->flags; x.flags &= f;` or a static inline taking an `int` parameter).
- `or s1,v0,s1` kept immediately after a `jal`, not sunk into the following stores = its basic block ends there:
  the code after it is entered through a label from another arm (`goto steering;` from a later `case`). Duplicated
  bodies (cross-jumping) and `do {} while (0)` do not reproduce it. `buttons = f() | buttons;` against
  `buttons |= f();` picks the operand order of the `or` (005666E0).
- `do {} while (0)` as a substitute for `break`/`goto` is not neutral: the loop notes stop strength reduction of the
  inner loops it encloses.
- A constant in an odd register far from its use (`li t0,1` in the delay slot of an unrelated `bnez flag`, used only
  by `beq type,t0` two branches later, while the neighbouring case constants are plain `li v0,2` / `li v0,3` at their
  compares) = a source variable holding that constant earlier in the same extended block, whose own use vanished:
  `bool resolved = true; if (!resolved) continue;`. The dead test is folded, but CSE has already made the older
  register the canonical holder of `1` and the switch reuses it; the register lives across the preceding
  computation (hence t0) and reshuffles that block's v0/v1/a0-a3 layout and the order of the loads around it.
  What does NOT give it: comparing the flag itself with the constant (`fresh != true` gives `beq flag,t0` and the
  switch compares against the flag), an unused or `(void)`-used local (never expanded), an empty `if`,
  `do {} while (0)`, reading the flag through a reference or volatile (0057A680).
- Pointer-to-member constants: `ldl/ldr` from rodata + `sdl/sdr` to the stack, then `lh idx; bltz idx` and
  `ld -8(vtbl + idx*8); dsra32` = `(self->*apply)(a, b)` with `apply = &Class::method`. Non-virtual targets that
  are plain `func_ADDR` symbols can be declared inside the class with an asm label
  (`void add32(int, int) asm("func_0057A5D0");`); the judge then checks the 8-byte constants against the
  original rodata.
- A static library function can already be matched inside a libmatch source group: 005BD2C0 (`throw_helper`) is the
  last body of the 005BCF00 group (`old_find_exception_handler.c`, 467 instructions). The queue still lists it
  because the static has no `func_` symbol; check `config/libs/*_symbols.txt` and the group source before working
  on an address inside a `source_groups` range.

## 34. Worker fU1 round 2 (2026-12-03): matched 00533CE8, 0053CE50, 00508F90; 00533790 at 12/341, 004BDF68 at 13/275, 00514D90 structure only

- **Read the solved siblings first.** The "Solved example" blocks of `swarm.py prompt` are usually the same
  source file: 00533CE8 and 00533790 use the struct types of func_005341C0, 00508F90 is func_00508840 with other
  globals, 0053CE50 is the twin of func_0053D450. Copy the types, do not re-derive them.
- **Function-pointer typedefs are alias sets.** Under the strict compiler a field declared `void (*cb)(Event *)`
  and one declared through `typedef void (*EventCb)(Event *)` get different alias sets, and loads float past
  stores between them. Use the one typedef everywhere (00533790: 61 -> 12 with real types and typedefs).
- **Which compiler: a load hoisted above stores of the same C type decides it.** 00508F90: retail reads
  `D_0064A26C` (unsigned) before three `blk->x = 0` int stores. The no-strict-aliasing compiler cannot move that
  load (12 off, and a local `n = D_...` copy changes the allocation); the default strict compiler gives it at once.
  The sibling 00508840 is a no-strict-aliasing match, so siblings do not share the marker reliably: try both.
- **A load that stays before a store of another type = the stored field has the load's type.** 00508F90 kept
  `lw err` between `sw zero,addr` and `sw zero,res.list` only with `Result.list` typed `int` (a pointer-typed
  field has another alias set and sched1 puts the store first). Statement and declaration order did nothing.
- **An argument register that already holds the right value is the argument.** `jal f; nop` with `$a1` holding a
  global loaded for the compare just before: the call is `f(&list, capacity)`, not `f(&list, p->index + 1)`.
- **Statement order is a search space under strict aliasing.** Stack and field stores keep source order on sched
  ties, but saved-register choice and load pairing follow the exact statement order; brute-force permutation of a
  fill block (5 s per judge run) found the retail order three times in 00533790/00533CE8.
- **Flag locals: declaration-with-initialiser order picks the saved registers and the spilled one**; the emitted
  init order is not the source order (0053CE50: `client, udp, port, ext`).
- `cond1 && cond2` in one `if` with a single `else` (local `Conn *c = self->conn`) gives `bne ..; daddu a1,a0` with
  the copy in the slot; nested ifs with duplicated else bodies coalesce the copy away.
- `if (err == 0) { ...; return err; }` returns `daddu v0,zero,zero`; an if/else falling into the common
  `return err` gives `daddu v0,s3`. `out->err = 3; err = 1; out->x0 = err;` (variable assigned after the first
  store) gives `li v0,3` before `li s2,1`.
- A value in `$a0` from `lw a0,0x40(v1)` in each arm with a joined `addiu s1,a0,N` = the add written in each arm
  (`p = tbl->e[i].p + N;` twice, cross-jumped), not a shared `base` variable. A second assignment to the same
  variable makes a call result a real variable (`daddu a0,v0`).
- **C++ vs C for `&local` call arguments (004BDF68, open).** g++ 2.96 builds the whole function as trees first, so
  an address-taken local is in the stack before any RTL: `&name` expands to a pseudo `fp+N`, gcse shares it
  between two calls and reload rematerialises it through `$v0` (`addiu v0,sp,N; daddu t0,v0`, +4 instructions).
  The C front end expands statement by statement and passes `(addressof)` straight into the argument register
  (`addiu t0,sp,N`). But the same function needs its callees nothrow (three plain `beqz`/`blez` where C without
  the mark gives `beql`/`blezl`, section 8c), which only `throw()` in C++ provides for declared-only callees.
  Both at once need the callee bodies in the file; no single-function source reached it. Do not retry 004BDF68
  without a way to mark C callees nothrow or to keep g++ from sharing the address pseudo.
- **Packet readers with unaligned block moves (00514D90, open).** Every `H2`/`W4`/`B16`/`B20`/`B100` struct
  assignment is a `movstrsi_internal` with four scratch registers that reload hands out round-robin, so one
  different reload early in the function shifts the scratch register of every later copy: a 225-instruction diff
  can be a single cause. Count the rotation (print the `lwl`/`ldl` registers of both sides), do not read the diff
  line by line. Retail there has `li v0,2` (the first `case` constant) as the first body instruction and the id
  copy on `$v1/$a0`; `int n = 2; ... p += n;` plus a `do { } while (0)` header block reproduces the first 17
  instructions but not the rest. Byte-wise copies give `lbu`, packed-int copies to a stack slot give `sw`: both
  wrong, retail's `lb`/`swl` come from block moves.

## 35. Worker fV2 round (2026-12-03), library lane: matched 005570E0 (1608 B, soft-double loop)

Read the loop pass's own log (`tools/rtl_dumps.py FILE --as ADDR`, then the `.loop` dump: "giv at N combined
with giv at M", "reduced to", "not worth while, A vs B", "Reversed loop") before guessing at strength-reduction
residuals: every difference below was read there, and none of them needed a pointer or volatile hack.

- **Which base register an array address gets is decided by the field offset mod 16.** For `p->f[i]` with a
  variable index, expand forms `(p + (offset mod 16)) + (i*size + offset - offset mod 16)` (DECL_OFFSET_ALIGN
  is 128 bits on the EE), so a field at 0x88 goes through an invariant `p+8` and one at 0x90 through `p`
  (or `p+16` for a member at +8 of an element whose array starts at +8). Loop's `combine_givs` only merges
  givs whose bases are the same pseudo, so **rows of `struct Vec3 {double x,y,z} a[6]` give two pointer
  families (x and z together, y alone), where `double a[6][3]` gives one**. Retail keeping two induction
  pointers 8 bytes apart for one table (`-0x90(fp)` and `-0x90(v1)`) is this: write the element as a struct.
- **An unreduced `addu v0,idx8,base; sd v, K(v0)` next to reduced pointers** is a store whose giv stood alone:
  one DEST_ADDR giv has benefit 4, lifetime 1 (4*1*33 = 132 against the loop's insn count), not worth reducing,
  while two combined ones are. In a then/else pair of stores to the same element both combine and both are
  reduced, unless the then-store's address giv "cannot derive": a CODE_LABEL between the address computation
  and the store of a conditionally executed assignment sets `cant_derive`. The label comes from an inline
  conditional in the right-hand side that is not a call: **builtin `fabs(x)` on soft doubles** (ABS_EXPR
  expands to move, `dpcmp`, `bgez`, `0 - x`). A `static inline` abs function does not do it (calls are
  pre-expanded before the lhs address), a ternary does not either (fold distributes the outer `- 50.0` into
  both arms and duplicates the store). Once that store stays unreduced, `i` is still used, so the loop is no
  longer reversed to a count-down and the invariant `p+8` survives: three retail features from one source fact.
- **Soft-double code: reading the shapes.** `daddu a0,zero; jal dpsub` is unary minus (0 - x). Constants come
  as `ori; dsll32` when the upper 16 bits suffice (decode `ori K; dsll32 n` as `K << (32+n)` truncated to 64
  bits: `0xFF80 << 46` is +0.5, not -0.5) and from .rodata otherwise; .rodata doubles with a zero low word and
  29 zero bits are float-precision values: write them as hex doubles (`0x1.22f368p+9`).
- **A value copied to a callee-saved register just to be squared** (`daddu s5,v0; daddu a0,s5; jal dpmul;
  daddu a1,a0`) is one source variable reused later for something that does live across calls (here `t` for
  the three coordinate differences and then for the average). Separate variables put it straight in `$a0`.
- **Spill slot order = pseudo number order** (reload's `alter_reg` loop): parameters first (0x50, 0x54 after
  a 0x48-byte local array), then locals in declaration order, then loop's new pointers. A frame that shows
  `this` and another argument between an array and three doubles means the doubles are scalar locals, not a
  second array.

## 36. Worker fV1 round (2026-12-03): matched 004BD4A8; 004C4218 at 18/259, 0049BE10 at 36/178

- **A recorded match whose source is gone is a recipe, not a loss.** 004BD4A8's wB3 draft had been deleted; the
  diary line plus the solved siblings (004BC978 types and `ENT` macro) rebuilt it in three judge runs. New detail:
  the empty-slot test is written `(p[0] | p[1]) == 0` (a bare `or`), not through the `get16` inline (`sll 8; or`);
  `int` count/first/last/j (u16 locals add `andi` and turn `slt` into `sltu`).
- **cse1 reuses a value across skipped if-blocks by value, not by register.** On the path "around b, around c, into
  d" a second `x | C` in block d is replaced by block 1's result even when written with another variable holding
  the same value. Retail recomputing `or v0,t3,a2` in a later block, with the operand held in a copy
  (`sra a0,v0,2; daddu t3,a0`), = the source assigns ONE function-scope variable in several blocks
  (`q = (r*3) >> 2; ... if (c) { q = r >> 2; ... } if (d) { q = (r*3) >> 2; ... }`): the skipped block's set
  invalidates q, cse1 cannot reuse, gcse (one pass, one expression level) PREs only the `sra` into a new register
  and leaves the copy, and the `or` above it stays in each block (0049BE10: 127 -> 36).
- **The copy left by that PRE is not tied** (both registers are multi-block pseudos, so local-alloc never sees
  them); regmove then rewrites the later use in the first block to the copy. A `daddu rX,rY` right after the
  instruction that computes rY, with rX used from there on, is this pattern, not a `long` conversion.
- **Masks on a byte-assembled word survive only where their constants are shared.** `GET32(p)` with
  `& 0xff000000` / `& 0xff0000` masks: the first use in the function folds the masks away (combine sees the
  constants), but the hoisted `lui 0xFF00` / `lui 0xFF` stay at the top for the later uses. An unmasked first
  read with masked later reads and both `lui` in the prologue = the same masked macro everywhere (004C4218).
- **Slot offsets added as separate index registers** (`addiu a0,t0,0x10; addiu t3,t0,0x20`, every store at
  `0..0xC(base+idx)`) = `int o1 = i * 0x2C + 0x10;` locals added to `(char *)root->s`; a `u32` sum inside one
  macro folds the constant into the displacement.
- A shared fail block in the middle of a function (`lui; b; ori`) reached by several tests = one `if` with
  `||` and comma expressions (`length < 12 || (n = ..., n < 7) || (n -= 6, q == 0) || ...`); separate
  `if (...) return E;` lines each put `ori` in their own delay slot.
- `count * 4 + (int)q + 0x24` gives `addu v0,v0,s5` (index first); pointer forms give `addu v0,s5,v0`.
- `s->weight += x - 2` is refolded to `(weight + x) - 2`; `int w = x - 2; s->weight += w;` keeps `addiu -2` first.
- Read order of byte-assembled locals is a search space: 120 orders of five `RAW32` reads ranged 18..135.
- Open (004C4218, `build/swarm/fV1/004c4218.cpp`): `addu a1,a0,t3; lw v1,4(a1); daddu a0,a1; ...; sw v0,0(a0)`.
  Sixteen source forms give `addu a0,a0,t3` with no copy; by the rule above the store base is probably a
  multi-block variable, but duplicating the store into both `kind` arms is worse (46).
- Open (0049BE10, `build/swarm/fV1/0049be10.cpp`): constant 0x30000000 and `r << 16` take each other's
  register (a2/t0), and blocks b/c compute w1 before w0.

## 37. Worker fW2 round (2026-12-03): matched 00525390; 0052B6A0 at 2/267

- **Which locals live in memory, and in what order (C front end).** `put_var_into_stack` uses the lazy
  `ADDRESSOF` form only when the variable's mode equals its promoted mode. So in C:
  - a `u16`/`short`/`char` local (promoted to SImode) goes to the stack AT ONCE, at the first textual `&x`, in
    first-`&` order, 2-byte aligned (`((u8 *)&a)[0] = p[0]` gives `sb; sb; lhu; andi; sh` on the slot);
  - an `int`/pointer local whose address is taken gets its slot later, at `purge_addressof` (after all the
    promoted ones), only if the address really is needed;
  - a `union { u16 s; u8 b[2]; }` local is HImode but NOT promoted: it stays a register and `u.b[0] = x` becomes
    `lhu; andi 0xFF00; or; sh` bit inserts once it is forced to memory;
  - any BLKmode local (a struct of u16 fields, even 8 bytes) is 16-byte aligned on the stack;
  - a plain flag kept on the stack with `sw zero` at entry and `lw` at each use can simply be the pseudo that
    lost the last callee-saved register (spill slots come after the locals).
  Retail's `sp+8 ext, +A a, +C k, +E e, +10 size1, +12 h, +14 size2, +18 slot, +1C raw, +20 extra` in 0052B6A0 is
  exactly that: seven address-taken `u16` in first-use order, two SImode addressable locals, one spill.
  `volatile` gives the same layout but kills the `daddu a0,v0; beqz a0; sw v0,slot` forwarding. C++ (trees
  first) puts every address-taken local on the stack in declaration order, but copies a by-value
  `struct { int a, b; }` argument through `ldl/sdl` temporaries; C passes it with one `ld` from its home.
- **A local load hoisted above a store to a stack scalar = the load is a struct member through a pointer.**
  `lhu k; lhu 0(s1); andi; andi; beqz; sh k`: alias.c's fixed-scalar-against-varying-struct rule says a scalar
  at a fixed address never conflicts with `p->field`, under any aliasing mode. `msg[0]` with `u16 *msg` keeps
  the order `lhu; andi; sh; lhu`; `msg->flags` lets sched1 float the load (0052B6A0: 26 -> 21).
- **A stray register copy of a pointer computed before a loop (`addu s0,s1,s3; daddu s2,s0`) = gcse PRE.**
  Source computes the same expression twice: `first = (u8 *)msg + pos;` before the loop and
  `p = (u8 *)msg + pos;` as the FIRST statement of the `while` body. PRE moves the loop's copy to the back edge
  (`bnez; addu s0,s1,s3` in the delay slot) and leaves `first = T` as an untied copy. Writing `first = p` or
  `p = first` gets copy-propagated away and loses the register (and here the tenth pseudo, so a spill too).
- **Unaligned 4-byte read into an int that is later passed by value**: `int raw; __builtin_memcpy(&raw, q, 4);`
  gives `lwl/lwr/swl/swr` with the slot assigned at purge time (after other SImode addressable locals). A union
  with a `char[4]` struct member gets its slot earlier and changes the frame order.
- **`ori s5,K` before a call and `bnez v0,ret; daddu v0,s5` after it** = `status = K; if (call()) break;` with the
  loop followed by `return status`. `return status` right there is constant-propagated (`ori v0,K`) and the
  assignment dies.
- **Global-alloc order of two callee-saved variables is refs weighted by loop depth over live length**: one
  `return status` inside the loop counts double. `if (status) goto done; } done: return status;` against
  `if (status) return status; } return status;` emit the same instructions but swap `status` and the context
  pointer between s4/s5 (0052B6A0: 21 -> 2). `if (status) break;` changes the loop shape instead.
- `if (a == 0) { r = f(); if (r) return r; } else more = 1;` gives `bnel a,join; li more,1` then the call with
  `beqz v0,join; nop; b ret`; the arms the other way round give `beqz` + `b join`.
- An ignored `int` result again: `lhu v1; andi v1,v1,K; beqz v1` right after a call whose result is unused =
  the callee returns `int` (v0 is still the dead result's register); `void` gives v0.
- **Local-alloc: a store's constant against the slot address (00525390).** `li v1,8; addu a0,s1,v0; sw v1,4(a0)`
  (constant in the lower register) = the length is a function-scope variable, `int len = sizeof(h);`, used for
  `total + len`, `.size = len`, `total += len`. A literal 8 gives `li a0,8; addu v1,...`. Nothing else in the
  block moved it (statement order, index local, pointer local, inline `add()` member: 4/174 each).
- `i = 0; if (o->count) do { ...; i++; } while (i < o->count);` gives `daddu n,0; beqz; daddu i,0`; the `for`
  form initialises `i` first. A local `Entry *entries = o->entries;` before `c2 = chan * 2;` puts the `lw` first
  in the pair of loads (statement order is the load order here).
- Open (0052B6A0, `build/swarm/fW2/0052b6a0_best.c`): `if (slot == 0)` after the `& 0x8000` test loads the
  stack variable into `a2` in retail (`lw a2,0x18(sp); bnel a2`), a block-local pseudo (v0) in every draft. It
  looks like a reload register or an `a2` copy preference: a temp `s = slot` shared with the `C300`/`C640`
  argument is either merged away or spilled to its own slot (+4 instructions); arm order and `!slot` do nothing.

## 38. Worker fW1 round (2026-12-03), near-miss lane: no new matches; one class closed as not C, 00565EF8 60 -> 39

- **`sdr; sdl` / `swr; swl` to an aligned `$sp` slot is assembly text, not compiler output.** The compiler's
  `movdi_usd` / `movsi_usw` patterns (mips.md) print plain `sd` / `sw` whenever the address is `$sp` or `$fp` plus
  a multiple of 8 / 4, and its block moves print `sdl` before `sdr`. The reversed order is the later assembler's
  expansion of a literal `usd` / `usw`. Exactly ten functions have it on the stack, always
  `qmfc2.ni $v0,$vfN; pcpyud $v1,$v0,$v0; usd $v0,N($sp); usw $v1,N+8($sp)`, and all ten are unmatched: 003905B0,
  00390980, 003B8530, 003B8EA0, 003D51B0, 003E2710, 003E8790, 0044DCC0, 004522D8, 0049E2D8. The original stored
  the VU0 register through an inline-asm macro with a memory operand; through a pointer in a register the same
  macro is indistinguishable from the C packed store (twin 00390660 matches in C). 21 C forms of the local
  (inline helper with pointer or reference parameter, union / packed / array / `char[12]` locals, integer pointer
  casts, volatile, pointer variable, the local owned by an inline or a constructor) all give `sd`. These stay open
  under asm_policy (the store would be asm statements 3 and 4); do not spend C attempts on them.
- **sched1's register-pressure tie-break reads the death notes of the source order.** `INSN_REG_WEIGHT` is
  computed before scheduling, so an argument copy `$f13 = v` written after five stores of `v` carries v's
  REG_DEAD note (weight +1 - 1 = 0) and ties with the stores; the next tie-break is the dependents count, and the
  copy (the other argument copies and the calls depend on it) wins and is hoisted. `v` then overlaps `$f13` and
  cannot take it (0039A480: `lwc1 $f0` + `mov.s $f13,$f0` against retail's `lwc1 $f13`). Retail's stores read
  the hard register, which only regmove's `optimize_reg_copy_1` produces, and only when the copy precedes the
  stores in the insn stream before sched1. Read `-fsched-verbose=5` (prio, cost, dependents per insn) before
  trying statement orders: `build/swarm/fW1/dumps.py SRC OUTDIR` keeps all dumps with that trace on Windows
  (`tools/schedtrace.py` only runs under Linux, its shell command uses `$HOME`).
- **Equal-priority loads: memory dependents decide, then the unit.** A load through a pointer that later stores
  may alias collects those stores as dependents and is issued before stack loads of the same priority
  (00423DD8: `in[0]`, `in[1]` before the sine/cosine slots). With an issue rate of 2 and one memory unit, a
  low-priority address add fills the free ALU slot beside the second load, so it lands between the loads in
  local-alloc's numbering and lengthens every quantity born before it. Write the quantity spans down
  (refs / span, span counted on the sched1 order) before sweeping: there the four orders that keep `c` before `s`
  all break one inequality, which 106 source forms confirmed.
- **A pointer with no base keeps a reload in a loop arm.** A slot pointer assigned back into the parameter
  variable (`o = (Obj *)&o->slots[idx]`), or computed from an `int` handle, has no REG_BASE_VALUE, so a stack
  store in the loop kills the `p->len` expression in gcse and PRE re-inserts the load at the end of the arm
  (`lw` only on the path that stored). With a single-set pointer derived from a pointer parameter the store is
  known not to alias, the load is fully redundant and loop.c hoists it. Sony's gcse prints an `LDST list` and kills
  loads by `true_dependence`, not by the snapshot's any-store-in-block rule (00565EF8: 56 -> 39).
- **Local slots are 16-byte aligned per object in declaration order** (C++): `u8 buf[32]; Res r; int idx;` gives
  0x00 / 0x20 / 0x30 and the by-value return copy 0x40; a buffer at `$sp+0` needs no saved register for its
  address (`daddu a1,sp,zero`). A struct of four `u16` returned in `$v0` is copied to a temp and assembled with
  four `lhu` + mask + `or` steps (expand_return on a BLKmode value): that tail is the return type, not source.
- Open (00565EF8, `build/swarm/fW1/00565ef8_best39.cpp`): retail reads `sl->len` before the stores to the result
  (ahead of the loop and in the arm: `lhu; lw len; or; sh`) and still reloads it per stored iteration: free in
  sched, killed in gcse. In alias.c only `fixed_scalar_and_varying_struct_p` separates the two (sched passes
  `rtx_varies_p`, gcse `rtx_addr_varies_p`): strict aliasing, the result store flagged scalar (`mem/f`) and `len`
  alias-compatible with it. 150 variants did not produce a `mem/f` half-word store inside the 8-byte result.

## 39. Worker fX1 round (2026-12-03): matched 003A7AB8 (2008 B); 00175920 at 2/374, structure solved

- **Class neighbours beat byte similarity.** 003A7AB8 (RaceSimplePanel setLocation) shares no long instruction
  runs with its solved siblings (RaceOnboardPanel / RacePriusPanel setLocation), yet their header, compiler
  marker (no-strict-aliasing) and statement style made the kept m2c draft match in two judge runs. For a named
  method, grep `src/` for the other classes' method of the same name and for the callees before anything else.
- **m2c address temporaries are not variables.** In a layout function of call triples
  (`setLocation(obj, x, y); setSize(obj, w, h); setAlignment(obj, a, b);`) every `temp_sN = arg0 + K` and
  `temp = right - 0x1A` of the draft is cse output: write `arg0 + K` and the coordinate expression at each
  call and let cse, the allocator and sched place them (149 -> 0 of 501 with one more rule below).
- **`addiu a3,s6,K; lw v0,0(a3); ...; sw v0,0(a3)`** (an address kept in a register for one read-modify-write,
  not folded into the offsets) = the field is reached through a block-local pointer:
  `{ s32 *p = (s32 *)(arg0 + 0x290); *p &= ~0xFF; }`. `FIELD(arg0, 0x290) &= ~0xFF` folds to `lw/sw 0x290(s6)`.
- **`lui v1,HI; addiu v0,v1,LO` (high part and address in different registers) for a constant address stored
  once** = the high part is a pseudo shared across blocks that got no register, re-emitted by reload into the
  next free register. The source that gives it: the same symbol stored earlier in a store that flow deletes as
  dead. Typical C++: constructor writes the base vtable then the derived one (`pc->vtbl = BaseVt;
  pc->vtbl = DerivedVt;`, only the second `sw` survives), destructor resets the base vtable in every exit
  path. gcse makes the later `(high BaseVt)` reuse the first one, flow (mem_set_list) deletes the overwritten
  store, the hi pseudo crosses calls with all saved registers taken and stays unallocated. Tried and NOT
  giving it: a temp or function-wide variable for the address, inline destructor, a doubled store at the
  tail, `Sym + 0x20` spellings, symbol type shapes (00175920).
- **All nine saved registers in use = function-scope pointer locals stop getting registers.** `Cb *pc = &c;`
  then shows as `sw v0,0x20(sp)` for `pc->vtbl = ...` (reload substitutes the equivalent address) and as
  `addiu v0,sp,0x20; daddu a3,v0` where it is passed. The sibling with one saved register free keeps the same
  source in `$s5` (001756A0 against 00175920): do not change the source, count the saved registers.
- **Ignored `int` results, three more sightings** (section 32): `jal ctor; lw v1,0(fp)` (next load in v1),
  `jal f; li v1,1; beq s0,v1` (switch constant in v1) and `jal dtor; lui v1` each needed the preceding callee
  declared `int`. With the shared-hi rule above the destructor goes back to `void`.
- **An early-exit arm that ends in the function's cleanup shows as `b` into the middle of the main arm's
  tail** (here onto `jal dtor` with only `daddu a0,sN` in the slot). Write the cleanup twice (`...; return;`
  in the arm); one shared tail gives `jal; li; b` in the arm instead. A phi pointer (`del = pa` in both arms,
  one call) compiles to the same code.
- `default: ok = 0;` in a switch whose other cases leave `ok` alone is what puts `daddu s7,zero,zero` in the
  delay slot of both default branches although `ok` was initialised to 0 above.
- **Global-alloc order is priority, then pseudo number; one insn of live length flips it.** Two pseudos with
  the same reference count take saved registers in the order of `floor(log2(refs)) * refs * 10000 / length`
  (`tools/alloc_table.py ADDR FILE`, column `pri`). 00175920 with the constructor rule: `arg0` 7 refs / 261
  insns (536) against the main arm's array pointer 7 / 260 (538) = `$s5`/`$s6` swapped in 20 rows and nothing
  else wrong. Insns that leave no code still count (unallocated pointer definitions, the shared hi, no-op
  copies, `(use (const_int 0))` after a call that ends an `if` body). Open: one such insn less in block 1 or
  the else arm, or one more between the last `*arg0 = nv` and the array destructor
  (`build/swarm/fX1/y2.cpp`; `li4.cpp` is the 2/374 draft without the constructor rule).

## 40. Worker fX2 round (2026-12-03), unit_00494578 network senders: no match; 00530630 at 3/308, 005303F0 structure solved, 0052B6A0 still 2/267

Drafts: `build/swarm/fX2/00530630_best.cpp` (C++ exceptions-as2004), `build/swarm/fX2/005303f0_best.c`
(C, as2004g). Rules that moved rows (each checked with the judge):

- **Frame slots of C++ locals follow declaration order** when all are declared at function scope; a BLK
  struct takes a 16-byte-rounded, 16-aligned slot. `struct {int a,b;} __attribute__((aligned(8)))` is DImode:
  `x = T()` zeroes it with one `sd zero`. A plain (BLK) pair needs `*(long*)&tmp = 0` for the same `sd zero`.
- **Two `lhu` of the same stack u16 around a compare** (`lhu v1; sltu; beqz; lhu v0; subu`) = the clamp
  variable is `unsigned short n` (`n = 8; if (len < 8U) n = len;`): shorten_compare makes a HImode compare
  whose load does not CSE with the later zero-extended load. `int`/`unsigned n` gives one load.
- **`addiu sN,sp,K` hoisted into a saved register + `ldl/ldr K(sN)`** = the local is used through a pointer
  local (`Id *hp = &h; f(hp); x = *hp;`), not `&h` twice.
- **`beql` to the return right after a call in only one arm** = the null check lives in that arm only
  (`else { ...; conn = get(0); if (conn == 0) return ...; }`), not after the join.
- **Two stores in swapped order** (`sw` of the constant before the loaded value): load into a local first
  (`int ga = G->a; src.a = 1; src.b = ga;`).
- **Declaring an ignored callee `int` instead of `void`** shifts the next temp from v0 to v1.
- **`ld a0,K(sp); lw v0,off(v1); jalr v0` with the 8-byte id never spilled to a temp** = `struct {int a,b}`
  passed BY VALUE from C (as2004g). The same in C++ adds a 0x20 temp to the frame. 005303F0 uses it for
  both the vtable `bad(key)` call and `func_00531F40(0, key, ...)`.
- **Loaded `r->id` / `r->arg` shared between global stores and the next call's arg registers** = the call
  passes the globals just stored (`open(&key, api, Hook.data, Hook.id)`); cse forwards the stored regs.
  Passing `r->arg, r->id` again reloads.
- **A vtable fn-pointer load that stays after preceding int stores** = the slot has the stores' alias set:
  declare it `int open;` and cast at the call. A real function-pointer field (own alias set) lets sched1
  hoist the load above the stores.
- `addu s1,v1,s1` (operands swapped) = `p = r->len + p`.
- Open, 00530630 tail: retail `andi v1; sh v1,0(fp); daddu t0,v1; ldr/ldl a1` (total not tied to t0). The
  unaligned U64 field load is `unspec [mem:BLK alias 0]` (movdi_uld), so it always depends on the `sh` and
  sched puts the store last; a typed `*(U64*)p` load gives retail's order but `ld`. Not tried: the whole
  function as C with the id passed as a by-value pair (as in 005303F0).
- Open, 005303F0 vcall block: retail loads call, id, api, arg in one group, then the three stores in source
  order, then the fn pointer, `a0 = &key` in the delay slot. Pointer-typed hook or request fields let the
  loads float but reverse the stores and swap s1/s2; locals for id/arg do the same.

## 41. Worker fY2 round (2026-12-03), sibling lane: matched 004E7600 (2128 B) and mMBox__doRenderChildren 002B8778 (1320 B)
- Finding candidates: masked-opcode similarity of every open function against every matched one
  (opcode/funct 3-grams, then difflib on the opcode sequence; build/swarm/fY2/scan.py) plus
  same-named methods in config/symbol_addrs.txt (build/swarm/fY2/scan3.py). Two open functions had
  a donor nobody had used: 004E7600 <- 002EAFE0 (0.82) and mMBox <- mDBox (by name only, 656 B vs
  1320 B, similarity too low for the scan).
- **Inlined `map<string,string>::erase(iterator)`** (004E7600): take the SGI
  `_Rb_tree_rebalance_for_erase` text from func_002EAFE0 and the Rep/Str/Pair/Tree header of
  func_004EA4B0; `if (!value) { Iter it = m.find(Str(key)); ... m.erase(it); } else
  m.insert(Pair(Str(key), Str(value)));` gave 18/531 on the first compile.
- **A bool-returning inline in an `if` gives REG_BR_PROB 5000, a pointer compare written in the
  `if` gives 3999** (predict.c: the bp pass sees `sltu`/`xor` feeding the branch, not EQ/NE, and
  falls to PROB_EVEN; reorg's `mostly_true_jump` treats >= 5000 as likely and fills the slot from
  the target). Symptom: retail `beq a,b,epilogue` with the first fall-through insn in the slot,
  draft `beq a,b,epilogue+4` with `ld s0` stolen from the epilogue. Fix: `if (it.node !=
  e.node)` instead of `if (it != end())`.
- **Then read the `end()` temporary through a const reference**: `const Iter &e = m.end(); if
  (it.node != e.node)` keeps the stored header in its register (the reference is the same address
  pseudo as the store); `Iter e = m.end(); if (it.node != e.node)` or `m.end().node` reloads it
  from the slot (`lw v0,0x10(sp)`, header moved to a0: 20/531).
- **`a[var] = 0` vs `a[0] = 0` before a loop** (mMBox): initialising the row arrays as
  `rowH[rows] = 0; rowE[rows] = 0;` right after `int rows = 0;` (not with a literal 0) took the
  draft from 318/333 to 34/330: the pre-loop address expressions make the float array's address
  its own giv (`addiu v0,sp,0x190; move s4,v0`) and leave the int array on base + PRE'd
  `rows*4` (`sll s2,s6,2` on the bnel path, `move s2,fp` on the other).
- **Order of the reset inside a wrap block decides giv order and s-register homes**: `if (col ==
  n) { col = 0; rows++; ... }` (reset first) emits the giv initialisers as rows*4, &rowH, &colW,
  col*4 and matched; `rows++; ...; col = 0;` emits the column givs first. Same in the second
  loop: `c = 0;` before the call in the row-end block moved c/&colW/&rowE/c*4 from s6/s2/s5/s4
  to retail's s5/s6/s4/s2 (15/330 -> MATCH).
- Two out-parameters whose stack slots swap roles between calls (`get(child, &h, &w)` then
  `getWindowSize(self, &w, &h)`) are one pair of locals passed in the other order, not four.

## 42. Worker fY1 round (2026-12-03), near-miss lane: matched 00175920 (1496 B); 00530630 still 3/308 with the scheduler tables read

- **`if (p) v = call(...);` leaves a `(use (const_int 0))` insn after the call; `v = p ? call(...) : 0;` does
  not.** The insn makes no code but counts in the live length of every pseudo live there, so it can flip a
  global-alloc priority tie (section 39). A hand-written `dynamic_cast` (null test + `__dynamic_cast` call)
  is a conditional expression in the front end: write it as `?:`. 00175920: `arg0` 261 -> 260 insns, equal to
  the array pointer's 260, the lower pseudo number wins, `$s5`/`$s6` right, 20 -> MATCH
  (`src/gamedata/unit_001742D0/mMemoryCardFile__m_loadInstance.cpp`). When a saved-register pair is swapped
  on a one-insn margin, look in the `.19.lreg` dump for `use`, unallocated definitions and no-op copies
  inside the longer range before touching statements.
- **Scheduler tables on demand.** `-fsched-verbose=9` next to `-da` prints, per block and per pass
  (`.17.sched`, `.25.sched2`), each insn's priority, cost and forward dependences plus the ready list of
  every cycle (`build/swarm/fY1/sv.sh FILE`, run inside WSL). Read these before guessing why a store or a
  copy moved: priority = longest cost path to the block end; ties go to the earlier insn.
- **A hard-register argument copy `tN = A` ties A to tN only if A dies there.** `andi v1; ...; daddu t0,v1`
  (value kept in v1, copied to the argument) means that after sched1 some use of A (typically the store of
  the same value) still came after the copy. A store whose only successor is the call has priority 2 in
  sched1 and sinks to the end, so A stays untied; a store that a later load depends on gets the load's
  priority plus 2, runs first, and A becomes the argument register (`andi t0`).
- **C and C++ differ in sched2 for a store before a call.** C: the store->call link is free, the store keeps
  priority 2 and ends in the call's delay slot (`jal; sh` in 005303F0). C++ (-fexceptions profile): the link
  costs 2, the store is pulled up to just after its operands. Language of a function in a mixed-looking unit
  can be read from this.
- **Alias sets of 8-byte reads.** C++: every aggregate access and every unaligned (`uld`) read is
  `unspec [mem/s:BLK ... 0]`, alias set 0, whatever the spelling (aligned(4) typedef field, packed field or
  struct, union, by-value struct through `...`); only an aligned `ld` carries the scalar's alias set. C: a
  by-value `struct {int a,b}` argument read from a 4-aligned field is `uld` with the struct's own alias set
  and no temporary (C++ copies it to a 0x20 frame temp first, except through an ellipsis).
  Typed pointers, references and array typedefs of an aligned(4) typedef all drop the alignment (`ld`).
- **A link can exist in one scheduling pass only.** Before reload a store through a pointer pseudo set once
  from a frame address has a known stack base: it is independent of loads from symbols
  (`base_alias_check`). After reload the same store through a hard register has no base and depends on
  every alias-set-0 load before it (00530630: `sh v1,0(fp)` gains a link from the `D_0064B47C` load in
  sched2 only).
- Open, 00530630 tail (`andi v1; sh v1,0(fp); daddu t0,v1; ldr/ldl a1`): needs sched1 to leave `sh` after the
  t0 copy and sched2 to see `sh` before the `uld` with a link. `uld` before the store (comma expression,
  fX2 draft) gives the first but an anti link in sched2 (store after `ldl`); `uld` after the store (inline
  with `const` reference to a packed member, `build/swarm/fY1/q1.cpp`) gives the second but `andi t0`.
  The same inline over an aligned field (`p7.cpp`) is retail exactly, with `ld`. Whole function as C
  (`n4.c`): tail registers right, `sh` in the delay slot, `&src` hoisted out of the loop, 66.

## 43. Worker fZ1 round (2026-12-03), donor lane: matched 004CB7B0, 00606020, 001D4698; 004A0F68 94 -> 7/117
- Finding candidates beyond section 41's scans (all in `build/swarm/fZ1/`): `scan_callees.py seq`
  (difflib on the ordered `jal` targets against every matched function: 004A0F68 <- 004A21F0 at
  1.00 although the opcode scan did not pair them), `scan_stl_neighbors.py` (open functions whose
  nearest matched neighbours carry the stl marker or include `stl_*.h`), `scan_fresh_donors.py`
  (donor source newer than the open function's last diary entry; file dates are blurred by
  organize.py moves, read the diary dates too). Also grep the diary of open functions for
  "spelled out"/"STL": two of the three matches were hand copies of template code.
- **A hand-struct or spelled-out copy of STL code that stalls on s-register homes: use the real
  template.** 004CB7B0 (72-78 off for every earlier draft, 9/78 on the first compile): the unit's
  own header (`GameAlloc`, `map<int, void *>` from 004CB040) and `m.clear()`, `m.~Map()`, a
  `Map::const_iterator` loop. 00606020 (`__default_alloc_template<false,0>::_S_chunk_alloc`,
  10-27 off spelled out with extern globals): `#include <stl_alloc.h>` and the explicit
  instantiation of the one member, `template char *__default_alloc_template<false, 0>::
  _S_chunk_alloc(size_t, int &);` (class statics get other address pseudos than file externs).
  Before the include: `#define malloc func_00575DC8` and `#define __THROW_BAD_ALLOC ...` (no
  iostream). `template class X<..>;` instantiates every member and the judge takes the first.
  asm labels on `template<>` declarations of members are ignored: the mangled statics resolve
  through tools/resolve_symbols.py after a full build; record the function's own mangled name
  with `stl.record_symbols` (config/stl_symbols.txt).
- **`delete p` of a class whose destructor is `throw()`** (`struct Sub { ~Sub() throw()
  asm("func_004CA4D0"); }; delete self->sub;`) gives `beqz p` + the two-argument call (p, 3);
  without `throw()` (or as `if (p) dtor(p, 3)`) the null test is `beql`.
- **`const_iterator it = m.begin()`** stores the begin node twice (iterator temporary at its own
  slot, then `it`); `iterator it = m.begin()` stores it once. Retail's `sw v0,0(s1); sw v0,0(sp)`.
- **A stride kept in a register (`li t1,0x2E0` before the loop, `addu p,p,t1` inside)**
  (001D4698): the stride is a variable set BEFORE the loop and the access is indexed with a
  multiply, `int stride = 0x2E0; ... *(char *)(p + i * stride)`. gcse's constant propagation
  cannot put a constant into the `mult` insn, and loop.c reduces the giv with a register
  `mult_val`. Folded to `addiu p,p,0x2E0` by: `p += stride` (cprop into the add), `i * 0x2E0`,
  and an inline `mul(i, 0x2E0)` inside the loop (its parameter set is a movable, which
  `simplify_giv_expr` reads through). Outside loops the inline `mul(v, K)` is what keeps a real
  `mult` by a `li` register.
- **Index-first `addu` on a scratchpad slot** (004A0F68: `addu v0,idx,base; addiu s1,v0,0x1D`):
  the address is integer arithmetic, `(volatile u8 *)(ch * 12 + (int)p + 0x1D)`. Every pointer or
  array spelling (`&p->chan[ch].flag`, `p->chan + ch`, byte arrays, `ch*12 + (char *)p`) is
  canonicalised base first.
- **A pointer in one saved register for the entry test and a second one for the loop test, with a
  call-crossing value pushed to the stack** (004A0F68): the flag is read through a small
  `static inline volatile u8 *flagp(...)` called at both places (not one pointer local: 86, not a
  value-returning inline: 28). loop.c hoists the second call's address as a copy of the first.
- **An s-register home that differs between a parameterised inline and the open-coded loop**
  (004A0F68 unlink loop, open): global.c pass 0 keeps a pseudo out of the registers a
  lower-priority conflicting pseudo prefers; that pseudo's preference for `$v0` is pruned as soon
  as a block-local load sits in `$v0` while it is live. A multi-block `n = local.next` (one
  global pseudo) restores the preference and moves the others to retail's a1/a2; see the diary.
- Not C under the policy: 00562820 waits with Sony's `bc0f` loop block (5 `nop`, `bc0f`, 2 `nop`).
- **Masked byte-assembled words, second case (004C9BD0, MATCH):** retail shows masks only on the
  SECOND big-endian word (`lui 0xFF00` / `lui 0xFF` right at its use, after two calls) and none on
  the first. Same cause as 004C4218: one macro with all four masks used for both words,
  `(p[0]<<24 & 0xFF000000) | (p[1]<<16 & 0xFF0000) | (p[2]<<8 & 0xFF00) | (p[3] & 0xFF)`. cse1 makes
  the second word reuse the first word's mask pseudos; they cross the calls without a saved
  register, so reload rematerialises the `lui` at the use. Masking only the word where retail
  shows masks lets combine fold them (14-36 off for three workers).
- **`lw G; xori c,c,0; movn; sw G` for `if (c) G = 1;` on a global** needs the then-block to be ONE
  insn: the `1` must already be in a pseudo, i.e. another `H = 1;` store sits BEFORE the `if` in
  the source (cse shares the constant). Then the ce pass converts the conditional store (load,
  `xor c,0`, cmove, store). With the constant store after the `if` (or no other use of 1) the
  then-block is `li` + `sw` and the branch stays (00508488: 61 -> 40, still open on sched order).
- **Two shapes of a `switch` dispatch.** Folded: `sll; lui; addu; lw r,%lo(tbl)(r); jr r` (combine
  merges high + lo_sum + plus + load). Unfolded: `[lui/addiu | addiu r,sN,%lo] ; addu; lw a0,0(r);
  jr a0` when the `(high tbl)` insn is not in the dispatch block: gcse PRE hoists it out of a
  `for (;;)` whose every path reaches the dispatch (expat getAtts, 004E0AA0/004DC560); the load
  then lands in `$a0` (local-alloc's widened life conflicts with both `$v0`/`$v1`), and a hoisted
  pseudo without a hard register is rematerialised by reload as `lui` next to the `addiu`.
  loop.c never does this hoist: an insn with a REG_LABEL note marks every loop holding the table
  invalid (`find_and_verify_loops`). Open: 004DEDC8 (little2_scanLt) has the unfolded form inside
  a `while (ptr != end)` with a range check, where PRE has nothing to hoist (0 substs), and the
  unmodified expat source gives the folded one (big2/normal instances fold in retail too).
- **`ulw` has one base.** A packed/unaligned member read is one `movsi_ulw` insn, printed as the
  `ulw` macro; ee-as expands it to `lwl r,off+3(base); lwr r,off(base)` on the SAME base (checked).
  A retail pair on two bases (`addiu v0,sp,0x122; lwl a1,0x125(sp); lwr a1,0(v0)`, 00549130)
  cannot come from a packed member, a pointer to a packed struct or a block move (all tried); it
  reads like an asm macro with two independent memory operands. A pointer-to-packed local set
  before an early exit does give the separate `addiu a0,p,2` + `lwl/lwr 3(a0)/0(a0)` form.
- **sched2 issues two insns per cycle and `sync` (asm) takes a slot** (0054D0F0, open at 2/85): after
  `sq; sync` in one cycle, a split address `li` (hi, lo) and an independent value `lui` come out
  hi+value, lo. Retail's hi, lo, value order needs the hi to share a cycle with something else
  (as after a call: call+hi, then lo+value). `do { } while (0)` barriers, 64-bit values, pointer
  locals and inline setters do not change it.

## 44. Worker gA1 round (2026-12-03), donor lane: matched 00526C00; 00450310 left with a partial lever
- **Read the callee's own matched source (and the matched function at the next address) before
  counting argument registers.** 00526C00 stalled at 18-52 for four tiers because every draft passed
  a 4th argument in `$a3` (`rec`): func_00528600's matched source takes three, `$a3` was only the
  allocator's home for `records + slot`. The invented argument copy (`$a3 = rec`, scheduled above
  the stores by sched1) cost one move and shifted every t-register. The prefix came verbatim from
  the address neighbour 00526D28 (`values = e->items; records = o->recs; n = e->uses;
  values[slot] = records + slot; n++; e->uses = n;`), the tail from 00525190 (`Request::add`).
  The opcode-similarity scans paired neither: `grep -l func_CALLEE src` finds such twins.
- **`volatile` as a store/load order lever is half a lever** (00450310): a `volatile Blob *` keeps
  `sw f1; lw f2` in source order with folded `base+const` addresses (header block exact), but a
  volatile load is never copied into a `bnel` delay slot (retail `bnel; lw a0,0x18(s0)` becomes
  `bnez; nop`), and a volatile store alone does not hold back the next plain load.

## 45. Worker gB1 round (2026-12-03), donor lane: no match; 00611CF0 40 -> 6/164, cause of the residual read from local-alloc.c
- **A loop-hoisted constant in the LAST free s-register where retail has it in the middle**
  (00611CF0: `li s7,1` vs retail `li s3,1`, every s-home after it rotated, 36 of 40 rows; three
  tiers stalled there). `update_equiv_regs` (local-alloc.c) doubles `REG_LIVE_LENGTH` of every
  pseudo whose first set in insn order is a function invariant (`REG_EQUIV` constant), "to
  decrease the priority of that register": `alloc_table.py` shows it as a `len` about twice the
  loop's insn count (r137: refs 9, len 158, pri 1708; undoubled 3417 = retail's rank). The same
  holds for a flag set to 0 then 1 (doubled at the first set).
- The pseudo is NOT doubled when an earlier insn (stream order) sets it to something that is not
  invariant: then `REG_N_SETS != 1` with no constant note calls `no_equiv` and every later set is
  skipped. So retail's constant sits in a user variable that also has a non-constant assignment.
  Checked: holding the 1 in a reused variable (`first = 1;` then `v->type = first; ...`) moved the
  constant to retail's s3 and every other s-register with it (40 -> 6).
- **loop.c hoists such an assignment only from the top of the loop body.** A register that is
  also set or used outside the loop is a movable only while `maybe_never` is clear, i.e. before
  the first call or conditional exit of the body (scan_loop); written after them it stays in the
  loop as `li` per iteration (112 off). A single-set temporary has no such limit.
- Not levers for this (no change): a struct local holding the constant (`K k = {0}; k.v = 1`, no
  CLOBBER is emitted), `int one = one`, `bool`, an inline taking the constant, an explicit
  `one = 1` before a do-while (single set: doubled). `do { } while (0)` around the uses: worse.
- Open on 00611CF0: retail's s3 holds only the 1, so the variable's other assignment is not
  visible in the listing; reusing `first`/`delta` leaves their own early home in s3 (6-8 rows).
  Also there: `lb b3` in `$v1` with `$v0` free reads like two scratch variables reused for each
  field pair (b2/b3, x/y, v/b4); one shared variable fixes only the first of each pair.

## 46. Worker gC3 round (2026-12-03/04), unit_00415E90 floats: matched 0041C6F8; 0041CB20 left at 5/392; 00421828 still 9/45

Profile `ee-gcc2.96-no-strict-aliasing` for all three. The stack frame was the main evidence:

- **Read the temp slots before guessing the expression shape** (function.c
  `assign_stack_temp_for_type`). Class objects live in 16-byte temp slots, the free list is
  newest-first, a slot is freed at the end of the full expression (temporaries, locals of inlined
  functions) or of the block (named variables), and adjacent free slots are merged. One nested
  expression `Vec n = normalized(m * (*target - *base));` allocates n, the product, the difference
  and then the inlines' `r` in that order, so retail's offsets say which calls were nested in one
  statement and where a `{ }` block closed. Address-taken scalars (`s32 flag`, a `f32` passed by
  const ref) and the operand of `-Angle(x)` get permanent `assign_stack_local` slots instead.
- `*out = f();` through a pointer shows two `sq` (result temp, then target); `Vec n = f();` one.
- By-value `Vec(f32, f32, f32)` loads its arguments before the stores; the const-ref constructor
  loads each after the previous store.
- A dot product whose operands are read differently (`f32 bx = b[0], ax = a.x, by = b[1], ...`:
  `operator[]` on one, members on the other) decides which base address becomes a register and
  the load order; plain `a.x * b.x` on both does not give it.
- `normalizeSafe(Vec *v) { f32 l = v->lengthSq(); if (0.0f < l) *v = scaled(*v, rsqrt(l)); }`
  called twice on the out pointer reproduces the reloads through the pointer.
- **A dead float store just before a `Quat q` copy** is an `Angle(x).value()` temporary taking
  the newest free slot; write the read as `Angle(p->f).value()`.
- **A tree constant as the first `mul.s` operand** needs it in a register at expand time: an
  inline `mulf(-5.0f, 0.0f)` keeps the multiply (the `-0.0` product is not folded) and cse reuses
  a pseudo already holding 0.0 or 1.0 on that path.
- `clampMap(const LinearMap &m, const f32 &v, f32 lo, f32 hi)` with v by const ref puts the lo/hi
  stores before the load of v; by value the load comes first.
- `Vec f = m * D; dbg->forward = f;` folds the member offset into the `sq`; assigning the call
  result directly leaves `addiu` + `sq 0()`.
- Declaring a callee with its real, unused pointer return type keeps `$v0` busy after the call
  and flips a `$v0`/`$v1` tie in local-alloc (func_00418FF8 as `Debug *`). The same change on a
  callee whose result register is not contended only adds rows (func_004878C0: 5 -> 11).
- A constant in a user variable set at function top (`s32 mode = 1;`, section 45) fixed the whole
  s-register rotation of 0041CB20.
- Open on 0041CB20 (`build/swarm/gC3/cb20_r6.cpp`): one sched2 pick. Retail issues the second
  `mul.s` (k*l1) right after the first and before `sq`/`jal` of the next call; here the store and
  the call outrank it for two cycles. `tools/alloc_table.py ADDR FILE --fresh --sched` shows it:
  the first mul becomes ready 8 cycles after `div.s`, and retail's order needs the preceding `lq`
  issued in that same cycle (one later than here). Naming the two products as variables, in any
  order or position, moves the mul but swaps the l0/l1 registers or a `$v0`/`$v1` tie (7 rows).
- Open on 00421828: retail's `mov.s $f1,$f0` with w stored from `$f1` (9/45), see the diary.

## 47. Reference locals keep loop pointers unreduced; a jump-to-next-label decides a global tie (func_00392640, 2026-12-03)
- **Base reduced, offset added at the use** (`addiu $a2,$s0,0x64` / `addiu $s0,$s0,8` each
  iteration, instead of one pointer that already includes 0x64): g++ 2.96 sets every C++ reference
  variable twice in .00.rtl (`ref = 0`, then `ref = &x`), so loop.c sees n_times_set 2 and does
  not treat it as a giv: only `base + i*stride` is strength-reduced and the field offset stays at
  the use. Write the element as a reference local in the loop body
  (`const PlayerParam &param = info->players[i]; SePlayer &player = self->players[i];`) and use it
  directly in later blocks: `SePlayer__Play(&player, ...)` with the call written directly
  (arguments are evaluated last to first, so `&player` is read after the volume branches), and
  smoothing written on `f32 &level`. Passing the reference to an inline helper's pointer parameter
  undoes it: cse substitutes it into the parameter copy, which is a single-set giv again and is
  reduced together with the offset (as is a temporary like `&self->groups[n].listener` passed
  straight to a call, which retail also reduces with the offset).
- **Invisible jump lengthens a live range**: `if (p < 0) f = -p; else f = p;` leaves a jump from the
  then-arm to the label that follows it (deleted only by jump2) in each loop body that inlines it,
  one more insn at lreg time. Here that made the reduced info base live 34 insns instead of 33,
  priority 4117 against the hoisted `0x7FFFFFFE` limit's 4125 (11 refs, 40 insns x2 for its
  constant `lui` set), and swapped `$s0`/`$s1`. `if (p < 0) p = -p; f32 magnitude = p;` emits
  the same instructions without the jump and matches. When a global tie differs by 1 in live
  length and every body insn reaches the output, look in the lreg dump for a jump to the next
  label or a copy that reload deletes later.

### Code-free references, reload's round robin, regmove/cprop on copies (func_0037FFB0, matched 2026-12-04)
- **Extra reference with no code = a load duplicated into both arms of an if/else** (jump2 merges
  the tails). REG_N_REFS is recomputed at lreg, weighted by loop depth (flow.c adds
  `loop_depth + 1`), and global.c's priority multiplies by floor_log2(refs), so 15 -> 16 refs
  jumps the factor from 3 to 4 (pad: 914 -> 1298, enough to take `$s1` from a pointer at 1200).
  Side effects to check: the merged variable is now global (can change its register: `lb $v0`
  vs a block-local `lb $v1`); an explicit `else` gives the join label two uses, so cse stops
  following the jump and constants are no longer shared across it.
- **jump2 cross-jumps after sched2.** The merged copy of a duplicated tail ends up before the
  join label, so it can never be scheduled among the join's insns. A retail `mov.s` that sits
  in the middle of the join's schedule was never a duplicated tail.
- **Live length ties**: insns that exist at lreg and vanish later (duplicated arm loads, jumps to
  the next label, copies that reload deletes) count in REG_LIVE_LENGTH. Two duplicate loads inside
  one pseudo's range (and not the rival's) cost it a 423/423 tie (ties go to the lower pseudo).
- **Output-reload register = allocate_reload_reg's round robin, not find_reg.** greg's "Using reg N"
  (find_reg) can say `$f0` for two insns in a row and the second still gets `$f1`: after a real
  round-robin allocation into `$f0`, the next FP reload gets `$f1`. An inherited reload (value
  already in the register) does not advance it. To get retail's `$f1`, the preceding FP reload
  must be a real allocation: e.g. a spilled local loaded straight from memory (`panX = o->x`)
  rather than copied from a hard-register temporary (`x = o->x; panX = x`).
- **Copies of a call-crossing pseudo float past calls in sched1.** haifa only pins before the next
  call the insns that use a pseudo with REG_N_CALLS_CROSSED == 0. regmove's optimize_reg_copy_1
  turns `a = x; b = x;` (x dies at b) into `a = x; b = a;`. If `a` crosses calls, `b = a` is then
  free to move after the call (a spill reload/store after `jal`). gcse cprop deletes `b = a`
  outright when `a` is not modified between the copy and b's use (a vanished spill slot, insn
  count -2). The copy survives only if its source is modified on some path before the use.
- **Pick the duplicated load whose merge lands where retail has it** (2026-12-04, 9 -> 5). The
  merged tail of a duplicate sits at the join head, so duplicate only a read that retail issues
  first after a join (here `lbu 0x56` after `if (pad[0x55])`, not `lb 0x50` after the sound
  call: retail mixes that one into the next block's schedule, and the lift read after the 0x52
  join takes the `lb` out of sched1's block, so a constant gets the memory unit first). Find
  candidates by listing loads of the variable that follow a branch target in the original.
- **Constants cse no longer carries across a two-use join: name them.** The `else` that holds
  the duplicate made the 0x55 join label two-use, and the two 64-bit FLAGS masks were rebuilt
  in the next block (304 off). `s64 keepA = (s32)0xFF00FFFF; s64 keepB = ...;` before the first
  use gives one pseudo each, live across the join (`$a1`/`$a2` as retail). `const s64` folds
  back into immediates and loses it.
- **Code-free statements that set a pseudo once and use it once in another block** (2026-12-04,
  5 -> 2). `s32 *downHeld = &limit[2];` (an sp/fp + const address) used once by a store in a
  later block: update_equiv_regs (local-alloc) substitutes the address into the use and deletes
  the set, but REG_LIVE_LENGTH was already counted with both insns, so every pseudo live across
  them gets longer and its global priority drops. Only function invariants qualify (a
  `self + K` pointer stays an `addiu`).
- **Reload register choice, exactly** (reload1.c): finish_spills makes each insn's usable set
  "every spill register not live at the insn", and allocate_reload_reg goes round robin from
  `last_spill_reg` over spill_regs in regno order (here `[$v0, $f0, $f1]`). find_reg only builds
  the spill list. Inherited reloads and find_equiv_reg hits do not advance the round robin; an
  integer reload resets the next FP one to `$f0`. Retail's register for a spill reload tells you
  whether the reload before it was real.
- **A real reload that leaves no code**: reload_cse (cselib) deletes a reload whose register
  already holds the value. Unlike find_equiv_reg, which gives up at *any* intervening store for a
  MEM goal, cselib keeps a load across stores to other sp slots. So `x = o->x; panX = x; ...;
  panXBase = orbit.x;` in one block (cse1/cse2 do not equate `[o]` with `[fp+32]`) gives
  panXBase's read a real reload that advances the round robin, then vanishes. cselib clears at
  every CODE_LABEL, so the first load must be in the same block. Trap: reload processes insns in
  sched1 order, so the surviving spill store sits after any load that follows it, and sched2
  keeps sp-slot stores behind `OFF($sN)` loads (alias-dependent).
- **cse2's class head can differ from cse1's**: make_regs_eqv makes the copy's destination the
  head when its REGNO_LAST_UID is later. A copy that gcse cprop folds between the two passes
  (`x = panX;` hoisted above a loop, so `orbit.x = x` after it becomes `orbit.x = panX`) moves a
  register's last use, and cse2 then rewrites `b = x` to `b = a` after gcse can no longer fold
  it. The new copy reads a call-crossing pseudo, so sched1 does not pin it before the next call.
- **What matched it: a write-back store that makes cse forget a value.** `x = o->x; pitch =
  orbit.y; orbit.x = x; panX = x; panXBase = o->x; moveX = 0; fov = self[0x1AC]; moveY = 0;`
  (o = &orbit). The store `orbit.x = x` invalidates cse's memory of `[o]`, so `panXBase = o->x`
  stays a real load after panX's copy. panX's spill store comes from the hard `x` (no reload),
  panXBase's reload is the real one into `$f0`, and the round robin gives fov `$f1`, with both
  stores before the fov load. A read through the pointer and one through the variable
  (`o->x = x; ...; panXBase = orbit.x`) work the same. When one reload's register is off by one
  in the `[$v0, $f0, $f1]` round robin, look for a source order where the earlier spill store
  comes from a hard register and the later one from a real load.

### A store through an inline pointer parameter orders a later frame load; a pointer alias reorders a preheader (func_003D4C38, matched 2026-12-03)
- **v0/v1 of `addu; lw; andi; bnez`**: local-alloc ties the loaded value with its `andi` result
  (one qty, refs summed), so the value wins `$v0` unless an insn sits between the `lw` and the
  `andi` and stretches its span; then the address (born first) wins the tie. In sched1 that is
  another load that becomes ready only after the `lw`.
- Making a frame load wait: a store to `sp+0x30` and a load from `sp+0x40` are independent
  (constant frame offsets). If the store goes through an inline function's pointer parameter
  (`static inline void widen(V2 *v, ...) { v->x = edge(v->x, ...); }` called as `widen(&p, ...)`),
  the address stays a pseudo, alias.c cannot separate it, and the load gets a store→load
  dependence (cost 2 on the EE). Here that moved `q.x`'s load after `side[i]`'s `lw` and fixed 4
  rows. Doing it for both points lost the cse-known `q.x` value in a later arm (49 rows).
- **sched1 ranking** (haifa rank_for_schedule): priority, then register weight (+1 per register
  set, −1 per REG_DEAD/REG_UNUSED note), then the relation to the last scheduled insn, then the
  number of dependents, then luid. A compare that kills its operand (`single = mode < 2`, weight 0)
  always beats `i = 0` (weight 1) in a preheader. sched2 has no weight step, so its ties fall to
  luid, which is sched1's output order.
- **Getting an insn ahead of that compare without new code**: declare a pointer alias to a
  loop-body local and write through it (`V2 p, q; V2 *start = &p; start->x = f(...);
  moveToOuterEdge(start, ...)`). loop.c hoists both `r = sp+0x30` and `start = r` into the
  preheader; the copy is a dependent, so the address set gets priority 2 and takes sched1's t0 ALU
  slot. The compare then issues a cycle later, after the second hoisted constant, and its spill
  store follows that constant in sched2's luid order (retail: `slti; mtc1 0.0; lui/mtc1 0.5; i=0;
  sw; lui/mtc1 1.0`). Both insns vanish: the alias has few references, so global leaves it
  unallocated, and its REG_EQUAL frame address turns into REG_EQUIV, which reload rematerialises.
  Too few uses (only the helper call) and cse folds the copy away; too many and the alias takes a
  callee-saved register (visible `addiu $fp,$sp,0x30`, which is how this was found: listing the
  preheader order of every draft showed the one draft whose order matched).
- `tools/oracle.py force ADDR DRAFT --steer` tells whether only scheduler picks are left (it found
  6 picks and 0 registers here); `report` names the pass, block and tie-break of each pick.

## 48. Event objects built inline and posted through a handle (func_00251EF0, 2912 B, MATCH 2026-12-04)

The function builds `mKeyPressEvent`/`mKeyReleaseEvent` objects inline (`func_00326750` allocation,
`mWindowEvent` base constructor, field stores, vtable store) and posts each one through a handle
(`func_002A95E0` constructor, `func_00250CE0` post, `func_002AA7B0`/`func_002AB508` destructor).
Retail has nine distinct 4-byte slots (sp+0x20..0x40), one per post site, and a shared 16-byte
handle at sp+0x10.
- **Distinct never-reused slots = class temporaries without a destructor.** Inline-function locals
  and block-scope locals are freed at the end of their statement or block, so nine sites share one
  slot (frame 0xC0 instead of 0xE0). A temporary bound to a const reference (keep=2, at
  target_temp_slot_level) is never reused. `func_002A95E0(&h, (KeyEvent *)e)` with a
  `KeyEvent *const &` parameter gives the right frame.
- **Address of the slot before the `new` call (`addiu $s5,$sp,0x28` before `jal`)**: sched1 lets a
  pseudo move above a call only if it already crosses one (haifa-sched.c, REG_N_CALLS_CROSSED). So
  the address has to exist before the allocation in RTL. A class temporary whose inline constructor
  does the allocation (`struct NewKeyPress : EventPtr { NewKeyPress(...) { e = alloc; ...; p = e; } }`,
  passed as `func_002A95E0(&h, NewKeyPress(...))`) evaluates `this` (the slot address) first.
  Retail shows the early address only in blocks that loop.c moved out of loops; the pattern
  reproduced that exactly. An inline function that *returns* the pointer gives late addresses
  and lets the arm tails merge too early.
- **loop.c moves an arm that ends in `break` out of the loop** (to after an earlier barrier). jump2
  then cross-jumps its tail into the other arm (`b` into `jal func_002AB508`). It needs each arm to
  end with its own `func_002AB508(&h, 2); break;`; one shared tail after the if/else keeps the arm
  in place.
- **A constructor returns `this`**: declaring the handle constructor `EventHandle *func_002A95E0(...)`
  instead of `void` makes the call a call_value that sets `$v0`. In sched2 that clears
  reg_last_uses[v0], so later calls (which clobber `$v0`) no longer add anti dependences to the
  vtable store `sw $v0,4($s0)`. With fewer dependents it loses the rank_for_schedule tie (priority,
  then dependent count) to the `y`/`port` stores, as in retail. That fixed the last 15 rows (6 sites).
  When a store of `$v0`/`$v1` wins a tie that retail gives to another store, check whether the next
  call returns a value.
- Spill slots follow pseudo creation order: `int changed;` declared before `now = buttons()` and
  `pressed` before `released` gave retail's 0x4C/0x50/0x54/0x58. `changed = 1` after each handle
  destructor; `port | 0x10` written at each site (loop.c hoists it only where retail does).
- Two dead-zone tests through an inline `float deadZone(float)` split the second one into a copy
  (`mov.s $f1`), which swapped `$f20`/`$f21`/`$f22`. Written out (`if (v >= 0 ? v < 0.5f : v > -0.5f)
  v = 0;`) they match, with one shared zero block each.

### Ref weights follow loop NOTES, and loop.c moves exit blocks out of them (func_005024B0, matched 2026-12-04)
- flow weighs each reference `loop_depth + 1`, and the depth is the nesting of
  `NOTE_INSN_LOOP_BEG/END` notes where the insn sits in the insn stream, not natural-loop
  membership. Count it in the .17.sched dump: walk the insns, +1 at LOOP_BEG, -1 at LOOP_END
  (function body = 1), and each mention of the pseudo adds depth+1. That reproduces lreg's
  "used N times" exactly (r99: 4+5+5+4 = 18; r180: 3+4+4+4 = 15).
- loop.c `find_and_verify_loops` (loop.c ~2560) moves a block shaped `condjump L; ...; jump OUT;
  barrier; L:` (the `if (quit) { ok = 0; break; }` of a retry loop) to the nearest barrier of the
  break target's loop, searching back from the target first. There it sits outside the inner
  loop's notes, so its refs weigh one less than the source nesting suggests. Only an EH region
  note or a label in front of the block stops the move. With -fno-exceptions and after jump.c, a
  goto-label spelling is folded back into the same shape.
- In s-register ties, check all three invisible terms before changing source: the REG_EQUIV
  doubling of the first constant set (section 15), flow's `(use (const_int 0))` after a call
  that ends a block before a label (counted in live length, and re-added at every CFG rebuild,
  so a dead insn that cse1 deletes does not stop it), and the order loop.c emits movables
  (body order; the last movable is scheduled last in the preheader by luid, so its life there
  is 1).
- **Resolved (2026-12-04):** the cs-only region needed one more insn. `pop(s32 n) { IntrLock l(&cs);
  if (n > 0) advance(n); }` called with 1 puts the if's end label right after the advance call, so
  flow adds its `(use (const_int 0))` there, where only `cs` is live (101 -> 102, tie flipped).
  The extra insn moved gcse's table from 295 to 297 buckets. The PRE hash formula (ee-gcc-2.96.md,
  "gcse table size") gives every size with the original's slot order (285/295/305/311). The count
  went up to 611 with code-neutral knobs: `const s32 &` for literal arguments of inline queue
  operations (+3 per op) and `sleepFor(const s32 &usec)` (+3 per call). Going up to the next good
  size was easier than finding one insn to remove.

## 49. Worker ord3 round (2026-12-05), order/tie lane: matched 00469918; three mechanisms read

- **func_00469918 (MATCH): one insn of live length through flow's call-before-label use.** sub had
  6 refs over 59 insns (2033) against o/other at 3 over 15 (2000); retail needs the tie (lower
  pseudo first). The second call went into `static inline void retarget(Obj *, Other *, int now)
  { if (now) call(); }` called with 1: the if's end label still exists when the CFG is first
  built, so find_basic_blocks_1 emits `(use (const_int 0))` after the call. Only pseudos live
  across the call get the extra insn (the arguments die at the call), which is what makes this
  lever selective: use it when the pseudo to demote is live across a call and its rivals are not.
- **Temp slots under strict aliasing (func_0041CB20, refutes the "default profile" lead).**
  assign_stack_temp_for_type reuses a slot only when the alias set is non-zero and equal; frames of
  inlined functions are allocated without a type (alias set 0), so they are never reused, whatever
  the user types. A frame that matches under -fno-strict-aliasing and doubles under the default
  profile (0x1B0 vs 0x360 here) means the unit is nsa; unifying vector types changes nothing.
- **Interblock region limit is exact (func_001024A8).** The draft's sched1 dump says `rgn 0
  nr_blocks 10`; too_large() trips at more than 10. Retail's block-local order there means 11 or
  more blocks at sched1. When `-fno-sched-interblock` improves a draft, count the blocks in the
  .sched dump first: at 10 a single extra block is the whole residual.
- A block of `load; (neg); narrow store` statements whose registers are reused in retail (a1 three
  times, v1 three times) was left sequential by sched1 and only compacted by sched2 inside the
  register chains; such a listing does not need variable reuse in the source.

## 50. Worker ord4 round (2026-12-05), order/tie lane: no match; 004A9228 22 -> 21; five rules read

- **The call-before-label lever needs a call whose value is not used (func_004053A8).** With
  `T *get(h, now) { T *r = 0; if (now) r = f(h); return r; }` the call is followed by the copy of
  `$v0`, not by the label, so flow emits no `(use (const_int 0))` (all 16 subsets of the four calls:
  identical code). The lever of section 49 is for void calls or ignored results only.
- **local-alloc first tries a range one insn wider on each side (func_004A9228).** block_alloc
  calls find_free_reg with fake_birth/fake_death before the real range, so a pseudo born on the
  insn right after another dies does not reuse that register (0x11000000 went to a1, retail v1,
  because it was born right after 0x51000006 died in v1). One insn between them, or one variable
  for both values (`vif = A; p[3] = vif; vif = B; g[-2] = vif;`), fixes it. The same rule explains
  a pointer skipping a register whose next owner is born on the insn after its death.
- **`q = p + const` with p dying there is tied to p's quantity.** The table shows the two pseudos
  apart, but the priority that counts is the sum (p 11 refs + 3, span 45 = .467, not .393). Read a
  pair that shares a register across such an add as one quantity before comparing priorities.
- **do-while(0) LOOP notes are barriers in sched1 and in sched2, and add no ref weight.** Retail
  interleaving two statements' insns proves they are not separated by a macro block (004A9228:
  nine groupings of the first header, all worse). REG_N_REFS is weighted by bb->loop_depth from
  flow_loops_find (natural loops), so wrapping a statement in do-while(0) does not raise a
  pseudo's global priority (func_0036CEE8, three forms, identical code).
- **A block-leaf insn has only its own latency as haifa priority (func_003C1430, read).** Values
  computed for both arms of a following branch are issued last in sched1; when retail has them
  early enough to conflict with the block's temporaries, they had an in-block successor.
- Open ties with the numbers: 004053A8 needs off (3 refs, i4-19) above scale (i2-15) above factor
  (i11-24), which lengths cannot give with those births; 0036CEE8 needs c (6 refs/226) above b
  (6/220); 004A9228 needs g = p+4 (4 refs, span 10) above the p quantity (.467): 5 refs at span 10
  or a tied copy of g that survives cse.

## 51. APEX DRIVE (2026-12-06), func_00366D68: matched 248 instructions

- **Split the validated base from loop-carried cursors when global ranking is wrong.** The
  initial tuning pointer is local to the entry block, crosses the validation call, and gets
  the first saved register. Derive the second-bank cursor before copying the first-bank
  cursor; the scheduled copy precedes the advance and the initial base dies on the advance.
  The first cursor can rank above the second while the latter still inherits the original
  register through preference/conflicts. Separating the invariant third-bank address and its
  traversal copy by the real offset initialization preserves the address producer through
  CSE, allowing reload to materialize the third-bank address independently.
- **A source-level pointer split can resolve both sched1 and local allocation in a tail.**
  Here two floating-point constants and five byte loads use the memory unit; the first load's
  native priority is 12 and the constants' is 8. Making the post-validation special-block
  pointer a fresh local derived after the output pointer gives the advance its own RTL
  definition and delays the loads. Mutable scalar factors retain their initial definitions
  rather than being substituted at each use (confirmed in the expansion dump). The changed
  sched1 lifetimes produce the required local assignments, and normal sched2 produces the
  exact linked tail. Keeping the loop cursor alive into the tail instead changes global
  allocation and scheduling; it is not enough to permute the arithmetic or store order.
- **Separate immutable bank addresses from mutable traversal cursors.** Declare the three
  output-bank bases in ascending bank order, then initialize the traversal cursors in the
  reverse order. This preserves the low-half consumers and gives the right order of the
  high-half definitions. All six ordinary source variants tested with this staging matched.
- **Diagnose before changing source.** Verbose scheduler dumps and debugger observations
  confirmed that the two constants share the memory unit with loads, but the output high
  half uses the ALU. The call-cycle choice was not a priority tie: the constant had priority
  8 and the output high half 4. Swapping their LUIDs at the call did not change the code.
  Reordering existing forward-dependency list entries changed which insn issued in the
  remaining slot. A controlled pre-local-allocation move of the two constant definitions
  produced all thirteen independently predicted local assignments and an exact tail without
  a sched2 intervention. These debugger experiments are diagnostic only; the accepted
  source requires none of them or any nondefault compiler profile.
- **Loop final-value calculation:** an explicit countdown-and-break avoided the unwanted
  final BIV value that a do-while control generated. The actual break-form diagnostic
  was "Increment value can't be calculated", not "No final conditional branch found".
  The precise reason for the increment failure was not independently traced in loop.c;
  do not infer it solely from the final loop notes.

### Late cross-jumping changes register priorities without changing emitted code (0036CEE8)

The controller-effect calculation's last maximum can be written as two
successive clamps, or as a nested decision:

```cpp
float r = a + b;
if (r < base) {
    if (base < c)
        r = c;
    else
        r = base;
} else if (r < c) {
    r = c;
}
```

The successive-clamp control has the right zero-copy graph but ten
instruction differences: global allocation exchanges the homes of b and c.
The nested decision preserves that graph and creates a second comparison
and assignment from c. Both copies survive sched1, allocation and sched2.
Native allocation tables give the following values (weighted references,
effective live length and integer priority):

| Pseudo | Control | Nested | Nested home |
|---|---|---|---|
| a | 8 / 224 / 1071 | 8 / 224 / 1071 | f6 |
| b | 6 / 220 / 545 | 6 / 220 / 545 | f8 |
| c | 6 / 226 / 530 | 8 / 232 / 1034 | f7 |

The constant REG_EQUAL note on c's initial zero copy remains present through
sched1. In the nested decision's native dumps, the two compare/move pairs
(UIDs 621/631 and 649/659) survive .25.sched2. At .27.jump2 the earlier pair
is gone and the surviving pair is marked as belonging to multiple blocks.
Delay-slot scheduling then emits the retail tail. Seven of ten targeted
nested/merged-tail variants matched; a shared goto clamp instead returns to
the ten-difference control. This is a late cross-jumping effect, not a
different compiler profile or a requirement to remove a constant note.

Earlier diagnostic interventions showed that deleting c's REG_EQUAL at
local allocation, or seeding an appropriate hard-register preference,
also produced an exact output. Those were sufficiency tests only.
Deleting the note before GCSE was ineffective: CSE2 restored it. Raw f0
preferences were pruned by conflicts. Seeding b's f8 preference before
expand_preferences propagated it to the final result and produced six
differences, although seeding it after expansion could match. None of
these interventions is used in the accepted source. Redundant zero-reset
experiments reached one differing source-register bit but were discarded.

Reusable lesson: when a value needs extra allocation references but has
no extra emitted uses, inspect semantically equivalent nested decisions
whose duplicated tails survive until jump2. Compare sched1/lreg/sched2
against jump2, and validate the resulting ordinary source with the stock
compiler and complete link.

## 52. Stores before a call: when they outrank the argument moves (func_003B5E80, MATCH 2026-12-06)

Read from haifa-sched.c / alias.c of the 2000-10-03 tree (GCC_COPY.zip) and checked on 003B5E80.

- **A call reads memory.** sched_analyze_2 walks the call pattern, and `(mem:SI (symbol_ref
  func))` is a MEM read: every pending store that `true_dependence` cannot separate from it gets a
  TRUE dependence on the call (cost = the store's latency, 2), not just the anti dependence of
  flush_pending_lists. Such stores get priority leader+2 and issue before the argument moves
  (leader+1): one store and one move per cycle. Stores with only the anti link sit at leader+0 and
  all the moves go first.
- **Which stores conflict**: base_alias_check (alias.c) says "no alias" whenever both addresses
  have a known base and the bases differ; a frame pointer (`base = (char *)&local`, the soft frame
  register `$at` before reload, also through `p = base + K` and `base += K`) never conflicts with a
  function symbol. Only an address with reg_base_value 0 conflicts: a pointer loaded from memory, a
  pseudo set twice where a later set is not `self op x`, a sum of two registers neither flagged as
  a pointer, an asm output.
- **Post-call group** (sched_analyze, `in_post_call_group_p`): reg-reg moves right after a call
  that touch a hard register are glued to the call (CANT_MOVE); the group's last insn is the leader
  that every dependence is redirected to (compute_block_forward_dependences, group_leader), so the
  arguments of the next call and anything anchored to that call share one priority base.
- **ADJUST_COST on MIPS** makes anti and output dependences free; only true dependences add
  latency to priority().
- **Resolution (2026-12-06).** The last 12 rows were the car reload positions, and none of the
  sched1 levers above settled them: the spilled car pointer had to be unchanging. Holding it as
  the reference returned by an inline accessor (`Automobile &automobile() const`) marks the
  pseudo `/u`; reload copies the flag to the spill slot, and sched2's true_dependence lets the
  reloads pass the pointer stores. Also confirmed: a callee whose argument copies must follow
  another order can be declared with its float parameters before the pointers (EE passes floats
  and integers in separate register sequences, so the registers do not change, only the copy
  order and luid ties); on a near miss, check the diary in `git stash list` too: 53 records of
  this function sat in a pre-rebase stash for three days.


## 52. One pointer variable for two values puts a single-block address in a callee-saved reg (func_0036B0C8, matched 2026-12-06)

- **Symptom:** a short-lived address (`addu sN, slot*4, cfg; lwc1 0x2D4(sN)`) sits in a callee-saved
  register in retail, while mine uses `v0`. Nothing about that value crosses a call.
- **Cause:** retail reuses one pointer variable for that address and for a loop-invariant base set
  later (`table = cfg + 4`). The variable is live across the loop's calls, so global allocation gives
  it a callee-saved reg, and the earlier, single-block live range shares it.
- **Where the set goes:** it must come after the loop's entry test, so the source is
  `i = 0; if (i < n) { table = cfg + 4; for (; i < n; i++) ... }`. A set at the top of the loop body
  does not work: gcse PREs `cfg + 4` into a new pseudo and cprop replaces the use in the next block,
  so the variable dies before the loop. A set before the `for` lands before the entry test.
- **Operand order:** `(char *)(slot * 4 + (s32)cfg)` gives `addu sN, v0, fp`; `cfg + slot * 4` swaps
  the operands.

### Inline accessors keep object addresses in registers (func_0023C0D0, 129 -> 60, 2026-12-06)

- Retail reads `holder.p` through `lw v0, 0(fp)`, with `fp = &holder` kept for the whole path. An
  inline `void *get() const { return p; }` used for every read reproduces this: the inline's `this`
  pseudo survives cse.
- A `Sym(Elem *)` temporary passed as a `const Sym &` argument (`f(net.get(), &obj, Sym(&tok[0]))`)
  loads the earlier arguments before the constructor's call. Left-to-right argument evaluation is
  what shows it.

## 53. Which registers reload may hand out, and placing a value inside a packet-macro barrier (func_004A9470, matched 2026-12-08)
- Symptom: every spill reload of a 2664-byte function takes one register too early or too late
  in the round-robin (`lw $a3, 0x40($sp)` for `lw $a1`, a hoisted constant one call later), and one
  spilled u64 is reloaded once where the original reloads it three times.
- Pass: reload. The round-robin (`last_spill_reg`, section on reload registers above) runs over the
  spill set only, and a hard register joins that set only when `find_reg` picks it for some insn:
  the lowest free register in REG_ALLOC_ORDER (v0, v1, a0, a1, ...) that no live pseudo occupies.
  The set is global, so one insn in the last block decides the registers of reloads in the first.
  Read it from the greg dump: `awk '/^Spilling for insn/{i=$4} /^Using reg/{print i, $3}'`; compare
  the set with the registers the original loads spill slots into (`lw/ld REG, N($sp)`).
- Lever: change what is live at the insn that should pick the missing register. Here the original
  had the `pk.fC` load (in $v0) live when `scissor & 0xFFF` was reloaded; writing the four scissor
  fields as separate u64 locals in the order `y0, x1, x0, y1` moved sched1's `x0` after that load,
  $a1 joined the set instead of $a3, and 80 differing lines dropped to 3.
- Barrier lever: the SET64 `do { } while (0)` loop notes are a scheduling barrier for sched1 and
  sched2. A value computed before the macro (`char *end = (char *)(last + 1); SET64(last, ...)`)
  stays before the quad's stores; computed inside the macro's block after its stores
  (`SET64_END(dst, val, reg, next)`, ending in `(next) = (char *)(q + 1)`) sched2 can put it after
  them while its live range still overlaps the stored constant (so the register choice of both is
  kept). Computing it after the macro instead changes local-alloc (the constant 1 moved to $a2).
- Also decided here: an inline helper with the sibling's body (func_004A9ED8) gives the caller a
  second pseudo for the cursor (`hdr = (u32 *)s->cur` after it), which the hdr spill needed; and
  in-place parameter shifts (`a0 >>= 6`) order the spill slots like the original (parameter
  pseudos are numbered before body temporaries, and reload assigns slots in pseudo order).

### 54. Curve constants stored to a small local object: rebuild the unit's helper, not the values
- Symptom (func_00404890, 2384 B, 35 aligned -> 0): two `slope * x + offset` blocks store the
  slope and offset to a frame object (`addiu $v0, $sp, 0x30; swc1 ...($v0)`, offset at 0x34($sp))
  and the clamp bounds to their own slots, but a struct built from the final constants (`Line(a,
  b)`) schedules the next call's argument load (`lw $a0, 0($s1)`) after all the stores; no
  statement order, ctor order, const qualifier or init/eval form moved it, and the hex offsets
  never folded from simple endpoint formulas either.
- Cause: the original built the object from endpoints with the unit's LinearMap(in0, in1, out0,
  out1) (`inv = 1/(in1 - in0); scale = (out1 - out0) * inv; offset = inv * (in1*out0 -
  in0*out1)`, as in func_004173B0) and clamped with `clampMap(m, v, lo, hi)` (bounds by value,
  passed on by reference). The folded constants come out bit-exact only from that expression
  (PI_4 = 0x1.921fb4p-1f; the correctly rounded 0x1.921fb6p-1f is 1 ulp off in the offset), and
  the different RTL of the ctor gives the original schedule. Named locals `LinearMap m1(...)`;
  temporaries passed straight to clampMap are 68 off.
- Lever: when a residual sits on odd-looking float constants stored to a local object, grep the
  unit and its neighbours for a helper struct that computes them (LinearMap, Angle, Spring) and
  use it with the unit's own PI constants before tuning order.

## 54. Variable-index field addresses: 16-byte field offsets, the pre-add and the giv base (func_003D03E0, open, 2026-12-08)

How `p->arr[i].f` expands decides which base register loop.c strength-reduces, and which
constant ends up in the load's displacement (expr.c `get_inner_reference`, the COMPONENT_REF case
of `expand_expr`, and stor-layout.c):

- Field positions are stored as `DECL_FIELD_OFFSET` (bytes, rounded down to `BIGGEST_ALIGNMENT`,
  16 on the EE) plus `DECL_FIELD_BIT_OFFSET` (the remainder). Once the index is variable, every
  field's DECL_FIELD_OFFSET and every *constant* array index go into the offset tree, and the
  bit offsets go into `bitpos`. A field at 0x90F4 contributes 0x90F0 to the offset and 4 to bitpos.
- If the chain's alignment equals the access mode's (any float/int struct: 32 bits), expand
  **pre-adds** bitpos to the base (`base + bitpos` forced into a register), then adds the offset.
  `self->boxes[i].dist` with `{a, b, dist}` at 0x90F4 gives `(self+12) + (0x90F0+12i)`, an
  `ori 0x90F0` giv and displacement 0xC. Retail's `ori 0x90F4` giv with displacement 8 is
  `struct { float a; float range[2]; }` read as `range[1]`: bitpos 4+4 = 8, offset 0x90F0+4+12i.
  The constant-index array is how to move 4 bytes from bitpos into the offset.
- loop.c substitutes a movable of the *current* loop into a giv's add_val
  (`simplify_giv_expr`), so a pre-added `self+c` computed inside the loop vanishes into the giv.
  When GCSE merges it with the same `self+c` computed outside, for example a box access before
  the inner loop and crew reads inside both pre-adding 8, it stays a register (an extra
  `addiu sN, self, 8` hoisted out).
- An address constant that is in a register before the inner loop (`i*0x8D0` emitted as `mult` by
  a hoisted register 0x8D0) is not a giv of the outer loop. The outer loop strength-reduces
  `i*stride` only when the expression is still inside the inner loop body when the inner loop's
  givs are reduced (it then becomes part of an add_val).
- Read through a reference or pointer (`MotionChannel &chan = ...; chan.x`), every field load
  shares chan's register (`4(chan)`). Retail's separate read base (`self+T+K`, displacements
  0x3E8/0x3F0/0x3F4) next to the call's `chan` register is not produced by a reference, a pointer,
  an inline accessor returning a reference, or pointer arithmetic (all identical).

## 55. Global-alloc priority levers and what moves them (func_00403260, func_0023C0D0, open, 2026-12-08)

Read from local-alloc.c (`update_equiv_regs`), global.c (`allocno_compare`, `prune_preferences`,
`find_reg`), cse.c, ifcvt.c and reorg.c of the 2000-10-03 tree and checked with
tools/alloc_table.py:

- Priority is `floor_log2(refs) * refs / live_length * 10000`; refs are weighted by loop depth + 1
  (flow.c), and with no loops in the function every ref counts 1. A tie goes to the lower allocno
  (the lower pseudo number). Each pseudo takes the lowest free register in REG_ALLOC_ORDER
  (s0..s7, fp for call-crossing values). Hard-register preferences only come from copies to hard
  registers, so `regs_someone_prefers` never explains an s1/s6 swap.
- `update_equiv_regs` doubles REG_LIVE_LENGTH of every once-set pseudo whose value is an invariant
  (`u32 *rnd = &seed`, constant 1). Such a pointer loses about half its priority against a
  user variable set twice (`hands = 1` then `= 0`). One insn more inside a doubled constant's
  range moves it 2 units.
- The constant's range starts where sched1 puts its set, not where the source mentions it.
  sched1 issues two insns per cycle and the set has the lowest priority, so it fills the first free
  slot. A pointer set (`rnd = &seed`) moved into the range lengthens it.
- cse1 replaces the `T = 1` of a compare (`type == 1`) with a register that already holds 1 in the
  same cse block (`hands = 1;` written first). That adds a ref to `hands`. An if/else keeps T,
  and ifcvt (.15.ce) then hoists `hands = 1` above the last test of an `a || b || c` chain only,
  never above the first. A by-value `ident(const s32 &)` helper is folded back; a by-reference
  `assign(s32 &, ...)` makes the variable addressable.
- gcse PRE merges every `&local` into one temporary (spilled and rematerialised as
  `addiu vN,sp,K; daddu aN,vN`). A user pointer `s32 *st = &state` used by the next call and
  load survives cse1/gcse but cse2 folds it back into the temporary. Retail's
  `addiu s0,sp,0x18` held across a call (00403260 drive block) needs a source shape not found.
- reorg fills a conditional branch's slot from the fall-through when it can skip a trapping
  load (`lw a2` then `daddu a1`). Retail taking the epilogue's `ld s0` instead (same
  REG_BR_PROB 3999) is not explained by the jump's form (if/else, `== 0`, pointer local).
- A stray `nop` after `b` plus its delay slot is the `.p2align 3` of the next label: one insn
  more or less before it, not a separate difference.
- Stack layout (0023C0D0): 4-byte handle classes with a user copy constructor get 16-byte slots
  like retail. Without the copy constructor they take 4-aligned slots. Freed slots are merged by
  the objects' real sizes, so small handles keep a later branch's argument array in the first
  freed region, as retail does.


## 55. Trick audit 2026-12-10: what the "steering constructs" really were

Of 144 files flagged, 66 were replaced by clean source that matches the same bytes. Recurring causes (look here before reaching for a barrier or a volatile): (1) deleting-destructor tails are `void f(void *p, int flag) { if (flag & 1) return func_005C1628(p); }` with a ONE-argument callee prototype (the old `arg1 &= 1; do{}while(0)` form was a mis-modelled two-argument call); (2) `volatile` locals that only forced a reload vanish with `/* compiler: ee-gcc2.96-no-strict-aliasing */` and plain pointers; (3) a `volatile long long` copy is a by-value 64-bit struct argument; (4) a reserved `volatile int tmp[4]` is a real local object passed to a constructor; (5) `new_var` aliases and seed copies are ordinary repeated statements, a plain loop, or reading the value inside the loop body; (6) a pair of single-instruction asm statements can be a header macro (`ExitHandler()` in ee_kernel.h); (7) `const f32 &` parameters make the compiler spill values by itself. About 70 functions still depend on a barrier or volatile; they stay listed in build/auto/trick_audit_report.md until cleaned.

## 56. Pitmen draw pass: constants, eye table, prototypes (func_003D1BE0, matched 2026-12-11)

From 91 aligned diff-lines (PR #122 near miss) to MATCH. Each lever is one hunk family:
- **`a; daddu b,a; daddu c,b` copy chain feeding three loads** (`lwc1 -0x6F08/-0x6F10/-0x6F0C`
  through v1, a0, v0) = three separate `T + base` address sums that reload_cse turns into
  copies. A 2-D float table gives one sum per element: `f32 eye[4][3]` and
  `f(c->eye[view][0], c->eye[view][1], c->eye[view][2])`. An `Elem {x,y,z}` member, a pointer
  local, reference helpers and struct copies all give one shared sum. Sibling 003D1488 matched
  with the same form.
- **A loop constant that retail hoists but yours does not** (`savings 1 ... not desirable` in
  the .loop dump): a block-local user var set and used in one block is movable even in a
  maybe-never block, and its life covers the whole block. `if (d >= 2.25f) { f32 len = 1.5f; ... }`
  and `if (...) { f32 scale = 6.24f; ... }` hoist like retail. Function-scope named constants
  sit before `i = 0` in the preheader instead, in the wrong order. The threshold is
  1 + n_non_fixed_regs (61-64 here), minus 3 per move, against `savings * life * T >= insns`.
- **Arg-load order follows the callee's parameter order.** Retail loads `$f12` before `$a3`
  because the float is the third parameter: `(void *, int, float, int, int, char *, int, float)`,
  taken from matched sibling 003CD920. Loading the int into a local first keeps the
  `func_003C9F18` high's loop life at 6, so loop pass 2 does not hoist it (it does at life 7).
- **Round robin off by one after a call that takes `&stackobj`**: retail
  `addiu v1,sp,0x1B0; daddu a0,v1` is a spilled pseudo with an sp equiv, rematerialised. Use
  `Mat *fm = &flat;` for both the fill and the later call `func_004A7698(fm)`. It crosses calls,
  so it is spilled, and the fill stores fold to sp offsets.
- **gcse PRE of a clamped pair**: `f32 z = clampXZ(r->x, r->z)` returning z (both by reference),
  then `f32 x = r->x;` before any store to the destination matrix, gives retail's
  `mov.s f5,f0; lwc1 f4,0(s0)` then-arm tail. A store between the clamp and the x read kills
  x's PRE.
- **Chained zero stores go right to left**: `m[3][2] = m[3][1] = m[3][0] = 0` stores m30 first.
- **Arm order with a global address**: `if (kind >= 0) D[1] = kind; else set(q < 0.5f);` with
  the bool computed before the address (inline `setLightKind(s32)`). The address then sits in
  the store's own block and is rematerialised like retail.

## 57. Leg IK pass: levers from 497 to 41 aligned diff-lines (func_0041E678, near miss, 2026-12-11)

Draft: near_misses/func_0041E678.cpp (sibling of func_0041D140/func_0041EFE0, same Vec/Quat/Mat3
classes). What moved it, in order:
- **A cse1 path that ends at the debug block**: retail's constants are not reused across the
  `if (dbg)` copy of the two poles. `Debug::setPoles(const Vec *l, const Vec *r)` with an inline
  null test per pointer gives the CODE_LABELs that stop skip-blocks there; the tests fold away
  later, so no branch is left. Two plain `if (dbg)` stores, or one with both copies, do not.
- **Out-param reference helper** (`legPoles(..., Vec &right, Vec &left, Vec &poleL, Vec &poleR)`)
  keeps the slot address pseudos live long enough to stay unallocated (rematerialised `addiu sp`).
- **Named `Degree five(5.0f)` after `Angle minAngle`** and `minAngle.set(five)` per leg; passing
  `Angle(Degree(5.0f))` inline reorders the calls.
- **`res->setReachedL(flag)` taking `const s32 &`** and in-place `angL *= p->bendL * 0.5f`.
- **sret transpose** `Mat3 func_00486B38(const Mat3 *)` with a Mat3 `operator=` of three u128 rows.
- `Angle(-angR)`, not `-Angle(angR)`: the latter stores an extra Angle temporary whose pseudo
  outranks &m for an fp callee-saved register.
Left: 1.0 (11 refs/722 insns, priority 457) beats 0.0 (5/222, 450), so the two FP callee-saved
registers come out swapped; sched2 hoists the PI load to the entry. About 40 spellings of the
clamp, rsqrt, normalize, tolerance and result test leave both unchanged (attempts.jsonl).

## 58. Three local quantities in a block: the first-born one is allocated first (func_0046FA10, MATCH 2026-12-12)

- Symptom: two local registers swapped (here `self+8` and `c<<3` in v1/v0 instead of v0/v1), and
  no change of statement order or priority moves them.
- Pass: local-alloc, block_alloc. With exactly 2 or 3 quantities in a block it does not call qsort
  but runs `switch (next_qty)` with `qty_compare (0, 1)` and `qty_compare (1, 2)`. Those compare
  quantity numbers, not positions in qty_order. With 3 quantities the swaps of positions 0 and 1
  cancel out, so the result is [0,1,2], [0,2,1] or [2,1,0]. Quantity 0 (the first born) is first
  unless both later quantities beat their predecessors. The same switch in the suggested-register
  pass uses qty_sugg_compare.
- Lever: change which value is born first. Here a pointer to the sub-struct that holds the array
  (`Sampling *sampling = &self->sampling`) puts `self+8` before the index shift.
- Same function: `a[c][1]` on a member array is addressed as base + (c*8+4), which cse cannot match
  with `a[c][0]` = base + c*8. combine then splits it into c*8 + base after cse2, so the retail code
  computes `&a[c]` twice. A `trap_if` (divide-by-zero check) is a dependence for later memory
  loads: computing a pointer before the divisions lowers the trap's priority.
## 59. Tail of a long straight-line block: local-alloc chains and the last store (func_004A81A8, 2026-12-12)

These levers closed func_004A81A8 with the GS register writes as `do { } while (0)` statement macros.
That macro shape is the module's (func_004A9470, func_004A9ED8, func_004A6140, func_004A4CF0 and
func_004ABB88 use it and none matches with plain braces), which is the evidence discussion #99 asks
for; with plain braces or an inline function 004A81A8 is 365 aligned diff-lines off.

- A value chain (shift, mask, shift, subtract) is one local-alloc qty with priority
  floor_log2(refs) x refs / span. To push a high-priority chain below another, declare its last
  step later in the source (here `int pages_h` after the param[22] store). The span grows and the
  registers of the other chains move up. Moving the declarations of earlier steps changes nothing.
- When two insns tie on priority in sched1 and sched2, luid decides. A single step of a chain can
  go earlier by naming it as its own local next to its input (`u64 page_y1 = y1 >> 5;`) while the
  consumer stays late.
- Among stores through one pointer, the last one in the source carries the pointer's REG_DEAD.
  That gives it one less register weight, so sched1 issues it first among equal-priority stores.
  Through the order after sched1 this decides which reload register a spilled value gets later
  (tex0_tag: $a1). Sweep the order of the tail stores. Here 6! orders took the miss from 4 to 0.
- `!(int)((x1 >> 6) - page_x & 1)` on the untruncated 64-bit difference gives andi+bnez on the
  doubleword. The same test on the int `pages_w` adds a truncation.

## 60. Argument moves before a call swapped in the delay slot: the callee's return value (func_003FFD10, 2026-12-12)

This closed the alias form of func_003FFD10 (local pointer aliases keep the work vectors' frame
addresses in saved registers). The aliases were not accepted (PR #132), so the function is a near
miss in the natural form. The rule below holds on its own.

- Symptom: `daddu a0,v1; jal; daddu a1,v0` in retail, but `daddu a1,v0; jal; daddu a0,v1` in yours.
  sched2 ranks the two argument moves on how many insns depend on them. The a1 move had one
  more: an anti-dependence on the next `addiu v0, ...`, which comes after the following call.
- Fix: check whether that following callee returns a value. func_005F5268 (in-place vector
  subtract) returns its first argument in $v0. Declared as returning `Vec *`, its call sets $v0
  and clears the earlier readers of $v0. The moves then tie, and luid puts a0 first.
- A `void` prototype for a function that really returns something hides a set of $v0 from the
  scheduler. Read the callee's asm (`match.py asm`) before you trust a void prototype.

## 61. Loop address split (base+K) + (i*stride + C): the struct the array sits in decides K and C (func_0046D100, near miss 2026-12-12)

- Symptom: in a loop over `obj->arr[i].f`, retail keeps two loop-invariant bases such as
  `self+0x14`, `self+0x18` and adds an index giv `i*24 + 0xD80` per field. Yours gets the same
  shape with other constants (`self+4`, `self+8` and `i*24 + 0xD90`), or a single pointer giv.
- Pass: the split is already in the expanded RTL (00.rtl), not made by loop.c. With the array
  directly in `self` the index constant is the array offset plus the offset of the field loaded
  first in the loop. With the array in a member struct at a nonzero offset (here the decoder
  object at `self+8` that the callees receive), the split follows that member.
- Lever: try placing the array inside the enclosing member struct (`self->decoder.comps[i].dc`).
  Check in a small harness first: one loop, the same offsets, `-S`, then grep the constants. Here
  `struct J { char pad[8]; Inner in; }`, with the array at Inner+0xD7C, gave exactly retail's
  `+20/+24` and 3456.
- Same function: loop.c hoists `reg = const` movables only when threshold * savings * lifetime >=
  the loop's real insn count. Two equal constants in the loop (savings 2, lifetime 2) were hoisted
  at 194 insns and not at about 260. A hoisted constant that gets no hard register is
  rematerialised by reload, and its reload register comes from reload's rotation (v0, v1, a0, a1,
  ...). This changes every later reload register in the function.
- Same function, error exits inside a loop: an inline `{ fail; return 0; }` copy picks up
  values that cse already knows. Here its `failed = 1` reused havePending's 1, which then came
  back as `lw` from the stack slot. A label at the copy with only one user does not stop this:
  cse follows a jump to a label that has one use. Two users (each marker check jumps to the
  other copy's label) make cse start fresh, and the constant becomes a plain reload.
- Reload registers rotate (v0, v1, a0, a1, ...), skipping any register live at the insn. The
  rotation runs through the function in insn order, so moving one reload changes the registers of
  every later block. Line up the original's spill loads and constants in order: a single phase
  step usually means one reload too many or too few earlier, or blocks laid out in a different
  order.
- A retail `beq -> X; b Y; <delay>` cannot come from reorg: reorg fills delay slots before
  relax_delay_slots would invert it. jump2 inverts every conditional jump over an unconditional
  one (jump.c, "conditional jump jumping over an unconditional jump"). So the b was left over
  from a partial cross-jump, with at least one insn of the copy remaining before it.
- The common form of that shape is `if (c) return K;` written as a jump-around: `v0 = K` sits
  between the beq and the `b ret`, so jump2 does not invert it, and reorg then moves `v0 = K`
  into the b's delay slot (the ELF has ~170 matched instances, e.g. 004806B0). When the leftover
  is not the return value (0046D100: `li v1,1` that the shared tail stores), the copy it was cut
  from must have differed from its partner at exactly that insn. find_cross_jump stops at the
  first unequal insn walking back, or at a label on the jumping side only.
- `-freorder-blocks` is not on at -O2 in ee-gcc 2.96, although toplev.c in the reconstructed
  source enables it. `-da` writes no bbro dump, and the output only changes when the flag is
  passed explicitly.
- **bnel where retail has bne with the same delay insn taken from the target** (0046D100): the
  fall-through's next call can throw. reorg's opposite-thread liveness
  (find_dead_or_set_registers) stops at any insn that can_throw, which includes a call without
  a REG_EH_REGION 0 note, even under -fno-exceptions. A register that the call would clobber
  then looks live, and the slot is annulled. Declare the callee `throw()` (the unit's matched
  sources do).

## 62. Loop ends shared across loops: end-pointer variables, gcse PRE and spill-slot order (func_00572D98, MATCH 2026-12-15)

Info-ZIP huft_build in Polyphony's pointer style (libstream). Four levers, each confirmed by a
single-change judge run:
- **Spill slots follow pseudo numbers (confirms section 9).** No pseudo was spilled during
  reload (no `now on stack` in `.20.greg`), and the slots came out in pseudo-number order.
  gcse PRE always stores the shared value in a new reaching register (gcse.c `pre_delete`:
  `gen_reg_rtx`), numbered after every pseudo made at expansion. So a value written as
  `X + n` in three loops (here n*4 for `b + n` and `v + n`) gets the last spill slot, and that
  slot then moves all the others.
  If retail spills it before a user variable, the first computation was an expansion temp that
  PRE did not replace: `unsigned *end = b + n;` before the count loop gave retail's order. A
  variable declared at its first use (`int y = 1 << k;`) is numbered after the temps above it.
- **One end register for a loop's guard and its body** comes from an end-pointer variable. A
  `for` loop whose condition is `p != c + len` expands that condition twice (guard and bottom
  test), and PRE adds a copy between the two registers. Writing `unsigned *cend = c + len;`
  before the loop removes the copy.
- **Each loop with its own pointer register = its own pointer variable.** A loop that walks a
  parameter directly (`for (val = 0; b != bend; val++) ... *b++`) puts the pointer in the
  parameter's register. A copy `p = b` leaves `b` live and adds a move.
- **Init order of independent sets before a loop = source order.** sched1 takes ready
  insns of equal priority in luid order. Retail's `h, i, q, w` order fixed the last four lines.

## 63. One shift temporary serializes a block; a test value kept in a user variable (func_004719F8, MATCH 2026-12-15)

The JPEG decoder's IDCT (IJG jidctfst.c form). Two levers, each confirmed by a single-change judge run:
- **A run of independent computations that retail issues strictly one after another** (here the
  eight pass-2 outputs, each in `$v0`/`$v1` with its store before the next one starts) comes from
  one pseudo they all assign. libjpeg's `RIGHT_SHIFT_IS_UNSIGNED` macros write every shift through
  `shift_temp`. Reusing that one variable gives sched1 anti and output dependences between the
  outputs, so it cannot interleave them. Writing the shifts as plain expressions let sched1
  interleave them (instruction-order distance 96; with the shared temporary 15).
- **A comparison value in a call-clobbered register that local-alloc would put in `$v0`** is held in
  a user variable used elsewhere. `if ((a | b | ...) == 0)` makes the OR chain one local-alloc
  quantity (tied pseudos, first free = `$v0`). Retail had it in the register of `tmp0`, set again
  right after the test: `tmp0 = a | b | ...; if (tmp0 == 0)` makes it the global pseudo of `tmp0`
  (144 to 40). `tools/oracle.py trace` shows the tied local quantity directly.
- The last swap (`output` and `tmp1`, priorities 5572 and 5669) closed by the libjpeg spelling of
  the pointer steps at the end of both paths. The two extra references are enough to reorder them.

## 64. Store order behind a repeated division: the duplicate trap_if is a sched1 barrier (func_00470DF0, MATCH 2026-12-15)

- **Shape.** A JPEG setup loop writes three quantization tables per index: luma to q0, chroma to q1
  and q2. Retail stores q0, q1, q2 with the strength-reduced base on q2 (`-0x200`, `-0x100`, `0`).
- **One reused temporary** (`value = luma...; q0 = value; value = chroma...; q1 = value; q2 =
  value;`, the IJG style) gives retail's registers and load order in both quality loops, but sched1
  issues q2 before q1: both are ready in the same cycle and q2 carries `value`'s REG_DEAD, so its
  register weight wins (rank_for_schedule: priority, then weight, then class, dependents, luid).
  Storing q2 first in source fixes the order but moves the giv base to q1 (the base is the last
  address giv in insn order, as combine_givs breaks ties by giv number and the list is reversed).
- **Lever.** Compute the chroma value again for q2 (`value = chroma[i] * scale / 50;` before the q2
  store). cse reuses the quotient, but the second division's divide-by-zero `trap_if` stays through
  sched1; a trap_if flushes the pending memory lists, so it depends on the q1 store and the q2 store
  depends on it, and q2 issues a cycle after q1. The duplicate trap is gone by the final code.
- Also in this function: the tables must be `extern const` (unchanging loads; non-const is 63 rows
  off), and no `int *error = &self->error` is needed: gcc hoists `self+4` itself and every table
  loop takes it as its base.

## 65. Straight-line float code: registers from local-alloc spans, then sched2 ties by sched1 order (func_00422710, MATCH 2026-12-15)

A 50-instruction quaternion step (one basic block, all pseudos local) had every multiply and
expression tree right and still 29 rows off. Three decisions stack up, each fed by the one before:

1. **sched1** orders the block by priority, then INSN_REG_WEIGHT (sets minus inputs dying there,
   computed by flow in *input* order, so it changes with statement order), then luid.
2. **local-alloc** ties an output to its first dying input (the second if commutative), so each
   `a - b + c` sum becomes one quantity from its first product to its store. Quantities go in
   order of floor_log2(refs) * refs / (2 * span) (span in the scheduled order), ties by birth, and
   each takes the lowest FP register free over its span. The four partial sums' order (py $f0,
   px $f1, pw $f2, pz $f3 in the original) is just the order of their spans.
3. **sched2** reorders with the allocated registers; among equal-priority insns the luid (sched1's
   output order) decides, which fixed the order of the final `b*q` / `a*p` multiplies and adds.

No statement or declaration order satisfied all three. The lever was a source shape: the `b*q`
products written as their own locals before the product sums (`float bx = b * x; ...`), then
`t.c.x = a * px + bx`. That moves the four `b*` multiplies in the input order independently of
the `a*` ones. How it was found: replay sched1 with tools/schedsim.py, feed the order into a
local-alloc model (build/work/422710/an/lalloc.py, exact on two real compiles), recompute the
register weights for each candidate input order, and search orders for the original's registers
plus the luid constraints sched2 needs. 198 model hits, 51 compiled to MATCH.
