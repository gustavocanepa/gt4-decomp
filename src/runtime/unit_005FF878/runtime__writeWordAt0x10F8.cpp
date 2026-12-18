#include "types.h"
struct runtime__writeWordAt0x10F8Layout {
    char pad0[0x10F8];
    s32 unk10F8;
};

extern "C" void runtime__writeWordAt0x10F8(struct runtime__writeWordAt0x10F8Layout *object, s32 value) {
    object->unk10F8 = value;
}
