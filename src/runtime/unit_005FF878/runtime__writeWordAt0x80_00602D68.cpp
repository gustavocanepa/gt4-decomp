#include "types.h"
struct runtime__writeWordAt0x80_00602D68Layout {
    char pad0[0x80];
    s32 unk80;
};

extern "C" void runtime__writeWordAt0x80_00602D68(struct runtime__writeWordAt0x80_00602D68Layout *object, s32 value) {
    object->unk80 = value;
}
