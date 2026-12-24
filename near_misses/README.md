# Near misses

Drafts that are close but do **not** match yet. They are not built, not linked and not counted
as progress. Help closing any of them is welcome.

To try one:

    python tools/match.py check ADDR near_misses/func_ADDR.cpp

Notes on what has already been tried are in `knowledge/attempts.jsonl` (search for the address
in lowercase); please read them first. When a function matches, send a pull request that adds the
source under `src/` and removes the draft here. The rules in `tools/asm_policy.py` apply.

This is a snapshot from 2026-12-05.

The drafts for 00498B28 and 004A7FA8 reproduce the bytes only with a steering form
(do { } while (0) wrappers, SET64 packet macros, single-use pointer helpers); the counts in the
table are for their natural form. They were taken out of `src/` on 2026-12-20.

The drafts for 0011A2D8, 0039A480, 004522D8, 0049B850 and 004A6290 also contain do { } while (0)
wrappers that change the generated code (checked 2026-12-22: written as a plain block, as plain
statements or as an inline function, the code differs). Their first count is for the plain form;
the figure in brackets is the draft as written, which the rules do not accept.

D92 policy audit (2026-12-22): the drafts for 003814A0, 003CA698, 0052B6A0, 00423DD8, 003B8EA0,
004A0F68, 004AB6D8 and 00580CD8 depend on constructs the rules do not accept (single-use pointer
aliases, `*&x` forms, a single-use parameter copy, volatile on memory that is not MMIO). Their first
count is for the form without them; the figure in brackets is the draft as written. The volatile in
004A0F68, 004AB6D8 and 00580CD8 is on state shared with interrupt handlers (DMA/VIF path flags,
CD client globals), which a ruling may yet accept as semantic.

D99 profile re-sweep (2026-12-22): the clean forms of 004A0F68 and 00580CD8 do best under
ee-gcc2.96-nogcse (78) and ee-gcc2.9-O1 (137); their first counts are those figures (the drafts as written
keep their own profile). 003EC2B8 and 00564B18 were counted under the excluded nosched1 profile and are
now judged under the allowed ones.

D100 ruling (2026-12-22): the 00611CF0 draft reuses its start index as the constant 1 stored to four
fields (a reused unrelated local, not accepted); its first count (40) is for literal 1 stores.

D100 ruling (2026-12-22): the 00549258 draft's READ_LE32 macro expands to four inline asm statements
(two per read), over the limit of two; its first count (10) is for the asm-free packed-field form.

D103 (2026-12-22): 00423DD8 is now the clean inline Rot constructor form (10 of 34, no local copy of
the angle); the by-value constructor parameter gives retail's addressable copy of the angle.

D104 (2026-12-22): 0052B6A0 now writes size1/size2 through an inline header_size(&flags, &size) helper
(no *& forms): 2 of 267 policy-clean.

D105 (2026-12-22): rulings: the 0052B6A0 pointer-out header_size helper and the if (qwc) guard inside the
shared reserve() helper are accepted; 0049B540 joins at 49 of 195 in that clean helper form.

D107 (2026-12-22): history hunt: 00564B18 is now the C constructor-body form from work/D1/b18_h1.cpp,
11 of 35 under the default profile (the C++ constructor form was 14).

D115 (2026-12-22): 004A0F68 is now a clean form (only the DMA register volatile) with the list removal
written in the function body, 58 of 117 under ee-gcc2.96-nogcse (the clean form was 78).

D119 (2026-12-22): 003905B0 binds the virtual call's result to a const Vec3 & instead of a single-use
`Vec3 *pp = &p` alias (still 3 of 44; a plain copy is 43).
D286 (ruling): the call is now spelled as a real C++ virtual call (Obj declares 7 virtuals before
`Vec3 get(f32)`) instead of the hand-built VEntry delta/fn call; still 3 of 44.

D287 (ruling): 001C9468 writes the six zeroed words at 0x3C..0x50 as two 3-int arrays cleared
pairwise by index, which explains the store interleave of the earlier field form; still 2 of 82.

D123 (2026-12-22): 003F9340 added at 3 of 75 (default profile), from the tracker form r105/v9340.
00560778 added at 5 of 195 (tracker form r130/0778 was 7; ring now stored before the cache flush).

