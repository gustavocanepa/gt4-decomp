#include "types.h"
struct runtime__writeWordAt0xC4_005FBA80Layout {
    char pad0[0xC4];
    s32 unkC4;
};

extern "C" void runtime__writeWordAt0xC4_005FBA80(struct runtime__writeWordAt0xC4_005FBA80Layout *object, s32 value) {
    object->unkC4 = value;
}
