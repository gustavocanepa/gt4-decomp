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
| [003FEE08](func_003FEE08.cpp) | 2 | 86 | default |
| [001C9468](func_001C9468.cpp) | 2 | 82 | ee-gcc2.96-no-strict-aliasing |
| [00394C20](func_00394C20.cpp) | 3 | 35 | ee-gcc2.96-no-strict-aliasing |
| [003905B0](func_003905B0.cpp) | 3 | 44 | ee-gcc2.96-nsa-nosib-as2004 |
| [003EC2B8](func_003EC2B8.cpp) | 4 | 29 | ee-gcc2.96-nosched1 |
| [004A4DE0](func_004A4DE0.cpp) | 4 | 89 | ee-gcc2.96-no-strict-aliasing |
| [00332550](func_00332550.cpp) | 4 | 101 | ee-gcc2.96-no-strict-aliasing |
| [00580CD8](func_00580CD8.c) | 4 | 186 | ee-gcc2.9-991111 |
| [00216988](func_00216988.cpp) | 3 | 303 | ee-gcc2.96-no-strict-aliasing |
| [004B2CF8](func_004B2CF8.cpp) | 5 | 14 | default |
| [004AB6D8](func_004AB6D8.cpp) | 6 | 150 | ee-gcc2.96-no-strict-aliasing |
| [00611CF0](func_00611CF0.cpp) | 6 | 164 | ee-gcc2.96-no-strict-aliasing |
| [005786F0](func_005786F0.cpp) | 6 | 43 | default |
| [0058EDA8](func_0058EDA8.c) | 6 | 66 | ee-gcc2.9-991111 |
| [004A0F68](func_004A0F68.cpp) | 7 | 117 | ee-gcc2.96-no-strict-aliasing |
| [003B8EA0](func_003B8EA0.cpp) | 7 | 218 | ee-gcc2.96-nsa-nosib-as2004 |
| [0011A2D8](func_0011A2D8.cpp) | 8 | 122 | ee-gcc2.96-no-strict-aliasing |
| [00421828](func_00421828.cpp) | 9 | 45 | ee-gcc2.96-no-strict-aliasing |
| [00578598](func_00578598.cpp) | 10 | 22 | ee-gcc2.9-991111 |
| [00549258](func_00549258.cpp) | 10 | 28 | default |
| [00425770](func_00425770.cpp) | 9 | 31 | ee-gcc2.96-nosched1 |
| [00564B18](func_00564B18.c) | 6 | 35 | ee-gcc2.96-nosched1 |
| [0055E948](func_0055E948.cpp) | 11 | 60 | ee-gcc2.96-no-strict-aliasing |
| [00533790](func_00533790.c) | 7 | 341 | default |
| [0055EFC8](func_0055EFC8.cpp) | 13 | 14 | default |
| [0049FF38](func_0049FF38.cpp) | 13 | 25 | default |
| [001CD5F8](func_001CD5F8.cpp) | 14 | 146 | ee-gcc2.96-no-strict-aliasing |
| [004053A8](func_004053A8.cpp) | 14 | 50 | default |
| [00549130](func_00549130.cpp) | 15 | 74 | ee-gcc2.96-no-strict-aliasing |
| [0010D080](func_0010D080.cpp) | 9 | 152 | ee-gcc2.96-no-strict-aliasing |
| [00119F28](func_00119F28.cpp) | 7 | 144 | ee-gcc2.96-no-strict-aliasing |
| [00471550](func_00471550.c) | 3 | 122 | ee-gcc2.96-nsa-nogcse |
| [00534E18](func_00534E18.c) | 6 | 126 | ee-gcc2.96-as2004 |
| [00336068](func_00336068.cpp) | 2 | 98 | ee-gcc2.96-no-strict-aliasing |
| [0042C348](func_0042C348.cpp) | 15 | 81 | ee-gcc2.96-no-strict-aliasing |
| [00217058](func_00217058.cpp) | 2 | 471 | ee-gcc2.96-no-strict-aliasing |
| [00463EA8](func_00463EA8.cpp) | 15 | 531 | ee-gcc2.96-no-strict-aliasing |
| [0041E678](func_0041E678.cpp) | 59 (41 aligned) | 601 | ee-gcc2.96-no-strict-aliasing |
| [003814A0](func_003814A0.cpp) | 13 | 458 | ee-gcc2.96-nsa-nogcse |
| [004A6290](func_004A6290.cpp) | 12 | 130 | ee-gcc2.96-no-strict-aliasing |
| [004AC400](func_004AC400.cpp) | 3 | 7 | ee-gcc2.96-no-strict-aliasing |
| [0050E940](func_0050E940.c) | 10 | 36 | ee-gcc2.96-no-strict-aliasing |
| [00531F40](func_00531F40.c) | 13 | 80 | ee-gcc2.96-as2004g |
| [00548A80](func_00548A80.c) | 11 | 167 | default |
| [00590978](func_00590978.c) | 9 | 58 | ee-gcc2.9-991111 |
| [005B2808](func_005B2808.c) | 2 | 40 | ee-gcc2.9-991111 |
| [003CAAC8](func_003CAAC8.cpp) | 13 | 256 | ee-gcc2.96-no-strict-aliasing |
| [00338088](func_00338088.cpp) | 2 | 176 | ee-gcc2.96-no-strict-aliasing |
| [004B1C70](func_004B1C70.cpp) | 12 | 177 | ee-gcc2.96-no-strict-aliasing |
| [0039A480](func_0039A480.cpp) | 14 | 29 | default |
| [003B0D18](func_003B0D18.cpp) | 8 | 111 | ee-gcc2.96-no-strict-aliasing |
| [003CA168](func_003CA168.cpp) | 12 | 320 | ee-gcc2.96-no-strict-aliasing |
| [003CA698](func_003CA698.cpp) | 3 | 268 | ee-gcc2.96-no-strict-aliasing |
| [003FFD10](func_003FFD10.cpp) | 2 | 445 | ee-gcc2.96-no-strict-aliasing |
| [0041CB20](func_0041CB20.cpp) | 5 | 392 | ee-gcc2.96-stl |
| [00423DD8](func_00423DD8.cpp) | 2 | 34 | default |
| [0049B850](func_0049B850.cpp) | 8 | 215 | ee-gcc2.96-no-strict-aliasing |
| [004BDF68](func_004BDF68.c) | 13 | 275 | ee-gcc2.96-no-strict-aliasing |
| [005186A8](func_005186A8.cpp) | 13 | 186 | ee-gcc2.96-nsa-g |
| [0052B6A0](func_0052B6A0.c) | 2 | 267 | default |
| [00530630](func_00530630.cpp) | 3 | 308 | ee-gcc2.96-exceptions-as2004 |

