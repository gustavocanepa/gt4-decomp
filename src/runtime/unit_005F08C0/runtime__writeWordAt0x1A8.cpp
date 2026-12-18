#include "types.h"
struct runtime__writeWordAt0x1A8Layout {
    char pad0[0x1A8];
    s32 unk1A8;
};

extern "C" void runtime__writeWordAt0x1A8(struct runtime__writeWordAt0x1A8Layout *object, s32 value) {
    object->unk1A8 = value;
}
