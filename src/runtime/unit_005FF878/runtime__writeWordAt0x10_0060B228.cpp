#include "types.h"
struct runtime__writeWordAt0x10_0060B228Layout {
    char pad0[0x10];
    s32 unk10;
};

extern "C" void runtime__writeWordAt0x10_0060B228(struct runtime__writeWordAt0x10_0060B228Layout *object, s32 value) {
    object->unk10 = value;
}
