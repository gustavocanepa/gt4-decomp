#include "types.h"
struct runtime__writeWordAt0xB0_005E7E28Layout {
    char pad0[0xB0];
    s32 unkB0;
};

extern "C" void runtime__writeWordAt0xB0_005E7E28(struct runtime__writeWordAt0xB0_005E7E28Layout *object, s32 value) {
    object->unkB0 = value;
}
