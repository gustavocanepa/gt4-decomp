# LAN frame update and acknowledgement queue (00338088)

The queue used by the LAN frame producer and the input-sync thread sits at
session +0x8800. 00501BF0 writes one word at the queue write index and enters
the interrupt section at +0x8850; 005F3290 and 0060F3A0 update the read/write
indices modulo sixteen and update the count. The 0x58-byte shared layout
includes that two-word nested interrupt section. 00501BF0 now uses an ordinary
typed entry pointer and an RAII lock; this reproduces its 30 instructions
without the inherited volatile local. The count guard is a general remove
helper, not a claim that the constant one can be nonpositive.

The frame packet has a 0x40-byte body. 00337A70 reads its corresponding fields
in each 0x80-byte received entry. Virtual slot 79 sets the race-end flag or
calls RacePS2Base::raceEnd. The high sixteen bits encode a time-like value in
hundredths, not established vehicle speed: 0033D928 forwards the float and two
integer outputs of 00547BA8, and 00548228 converts a time counter by 1e6.
00337A70 divides the high word by 100 and extracts the 14-bit field and low
flag. Use an unsigned shift for the packed integer. Exact helper names and
source grouping are inferred rather than recovered.

The directly connected legacy call sites use the observed pointer and return
contracts. The generated RaceLanControlManager header still represents its
+0x64 address as an encoded word; both callers convert explicitly at that
boundary. Partial object views and unrelated old opaque callers retain their
existing representations. No media content or original asset is included.
