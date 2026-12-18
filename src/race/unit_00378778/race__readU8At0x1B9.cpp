#include "types.h"
struct race__readU8At0x1B9Layout {
    char pad0[0x1B9];
    u8 unk1B9;
};

extern "C" u8 race__readU8At0x1B9(struct race__readU8At0x1B9Layout *object) {
    return object->unk1B9;
}
