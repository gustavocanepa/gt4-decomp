#include "types.h"
struct runtime__writeWordAt0x10_00604E40Layout {
    char pad0[0x10];
    s32 unk10;
};

extern "C" void runtime__writeWordAt0x10_00604E40(struct runtime__writeWordAt0x10_00604E40Layout *object, s32 value) {
    object->unk10 = value;
}
