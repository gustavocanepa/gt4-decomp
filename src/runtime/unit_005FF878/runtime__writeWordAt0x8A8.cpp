#include "types.h"
struct runtime__writeWordAt0x8A8Layout {
    char pad0[0x8A8];
    s32 unk8A8;
};

extern "C" void runtime__writeWordAt0x8A8(struct runtime__writeWordAt0x8A8Layout *object, s32 value) {
    object->unk8A8 = value;
}
