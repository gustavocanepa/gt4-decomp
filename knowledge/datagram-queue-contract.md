# Datagram queue and socket contracts

The names are descriptive, not recovered original identifiers. Alain Lacroix's
PR #306 supplied the shared datagram records and the individual matching
candidate for `0052B6A0`. This change retains the independently checked layout
and contracts without claiming that the candidate can yet enter the build.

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

The new caller `0052B6A0` is retained only in `near_misses/`. Its original
267 instructions match independently, but the existing source for
`0052C9B0` falls through a non-void return path. The original returns the
queue writer's result on that path, and this new caller relies on it. An
explicit return is semantically right but did not yet match the old compiler's
schedule. No exact-source-spelling claim is needed; the unresolved, defined
return contract is the reason this caller remains outside the build. The
existing `0052C9B0` source is left unchanged.