D124 (2026-12-22): 005654E0 added at 5 of 110, from the tracker form res4/5654e0/slots_after_kind.

D129 (2026-12-22): 00403260 added at 16 of 606 (the as-written draft without its pb/pa/g aliases).

D131 (2026-12-22): 004A0F68 58 -> 56 (count = 0x78 declared after the early return; found by
tools/regsearch.py run with its do { } while (0) recipes disabled).
004B1C70 10 -> 8 (func_00577F80 declared throw(); translation-unit context search, tools/tu_context.py).

D132 (2026-12-22): 0049B540 49 -> 47 (bx read after by and z; ruling: order of independent field-read
initialisations accepted).
003FFD10 167 (447 long) -> 93 of 445: half computed after the ang initialiser in the third block (regsearch).

D177/D178 (2026-12-22): 004A0F68 56 -> 55 (count = 0x78 after the callback id init; the second
func_005B72A8 after the h2/prev local inits; the removal written if (!prev) ... else; ruling: guided
local-init order plus a natural if inversion accepted).

D179/D180 (2026-12-22): 003F8D70 added at 74 of 169 (mode = self[0xF81A] read before the flags & 1
early return; ruling: an early side-effect-free field read is natural). 004A6290: the clean plain form
reaches 90 of 130 (set64(t) written after set32(p + 8) and the fl read; ruled natural; kept in the
tracker, work/r275/cand_004A6290_90.cpp; this file stays the do-while form).
D220 (ruling): 004A6290 clean best 89 of 130 (the s->cur update written after p[3]/p[1], the store
order of the file's reserve() helper; work/r315/cand_004A6290_89.cpp).
D229 (ruling): 004A6290 clean best 90 of 130 (work/r325/best_004A6290_90.cpp): the last quad is written
through set32 like the loop's quads. The 89 form wrote that quad by hand (reg, w0, w4, against set32's
w0, w4, reg): a mixed-style variant, not used.
D300 (ruling): the D229 90 form is retracted: its head quads were stored non-sequentially (p+8 before
p+4/p+12) and its set64/set32 helpers wrote their fields in opposite orders. The strict sequential form
(set64 p+4, set32 p+8, set64 p+12; unused reserve() helper dropped) is 99 of 130:
work/r397/clean_004A6290_99.cpp. This file stays the do-while form.

D308 (ruling): 00530630 as written (2 of 308) stores src.b before src.a, a non-sequential store order (the D300 rule); the 2 is retracted. The strict sequential form (src.a = 1; src.b = D_0064B47C->a) is 32 of 308: work/r405/clean_00530630_32.c (from work/r404/0630/seq.c). This file stays the as-written form.

D309 (rulings): 005B2808 as written (2 of 40) mixes h->arg with direct D_00889A40.func and stores arg before func (non-sequential); retracted. The consistent, sequential form (h->func then h->arg) is 9 of 40: work/r406/clean_005B2808_9.c. 00336068 as written (2 of 98) tests count > one - 1, a contrived compare kept to defeat cse, and uses a single-use constant two; rejected. The natural form (count >= one, no two) is 84 of 98 at true length: work/r406/clean_00336068_84.cpp. Both files stay the as-written forms. D313 CORRECTION: named constant locals are an accepted class, so two = 2 is acceptable; only the contrived count > one - 1 compare is rejected. The strict clean count for 00336068 is 8 of 98 (count >= one with one/two named constants): work/r405/6068/ge_one.cpp (copy work/r410/clean_00336068_8.cpp).

D312 (ruling): 003CA698 clean count 28 of 268 (work/r408/clean_003CA698_28.cpp): multi-use component
pointers px/py/pz (&pt[i].x/.y/.z, 4/2/4 uses) used consistently for every pt[i] access, Vec3 pt[4],
no po alias. The D92 rejection applied to the old single-use aliases alongside po; the file stays as written (3).

