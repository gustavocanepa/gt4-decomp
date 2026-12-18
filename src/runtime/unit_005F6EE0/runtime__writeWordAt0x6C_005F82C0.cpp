#include "types.h"
struct runtime__writeWordAt0x6C_005F82C0Layout {
    char pad0[0x6C];
    s32 unk6C;
};

extern "C" void runtime__writeWordAt0x6C_005F82C0(struct runtime__writeWordAt0x6C_005F82C0Layout *object, s32 value) {
    object->unk6C = value;
}
