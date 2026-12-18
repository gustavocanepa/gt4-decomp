#include "types.h"
struct runtime__readU8At0x59Layout {
    char pad0[0x59];
    u8 unk59;
};

extern "C" u8 runtime__readU8At0x59(struct runtime__readU8At0x59Layout *object) {
    return object->unk59;
}
