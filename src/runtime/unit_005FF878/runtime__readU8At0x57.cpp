#include "types.h"
struct runtime__readU8At0x57Layout {
    char pad0[0x57];
    u8 unk57;
};

extern "C" u8 runtime__readU8At0x57(struct runtime__readU8At0x57Layout *object) {
    return object->unk57;
}
