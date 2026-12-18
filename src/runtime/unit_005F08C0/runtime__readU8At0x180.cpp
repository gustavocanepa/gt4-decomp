#include "types.h"
struct runtime__readU8At0x180Layout {
    char pad0[0x180];
    u8 unk180;
};

extern "C" u8 runtime__readU8At0x180(struct runtime__readU8At0x180Layout *object) {
    return object->unk180;
}
