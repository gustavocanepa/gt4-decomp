#include "types.h"
struct race__writeWordAt0xD14Layout {
    char pad0[0xD14];
    s32 unkD14;
};

extern "C" void race__writeWordAt0xD14(struct race__writeWordAt0xD14Layout *object, s32 value) {
    object->unkD14 = value;
}
