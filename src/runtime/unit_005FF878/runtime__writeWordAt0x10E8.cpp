#include "types.h"
struct runtime__writeWordAt0x10E8Layout {
    char pad0[0x10E8];
    s32 unk10E8;
};

extern "C" void runtime__writeWordAt0x10E8(struct runtime__writeWordAt0x10E8Layout *object, s32 value) {
    object->unk10E8 = value;
}
