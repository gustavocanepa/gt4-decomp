#include "types.h"
struct runtime__readU8At0x2Layout {
    char pad0[0x2];
    u8 unk2;
};

extern "C" u8 runtime__readU8At0x2(struct runtime__readU8At0x2Layout *object) {
    return object->unk2;
}
