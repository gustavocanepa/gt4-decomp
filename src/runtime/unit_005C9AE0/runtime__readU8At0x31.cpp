#include "types.h"
struct runtime__readU8At0x31Layout {
    char pad0[0x31];
    u8 unk31;
};

extern "C" u8 runtime__readU8At0x31(struct runtime__readU8At0x31Layout *object) {
    return object->unk31;
}
