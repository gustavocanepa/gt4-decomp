#include "types.h"
struct runtime__readU8At0x60Layout {
    char pad0[0x60];
    u8 unk60;
};

extern "C" u8 runtime__readU8At0x60(struct runtime__readU8At0x60Layout *object) {
    return object->unk60;
}
