#include "types.h"
struct runtime__writeWordAt0x154Layout {
    char pad0[0x154];
    s32 unk154;
};

extern "C" void runtime__writeWordAt0x154(struct runtime__writeWordAt0x154Layout *object, s32 value) {
    object->unk154 = value;
}
