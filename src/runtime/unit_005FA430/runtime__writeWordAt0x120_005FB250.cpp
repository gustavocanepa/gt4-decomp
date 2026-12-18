#include "types.h"
struct runtime__writeWordAt0x120_005FB250Layout {
    char pad0[0x120];
    s32 unk120;
};

extern "C" void runtime__writeWordAt0x120_005FB250(struct runtime__writeWordAt0x120_005FB250Layout *object, s32 value) {
    object->unk120 = value;
}
