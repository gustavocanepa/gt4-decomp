# EE-GCC 2.96 case study: loop-carried copies (LIMELIGHT)

Compiler: Sony EE-GCC 2.96-ee-001003-1, C++, with
`-O2 -G0 -fno-exceptions -fno-strict-aliasing`.

While investigating `func_003CCC28`, an unmatched pit-crew lighting
routine, we isolated three ways the compiler removes register copies
and one way it introduces them after GCSE. The target remains unmatched.
The examples below are independent compiler probes, not recovered game
source or suggested artificial constructs for matching. No game data
is needed to reproduce them.

This extends the copy-propagation observations in
[gcc296-codegen-map.md](gcc296-codegen-map.md), sections 21 and 23.
The useful distinction is the birth pass and the location of a copy,
not simply whether a copy exists before register allocation.

## 1. Same-block copies: CSE2 and combine (native probes)

~~~cpp
struct Person { char bytes[116]; };
struct Team { Person people[4]; char light[336]; };
extern "C" void sample(Person *, int);
extern "C" void probe(char *);
extern "C" void target(Team *teams, int team)
{
    int i = 0, off = 0;
again:
    {
        Person *p = (Person *)((char *)teams + team * sizeof(Team) + off);
        for (int j = 0; j < 2; ++j)
            sample(p, j);
    }
    off += sizeof(Person);
    if (++i < 4)
        goto again;
    probe(teams[team].light);
}
~~~

In the normal compilation, GCSE introduces r116 = team * 2. At the
loop header, UID31 copies r116 into r90; UID33 uses r90 in the addition.
Both instructions remain in the loop dump. The second CSE pass substitutes
r116 into UID33, and life analysis removes UID31. The final code has
no separate copy.

**Diagnostic control:** repeat with `-fno-rerun-cse-after-loop` in addition
to the normal flags. UID31 and the use of r90 survive life analysis;
combine substitutes r116 and removes the copy independently. Thus the
second CSE pass is not the only mechanism eliminating this form. The
extra flag is diagnostic only, not a matching compiler profile.

## 2. Copies on incoming edges: GCSE (native probe)

~~~cpp
extern "C" void use(int);
extern "C" void finish(int);
extern "C" void target(int team)
{
    int n2 = team * 2;
    int carried = n2;
    int i = 0;
    goto head;
latch:
    carried = n2;
head:
    use((carried + team) << 3);
    if (++i < 4)
        goto latch;
    finish(n2 + team);
}
~~~

The first CSE dump retains the incoming copies and a separate header
use. In GCSE the native diagnostic is:

~~~text
COPY-PROP: Replacing reg 88 in insn 55 with reg 85
~~~

PRE also merges the common addition; final assembly retains team * 3
rather than the separate carried team * 2. This confirms that a label
which prevents local substitution is not sufficient to prevent
cross-block propagation. It does not establish that every copy across
a join is removed.

## 3. A non-replaceable GIV introduces a late copy (native probe)

A GIV is a general induction variable; a BIV is a basic induction
variable, typically a loop counter.

~~~cpp
struct Person { char bytes[116]; };
struct Team { Person people[4]; char light[336]; };
extern "C" bool sample(Person *, int);
extern "C" void finish(Person *);
extern "C" void target(Team *teams, int team)
{
    int i = 0;
    Person *p = &teams[team].people[0];
    do {
        if (!sample(p, i))
            break;
        ++i;
        p = &teams[team].people[i];
    } while (i < 4);
    finish(p);
}
~~~

Here the current pointer can be used after an early exit. The loop
optimizer reports the GIV with multiplier 116, and preserves the original
pointer separately from the strength-reduced quantity. In the tested
compilation:

| Dump | Observation |
| --- | --- |
| .08.gcse | UID214 does not exist |
| .09.loop | UID214 sets r87 from reduced induction register r111 |
| .10.cse2 | UID214 survives |
| .14.combine | Original address computation UID92 is removed; UID214 survives |
| .28.mach | UID214 is s1 = s2 |
| .29.dbr | UID214 is in the backedge branch's delay sequence |

The following **probe-generated** instructions are the result:

~~~asm
addu  $18,$18,116
bne   $3,$0,$L7
move  $17,$18
~~~

This is a positive control for a copy born after GCSE, surviving
combine and later moved into a delay slot. It is not evidence that
the same mechanism explains the invariant team-index copy in the
unmatched target: the pointer in this example changes each iteration.

