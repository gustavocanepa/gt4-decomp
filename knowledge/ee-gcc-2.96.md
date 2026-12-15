# Sony ee-gcc 2.96 (build 001003-1), -O2 -G0, C++ front end

How this compiler shapes code. Valid for any game built with it. Each rule: when the assembly
shows X, write Y. "(probe)" marks rules re-checked by compiling the C++ shown with our compiler.

## Basics: types, ABI, reading the listing
- Sizes: char (signed, `lb`), short 16, int 32, `long` 64 (`daddu`/`ld`/`sd`), pointers 32, float
  in FPU, `double` is soft-float. `sizeof(long) == 8` (probe): use `s32`/`int` for 32-bit values.
- Integer args: `$a0-$a3` then `$t0-$t3` (8 registers); a 9th arg goes to `0($sp)` of the caller
  frame. Float args: `$f12, $f13, $f14...` consecutively, independent of the integer count.
- A register not written before a call still holds the caller's own argument: the callee receives
  it unchanged, so pass that parameter through. Read which registers each call actually sets.
- Each file declares its own externs with extern "C": if the caller sets fewer argument registers
  than the callee reads, declare the callee in this file with only the arguments this caller sets.
- `daddu rd, rs, $zero` is a plain register copy (`move`), `daddu rd, $zero, $zero` is `= 0`;
  neither means 64-bit arithmetic. `addiu rd, $zero, K` is `= K`.
- `sd`/`ld` of `$s*`/`$ra` are the prologue/epilogue (64-bit saves), not data. Saves sit above the
  locals: `$s0` lowest, then `$s1`..., `$ra` highest. Bytes below the first save are locals or the
  outgoing stack-argument area (stores to `0($sp)` just before a `jal` = 9th+ argument).
- Frame bigger than C needs = a local array/struct the original declared; frame too big = a local
  or a parameter the original did not have (or a call whose stack argument you invented).
- `beql`/`bnel`/`bgezl` (branch likely) come from the compiler, not from special source constructs.
- Real `nop`s the compiler emits on its own: 2-3 `nop` padding inside a very short loop before the
  back branch (R5900 short-loop workaround), and 2 `nop` between an `mtc1` and a dependent `div.s`.
  Write the loop/division plainly; never try to reproduce those nops.
- An empty `jal`/`jr` delay slot (`nop`) only means nothing eligible was available; it is not a
  source construct to imitate.

## Register allocation and temporaries

See [Loop-carried copies (LIMELIGHT)](ee-gcc-2.96-limelight.md) for native probes
of cross-block copy propagation, independent CSE2/combine substitution,
and late copies from non-replaceable induction variables.

- Register allocation and instruction order follow statement order: if only a few instructions
  differ, try reordering statements, introducing or removing a temporary, a pointer variable for a
  sub-struct, an inline helper, a different loop form, or signed/unsigned types.
- **A constant and a loaded value in swapped `$v0`/`$v1` that no statement order fixes** (both
  local pseudos, the constant hoisted by sched1 so it outlives the load): write the body as a
  static inline taking the constant as a parameter (`set_(2, mask, notify, target)`). The inlined
  parameter changes the pseudos' lengths and so their priority (0055C398: 8 off to MATCH; it did not
  help its sibling 0055AA28, where the swapped pair is two loads).
- Saved-register (`$s0`, `$s1`...) order is decided by priority = uses*log2(uses)/live length, not
  by declaration order. To swap two `$s` homes, change real uses or lifetimes, not declarations.
- To push a value to a higher `$s` register: end its live range later or give it fewer uses; to
  pull it lower: assign it later (after the early-return checks) or use it more often.
- A named pointer local the original only dereferenced (`next = n->next; n = next;`) becomes an
  extra user variable and shifts every other register; write `n = n->next` / `n->next->x` instead.
- A copy `t = param;` never survives inside one straight block (CSE merges the two). A retail
  `move` between two registers holding the same value needs a join in between or a later use of the
  older value.
- Two equivalent forms of one value in different registers: use the expression the original used.
  `entry = &tbl[i]; entry->a` and `tbl[i].a` give opposite `addu` operand orders (base first vs
  index first); match the order in every `addu` of the function.
- `*(p + i)` vs `p[i]` on byte arrays and `base + i*size + off` vs `((T *)(base + off))[i]` also flip
  `addu` operand order or constant placement; mirror the retail operand order.
- `table->arr[i].a` and `table->arr[i].b` (array embedded in a struct) give two address registers
  plus a `daddu` copy; `T *arr` member (`p->arr[i].a`) gives one. Pick the struct layout accordingly.
- Byte-array member indexed by a variable: `addu $v0, $idx, $base` (index first) is `p->b[i]` with
  `u8 b[]` declared in the struct; m2c's `*(u8 *)(p + i + 0x14)` gives base first. Five 64-127 B
  misses on func_00359510's table matched this way (func_00364D20, 00344C88, 00365248, siblings).
- **Indexed address whose sum lands in the base's register** (`addu $a0, $a0, $v0` / `addu $v1, $v1, $v0`
  with the index product second, where mine has `addu $v0, $v0, $a0`): the original computed the
  element address in its own statement: `E *e = p->arr + i; e->x = v;` or `s8 *e = base + i * 0xEC;`
  then `*(f32 *)(e + off)`. Inline `p->arr[i].x` / `M2C_FIELD(base + i*size, ...)` never matches.
  11 functions (func_004082F0, func_003F3A28, func_00344DA8 family, func_001D33B0).
- m2c lists stores in their scheduled order; the source wrote them in field order. A run of stores
  after a call (constructor bodies: base ctor, vtable pointer, then members) matches when written
  vtable first and then by ascending offset (12 functions, e.g. func_001C74B8, func_001FD2A8);
  if not, permute the run (build/auto/small64/perm.py tries every order).
- m2c drops a constant offset kept in a saved register: retail `addiu $s0, $a0, 0x2C` in the prologue
  and loads/stores at `0($s0)` while the draft reads `M2C_FIELD(arg0, s32 *, 0)`: write
  `s32 *h = (s32 *)(arg0 + 0x2C);` and use `*h` (handle setters/getters around func_00328660 and
  func_003284E8, 11 functions; func_003BE128).
- Factory registration `p = func_00326750(size, 4, D_x); ctor(p[, arg1]); sp[0] = p; reg(arg0, sp);`:
  m2c shows `reg(arg0, sp, p)`; the call takes two arguments and p goes through the stack struct
  (23 functions in one pass with build/auto/small64/factory.py).
- m2c's falling-pointer fill loops (`*p = K; p -= 4;` on an `s32 *`, scaled wrongly) are
  `for (i = N; i >= 0; i--) a[i] = K;`; when the constant's `lui/ori` must precede the counter,
  hold it in a local assigned earlier (func_003BB9A0).
- A function ending in a plain void call compiled as C gets `j` (sibling call); retail `jal` +
  epilogue there means C++ (func_003D8A60, func_00107328: same body as .cpp matched).
- m2c splits a stack struct's first word into a separate `sp0` local (`daddu $a0, $s0` where retail
  has `lw $a0, 0($sp)`, or `daddu $t0, $v0` where retail stores `sw $v0, 0($sp)`): declare one
  `s32 sp[4]` and use `sp[0]` (func_00229F88, func_00306980).
- Callee-saved register count too high: you cache a pointer/field across a call that the original
  reloaded after the call. Reload it (write the field access again) instead of keeping a local.
- Callee-saved register count too low: the original kept a value live across the call (a local
  computed before the call and used after it); hoist that computation before the call.
- One variable reused for two unrelated roles is one pseudo; two locals get separate registers.
  Reuse only when the retail registers show one home for both values.
- A temporary shifted from `$v0` to `$v1` (or back) right after a call whose result is ignored:
  the callee's declared return type is wrong. Declare it `void` vs `s32` per its real definition.
- A narrow parameter (`u8`/`s16`) is masked on entry (`andi 0xff`, `sll 16; sra 16`) when used; if
  retail has no mask, the parameter is `s32`/`u32`.
- A `dsrl` (64-bit shift) on an argument then `andi` = shift of a `u8`/`u16` parameter; a `u32`
  parameter gives `srl` (probe: `(c >> 3) & 0xF`).
- `s32 v = (u8)field` copied into a 32-bit local before `v == 1 || v == 2` avoids an `andi 0xff`
  and lets the compiler emit `addiu -1; sltiu 2`.

- A copy of an argument register made at entry (`daddu $v0, $a0`, `mov.s $f0, $f12`) while the
  original stays live into a later call = the body is an inline helper and the call passes the
  caller's own value: `play(a, &a->tab, c, t)` with `play(Anim *self, Entry **tab, Ctx *c, float t)`.
  Before chasing such copies, read the callee's matched source for its real prototype: extra
  arguments (here an `int x` in `$t1` and `float t` in `$f12`) explain registers that look dead
  (00474568).
- A parameter or local stored to the stack on entry (`sw $a1, 0($sp)`) and reloaded later in a
  function with no calls = its address was taken by an inlined reference helper. A pass-through
  `static inline const int &ref(const int &x) { return x; }` around the uses in one condition
  (`if (ref(cur) != 0 && ref(want) != ref(cur))`) gives the slots and keeps the test as branches;
  an inline `bool ok(const int &, const int &)` gives the slots but evaluates the test to a value
  (00430A58).

## Statement order and scheduling
- **Element 0 of a local vector accessed as `0($sN)` and elements 1/2 as `0x54($sp)`/`0x58($sp)`,
  with loads and stores interleaved strictly in source order** = the code goes through pointer
  locals (`f32 *u = up, *uy = &up[1], *uz = &up[2];`, like `d`/`dy`/`dz` for a negated vector).
  Pointers that get no saved register are rematerialised by reload as `sp` offsets, but in sched1
  they are unknown-alias pointers, so every load waits for the earlier stores. Where such a pointer
  is declared matters: declared before an inline setter, cse rewrites the setter's store through it
  and the following stores pick up output dependences (func_0037D620: `uz` declared after the
  setters fixed the last 4 rows).
- **Constants built only after earlier stores, never hoisted above them** (e.g. a GIF tag's
  `ori 0x8000; dsll32` after the Packet bookkeeping `sw`s), = the later statements sit in a
  `do { ... } while (0)` block, a packet macro's body. Its loop notes make the block's first insn a
  sched1 barrier, so nothing moves across it in either direction (004A9020, 004A90A8, 004A9108,
  004A1FA8, 004A3910; without it 12-26 off). Pointers the original computes early (the tag's
  `q = p + 4`) are computed before the blocks; a trailing `dirty |= bit` can be a block of its own.
  The GIF tag value itself is the SDK's `SCE_GIF_SET_TAG(nloop, eop, pre, prim, flg, nreg)` with an
  `int nloop` (a u64 one swaps the `or` operands). In the same family, `p = c->top; p -= 4;
  if (flag) p -= 8;` keeps retail's separate -0x10 / -0x20 adds; `c->top - 4` folds them to -0x30.
  The same barrier keeps a register copy below a call: sched1 moves pseudo copies across calls
  freely, so `call(); do { } while (0); for (i = 0, mode = flag; ...)` keeps `mode = flag` after
  the call (005B31F8, ee-gcc2.9-991111).
  It also pins stores that alias analysis lets sched1 move: a store to a distinct symbol (a
  written-out local static's `guard = 1` hoisted above the object's field stores) stays put
  when it and the registration call after it share one block (00329530); a list entry's
  `state = 0` stays after the unlink stores (004AA6B8). A local's initialiser can sit in a block
  of its own (`Buf *buf; do { buf = &s->buf; } while (0);`) to keep it last before an entry
  jump, where reorg puts it in the delay slot (00558038). `regsearch.py` tries both wraps.
- **A count-down loop `li N; ... addiu k,-1; bnez k` over an ascending `for (i = 0; i < N; i++)`**
  (instead of the known-iteration `li N-1; bgez`): loop.c must see the bound as a register. A local
  `c = N` is not enough (gcse CONST-PROP puts N into the bottom `slt`, the `.08.gcse` dump says so);
  setting it again inside the loop body (`... n++; c = N; }`) gives c two live sets, gcse leaves
  it, loop.c reverses with the register start and cse2 folds it back to `li N` (003D25B0).
- **A call followed by an explicit `return;` becomes a tail call (`j`); one that just falls off the
  end of the function through an `if`/`else` stays a `jal` plus the shared epilogue** (003D25B0).
- **`jal f; daddu s0, v0; beqz v0` (the test reads $v0, the kept copy is only returned later)** =
  the callee returns a one-word struct (`struct Result { int value; }`), stored to a local and
  tested through an inline `status(const Result *const x)`, returning `result.value` on the error
  path (001CDE38, 001CDCC0, as the earlier 001CCC98). A plain `int r = f(); if (r)` tests the
  saved copy (`beqz s0`).
- **Reorg never moves a volatile store into a delay slot.** A `beql` whose likely slot holds a
  store from the branch target (`beql s1, zero, L; sw zero, 0x204(s0)`, the target block deleted)
  needs that store to be a plain one: with a volatile struct pointer, write that one store through
  a non-volatile cast (`((Spr *)spr)->base = 0; goto done;`) and keep the rest volatile (004A1AB0).
- **A loop whose test loads into one register and copies it to the loop variable in the branch
  delay slot** (`lw v0, 0(p); bnez v0; daddu a1, v0`) = `while (p[0] != 0) { code = p[0]; ... }`:
  CSE merges the body's reload with the test's load. Loading `code` in the for header or the
  condition gives a direct `lw a1` (00586AE0, 991111).
