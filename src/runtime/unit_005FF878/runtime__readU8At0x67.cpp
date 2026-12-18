#include "types.h"
struct runtime__readU8At0x67Layout {
    char pad0[0x67];
    u8 unk67;
};

extern "C" u8 runtime__readU8At0x67(struct runtime__readU8At0x67Layout *object) {
    return object->unk67;
}
