# DMA wait at 004A0F68

Alain's draft in #182 left a single commutative `addu` operand order
difference. The original calculates the polled byte from the hardware
scratchpad base (0x70002000), subarea offset 0x50, 12-byte channel stride,
and flag offset 0x1D. The load is volatile because it is shared with
completion processing. The matching 004A1140 sets the same byte; 004A0D00
resets the adjacent state and busy bytes and creates the semaphore at
+0x74, and 004A0F08/004A0F38 use the same semaphore stride.

The polling accessor expresses that hardware byte address in an unsigned
pointer-sized target type, using the inferred slot and field sizes; the
channel records and waiter list remain typed. This is ordinary scratchpad
address calculation, not register pinning or added inline assembly.
There is no claim that the original source used this exact spelling.
The previous typed-only accessor remains structurally equivalent; the
original 117 instructions are reproduced by the address-based form.
The three register blocks use the shared GraphicsDmaChannel definition.
004A21F0 corroborates the waiter-list removal pattern; 004A23F0
forwards the integer return, so callers share the int(int) contract.
