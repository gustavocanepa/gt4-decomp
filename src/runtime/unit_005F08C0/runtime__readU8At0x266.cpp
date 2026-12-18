#include "types.h"
struct runtime__readU8At0x266Layout {
    char pad0[0x266];
    u8 unk266;
};

extern "C" u8 runtime__readU8At0x266(struct runtime__readU8At0x266Layout *object) {
    return object->unk266;
}
