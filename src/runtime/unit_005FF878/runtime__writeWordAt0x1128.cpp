#include "types.h"
struct runtime__writeWordAt0x1128Layout {
    char pad0[0x1128];
    s32 unk1128;
};

extern "C" void runtime__writeWordAt0x1128(struct runtime__writeWordAt0x1128Layout *object, s32 value) {
    object->unk1128 = value;
}
