# 00548A80: sorted sector cache

**Solved on 2026-12-27**: [func_00548A80.cpp](../src/network/unit_00494578/func_00548A80.cpp) matches all
167 instructions. One local holds the middle of the binary search and then the capacity, so the capacity
is not local to one block, as the allocator trace below called for. In a variable of its own it leaves 5
differences, in `low` or `position` 2, in `last` 24 and in the move index 44. The original bound needs no
saved copy: the count is read again after the search. `sector_cache.h` holds the layout.

The rest of this note describes the earlier near miss (5 of 167), whose draft is in the git history at
`near_misses/func_00548A80.cpp`. OpenAI Codex assisted with that research. Names and layouts are
descriptive, not recovered original declarations.

## Upstream comparison and reproduction

On 2026-12-15, checked upstream master at
[`333ef512855040a88340326a6d003363a7934980`](https://github.com/gustavocanepa/gt4-decomp/commit/333ef512855040a88340326a6d003363a7934980)
and the complete changed-file lists of open PRs #124, #133, #141 and #142. None
covers this function. The source index has no installed implementation. The old
`near_misses/func_00548A80.c` freshly judges **11/167**; this draft judges **5/167**.
Both checks deliberately exit 1 because neither source matches.

From the repository root, with the original game files and compilers configured:

```sh
python tools/match.py check 00548A80 near_misses/func_00548A80.cpp
```

The profile is `ee-gcc2.96-no-strict-aliasing`. Generated text is 668 bytes; the
original 672-byte inventory extent contains four additional zero alignment bytes.
All text relocations resolve. The remaining differences are zero-based instruction
indices 28, 30, 33, 34 and 36: the miss-path clock address and serial value exchange
`v0` and `v1`. Every other compared instruction, including branch targets, matches.
This is an individual-function comparison, not complete-link proof.

The submitted draft's SHA256 is
`267782978bc0dfda1f90a64bd2669580c7c21a7611ca1fe22162a7405f33cc47`.
Its executable inputs are unchanged from local draft 017; only a near-miss header
was added. The experiment numbers below refer to entries in
[knowledge/attempts.jsonl](attempts.jsonl). Historical scratch paths in those
entries identify the original local experiments; only the preferred draft and the
focused diagnostic are included here. All full drafts and earlier research remain
preserved in the author's local checkout.

## Recovered behavior and constraints

`D_0064C3D0` is a 20-byte cache header: signed capacity, signed active count,
unsigned access serial, metadata pointer and sector-buffer pointer. Metadata
records are 12 bytes: unsigned last-use serial, unsigned sector key and borrowed
buffer pointer. The EE pointers are 32 bits.

- Setup `00548A20` borrows caller storage. Capacity is
  `unsigned(suppliedBytes - 64) / 2060`; buffers start at the metadata end rounded
  up to 64 bytes. Each sector buffer is 2048 bytes. Setup does not initialize the
  serial. Reset `00548A70` clears only the count.
- An unsigned-key binary search finds hits. A hit records the old serial,
  increments the serial, and returns the existing sector buffer.
- A miss prepares a record with the old serial and requested sector. With room,
  it uses the next buffer. At capacity, it chooses the largest unsigned
  `clock - lastUse`, reuses that entry's buffer, and compacts metadata.
- It inserts the record in key order and calls
  `func_00548640(buffer, sector, 2048, mode)`. The callee consumes four arguments
  and returns a status, despite an incomplete older prototype. Failure writes
  sector `0xffffffff`, stores `clock + 1` as last use, and returns null. The
  unsigned age of that failure stamp favors early reuse.
- Returned pointers remain borrowed and can be invalidated by eviction. Positive
  capacity is a precondition. No allocation, ownership transfer or locking was
  established in this function.

The original metadata-copy bounds are unusual. Full-cache compaction stops at
`count - 2`, and insertion shifts backward starting at the saved `last` value.
They are deliberately preserved; correcting them would change the target behavior.
Callers `00548E20` and `00548FA8` read ISO volume descriptors and directories.
Header-word xrefs found only setup, reset and this operation. They supply no
justification for volatile accesses or an invented nested/concurrent cache model.

## Why the clock reload now matches

A natural `SectorCache &cache = D_0064C3D0` changes the old frontend's alias-base
representation. Under this profile, the replacement-buffer store may alias the
clock. Actual dependency tracing confirms this keeps the original per-iteration
clock reload in the eviction scan without `volatile` or a compiler barrier.

This does not uniquely identify the original profile or field types. Draft 032
uses a 32-bit integer buffer-address field with the default strict profile and
emits the same text, relocations and function symbols as 017. It still has the
same five register differences. Default strict compilation of the pointer model
instead hoists the scan reload and differs in 148/165 compared rows.

## Remaining allocator decision

Traced the actual, unmodified Sony compiler executable, SHA256
`560e6f276134d109e2b4c05ee9c72d4f9215ffc86d784eb4491a3dadf316bf9a`.
The miss block forms three local quantities in pointer/capacity/value order:

| Quantity | Pseudo | References | Birth..death | Ordinary home |
|---|---:|---:|---|---|
| Clock address | 108 | 3 | 4..18 | v0 |
| Capacity snapshot | 107 | 2 | 6..20 | a0 |
| Old/new serial | 109 | 5 | 8..18 | v1 |

Both `v0` and `v1` are free before the first allocation, with no suggestions.
Scheduling priorities differ (address 5, capacity 3), so this is not a scheduler
priority tie. Actual comparator calls and `block_alloc` confirm that the small
three-quantity sorting network compares fixed quantity IDs 0/1, 1/2, 0/1 while
swapping an order array. Changing priorities alone cannot give the desired order
for these quantities. Correcting that network globally in a disposable compiler
child fixes the five miss rows but regresses 17 rows in lookup and eviction.
A simple compiler sorting fix is therefore insufficient.

The actual local-eligibility gate requires a nonnegative basic-block classification
and exactly one death. Capacity's register-info record is
`[150,187,187,1,2,1,8,0,6]`: first/last/note UID, sets, refs, deaths, live length,
calls crossed and basic block. It is eligible (`reg_qty[107] == -2`).

### Controlled exact diagnostic, not an accepted source match

Immediately after eligibility initialization at `local_alloc + 0x105`, a
hash-verified own-child diagnostic changes **only** `reg_qty[107]` from -2 to -1.
It preserves the capacity interval, all register-info fields, other pseudos,
scheduler, physical-register suggestions, source and compiler file. This makes
capacity bypass local allocation.

| Run | Differing words | Capacity | Clock address | Serial value |
|---|---:|---|---|---|
| Ordinary compiler / observing control | 5/167 | a0 | v0 | v1 |
| Capacity-only child perturbation | 0/167 | a0 | v1 | v0 |

Across all 164 pseudo assignments 84..247, only the address and value homes change.
The observing control equals ordinary compilation in text, symbol-aware relocations
and function symbols. The diagnostic resolves every text relocation. This isolates
one sufficient allocator decision; it does **not** prove the original source form
or original mechanism. Perturbed output must never be installed, built or claimed
as a source MATCH. The analysis explicitly reports `accepted_source_match:false`.

The following focused scripts reproduce the observation on Linux x86-64/Ubuntu
WSL, using ptrace only on their own compiler child. The compiler hash and expected
records are asserted. They use the default compiler directory from `project.toml`.
Use the repository Python environment for `rabbitizer`. All generated assembly,
objects, events and retail comparisons stay in ignored `build/`:

```sh
mkdir -p build/research/00548a80
EE="$HOME/.local/share/gt4/ee-gcc2.96"
"$EE/bin/ee-gcc" -E -x c++ near_misses/func_00548A80.cpp -o build/research/00548a80/input.ii
python knowledge/00548A80/trace_eligibility.py build/research/00548a80/input.ii build/research/00548a80/control.s build/research/00548a80/control-events.json nsa control
python knowledge/00548A80/trace_eligibility.py build/research/00548a80/input.ii build/research/00548a80/exclude.s build/research/00548a80/exclude-events.json nsa exclude
python knowledge/00548A80/analyze_eligibility.py build/research/00548a80
```

[The compact result](00548A80/allocation-summary.json) was reproduced from these
submitted scripts and the submitted draft on the upstream base above. Assembly
controls must pass `-G0`; the analyzer does so. A previous donor control without it
was rejected because assembler-created floating literal pools changed the object.

## Failed avenues to avoid repeating

These were individual hypotheses or bounded reduced probes, not a permutation sweep.
The diary distinguishes full target judgments from reduced tests and diagnostics.

| Experiments | Finding |
|---|---|
| 010..017: reference, restored bound and shared move cursor | Recovered the scan reload and all insertion/eviction structure; 017 reached 5/167. |
| 018..019, 027, 029: constructors and timestamp helpers | No improvement; direct touch and reference constructor are object-equivalent to 017. |
| 020..022, 026: fullness predicate and member references | Predicates fold away or extra arithmetic worsens output; capacity reference gives 11/167. |
| 023..025, 030: increment/store order and count reload | Separate increments give 8/167; explicit old serial 137/165; count reload and key-first are equivalent. |
| 028, 031..032: supported profiles and buffer-address representation | No-GCSE gives 105/159; strict pointer model hoists reload; strict integer-address model equals 017. |
| Broader clock references and whole-operation inline method | Broader reference selects a saved root; method wrapper retains the same three quantities. |
| Admission helper, capacity getter and remaining-space API | Inline forms retain the same wrong register pair; reduced getter/remaining objects equal baseline. |
| Global small-sort correction, 033 flat lookup result, 034 debug profile | Sort correction adds 17 other differences; flat result retains null test and grows to 180 words; debug changes only metadata. |
| 035..037: genuine second capacity use in full-cache bounds | 035/036 fix the miss pair but disturb other homes (27/31 differences); 037 CSE substitutes count and restores the wrong pair (113/165). |
| Constructor taking sector key by const reference | Creates a fourth quantity but spills sector, grows the reduced frame 48 to 64 bytes and gives the clock address a0. |

## Family evidence and next useful evidence

A complete recovered-source search of
[Tourist Trophy at e4947f848402619985f5d4e285b54c4dd862d992](https://github.com/gustavocanepa/tt-decomp/tree/e4947f848402619985f5d4e285b54c4dd862d992)
covered 22,501 C/C++ sources. Screened divisor 2060, sector size, shifts, binary
midpoints, cache terms, recognized bodies and bounded code tails. The sole 0x80c
literal was a UI offset. The stream buffer, image-row cache and SDK CD wrapper
candidates were unrelated. No recovered counterpart was found. This is not proof
that the TT executable lacks one; no TT binary was available for crossgame matching.

The broader GT4 counter census found 1,036 motifs in 563 source functions, including
66 nearby dynamic-equality motifs in 46 functions. Source presence alone was not
counted as a match. Five new donors were rejudged individually: 00576418 MATCH77,
003BBA80 MATCH39, 004FABC0 MATCH16, 005178D8 MATCH198 and 004BC978 MATCH182.
Actual controlled compiler tracing supplied useful short integer globals:

| Donor / role | Sets / refs / deaths / live insns | Block classification | Final home |
|---|---|---:|---|
| 004BC978/r91: limit selected by track format | 2 / 3 / 1 / 4 | -2 | v1 |
| 005178D8/r118: owner field feeding two validity tests | 1 / 3 / 1 / 6 | -2 | a0 |
| 003BBA80/r89: ordinary bounded-buffer count test | 1 / 2 / 1 / 8 | 1 | v0 |

One death does not guarantee local allocation: crossing blocks is sufficient for
exclusion. These donor traces equal ordinary text, relocations and function symbols.
However, this cache has no evidenced format-selection branch or second capacity
check. Inventing one, merging unrelated values, pinning registers or patching a
compiler profile would not recover readable source. Earlier helper/flat-result
experiments also cannot simply be repeated as a new hypothesis.

The next useful evidence is a matched relative or another revision showing a real
capacity lifetime/block boundary that preserves the existing lookup, eviction and
frame. No alternative disc was found during this investigation. The reference
revision is NTSC-U SCUS-97328 v1.01; original CORE.GT4 SHA256 is
`85d26aa8430154967b2633eede929286694ac39e99762527edcec365fd642ff9`.
A changed implementation is more informative than a relocated byte-identical copy.
Until there is such evidence, retain this five-difference draft as the checkpoint.

## Submission validation and limits

Fresh upstream and proposed individual judgments reproduced 11/167 and 5/167.
The submitted diagnostic scripts reproduced their saved control/exclusion summary.
Targeted assembly-policy and whitespace checks are recorded with the submission.
No target source was installed, no full build was run, and no complete-build or
new recovered-function claim is made. Unrelated local work and research were
preserved. A future readable ordinary-compiler MATCH must pass the repository's
normal installation, required checks and complete link verification before acceptance.