D320 (ruling): 00394C20 as written (3 of 35) stores the listener fields f18, f20, f8, fC, f10, f14, f1C
non-sequentially (D300 rule, no matched sibling idiom); retracted. The sequential form is 9 of 35:
work/r416/4c20/seq.cpp (copy work/r417/clean_00394C20_9.cpp). The file stays as written.

D330 (ruling): 00580CD8 clean count 156 of 186 (work/r426/clean_00580CD8_156.c): volatile only on the CD
client flags D_00655EE0/EE8/EEC/EF8, which the matched libcdvd sources in src/libstream/unit_0057A128 declare
volatile themselves (state shared with the RPC callbacks); D_00655EE4 and D_00655F08 stay plain as in the
matched files. The as-written 4 (volatile on EE4/F08 too) stays rejected; that is the open owner question.

D332 (ruling): 004A4DE0 and 004A4F48 now store the IMAGE tag in sequential order in Entry::image()
(data, then reg); counts unchanged (13 and 25).

D343 (ruling): 00423DD8 is 2 of 34 in the idiom of its matched sibling func_00425670 (the same
sincos): `float a = angle;` bound to sincos's const float & (the matched precedent supersedes the D92
objection to a single-use parameter copy) and the single-use value `float sy = s * in[1];`; was 9.
Left: retail loads c before s from the sincos outputs.

D359 (ruling, applied D360): 00216988 declares func_004A6668 void, as its matched definition and three matched callers do. The f32 return it had scored 3 but was an unfaithful signature that changed codegen, so the clean count is 12/303.

D351 (ruling): 003CA168 is 14 of 320 with func_004860E8 declared as its matched definition and the
matched caller func_0042DAE0 declare it, (f32 *keys, int count, f32 t). The earlier 12 declared it
float-first (t, keys, count): the registers are the same, but gcc emits the argument copies in
prototype order, so that was an unfaithful signature (same class as the rejected 0039A908 return-self
and 00421828 Out * forms).

D188/D189 (2026-12-23): 003F8D70 back to its natural order, 117 of 169 (ruling). The 74 of 169 form
read mode = self[0xF81A] before the flags & 1 early return; retail reads it after that return, so the
early read was a row-alignment workaround and is not used. The natural text is certified as the
original up to register allocation (time in $v1 instead of $a1, plus one copy).

D190/D191 (2026-12-23, rulings): 003E8790 re-judged without reusing kind (flags >> 6) as the loop-2
mask 0x33 (a reused unrelated local): its own edges local, 11 of 262 (the reuse gave 5). 00548E20:
the 0xFF case now returns 0 instead of falling off an int function (undefined behaviour): 2 of 97
(12 before; the earlier note that return 0 changed the layout no longer holds). 005303F0: cleaner
equal form (no api local, buf after the settings stores), still 11 of 99.

D197 (2026-12-23, clean-form profile sweep): 0011A2D8's clean form (the do-while as a plain
statement) is 89 of 122 under the default profile (strict aliasing lets five loads move ahead of
the stores, and every row that moves then agrees with retail); 94 under no-strict-aliasing.
00580CD8 corrected to 157: the 137 recorded by D99 came from ee-gcc2.9-O1, whose 0x90 frame does
not match retail's 0xB0 (2.9-991111 gives 0xB0), so it was a row-alignment artifact.

D198 (2026-12-23, ruling): 004522D8's 17 needed volatile on a RAM local (union VuOut v, pinning a
re-read): rejected as non-MMIO volatile; the clean form is 29 of 54.

D198: 004A7FA8's natural form (the packet stores as static inline functions) drops from 127 to 74
of 128 once its single-use aliases (char *r, Quad *t) are removed (an oracle climb found the first).

D199 (2026-12-23, rulings): 004A7FA8's 72 (d[0] stored after d[1]/d[2]) is a non-sequential store
order found by search and is not accepted; 74 stays. 00611CF0's literal-1 form (40) still reused vol
for two values and had single-use y/b7 locals; the strict clean form is 47 of 164.

D201 (2026-12-23, ruling): 004AB6D8's clean form with the path3 if/else written negated first
(equivalent branch order) is 124 of 150.

D203 (2026-12-23, ruling): 003814A0's clean form with the info test written if (info < 0) first
(equivalent branch order) is 377 of 458.

