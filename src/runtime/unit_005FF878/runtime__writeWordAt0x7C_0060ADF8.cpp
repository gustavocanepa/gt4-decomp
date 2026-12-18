#include "types.h"
struct runtime__writeWordAt0x7C_0060ADF8Layout {
    char pad0[0x7C];
    s32 unk7C;
};

extern "C" void runtime__writeWordAt0x7C_0060ADF8(struct runtime__writeWordAt0x7C_0060ADF8Layout *object, s32 value) {
    object->unk7C = value;
}
