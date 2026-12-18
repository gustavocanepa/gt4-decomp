#include "types.h"
struct runtime__readU8At0x1Layout {
    char pad0[0x1];
    u8 unk1;
};

extern "C" u8 runtime__readU8At0x1(struct runtime__readU8At0x1Layout *object) {
    return object->unk1;
}
