#include "types.h"
struct runtime__writeWordAt0xAC_005D0848Layout {
    char pad0[0xAC];
    s32 unkAC;
};

extern "C" void runtime__writeWordAt0xAC_005D0848(struct runtime__writeWordAt0xAC_005D0848Layout *object, s32 value) {
    object->unkAC = value;
}
