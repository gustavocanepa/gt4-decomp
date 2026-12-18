#include "types.h"
struct runtime__writeWordAt0xA60Layout {
    char pad0[0xA60];
    s32 unkA60;
};

extern "C" void runtime__writeWordAt0xA60(struct runtime__writeWordAt0xA60Layout *object, s32 value) {
    object->unkA60 = value;
}
