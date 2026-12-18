#include "types.h"
struct runtime__writeWordAt0x10B8Layout {
    char pad0[0x10B8];
    s32 unk10B8;
};

extern "C" void runtime__writeWordAt0x10B8(struct runtime__writeWordAt0x10B8Layout *object, s32 value) {
    object->unk10B8 = value;
}
