# Address-session and completion callback contracts

0053DFD8 allocates 0x50 and 0x2E7C bytes at 0053E010 and 0053E020.
The shared session/owner records preserve those sizes. 0053D7F8
receives the server reply and reads the network-order port; its
otherwise redundant zero store is visible at 0053D83C. The separate
request-sender and reply-handler state transition and timer operations
support the inferred field meanings.

The callbacks at owner +2050 through +2068 are typed by their actual
invocations and installation points. The six continuations in
0053DAC0 now agree with the respective request start routines and
dispatchers: three-argument completion, status, external-address
and count results. The extra ignored arguments are genuinely passed
by the original dispatchers. The final address callback and owner
completion are separate: 0053EEA8 stores the latter at +2078 and
context at session +4C, 0053DF70 forwards the result, and 0052D0E8
clears the datagram request state and invokes its completion.
The early EE GCC register representation for scalar/aggregate
address arguments is restricted to the verified target and compiler,
as in peer-address-abi.md; portable calls use the actual function type.
0053EEA8's existing encoded callback/context word stores are made
explicit on that target while the portable path uses typed fields.

The original request format only establishes certain bytes. The
unobserved contents are not guessed; a future native networking
implementation should define and initialize the entire wire record
against the protocol contract rather than relying on incidental stack
contents. This reconstruction does not claim a hardened network
implementation, original helper spelling, or original field names.
