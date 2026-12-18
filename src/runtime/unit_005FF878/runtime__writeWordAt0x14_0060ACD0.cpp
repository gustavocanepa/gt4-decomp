#include "types.h"
struct runtime__writeWordAt0x14_0060ACD0Layout {
    char pad0[0x14];
    s32 unk14;
};

extern "C" void runtime__writeWordAt0x14_0060ACD0(struct runtime__writeWordAt0x14_0060ACD0Layout *object, s32 value) {
    object->unk14 = value;
}
