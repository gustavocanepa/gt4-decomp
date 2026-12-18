#include "types.h"
struct runtime__readU8At0x48Layout {
    char pad0[0x48];
    u8 unk48;
};

extern "C" u8 runtime__readU8At0x48(struct runtime__readU8At0x48Layout *object) {
    return object->unk48;
}
