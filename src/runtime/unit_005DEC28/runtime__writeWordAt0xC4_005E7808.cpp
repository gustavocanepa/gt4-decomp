#include "types.h"
struct runtime__writeWordAt0xC4_005E7808Layout {
    char pad0[0xC4];
    s32 unkC4;
};

extern "C" void runtime__writeWordAt0xC4_005E7808(struct runtime__writeWordAt0xC4_005E7808Layout *object, s32 value) {
    object->unkC4 = value;
}
