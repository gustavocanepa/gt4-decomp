#include "types.h"
struct runtime__readU8At0x88_00602D80Layout {
    char pad0[0x88];
    u8 unk88;
};

extern "C" u8 runtime__readU8At0x88_00602D80(struct runtime__readU8At0x88_00602D80Layout *object) {
    return object->unk88;
}
