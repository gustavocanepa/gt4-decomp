#include "types.h"
struct runtime__writeWordAt0xA8_00602530Layout {
    char pad0[0xA8];
    s32 unkA8;
};

extern "C" void runtime__writeWordAt0xA8_00602530(struct runtime__writeWordAt0xA8_00602530Layout *object, s32 value) {
    object->unkA8 = value;
}
