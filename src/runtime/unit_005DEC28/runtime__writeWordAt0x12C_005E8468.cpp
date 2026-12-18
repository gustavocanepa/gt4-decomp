#include "types.h"
struct runtime__writeWordAt0x12C_005E8468Layout {
    char pad0[0x12C];
    s32 unk12C;
};

extern "C" void runtime__writeWordAt0x12C_005E8468(struct runtime__writeWordAt0x12C_005E8468Layout *object, s32 value) {
    object->unk12C = value;
}
