#include "types.h"
struct runtime__readU8At0x56Layout {
    char pad0[0x56];
    u8 unk56;
};

extern "C" u8 runtime__readU8At0x56(struct runtime__readU8At0x56Layout *object) {
    return object->unk56;
}