- **SDK stores that keep source order around a stored `$gp`** (`daddu v0, gp; sw v0, 0x18(s2)`
  followed by the other stores unchanged): every field is `int` (pointer or `void *` fields let
  sched1 move the int stores past the gp store) (00590FD8).
- m2c lists its temporaries in its own order, not the original's: when the first differing lines
  are loads from another base register (`lw $v0, 0($s4); lw $v1, 4($s4)` before mine's
  `lw $s1, 8($s2)`), move the statement computing from that base first (a `size()` of the source
  before the destination's begin/end: func_00335248, 17 -> 6 differ with the address fix).
- Independent stores are scheduled, not emitted in source order: among equal-priority stores the
  one that is the last use of a register tends to go first; try moving the last-use statement.
- A store fed by a constant needing `lui/ori` (or `lui/mtc1`) is issued early regardless of source
  position; reorder only the cheap ones.
- The store in the `jr $ra` delay slot is the scheduler's leftover, not necessarily the last C line.
- Two adjacent loads/stores swapped vs retail: check the declared types first. A load can move above
  a store only if their types cannot alias (int vs float vs pointer vs struct). Use the data's real
  type (`f32` vs `s32` field, `T *` vs `void *`/`s32` for pointers).
- A table really in read-only data should be declared `const`; this removes false dependencies and
  changes which of two loads is issued first.
- A global reloaded after a store through a pointer: the store's type may alias it. If retail does
  not reload, try a typed struct field (`w->a = v`) instead of `*(s32 *)(p + off) = v`.
- Struct copy then field stores: a later store whose type occurs inside the copied struct waits for
  the copy; the member types of the copied block decide what may be hoisted above it.
- Stores dependent on a division must follow the division in source order, else they land between
  `div` and the `mflo`/zero check.
- A load in the first branch slot after a call = a local read written right after the call
  (`x = p->field;` before the `if`).
- Reading a field into a local before an unrelated store lets that store fill a later `jal` slot.
- Chained `a = b = v` stores in the opposite order of `b = v; a = b;`.
- `size = a + b; size += c;` keeps each add in order; one long sum gets reassociated.
- `(w + 8) * 16` is folded to `w*16 + 128`; keep `t = w + 8` as its own local if retail adds first.
- When the code depends on unrelated declarations (same function, different code after editing
  externs), the compiler hashed symbol addresses during CSE; try the other natural form or park it.
- A compare computed before a store and tested after it (`sltiu $v1, old, 1` before `sw new`, then
  `beql $v1`) needs the flag as its own local before the update: `int first = p->n == 0; p->n++;`
  (or `int last = --p->n == 0;`); testing `old == 0` after the store folds the compare into the branch.
- Interrupt control (`ei`, Sony's EI()) is a single-instruction intrinsic: `__asm__ volatile("ei");`
  (allowed by tools/asm_policy.py); DIntr() is func_005B72A8 (handle retain/release 003285A8/003285F8).

## Branches, conditions and branch-likely
- **`xori $v0, $v0, 0` on a compare result before a `movn`** (a no-op that no simple test produces) =
  a negated `<=`: `if (!(v <= hi)) v = hi;` (slt plus the `<=` inversion plus the `!` inversion,
  folded into an xori with 0 that combine keeps) (00558DB0).
- **`ori $v1, f, K; xori $v0, c, 0; movn f, $v1, $v0`** for `if (c) f |= K;` = the flag local is
  narrower than int (`s16 f`). With an int `f` the first jump pass already makes the cmove and cse
  drops the XOR (`movn f, $v1, c`); a short `f` is only if-converted in the ce pass, after combine,
  and mips `gen_conditional_move` emits NE as `xor c, 0`, which nothing folds any more. Building `f`
  in compound steps (`f |= 7; f &= ~0x31;`, not `f = (f | 7) & ~0x31`) computes it in place and adds
  refs that lift its global priority (func_0049ECF8).
- **A branch-likely (`beql`/`bnel`) where the original has a plain branch with the same slot**
  (the slot holds the target's first instruction, e.g. the epilogue's `ld $s0`): declare the
  callees `throw()` (a C++ destructor too: `virtual ~B() throw() __asm__("func_ADDR")`). Without
  it reorg sees the register live on the fall-through path and annuls the slot. One `throw()` on
  the call right after the branch was enough (00564990, 00556BB8, both 1 off for several tiers).
  It works the other way too: 00559808 needed `throw()` on the callee to get retail's `bnel`.
  Whenever the only difference is a branch's likely bit, try `throw()` on each nearby callee.
  The mark is per callee, and the right set can be mixed: func_0020EEB8 (3104 B) needed every
  callee without `throw()` (ten exits otherwise became `beql`) except the ungetc func_0020E6F8.
  That one decides a plain slot's *choice*. At a branch target `a1 = c; jal ungetc; a0 = r(slot)`,
  reorg leaves a `(use (a0 = r))` marker, so a0 looks live there. Only when the scan can pass
  the (nothrow) call does its clobber kill a0 again, and then the fall-through's `a0 = tok` may
  fill the branch slot (ours took `a2 = 0`; 2 off to MATCH). Sweep `throw()` one callee at a time
  (traced with gdb: cc1plus has debug info; break at `fill_slots_from_thread` and
  `mark_target_live_regs`).
- **Loop-shape levers found on func_0020EEB8.** (1) `(u32)(c - '0') < N` as a do-while predicate
  emits the body first and gcse's `c - '0'` takes v1. Written as a nested inline
  (`inRange(c, lo, n)` called by `isBin`/`isOct`), g++ emits the check first like the ctype-based
  loops, and the register is v0 as in retail. Single-level inlines, `if`, ranges and `bool`/`int`
  forms changed nothing. (2) A loop exit that returns the call result (`c = get(); if (c == -1)
  return c;` at the top of `for (;;)`) leaves the `v0 = c` copy in the block right after
  `s0 = v0`. Postreload drops it and the branch goes straight to the epilogue. A
  `while (... != -1 && ...)` with a post-loop test keeps a redundant `beq` or if-converts to `movz`.
- **A `b` to the epilogue with an empty slot (`nop`) where ours copies the epilogue's `ld $s0`**
  into it, after a loop whose exit sets the return value: the shared `return K;` block sits in the
  middle of the function, not at the end. Placing `fail: return K;` right after the loop (later
  `goto fail`s jump back to it) gave retail's slot (00522718).
- **Byte tests in `$v1` instead of `$v0`** across a whole draft (`lbu $v1; beql $v1, $zero`) while
  the original tests in `$v0`: the draft is compiled as C, the game as C++. The same body as .cpp
  (`char *` instead of `void *` arithmetic, extern "C") takes `$v0` (func_003A78B8: 31 -> 25 differ,
  all byte tests fixed). Game code near misses with that pattern: switch to C++ first.
- `slt; xori 1` = expression `return x >= 2;` / `!(x < 2)`; `slt; sltiu 1` = early returns
  `if (x < 2) return 0; return 1;` (probe).
- `srl $v0, x, 31` = `return x < 0;`; retail `slti x, 0` instead comes from
  `if (x < 0) return 1; return 0;`.
- `sltu $v0, $zero, x` = `return x != 0;` / `p != 0`. Same from `bool` returns (no extra mask).
- `andi; sltu $zero` (0/1 flag) = `x = 0; if (f & 2) x = 1;`; `srl/sra; andi 1` = `x = (f & 2) != 0;`
  (probe).
- `addiu x, -LO; sltu x, N` = range test `v >= LO && v < LO+N` (probe). To keep two separate `slti`,
  nest the tests: `if (v >= LO) { if (v < HI) ...}`.
- `a && b` with two branches is normal; `(a & 1) && (a & 4)` style bit tests may fold into one mask,
  while nested `if`s keep separate `andi`s.
- `li A; li B; movz/movn` = `x = c ? A : B;` or `x = B; if (c) x = A;` (same code, probe). If the
  `movz`/`movn` choice or the `li` order is reversed, flip the condition (`c == 0` vs `c != 0`).
- `move; movz` with two registers = `return c ? a : b;` (probe).
- A rotated loop (entry test `beqz n`, body, test at the bottom, strength-reduced pointer) that a
  `for` refuses to give (g++ leaves `b` to a top test): write `j = 0; if (j < info->n) do { ... j++; }
  while (j < info->n);` (func_00353218). Index into 0xEC-byte records through a block-local pointer
  `u8 *w = p + OFF + j * 0xEC;` to get base-first `addu $v0, $s1, $v0` (func_00352C90).
- `sltu $v1, $zero, b; xori $v0, a, 0x0; movn flag, $v1, $v0` = `if (a && b) flag = true;` (bool
  flag, int/bool a, b set 0/1 earlier); `if (a) flag = b;` or `flag = a && b;` drop the `sltu`/`xori`
  (func_00352C90).
- `andi t, v, 0x80; xori t, t, 0x0; movz` on a value built from bytes (`(p[1] << 8) | p[0]`) =
  `(v & 0x80) > 0`; `(v & 0x80) != 0` (also `!!`, `?:`, `== 0x80`, `(v >> 7) & 1`) lets combine use
  the bytes' known zero bits and narrow the test to `dsrl lo, lo, 7` of the low byte (func_004CA278).
- Nested countdown loops in a constructor (`k = N-1 ... bne k, -1`, an empty loop padded with nops,
  constants re-materialised per inner loop) are g++ vec-init loops: build the arrays with
  `new (p) Holder;` where Holder's members are arrays of small classes with inline ctors; set an
  element's vptr first through a base class ctor. A `Blank() {}` element loses its empty loop; give
  Blank an implicit ctor via a member `Inner i;` with `Inner() {}` (RacePhotoDevelop__structor_0).
- `lui $x, 0x62; addiu $x, $x, -0x7A78` is 0x618588 (the low half is signed): name the global
  from the sum, not from the `lui` (mUpdateContextPS2__virtual_64 matched only after that).
  A global `{ T v[2]; int cur; }` addressed as `lw 0x78(base)` from the array start is read through
  an inline member (`View *current() { return &v[cur]; }`) on a struct nested in the global.
- Store order in a run of zero stores comes out rotated (the last source store is scheduled first):
  write the run so that its first store in the original is last in the source.
- A ternary or `if` whose arm reads memory (`p->x < 0 ? -p->x : p->x`) is never turned into
  `movn`; it stays a branch-likely with the arm in the slot. A local temporary instead gives `movn`.
- `bc1tl/bc1fl` with `neg.s` in the slot = `a < 0.0f ? -a : a` (probe).
- `bltzl` with a fallback constant in the slot: `if (a + b < 0) x = K; else x += b;` (the sum is in
  the condition, both arms store).
- Taken-only (`...l`) slot holding a load that would be invalid on the other path (e.g. through a
  maybe-null pointer) = a natural `if (p == 0) {defaults} else {p->...}`. Do not force it.
- Inverting an `if`/`else` (testing the opposite condition, swapping arms) flips `blez`/`bgtz`,
  `beq`/`bne` and often turns a plain branch into branch-likely or back. Try both orders.
- `if (x < 0) { d = -1; x = -x; } else { d = 1; }` gives `bgezl; li`; testing `x >= 0` first gives a
  plain `bgez`. The tested condition's polarity follows the first-written arm.
- `daddu $v0,$zero,$zero` in a branch slot = early `return 0;` at that site; a `result = 0;` local
  at the top gives a hoisted zero instead. Choose per retail.
- Separate `return 1;` exits keep one `li $v0,1` per branch site; one merged return removes them.
- One shared `jal` whose argument is set in a branch slot (`bne; daddu $a0,$zero,$zero`, then
  `li $a0,1`) = both arms written in full: `if (c) { f(1); return 1; } f(0); return 1;`.
- A nullable-result pattern `if (f() == 0) { ...; return N; } return 0;` gives `bnel` with zero in
  the slot; `if (f() != 0) return 0; ...` gives plain `bne`.
- One-word `bne` vs `bnel` before a call path may depend on whether the callee is defined earlier
  in the same file (known not to throw). We compile one function per file: park such residuals.

- Drafts m2c could not write (empty bodies, "2 of 2 differ") are mostly small `switch`es and float
  clamps; decompile from `match.py asm`. The switch shape is visible in the compare tree: write
  every case the tree tests even when bodies are equal (`case 2: return x; case 3: return x;` keeps
  two compares, `case 2: case 3:` merges them), add empty `case 0: break;` arms and an explicit
  `default:` (`case 2: default:` for a shared tail) until the tree matches (func_00430BC0,
  func_003AFD78, func_00472A78, func_00472758: case -> `extern char D_x[]` string returns).
- A store duplicated at the end of both arms (`jr; sh` twice) is written in each arm; one store
  after the if/else gives a branch-likely into a shared tail (func_00350F48).
- **The same flag tested twice, the second test kept at the join (`bnez v0, L; ... L: beqz v0`)**
  where yours threads the first branch past the second (or drops the second test): read the flag
  through an inline accessor in the first test (`static inline s32 mode(char *s) { return
  s->b1D0; }`, `if (!mode(self)) {...} if (mode(self)) {...}`). Two plain reads let cse1 merge
  the loads and turn the second test into jumps on every path; the inline's structure stops
  that, and later passes still reuse the loaded register (no reload, no `andi`) (func_0037D620).
- A 64-bit `ld`/mask/`or`/`sd` on a struct field is a bitfield update through a struct copy:
  `B t = *(B *)(p + off); t.b = 1; t.c = 0; *(B *)(p + off) = t;` (func_00374470); direct
  bitfield stores give `sb`.
- **`xori $v0, k, C; movz flag, $one, $v0` (immediate xori, the 1 hoisted out of the loop)** for
  `else if (k == C) flag = 1;` = the `k == C` test is a value (a bool inline helper,
  `return a->kind[i] == C;`), not a branch condition (00465078). As a branch, the compare constant
  is forced into a register (`(set k1 C)`), the jump pass's cmove reuses it and cse merges it with
  the cmove's own `1`, giving `xor $v0, k, $reg`. As a value it expands as scc (`xori` + `sltiu`,
  both immediates); combine folds the `sltiu` into the `movz` condition.
- **Two direction tests that retail threads and copies (`lbu $v1, f; bne $v1, K, L; daddu $a0,
  $v1` with later tests on `$a0`, a separate reload of another field on the threaded edge, and two
  `x = -1` stores kept apart)** = every test reads the field straight from memory (`self->d == 1`
  each time, no local) with the constant set before the first test (00465078). thread_jumps (right
  after cse) only matches temporaries, not user variables; GCSE then turns the later loads into a
  copy of the first load placed before the first branch, and that copy takes the branch's delay
  slot, so reorg no longer merges the reload and cross-jump no longer merges the tails. A local
  `unsigned char d = self->d;` gives one register, a hoisted reload and cross-jumped stores. The
  switch that re-reads the field afterwards must still be its own `int previous = self->d`.

## Loops
- **Three induction registers in a 24-entry pool walk** (`$s0` += size field pointer, `$s1` countdown
  from n-1, `$s2` += size byte offset with `addu $a0, base, $s2` for the call), where `$s1`/`$s2`
  are set before a preceding call and `$s0` after it: the countdown and the offset are the
  source's own variables initialised up front (`off = 0; i = n - 1;`, in that order for the
  homes), the tested field is read through the global array with a separate index (loop.c
  reduces that one), and the call argument is `(T *)((char *)pool + off)` (005596F8).
