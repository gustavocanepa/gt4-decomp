# Peer address callback ABI

The address is eight bytes, four-byte aligned in these records. The first
word is an IPv4 address; the meaning of the other word is not established.
The table installed by 005209E8 uses the aggregate-address entry points
00522360 and 00522388. Their EE assembly stores each eight-byte argument
from one 64-bit register into a 16-byte stack slot, then reloads that same
register before the call. 005224D0 reads only the first word; 005224E8
compares only the first word of each argument. The underlying null test can
use the scalar bit view without a changed instruction; the wrapper keeps
the aggregate formal parameter and forwards its scalar member. The
equality wrapper and callee use the aggregate consistently.

The table signatures describe those actual entry points. The early EE GCC
2.x compiler also passes a scalar 64-bit argument in precisely that same
register. Some C++ callers emit extra aggregate copies if compiled through
the aggregate function pointer. The small guarded EE ABI adapters use the
verified scalar register view at that boundary only; other compilers use
the real aggregate call signature, with no function-pointer type cast.
This is an explicit target/compiler ABI accommodation, not a claim that
the original source used casts or helper names. The affected original
callers and both wrapper entry points match independently. This avoids
exporting the EE-only static type mismatch to other ABIs.

Send/receive and release take the socket pointer; the address, port,
buffer and byte count are forwarded with their actual roles. The address
receive writes the IPv4 word only, not an inferred second-word value.
The datagram send entry takes the 64-bit register view, with an explicit
aggregate call at the socket-address table boundary. The former volatile
read in 00529E30 is not needed with the shared types. The address parse
writes the first word. Added timer/callback contracts remain subject to
the separate dependent integrations. Names are inferred.
