#include "types.h"
struct runtime__writeWordAt0xC_00600E80Layout {
    char pad0[0xC];
    s32 unkC;
};

extern "C" void runtime__writeWordAt0xC_00600E80(struct runtime__writeWordAt0xC_00600E80Layout *object, s32 value) {
    object->unkC = value;
}