Historical context: [upstream GCC loop.c at 2000-10-01](https://github.com/gcc-mirror/gcc/blob/f15b9af9843e58e7c03df81098a8a15646f5058e/gcc/loop.c#L4175-L4226),
in `strength_reduce`, explicitly inserts a move from the reduced
register to the original register for a non-replaceable GIV. The snapshot
is a historical comparison, not the exact Sony source tree.

## 4. Opposite coefficients fail a full-expression equality test (native diagnostic)

~~~cpp
extern "C" bool sample(unsigned, unsigned);
extern "C" void finish(unsigned);
extern "C" void target(unsigned team)
{
    unsigned delta = team * 2;
    for (unsigned i = 0; i < 4; ++i) {
        if (!sample(delta + team, i))
            break;
        unsigned absolute = (team + i + 1) * 2;
        unsigned relative = (i + 1) * 2;
        delta = absolute - relative;
    }
    finish(delta + team);
}
~~~

This deliberately simplified diagnostic uses unsigned arithmetic. The
difference of the two index expressions is invariant mathematically.
The compiler instead retains two changing quantities and a subtraction;
the loop dump has no zero-multiplier GIV for the difference.

In the same historical snapshot,
[`simplify_giv_expr`](https://github.com/gcc-mirror/gcc/blob/f15b9af9843e58e7c03df81098a8a15646f5058e/gcc/loop.c#L5750-L5763)
tests equality of the complete MULT expressions before distributing their
sum. The native compiler has the corresponding guard.

In the tested 32-bit x86 host cc1plus executable, `simplify_giv_expr` begins at
0x081697cc. Its call to `rtx_equal_p` at 0x081699ec passes the complete
operands in the host registers ebx and esi; a false result branches
to the rejection path. STABS identifies loop.c line 5847. Do not confuse these host compiler
addresses with addresses in the PS2 executable.

A GDB observation at this call during the probe compilation printed
these two arguments (pointers omitted):

~~~text
(mult:SI (reg/v:SI 88)
    (const_int 2 [0x2]))
(mult:SI (reg/v:SI 88)
    (const_int -2 [0xfffffffffffffffe]))
~~~

Although they have the same BIV, they differ structurally in the
multiplier. The equality check prevents this cancellation route.
This does not rule out all ways of recognizing a zero-multiplier
GIV. Nor does it establish how the invariant copy in the target was
created. Later reload and other transformations remain open questions.

## Verification and method

Save each of the four C++ code blocks as a separate C++ translation unit
(block_copy.cpp, edge_copy.cpp, latch_live.cpp, relative_stride.cpp).
From an empty scratch directory, using the installed project compiler:

~~~sh
EE="$HOME/.local/share/gt4/ee-gcc2.96/bin"
"$EE/ee-gcc" -B "$EE/ee-" -O2 -G0 -fno-exceptions \
    -fno-strict-aliasing -da -S block_copy.cpp -o out.s
~~~

Repeat for each probe in its own directory, and repeat block_copy
with the diagnostic flag in section 1. Inspect the numbered RTL dumps
and final assembly. UIDs and pseudo numbers are observations for these
specific source files and compiler, not general register identities.

For section 4, the optional GDB observation uses the preprocessed
translation unit and the native cc1plus executable. Verify the symbol
and disassembly first; the breakpoint address and host register
locations are specific to this binary.

~~~sh
"$EE/ee-gcc" -E relative_stride.cpp -o relative_stride.ii
CC1="$HOME/.local/share/gt4/ee-gcc2.96/lib/gcc-lib/ee/2.96-ee-001003-1/cc1plus"
gdb -q -batch -x compare.gdb --args "$CC1" relative_stride.ii \
    -quiet -O2 -G0 -fno-exceptions -fno-strict-aliasing -o trace.s
~~~

Contents of compare.gdb:

~~~gdb
set pagination off
set confirm off
break *0x081699ec
commands
silent
call (void)debug_rtx($ebx)
call (void)debug_rtx($esi)
continue
end
run
~~~

All five native compilations and the GDB observation were reproduced
from fresh scratch directories on 2026-12-09. The GDB commands only
print compiler RTL; they do not modify the optimizer's decision or
generate a replacement matching object. No compiler patch or alternative
production profile is required. These are compiler experiments, not a
claim of newly recovered game bytes.

Research and documentation were AI-assisted (ChatGPT, with proposed
experiments from Grok); the observations were checked on the original
compiler. Historical source is linked, not vendored.
