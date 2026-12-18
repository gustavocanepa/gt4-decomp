#include "types.h"
struct runtime__readU8At0x73Layout {
    char pad0[0x73];
    u8 unk73;
};

extern "C" u8 runtime__readU8At0x73(struct runtime__readU8At0x73Layout *object) {
    return object->unk73;
}
