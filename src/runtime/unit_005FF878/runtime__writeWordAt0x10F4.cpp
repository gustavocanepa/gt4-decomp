#include "types.h"
struct runtime__writeWordAt0x10F4Layout {
    char pad0[0x10F4];
    s32 unk10F4;
};

extern "C" void runtime__writeWordAt0x10F4(struct runtime__writeWordAt0x10F4Layout *object, s32 value) {
    object->unk10F4 = value;
}
