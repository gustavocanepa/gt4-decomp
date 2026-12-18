#include "types.h"
struct runtime__writeWordAt0x84_0060A8C0Layout {
    char pad0[0x84];
    s32 unk84;
};

extern "C" void runtime__writeWordAt0x84_0060A8C0(struct runtime__writeWordAt0x84_0060A8C0Layout *object, s32 value) {
    object->unk84 = value;
}
