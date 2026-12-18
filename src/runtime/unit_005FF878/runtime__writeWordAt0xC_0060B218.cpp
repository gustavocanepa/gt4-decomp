#include "types.h"
struct runtime__writeWordAt0xC_0060B218Layout {
    char pad0[0xC];
    s32 unkC;
};

extern "C" void runtime__writeWordAt0xC_0060B218(struct runtime__writeWordAt0xC_0060B218Layout *object, s32 value) {
    object->unkC = value;
}
