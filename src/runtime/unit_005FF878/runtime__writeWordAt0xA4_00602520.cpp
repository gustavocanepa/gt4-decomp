#include "types.h"
struct runtime__writeWordAt0xA4_00602520Layout {
    char pad0[0xA4];
    s32 unkA4;
};

extern "C" void runtime__writeWordAt0xA4_00602520(struct runtime__writeWordAt0xA4_00602520Layout *object, s32 value) {
    object->unkA4 = value;
}
