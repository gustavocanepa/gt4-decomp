#include "types.h"
struct runtime__writeWordAt0x8C_006024C0Layout {
    char pad0[0x8C];
    s32 unk8C;
};

extern "C" void runtime__writeWordAt0x8C_006024C0(struct runtime__writeWordAt0x8C_006024C0Layout *object, s32 value) {
    object->unk8C = value;
}
