# VIF packet and pit crew recovery

Two source candidates were recovered from earlier public contribution commits
by alainlacroix102: 197ea7fa6c607a164cedbf36eb871cfd5894e571 (0049BE10)
and 0280c216281c7aaf184aba262089f50fe2a2294f (003D03E0). Each is
independently matched against the original. The contributor commits are
retained as authored; follow-up source corrections preserve their bytes.

## Packet queue

The scratchpad count at +0x14, write cursor at +0x1F8, and accumulated vertex
and triangle counts at +0x1020/+0x1024 are independently corroborated by
0049FAC8, 0049BBF0, and the renderer scratchpad map. The byte table at
0084AF40 extends to 0084AF58 (24 bytes) and is indexed as bytes by the
queue producer/flush consumer. Correct the BSS type without changing size.

0049C0D8 is a conditional forwarding tail call. Both existing callers
(BillboardSet::render and 0038F408) ignore the return value, and 0049BE10
has early returns without a value. Declare both as void, using C++'s
return of a void expression to preserve the tail call, rather than
returning an uninitialized integer. The first payload is a vertex pointer,
other inputs carry DMA addresses, and the optional last input is a byte
sequence. The flush has no result; its caller declarations now agree.

## Pit crew

003D03E0 is passed the embedded coordinator at RacePS2Base+0x3628 and
the race/conductor pointer at +0x70. 0034C750 actually reads a halfword;
0034C190 returns the address of the car selected by index. The crew stride
0x8D0 and channel stride 0x178 agree with Pitmen::update; the 0xA0 team
stride, position/transform fields and status/latch accesses agree with
003D1488 and the matching Pitmen routines. 003D34A8 initializes four
two-float records; 003D3490 initializes a radius and two center floats
(12 bytes). The collision callback takes both record addresses. These
are partial layouts, not recovered class identities.

The sound calls are control operations on the existing sound-effect player
at +0x98E8 as in Pitmen::playSound and ::stopSound. RaceSoundPlay passes
numeric IDs and flags to SystemSoundPlay, not pointers to those addresses.
The stop wrappers forward both the actual sound object and the stop mode
to SePlayer::Stop; the previous no-argument declarations relied on
registers being left untouched. Explicit forwarding still matches each
wrapper and its callers. No sound recordings or music are added.

The original candidate's near miss is retired, not counted separately.
