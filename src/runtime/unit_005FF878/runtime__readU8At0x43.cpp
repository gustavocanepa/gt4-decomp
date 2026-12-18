#include "types.h"
struct runtime__readU8At0x43Layout {
    char pad0[0x43];
    u8 unk43;
};

extern "C" u8 runtime__readU8At0x43(struct runtime__readU8At0x43Layout *object) {
    return object->unk43;
}
