#include "types.h"
struct runtime__writeWordAt0x1DD8Layout {
    char pad0[0x1DD8];
    s32 unk1DD8;
};

extern "C" void runtime__writeWordAt0x1DD8(struct runtime__writeWordAt0x1DD8Layout *object, s32 value) {
    object->unk1DD8 = value;
}
