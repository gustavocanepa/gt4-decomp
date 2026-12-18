#include "types.h"
struct runtime__writeWordAt0x4_005FDBA8Layout {
    char pad0[0x4];
    s32 unk4;
};

extern "C" void runtime__writeWordAt0x4_005FDBA8(struct runtime__writeWordAt0x4_005FDBA8Layout *object, s32 value) {
    object->unk4 = value;
}
