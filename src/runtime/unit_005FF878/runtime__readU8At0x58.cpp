#include "types.h"
struct runtime__readU8At0x58Layout {
    char pad0[0x58];
    u8 unk58;
};

extern "C" u8 runtime__readU8At0x58(struct runtime__readU8At0x58Layout *object) {
    return object->unk58;
}
