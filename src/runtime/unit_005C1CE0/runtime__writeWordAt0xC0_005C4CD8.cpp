#include "types.h"
struct runtime__writeWordAt0xC0_005C4CD8Layout {
    char pad0[0xC0];
    s32 unkC0;
};

extern "C" void runtime__writeWordAt0xC0_005C4CD8(struct runtime__writeWordAt0xC0_005C4CD8Layout *object, s32 value) {
    object->unkC0 = value;
}
