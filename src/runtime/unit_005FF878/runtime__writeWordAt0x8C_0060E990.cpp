#include "types.h"
struct runtime__writeWordAt0x8C_0060E990Layout {
    char pad0[0x8C];
    s32 unk8C;
};

extern "C" void runtime__writeWordAt0x8C_0060E990(struct runtime__writeWordAt0x8C_0060E990Layout *object, s32 value) {
    object->unk8C = value;
}
