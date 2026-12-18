#include "types.h"
struct runtime__writeWordAt0x1F8Layout {
    char pad0[0x1F8];
    s32 unk1F8;
};

extern "C" void runtime__writeWordAt0x1F8(struct runtime__writeWordAt0x1F8Layout *object, s32 value) {
    object->unk1F8 = value;
}
