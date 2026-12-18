#include "types.h"
struct runtime__writeWordAt0x16B0Layout {
    char pad0[0x16B0];
    s32 unk16B0;
};

extern "C" void runtime__writeWordAt0x16B0(struct runtime__writeWordAt0x16B0Layout *object, s32 value) {
    object->unk16B0 = value;
}
