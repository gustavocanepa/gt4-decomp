#include "types.h"
struct runtime__writeWordAt0xF4_005E9CD8Layout {
    char pad0[0xF4];
    s32 unkF4;
};

extern "C" void runtime__writeWordAt0xF4_005E9CD8(struct runtime__writeWordAt0xF4_005E9CD8Layout *object, s32 value) {
    object->unkF4 = value;
}
