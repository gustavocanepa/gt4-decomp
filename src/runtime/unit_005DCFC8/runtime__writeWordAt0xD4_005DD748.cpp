#include "types.h"
struct runtime__writeWordAt0xD4_005DD748Layout {
    char pad0[0xD4];
    s32 unkD4;
};

extern "C" void runtime__writeWordAt0xD4_005DD748(struct runtime__writeWordAt0xD4_005DD748Layout *object, s32 value) {
    object->unkD4 = value;
}
