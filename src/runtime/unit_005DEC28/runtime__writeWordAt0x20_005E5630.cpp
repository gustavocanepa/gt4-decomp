#include "types.h"
struct runtime__writeWordAt0x20_005E5630Layout {
    char pad0[0x20];
    s32 unk20;
};

extern "C" void runtime__writeWordAt0x20_005E5630(struct runtime__writeWordAt0x20_005E5630Layout *object, s32 value) {
    object->unk20 = value;
}
