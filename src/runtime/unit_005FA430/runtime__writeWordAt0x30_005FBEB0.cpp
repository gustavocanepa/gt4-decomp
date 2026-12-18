#include "types.h"
struct runtime__writeWordAt0x30_005FBEB0Layout {
    char pad0[0x30];
    s32 unk30;
};

extern "C" void runtime__writeWordAt0x30_005FBEB0(struct runtime__writeWordAt0x30_005FBEB0Layout *object, s32 value) {
    object->unk30 = value;
}
