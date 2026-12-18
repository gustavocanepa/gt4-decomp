#include "types.h"
struct runtime__writeWordAt0x40_00612D60Layout {
    char pad0[0x40];
    s32 unk40;
};

extern "C" void runtime__writeWordAt0x40_00612D60(struct runtime__writeWordAt0x40_00612D60Layout *object, s32 value) {
    object->unk40 = value;
}
