#include "types.h"
struct runtime__writeWordAt0x3298Layout {
    char pad0[0x3298];
    s32 unk3298;
};

extern "C" void runtime__writeWordAt0x3298(struct runtime__writeWordAt0x3298Layout *object, s32 value) {
    object->unk3298 = value;
}
