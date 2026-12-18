#include "types.h"
struct runtime__writeWordAt0xB4_005DCB90Layout {
    char pad0[0xB4];
    s32 unkB4;
};

extern "C" void runtime__writeWordAt0xB4_005DCB90(struct runtime__writeWordAt0xB4_005DCB90Layout *object, s32 value) {
    object->unkB4 = value;
}
