#include "types.h"
struct race__writeWordAt0x8Layout {
    char pad0[0x8];
    s32 unk8;
};

extern "C" void race__writeWordAt0x8(struct race__writeWordAt0x8Layout *object, s32 value) {
    object->unk8 = value;
}
