#include "types.h"
struct runtime__writeWordAt0xF0_005FB808Layout {
    char pad0[0xF0];
    s32 unkF0;
};

extern "C" void runtime__writeWordAt0xF0_005FB808(struct runtime__writeWordAt0xF0_005FB808Layout *object, s32 value) {
    object->unkF0 = value;
}
