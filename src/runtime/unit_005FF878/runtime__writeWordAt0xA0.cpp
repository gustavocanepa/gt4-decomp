#include "types.h"
struct runtime__writeWordAt0xA0Layout {
    char pad0[0xA0];
    s32 unkA0;
};

extern "C" void runtime__writeWordAt0xA0(struct runtime__writeWordAt0xA0Layout *object, s32 value) {
    object->unkA0 = value;
}