D208 (2026-12-23, ruling): 004C0D78 (tracker only, no file here): the faithful clean form reads
o->entries at every use, as retail does after func_004C3850, and is 99 of 109
(work/r303/0d78_oe.cpp). The earlier 94 text cached o->entries across that call; it was unfaithful
and is not used.

D209 (2026-12-23, ruling): 00578598 is asm-only and out of scope under the current policy: retail
uses $at (sra $at, $a1, 31; or $a0, $a0, $at), which gcc never allocates, so the code is asm text.

D212 (2026-12-23, ruling): 004B1C70 and 00548E20 match byte for byte when their lwl/lwr asm
intrinsics are marked __asm__ volatile (work/r308/1c70_vol_EVIDENCE.cpp, 177 of 177;
work/r308/8e20_vol_EVIDENCE.c, 97 of 97). The volatile acts only as a sched1/sched2 barrier, which
the rules reject as barrier pinning, so both stay open at their non-volatile counts (8 and 2).
Owner policy question: accepting asm volatile as a memory-intrinsic qualifier would add these two
matches.

D218 (ruling): 004AA168 (tracker row, no file here) scored 22 of 27 only with __asm__ volatile on its
pextlb/ppacb intrinsics, the same scheduling-barrier class as D212; its clean count is 28 of 27 (true
length, work/r314/best_004AA168_28.c). Same owner policy question.
D238 (correction): the D237 blind 20 for 004AA168 moved alpha = color & 0xFF000000 after the
spr->scaled store that reads alpha (a read of an uninitialised variable, UB), not just after the ppacb.
It is not valid (work/r334/REJECTED_UB_004AA168_20.c). With the mask computed after the ppacb and before
its use the count is 28 again (work/r334/cand_004AA168_28_alpha_after_ppacb.c). Clean best stays 28 of 27.

D241 (ruling): 00423DD8 is 9 of 34 with out[1] = in[1] * r.c + r.s * in[0] (commutative operand
order of the float multiply/add, accepted as natural source; was 10). 2 register-only differences
remain after forcing.
D252: 003EC2B8 (7 of 29) is certified at distance 1 on a global-allocation priority tie: value
(2 refs over 13 insns) is allocated before ret (3 refs over 22); retail allocates ret first. Callee
types, throw(), a by-value Str return and if/else shapes leave it at 7. The permuter matches it only
with a contrived `if (ret || value)` whose identical branches add dead refs (rejected).
D222: 00611CF0's clean form (no reused local) is 46 of 164 under the default profile (strict aliasing),
against 47 under ee-gcc2.96-no-strict-aliasing (work/r318/best_00611CF0_46.cpp); this file keeps the
as-written form. A profile sweep of every file here found no other profile gain.

D223: 00611CF0 clean 46 -> 39 (work/r319/best_00611CF0_39.cpp): the x/y and b7 copies as inline setters
with int parameters, setpos(voice, t->x, t->y) and finish(voice, t->b7) storing 0x20 then 0x88 in the
same order. Retail loads x/y with lw (the int fields, truncated by sh), not lhu, and loads b7 before
the 0x20 byte store. Left: t->b2 read before the 0x1f byte store, and the constant 1 in $s3 (ours $s7)
rotating $s3-$s7.

