#include "types.h"
struct runtime__writeWordAt0xAC_00602540Layout {
    char pad0[0xAC];
    s32 unkAC;
};

extern "C" void runtime__writeWordAt0xAC_00602540(struct runtime__writeWordAt0xAC_00602540Layout *object, s32 value) {
    object->unkAC = value;
}
