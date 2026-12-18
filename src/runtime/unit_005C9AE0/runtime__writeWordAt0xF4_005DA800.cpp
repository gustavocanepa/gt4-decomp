#include "types.h"
struct runtime__writeWordAt0xF4_005DA800Layout {
    char pad0[0xF4];
    s32 unkF4;
};

extern "C" void runtime__writeWordAt0xF4_005DA800(struct runtime__writeWordAt0xF4_005DA800Layout *object, s32 value) {
    object->unkF4 = value;
}
