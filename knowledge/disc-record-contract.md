# ISO 9660 record readers and file loading contracts

The shared record layout has the extent at +2, byte length at +10, flags at
+25 and name at +33. The primary volume descriptor embeds the root record at
+0x9C. 00548E20 distinguishes the explicit 0xFF terminator, and 00549130
traverses the borrowed record buffer from 00548FA8; 00549258 returns sector
and bytes. The unaligned reader describes all four bytes in both real
instructions, with the second load tied to the partial result. The volatile
qualifier is limited to the paired loads. The alignment regression test
includes the actual header and checks all four byte alignments with a write
between reads. Original spelling is not asserted.

The directly connected file-loader calls now share the actual pointer and
return contracts: 00548640 forwards buffer, sector, bytes and mode to
00548660 and returns the completion status from 00548718. 00550D28 and
00550D58 tail-forward 00550B88's worker result (stream handle); 00550D88,
00550DB8 and 00550E60 forward the observed buffer and length. 004B1310's
fourth argument to 00550DB8 was unused and could be removed without changing
its instructions. 00578CB0 returns the successful malloc pointer (the old
source discarded it). No new authentication or media-protection behavior is
introduced; the existing read and checksum behavior is preserved.

The inferred file-state layout shares the object at +0xC4 and its pool at
+0xD4. 004B37D0 initializes the object's pointer and size fields, 004B3840
sets them, and 004B3BA0 writes all five words of the 0x14-byte pool.
004ACB18 reads the +0xEC and +0xF0 fields and forwards this same state to
004B1C70. Names and unknown fields are deliberately provisional. The
directory name/path assumptions come from the original control flow;
there is no claim of a more robust replacement file parser.
