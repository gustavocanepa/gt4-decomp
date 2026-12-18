#include "types.h"
struct runtime__readU8At0x96Layout {
    char pad0[0x96];
    u8 unk96;
};

extern "C" u8 runtime__readU8At0x96(struct runtime__readU8At0x96Layout *object) {
    return object->unk96;
}
