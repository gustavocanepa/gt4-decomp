#include "types.h"
struct runtime__writeWordAt0x10C8Layout {
    char pad0[0x10C8];
    s32 unk10C8;
};

extern "C" void runtime__writeWordAt0x10C8(struct runtime__writeWordAt0x10C8Layout *object, s32 value) {
    object->unk10C8 = value;
}
