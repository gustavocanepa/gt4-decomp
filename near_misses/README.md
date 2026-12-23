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

| Function | Differing | Instructions | Compiler profile |
|---|---:|---:|---|
| [00579F38](func_00579F38.cpp) | 47 (draft 1 short) | 72 | ee-gcc2.96-no-strict-aliasing |
| [00450310](func_00450310.cpp) | 21 | 97 | ee-gcc2.96-no-strict-aliasing |
| [004522D8](func_004522D8.cpp) | 17 (13 with do-while) | 54 | ee-gcc2.96-nsa-nosib-as2004 |
| [0054D0F0](func_0054D0F0.cpp) | 2 | 85 | ee-gcc2.96-no-strict-aliasing |
| [001C9468](func_001C9468.cpp) | 2 | 82 | ee-gcc2.96-no-strict-aliasing |
| [00394C20](func_00394C20.cpp) | 3 | 35 | ee-gcc2.96-no-strict-aliasing |
| [003905B0](func_003905B0.cpp) | 3 | 44 | ee-gcc2.96-nsa-nosib-as2004 |
| [003EC2B8](func_003EC2B8.cpp) | 7 | 29 | default |
| [004A4DE0](func_004A4DE0.cpp) | 13 | 89 | ee-gcc2.96-no-strict-aliasing |
| [004A4F48](func_004A4F48.cpp) | 25 | 93 | ee-gcc2.96-no-strict-aliasing |
| [00498B28](func_00498B28.c) | 25 | 93 | ee-gcc2.96-no-strict-aliasing |
| [004A7FA8](func_004A7FA8.cpp) | 127 | 128 | ee-gcc2.96-no-strict-aliasing |
| [00332550](func_00332550.cpp) | 4 | 101 | ee-gcc2.96-no-strict-aliasing |
| [00580CD8](func_00580CD8.c) | 137 (4 as written) | 186 | ee-gcc2.9-991111 |
| [00216988](func_00216988.cpp) | 3 | 303 | ee-gcc2.96-no-strict-aliasing |
| [004B2CF8](func_004B2CF8.cpp) | 5 | 14 | default |
| [004AB9C0](func_004AB9C0.c) | 15 | 35 | ee-gcc2.96-no-strict-aliasing |
| [004AB6D8](func_004AB6D8.cpp) | 125 (6 as written) | 150 | ee-gcc2.96-no-strict-aliasing |
| [00611CF0](func_00611CF0.cpp) | 40 (6 as written) | 164 | ee-gcc2.96-no-strict-aliasing |
| [005786F0](func_005786F0.cpp) | 6 | 43 | default |
| [004A0F68](func_004A0F68.cpp) | 55 | 117 | ee-gcc2.96-nogcse |
| [003B8EA0](func_003B8EA0.cpp) | 166 (7 as written) | 218 | ee-gcc2.96-nsa-nosib-as2004 |
| [0011A2D8](func_0011A2D8.cpp) | 94 (8 with do-while) | 122 | ee-gcc2.96-no-strict-aliasing |
| [005B94A0](func_005B94A0.c) | 8 | 42 | ee-gcc2.9-991111 |
| [00421828](func_00421828.cpp) | 10 (draft 1 short) | 46 | ee-gcc2.96-no-strict-aliasing |
| [00578598](func_00578598.cpp) | 10 | 22 | ee-gcc2.9-991111 |
| [00549258](func_00549258.cpp) | 10 (3 as written) | 28 | ee-gcc2.96-no-strict-aliasing |
| [00564B18](func_00564B18.cpp) | 11 | 35 | default |
| [00533790](func_00533790.c) | 7 | 341 | default |
| [0049FF38](func_0049FF38.cpp) | 13 | 25 | default |
| [001CD5F8](func_001CD5F8.cpp) | 14 | 146 | ee-gcc2.96-no-strict-aliasing |
| [0010D080](func_0010D080.cpp) | 2 | 152 | ee-gcc2.96-no-strict-aliasing |
| [00119F28](func_00119F28.cpp) | 7 | 144 | ee-gcc2.96-no-strict-aliasing |
| [00471550](func_00471550.c) | 3 | 122 | ee-gcc2.96-nsa-nogcse |
| [00336068](func_00336068.cpp) | 2 | 98 | ee-gcc2.96-no-strict-aliasing |
| [00217058](func_00217058.cpp) | 2 | 471 | ee-gcc2.96-no-strict-aliasing |
| [0041E678](func_0041E678.cpp) | 59 (41 aligned) | 601 | ee-gcc2.96-no-strict-aliasing |
| [003814A0](func_003814A0.cpp) | 383 (13 as written) | 458 | ee-gcc2.96-nsa-nogcse |
| [004A6290](func_004A6290.cpp) | 97 (12 with do-while) | 130 | ee-gcc2.96-no-strict-aliasing |
| [004AC400](func_004AC400.cpp) | 3 | 7 | ee-gcc2.96-no-strict-aliasing |
| [00548A80](func_00548A80.cpp) | 5 | 167 | ee-gcc2.96-no-strict-aliasing |
| [005B2808](func_005B2808.c) | 2 | 40 | ee-gcc2.9-991111 |
| [003CAAC8](func_003CAAC8.cpp) | 26 | 256 | default |
| [00338088](func_00338088.cpp) | 2 | 176 | ee-gcc2.96-no-strict-aliasing |
| [004B1C70](func_004B1C70.cpp) | 8 | 177 | ee-gcc2.96-no-strict-aliasing |
| [0039A480](func_0039A480.cpp) | 20 (14 with do-while) | 29 | default |
| [003B0D18](func_003B0D18.cpp) | 8 | 111 | ee-gcc2.96-no-strict-aliasing |
| [003CA168](func_003CA168.cpp) | 12 | 320 | ee-gcc2.96-no-strict-aliasing |
| [003CA698](func_003CA698.cpp) | 212 (3 as written) | 268 | ee-gcc2.96-no-strict-aliasing |
| [003E8790](func_003E8790.cpp) | 5 | 262 | ee-gcc2.96-nsa-nosib-as2004 |
| [003FFD10](func_003FFD10.cpp) | 93 | 445 | ee-gcc2.96-no-strict-aliasing |
| [004A81A8](func_004A81A8.cpp) | 603 (365 aligned) | 585 | ee-gcc2.96-no-strict-aliasing |
| [0046D100](func_0046D100.cpp) | 30 | 402 | ee-gcc2.96-no-strict-aliasing |
| [0041CB20](func_0041CB20.cpp) | 5 | 392 | ee-gcc2.96-stl |
| [00423DD8](func_00423DD8.cpp) | 10 | 34 | default |
| [0049B850](func_0049B850.cpp) | 26 (8 with do-while) | 215 | ee-gcc2.96-no-strict-aliasing |
| [0049B540](func_0049B540.cpp) | 47 | 195 | ee-gcc2.96-no-strict-aliasing |
| [004BDF68](func_004BDF68.c) | 10 | 275 | ee-gcc2.96-no-strict-aliasing |
| [0052B6A0](func_0052B6A0.c) | 2 | 267 | default |
| [00530630](func_00530630.c) | 2 | 308 | ee-gcc2.96-as2004 |
| [00558FD8](func_00558FD8.cpp) | 4 | 213 | ee-gcc2.96-no-strict-aliasing |
| [00508488](func_00508488.cpp) | 40 | 100 | default |
| [00548E20](func_00548E20.c) | 12 | 97 | ee-gcc2.96-no-strict-aliasing |
| [004B4CC0](func_004B4CC0.cpp) | 25 | 100 | default |
| [005303F0](func_005303F0.c) | 11 | 99 | ee-gcc2.96-no-strict-aliasing |
| [003F9340](func_003F9340.cpp) | 3 | 75 | default |
| [00560778](func_00560778.cpp) | 5 | 195 | ee-gcc2.96-no-strict-aliasing |
| [005654E0](func_005654E0.cpp) | 5 | 110 | ee-gcc2.96-no-strict-aliasing |
| [00403260](func_00403260.cpp) | 16 | 606 | ee-gcc2.96-no-strict-aliasing |
| [003F8D70](func_003F8D70.cpp) | 74 | 169 | ee-gcc2.96-no-strict-aliasing |
