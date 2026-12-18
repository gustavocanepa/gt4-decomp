#include "types.h"
struct runtime__writeWordAt0x30_0060B2A0Layout {
    char pad0[0x30];
    s32 unk30;
};

extern "C" void runtime__writeWordAt0x30_0060B2A0(struct runtime__writeWordAt0x30_0060B2A0Layout *object, s32 value) {
    object->unk30 = value;
}
