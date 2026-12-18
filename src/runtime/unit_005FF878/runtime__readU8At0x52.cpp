#include "types.h"
struct runtime__readU8At0x52Layout {
    char pad0[0x52];
    u8 unk52;
};

extern "C" u8 runtime__readU8At0x52(struct runtime__readU8At0x52Layout *object) {
    return object->unk52;
}
