#include "types.h"
struct runtime__writeWordAt0x1D50Layout {
    char pad0[0x1D50];
    s32 unk1D50;
};

extern "C" void runtime__writeWordAt0x1D50(struct runtime__writeWordAt0x1D50Layout *object, s32 value) {
    object->unk1D50 = value;
}
