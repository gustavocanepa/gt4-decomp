#include "types.h"
struct runtime__readU8At0x41Layout {
    char pad0[0x41];
    u8 unk41;
};

extern "C" u8 runtime__readU8At0x41(struct runtime__readU8At0x41Layout *object) {
    return object->unk41;
}
