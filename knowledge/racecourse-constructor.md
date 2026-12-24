# RaceCourse constructor (00394C20)

The three experiment records below are from PR [#167](https://github.com/gustavocanepa/gt4-decomp/pull/167), commit `7e1ab08e933e977a38329632a5d90bde44697f7f`. They are preserved separately to avoid replacing the existing shared attempts diary while resolving its append conflict. The original commit is also retained as a merge parent.

```jsonl
{"addr": "00394c20", "time": "2026-12-18 03:47", "who": "codex-direct", "hypothesis": "Separate 8-byte listener with virtual destructor and required RaceCourse reference bound to *this. Section and remaining scalar stores belong to course body. sched2 127 precedes 118 and 174.", "result": "match", "diff": 0, "of": 35, "file": "build/swarm/candidate_00394c20/01.cpp", "compiler": "ee-gcc2.96-no-strict-aliasing"}
{"addr": "00394c20", "time": "2026-12-18 03:48", "who": "codex-direct", "hypothesis": "Control against 01: change only owner storage to mutable pointer and take address of same reference parameter. Restores historical lui/li before sw. Reference binding is decisive (mem/s/u in 01 RTL).", "result": "differs", "diff": 3, "of": 35, "file": "build/swarm/candidate_00394c20/02.cpp", "compiler": "ee-gcc2.96-no-strict-aliasing"}
{"addr": "00394c20", "time": "2026-12-18 03:48", "who": "codex-direct", "hypothesis": "Explicit constructor linkage labels resolve PitmenData call, file ctor and RaceCourse entry. Group five .ad values per 00395078 and retain reference binding.", "result": "match", "diff": 0, "of": 35, "file": "build/swarm/candidate_00394c20/03.cpp", "compiler": "ee-gcc2.96-no-strict-aliasing"}
```

Independent maintainer verification: 00394C20 matched 35 instructions, linked from its 140-byte source object, and the isolated complete build reproduced the original .text and .data. 
