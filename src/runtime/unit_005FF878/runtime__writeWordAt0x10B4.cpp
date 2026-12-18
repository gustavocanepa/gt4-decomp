#include "types.h"
struct runtime__writeWordAt0x10B4Layout {
    char pad0[0x10B4];
    s32 unk10B4;
};

extern "C" void runtime__writeWordAt0x10B4(struct runtime__writeWordAt0x10B4Layout *object, s32 value) {
    object->unk10B4 = value;
}
