#include "types.h"
struct runtime__writeWordAt0x10B0Layout {
    char pad0[0x10B0];
    s32 unk10B0;
};

extern "C" void runtime__writeWordAt0x10B0(struct runtime__writeWordAt0x10B0Layout *object, s32 value) {
    object->unk10B0 = value;
}
