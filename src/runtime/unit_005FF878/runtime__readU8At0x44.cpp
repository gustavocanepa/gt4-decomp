#include "types.h"
struct runtime__readU8At0x44Layout {
    char pad0[0x44];
    u8 unk44;
};

extern "C" u8 runtime__readU8At0x44(struct runtime__readU8At0x44Layout *object) {
    return object->unk44;
}
