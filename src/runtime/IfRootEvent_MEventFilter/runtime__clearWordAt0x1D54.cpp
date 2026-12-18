#include "types.h"
struct runtime__clearWordAt0x1D54Layout {
    char pad0[0x1D54];
    s32 unk1D54;
};

extern "C" void runtime__clearWordAt0x1D54(struct runtime__clearWordAt0x1D54Layout *object) {
    object->unk1D54 = 0;
}
