# EE-GCC 2.96 case study: func_00349418 (APEX)

Compiler: Sony EE-GCC 2.96-001003-1, C++, `-O2 -G0 -fno-exceptions -fno-strict-aliasing`.
The matched function is vehicle-control processing in `src/race/unit_00347A00`.
This case study records the independent reconstruction submitted in PR #95 on December 4,
2026 (original head `7931420aa`). Upstream subsequently recovered the same function in
`3d823c0`; the reconciled PR preserves that upstream implementation rather than
replacing it. The measurements below refer to our original reconstruction.
The observations below distinguish **natural** compiler output from **diagnostic** changes
to compiler state. None of the diagnostic changes was required to build the original matched source.

## Shared assignment and delay-slot duplication (natural)

Two same-sign cases clear the same flag. Writing the clear in each arm caused the
post-reload cross-jump pass to merge the clears too early. A single assignment in the
earlier arm, with a backward edge from the later arm, matches:

```cpp
if (error > 0.0f && rate > 0.0f) {
same_sign:
    flag = 0;
} else if (error < 0.0f && rate < 0.0f) {
    goto same_sign;
}
```

The first jump pass inverts the later branch toward the shared assignment.
The single assignment survives sched2 and jump2. During delay-slot reorganization
the earlier unconditional jump takes the assignment into its slot; the backward
conditional copies that same assignment into an annulled slot and retargets the
common continuation. Both delay-slot sequences contained the same original RTL UID.
The final duplicated instructions need not originate from duplicated source.

An earlier diagnostic suppressing cross-jumping reproduced the desired machine
code, but it was not a natural compilation history. The shared-assignment source
eliminates that intervention.

## A code-free call-boundary USE (natural and diagnostic)

During an alternate reconstruction with duplicated call arms, identical executable
tails failed to merge. Native tracing located the asymmetric
`(use (const_int 0))` in `find_basic_blocks_1` (flow.c), called during the
sibling-call pass. It survives through jump2 without emitting a machine instruction.

Historical source and rationale: Jan Hubicka, [remove hack in find_basic_blocks_1](https://gcc.gnu.org/pipermail/gcc-patches/2001-July/053706.html), July 2001.
The old compiler inserted a no-op USE after a non-sibling CALL_INSN ending a
basic block, for compatibility with passes that inferred abnormal edges from
terminal calls. The patch removes both copies of that check.

**Diagnostic:** converting only the asymmetric USE into a deleted note before
post-reload cross-jumping made the two call tails merge (725 to 713 instructions).
**Natural:** extending both arms through an existing post-call operation prevented
the marker and allowed merging. This family did not match the complete function:
it changed global priorities and reused the ratio constant through CSE, CSE2
and reload CSE. The final source does not use duplicated calls.

## Reuse of disjoint value lifetimes and global interference (natural)

A separately declared angle-scale pseudo died at the multiply defining the
long-lived angle. It did not interfere with the destination, so preference
expansion propagated the angle's f12/f21 preferences to the scale. The resulting
scale register was f12 instead of retail's f1.

Reuse the existing correction temporary for the scale in both arms:

```cpp
if (ratio > 1.0f) {
    raw = input->value;
    scaleOrCorrection = 0x1p-12f;
} else {
    raw = input->value;
    scaleOrCorrection = 0x1p-12f;
}
scaledSteer = -(f32)raw * scaleOrCorrection;
```

The same pseudo is assigned and used later while the angle remains live.
The global interference matrix now records a conflict, although the initial
scale value still dies at the multiply. In the traced source before cosmetic
renaming, the reused pseudo had 7 references, 4 sets and an 88-insn live length;
the angle had 3 references, 1 set and a 116-insn live length.

At entry to preference expansion the angle's ordinary preferences were hard
registers 32, 44, 53 (f0, f12, f21); the reused pseudo's were 32, 33 (f0, f1).
The masks remained separate at entry to pruning. Allocation produced f1 and f26.
Two effects changed together: the interference relationship and the reused
pseudo's own f1 preference. Their individual sufficiency was not separately
tested. The ordinary source is confirmed; no preference hook is needed.

A pseudo may represent several disjoint value lifetimes. Interference from one
of them can affect register preferences in another, even when final assembly
makes those lifetimes look unrelated.

## Reuse moving a quantity out of local allocation (natural)

The final five instruction differences were one f3/f4 exchange in the ratio
calculation. With a separate D740 value, both it and 1.0 were block-local;
local allocation chose D740=f3 and 1.0=f4.

Several diagnostic perturbations of sched1 order, dependence edges and local
quantity reference counts reproduced the retail exchange. None was a natural
source solution. A bounded copy-tie model and a loop-weighting miniature did
not establish a source route to the needed counts.

The successful source reuses a variable that later holds state+0x480:

```cpp
ratioBaseOrRate = D_00620740;
f32 ratio = state->field53C * (1.0f - ratioBaseOrRate)
            / D_00620744 + ratioBaseOrRate;
```

In the final native trace, the reused pseudo had 9 references, 2 definitions,
50-insn live length, no calls crossed and two death points. It was not a local
quantity in block 4. The local constant had 3 references and a 20-insn lifetime
and received hard register 35 (f3). Global allocation found hard registers
32–35 in conflict with the reused D740 pseudo and assigned hard register 36
(f4). No competing hard-register preference was listed. Its later state+0x480
lifetime also retained f4. This eliminated the last intervention.

When two local registers are exchanged and statement-order changes cannot fix
them, inspect whether one of the values originally shared a source variable
with a disjoint lifetime elsewhere. Check that all of those lifetimes can
legitimately use the same hard register and that no call-clobber constraint
is violated.

## Verification and method

The final unmodified compiler emits 715 matching instructions (2,860 bytes)
and the seven-entry switch table (28 bytes at 0x0069F590). The raw object is
byte-identical to the prior exact diagnostic witness. An independent differential
replay of the stock match completed 4,096/4,096 cases with identical call
arguments, recorded boundary/final memory states and 156 observed branch edges
on each side. This uses stubbed callees and an EE instruction-subset interpreter,
not a hardware test.

AI-assisted research was used to formulate hypotheses, run native compiler
experiments and analyze RTL; the final source uses ordinary C++ and one allowed
single-instruction sqrt.s helper. The exact full-project link is the acceptance
gate, not the diagnostic results. No compiler, judge or game data is included
in the contribution.
