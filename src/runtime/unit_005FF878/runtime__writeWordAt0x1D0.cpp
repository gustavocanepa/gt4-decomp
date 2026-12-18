#include "types.h"
struct runtime__writeWordAt0x1D0Layout {
    char pad0[0x1D0];
    s32 unk1D0;
};

extern "C" void runtime__writeWordAt0x1D0(struct runtime__writeWordAt0x1D0Layout *object, s32 value) {
    object->unk1D0 = value;
}
