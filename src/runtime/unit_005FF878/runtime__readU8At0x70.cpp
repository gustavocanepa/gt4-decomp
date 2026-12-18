#include "types.h"
struct runtime__readU8At0x70Layout {
    char pad0[0x70];
    u8 unk70;
};

extern "C" u8 runtime__readU8At0x70(struct runtime__readU8At0x70Layout *object) {
    return object->unk70;
}
