#include "types.h"
struct runtime__readU8At0x69Layout {
    char pad0[0x69];
    u8 unk69;
};

extern "C" u8 runtime__readU8At0x69(struct runtime__readU8At0x69Layout *object) {
    return object->unk69;
}
