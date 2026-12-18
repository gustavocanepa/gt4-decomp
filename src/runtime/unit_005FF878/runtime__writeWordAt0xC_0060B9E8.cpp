#include "types.h"
struct runtime__writeWordAt0xC_0060B9E8Layout {
    char pad0[0xC];
    s32 unkC;
};

extern "C" void runtime__writeWordAt0xC_0060B9E8(struct runtime__writeWordAt0xC_0060B9E8Layout *object, s32 value) {
    object->unkC = value;
}
