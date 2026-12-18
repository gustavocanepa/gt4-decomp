#include "types.h"
struct runtime__readU8At0x86Layout {
    char pad0[0x86];
    u8 unk86;
};

extern "C" u8 runtime__readU8At0x86(struct runtime__readU8At0x86Layout *object) {
    return object->unk86;
}
