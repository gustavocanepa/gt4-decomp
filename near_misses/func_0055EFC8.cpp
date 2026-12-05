/* NOT MATCHING: 13 of 14 instructions differ. Not part of the build. */
struct BitSet { char pad[4]; unsigned char count; unsigned char bits[1]; };
extern "C" int func_0055EFC8(BitSet *s, int i) {
    if (i < 0) return 0;
    if (i >= s->count) return 0;
    if (s->bits[i >> 3] & (1 << (i & 7))) return 1;
    return 0;
}
