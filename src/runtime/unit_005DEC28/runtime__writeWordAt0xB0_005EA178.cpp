#include "types.h"
struct runtime__writeWordAt0xB0_005EA178Layout {
    char pad0[0xB0];
    s32 unkB0;
};

extern "C" void runtime__writeWordAt0xB0_005EA178(struct runtime__writeWordAt0xB0_005EA178Layout *object, s32 value) {
    object->unkB0 = value;
}
