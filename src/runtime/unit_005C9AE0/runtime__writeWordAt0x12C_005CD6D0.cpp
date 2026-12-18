#include "types.h"
struct runtime__writeWordAt0x12C_005CD6D0Layout {
    char pad0[0x12C];
    s32 unk12C;
};

extern "C" void runtime__writeWordAt0x12C_005CD6D0(struct runtime__writeWordAt0x12C_005CD6D0Layout *object, s32 value) {
    object->unk12C = value;
}
