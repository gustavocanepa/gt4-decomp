#include "types.h"
struct runtime__writeWordAt0x6E8Layout {
    char pad0[0x6E8];
    s32 unk6E8;
};

extern "C" void runtime__writeWordAt0x6E8(struct runtime__writeWordAt0x6E8Layout *object, s32 value) {
    object->unk6E8 = value;
}