| Function | Differing | Instructions | Compiler profile |
|---|---:|---:|---|
| [00579F38](func_00579F38.cpp) | 47 (draft 1 short) | 72 | ee-gcc2.96-no-strict-aliasing |
| [00450310](func_00450310.cpp) | 21 | 97 | ee-gcc2.96-no-strict-aliasing |
| [004522D8](func_004522D8.cpp) | 29 (17 volatile form; 13 with do-while) | 54 | ee-gcc2.96-nsa-nosib-as2004 |
| [0054D0F0](func_0054D0F0.cpp) | 2 | 85 | ee-gcc2.96-no-strict-aliasing |
| [001C9468](func_001C9468.cpp) | 2 | 82 | ee-gcc2.96-no-strict-aliasing |
| [00394C20](func_00394C20.cpp) | 9 (3 non-sequential as written) | 35 | ee-gcc2.96-no-strict-aliasing |
| [003905B0](func_003905B0.cpp) | 3 | 44 | ee-gcc2.96-nsa-nosib-as2004 |
| [003EC2B8](func_003EC2B8.cpp) | 7 | 29 | default |
| [004A4DE0](func_004A4DE0.cpp) | 13 | 89 | ee-gcc2.96-no-strict-aliasing |
| [004A4F48](func_004A4F48.cpp) | 25 | 93 | ee-gcc2.96-no-strict-aliasing |
| [00498B28](func_00498B28.c) | 25 | 93 | ee-gcc2.96-no-strict-aliasing |
| [004A7FA8](func_004A7FA8.cpp) | 74 | 128 | ee-gcc2.96-no-strict-aliasing |
| [00332550](func_00332550.cpp) | 4 | 101 | ee-gcc2.96-no-strict-aliasing |
| [00580CD8](func_00580CD8.c) | 156 (4 as written) | 186 | ee-gcc2.9-991111 |
| [00216988](func_00216988.cpp) | 12 | 303 | ee-gcc2.96-no-strict-aliasing |
| [004B2CF8](func_004B2CF8.cpp) | 5 | 14 | default |
| [004AB9C0](func_004AB9C0.c) | 15 | 35 | ee-gcc2.96-no-strict-aliasing |
| [004AB6D8](func_004AB6D8.cpp) | 114 (6 as written) | 150 | ee-gcc2.96-no-strict-aliasing |
| [00611CF0](func_00611CF0.cpp) | 39 clean, default profile (40 reused-local form; 6 as written) | 164 | ee-gcc2.96-no-strict-aliasing |
| [005786F0](func_005786F0.cpp) | 6 | 43 | default |
| [004A0F68](func_004A0F68.cpp) | 55 | 117 | ee-gcc2.96-nogcse |
| [003B8EA0](func_003B8EA0.cpp) | 166 (7 as written) | 218 | ee-gcc2.96-nsa-nosib-as2004 |
| [0011A2D8](func_0011A2D8.cpp) | 89 (8 with do-while) | 122 | ee-gcc2.96-no-strict-aliasing |
| [005B94A0](func_005B94A0.c) | 8 | 42 | ee-gcc2.9-991111 |
| [00421828](func_00421828.cpp) | 10 (draft 1 short) | 46 | ee-gcc2.96-no-strict-aliasing |
| [00578598](func_00578598.cpp) | 10 (asm-only, out of scope) | 22 | ee-gcc2.9-991111 |
| [00549258](func_00549258.cpp) | 10 (3 as written) | 28 | ee-gcc2.96-no-strict-aliasing |
| [00564B18](func_00564B18.cpp) | 11 | 35 | default |
| [00533790](func_00533790.c) | 7 | 341 | default |
| [0049FF38](func_0049FF38.cpp) | 13 | 25 | default |
| [001CD5F8](func_001CD5F8.cpp) | 14 | 146 | ee-gcc2.96-no-strict-aliasing |
| [0010D080](func_0010D080.cpp) | 2 | 152 | ee-gcc2.96-no-strict-aliasing |
| [00119F28](func_00119F28.cpp) | 7 | 144 | ee-gcc2.96-no-strict-aliasing |
| [00471550](func_00471550.c) | 3 | 122 | ee-gcc2.96-nsa-nogcse |
| [00336068](func_00336068.cpp) | 8 (2 contrived compare as written) | 98 | ee-gcc2.96-no-strict-aliasing |
| [00217058](func_00217058.cpp) | 2 | 471 | ee-gcc2.96-no-strict-aliasing |
| [0041E678](func_0041E678.cpp) | 59 (41 aligned) | 601 | ee-gcc2.96-no-strict-aliasing |
| [003814A0](func_003814A0.cpp) | 377 (13 as written) | 458 | ee-gcc2.96-nsa-nogcse |
| [004A6290](func_004A6290.cpp) | 99 clean, tracker (12 with do-while) | 130 | ee-gcc2.96-no-strict-aliasing |
| [004AC400](func_004AC400.cpp) | 3 | 7 | ee-gcc2.96-no-strict-aliasing |
| [00548A80](func_00548A80.cpp) | 5 | 167 | ee-gcc2.96-no-strict-aliasing |
| [005B2808](func_005B2808.c) | 9 (2 mixed/non-sequential as written) | 40 | ee-gcc2.9-991111 |
| [00338088](func_00338088.cpp) | 2 | 176 | ee-gcc2.96-no-strict-aliasing |
| [004B1C70](func_004B1C70.cpp) | 8 | 177 | ee-gcc2.96-no-strict-aliasing |
| [003CA168](func_003CA168.cpp) | 14 | 320 | ee-gcc2.96-no-strict-aliasing |
| [003CA698](func_003CA698.cpp) | 28 clean (3 as written) | 268 | ee-gcc2.96-no-strict-aliasing |
| [003E8790](func_003E8790.cpp) | 11 (5 with the reused kind) | 262 | ee-gcc2.96-nsa-nosib-as2004 |
| [003FFD10](func_003FFD10.cpp) | 93 | 445 | ee-gcc2.96-no-strict-aliasing |
| [004A81A8](func_004A81A8.cpp) | 602 (strict sequential, D317) | 585 | ee-gcc2.96-no-strict-aliasing |
| [00590978](func_00590978.c) | 9 | 58 | ee-gcc2.9-991111 |
| [005B2808](func_005B2808.c) | 2 | 40 | ee-gcc2.9-991111 |
| [004B1C70](func_004B1C70.cpp) | 12 | 177 | ee-gcc2.96-no-strict-aliasing |
| [003B0D18](func_003B0D18.cpp) | 8 | 111 | ee-gcc2.96-no-strict-aliasing |
| [003CA168](func_003CA168.cpp) | 12 | 320 | ee-gcc2.96-no-strict-aliasing |
| [003CA698](func_003CA698.cpp) | 3 | 268 | ee-gcc2.96-no-strict-aliasing |
| [003FFD10](func_003FFD10.cpp) | 167 (56 aligned) | 445 | ee-gcc2.96-no-strict-aliasing |
| [004A81A8](func_004A81A8.cpp) | 603 (365 aligned) | 585 | ee-gcc2.96-no-strict-aliasing |
| [0041CB20](func_0041CB20.cpp) | 5 | 392 | ee-gcc2.96-stl |
| [00423DD8](func_00423DD8.cpp) | 2 | 34 | default |
| [0049B850](func_0049B850.cpp) | 26 (8 with do-while) | 215 | ee-gcc2.96-no-strict-aliasing |
| [0049B540](func_0049B540.cpp) | 47 | 195 | ee-gcc2.96-no-strict-aliasing |
| [004BDF68](func_004BDF68.c) | 10 | 275 | ee-gcc2.96-no-strict-aliasing |
| [0052B6A0](func_0052B6A0.c) | 2 | 267 | default |
| [00530630](func_00530630.c) | 32 (2 non-sequential as written) | 308 | ee-gcc2.96-as2004 |
| [00558FD8](func_00558FD8.cpp) | 4 | 213 | ee-gcc2.96-no-strict-aliasing |
| [00508488](func_00508488.cpp) | 40 | 100 | default |
| [00548E20](func_00548E20.c) | 2 (12 as the no-return-value UB form) | 97 | ee-gcc2.96-no-strict-aliasing |
| [004B4CC0](func_004B4CC0.cpp) | 25 | 100 | default |
| [005303F0](func_005303F0.c) | 11 | 99 | ee-gcc2.96-no-strict-aliasing |
| [003F9340](func_003F9340.cpp) | 3 | 75 | default |
| [00560778](func_00560778.cpp) | 5 | 195 | ee-gcc2.96-no-strict-aliasing |
| [005654E0](func_005654E0.cpp) | 5 | 110 | ee-gcc2.96-no-strict-aliasing |
| [00403260](func_00403260.cpp) | 16 | 606 | ee-gcc2.96-no-strict-aliasing |
| [003F8D70](func_003F8D70.cpp) | 113 | 169 | ee-gcc2.96-no-strict-aliasing |
| [001CB3A0](func_001CB3A0.cpp) | 135 | 163 | ee-gcc2.96-no-strict-aliasing |