## Matches that rely on compiler-steering constructs

These drafts do match the original, but only through constructs whose job is to steer scheduling or register
allocation, so they are not accepted into `src/`. Examples are `do { } while (0)` wrappers, aliases,
single-use pointers, reused temporaries, redundant guards and searched statement orders. Each file's header lists its
constructs. *Differ* and *Of* are for the same function rewritten without them. The open problem is to reach the
match in a form the original programmers would plausibly have written.

| Function | Differ | Of | Compiler |
|---|---|---|---|
| [0045D0E0](func_0045D0E0.cpp) | 281 | 291 | ee-gcc2.96-no-strict-aliasing |
| [0045F5F8](func_0045F5F8.cpp) | 165 | 204 | ee-gcc2.96-no-strict-aliasing |
| [0058CA18](func_0058CA18.c) | 149 | 182 | ee-gcc2.9-991111 |
| [001CEEC0](func_001CEEC0.cpp) | 93 | 168 | ee-gcc2.96-stl |
| [00497838](func_00497838.c) | 129 | 171 | ee-gcc2.96-no-strict-aliasing |
| [0049B540](func_0049B540.cpp) | 159 | 193 | ee-gcc2.96-no-strict-aliasing |
| [0049BE10](func_0049BE10.cpp) | 130 | 176 | ee-gcc2.96-no-strict-aliasing |
| [004A5688](func_004A5688.cpp) | 157 | 198 | ee-gcc2.96-nsa-as2004 |
| [004A7FA8](func_004A7FA8.cpp) | 102 | 127 | ee-gcc2.96-no-strict-aliasing |
| [004A81A8](func_004A81A8.cpp) | 607 | 608 | ee-gcc2.96-no-strict-aliasing |
| [004C4218](func_004C4218.c) | 216 | 274 | ee-gcc2.96-no-strict-aliasing |
| [004C5EC0](func_004C5EC0.c) | 396 | 582 | ee-gcc2.96-no-strict-aliasing |
| [004C7B38](func_004C7B38.c) | 258 | 360 | ee-gcc2.96-no-strict-aliasing |
| [00516B40](func_00516B40.c) | 205 | 242 | default |
| [00519080](func_00519080.cpp) | 88 | 211 | default |
| [00528BA8](func_00528BA8.c) | 157 | 175 | default |
| [003C1430](func_003C1430.cpp) | 180 | 186 | ee-gcc2.96-no-strict-aliasing |
| [00340950](func_00340950.cpp) | 311 | 416 | ee-gcc2.96-no-strict-aliasing |
| [00359238](func_00359238.cpp) | 152 | 159 | ee-gcc2.96-no-strict-aliasing |
| [0036E4B8](func_0036E4B8.cpp) | 264 | 266 | ee-gcc2.96-no-strict-aliasing |
| [0037C138](func_0037C138.cpp) | 506 | 515 | ee-gcc2.96-no-strict-aliasing |
| [003834A0](func_003834A0.cpp) | 174 | 178 | ee-gcc2.96-no-strict-aliasing |
| [0038E7F8](func_0038E7F8.cpp) | 400 | 441 | ee-gcc2.96-no-strict-aliasing |
| [003B5438](func_003B5438.c) | 145 | 324 | ee-gcc2.96-no-strict-aliasing |
| [003CE4A0](func_003CE4A0.cpp) | 230 | 288 | ee-gcc2.96-nsa-nogcse |
| [003D03E0](func_003D03E0.cpp) | 397 | 447 | ee-gcc2.96-no-strict-aliasing |
| [003FE0A8](func_003FE0A8.cpp) | 138 | 171 | ee-gcc2.96-no-strict-aliasing |
| [00403260](func_00403260.cpp) | 536 | 604 | ee-gcc2.96-no-strict-aliasing |
| [00409B68](func_00409B68.cpp) | 373 | 406 | ee-gcc2.96-no-strict-aliasing |
| [004242F0](func_004242F0.cpp) | 126 | 127 | ee-gcc2.96-no-strict-aliasing |
| [00121DD0](func_00121DD0.cpp) | 128 | 139 | ee-gcc2.96-no-strict-aliasing |
