/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef unsigned char u8;

/* Button bitset: count valid bits, packed eight per byte from +5. */
struct BitSet {
    char pad0[4];
    u8 count;
    u8 bits[1];
};

/*
 * Tests bit i of the set. Returns 1 when 0 <= i < count and the bit is
 * set, otherwise 0.
 */
extern "C" int func_0055EFC8(BitSet *s, int i) {
    if (i >= 0 && i < s->count) {
        u8 bit = s->bits[i >> 3] & (1 << (i & 7));
        if (bit)
            return 1;
    }
    return 0;
}
