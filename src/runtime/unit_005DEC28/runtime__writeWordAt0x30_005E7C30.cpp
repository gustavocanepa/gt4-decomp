#include "types.h"
struct runtime__writeWordAt0x30_005E7C30Layout {
    char pad0[0x30];
    s32 unk30;
};

extern "C" void runtime__writeWordAt0x30_005E7C30(struct runtime__writeWordAt0x30_005E7C30Layout *object, s32 value) {
    object->unk30 = value;
}
