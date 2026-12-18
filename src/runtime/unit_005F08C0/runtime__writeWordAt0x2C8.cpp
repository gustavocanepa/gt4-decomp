#include "types.h"
struct runtime__writeWordAt0x2C8Layout {
    char pad0[0x2C8];
    s32 unk2C8;
};

extern "C" void runtime__writeWordAt0x2C8(struct runtime__writeWordAt0x2C8Layout *object, s32 value) {
    object->unk2C8 = value;
}
