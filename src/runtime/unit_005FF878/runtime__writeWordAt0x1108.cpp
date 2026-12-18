#include "types.h"
struct runtime__writeWordAt0x1108Layout {
    char pad0[0x1108];
    s32 unk1108;
};

extern "C" void runtime__writeWordAt0x1108(struct runtime__writeWordAt0x1108Layout *object, s32 value) {
    object->unk1108 = value;
}
