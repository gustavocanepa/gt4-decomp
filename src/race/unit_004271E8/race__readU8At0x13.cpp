#include "types.h"
struct race__readU8At0x13Layout {
    char pad0[0x13];
    u8 unk13;
};

extern "C" u8 race__readU8At0x13(struct race__readU8At0x13Layout *object) {
    return object->unk13;
}
