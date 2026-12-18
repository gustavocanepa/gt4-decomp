#include "types.h"
struct runtime__writeWordAt0xF0_005E83B8Layout {
    char pad0[0xF0];
    s32 unkF0;
};

extern "C" void runtime__writeWordAt0xF0_005E83B8(struct runtime__writeWordAt0xF0_005E83B8Layout *object, s32 value) {
    object->unkF0 = value;
}
