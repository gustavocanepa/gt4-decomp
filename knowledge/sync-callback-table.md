# Synchronization callback table (00519080)

`00519080` initializes 59 function-pointer slots in the 0xF4-byte front of
`D_00854038`, leaves the words at +0x64 and +0xDC untouched, clears the original
nine state words and publishes the address through `D_0064B4B4`. Its original
211 instructions match the recovered C++ initializer. Alain Lacroix's earlier
matching initializer is the basis of this recovery (commit
`3febca6d44e333445497b390e2d78289b7c3d5b0`); the typed contracts are reconciled
against the linked implementations and their consumers.

## Evidence for the contracts

- `SyncState` remains 0xF638 bytes. The table's entry/record/filter/stream counts,
  entry and stream pointers, and callback/context fields retain their original
  offsets. The three callback arrays at +0x138/+0x178/+0x1B8 have two, three, and
  two integer arguments respectively: 0051B770 installs them, 00515FC0,
  00516030 and 005160C0 invoke them, and 004F96C8 registers the actual
  004FAA88/004FAAC8 (or 004FAB90)/004FAC00 functions.
- `SyncSession` is the observed 0x178-byte prefix; its 64 peer pointers,
  local peer, ID/host ID, notification callbacks, and connection words are
  shared by the callers. A peer is 0x2C bytes: 00535CB0 allocates exactly
  this size, and 00531C40 and 00535A48 clear it. The packed address view and
  aligned 64-bit value encode the same eight bytes. 00537770 reads/writes
  the 32-bit notified flag at +0x28. The peer state values are observed from
  the original stores and comparisons, not original enum names.
- `SyncStartConfig` is the 0x48-byte object initialized by 0052EEC8 and
  consumed by 005165B0. Its +0x1C word is a mode (compared against 1/2),
  not a callback. The remaining callback/context pairs are supported by their
  actual invocations, including 004FF5B0's completion event.
- 00537998 installs the row-zero message handlers by number; 0053A300 and
  00537628 invoke the common callback ABI (session/context, two 32-bit
  integers, packet pointer) and the former advances by their signed return.
  Packet decoding remains local to each real message handler. 00537F80
  now explicitly forwards the three actual arguments into 0053A228.
  The registry's underlying stored handler addresses are still EE words;
  this does not establish every foreign-group callback's original source
  type. The no-argument reconstructions of 0051B300/0051BA60 retain no
  fictitious unused formal arguments.
- 004F9BD8 forwards the four original register arguments alongside the
  notice-list pointer to 004F8988. The latter still stores the pointer as an
  original 32-bit word. 00531C40 explicitly forwards the session and peer
  index to the peer lookup before clearing the 44-byte record.
- The stream registration callback's third value is stored intact and only
  tested for nonzero by 00518540, 005186A8 and 0051AC68. It is modeled as an
  opaque pointer, which reproduces the original compiler's stores; a
  dereference or particular pointee type is not evidenced.

The existing local reset view in 00518D28 and packed peer view in 005319A8
are retained where the fully shared types differ by three/four original
instructions in compiler scheduling. Their call interfaces are reconciled
with the actual session/peer contracts. These views are not new code
coverage or claims of exact historical source spelling. The matching build
remains an EE reconstruction, not a claim of native pointer-width portability.
