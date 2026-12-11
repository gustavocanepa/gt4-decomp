# Memory-card initialization: 0054C430

The function initializes the memory-card manager once, prepares two ports with
four slots each, warms up polling, starts the request and service threads, and
resets eight asynchronous request completion records. The default EE-GCC 2.96
profile produces MATCH: 124 instructions (496 bytes).

## Layout and naming evidence

The layouts are descriptive reconstructions; original class/header names are not
known. Compile-time checks guard the sizes and offsets used by the function.

| View | Size / location | Evidence |
| --- | --- | --- |
| CardSlot | 0x6C bytes | Slot strides in accessors and polling |
| PortState | 0x1BC bytes | Three header words and four complete slots |
| PollingState | 0x37C bytes, Manager +0x68 | Selector plus two ports; constructor clear |
| Manager | 0x4A8 bytes | Allocation and constructor accesses |
| AsyncRequestState | Three words per slot | Async wrappers, callback and getters |

Constructor `00549798` clears two 0x30-byte synchronization regions, the stop flag
at +0x64, polling area at +0x68, and request areas. Poller `00549C40` addresses a port
as selector origin + port index * 111 words + 1 word. The initializer's byte-wise
view uses that same layout and accesses the actual PortState subobject. It does
not declare overlapping records: the ports occupy Manager ranges [0x6C, 0x228)
and [0x228, 0x3E4), including every complete slot.

CardSlot::lastTransferResult is written by `0054B698` as a transfer byte count or -1,
and read by `0054C380`. AsyncRequestState::busy is set by `0054C838`/`0054C8A0` and cleared
by completion callback `0054C788`, which also stores completionResult. Existing
D_0086DD84 and D_0086DD88 alias these two table columns; `0054C7F8` and `0054C818` read
them. No newly introduced unknown/offset-number field names remain.

D_ADDR globals are existing address identities without registered semantic
aliases. `exception__structor_0` is the existing canonical name for allocation
entry `005C1498`. This contribution does not change shared names or the symbol table.

## Compiler and ABI findings

Thread creation APIs take const references to non-owning eight-byte callback and
stack records. Addresses in these EE ABI records are encoded as 32-bit words;
constructor boundaries accept typed inputs. The creator consumes the stack
record synchronously and copies the callback words. This model also matches
already recovered relatives `00502380` (41 instructions) and `004EB830` (22).
No padding, aggregate-copy workaround or register constraint is used.

Default strict aliasing matters: speculative sibling-call expansion reserves
slots later discarded, and alias-set-zero reuse restrictions leave the real
descriptors at stack offsets 0x20, 0x30, 0x50 in a 0xA0 frame. The address-word ABI
model gives the observed dependency/lifetime ordering. ReadbackFlag expresses
the control-flag assignment readback also seen in shutdown `0054C620`; the start
routine's return value is unused/declared void.

For the final three rows, the integer polling stride offset stays separate from
the manager pointer through GCSE. Loop strength reduction then forms manager + 0x68
as the outer induction origin. An early PollingState reference instead makes
GCSE retain an extra invariant across the first loop. The retained byte view
matches the real poller's selector/stride formula and complete-record bounds.

These decisions were checked using RTL and own-child tracing of the unmodified
compiler. Traced and ordinary .text/.rel.text are identical. The diary includes
77 new target hypotheses/results. Extensive failed drafts and tracing artifacts
are preserved locally; no game data, extracted assembly or compiler binaries are
included in this contribution.

## Reproduction and verification

With the normal project environment and your legally supplied original ELF:

```sh
python tools/match.py check 0054C430 src/network/unit_00494578/func_0054C430.cpp
python tools/asm_policy.py src/network/unit_00494578/func_0054C430.cpp
python tools/organize.py --check
python -m unittest discover -s tests
python tools/build.py --keep-going --jobs 2
```

Full build: exit 0, completed 2026-12-11 at 09:31:39 UTC, based on
`0f3fbd2b5153d31ec5e767ff7abfa303264d2336` plus the new source. Report is
nonpartial; text_matches=true, data_matches=true, functions[0054c430]=linked.
The log reports .text OK and .data OK. Text SHA-1:
`28422e7e20a6298224294255355487b9a22cef31`.
Report SHA-256:
`f489019ab32792044a12583e88734fd96c8166bc9115bf4abecd250333750ca1`.

Full-build source SHA-256:
`1fc18e351595fdbc382ecb7186d6829442eb3016edb97e460f3953a665f7c456`.
Final naming-only cleanup source SHA-256:
`75a74ef10cdc2ae49815b3e560b711774b8cb47e1ff0a351047e28d87b78156d`.
A token audit confirms identifier/comment changes only; .text, .rel.text,
data/rodata/bss/constructors/destructors and global symbols are identical.
The final source rejudges MATCH124. The full build was not repeated for names.

The PR branch starts at refreshed upstream
`200c3059e8fe44111d6aec9197ba2b358478f1dd`, without a competing implementation
or open PR. MATCH124, policy, organization and whitespace checks pass on this base, as do
all 119 unit tests; the complete
image proof above is explicitly from the earlier base, not a new full build on
the PR head. The compiler profile and referenced symbol addresses are unchanged.

## AI assistance

This decompilation, compiler investigation, naming review and contribution were
prepared with AI assistance from OpenAI Codex. Names and layouts are inferred
from the original binary and matched relatives, not recovered original source.
