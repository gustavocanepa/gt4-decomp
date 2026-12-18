#include "types.h"
struct runtime__writeWordAt0xC0_005E77F8Layout {
    char pad0[0xC0];
    s32 unkC0;
};

extern "C" void runtime__writeWordAt0xC0_005E77F8(struct runtime__writeWordAt0xC0_005E77F8Layout *object, s32 value) {
    object->unkC0 = value;
}
