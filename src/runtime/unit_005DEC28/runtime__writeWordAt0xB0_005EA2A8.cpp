#include "types.h"
struct runtime__writeWordAt0xB0_005EA2A8Layout {
    char pad0[0xB0];
    s32 unkB0;
};

extern "C" void runtime__writeWordAt0xB0_005EA2A8(struct runtime__writeWordAt0xB0_005EA2A8Layout *object, s32 value) {
    object->unkB0 = value;
}
