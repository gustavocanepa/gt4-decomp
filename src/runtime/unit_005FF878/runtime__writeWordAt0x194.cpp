#include "types.h"
struct runtime__writeWordAt0x194Layout {
    char pad0[0x194];
    s32 unk194;
};

extern "C" void runtime__writeWordAt0x194(struct runtime__writeWordAt0x194Layout *object, s32 value) {
    object->unk194 = value;
}
