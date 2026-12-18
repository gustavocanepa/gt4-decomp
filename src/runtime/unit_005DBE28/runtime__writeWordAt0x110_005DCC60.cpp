#include "types.h"
struct runtime__writeWordAt0x110_005DCC60Layout {
    char pad0[0x110];
    s32 unk110;
};

extern "C" void runtime__writeWordAt0x110_005DCC60(struct runtime__writeWordAt0x110_005DCC60Layout *object, s32 value) {
    object->unk110 = value;
}
