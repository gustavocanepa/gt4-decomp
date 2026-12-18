#include "types.h"
struct runtime__writeWordAt0x88_0060E988Layout {
    char pad0[0x88];
    s32 unk88;
};

extern "C" void runtime__writeWordAt0x88_0060E988(struct runtime__writeWordAt0x88_0060E988Layout *object, s32 value) {
    object->unk88 = value;
}
