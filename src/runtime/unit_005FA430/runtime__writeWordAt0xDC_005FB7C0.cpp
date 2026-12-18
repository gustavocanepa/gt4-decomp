#include "types.h"
struct runtime__writeWordAt0xDC_005FB7C0Layout {
    char pad0[0xDC];
    s32 unkDC;
};

extern "C" void runtime__writeWordAt0xDC_005FB7C0(struct runtime__writeWordAt0xDC_005FB7C0Layout *object, s32 value) {
    object->unkDC = value;
}
