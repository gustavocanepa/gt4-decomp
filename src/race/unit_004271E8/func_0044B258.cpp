#include "types.h"

extern "C" void *func_005A48D8(void *, int, unsigned);
extern "C" void func_0044C6C8(unsigned char *, unsigned, unsigned, unsigned);
extern "C" void func_0044B060(unsigned char *, unsigned char *, int);
extern "C" unsigned func_0044C918(char *, unsigned, const void *, unsigned, int);
// Provisional layout: ten 32-bit fields serialized at fixed bit widths.
struct PackedInput { u32 field[10]; };
#define PACK_FIELD(index, width) do { \
    func_0044C6C8(packed + 1, pos, input->field[index], (width)); \
    pos += (width); \
} while (0)

extern "C" void func_0044B258(PackedInput *input, void *output, s32 outputSize) {
    u8 packed[16];
    u8 encoded[0x20C];

    unsigned pos = 0;
    func_005A48D8(packed + 1, 0, 0xB);
    PACK_FIELD(0, 5U);
    PACK_FIELD(1, 0xBU);
    PACK_FIELD(2, 9U);
    PACK_FIELD(3, 1U);
    PACK_FIELD(4, 0xCU);
    PACK_FIELD(5, 0xCU);
    PACK_FIELD(6, 3U);
    PACK_FIELD(7, 0x16U);
    PACK_FIELD(8, 4U);
    PACK_FIELD(9, 4U);
    func_0044B060(encoded, packed, 0);
    func_0044C918((char *) output, (u32) outputSize, encoded + 1, 0xDU, 0x30);
}

#undef PACK_FIELD
