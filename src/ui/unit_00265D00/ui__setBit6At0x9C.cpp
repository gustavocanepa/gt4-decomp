/* Sets (nonzero argument) or clears (zero) bit 6 (mask 0x40) of the flag word at +0x9C of the UI object.
 * The argument is first normalised to 0/1 and shifted into place, which is why the mask/or sequence is spelled out.
 * What the bit controls is unknown (field stays unk9C). */
#include "types.h"

struct S00266408 {
    char pad0[0x9C];
    s32 unk9C;
};

extern "C" void ui__setBit6At0x9C(struct S00266408 *obj, s32 enable) {
    s32 enableBit = (s32)(enable != 0);
    s32 flags = obj->unk9C;
    flags = flags & ~0x40;
    flags = flags | (enableBit << 6);
    obj->unk9C = flags;
}
