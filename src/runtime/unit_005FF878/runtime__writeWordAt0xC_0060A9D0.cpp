#include "types.h"
struct runtime__writeWordAt0xC_0060A9D0Layout {
    char pad0[0xC];
    s32 unkC;
};

extern "C" void runtime__writeWordAt0xC_0060A9D0(struct runtime__writeWordAt0xC_0060A9D0Layout *object, s32 value) {
    object->unkC = value;
}
