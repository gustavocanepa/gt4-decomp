#include "types.h"
struct runtime__writeWordAt0x128_005DD7B8Layout {
    char pad0[0x128];
    s32 unk128;
};

extern "C" void runtime__writeWordAt0x128_005DD7B8(struct runtime__writeWordAt0x128_005DD7B8Layout *object, s32 value) {
    object->unk128 = value;
}
