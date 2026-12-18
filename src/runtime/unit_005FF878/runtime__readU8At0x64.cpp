#include "types.h"
struct runtime__readU8At0x64Layout {
    char pad0[0x64];
    u8 unk64;
};

extern "C" u8 runtime__readU8At0x64(struct runtime__readU8At0x64Layout *object) {
    return object->unk64;
}
