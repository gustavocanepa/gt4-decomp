#include "types.h"
struct runtime__readU8At0x51Layout {
    char pad0[0x51];
    u8 unk51;
};

extern "C" u8 runtime__readU8At0x51(struct runtime__readU8At0x51Layout *object) {
    return object->unk51;
}
