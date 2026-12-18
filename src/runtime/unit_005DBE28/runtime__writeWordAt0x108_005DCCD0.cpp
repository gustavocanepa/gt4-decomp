#include "types.h"
struct runtime__writeWordAt0x108_005DCCD0Layout {
    char pad0[0x108];
    s32 unk108;
};

extern "C" void runtime__writeWordAt0x108_005DCCD0(struct runtime__writeWordAt0x108_005DCCD0Layout *object, s32 value) {
    object->unk108 = value;
}
