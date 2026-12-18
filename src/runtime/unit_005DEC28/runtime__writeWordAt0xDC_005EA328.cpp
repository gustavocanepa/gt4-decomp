#include "types.h"
struct runtime__writeWordAt0xDC_005EA328Layout {
    char pad0[0xDC];
    s32 unkDC;
};

extern "C" void runtime__writeWordAt0xDC_005EA328(struct runtime__writeWordAt0xDC_005EA328Layout *object, s32 value) {
    object->unkDC = value;
}
