# Near misses

Drafts that are close but do **not** match yet. They are not built, not linked and not counted
as progress. Help closing any of them is welcome.

To try one:

    python tools/match.py check ADDR near_misses/func_ADDR.cpp

Notes on what has already been tried are in `knowledge/attempts.jsonl` (search for the address
in lowercase); please read them first. When a function matches, send a pull request that adds the
source under `src/` and removes the draft here. The rules in `tools/asm_policy.py` apply.

This is a snapshot from 2026-12-05.

| Function | Differing | Instructions | Compiler profile |
|---|---:|---:|---|
| [004522D8](func_004522D8.cpp) | 13 | 54 | ee-gcc2.96-nsa-nosib-as2004 |
| [0054D0F0](func_0054D0F0.cpp) | 2 | 85 | ee-gcc2.96-no-strict-aliasing |
| [001C9468](func_001C9468.cpp) | 2 | 82 | ee-gcc2.96-no-strict-aliasing |
| [00394C20](func_00394C20.cpp) | 3 | 35 | ee-gcc2.96-no-strict-aliasing |
| [003905B0](func_003905B0.cpp) | 3 | 44 | ee-gcc2.96-nsa-nosib-as2004 |
| [004A4DE0](func_004A4DE0.cpp) | 13 | 89 | ee-gcc2.96-no-strict-aliasing |
| [004A4F48](func_004A4F48.cpp) | 25 | 93 | ee-gcc2.96-no-strict-aliasing |
| [00332550](func_00332550.cpp) | 4 | 101 | ee-gcc2.96-no-strict-aliasing |
| [00580CD8](func_00580CD8.c) | 4 | 186 | ee-gcc2.9-991111 |
| [00216988](func_00216988.cpp) | 3 | 303 | ee-gcc2.96-no-strict-aliasing |
| [004B2CF8](func_004B2CF8.cpp) | 5 | 14 | default |
| [00611CF0](func_00611CF0.cpp) | 6 | 164 | ee-gcc2.96-no-strict-aliasing |
| [005786F0](func_005786F0.cpp) | 6 | 43 | default |
| [004A0F68](func_004A0F68.cpp) | 7 | 117 | ee-gcc2.96-no-strict-aliasing |
| [003B8EA0](func_003B8EA0.cpp) | 7 | 218 | ee-gcc2.96-nsa-nosib-as2004 |
| [0011A2D8](func_0011A2D8.cpp) | 8 | 122 | ee-gcc2.96-no-strict-aliasing |
| [00421828](func_00421828.cpp) | 9 | 45 | ee-gcc2.96-no-strict-aliasing |
| [00578598](func_00578598.cpp) | 10 | 22 | ee-gcc2.9-991111 |
| [00549258](func_00549258.cpp) | 3 | 28 | ee-gcc2.96-no-strict-aliasing |
| [00425770](func_00425770.cpp) | 9 | 31 | ee-gcc2.96-nosched1 |
| [00564B18](func_00564B18.c) | 6 | 35 | ee-gcc2.96-nosched1 |
| [0055E948](func_0055E948.cpp) | 11 | 60 | ee-gcc2.96-no-strict-aliasing |
| [00533790](func_00533790.c) | 7 | 341 | default |
| [0049FF38](func_0049FF38.cpp) | 13 | 25 | default |
| [001CD5F8](func_001CD5F8.cpp) | 14 | 146 | ee-gcc2.96-no-strict-aliasing |
| [004053A8](func_004053A8.cpp) | 14 | 50 | default |
| [0010D080](func_0010D080.cpp) | 2 | 152 | ee-gcc2.96-no-strict-aliasing |
| [00119F28](func_00119F28.cpp) | 7 | 144 | ee-gcc2.96-no-strict-aliasing |
| [00471550](func_00471550.c) | 3 | 122 | ee-gcc2.96-nsa-nogcse |
| [00336068](func_00336068.cpp) | 2 | 98 | ee-gcc2.96-no-strict-aliasing |
| [0042C348](func_0042C348.cpp) | 15 | 81 | ee-gcc2.96-no-strict-aliasing |
| [00217058](func_00217058.cpp) | 2 | 471 | ee-gcc2.96-no-strict-aliasing |
| [0041E678](func_0041E678.cpp) | 59 (41 aligned) | 601 | ee-gcc2.96-no-strict-aliasing |
| [004A6290](func_004A6290.cpp) | 12 | 130 | ee-gcc2.96-no-strict-aliasing |
| [004AC400](func_004AC400.cpp) | 3 | 7 | ee-gcc2.96-no-strict-aliasing |
| [00531F40](func_00531F40.c) | 13 | 80 | ee-gcc2.96-as2004g |
| [00548A80](func_00548A80.cpp) | 5 | 167 | ee-gcc2.96-no-strict-aliasing |
| [00590978](func_00590978.c) | 9 | 58 | ee-gcc2.9-991111 |
| [005B2808](func_005B2808.c) | 2 | 40 | ee-gcc2.9-991111 |
| [003CAAC8](func_003CAAC8.cpp) | 13 | 256 | ee-gcc2.96-no-strict-aliasing |
| [00338088](func_00338088.cpp) | 2 | 176 | ee-gcc2.96-no-strict-aliasing |
| [004B1C70](func_004B1C70.cpp) | 12 | 177 | ee-gcc2.96-no-strict-aliasing |
| [0039A480](func_0039A480.cpp) | 14 | 29 | default |
| [003B0D18](func_003B0D18.cpp) | 8 | 111 | ee-gcc2.96-no-strict-aliasing |
| [003CA168](func_003CA168.cpp) | 12 | 320 | ee-gcc2.96-no-strict-aliasing |
| [003CA698](func_003CA698.cpp) | 3 | 268 | ee-gcc2.96-no-strict-aliasing |
| [003FFD10](func_003FFD10.cpp) | 167 (56 aligned) | 445 | ee-gcc2.96-no-strict-aliasing |
| [004A81A8](func_004A81A8.cpp) | 603 (365 aligned) | 585 | ee-gcc2.96-no-strict-aliasing |
| [0046D100](func_0046D100.cpp) | 169 (4 aligned) | 402 | ee-gcc2.96-no-strict-aliasing |
| [0041CB20](func_0041CB20.cpp) | 5 | 392 | ee-gcc2.96-stl |
| [00423DD8](func_00423DD8.cpp) | 2 | 34 | default |
| [0049B850](func_0049B850.cpp) | 8 | 215 | ee-gcc2.96-no-strict-aliasing |
| [004BDF68](func_004BDF68.c) | 13 | 275 | ee-gcc2.96-no-strict-aliasing |
| [0052B6A0](func_0052B6A0.c) | 2 | 267 | default |
| [00530630](func_00530630.cpp) | 3 | 308 | ee-gcc2.96-exceptions-as2004 |
| [00558FD8](func_00558FD8.cpp) | 4 | 213 | ee-gcc2.96-no-strict-aliasing |
| [003814A0](func_003814A0.cpp) | 14 | 458 | ee-gcc2.96-no-strict-aliasing |
| [003D03E0](func_003D03E0.cpp) | 6 | 483 | ee-gcc2.96-no-strict-aliasing |
| [003EC2B8](func_003EC2B8.cpp) | 7 | 29 | default |
| [003F7CA8](func_003F7CA8.cpp) | 8 | 94 | ee-gcc2.96-no-strict-aliasing |
| [0049CC48](func_0049CC48.cpp) | 7 | 100 | ee-gcc2.96-no-strict-aliasing |
| [004AAAF0](func_004AAAF0.cpp) | 13 | 161 | ee-gcc2.96-no-strict-aliasing |
| [004AB6D8](func_004AB6D8.c) | 13 | 150 | ee-gcc2.96-no-strict-aliasing |
| [004AB9C0](func_004AB9C0.c) | 15 | 35 | ee-gcc2.96-no-strict-aliasing |
| [00508488](func_00508488.cpp) | 6 | 100 | default |
| [005186A8](func_005186A8.cpp) | 9 | 186 | ee-gcc2.96-nsa-g |
| [00532EA0](func_00532EA0.cpp) | 3 | 85 | default |
| [00548E20](func_00548E20.cpp) | 2 | 97 | ee-gcc2.96-no-strict-aliasing |
