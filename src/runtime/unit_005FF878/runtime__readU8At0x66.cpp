#include "types.h"
struct runtime__readU8At0x66Layout {
    char pad0[0x66];
    u8 unk66;
};

extern "C" u8 runtime__readU8At0x66(struct runtime__readU8At0x66Layout *object) {
    return object->unk66;
}
