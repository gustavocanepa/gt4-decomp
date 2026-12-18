#include "types.h"
struct runtime__readU8At0x46Layout {
    char pad0[0x46];
    u8 unk46;
};

extern "C" u8 runtime__readU8At0x46(struct runtime__readU8At0x46Layout *object) {
    return object->unk46;
}
