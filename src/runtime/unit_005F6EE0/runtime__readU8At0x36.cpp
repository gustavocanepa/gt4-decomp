#include "types.h"
struct runtime__readU8At0x36Layout {
    char pad0[0x36];
    u8 unk36;
};

extern "C" u8 runtime__readU8At0x36(struct runtime__readU8At0x36Layout *object) {
    return object->unk36;
}
