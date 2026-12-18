#include "types.h"
struct runtime__readU8At0x88_00603780Layout {
    char pad0[0x88];
    u8 unk88;
};

extern "C" u8 runtime__readU8At0x88_00603780(struct runtime__readU8At0x88_00603780Layout *object) {
    return object->unk88;
}
