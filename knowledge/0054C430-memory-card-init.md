# Memory-card initialization at 0054C430

Startup routine `00101970` calls this initializer. A guard prevents repeated
initialization. When the manager is absent, the function allocates it, sets up
two ports with four slots each, polls eight times, and starts the request and
notification threads. It then resets eight asynchronous completion records.

## Layout evidence

Names and object boundaries are inferred. The source checks the sizes of the
slot, port, polling state and manager at compile time.

| View | Size or location | Evidence |
| --- | --- | --- |
| CardSlot | 0x6C bytes | Slot stride in the accessors and polling code |
| PortState | 0x1BC bytes | Three header words followed by four slots |
| PollingState | 0x37C bytes at Manager +0x68 | One selector and two ports, cleared together by `00549798` |
| WorkerState | Manager +0x64 | Stop flag, polling state and request storage used by `00549D98` |
| Manager | 0x4A8 bytes | Allocation size and constructor accesses |
| AsyncRequestState | Three words per entry | Asynchronous wrappers, callback and result getters |

The manager starts with a thread handle and two 0x30-byte synchronization
objects. The worker checks the stop flag after waking, then handles requests
or polls a card. Grouping its data as `WorkerState` is provisional. The two
ports start at manager offsets 0x6C and 0x228. The request area begins at
0x3E4. Poller `00549C40` advances the selector when `00549B48` wraps the
slot cursor. Eight polls cover all slots at maximum capacity.

Function `0054B698` stores a byte count or -1 in `lastTransferResult`, read by
`0054C380`. Functions `0054C838` and `0054C8A0` set `busy`. Callback `0054C788`
clears it and stores `completionResult`. The getters at `0054C7F8` and
`0054C818` read these columns through `D_0086DD84` and `D_0086DD88`.
The allocation entry at `005C1498` uses the repository's existing symbol
`exception__structor_0`.

## Review changes and compiler findings

Both shared flags are plain `volatile int`. Each store is followed by an
explicit read as in shutdown routine `0054C620`. Interrupt-gate setter
`0054C6E8` also reads back its store.

Initialization indexes `polling.ports[index]`. Warmup passes
`&worker.polling` to the poller. With direct indexing from the manager,
EE-GCC 2.96 based the loop on the manager and added 0x6C and 0x78.
The original starts at the polling state and adds 4 and 0x10. This explained
all three differences in draft 075. With the two typed references, the
compiler derives the polling address independently for each loop and
reproduces all 124 instructions. No port offset calculation is needed.

Thread creation takes const references to non-owning eight-byte callback
and stack records. The EE ABI represents addresses as 32-bit words. The
creator consumes the stack record synchronously and copies the callback
words. The default compiler profile places the descriptors at stack offsets
0x20, 0x30 and 0x50 in a 0xA0-byte frame.

## Reproduction

```sh
python tools/match.py check 0054C430 src/network/unit_00494578/func_0054C430.cpp
python tools/asm_policy.py src/network/unit_00494578/func_0054C430.cpp
python tools/organize.py --check
python -m unittest discover -s tests
python tools/build.py --keep-going --jobs 2
```

The full build finished on 2026-12-12 at 09:13 UTC with exit code 0.
The report was nonpartial, listed `0054c430` as linked and confirmed both
`.text` and `.data` matched. The build used local checkout `70ed984c3`
(upstream `3bd81c0e3` plus the separate `004A5178` contribution) with this
source installed. The PR excludes that separate contribution. The source
hash below was identical before and after the build and in the PR checkout.

- Source SHA-256 `398aab4e3ec2e20665da7690e89873198def73e5da48e61abfaf5e8533b421db`
- Text SHA-1 `28422e7e20a6298224294255355487b9a22cef31`
- Report SHA-256 `cfabad9365ba8f01a09a06f1b3a39f7bba1aa5d140cf6099c17534c457bcf0cc`

## AI assistance

OpenAI Codex assisted with the decompilation, compiler investigation,
review revisions, verification and pull request preparation.
