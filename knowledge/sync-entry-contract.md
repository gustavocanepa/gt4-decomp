# Shared-state entry and stream layout

00516B40 allocates a 0x44-byte entry, as shown at 00516CA8, and
initializes its stack local to zero at 00516B98. The address is used
for cleanup on failure and the allocation itself is checked; the
initialization is corroborated by the sibling 00519E08. The 1024-field
limit is present at 0051B34C (0x400); 16 records of 0x228 bytes occupy
the following region. 0051B968 allocates the 0x24-byte player range at
0051B990. The entry states, ranges, and callback offsets are shared
with their existing readers, writers and the receiver.

The state header also accounts for the earlier stream layout:
the stream type count at +100, stream-table pointer at +110 (512
records of stride 0x44), session pointer at +118, and the three
16-entry arrays at +A578, +A5B8 and +A5F8. The entry table starts
at +A638; states at +E638. The player-range table pointer is
D_00863770, allocated as 64 pointers; allocation, lookup and cleanup
use that actual type. The +10C word is reset in the original and
remains unnamed. The +118 global session alias is retained where
used by the existing stream code.

The 10-argument entry-creation wrapper and the common synchronization
packet sender use the observed integer and pointer parameters; the
latter forwards the real packet type, destination, size and data to
00532310. The host-ID accessor reads session +108 and returns its
word through an integer output; unsigned index comparisons are kept
where they exist in the original. The named data and function
contracts replace the directly connected legacy address encodings.

The exact source spelling of the guards and load order is not known.
The zero store, count branches, allocation sizes, actual field
accesses and individual matches are the evidence. The shared object
view leaves unknown fields unnamed; it does not assert the full
original class declaration.
