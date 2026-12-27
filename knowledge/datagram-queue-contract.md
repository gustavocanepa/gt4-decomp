# Datagram queue and socket contracts

The names are descriptive, not recovered original identifiers. Alain Lacroix's
PR #306 supplied the shared datagram records and the individual matching
candidate for `0052B6A0`. PR #306 retained the independently checked layout and contracts; PR #327
completed the caller and resolved the return contract described below.

- `00528BA8` allocates the socket (0x9C) and indexes peers with a stride of
  0x49C. The socket's two queues and the peer's two queues use the same
  0x18-byte header. `0052D448` allocates the queue buffer and writes its
  size, `0052D4E0` releases the buffer, and `0052DD60`/`0052DD98`
  return the head/last message rather than an integer handle.
- `0052D5A8` consumes the gather list and returns a status. The existing
  queue writer and rebuild callers use the same eight-entry
  `MessageBuffers` layout. `0052E188`, `0052E158`, and `0052E1D8`
  return lengths through an output pointer; `0052E230` can update a message
  cursor via a pointer to a pointer. The underlying lengths are byte counts.
  The inline payload starts at offset 8 and the allocated record determines
  its actual length; the header does not imply a fixed payload size.
- The callback argument types and datagram layout are supported by existing
  callers and table entries; the known pointer and integer fields keep their
  original offsets.

PR #327 resolves the formerly held `0052B6A0` (267 instructions). The
original `0052C9B0` returns the queue writer's result in v0, or 3 if
there is no queue entry. The shared four-byte `DatagramStatus` and its
constructor are inferred; this source form reproduces both functions
without falling through a non-void function. The caller reads only
the status word. All 32 sources using the shared header were checked
individually; the full original text and data are byte-identical.

The sender address and port are stored **before** the datagram record
in the queued bytes. `0052D5A8` copies the gather entries in reverse
order, and `0052A588` reads the 12-byte sender before the record.
