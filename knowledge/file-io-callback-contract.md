# File-I/O completion callback installation

005B2808 installs a callback and its argument, returns the previous
callback, and saves the caller's global pointer. 005B28F0 registers the
same two-word record with the interrupt trampoline; the trampoline's
original instructions read the callback at +0 and argument at +4,
load the saved gp, invoke the callback and restore gp afterwards.
The one-instruction store is a real operation also present in other
matched sources, not an instruction-order barrier. The documented
EE GCC 2.9 / 2.96 assembler profile produces the original delay slot.

The old lock helper 005B27C8 already receives operation numbers at its
call sites, including the immediate 0x1B in 005B2808. Its original body
does not use that argument, so the signature now declares it without
inventing a use; existing callers keep their real argument. 005B72F8
returns the previous interrupt enable state (ignored here). The shared
callback record has size eight. No unmatched interrupt trampoline has
been added or reconstructed.