- Counted loops: write the loop the way a programmer would, e.g. `for (i = 0; i < 125; i++)
  v = f(&obj->elems[i], v);` over an array (or `p++` as its own statement). The compiler itself
  turns it into a down-counting register plus a pointer stride; reproducing that counter by hand
  with do/while or `p++` inside the call puts the decrement in the wrong slot.
- Down-counter ending in `bgez`/`bgezl` (count starts at N-1) = ascending `for (i = 0; i < N; i++)`
  whose `i` is only the exit test (probe).
- `bne`/`bnel` against a constant held in a register (`li $s2, 3` before the loop) = `i != 3`
  (probe). An up-counting `slt`/`bnez` counter = `i < N` where `i` is also used in the body.
- Branch-likely loop closer carrying the first load of the body in its slot is normal rotation of
  any `for`/`while`; write the plain loop.
- Saved-register exchange between cursor and index: the original indexed (`p[i]`, `out[count]`)
  instead of advancing a cursor (`*p++`), or the other way round. Try the other form.
- Guard + `do/while` (test duplicated at top and bottom) is how a plain `while`/`for` compiles. A loop
  that keeps a `b` to a test at the top usually has a call in its condition or a `break` early in
  the body.
- `b` into the middle of the loop landing on a call: priming-read loop,
  `n = find(); while (n) { work(n); n = find(); }`.
- List walk `for (n = head; n != 0; n = n->next)` vs `while`: same code; the difference is where you
  load fields: read the second field into a local before testing flags to fill the closer's slot.
- Loop initializers fill the delay slot in source order: `for (j = 0, p = base; ...)` vs
  `for (p = base, j = 0; ...)`.
- A loop `for (...; cursor += 8)` that advances the call-result register itself: keep one variable
  for the cursor (`cur = f(); base = cur; cur += hdr;`), not two separate pointers.
- Biased negative offsets in a loop (`-0x1C($s0)`): pointer advanced alongside the counter with the
  loop starting at 1: `for (i = 1; i < n; i++, p++)`.
