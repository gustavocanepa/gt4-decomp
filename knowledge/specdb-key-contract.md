# SPEC database name lookup and tagged keys

The original name-lookup implementation at 00443E00 calls 00449A20
with a name pointer; the latter computes the string length and searches
the label table. On success the returned key is the 32-bit table kind
in the high word and the row ID in the low word. A failed lookup returns
the full-width -1 sentinel. The 00447C00/28/50/78/CF8 wrappers pass that
return register through, and 00447BB8 falls back using the same name.

The original constructor 00443308 initializes 43 slots starting at
+0x88 and another 43 at +0x134. The destructor 00443378 iterates through
both arrays and loader 00443518 selects the corresponding kind. This
supports the 43-slot bound in the name-lookup view, not a one-element
array indexed past its bound.

Concrete consumers of the full key include:
- Course/race setup: 003BB478 and the 00447238 course setter consume
  full 64-bit keys; the setter calls 00443F40 with the actual key and writes
  8 bytes at +0xA0. 003C0C20 forwards the same key to the setter.
- Availability lists: 0042EA58 compares complete 8-byte keys, 0042EA80
  searches 8-byte entries, and 0042E968 inserts 8-byte values.
- Favorites: 004303F8, 004303B0 and 00430460 consume the full key.
- The script's car numeric code uses the "%lx" format at D_0068E828;
  the EE long is 64-bit. In contrast, the explicit low-word searches
  004482C0/00448368/004483B8 narrow the key inside the actual callee.

The shared declaration therefore preserves the complete signed key,
the failure sentinel and the string pointer. Former no-argument call
declarations at 00447BB8, 00448398, 004483E8 and 00448200/240/280 now
forward the actual incoming name. 00447E18 returns the string from
00447E38; the latter's second argument is passed in the original but is
unused. The 00447F48 output is an opaque 24-byte record filled via a
complete copy, not a different typed object for each caller.

Some adjacent old EE entry points still represent addresses as integers;
casts at their boundary are confined to forwarding the known string.
This is an ABI/semantic correction for the original target, not a claim
that the surrounding source is fully native-host-portable. The exact
source spelling is not observable. No new function or coverage credit
is claimed.
