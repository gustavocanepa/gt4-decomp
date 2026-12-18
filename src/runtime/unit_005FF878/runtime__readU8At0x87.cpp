#include "types.h"
struct runtime__readU8At0x87Layout {
    char pad0[0x87];
    u8 unk87;
};

extern "C" u8 runtime__readU8At0x87(struct runtime__readU8At0x87Layout *object) {
    return object->unk87;
}
