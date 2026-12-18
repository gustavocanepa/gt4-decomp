#include "types.h"
struct runtime__writeWordAt0xD4_00600EE0Layout {
    char pad0[0xD4];
    s32 unkD4;
};

extern "C" void runtime__writeWordAt0xD4_00600EE0(struct runtime__writeWordAt0xD4_00600EE0Layout *object, s32 value) {
    object->unkD4 = value;
}
