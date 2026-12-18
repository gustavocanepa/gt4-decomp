#include "types.h"
struct runtime__readU8At0x12Layout {
    char pad0[0x12];
    u8 unk12;
};

extern "C" u8 runtime__readU8At0x12(struct runtime__readU8At0x12Layout *object) {
    return object->unk12;
}
