# Near misses

Drafts that are close but do **not** match yet. They are not built, not linked and not counted
as progress. Help closing the remaining C/C++ targets is welcome. Check the
[live coverage report](https://github.com/gustavocanepa/gt4-decomp/blob/progress/report.json)
and [coverage map](../knowledge/coverage-map.md) before choosing an address.

To try one:

    python tools/match.py check ADDR near_misses/func_ADDR.cpp

Notes on what has already been tried are in `knowledge/attempts.jsonl` (search for the address
in lowercase); please read them first. When a function matches, send a pull request that adds the
source under `src/` and removes the draft here. The rules in `tools/asm_policy.py` apply.

The table is a historical draft snapshot (not a fresh compiler check or the current backlog).

| Function | Differing | Instructions | Compiler profile |
|---|---:|---:|---|
| [001024A8](func_001024A8.cpp) | 14 | 80 | ee-gcc2.96-no-strict-aliasing |
| [004522D8](func_004522D8.cpp) | 13 | 54 | ee-gcc2.96-nsa-as2004 |
| [003EC2B8](func_003EC2B8.cpp) | 7 | 29 | default |
| [00580CD8](func_00580CD8.c) | 4 | 186 | ee-gcc2.9-991111 |
| [00216988](func_00216988.cpp) | 12 | 303 | ee-gcc2.96-no-strict-aliasing |
| [004AB6D8](func_004AB6D8.c) | 6 | 150 | ee-gcc2.96-no-strict-aliasing |
| [005786F0](func_005786F0.cpp) | 6 | 43 | default |
| [004A0F68](func_004A0F68.cpp) | 1 | 117 | ee-gcc2.96-no-strict-aliasing |
| [003B8EA0](func_003B8EA0.cpp) | 0 (154 without an unsupported `volatile`) | 218 | ee-gcc2.96-nsa-nosib-as2004 |
| [003B8530](func_003B8530.cpp) | 0 (119 without an unsupported `volatile`) | 198 | ee-gcc2.96-nsa-nosib-as2004 |
| [0011A2D8](func_0011A2D8.cpp) | 8 (92 without a do-while barrier) | 122 | ee-gcc2.96-no-strict-aliasing |
| [00578598](func_00578598.cpp) | 10 | 22 | ee-gcc2.9-991111 |
| [0049FF38](func_0049FF38.cpp) | 13 | 25 | default |
| [0010D080](func_0010D080.cpp) | 2 | 152 | ee-gcc2.96-no-strict-aliasing |
| [00336068](func_00336068.cpp) | 2 | 98 | ee-gcc2.96-no-strict-aliasing |
| [001CB3A0](func_001CB3A0.cpp) | 0 (two strings never read) | 177 | ee-gcc2.96-no-strict-aliasing |
| [004AAAF0](func_004AAAF0.cpp) | 8 | 161 | ee-gcc2.96-no-strict-aliasing |
| [004AB9C0](func_004AB9C0.c) | 15 | 35 | ee-gcc2.96-no-strict-aliasing |
| [005803E0](func_005803E0.c) | 2 | 21 | ee-gcc2.9-991111 |
| [005B94A0](func_005B94A0.c) | 8 | 42 | ee-gcc2.9-991111 |
| [0045D0E0](func_0045D0E0.cpp) | 10 | 283 | ee-gcc2.96-no-strict-aliasing |
| [0057D788](func_0057D788.c) | 36 | 59 | ee-gcc2.96-no-strict-aliasing |
| [0039ECD0](func_0039ECD0.cpp) | 66 | 78 | ee-gcc2.96-no-strict-aliasing |

## Archived research (not a C/C++ target)

- [004AC400](func_004AC400.cpp): historical three-instruction-off VU0 random-float draft.
  The original routine is classified as handwritten assembly in
  [config/asm_functions.txt](../config/asm_functions.txt) after extensive compiler trials.
  The draft is retained for reference; it is not an open C/C++ matching task or progress credit.
