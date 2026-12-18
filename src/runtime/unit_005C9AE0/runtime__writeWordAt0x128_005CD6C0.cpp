#include "types.h"
struct runtime__writeWordAt0x128_005CD6C0Layout {
    char pad0[0x128];
    s32 unk128;
};

extern "C" void runtime__writeWordAt0x128_005CD6C0(struct runtime__writeWordAt0x128_005CD6C0Layout *object, s32 value) {
    object->unk128 = value;
}
