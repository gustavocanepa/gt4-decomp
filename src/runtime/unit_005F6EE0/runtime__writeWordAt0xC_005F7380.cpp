#include "types.h"
struct runtime__writeWordAt0xC_005F7380Layout {
    char pad0[0xC];
    s32 unkC;
};

extern "C" void runtime__writeWordAt0xC_005F7380(struct runtime__writeWordAt0xC_005F7380Layout *object, s32 value) {
    object->unkC = value;
}
