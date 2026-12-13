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
| [00530630](func_00530630.cpp) | 3 | 308 | ee-gcc2.96-exceptions-as2004 |
| [003EC2B8](func_003EC2B8.cpp) | 4 | 29 | ee-gcc2.96-nosched1 |
| [004A4DE0](func_004A4DE0.cpp) | 4 | 89 | ee-gcc2.96-no-strict-aliasing |
| [00580CD8](func_00580CD8.c) | 4 | 186 | ee-gcc2.9-991111 |
| [00216988](func_00216988.cpp) | 3 | 303 | ee-gcc2.96-no-strict-aliasing |
| [004B2CF8](func_004B2CF8.cpp) | 5 | 14 | default |
| [004AB6D8](func_004AB6D8.cpp) | 6 | 150 | ee-gcc2.96-no-strict-aliasing |
| [00611CF0](func_00611CF0.cpp) | 6 | 164 | ee-gcc2.96-no-strict-aliasing |
| [003F8D70](func_003F8D70.cpp) | 7 | 169 | ee-gcc2.96-no-strict-aliasing |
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
| [003CA168](func_003CA168.cpp) | 12 | 320 | ee-gcc2.96-no-strict-aliasing |
| [00533790](func_00533790.c) | 8 | 341 | default |
| [0055EFC8](func_0055EFC8.cpp) | 13 | 14 | default |
| [0049FF38](func_0049FF38.cpp) | 13 | 25 | default |
| [0054C430](func_0054C430.cpp) | 13 | 124 | ee-gcc2.96-no-strict-aliasing |
| [004BDF68](func_004BDF68.c) | 10 | 275 | ee-gcc2.96-no-strict-aliasing |
| [001CD5F8](func_001CD5F8.cpp) | 14 | 146 | ee-gcc2.96-no-strict-aliasing |
| [004053A8](func_004053A8.cpp) | 14 | 50 | default |
| [00549130](func_00549130.cpp) | 15 | 74 | ee-gcc2.96-no-strict-aliasing |
| [0010D080](func_0010D080.cpp) | 9 | 152 | ee-gcc2.96-no-strict-aliasing |
| [00119F28](func_00119F28.cpp) | 7 | 144 | ee-gcc2.96-no-strict-aliasing |
| [00471550](func_00471550.c) | 3 | 122 | ee-gcc2.96-nsa-nogcse |
| [00336068](func_00336068.cpp) | 2 | 98 | ee-gcc2.96-no-strict-aliasing |
| [00332550](func_00332550.cpp) | 4 | 101 | ee-gcc2.96-no-strict-aliasing |
| [00217058](func_00217058.cpp) | 2 | 471 | ee-gcc2.96-no-strict-aliasing |
| [00463EA8](func_00463EA8.cpp) | 15 | 531 | ee-gcc2.96-no-strict-aliasing |
| [0041E678](func_0041E678.cpp) | 59 (41 aligned) | 601 | ee-gcc2.96-no-strict-aliasing |
| [003814A0](func_003814A0.cpp) | 13 | 458 | ee-gcc2.96-nsa-nogcse |
| [003834A0](func_003834A0.cpp) | 10 | 200 | ee-gcc2.96-no-strict-aliasing |
| [003CE4A0](func_003CE4A0.cpp) | 11 | 292 | ee-gcc2.96-nsa-nogcse |
| [004A6290](func_004A6290.cpp) | 12 | 130 | ee-gcc2.96-no-strict-aliasing |
| [004A8CB8](func_004A8CB8.cpp) | 10 | 176 | ee-gcc2.96-nsa-nogcse |
| [004AC400](func_004AC400.cpp) | 3 | 7 | ee-gcc2.96-no-strict-aliasing |
| [0050E940](func_0050E940.c) | 10 | 36 | ee-gcc2.96-no-strict-aliasing |
| [00531F40](func_00531F40.c) | 13 | 80 | ee-gcc2.96-as2004g |
| [00548A80](func_00548A80.c) | 11 | 167 | default |
| [00590978](func_00590978.c) | 9 | 58 | ee-gcc2.9-991111 |
| [005B2808](func_005B2808.c) | 2 | 40 | ee-gcc2.9-991111 |