- A loop around the final call (even one iteration) keeps that call `jal`, never `j`.
- Peeled first iteration (its tests folded for `i = 0`) and then an unrotated loop
  `i++; tests; body; b top` with the body's store in the `b` slot = `for (; i < N; i++) { if (a && b)
  { body } else break; }` with `i = 0` set at its declaration. With `i = 0` only in the for-init the
  guard keeps an unfolded `slt`; with all tests in the for condition the loop rotates to `bnel`
  (004478F8).
- A base address built before a loop and copied to a second register (`addiu $v1, $sp, 0x10` ...
  `daddu $t0, $v1`) = loop.c hoisted an address the source computes inside the loop: index the
  array member directly (`name.c[i]` through a union), not through a pointer local made before the
  loop (004478F8). Same for `t->h->e` read inside an inline helper (00449190).
- An up-counting loop that keeps `sll i, 3; addu base, i` (no cursor) and reloads a count field
  every iteration although nothing is stored = no loop optimisation and no GCSE: write the loop
  with `goto` (no loop notes, so no strength reduction) and use `ee-gcc2.96-nogcse`. A second
  register holding a copy of the table base = a second pointer local for the inlined accessor
  (`E *e = h->e; E *ke = e;`). 00449AF8: 30 -> MATCH.
- Two saved registers holding the same stack address in a loop (`addiu $s4, $sp, 0x10;
  daddu $s3, $s4`, one used by some calls, the other by the rest) = a pointer local to the object
  declared just before the loop and used for some of the calls, the object itself (`&b`) for the
  others; loop.c turns the in-loop `&b` into a copy of the pointer. Declared at function entry the
  pointer is set too early; inside the body CSE merges the two (004BE980, 0022BC20).
  If the original leaves the loop guard's `blez` delay slot empty (`nop`) with the `addiu` right
  after it, the pointer is set after the copied loop test: `i = 0; if (i < count) { p = &b;
  for (; i < count; i++) ... }` (0022BC20, 0022BCE0; `for (i = 0, p = &b; ...)` fills the slot).
  The converse: retail's copied loop test `blez n` carrying a load in its slot with `i = 0` just
  before it = the load is the last for-init expression, `for (s32 i = 0, pos = c->pos; i < n; i++)`
  (reorg fills the slot with the insn right before the test); a separate `pos = c->pos;` statement
  before the loop puts `i = 0` in the slot instead (005560C8).
- A load sitting in the delay slot of the `bne` that splits an if/else (`bne ...; lw $a0, 0x24($s2)`)
  may be one load per branch in the source (`if (c) { base = self->p24; ... } else { base =
  self->p24; ... }`): reorg moves the fall-through copy into the slot and deletes the twin at the
  target. In RTL that is one more reference to `self`, enough to swap two close saved-register
  priorities (004BE980: self 3600 -> 4000 over a hoisted `&info` at 3636).

## Switch and jump tables
- `sltu t, k, N; beqz t, default; sll; lw; jr` = jump table: needs about 5 or more distinct case
  labels (probe: 4 cases give a compare tree, 5 give a table). Cases sharing one body count once.
- Table entries that repeat (`L1, L2, L3, L3, L3`) = separate cases with identical bodies that were
  merged afterwards; write each case separately.
- Low cases that do nothing still appear in the table: write them (`case 0: case 1: break;`).
- Compare tree `beq k,1; slti k,2; beqz k; beq k,2; beq k,3` where cases 1-3 land on one body =
  three separate identical `case` bodies (merged later by cross-jumping); `case 1: case 2: case 3:`
  becomes a range test instead (00430A58).
- Compare tree starting with `beq k, 1` then `slt k, 2` = small signed switch (probe); a `u32`
  selector with 0,1,2 gives a linear `beq` chain instead.
- Arms ending `j $ra; li $v0, K` = `case X: return K;` (probe). Arms `b common; li $v,K` converging
  on one return = accumulator: `r = 1; switch (k) { case 0: r = 3; break; ... } return r;`.
- An if-chain of constant results becomes `movz`/`movn`; retail keeping real branches with a stray
  `slti` first = a small `switch` with grouped cases (`case 0: case 2: case 3: return 2;`).
- Two failure tests that both `return 0`, where the second keeps its own `b epilogue; daddu v0,zero`
  block (or `beql` + `bnez` with `v0 = 0` in both slots after a call) = ONE condition,
  `if (a == 0 || f(...) != 0) return 0;`; two separate early returns or a nested `if` lay it out
  differently. Common in the stream library 0x5547e8+ (00567018, 005672E0, 00567338, 00566F10,
  00556DC8). Its status-returning siblings use `if (err != 0) ret = err; else { ret = 0; ... }`.
- Epilogue `ld $s0, ...` BEFORE `daddu $v0, $v1` (and `ld $s0` copied into the delay slots of the
  branches that reach it) = ONE `return ret;` at the very end of the function; a second
  `return ret;` earlier (even with the same variable) puts the `daddu $v0` first and the delay
  slots get the copy. Route the other exits to it: `goto done; ... done: return ret;` (0026f0a8).
- A case laid out after the main path's tail (its stores end in the shared epilogue) while the
  test that reaches it sits in the middle = `goto overlap;` to a label placed after the main
  path; gcc keeps source order of blocks (0026f0a8).
- A chain of field tests ending `beqz last; li v1,1` (slot) `; li v1,2; jr` = one conditional
  expression over the whole chain, `return (a == 0 && b >= 0 && ... && g == 0) ? 1 : 2;`; nesting
  the last test as `if`/`else` or `r = 1; if (g) r = 2;` is if-converted to `movn` (004F0D48).
- `case 1: f(); return; case 2: g(); break;`: the arm with `return;` keeps a sibling `j`, the last
  one falls into the shared epilogue as `jal`.
- Same call written separately in several cases ending `break` can merge into one `jal`; computing
  the argument then calling once changes the whole dispatch.
- Locals shared across switch arms (same register in each arm) are declared at function scope.
  The reverse also holds: a pointer that sits in a different register in each arm is a separate
  block-scoped local per case (`case 2: { int *p = ...; }`, 00552988).
- **Rebuilding a switch from its table (2026-10-10, opus-jtbl, 70 matches):** write the arms in
  arm-address order (gcc 2.96 keeps source order) with the labels the table words give
  (build/scratch/os1c/rdwords.py VADDR N; selector bias from the `addiu` before the `sltiu`).
  The table spans [lowest label, highest label]: when index 0 or the last index points at the
  default arm, that end label was written explicitly (`case 0: default:`); when fewer than ~5
  distinct labels would remain, the interior labels sharing the default arm (or an empty arm that
  just breaks) were written too (`case 1: ... case 5: default:`, 0039ce60, 0039ccf0, 004a5cc0).
  Generators: build/scratch/jtbl/gen_ret.py (return constants/strings/this+K per case),
  gen_acc.py (accumulator `r = K; break;`), gen_native*.py (script natives, Handle temp + vtbl[11]).
- `jr ra; li v0,K` per arm = `case: return K;`; `b end; li reg,K` per arm with the last arm falling
  into `jr ra; move v0,reg` = accumulator `int r = init; switch {case: r = K; break;} return r;`
  (init in the beqz delay slot). A float accumulator (`mtc1 $zero,$f0` at the top) works the same.
- Two identical `return K` arms (explicit cases and `default:`) give `li v0,K` in its own block
  before the epilogue plus a copy in the bounds-check `beql` slot; one merged arm schedules
  `ld $ra` first (003a1030).
- `slti x,HI; beql/beqz ..; slti x,LO; bnel ..` (or `slti 3; beqz; beql x,zero`) testing a two-value
  range without folding into `addiu/sltiu` = a small `switch (x) { case 9: case 10: ... }`; the
  same test written `if (x >= 9 && x < 11)` is range-folded, and `if (x < 3 && x != 0)` predicts
  the branch differently (beqz instead of beql) (003e1c80, 0049d1a0).
- `slti; xori 1; xori 0; movn` = `inlinePredicate() && x < K` where the predicate is a bool-returning
  inline method (`bool isGe() const { return t() >= 13; }`); a plain `&&` is range-folded (00478a18).
- A dead load at the start of an arm (`lbu v0,x; li v0,K`) = `if (f) a = K; else a = K;`: the two
  arms are cross-jumped after reload and the load stays (0039ccf0).
- An arm `b other_arm` landing in the middle of another arm's compare chain is cross-jumping of a
  shared tail: rebuild the full condition per case (`c=='R'||c=='B'||c=='D'` jumping into case 3's
  `c=='R'||c=='D'`, 001d2b50).
- An if/else whose first arm ends in `b` into the second arm's cleanup-call tail (a1/a2 set in the
  arm's own order, `v0 = ret` only in the second arm's `b` delay slot and at the return label) is
  a function returning its struct by value through the hidden pointer, with a `return` at the end
  of each arm (001f38b0, a script Value; `Handle f(void *ctx) return result { ... }`, g++'s named
  return value, since the list must be built in the slot shared by both arms). Mechanism: jump2
  (after sched2) cross-jumps two jumps to the same label only when that label existed before the
  pass. It also takes a label match of a single insn first. So an explicit `Handle *ret` with
  `return ret;` per arm merges each arm's `v0 = ret` into the fail path's and moves both jumps to
  a new label, and the arms never merge. One shared tail after the if/else gives the wrong sched2
  argument order in the last block (the block ends early). With the tail written once per arm and
  the if/else falling through, flow adds a `(use (const_int 0))` after the second arm's last call
  (a call ending a block that falls into a label), and that blocks the match.
- FP registers of a short load/mul/store run swapped (`f1,f0,f1` in retail, `f0,f1,f0` here) are
  local-alloc's order: each quantity is tried first with its life widened by one insn on both
  sides (INSN_SCHEDULING fake birth/death in local-alloc.c), so neighbouring quantities conflict,
  and the one with the shortest life (highest priority) takes `$f0`. Retail had more insns
  inside the first element's life at sched1 that leave no code. In 0037dc78 these were the inits
  of `f32 *vy = &v[1], *vz = &v[2]` pointers used again at the end of the function. With every
  callee-saved register taken they get no hard register, so reload rematerialises their frame
  equivalence as `0x44($sp)`/`0x48($sp)` and deletes the inits. A long-lived address pointer in
  a function that saves s0-s7/fp is a lever that costs no instructions.
- Two argument moves before a `jal` in the opposite order (`a1` before the call, `a0` in its delay
  slot) after another call: the moves right after a call form a post-call scheduling group that
  keeps their emission order (a0 first). Any other insn computed between the two calls breaks
  the group (0037dc78: `f32 *last = self + 0x1A4;` written after the first call, not before).
- FP values computed once and used both as call arguments and in stores at the end of the function
  (angles in degrees, 00382e30): write the expression in the call and again in the store, not
  as a mid-function variable (cse merges them and the lifetimes become retail's). If two such
  chains still swap registers, judge the permutations of the final stores with `match.py
  check-many`: their order sets the deaths, so it decides local-alloc's ties (1 of the 720 orders
  matched, and it was the natural one: angles, then position).
- Order of derived locals matters: computing `type = k & 0x1F` up front (before unrelated stores)
  lets `k` die early and reuse `$a0` as in the original (0049d080).
- `andi 1; andi 0xff; bnez` = `(unsigned char)(x & 1) == 0`-style test; `andi; sltu $zero` flag =
  `int f = 0; if (x & 2) f = 1;` (not `(x & 2) != 0`).
- A run of stores whose order differs per arm: build/scratch/jtbl/perm_cases.py ADDR SRC permutes
  each arm's statements; perm_lines.py ADDR SRC FIRST LAST permutes a line range (00472408, 001d2ca0).
- Library jump tables at .rodata offset 0 (expat `*_cdataSectionTok`, `*_scanRef`,
  `appendAttributeValue`, `big2_entityValueTok`): the gas 2.10 `lw $r, table($i)` bug breaks them;
  `/* compiler: ee-gcc2.96-as2004 */` on the libmatch-emitted source matches (build/scratch/jtbl/libtry.py).
- A base-class vptr store kept right before the derived one, with a 16-byte unused frame slot, is
  a member container built with a default allocator argument (SGI `vector<T, InstanceAlloc>`,
  ee-gcc2.96-stl); with a hand-written member the first vptr store disappears (001d3800).
- 0x70002000 scratchpad switches (004a5fe0, 004a5cc0, 004a4930...): `-fno-gcse` keeps the base in a
  register but our `ori` still fills the bounds-check delay slot; the original behaves as if the
  constant were one unsplit `li` (a 64-bit `long base` keeps lui/ori together but adds daddiu).
- **More switch rules (2026-10-10, opus-jtbl2, 22 matches):**
  - Code shared between arms (one block reached by `b` from several arms, or an arm that loads a
    constant then `b`s into the middle of another arm) is usually cross-jumping of full copies:
    write the whole statement in every arm (`if (0.25f < x) x -= f();` and `if (0.0f < x) x -= f();`).
    The copies also count for register priorities, so they fix s-register swaps (004104b8).
  - Several calls merged into one `jalr` at the end (args set per path, then `b` to a shared
    `jalr`): write each call with its own trailing statements (`cb(...); busy = 0; cb = 0;`).
    The function pointer register (v0/v1) follows the callee's return type: `void` lets v0 be
    reused right after the call; an unused `int` result keeps v0 away (0053c880, 005262b0).
  - A compare tree inside a jump-table function testing `beqz x; bltz x; slti x,9` = a tiny
    `switch (x) { case 0: ...; case 1 ... 8: ... }` (GNU case range counts as one label).
  - Arms each ending `jal f; b epilogue` in a function that looks void = it is declared with a
    return value (GT HD prototype `s32`) and falls off the end; `void` turns them into sibling `j`.
  - `if (r) return 0; return K;` after a call is if-converted to movn; the original's
    `bnel v0,zero; daddu v0,zero; ori v0,K` comes from `if (cb) { ...; if (f() == 0) return K; } return 0;`
    (the return-0 block has two predecessors, so ifcvt leaves it).
  - `if (t == 3) return p + 2; return p;` keeps the bne; the ternary becomes movz (004772a8).
  - `ldr` before `ldl` for an unaligned 8-byte load (struct passed by value) = `ee-gcc2.96-as2004`;
    seen in the network code 0x536158/0x537770/0x53dac0. A 4-aligned 8-byte struct passed by value
    is declared `typedef unsigned long long T __attribute__((aligned(4)));` (a two-int struct is
    copied through the stack first).
  - The reverse: an incoming 8-byte argument stored at entry (`sd $a1, 0($sp)`) and reloaded with
    `ld` at each use (call arguments, `ldl`/`ldr` copies into a struct) is a PARAMETER of type
    `struct { int lo, hi; }` (no machine mode on MIPS, so it lives in its stack slot); `s64` or a
    DImode struct forwards the register (`daddu`). 2026-10-24, network unit, all as `.c`: 00520F90,
    00521128 (each 4 off for months), 0053ECE8 (with `ee-gcc2.96-as2004g`); 005223B8 matched upstream the same way with `ee-gcc2.9-991111`.
  - `lbu; addiu -1; sb` = `signed char` field decremented; `unsigned char` gives `addiu 0xFF`.
  - `addu a0, idx, self` (index first) for an address passed to a call: write the integer sum
    `(void *)(index * 0x24 + (int)self + 0x6C)`; `&self->block[index]` gives `addu a0, self, idx`.
  - `-fno-strict-aliasing` shows up in switch handlers as reloads after stores (store to a stack
    int forced before loads of other fields) in 00540bf8/0051e4f0/00389758-style code.
  - Jump tables whose targets lie past the end of the function as the splitter cut it (001d2aa8,
    0039f160, 00587c08: the arms after a tail `j` became separate "functions") cannot match until
    the function boundaries are fixed.

## Calls and tail calls
- **Values loaded before a call reused after it, held in saved registers** (e.g. `lb $s5, 0($s2)`
  feeding `tolower` and later `beqz $s5`, no reload) = the callee is declared
  `__attribute__((const))` (or `pure`): a plain call clobbers memory, so cse reloads `*p` after it.
  Holds for tiny same-unit helpers such as a ctype `tolower` (func_0053B5E0; gt4.md has the float
  helper case).
- Tail calls (C++ front end): a function ending in `j callee` (a jump, after restoring $ra) returns
  that callee's result: write `return callee(...);` with a non-void return type. A final
  `jal callee` followed by the epilogue means the result is not returned (a plain call).
- In this C++ front end a void function ending in a plain call `f();` gives `jal` + epilogue, while
  `return f();` (legal for void f in C++) gives `j f` (probe). Same inside branches:
  `if (c) return f();` gives `beq; ...; j f`.
- `jal` + epilogue where the caller returns the callee's value: return types differ in mode (64-bit
  caller returning an `s32` call, or a narrow callee widened) (probe: `long` returning `h()`).
- Indirect and virtual calls (`jalr`, printed `jal $31,$2`) are never turned into `j`, even when
  their result is returned (probe).
- A call returned through a `static inline` helper stays `jal` + epilogue (probe). Use an inline
  helper only when the same argument pattern recurs in many functions.
- Other reasons a tail call stays `jal`: variadic caller, struct return, an address-taken local or
  parameter, a 9th argument without incoming stack room, a loop around the call.
- Several `j`/`jal` tails in one function: arms ending with `return f(...)` get `j`; a call that
  merely falls into the shared epilogue gets `jal`.
- Arguments 5-8 go in `$t0-$t3` (not on the stack); a 7-argument call just loads `$t0-$t2`. Write the
  full prototype.
- **m2c drops a passed-through `this`.** Mine sets `daddu $a0, $sX` before a `jal` where the original
  leaves `$a0` alone (the incoming arg0, saved to `$s0` and then advanced): the callee is a method
  called on the caller's own `this` and m2c, seeing no write to `$a0`, left the argument out.
  Prepend `arg0` to that call (func_004404B8, 528 B, 11 differ -> MATCH; near_fix.py rule).
  The same holds for any leading run of arguments: `daddu $a2, $zero, $zero` in the original where
  mine has `$a0` = the caller passes its own `arg0, arg1` on and adds a third (mScrollBox__virtual_70:
  m2c's `func_002638E0(0)` is `func_002638E0(arg0, arg1, 0)`; near_fix.py tries k = 1..3).
- Two virtual calls through the same member pointer (`this->p->vf1(); this->p->vf2();`): the
  original reloads `this->p` after the first call; m2c hoists both loads into temporaries before
  it, which CSE then merges. Write the member access inside each call (mScrollBox__virtual_70,
  29 -> MATCH, with the vtable entry held in a statement-expression local).
- **Float argument place.** Floats go in `$f12+` whatever their place in the list, so m2c puts them
  last; but arguments are evaluated right to left, so the place shows in the order of the last
  register moves before the `jal`: original `mov.s $f12` before `daddu $t2` while mine has the
  reverse = the float comes before that integer argument. Try each place (near_fix.py rule;
  func_00335248: 4 -> 2 differ). Read the callee's prologue to see which registers it really uses.
  Several floats usually travel together: func_0040F850(int, f, f, f, f, int x 17) (m2c put the
  four floats after the 8th integer); moving the block right after argument 0 matched func_00410880
  and its two siblings (3 x 752 B). near_fix.py tries the block positions before single moves.
- **A temporary in `$v1` where the original has `$v0`** right after a call whose result is unused
  (`li $v0, 1; sw $v0, 0x164($s5)` after `jal`): the callee is declared returning `int` (m2c's
  `M2C_UNK`) but is `void`. A call with a value sets `$v0` there, and local-alloc then skips `$v0`
  for the next temporary. Declare the callee `void` (func_00335248, 624 B: 2 differ -> MATCH, where
  a 4-minute permuter run had failed; near_fix.py rule `void_returns`, chained after the other rules).
- A single argument-register load in the `jal` delay slot is normal; out-of-range offsets (needing
  `lui`) cannot go there, so the slot stays `nop` or takes another instruction.
- `jal operator_new; li $a0, SIZE` = `new T` (allocation size in the delay slot); in our C style:
  `p = (T *)func_XXXXXXXX(SIZE);` with the allocator's address.

## Return values
- Return values: if a callee's result stays in $v0 until the end while later temporaries use $v1,
  the function returns that result (keep it in a variable and return it). Old g++ constructors do
  this: call the base constructor, store the vtable pointer, return what the base constructor
  returned (`this`).
- `move $v1, $v0` right after a call with no copy back before `jr` = the function returns that call
  result (`r = f(); ...; return r;`): a function typed `void` showing this is really non-void.
- `s64 t = f(); if (t) { ...; return g(t); } return t;` keeps the post-call copy; overwriting `t`
  with `g(t)` removes it.
- `r = f(); if (r != 0) { ...; return 1; } return r;` passes `$v0` straight through on the zero path.
- Struct returned by value: hidden destination pointer arrives in `$a0` (other args shift by one) and
  is returned in `$v0`; the struct is built on the stack and copied (probe).
- 32-byte `ld/sd` (or `ldl/ldr`) copy loops plus an `lwl/lwr` + `lh` tail = a 2-byte-aligned struct
  of 0x20*n + 0xE bytes copied by value (the stream library's 0xAE-byte `PacketBuffer`, a `u16`
  header and `u16 data[0x55]`; reuse its definition from func_0055FCB0.cpp, not a packed or
  aligned(8) blob). The copy count tells the form: `m = obj->vf();` into a member gives the
  return temp, an aligned temp-to-temp copy and a runtime-aligned copy into the member; a named
  local (`T p = ...; m = p;`) drops one, `T p; p = ...;` adds one; `if (!x) return t;` copies the
  returned temp straight into `$a0`'s destination (0055f7b0, 00560250).
- `bool` results are used as is (`$v0` tested directly, no `andi 0xff` after the call) (probe).
- Use each callee's real return type: `void` vs `s32` vs pointer changes `$v0/$v1` choice, tail
  merging and even which branches get merged after the call.
- Interrupt handlers ending `sync; ei; daddu $v0, $zero, $zero; ld $ra` use ee_kernel.h's
  `ExitHandler()` (one `sync.l; ei` asm) before `return 0;`. Two separate `sync`/`ei` statements
  put the `$v0` set after `ld $ra` instead, the 2-off residual several tiers stopped on
  (00555290, 00557AF0, 0055EB08).

## Integer arithmetic, 64-bit and EE-specific instructions
- 64-bit `sd`/`ld` save and restore registers; struct copies of 8-byte aligned data use `ld`/`sd`
  pairs (declare such structs with __attribute__((aligned(8))) or 64-bit members).
- `daddu/dsubu/dsll/dsra32` on data = `long`/`s64` arithmetic (probe); `dsll32; dsra32` pair = sign
  extension of a 32-bit value to 64 bits (`(s64)x`).
- Unsigned 32-bit value stored to a 64-bit slot: keep the `u32` type (cast or typed local); a signed
  expression sign-extends and changes register grouping.
- Constant divide `li 5; div; beql zero,..; break 7; mflo` = plain `x / 5` (the zero check is
  emitted even for constants, probe).
- Signed power-of-two division: `addiu x,(2^n-1); slt; movn; sra n` = `x / 2^n`; with `sll; subu`
  after = `x % 2^n` (probe). Unsigned: just `srl`/`andi`.
- Multiplication by a small constant becomes shifts/adds (`a*12` = `sll 1; addu; sll 2`, probe).
  Retail `li K; mult rd, rs, rt` (3-operand EE `mult`) = multiplier held in a named local
  (`s32 k = 0xC0; a * k`) (probe).
- `s16` decrement: `addiu -1` then `sll 16; sra 16` when the value is used; `u16` decrement gives
  `li 0xFFFF; addu` (probe).
- `srl; andi` to read and `and ~mask; or` to write a field of a word = a bitfield; declare it
  (`u32 b : 5;`, first member in the low bits) (probe). A test against an unshifted mask is plain
  mask code.
- A `union { u32 word; u16 half; }` keeps an `lhu` reload after writing `word`; a plain field lets
  the compiler drop the read.
- `lui $at, hi; addu $at, $at, idx; lw x, lo($at)` = indexed global array `D_X[i]` (probe).
- `mult rd, rs, rt` (EE three-operand, no `mflo`) is the normal output of `a * b`; `div; beql; break 7`
  then `mflo` = `a / b`, `mfhi` = `a % b` (probe).
- `min.s`/`max.s`, `sqrt.s`, `lq/sq`, `pextlw`, `qmfc2` etc. are not emitted from plain float C (except
  `lq/sq` for `u128` copies): use a small inline-asm helper (`__asm__("max.s %0, %1, %2" ...)`).
- `u128` (`int __attribute__((mode(TI)))`) copies give `lq`/`sq` (the last `sq` lands in the `jr`
  slot); `lq; sq; jr; nop` with an empty slot is an asm copy, not plain C.
- `por` moves and `pcpyld/pcpyud` around 128-bit values come from `u128` C or SDK asm macros.
- Bare MMI/COP2 (`vmul`, `lqc2`, `qmtc2`) in the middle of a function = inline asm from Sony's libvu0
  style macros, wrapped in `.set noreorder` when retail has a `nop` after it.

## Floats
- sqrt is inline asm: `__asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x))` (never a `sqrtf` call).
- A saved-register swap from a priority tie (two pseudos with equal refs/length) can move when one
  `int` variable is reused for two unrelated values (`value = c; *dst++ = value; ... value = done;
  return value;`), func_004F2308. Run tools/permute.py on any near miss: it finds such reuses.
- Every FPR after a call shifted up by one (retail never touches `$f0` again, copies the result
  with `mov.s $f3, $f0`) = the function returns that call's result as a float: `return s;` (and
  no `mov.s` before `jr`) (func_00489090). Computing a value at its store (`*angle = h + h;`) rather
  than updating it before a branch (`h += h;`) also moves sched1's hoisted address adds.
- Float constants: `lui $at, HI; mtc1 $at, $fN` (plus `ori` when the low half is nonzero) = a literal
  (`0.5f`); `mtc1 $zero, $fN` = `0.0f` (probe). Write the literal, not a global.
- cc1 truncates decimal float literals: `0.1f` is 0x3DCCCCCC, `0.2f` 0x3E4CCCCC (probe). Spell the
  literal the programmer wrote; for the last bit try neighbours (`6.283185f` vs `6.2831855f`) or an
  expression (`3.14159265f * 2.0f`), constants fold at compile time.
- The same constant loaded twice = the code between two uses had a join (e.g. a ternary
  `t = c ? a/b : 0.0f`); `t = 0.0f; if (c) t = a / b;` loads it once and keeps it.
- `c.lt.s; bc1t; li $v0,1; move $v0,$zero` = `return a < b;` on floats (probe). `c.le.s`/`c.eq.s`
  with `bc1f` = the negated test; check operand order (`a > b` is `c.lt.s b, a`).
- `cvt.w.s; mfc1` = `(s32)f`; `mtc1; cvt.s.w` = `(f32)i` (probe).
- `li.s 2147483648.0; c.le.s; bc1f; sub.s; cvt.w.s; or 0x80000000` = `(u32)f` (probe). An unsigned
  int->float conversion similarly adds a correction branch.
- `jal dpadd/dpsub/dpmul/dpdiv/dpcmp` etc. = `double` arithmetic (soft float, values in GPRs);
  float->double conversion calls appear for `double` locals or float args to variadic functions.
- **`addu base, idx` vs `addu idx, base` for an indexed field (race/physics, measured 2026-10-09).**
  Byte arithmetic `M2C_FIELD(p + i * 4, s32 *, 0xC)` (or `((s32 *)p)[i + 3]`) always adds the
  scaled index first (`addu $v0, $v0, $s0`); a struct member array `p->tbl[i]` adds the base first
  (`addu $v0, $s0, $v0`). Swapping the `+` cannot fix it; declare the array (or near_fix.py's
  `M2C_ARRAY(p, s32, 0xC, i)`, an anonymous struct cast). Open: an array of 0xEC-byte structs
  indexed beside a float array (func_00344DA8, `addu $a0, $a0, $v0`) still comes out index-first.
- **m2c's float-pointer loop strides are scaled twice.** `f32 *p; ... p += 0xEC;` (m2c prints the
  byte stride) gives `addiu 0x3B0`; declare the walking pointer `s8 *` and store through
  `*(f32 *)p` (func_0036A490).
- `neg.s` = `-a`; `abs.s` = `__builtin_fabsf(a)` (probe); the ternary `a < 0 ? -a : a` gives a
  branch-likely instead (see Branches).
- Reuse one `f32` local for a value used before and after a call to keep it in one `$f20+` home;
  separate locals change the FPR assignment.
- FPR numbers differ in a call-free block: the order comes from latency (the scheduler), not names;
  only a change in the expression shape changes it.
- Callee-saved FPRs (`$f20`...) saved with `swc1` after the GPR saves = float values live across a
  call; reload a field after the call instead if retail has fewer.
- A float call result scaled immediately (`t = f(x) * k + c;`) keeps `t` in `$f0`; storing `t = f(x);`
  first lets CSE forward `$f0` and changes the next register.

## Globals and data (-G0)
- No `$gp`-relative accesses exist with -G0: a scalar global is `lui; lw %lo(sym)` and a field of a
  global struct `lui; lw %lo(sym+off)` (offset folded, probe). Declare `extern T D_XXXXXXXX;`.
- One `lui/addiu` pair held in an `$s` register across calls = `T *w = &D_X;` once, used afterwards;
  rematerialised per use = direct `D_X.field` / `((T *)D_X)[i].x` accesses at each site.
- `lui $sN; addiu $sN, %lo(D_X)` placed in or before the call whose result is stored with
  `sw $v0, 0($sN)`, while neighbouring globals get `sw $v0, %lo(D_Y)($v1)`: the stored ones go
  through a pointer, e.g. an inline `get(int *dst, int n) { *dst = read(n); }` called as
  `get(&D_X, n)`; sched1 then hoists the address above the call (00563CC8).
- `lui` shared but `addiu %lo` recomputed after a loop or if/else = second use through a pointer local
  (`p = (T *)D_X; ... p->x`).
- Two direct uses of `D_X` around an `if` without else: the full address is held in `$sN` when the
  join block has one real predecessor arm, only the `lui` when there is an `else` arm. An else with
  nothing left in retail can be a dead store (`else { param = 0; }`, deleted after the address
  decision): func_001F6B90 (`lui $s2` only) vs its twin 001F6E88 (no else, full address in `$s2`).
- Strings: a literal (`"text"`) lands in the file's own .rodata and match.py compares only opcode and
  registers for it; `extern char D_X[];` with the retail address makes the `%hi/%lo` exact.

## Structs and copies
- `ldl/ldr` + `sdl/sdr` pairs (unaligned 64-bit) = `*dst = *src;` of a struct with 4-byte alignment
  (probe: 8 and 16 bytes; all loads before stores in each group). `ld/sd` = 8-byte aligned struct.
- Order of the halves: gcc emits `uld/usd/ulw/usw` (struct passed by value, e.g. an 8-byte
  pointer-to-member in $t0) and every GNU ee-as we have expands them left half first (`ldl; ldr`).
  `ldr; ldl` (right first, 284 library functions incl. the 0x5c2b60.. PMF thunks) came from an
  assembler expanding those macros right first: marker `/* compiler: ee-gcc2.96-nsa-nosib-rf */`
  (now the `ee-gcc2.96-nsa-nosib-as2004` profile: the 2004 ee-as expands right first; func_005C2B60 matches as `f(a0, a1, a2, a3, D_pmf)` with a by-value
  `struct { short delta; short index; int pfn; }`). Detect it by an `xxr X` followed by `xxl X` of
  the same kind (`ldr X; sdl X` is just a left-first load then store); blockcopy.py routes them.
- Long copies (0x40 bytes and more) become an aligned/unaligned dual loop; `memcpy(d, s, LITERAL)` is
  also inlined (tail word `lwl/lwr` when alignment is unknown); a variable size calls `memcpy`.
- `jal memset` on a stack buffer followed by a copy = a local aggregate initializer
  (`T q = {0, 0}; *p = q;`) (probe); `f32 v[4] = {0, 0, 0, 1.0f};` gives `memset` + one store.
- Local array copied from read-only data with `ldl/ldr` at function start = an initialized local
  array (`u16 t[5][2] = {...};`).
- `addiu $a0, $base, off` before a call = `&p->member` (embedded struct); `lw $a0, off($base)` =
  a pointer member.
- A stack frame with a local slot but no stores to it = a local array that is written but never read
  (the compiler drops the stores, keeps the slot).
- Small adjacent `s16` fields tested together may be loaded with one `lw`; separate tests keep
  separate `lh`.
- Repeated `arr[i].f` accesses keep separate address computations; caching `e = &arr[i]` merges
  them. Match retail's count of `sll/addu` per access.
- Declare fields with the width retail loads: `lh` = `s16`, `lhu` = `u16`, `lb` = `s8`/`char`,
  `lbu` = `u8`; `slti` after the load = signed compare, `sltiu` = unsigned.

## C++ specifics: constructors, destructors, virtual calls, this-adjustment
- **A matching source whose build status is "brings its own data: .gnu.linkonce.d._vt$..."** emits a
  class's vtable because none of its virtual functions is a non-inline one declared in the class
  (only inline destructors, or only inherited virtuals), or because the source defines the class's
  first non-inline virtual (its destructor). Declare a virtual that is never defined first in
  the class (`virtual void key();`): g++ 2.96 then only references `_vt$...`, which is the
  original's data, and the code is unchanged. Eight judged-MATCH sources linked this way
  (00101450, 00556BB8, 0022F400, 00394A98, 003A3070, 003CCA38, 004ADE08, 005FFC10).
- Game code is C++ (old g++ ABI); we write extern "C" functions named `func_XXXXXXXX` taking `this`
  as an explicit first parameter, with plain structs. Non-extern "C" names are mangled
  (`name__<len>Class`, ctor `__<len>Class`, dtor `_$_<len>Class`, vtable `_vt$<len>Class`).
- Vtable entries are 8 bytes `{s16 delta; s16 index; fn}`; slot 0 holds the RTTI function, so the
  k-th virtual (0-based, destructor included) is at `+8*(k+1)` (probe).
- Virtual call: `lw vt, K(obj); addiu e, vt, 8*i; lh d, 0(e); lw fn, 4(e); jalr fn; addu $a0, obj, d`
  = `e = (VEntry *)((char *)obj->vtbl + 8*i); e->fn((char *)obj + e->delta, ...)` (probe).
- The vtable pointer sits after the data members of the first class that declared virtuals (often
  offset 4 after one member); a second base has its own vptr, with negative deltas in its vtable.
- Conversion to a non-first base: `addiu $v0, $a0, OFF; movz $v0, $zero, $a0` =
  `p ? (B *)((char *)p + OFF) : 0` (null-checked this-adjustment) (probe).
- Constructors: `r = base_ctor(self); self->vtbl = D_xxxxxxxx; return r;`. Inlined base ctors store
  the base vtable then the derived vtable to the same slot (both stores remain).
- Destructor takes `(this, int flags)`: body, vtable stores, then `andi flags, 1; beq; j delete` =
  `if (flags & 1) operator_delete(this);` as a tail `return`.
- `delete p;` = `if (p != 0) dtor(p, 3);` as a sibling `j` (probe); `new T` = `jal new; li $a0, SIZE`.
- `bool` parameters and results are used without masking (probe); a byte mask on entry means `u8`.
- **Static init: an extra `ori $sN, 0xFFFF` reload means a destruction statement with no code.**
  cse1 rewrites each surviving priority test to the 0xFFFF register of the statement 9 before it
  (unused ones are deleted), and cse2 then reuses the first 0xFFFF set on its path. If the
  original sets the register one statement later than the draft (here a second `ori $s1, 0xFFFF`
  before the second destructor test), it has one more `init == 0` statement after the last
  destructor whose code is optimised away. An empty `if (...) {}` vanishes before cse and has no
  effect; a call to an `__attribute__((const))` function *returning a value*, result unused,
  survives cse and is deleted by flow, which reproduces it (a `void` const call is kept)
  (002E3100: 65 off -> MATCH).

Several rules were learned from the Digital Devil Saga decompilation's documentation (github.com/Megami-Decomps/dds-decomp), restated here in our own words.

- **Float literals: write them in hex.** ee-gcc 2.96 rounds some shortest-decimal float literals to the neighbouring float (m2c's `0.099999994f` compiles to 0x3DCCCCCB, the original is 0x3DCCCCCC; the diff shows a one-off `ori` low half after `lui`). A hex float literal (`0x1.999998p-4f`) is read exactly. tools/cpu_solve.py rewrites every float literal this way.
- **`lui/addiu` versus `lui/ori` with the same low half** means the original takes the address of a global (a `%lo` relocation goes through `addiu`), where the C has a plain integer constant. Use the symbol `D_ADDR` instead of the number (tools/near_fix.py does it from the diff).
- **Arguments 5-8 travel in $8-$11.** The EE ABI passes up to eight integer arguments in registers: `$a0-$a3` and then `$8-$11`, which the EABI/n32 names call `$a4-$a7` (and `$12-$15` are `$t0-$t3`). rabbitizer prints o32 names (`$t0` for `$8`); m2c's mipsee target reads `$t0` as `$12`, so it lost arguments 5-8 ("Read from unset register $t0") and called functions with too few arguments. `match.m2c_asm()` renames the registers before m2c sees them.
- **Drafts that do not compile** almost always fail for one of four reasons, all fixed from the compiler's own messages by `cpu_solve.compile_fix()`: an undeclared stack slot (`sp0`), too few arguments for m2c's guessed prototype (declare the callee unprototyped, `f()`), the result of a callee declared `void` (declare it `M2C_UNK`), `*` on an integer or `void *` (cast to the assigned variable's type).
- **A second compiler: ee-gcc 2.9 (990721/991111).** The ~270 functions whose prologue saves callee-saved registers 16 bytes apart (`autoloop.other_compiler`, 80 KB, 0x3ac140-0x5b9af0) were built by ee-gcc 2.9: of decomp.me's EE compilers only the 2.9 releases space the saves 16 bytes apart (2.96 and 3.2 use 8), and on those functions 2.9 drafts are the closest (tools/compiler_probe.py --foreign). A source chooses it with `/* compiler: ee-gcc2.9-991111 */` on its first line (project.toml `[compilers]`; match.py, build.py and the CI honour it; tools/other_compiler.py runs the draft pipeline with it: 10 of 270 matched as drafts, the rest are ordinary draft problems, and the four 2.9 releases with -O1/-O2/-O3/-Os, -G0/-G8, -fno-gcse, -fschedule-insns, -fno-schedule-insns2, -fno-strict-aliasing all give the same code on the closest ones). The library region (>= 0x5547e8) is otherwise NOT another compiler: no candidate release or flag set (-O1/-O3/-Os/-G8/-fno-schedule-insns2/-fno-strict-aliasing) does better than ours, no function uses `$gp` (so -G0 everywhere), and its near misses are the usual draft problems.
  - **Its near misses (2026-10-09, 10 matched from the closest drafts; rules in other_compiler.py `climb`):** (1) never leave a literal address: `*(T *)0x657A80` must be `extern T D_00657A80;` and a code address argument the function (`name_addresses`), because 2.9 schedules a literal's `lui` elsewhere even when the diff shows no addiu/ori pair; (2) the arms of `if/else` come out in source order, the else arm being the branch target, so a `bnel`/`beqz` polarity diff is fixed by swapping the arms (`swapped_arms`); (3) the return type of a callee whose result is unused (void vs int) picks `$v0`/`$v1` for the next value (`near_fix.void_returns`, both directions); (4) loads hoisted above `void *`-typed stores: type the stored fields as the pointers they are; (5) a counted loop m2c writes as a do-while with a falling counter is a `for (i = 0; i < N; i++)`; (6) a global struct accessed as `lui; addiu; lw 0x28(base)` (not `%lo(D+0x28)`) is a local `base = D_X;` assigned after the first call. Sibling calls (`j f`) do occur in 2.9 code. A `sq`/`lq` save of `$s0` (func_00588BA8) is still unexplained.
- **SDK global-base lifetimes:** `sceCdStRead` (`0x00582E38`) matches the recovered
  `sceCddaStRead` sibling after adapting the fixed 2048-byte sector stride and diagnostics.
  Direct repeated reads of `D_00655ED0` leave only the debug base and last-error registers
  swapped (`s6`/`s7`). Declaring `int *const debug_level = &D_00655ED0` once and using
  `*debug_level` in the log guards reproduces all 98 instructions. This is a source-level
  lifetime distinction; no register annotations or extra operations are needed.

## What m2c's drafts get wrong, counted (tools/fragments.py edits)

739 near misses (m2c's draft at most 12 instructions off) later matched by a person, a model, the permuter or a rule, each compared with its matched source. The edit kinds, most frequent first, with the judge-diff atoms (`orig>mine` opcodes, `op:reg`/`op:imm`/`op:order` for one operand kind) that announce them:
- **A temporary added (149).** A field read or a call result stored in a named local before its use(s). Atoms: `daddu:reg`, `sw>daddu`, `addu:reg`, `lw>daddu`: a `move` or a register choice differs right after a load or call. m2c inlines every single-use value; the original kept it in a variable (often a `this`-like pointer or a loop bound), which changes the register and the schedule.
- **Typed struct fields instead of `M2C_FIELD` (122)** and **casts removed (117).** Atoms: `lw:both`, `lh:both`, `addiu:imm`, `ld>addiu`: two adjacent loads swapped, or a store hoisted. With `M2C_FIELD(x, s32 *, 8)` every access is an `s32` through `s8 *` arithmetic and may alias every other; a real field type lets the scheduler reorder them as the original did. m2c's `(s32)` casts on assignments and arguments are almost never in the matched sources; a cast to a narrower type adds `sll/sra` or `andi`, one to `s32` of a 64-bit value changes the `daddu`/`addu` choice.
- **An address written as a number (114).** Atoms: `addiu>ori`, `lui:imm`, `lui:reg`, `daddu>lui`, `lui>daddu`: `lui/ori` where the original has `lui/addiu %lo`. Write `&D_ADDR` (the applier and near_fix.py do it from the diff; the applier also catches the ones near_fix skipped, whose literal is not in `0x` form).
- **Tail call (54).** Atoms: `ld>j`, `jr>addiu`, `jal>ld`, `addiu>jr`, `jr>ld`: the epilogue is in the wrong place around the last call. `return f(...);` with a non-void return type.
- **Return type (8 mined, but the applier's most productive edit after addresses: 1 in 3 of its matches).** m2c types a function `void` whenever it does not see `$v0` set at the end; the original returned a callee's result (`jal` then `jr` with `$v0` untouched) or a value in `$v0` the draft computed into another register. Atoms: `daddu:reg`, `jr>…`, `nop>jr`. Declare it `M2C_UNK`/`s32` and `return` the value; the reverse (`void` for a draft returning something nobody reads) also occurs.
- **Parameter types (20) and immediates scaled by the pointee (15 applied).** `s8 *`/`void *` parameters where the original used `s32 *` or a struct pointer: `addiu -0x10` vs `-0x4` for `p - 1`, `addu` scale, `lb` vs `lw`. Atoms: `addiu:imm`, `sll>…`.
- **Parameter list (28), passed-through arguments (7).** Unused leading parameters dropped by m2c (fixed in the draft by `cpu_solve.missing_params`), or a caller's own unused parameter that a callee receives unchanged (`callee:args`): add it to the call and to the callee's prototype.
- **Temporaries removed (20), `if` arms swapped (8), loop form (4), ternaries (3), statement order (1)** are rare at this distance: the structural edits a near miss needs are almost always types, addresses and tail calls, not control flow.

Applied to the 3,708 near misses of at most 12 instructions (`fragments.py apply`, 60.6 K judge calls): 253 matched (18.3 KB, all under 512 B; 236 of them under 128 B), 1,104 more brought closer, differing instructions 23,325 -> 19,110. The first edit of a match was the return type 122 times, an address 92, an immediate rescaled by the pointee 16; the kept edits over all climbs: address 535, immediate 402, return type 376, parameter type 184, field type 103, dictionary template 71, local type 58, temporary 54, passed-through argument 49, statement order 42, callee return type 35. Yield by initial distance: 1 instruction 19%, 2: 8% (the rest are operand-order residuals no rewrite of the statement fixes), 3: 23%, 4-6: 4%, 7-12: 4%.

- **Address low halves compare as 16 bits.** In the judge's diff the original's `addiu` shows a negative immediate (-0x6570) where our `ori` shows 0x9A90 for the same address; near_fix.py compares them as 16-bit values (it missed every address with a low half >= 0x8000 before).
- **m2c with a type context (tools/types_db.py).** Without prototypes m2c guesses every callee from the registers it sees set, so a callee whose arguments the caller computes in `$a0`-`$a3` through `addiu` becomes `f()` with no arguments and the draft loses every `addiu`/`move` feeding it (`func_00396808`: 22 differing instructions, 5 with the real prototype `void func_003979E0(void **, s32)`); a context of known prototypes (`--context`) restores the calls, and the `s32` vs `void *` parameter types it carries fix the `addiu` offsets scaled by the pointee. Measured on 400 failed drafts: 12% get closer, none gets farther, over the queue 1 failed function in 150 matches outright (91 of 13,553: 80 under 128 B, 11 of 128-512 B, none larger), and 1 in 11 gets a closer draft. Field layouts of the classes (`struct X { ... }` from the instructions' load/store widths) add nothing measurable beyond the prototypes: m2c already reads the width from the instruction, and what the near misses still lack is statement structure, not field types.
- **A callee's return type in the context decides `$v0`/`$v1` and the tail.** A context prototype returning `void` for a function whose result the original kept (or the reverse) moves the next temporary between `$v0` and `$v1` and turns `return f()` back into `jal` + epilogue: the database keeps the definition's return type and, when matched callers declared more parameters than the definition reads, the longest parameter list (a matched caller had to set every register the real prototype asked for).

## Library code compiled from its public source (tools/libmatch.py, expat 1.95.7)
- **A callee defined earlier in the same file changes the caller's code.** With exceptions off
  (C, or `-fno-exceptions`) `rest_of_compilation` marks every function it has compiled
  `TREE_NOTHROW` "for the benefit of other functions later in this translation unit"; calls to
  those get a `REG_EH_REGION 0` note, and reorg's liveness scan (`resource.c:
  find_dead_or_set_registers`) stops at every call *without* it. So a call to a function defined
  above in the file lets reorg move more into delay slots (`beql` with the thread's first
  instruction in the slot, duplicated tail blocks), a call to a declared-only one does not. This
  is the "delay-slot decision" behind the parked static-init functions and the `bne`/`bnel` note
  above. Compiling one function per file loses it: an empty definition of each earlier callee
  (`__attribute__((section(".libmatch.stubtab"))) static T f(args) { }`) restores the mark, but
  the calls then bind to the stub, so such sources only serve the judge until build.py resolves
  them (weak stubs plus `func_X = ADDR;` assignments instead of `PROVIDE` would do it).
- **In C++ `throw()` on the declaration gives the same mark without a stub.** g++ 2.96
  `build_call` (cp/call.c) sets `TREE_NOTHROW` on the callee when its type is `TYPE_NOTHROW_P`, so
  `extern "C" void f(void *) throw();` makes reorg treat calls to f like calls to a function defined
  above. Symptom in game code: mine has `beql` where the original has `beqz` with an epilogue `ld`
  in the slot, or a `nop` slot before a `jal` where the original hoists the argument load
  (`lw $a0, 0($sp)`). Add `throw()` to the callees (those at lower addresses in the same unit are the
  ones the original defined above): RaceSimplePanel__virtual_05 (func_003A78B8, 512 B), 25 differ
  -> MATCH. C has no equivalent, but C code can be compiled as C++ for it: expat's doProlog
  (func_004D2780, 5720 B) is 51 of 1430 off as a C source with declarations (0 with the stubs,
  which do not link) and matches as a .cpp with the whole file in `extern "C"`, `throw()` on
  the three earlier-defined functions it calls (every declaration of each, also the one
  through a function typedef), `static` dropped from functions declared but not defined there
  (g++ refuses them), and `NULL` as 0. `libmatch.py emit` tries this (`cxx_nothrow`) before
  the stubs. Compile game code as C++ when it is C++.
  C library functions are nothrow in C++ too (glibc-style headers declare them `__THROW`):
  func_00575DA0 (free) needs `throw()` even at a higher address (func_004E70F0, a library
  destructor, 35 -> 11 differ; the last 11 were the sibling call, fixed by `return f(self);`).
- **Expat was built with `-fno-strict-aliasing`**: 272 of its 323 functions match with the
  project flags, 321 with `-fno-strict-aliasing` added (loads of one type no longer move above
  stores of another: `toAscii`, `copyEntityTable`, `cdataSectionProcessor`...). The other flags
  are the project's; `size_t` is 32-bit (64-bit `size_t` loses 22 functions). The sources that
  need the flag name the `ee-gcc2.96-no-strict-aliasing` entry of project.toml on their first
  line (35 of the 236 expat sources in src/).
- **gas 2.10-ee mis-expands the table-jump macro** `lw $3,$Ln($2)` (what gcc emits for a
  `switch` jump table) into `lw $3,%hi($Ln)($3)` instead of `lui` when the macro directly follows a
  `.set noreorder` branch-likely block in a small file; the same code assembled as part of the
  whole file is right. Nine expat functions with jump tables fail the judge on that one word
  (`appendAttributeValue`, `*_scanPi`, `*_cdataSectionTok`, `*_scanEndTag`,
  `*_nameMatchesAscii`); objects with jump tables are not linked by build.py anyway (`.rodata`
  with relocations).
- Functions only reached through a pointer (`charRefNumber`, the `xmlrole.c` state functions)
  are missing from build/functions.csv and sit glued to the function before them; a source may
  define both in order (the judge compares the whole object from its first function).
- **A `beqz` whose delay slot holds the target's first instruction (not the fall-through's) wants a
  taken-prediction.** reorg's `fill_eager_delay_slots` tries the fall-through first unless
  `mostly_true_jump` says taken, and `estimate_probability` gives every `x == 0` jump 40%
  (`REG_BR_PROB` 3999 -> "not taken"). `if (__builtin_expect(p, 0)) { ... }` (p the tested value
  itself, not `p != 0`) makes the skip jump very likely and reorg steals from the target:
  mSceneViewFace__virtual_78/79 (856 B each), 9 differ -> MATCH. `__builtin_expect(p != 0, ...)`
  changes the code instead (an `sltu`). The symptom also leaves a `nop` before the next loop
  label (`.p2align 3` padding shifts by one instruction).
- **Loop entered by a jump to its bottom test, with the found-block before the body** (func_0046B7B8):
  the original's `for` exit test was not copied to the top (`duplicate_loop_exit_test`), so the
  entry jumps straight to `slt; bnel` at the bottom and jump.c moves the `break` block after the
  barrier before the loop. Written as `k = 0; goto test; do { ... test:; } while (k < last);`,
  with the loop's own pointer locals (not the ones reused after the loop): 64 -> 1 differ; the
  last `bc1tl` came from two `return -1` sharing one label (`goto fail;` ... `fail: return -1;`).
- **Declaration order of locals picks the callee-saved FP registers** (func_00370960): swapping
  `f32 mx; f32 my;` moved them between `$f24`/`$f25` (4 -> 2 differ), and initialising a pointer
  local just before its first use (not at its declaration) fixed the last pair -> MATCH. A
  constant the original holds in a callee-saved FP register from the prologue on is a local
  initialised at the top (`f32 k = 0x1.0C152p-3f;`, func_00410630); write such literals in hex.

- `addiu -K; andi 0xFF; sltiu N` on a byte value: `int c; ... (unsigned char)(c - K) < N` with `c` having a set whose bits combine cannot prove, for example `c = next;` after a loop's exit test, apart from `next`'s `lbu` (004CB558). If every set of `c` is a visible zero-extension, the `andi` is gone after the combine pass (seen in the RTL dumps). An `unsigned char c` gives `addiu 0xD6` instead (the cast distributes over the subtraction), and a signed compare gives `slti`.
- **A field read through an inline member's `this` reuses the object's address register**
  (MMemoryCardPlayList__order, 0x17DC78): the original reads a local array's handle as
  `lw a0,0(s2)` with `s2 = &list` (the register it also passes to the index call), not
  `lw a0,0x10(sp)`. Writing the call as an inline member, `u32 size() { return hArray__size(rep); }`,
  makes the read go through the `this` pseudo (= `&list`), which also gives `&list` the lower
  callee-saved register (fixed an s2/s3 swap): 9 -> 0 differ. When a stack object's field is
  loaded from `0(sN)` instead of `off(sp)`, look for the inline accessor.
- **`mov.s` copies of long-lived FP constants right before an inline-asm `max.s`/`min.s`**
  (func_00415AF8): retail stores `{0.0f, 1.0f}` (held in `$f21`/`$f22`) to a stack struct and then
  feeds `mov.s $f2,$f21; mov.s $f3,$f22` to the clamp. That is a load of the stored field that
  postreload cse turned into a register copy: write the clamp as `clampf(float v, const float &lo,
  const float &hi)` and pass `r.lo, r.hi`. By-value bounds let the first cse forward the stored
  values (no copies), and a `const Range &` member clamp forwards one field but not the other,
  which also changes which constant gets the lower callee-saved register (allocation priority
  follows the reference count). A literal aggregate `{0.0f, 1.0f}` folds the constants away;
  the retail registers need float locals `lo = 0.0f, hi = 1.0f` used for both the struct and the
  arithmetic.
- **Folded float constants 1 ulp off = a different formula, not a different literal**
  (func_00416040): ee-gcc folds in its own rounding, so a host-side IEEE calculation does not
  predict the stored constant. Compile candidate formulas with `ee-gcc -O2 -S` on small
  `float f() { return ...; }` functions and compare the `li.s` values. The race camera's linear
  map is `inv = 1/(x1-x0); k = inv*(y1-y0); c = inv*(x1*y0 - x0*y1)` (0x3DE38E36/0x3DB2B8BF for
  [-pi/4,0] -> [0,5 deg]); `(y1-y0)/(x1-x0)` and `y0 - k*x0` give 0x...37/0x...C0 or C1.
- **One store of a value computed on two paths = the same final operation written in both
  branches** (func_00423BF8, 5 rows left): retail multiplies `angle * t` once after the join and
  stores it once to the addressable `angle` (bound by `const float &`). `angle = pi * t;` and
  `angle = asinf_(len) * t;` in the two arms gives it (jump.c cross-jumps the identical
  `mul.s; swc1` tails); `angle = ...; ... angle *= t;` stores twice, and a separate non-addressed
  temporary is not stored at all.

## Pinned stack addresses, GCSE and inline references (func_003B2708 near miss, 82/1614)
- **A callee-saved register holding `sp+OFF`** (`addiu $s1, $sp, 0x6B0`, then stores/loads `0($s1)`)
  is a reference pseudo (an inline `f32 &` parameter, a reference-returning accessor, an inline
  method's `this`) that won a hard register in global alloc; the same pseudo left unallocated is
  rematerialised as a plain `OFF($sp)`. Fix the allocation (live range, priority), not the access.
- **When the reference is set** follows evaluation order: `obj.X() = call();` with
  `f32 &X() { return x; }` sets the reference *after* the call (g++ evaluates the call first);
  `f32 &r = obj.x; r = call();` or a helper `get(f32 &x)` sets it before. Match retail's
  `addiu $sN` position with this (look vectors, `frame.Chair()`).
- **GCSE PRE merges `(plus fp OFF)` reference computations across branches.** A merged pseudo that
  gets a register steals a callee-saved reg and stops cse2/postreload from forwarding stores to
  loads (retail: plain `OFF($sp)` everywhere). Whether it gets a register depends on its live
  range: a later use of the same slot (e.g. another clamp helper reusing it) can make it conflict
  with every free saved register, so it is left unallocated as in retail.
- **CSE never forwards a load through a `(reg ref)` pseudo** to a store at `(plus fp OFF)`
  (find_best_addr keeps the cheaper pseudo); only ADDRESSOF referents are substituted. Forwarding
  then happens postreload only if the stored value's hard register is still live: a wrong FP
  allocation shows up as an extra `lwc1` reload of a clamp temporary.
- **CSE skip-blocks stops at labels:** an inline helper with an early return
  (`if (p.flag) return a; return clamp(a, lo, hi);`) puts a label in the skipped block, so constants
  after it are re-materialised (`lui/ori/mtc1` again, fresh `li 1`) as in retail; the plain
  `if (...) a = clamp(...)` lets CSE carry them across.
- **Mixed int/float argument order:** the EE ABI assigns ints to a0-a3/t0-t3 and floats to f12-f19
  independently, so `(s32, f32)` and `(f32, s32)` prototypes give the same registers but a different
  setup order at the call; pick the one whose `mov.s $f12` / `addiu $a2` order matches retail.
- **`.p2align 3` before a label after a barrier** shows up as an unreachable `nop` after a filled
  branch delay slot when the instruction count before it is off by one from retail; fix the count
  earlier in the function, not the label.
- A function returning its first argument (`func_00386818`) is usually a constructor (old g++ ABI
  ctors return `this`): declare it `Raw(Seat *, f32, s32) __asm__("func_00386818");`.

## Late constants and late if-conversion (func_003B2708 match)
- **`li K; xor c, k, $reg; movz` with the K register single-use** (where a branch compare would give
  `xori`) = the cmove was made in the ce pass, after combine: the beq's forced `li K` is no longer
  folded. One way to delay the conversion: the then-arm stores a value read through a `const T &`
  bound to a literal (`if (kind == 5) p.flag = on;` in `setCrouch(Posture &p, s32 kind, const s32 &on)`,
  called with `1`). The literal is an ADDRESSOF temporary: cse1 does not record what is stored in
  `(mem (addressof))`, purge_addressof runs before the second if_convert, the store still takes two
  insns there, and only cse2 shortens it to one (its source becomes the temp's `li 1`, which later
  `kind == 1` compares also reuse). A MEM destination goes through noce_try_cmove_arith, which
  reverses the arms; the register allocator still writes `movz load, one, c` because `one` stays live.
  func_004323D0 shows the other route: an outer `else if (k == 5)` waits for its inner `else if`
  to convert in the second if_convert pass.
- **A sched1 hoist of a constant above a call** (`li $s1, 1` before an unrelated jal) only happens
  when the pseudo already crosses a call (haifa-sched adds an anti-dependence on the last call
  otherwise), so a constant made in the ce pass stays next to its use.
- **cse keeps `neg.s` on a known float constant** (NEG costs one insn, a CONST_DOUBLE two to four)
  but folds MINUS (6), MULT (7) and DIV (23) when both sides are known: `clampAbs(v, K)` gives a
  run-time `neg.s` of `li.s K`, while `x1 - x0` on known constants never survives.
- **Float arithmetic on a literal computed at run time** (`li.s R; neg.s; sub.s; mul.s; div.s`
  with R unfolded) = R comes out of a compare of literals bound to const refs:
  `static inline f32 maxOf(const f32 &a, const f32 &b) { return a < b ? b : a; }`,
  `f32 range = maxOf(PI/10, 0.0f);`. cse2 resolves the compare only after the path into the join
  has ended, and the join makes R a global pseudo (coloured after the block's locals). A
  reference-returning `const f32 &max(...)` keeps both temporaries in stack slots instead.
- **That join also hides `x == 0.0f` from cse at later `x += y`**, so the operands stay
  `add.s x, x, y` instead of the constant-second `add.s x, y, x`. Writing `x = y + x` does not
  help (expand_binop swaps back when the target is the second operand); a temporary does:
  `f32 sum = y + x; x = sum;`.
- **A long-lived `&local` pseudo** (`Posture &pose = posture;` used for later stores) is spilled
  and rematerialised as `addiu $a0, $sp, OFF` before each use, as retail does; a gcse-made local
  pseudo for the same address is set once and schedules the address chains differently.

## One variable shared by two arms (func_0040DDC0, 6144 B)
- **A `mov.s $fA,$fB` copy in a non-likely branch slot, stored only on the taken path**, with
  `$fA` also holding a value computed on the fall-through path: one local that both arms use.
  `f32 c = up;` before the test, `c = cos(heading)` in the fall-through arm, `d.y = c` in the
  other. cse records `c == up` before the branch; the arm that reassigns `c` before using `up`
  keeps `up`'s register, so only the other arm stores the copy, and the copy stays in the test
  block (dbr puts it in the branch slot). A copy made with a fresh variable never survives:
  cse makes the copy's destination canonical on both paths or on neither (`make_regs_eqv`
  compares REGNO_LAST_UID), and a copy inside the arm is folded into its store by combine.
- **Retail's unused 16-byte slot between temporaries**: `s32 spare[4];` declared right after the
  object that takes the freed slot (`Vec n; s32 spare[4];`), with the scaled copy written
  through a reference (`scale(Vec &out, Vec v, f32 t)`) so no return temporary is made.
- **The first `cockpit ? a : b` test threaded past a later one** in my build but not in retail:
  writing the later choice as an inline helper (`lookLimit(h)`) leaves the inlined parameter copy
  at the join, so cse1's thread_jumps does not thread; it also flipped jump2's cross-jump of two
  identical timer tails to retail's direction.

## Big functions: gcse table size, arg order, unchanging pseudos (func_0041D140, 5432 B, 1103 -> 13)
- **A rotation of spill slots by one pseudo = gcse's PRE hash table has the wrong size.** gcse.c
  sizes the expression table as (insns entering gcse / 2) | 1 buckets and `pre_delete` creates the
  reaching registers bucket by bucket; reload gives spill slots in pseudo order. The hash of
  `(plus (reg r) (const_int c))` is 16983 + r + c (this build's rtx codes REG 69, CONST_INT 63,
  PLUS 83; the gcse dump prints "Expression hash table (N buckets"). So the same addresses come out
  in another slot order when the draft has a few insns more or less than retail before gcse. Find
  the bucket counts that give retail's order, then tune the insn count with knobs that leave the
  code alone: `const T &` vs by-value parameters of inline helpers that take literals (each
  literal bound to a reference adds a temporary store). An automatic toggle search over helper
  parameters (judge each variant, keep those whose register-masked shape is unchanged) found them.
- **`hi - lo` computed at run time on two constants** (`mtc1 $zero; sub.s` with lo stored by
  `swc1`): the bound is the result of `maxOf(const f32 &, const f32 &) { return a < b ? b : a; }`
  on literals (as func_003B2708), placed after the last join before the arithmetic. IEEE forbids
  folding x - 0.0, cse1 cannot see through the join and cprop has nothing to propagate. A by-value
  inline parameter whose argument is a caller variable is stored from the caller's register.
- **The order of argument-register copies follows the prototype, not the register numbers.**
  Under the EABI ints and floats are numbered separately, so `f(int *, J *, J *, f32 l1, f32 l2,
  V *, ...)` and `f(int *, J *, J *, V *, ..., f32 l1, f32 l2)` pass the same registers but emit the
  copies in another order; sched1 ranks ready insns by priority, then by register pressure (a copy
  whose source pseudo dies there first), then luid. Retail's `mov.s $f12/$f13` before `la $t2` at an
  IK call came from the floats being declared before the axis pointers. tools/schedtrace.py
  `--args FUNC --nth K` lists the copies in sched1 / sched2 order with their death status.
- **Spill reloads that retail hoists above unrelated stores** come from an RTX_UNCHANGING (`/u`)
  pseudo: the reference returned by an inline accessor (`const Quat &rotation() const`). A plain
  `const Quat &r = j.rot;` is set twice (0, then the address) at expansion and is not unchanging;
  reload copies the flag to the spill slot and sched2's true_dependence lets the load pass stores.
  The same works for a plain object pointer: `Automobile &automobile() const { return *car_; }`
  and `Automobile &vehicle = self->automobile(); Automobile *car = &vehicle;` made the spilled car
  pointer's reloads (`lw a0, slot` before each callee) pass the pointer stores in a wheel loop
  (func_003B5E80, last 12 of 735). A local `Automobile *const`, or a const reference bound to a
  temporary, is never unchanging.
- **A reload order that retail swaps at a call (v0 vs v1 first) can come from the previous call's
  return type.** A call that sets `$v0` (callee declared returning a pointer, result unused) resets
  sched_analyze's last uses/sets of v0, so the next reload into v0 stops depending on earlier v0
  users; the dependent counts then tie as in retail. func_0041D140's last 3 differences went away
  with `Vec *func_0041C6F8(...)` instead of `void` (same rule as `Quat *func_004225E0`, 001f7860).

## Address-taken locals, C vs C++, and local-alloc's fake lifetimes (func_00519E08, 1144 B, 240 -> 0)
- **An address-taken pointer local (`func_00531738(&entry)`) reloaded from its stack slot after
  some field stores but not others** = the file is C, not C++. g++ knows the local is addressable
  before expansion and gives it a fixed-scalar MEM (`/f`, MEM_SCALAR_P); under strict aliasing
  alias.c's fixed_scalar_and_varying_struct_p then says no in-struct store can touch it, so the
  pointer is never reloaded after `entry->x = v`. cc1 expands statement by statement: the local
  is a pseudo until `&entry` is seen, put_var_into_stack/addressof sets no scalar flag, and int
  stores through other pointers conflict with the slot by alias set. no-strict-aliasing reloads
  after every store (too many); unions on the stored fields do not help in C++. Count the
  `lw x, N($sp)` of the slot in retail and in each draft to tell the three apart.
- **`lw $v0, 0(...); ... lw $v0, 4($v0)` (a pointer and the value loaded through it share one
  register) where yours puts the pointer elsewhere**: local-alloc cannot tie through a MEM and,
  with INSN_SCHEDULING, extends every qty's life by one insn on both sides
  (local-alloc.c fake_birth/fake_death), so a block-local pointer never shares with the load it
  dies in. Retail's pointer was a global pseudo: one function-scope variable (`Field *field;`)
  used by two loops spans blocks, global.c allocates it with exact conflicts and it takes `$v0`.

## ee-gcc 2.9-991111 formatter notes (func_005AF850, 3352 B, MATCH 2026-11-26)
- PROMOTE_MODE widens every char local to SImode, so a `char c` variable always loads with `lb`.
  A single `lbu` whose value is sign-extended with `sll/sra` where it is used as a number, and
  reused for the loop test, is `*fmt` read directly everywhere (cse/gcse share the QImode load).
- Spill-slot order follows declaration order (out, ctx, end, width, plen, count, &remain).
- `if (len < prec) prec -= len; else prec = 0;` gives `subu; movz`; the `?:` form gives a movn
  shape and drops instructions. `padc = ' '` set inside each arm (retail loads 0x20 in both arms'
  delay slots).
- Reload's round-robin spill registers (reload1.c `last_spill_reg`) make two identical arms
  differ only in the reload register; cross-jumping then merges them in the draft and not in
  retail until the earlier reload count matches. Fix the earlier differences first.
- The `-991111-01` build differs from `-991111` in hazard nops (mtc1 -> c.eq.s, loop heads).

## One local reused for three values; `else if` vs `||` and cse's jump following (func_00353EE8, 2960 B, 162 -> 0)
- **Retail puts three successive float values in one register (`neg.s f5` slip, `sub.s f5 = 1 - ...`,
  `div.s f5`) and issues the multiply that reads the second before the divide that writes the
  third; yours issues the divide first and spreads them over more registers**: the source reuses
  one local (`x = |slip|; x = 1 - x * a; k += x * b; x = (p + q) / r; k += x * c;`). The single
  pseudo's anti-dependence orders sched1, and every later register shifts by one. The same goes for
  `s = load; s = (s + C1) / C2; v *= s;`, which reuses the load's register for the divide.
- **`if ((a > 0 && 0 < f) || (a < 0 && f < 0)) f *= g;` reuses an earlier zero register in the
  second test; retail loads a fresh `mtc1 $zero` there but still has a single `f *= g`**: write
  `if (a > 0 && 0 < f) f *= g; else if (a < 0 && f < 0) f *= g;`. The `else` label has two uses,
  so cse1 neither follows the jump into it (`LABEL_NUSES == 1` is required) nor skips around the
  first test. The second test keeps its own constant pseudo. jump2 then cross-jumps the two
  `f *= g` into retail's single one, with a `bc1tl` whose delay slot holds the multiply.
- **`&table[i].member` with `+0x70` folded into the symbol (`lui at; addiu at, 0x3720`) where retail
  keeps the base in a register and adds `idx + 0x70` first**: read the fields directly
  (`table[i].tone.b79`) rather than through a `T *p = &table[i].tone` pointer or an array member.

## Scheduling differences are not a compiler or flag problem (measured 2026-12-05)

- 46 matched functions rebuilt with one extra flag each: still matching 4 with -fno-schedule-insns2,
  2 with -fno-delayed-branch, 11 with -mcpu=r8000, 22 with -mcpu=r5000. The configuration is pinned.
- Best draft of 94 unmatched functions with 40 flags not in the earlier sweep: 0 matches.
- 26 order-only drafts with the 11 other installed compiler builds: none closer.
- Conclusion: do not add profiles for scheduling mismatches. Work them one by one in the source
  (tools/schedtrace.py, -fsched-verbose=5). Where -fno-sched-interblock helps, suspect that the
  original source had more basic blocks in that region (unverified per function).

## Constant stores swapped with a spill store (func_003B4040, 6 KB, 2 -> 0)

In a two-insn arm `obj.field = 2; flag = 1;` where `flag` is later spilled, sched1 issues `li 2`
and `li 1` together at t=0 (two ALUs). Reload puts the spill store right after `li 1`, so it gets
the earlier luid, and sched2 (same priority, same class, no dependents) then emits it before the
field store. Source order, `flag = field - 1`, `++flag` and copies from other variables do not
help: cse and gcse fold them all back to `li 1`. What works is holding the 2 in a local set once,
earlier (`s32 shiftSide = 2;` before the enclosing if). gcse cannot propagate a non-zero constant
into a memory store, so the store keeps reading a long-lived pseudo. sched1 then sees store and
`li 1` with equal rank and keeps source order. Reload rematerializes the REG_EQUIV constant
(`li 2`) right before the store. Signature: retail has `li a,2; li b,1; sw a,field; sw b,spill`
and yours swaps the two stores.

A 16-byte slot reserved in one arm but never written (no store anywhere, so flow did not delete
one) matched with an unused block-scope `Vec` declared before the arm's temporaries. A
Vec-returning inline with no `return` gives the same slot; m2-style `v = f(...)` stores into it.

## Filter pointers from gcse, case constants from an early variable (func_0037EA78, 2640 B, 581 -> 0)

- **Per-branch `addiu sN, self, OFF` reused after the if.** Retail computes a filter's address in
  both arms (`if (first) init(self + OFF, ...) else step(self + OFF, ...)`) and reads the value later
  through the same saved register. A pointer variable declared before the if computes it once, and
  `M2C_FIELD(self, f32 *, OFF)` folds the offset into the load. What works is reading back through an
  inlined getter, `static inline f32 current(char *f) { return *(f32 *)f; }` with
  `current(self + OFF)`. The parameter is a separate `(set p (plus self OFF))`, and gcse PRE finds it
  fully redundant with the two arms' argument computations, so it reuses their register. 581 -> 78
  in one step.
- **`beq v0, sN` for a `case 1:` with `li sN, 1` far above.** A switch compares against a constant
  that MIPS must load into a register. cse substitutes an older pseudo known to hold 1 in the same
  extended block. That pseudo must have a real use, or the jump pass deletes it before cse; an
  unused `s32 one = 1` does nothing. Retail had the variable passed where a literal 1 would go (the
  flag of both `func_00384EE8` calls, which gcse later folds back to `li a2, 1`).
- **Switch layout.** Both case tests come first, then `b out`, then the bodies in source order, and
  the identical `count = N` tails are cross-jumped into one `sw v0, 0(s0)`. An if/else-if puts body 0
  right after its test.
- **A delay slot that holds a load from the then-block on a non-likely `bc1f`.** That load sat
  before the branch in the source (`f32 fadeEnd = self->f250;` above `if (fadeStart < fade)`).
  Otherwise dbr fills the slot with the last store before the branch.

## Case study: disjoint temporary lifetimes and shared branches

See [func_00349418 (APEX)](ee-gcc-2.96-apex.md) for native-confirmed
examples of shared-arm delay-slot duplication, the historical call-boundary
USE marker, interference across disjoint temporary lifetimes, and moving a
quantity from local to global allocation by reusing a source variable.

## Separate float conversion from in-place scaling (RaceDisplayUtil::getScaledColor, 003AFE18, 176 B, MATCH)

A combined initializer `float x = (float)channel * scale;` and the staged form
`float x = (float)channel; x *= scale;` can produce the same operations but
very different scheduling and allocation on Sony EE-GCC 2.96. In this color
utility, convert all four channels, scale them in place, apply the upper and
lower clamps in separate stages, convert back to integers, and pack unsigned
channel values. The staged representation was motivated by the corresponding
GTHD function (00472120), not by a claim to have recovered its exact source.

Native controls on this function (same -O2 -G0 -fno-exceptions
-fno-strict-aliasing profile, no compiler changes): the combined-product
candidate differed in 20 of 44 words. After separating conversion and scale,
regmove preserves an in-place multiplication on the existing SF pseudo. The
four tied FP quantities have three members instead of four, with weighted
reference counts unchanged. In sched1, the green product's register weight
changes from 0 to +1, tying the zero load (+1); the critical-path priorities
remain equal. With dependency class also equal, the zero load wins the
forward-dependent-count tie-break (five versus two). It issues at cycle 7
rather than 10. Its local allocation interval changes from 40..58 to 28..58
(half-instruction slots). The other FP quantity intervals are unchanged.
The resulting allocation order is blue, alpha, zero, green, 255, red, with
all six retail FP homes. The second scheduler now produces the retail order.

When diagnosing this symptom, compare the actual pre-reload RTL and
register-weight values, not only the final assembly or individual pseudo
lifetimes. The register-weight comparison is skipped after reload; equal
post-reload priorities may instead resolve by incoming instruction order.
A temporary diagnostic reordering of the local quantities left six schedule
mismatches; that intervention is not part of the accepted source. Merely
naming intermediates or moving the constant declaration did not help.
The final source uses the existing neighboring 003AFEC8 single-instruction
min/max idiom; replacing it with native C++ min/max operators in the final
source differs in 38 of 44 words. No new compiler profile is required.

The stock compiler produces all 44 retail words with no relocations; the
Tourist Trophy counterpart at 0038F548 is byte-identical. The complete GT4
link on 28c376d691bf98f093e2a17ef92cc5d972342f8a with the source and caller
prototype corrections reproduces both original text and data. This is a
verified source representation and compiler mechanism, not proof of the
original variable names or statement spelling.


### MPEG reference gather: nested statement macros (func_00569938)

With the stock EE-GCC 2.96 profile, the initial C++ gather reconstruction
was 18/352 instructions off: nine count-up loops put the exit comparison
before the destination cursor update. Native RTL dumps locate the difference
in sched1, before delay-slot filling. A reusable statement macro for a complete
row-copy operation (sample-copy groups followed by the row and cursor updates)
reproduces the retail order. The adjacent func_00569EB8 uses a comparable
COPY64 statement macro. Removing the inner sample groups gives 81/352
differences; separate chroma transfer temporaries give 77/352 differences.
A shared row-scoped transfer temporary with both grouping levels gives MATCH
(352 instructions). The loop-note effect explains the tested reconstruction,
not necessarily the original source spelling. This is not a standalone
single-iteration wrapper around cursor increments.

## A stack copy of the input as addressable scalars (func_00424F18 near miss, 3x4 inverse, 150 insns)

- **A prologue that copies a matrix element by element into stack slots, one slot apart from the
  others, and then reads the copies** comes from scalar locals whose address is taken, not from
  a local array or struct. In func_00424F18 the original stores `in[0][0]` at `sp+0`, the
  ConstRow temporary of the row proxy at `sp+0x10`, and the other 11 elements at `sp+0x20..0x48`;
  the frame is 0x90 with f20-f26 saved.
- Reproduced exactly (frame, saves, load/store/copy prologue, total length) by twelve locals
  declared in order with their initializers, `float ax = (*in)[0][0], ay = (*in)[0][1], ...`,
  and all of the math in a `static inline int inv34(Mat *out, const float &ax, ..., const float
  &cw)` called as `return inv34(out, ax, ..., cw);`. Each local gets its slot at its declarator,
  which is why the proxy temporary of `ax`'s initializer lands between `ax` and `ay`. Binding by
  `const float &` to an inline function that uses a reference more than once keeps the locals in
  memory.
- Forms that do not give the frame: plain scalars stay in registers (131 insns, no copy); a
  16-byte-aligned vector struct packs the copies differently (229 insns).
- Still open: the original computes all 18 products (the six determinant products and the twelve
  cofactor products) before the `det == 0` test, with only the subtractions after it, and presets
  the result register to 0. With the helper above the cofactor products stay after the branch,
  and making them locals before the test changes the length (148). The frame model is the part
  to keep.
