#include "types.h"
struct runtime__readU8At0x53Layout {
    char pad0[0x53];
    u8 unk53;
};

extern "C" u8 runtime__readU8At0x53(struct runtime__readU8At0x53Layout *object) {
    return object->unk53;
}
